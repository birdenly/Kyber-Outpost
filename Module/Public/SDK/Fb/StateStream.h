namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(ReplaySettings, 0x1445F3410);
_KB_DECLARE_TYPEINFO(EmptyDynamicState, 0x1445F3490);
_KB_DECLARE_TYPEINFO(EmptyStaticState, 0x1445F34E0);
_KB_DECLARE_TYPEINFO(BundleDynamicState, 0x1445F3530);
_KB_DECLARE_TYPEINFO(BundleStaticState, 0x1445F3580);
_KB_DECLARE_TYPEINFO(TransformSpaceHandle, 0x1445F35D0);
_KB_DECLARE_TYPEINFO(SkeletonHandle, 0x1445F3620);

#undef _KB_DECLARE_TYPEINFO
}
