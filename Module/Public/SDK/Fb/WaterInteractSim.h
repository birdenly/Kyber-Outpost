namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(WaterHeightEntityData, 0x14460F020);
_KB_DECLARE_TYPEINFO(WaterInteractWaveEntityData, 0x14460F0A0);
_KB_DECLARE_TYPEINFO(WaterInteractTurbulenceDisturbEntityData, 0x14460F120);
_KB_DECLARE_TYPEINFO(WaterInteractPhysicsComponentData, 0x14460F1A0);
_KB_DECLARE_TYPEINFO(WaterSurfaceEntityData, 0x14460F220);
_KB_DECLARE_TYPEINFO(WaterOceanSimulationEntityData, 0x14460EE20);
_KB_DECLARE_TYPEINFO(WaterEffectSetup, 0x14460F2A0);
_KB_DECLARE_TYPEINFO(WaterAmbientFoamEffectSpawner, 0x14460F320);
_KB_DECLARE_TYPEINFO(WaterLevelDescriptionComponent, 0x14460EEA0);
_KB_DECLARE_TYPEINFO(ServerWaterOceanSimulationEntity, 0x14460F440);
_KB_DECLARE_TYPEINFO(ClientWaterOceanSimulationEntity, 0x14460F510);
_KB_DECLARE_TYPEINFO(WaterOceanSimulationEntity, 0x14460F370);
_KB_DECLARE_TYPEINFO(ClientWaterInteractWaveEntity, 0x14460F5E0);
_KB_DECLARE_TYPEINFO(WaterInteractWaveEntity, 0x14460F6B0);
_KB_DECLARE_TYPEINFO(WaterHeightEntity, 0x14460F780);
_KB_DECLARE_TYPEINFO(ServerWaterSurfaceEntity, 0x14460F850);
_KB_DECLARE_TYPEINFO(ServerWaterInteractPhysicsComponent, 0x14460EF20);
_KB_DECLARE_TYPEINFO(ClientWaterSurfaceEntity, 0x14460F920);
_KB_DECLARE_TYPEINFO(ClientWaterInteractPhysicsComponent, 0x14460EFA0);
_KB_DECLARE_TYPEINFO(WaterInteractTurbulenceDisturbEntity, 0x14460F9F0);

#undef _KB_DECLARE_TYPEINFO
}
