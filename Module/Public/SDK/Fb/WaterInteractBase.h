namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(WaterWaveHandle, 0x14460DAE0);
_KB_DECLARE_TYPEINFO(WaterSurfaceHandle, 0x14460DB30);
_KB_DECLARE_TYPEINFO(WaterGlobalHandle, 0x14460DB80);
_KB_DECLARE_TYPEINFO(WaterSimulationHandle, 0x14460D9C0);
_KB_DECLARE_TYPEINFO(WaterWaveDynamicState, 0x14460DBD0);
_KB_DECLARE_TYPEINFO(WaterWaveStaticState, 0x14460DC20);
_KB_DECLARE_TYPEINFO(WaterWaveCreateState, 0x14460DC70);
_KB_DECLARE_TYPEINFO(WaterSurfaceDynamicState, 0x14460DCC0);
_KB_DECLARE_TYPEINFO(WaterSurfaceStaticState, 0x14460DD10);
_KB_DECLARE_TYPEINFO(WaterSimulationDynamicState, 0x14460DD60);
_KB_DECLARE_TYPEINFO(WaterSimulationStaticState, 0x14460DDB0);
_KB_DECLARE_TYPEINFO(WaterGlobalDynamicState, 0x14460DE00);
_KB_DECLARE_TYPEINFO(WaterGlobalStaticState, 0x14460DE50);
_KB_DECLARE_TYPEINFO(WaterAmbientFoamEffect, 0x14460DEA0);
_KB_DECLARE_TYPEINFO(WaterSurfaceCreateState, 0x14460DEF0);
_KB_DECLARE_TYPEINFO(WaterDisturbParams, 0x14460DF40);
_KB_DECLARE_TYPEINFO(WaterEntityClipInfo, 0x14460DA10);
_KB_DECLARE_TYPEINFO(WaterInteractLevelSettings, 0x14460DF90);
_KB_DECLARE_TYPEINFO(WaterInteractSettings, 0x14460DA60);

#undef _KB_DECLARE_TYPEINFO
}
