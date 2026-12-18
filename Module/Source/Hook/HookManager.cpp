// Copyright Armchair Developers / Sean Kahler. Licensed under GPLv3.
// Adapted from ReShade.

#include <Hook/HookManager.h>
#include <Utilities/ErrorUtils.h>
#include <Utilities/PlatformUtils.h>

#include <atomic>
#include <cassert>
#include <chrono>
#include <vector>
#include <mutex>
#include <thread>

namespace Kyber
{
std::vector<Hook> hooks;
std::mutex hooksMutex;
std::atomic<int> creatingHooks{0};

enum class HookMethod
{
    export_hook,
    function_hook,
    vtable_hook
};
struct NamedHook : public Hook
{
    const char* name;
    HookMethod method;
};
void HookManager::CreateHook(Hook::Address target, LPVOID replacement)
{
    Hook hook;
    hook.target = target;
    hook.trampoline = target;
    hook.replacement = replacement;

    // Signal concurrent Call() callers not to return nullptr during the window
    // between patching the target function and registering the trampoline.
    creatingHooks.fetch_add(1, std::memory_order_acq_rel);
    hook.install();
    {
        const std::lock_guard<std::mutex> lock(hooksMutex);
        hooks.push_back(std::move(hook));
    }
    creatingHooks.fetch_sub(1, std::memory_order_release);
}
void HookManager::EnableHook(Hook::Address target)
{
    const std::lock_guard<std::mutex> lock(hooksMutex);
    for (auto& hook : hooks)
    {
        if (hook.target == target)
        {
            hook.install();
            return;
        }
    }
}
void HookManager::DisableHook(Hook::Address target)
{
    const std::lock_guard<std::mutex> lock(hooksMutex);
    for (auto& hook : hooks)
    {
        if (hook.target == target)
        {
            hook.uninstall();
            return;
        }
    }
}
void HookManager::RemoveHook(Hook::Address target)
{
    const std::lock_guard<std::mutex> lock(hooksMutex);
    for (auto it = hooks.begin(); it != hooks.end(); ++it)
    {
        if (it->target == target)
        {
            it->uninstall();
            hooks.erase(it);
            return;
        }
    }
}
void HookManager::RemoveHooks()
{
    const std::lock_guard<std::mutex> lock(hooksMutex);
    for (auto& hook : hooks)
    {
        hook.uninstall();
    }
    hooks.clear();
}
Hook::Address HookManager::Call(LPVOID replacement, Hook::Address target)
{
    assert(target != nullptr || replacement != nullptr);

    const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(500);
    for (;;)
    {
        const bool pendingCreate = creatingHooks.load(std::memory_order_acquire) > 0;
        {
            // Protect access to hook list with a mutex
            const std::lock_guard<std::mutex> lock(hooksMutex);

            // Enumerate list of installed hooks and find matching one
            const auto it = std::find_if(hooks.cbegin(), hooks.cend(), [target, replacement](const Hook& hook) {
                // If only a target Address is provided, find the matching hook
                if (replacement == nullptr)
                    return hook.target == target;
                // Otherwise search with the replacement function Address (since the target Address may not be known inside
                // a replacement function)
                return hook.replacement == replacement &&
                       // Optionally compare the target Address too, in case the replacement function is used to hook
                       // multiple targets (do not do this if it is unknown)
                       (target == nullptr || hook.target == target);
            });

            if (it != hooks.cend() && it->valid())
            {
                return it->Call();
            }
        }

        if (!pendingCreate || std::chrono::steady_clock::now() >= deadline)
        {
            break;
        }

        std::this_thread::yield();
    }

    return nullptr;
}
} // namespace Kyber