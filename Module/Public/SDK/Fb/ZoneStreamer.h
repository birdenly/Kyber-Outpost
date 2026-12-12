namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(ZoneStreamerZoneDestroyMessage, 0x14473D900);
_KB_DECLARE_TYPEINFO(ZoneStreamerZoneInitMessage, 0x14473D950);
_KB_DECLARE_TYPEINFO(ZoneStreamerZoneChangedMessage, 0x14473D320);
_KB_DECLARE_TYPEINFO(ZoneStreamerShutdownMessage, 0x14473D9A0);
_KB_DECLARE_TYPEINFO(ZoneStreamerAnnounceMessage, 0x14473D9F0);
_KB_DECLARE_TYPEINFO(ZoneStreamerNotificationEntityData, 0x14473D3C0);
_KB_DECLARE_TYPEINFO(VistaZoneInfo, 0x14473DA40);
_KB_DECLARE_TYPEINFO(VistaZoneMeshInfo, 0x14473DA90);
_KB_DECLARE_TYPEINFO(ZoneStreamerVistaEntityData, 0x14473D440);
_KB_DECLARE_TYPEINFO(ZoneStreamerSubWorldRod, 0x14473D4C0);
_KB_DECLARE_TYPEINFO(ZoneStreamerEntityData, 0x14473D540);
_KB_DECLARE_TYPEINFO(ZoneStreamerInfo, 0x14473D370);
_KB_DECLARE_TYPEINFO(ZoneStreamerZoneInfo, 0x14473DAE0);
_KB_DECLARE_TYPEINFO(ZoneStreamerRasterNodeUsage, 0x14473D8C0);
_KB_DECLARE_TYPEINFO(ZoneStreamerSettings, 0x14473D5C0);
_KB_DECLARE_TYPEINFO(ZoneStreamerFocusEntityData, 0x14473D640);
_KB_DECLARE_TYPEINFO(ZoneStreamerZoneProxyEntityData, 0x14473D6C0);
_KB_DECLARE_TYPEINFO(ZoneStreamerTransitionEntityData, 0x14473D740);
_KB_DECLARE_TYPEINFO(ZoneStreamerControlEntityData, 0x14473D7C0);
_KB_DECLARE_TYPEINFO(ZoneStreamerLogicEntityData, 0x14473D840);
_KB_DECLARE_TYPEINFO(ZoneStreamerZoneProxyEntity, 0x14473DB30);
_KB_DECLARE_TYPEINFO(ZoneStreamerVistaEntity, 0x14473DCD0);
_KB_DECLARE_TYPEINFO(ZoneStreamerTransitionEntity, 0x14473DC00);
_KB_DECLARE_TYPEINFO(ZoneStreamerNotificationEntity, 0x14473DDA0);
_KB_DECLARE_TYPEINFO(ZoneStreamerLogicEntity, 0x14473C390);
_KB_DECLARE_TYPEINFO(ZoneStreamerGrid, 0x14473BF00);
_KB_DECLARE_TYPEINFO(ZoneStreamerEntityBase, 0x14473C1F0);
_KB_DECLARE_TYPEINFO(ZoneStreamerEntity, 0x14473BF80);
_KB_DECLARE_TYPEINFO(ZoneStreamerControlEntity, 0x14473C050);
_KB_DECLARE_TYPEINFO(RealmProxy, 0x14473C2C0);
_KB_DECLARE_TYPEINFO(ZoneStreamerFocusEntity, 0x14473C120);

#undef _KB_DECLARE_TYPEINFO
}
