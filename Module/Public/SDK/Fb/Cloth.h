namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(ClothAsset, 0x1444B02E0);
_KB_DECLARE_TYPEINFO(ClothSystemSettings, 0x1444B0360);
_KB_DECLARE_TYPEINFO(ClothComponentData, 0x1444B03E0);
_KB_DECLARE_TYPEINFO(ClothAssetInstance, 0x1444B0460);
_KB_DECLARE_TYPEINFO(ClothCollisionComponentData, 0x1444B04E0);
_KB_DECLARE_TYPEINFO(ClothObjectBlueprint, 0x1444B0560);
_KB_DECLARE_TYPEINFO(ClothEntityData, 0x1444B05E0);
_KB_DECLARE_TYPEINFO(ClothObjectVariationExampleEntityData, 0x1444AF980);
_KB_DECLARE_TYPEINFO(ClothInstanceObserverEntityData, 0x1444AFA00);
_KB_DECLARE_TYPEINFO(ClothDebugRendererSettings, 0x1444AFA80);
_KB_DECLARE_TYPEINFO(ClothCollisionComponent, 0x1444AFB00);
_KB_DECLARE_TYPEINFO(ClothEntity, 0x1444AFD00);
_KB_DECLARE_TYPEINFO(ClothManager, 0x1444AFC00);
_KB_DECLARE_TYPEINFO(EAClothMemoryInitializer, 0x1444AFC80);
_KB_DECLARE_TYPEINFO(ClothComponent, 0x1444AFB80);

#undef _KB_DECLARE_TYPEINFO
}
