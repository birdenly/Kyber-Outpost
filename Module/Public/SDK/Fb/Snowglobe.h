namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(SnowglobeTrackerEntityData, 0x1445D67B0);
_KB_DECLARE_TYPEINFO(SnowglobeComponentData, 0x1445D65E0);
_KB_DECLARE_TYPEINFO(CinematicSettingsSplitterData, 0x1445D6830);
_KB_DECLARE_TYPEINFO(NetworkSnowglobeStatusChangeMessage, 0x1445D6760);
_KB_DECLARE_TYPEINFO(CinematicSettings, 0x1445D6660);
_KB_DECLARE_TYPEINFO(SnowglobeEntityData, 0x1445D68B0);
_KB_DECLARE_TYPEINFO(SnowglobeEntityStatus, 0x1445D6930);
_KB_DECLARE_TYPEINFO(MultiplayerStartType, 0x1445D64E0);
_KB_DECLARE_TYPEINFO(UserInputType, 0x1445D6520);
_KB_DECLARE_TYPEINFO(CleanUpType, 0x1445D6560);
_KB_DECLARE_TYPEINFO(PrimeType, 0x1445D65A0);
_KB_DECLARE_TYPEINFO(ServerSnowglobeEntity, 0x1445D6970);
_KB_DECLARE_TYPEINFO(SnowglobeTrackerEntity, 0x1445D6A40);
_KB_DECLARE_TYPEINFO(SnowglobeComponent, 0x1445D66E0);
_KB_DECLARE_TYPEINFO(CinematicSettingsSplitterEntity, 0x1445D6B10);
_KB_DECLARE_TYPEINFO(ClientSnowglobeEntity, 0x1445D6BE0);

#undef _KB_DECLARE_TYPEINFO
}
