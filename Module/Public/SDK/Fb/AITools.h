namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(NavigationInterfaceData, 0x1443F5730);
_KB_DECLARE_TYPEINFO(LocoEntityData, 0x1443F56B0);
_KB_DECLARE_TYPEINFO(AIWaypointExtraWaypointDataPtr, 0x1443F57B0);
_KB_DECLARE_TYPEINFO(AIWaypointExtraTeleport, 0x1443F5800);
_KB_DECLARE_TYPEINFO(AIWaypointExtraSpatial, 0x1443F5850);
_KB_DECLARE_TYPEINFO(AIWaypointGUID, 0x1443F58A0);
_KB_DECLARE_TYPEINFO(ServerNavigationInterface, 0x1443F59C0);
_KB_DECLARE_TYPEINFO(ServerAuthNavigationInterface, 0x1443F5A90);
_KB_DECLARE_TYPEINFO(LocoEntity, 0x1443F58F0);
_KB_DECLARE_TYPEINFO(ClientNavigationInterface, 0x1443F5B60);

#undef _KB_DECLARE_TYPEINFO
}
