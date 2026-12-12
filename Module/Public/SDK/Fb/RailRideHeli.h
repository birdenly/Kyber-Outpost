namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(RailRideHeliWaypointData, 0x1445B1420);
_KB_DECLARE_TYPEINFO(RailRideHeliSegmentData, 0x1445B15F0);
_KB_DECLARE_TYPEINFO(RailRideNodePointToData, 0x1445B14A0);
_KB_DECLARE_TYPEINFO(RailRideHeliPointToSide, 0x1445B13A0);
_KB_DECLARE_TYPEINFO(RailRideHeliData, 0x1445B1520);
_KB_DECLARE_TYPEINFO(RailRideHeliControlType, 0x1445B13E0);
_KB_DECLARE_TYPEINFO(RailRideHeliClientActivatedMessage, 0x1445B15A0);
_KB_DECLARE_TYPEINFO(ServerRailRideHeliEntity, 0x1445B1670);
_KB_DECLARE_TYPEINFO(RailRideHeliSegmentEntity, 0x1445B1740);
_KB_DECLARE_TYPEINFO(ClientRailRideHeliEntity, 0x1445B1810);

#undef _KB_DECLARE_TYPEINFO
}
