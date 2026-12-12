namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(ClothControlHandle, 0x1444B14B0);
_KB_DECLARE_TYPEINFO(SimulationDynamicState, 0x1444B1500);
_KB_DECLARE_TYPEINFO(SimulationStaticState, 0x1444B1550);
_KB_DECLARE_TYPEINFO(ClothWrappingAsset, 0x1444B1430);
_KB_DECLARE_TYPEINFO(ClothProcessingMode, 0x1444B0D20);
_KB_DECLARE_TYPEINFO(BoxClothCollision, 0x1444B0D60);
_KB_DECLARE_TYPEINFO(TaperedCapsuleClothCollision, 0x1444B0DE0);
_KB_DECLARE_TYPEINFO(CapsuleClothCollision, 0x1444B0E60);
_KB_DECLARE_TYPEINFO(SphereClothCollision, 0x1444B0EE0);
_KB_DECLARE_TYPEINFO(ClothCollisionGeometry, 0x1444B0F60);
_KB_DECLARE_TYPEINFO(ClothBaseAsset, 0x1444B0FE0);
_KB_DECLARE_TYPEINFO(ClothControlDynamicState, 0x1444B1060);
_KB_DECLARE_TYPEINFO(EAClothEntityData, 0x1444B10B0);
_KB_DECLARE_TYPEINFO(EAClothAssetData, 0x1444B1130);

#undef _KB_DECLARE_TYPEINFO
}
