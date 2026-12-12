namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(MorphStatic, 0x144535070);
_KB_DECLARE_TYPEINFO(MorphTargets, 0x1445350F0);
_KB_DECLARE_TYPEINFO(MorphTargetsInterfaceInfo, 0x1445351F0);
_KB_DECLARE_TYPEINFO(MorphDebugRenderOption, 0x144535170);
_KB_DECLARE_TYPEINFO(MorphDebugRenderFlag, 0x1445351B0);
_KB_DECLARE_TYPEINFO(MorphTargetsResource, 0x144535240);
_KB_DECLARE_TYPEINFO(MorphResource, 0x1445352C0);

#undef _KB_DECLARE_TYPEINFO
}
