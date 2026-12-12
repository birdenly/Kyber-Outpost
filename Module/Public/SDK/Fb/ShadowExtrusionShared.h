namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(ShadowExtrusionLevelSettings, 0x1445D4BD0);
_KB_DECLARE_TYPEINFO(ShadowExtrusionLightDirectionEntityData, 0x1445D4C50);
_KB_DECLARE_TYPEINFO(ShadowExtrusionLevelDataEntityData, 0x1445D4CD0);
_KB_DECLARE_TYPEINFO(ShadowExtrusionDataEntityData, 0x1445D4D50);
_KB_DECLARE_TYPEINFO(ShadowExtrusionAsset, 0x1445D4DD0);
_KB_DECLARE_TYPEINFO(ShadowExtrusionObjectData, 0x1445D4E50);
_KB_DECLARE_TYPEINFO(ShadowExtrusionObjectInstance, 0x1445D4ED0);

#undef _KB_DECLARE_TYPEINFO
}
