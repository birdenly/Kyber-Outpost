namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(LuaRunnerSharedVarsEntity, 0x144592A70);
_KB_DECLARE_TYPEINFO(LuaRunnerScriptEntity, 0x1445929A0);
_KB_DECLARE_TYPEINFO(CompiledLuaResource, 0x144592490);
_KB_DECLARE_TYPEINFO(LuaRunnerSharedVarsEntityData, 0x144592520);
_KB_DECLARE_TYPEINFO(LuaRunnerScriptEntityData, 0x1445925A0);
_KB_DECLARE_TYPEINFO(CustomProperty, 0x1445926A0);
_KB_DECLARE_TYPEINFO(ExecuteOnPropertyChangeType, 0x1445924E0);
_KB_DECLARE_TYPEINFO(LuaRunnerCompiledLua, 0x144592620);

#undef _KB_DECLARE_TYPEINFO
}
