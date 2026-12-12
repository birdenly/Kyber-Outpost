namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(PeerServerBackendData, 0x144743E20);
_KB_DECLARE_TYPEINFO(PresenceGetClientHostMigrationDataMessageBase, 0x144743F60);
_KB_DECLARE_TYPEINFO(PresenceServerPeerNotificationMessageBase, 0x144743FB0);
_KB_DECLARE_TYPEINFO(PresenceServerPeerRequestMessageBase, 0x144744000);
_KB_DECLARE_TYPEINFO(PresencePeerGameRequestMessageBase, 0x144744050);
_KB_DECLARE_TYPEINFO(PresencePeerGameMessageBase, 0x1447440A0);
_KB_DECLARE_TYPEINFO(PresenceHostMigrationRestoreFromSnapshotMessage, 0x1447440F0);
_KB_DECLARE_TYPEINFO(PresenceHostMigrationStoreDataForCheckpointMessage, 0x144744140);
_KB_DECLARE_TYPEINFO(PresenceHostMigrationMessage, 0x144743D80);
_KB_DECLARE_TYPEINFO(PresenceHostMigrationClearCheckpointDataMessage, 0x144744190);
_KB_DECLARE_TYPEINFO(PresenceHostMigrationCheckpointMessage, 0x1447441E0);
_KB_DECLARE_TYPEINFO(HostMigrationMessageType, 0x144743F20);
_KB_DECLARE_TYPEINFO(PeerCreateGameParameters, 0x144743DD0);
_KB_DECLARE_TYPEINFO(PresencePeerServiceData, 0x144743EA0);
_KB_DECLARE_TYPEINFO(PeerOnlineManager, 0x144744230);
_KB_DECLARE_TYPEINFO(ClientPeerService, 0x144744330);
_KB_DECLARE_TYPEINFO(ClientPeerGameManagementBackend, 0x1447442B0);

#undef _KB_DECLARE_TYPEINFO
}
