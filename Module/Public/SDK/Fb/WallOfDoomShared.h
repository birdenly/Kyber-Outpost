namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(WallOfDoomMeshEntityData, 0x14460CD50);
_KB_DECLARE_TYPEINFO(WallOfDoomEntityData, 0x14460CDD0);
_KB_DECLARE_TYPEINFO(WallOfDoomHeightmapMetaData, 0x14460CD00);

#undef _KB_DECLARE_TYPEINFO
}
