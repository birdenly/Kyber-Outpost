namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(VehicleWaypointData, 0x14453DE60);
_KB_DECLARE_TYPEINFO(WaypointsShapeData, 0x14453DEE0);
_KB_DECLARE_TYPEINFO(WaypointData, 0x14453DF60);
_KB_DECLARE_TYPEINFO(RouteType, 0x14453DD50);
_KB_DECLARE_TYPEINFO(WaypointsSnappingSettings, 0x14453E5E0);
_KB_DECLARE_TYPEINFO(FollowWaypointsEntityBaseData, 0x14453DFE0);
_KB_DECLARE_TYPEINFO(PathFollowingComponentBaseData, 0x14453E060);
_KB_DECLARE_TYPEINFO(PathfindingChoice, 0x14453E620);
_KB_DECLARE_TYPEINFO(PathfindingStreamEntityBaseData, 0x14453E0E0);
_KB_DECLARE_TYPEINFO(PathfindingDebugSettings, 0x14453E160);
_KB_DECLARE_TYPEINFO(PathfindingReplayMode, 0x14453DD90);
_KB_DECLARE_TYPEINFO(PathfindingTypeAsset, 0x14453E1E0);
_KB_DECLARE_TYPEINFO(LinkDat, 0x14453E260);
_KB_DECLARE_TYPEINFO(CustomPathLinkData, 0x14453E2E0);
_KB_DECLARE_TYPEINFO(NavLinkType, 0x14453DDD0);
_KB_DECLARE_TYPEINFO(LinkFlowTune, 0x14453E360);
_KB_DECLARE_TYPEINFO(PathfindingRuntimeResourceAssetResult, 0x14453E3E0);
_KB_DECLARE_TYPEINFO(PathfindingRuntimeResourceAsset, 0x14453E460);
_KB_DECLARE_TYPEINFO(PathfindingBlobAsset, 0x14453E4E0);
_KB_DECLARE_TYPEINFO(PathfindingBlob, 0x14453DE10);
_KB_DECLARE_TYPEINFO(PathfindingSystemEntityData, 0x14453E560);

#undef _KB_DECLARE_TYPEINFO
}
