namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(PresencePartyServiceData, 0x144742F00);
_KB_DECLARE_TYPEINFO(PresenceDurangoPartyBackendData, 0x144742F80);
_KB_DECLARE_TYPEINFO(PresencePs4PartyBackendData, 0x144743000);
_KB_DECLARE_TYPEINFO(PresenceOriginPartyBackendData, 0x144743080);
_KB_DECLARE_TYPEINFO(DurangoCurrentActivity, 0x144742E80);
_KB_DECLARE_TYPEINFO(OriginPartyType, 0x144742EC0);
_KB_DECLARE_TYPEINFO(PresencePartyRequestMessageBase, 0x144743100);
_KB_DECLARE_TYPEINFO(PresencePartyMessageBase, 0x144743150);
_KB_DECLARE_TYPEINFO(PresenceLeavePartyRequestParameters, 0x1447431A0);
_KB_DECLARE_TYPEINFO(PresenceAcceptPartyInviteRequestParameters, 0x144743220);
_KB_DECLARE_TYPEINFO(PresenceSendPartyInvitesRequestParameters, 0x1447432A0);
_KB_DECLARE_TYPEINFO(PresenceCreatePartyRequestParameters, 0x144743320);
_KB_DECLARE_TYPEINFO(ClientPartyService, 0x1447434A0);
_KB_DECLARE_TYPEINFO(PartyEvent, 0x1447433A0);
_KB_DECLARE_TYPEINFO(OriginPartyBackend, 0x144743420);

#undef _KB_DECLARE_TYPEINFO
}
