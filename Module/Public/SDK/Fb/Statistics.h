namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(PresenceStatisticsRequestMessageBase, 0x1447449C0);
_KB_DECLARE_TYPEINFO(PresenceStatisticsMessageBase, 0x144744A10);
_KB_DECLARE_TYPEINFO(PresenceLeaderboardServiceData, 0x1447448C0);
_KB_DECLARE_TYPEINFO(PresenceStatisticsServiceData, 0x144744940);
_KB_DECLARE_TYPEINFO(PresenceGetLeaderboardRequestParameters, 0x144744A60);
_KB_DECLARE_TYPEINFO(PresenceDownloadStatisticsRequestParameters, 0x144744AE0);
_KB_DECLARE_TYPEINFO(ClientStatisticsService, 0x144744B60);
_KB_DECLARE_TYPEINFO(ClientLeaderboardService, 0x144744BE0);

#undef _KB_DECLARE_TYPEINFO
}
