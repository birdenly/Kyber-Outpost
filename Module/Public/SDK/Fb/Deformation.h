namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(DeformationComponentData, 0x1444B2240);
_KB_DECLARE_TYPEINFO(BoneToPartMapping, 0x1444B2440);
_KB_DECLARE_TYPEINFO(DeformationAsset, 0x1444B22C0);
_KB_DECLARE_TYPEINFO(ServerDeformationComponent, 0x1444B2340);
_KB_DECLARE_TYPEINFO(DeformationResource, 0x1444B2490);
_KB_DECLARE_TYPEINFO(DeformationManager, 0x1444B2510);
_KB_DECLARE_TYPEINFO(ClientDeformationComponent, 0x1444B23C0);

#undef _KB_DECLARE_TYPEINFO
}
