namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(PresenceLicenseRequestMessageBase, 0x14473FE10);
_KB_DECLARE_TYPEINFO(PresenceLicenseMessageBase, 0x14473FE60);
_KB_DECLARE_TYPEINFO(LicenseConfiguration, 0x14473FEB0);
_KB_DECLARE_TYPEINFO(LicenseInfo, 0x14473FF00);
_KB_DECLARE_TYPEINFO(NucleusEntitlementInfo, 0x14473FF50);
_KB_DECLARE_TYPEINFO(EntitlementsServerBackendData, 0x14473F410);
_KB_DECLARE_TYPEINFO(EntitlementsBackendData, 0x14473F490);
_KB_DECLARE_TYPEINFO(EntitlementSettings, 0x14473F510);
_KB_DECLARE_TYPEINFO(EntitlementSettingsAsset, 0x14473F590);
_KB_DECLARE_TYPEINFO(EntitlementPlatformToProjectId, 0x14473F690);
_KB_DECLARE_TYPEINFO(EntitlementConfigData, 0x14473F370);
_KB_DECLARE_TYPEINFO(EntitlementOriginConfigData, 0x14473F3C0);
_KB_DECLARE_TYPEINFO(EntitlementGroup, 0x14473F6E0);
_KB_DECLARE_TYPEINFO(EntitlementInfo, 0x14473F730);
_KB_DECLARE_TYPEINFO(PresenceEntitlementsServiceData, 0x14473F610);
_KB_DECLARE_TYPEINFO(ServerEntitlementsBackend, 0x14473F980);
_KB_DECLARE_TYPEINFO(PresenceGetNucleusEntitlementsRequestParameters, 0x14473F780);
_KB_DECLARE_TYPEINFO(PresenceGrantNucleusEntitlementRequestParameters, 0x14473F800);
_KB_DECLARE_TYPEINFO(PresenceGetOriginEntitlementsRequestParameters, 0x14473F880);
_KB_DECLARE_TYPEINFO(PresenceGetFirstPartyEntitlementsRequestParameters, 0x14473FA00);
_KB_DECLARE_TYPEINFO(LicenseMappingEvent, 0x14473F900);
_KB_DECLARE_TYPEINFO(ClientEntitlementsService, 0x14473FA80);
_KB_DECLARE_TYPEINFO(ClientEntitlementsBackend, 0x14473FB00);

#undef _KB_DECLARE_TYPEINFO
}
