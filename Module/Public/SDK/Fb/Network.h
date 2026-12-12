namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(ClientSyncedTransformEntity, 0x1445392E0);
_KB_DECLARE_TYPEINFO(ServerSyncedTransformEntity, 0x1445393B0);
_KB_DECLARE_TYPEINFO(ClientSyncedIntEntity, 0x144539480);
_KB_DECLARE_TYPEINFO(ServerSyncedIntEntity, 0x144539550);
_KB_DECLARE_TYPEINFO(ClientSyncedFloatEntity, 0x144539620);
_KB_DECLARE_TYPEINFO(ServerSyncedFloatEntity, 0x1445396F0);
_KB_DECLARE_TYPEINFO(ClientSyncedBoolEntity, 0x1445397C0);
_KB_DECLARE_TYPEINFO(ServerSyncedBoolEntity, 0x144539890);
_KB_DECLARE_TYPEINFO(EngineConnectionPeer, 0x144538C20);
_KB_DECLARE_TYPEINFO(EngineConnection, 0x144538CA0);
_KB_DECLARE_TYPEINFO(SpikeInternalMessagePartMessage, 0x144538A10);
_KB_DECLARE_TYPEINFO(SpikeInternalMessageWrapperMessage, 0x144538A60);
_KB_DECLARE_TYPEINFO(NetworkPerfOverlaySettings, 0x1445383F0);
_KB_DECLARE_TYPEINFO(InterpolationManagerSettings, 0x144538470);
_KB_DECLARE_TYPEINFO(InternetSimulationState, 0x1445388B0);
_KB_DECLARE_TYPEINFO(NetworkCoreSettings, 0x1445384F0);
_KB_DECLARE_TYPEINFO(CoreDemoStatusMessage, 0x144538900);
_KB_DECLARE_TYPEINFO(NetObjectSystemSettings, 0x144538570);
_KB_DECLARE_TYPEINFO(NetObjectSystemDebugSettings, 0x144538300);
_KB_DECLARE_TYPEINFO(DeltaCompressionSettings, 0x144538350);
_KB_DECLARE_TYPEINFO(NetObjectDependencyType, 0x1445387F0);
_KB_DECLARE_TYPEINFO(NetObjectPrioritySettings, 0x1445383A0);
_KB_DECLARE_TYPEINFO(NetObjectSendStatus, 0x144538830);
_KB_DECLARE_TYPEINFO(NetworkChannelId, 0x144538870);
_KB_DECLARE_TYPEINFO(SyncedTransformEntityData, 0x1445385F0);
_KB_DECLARE_TYPEINFO(SyncedIntEntityData, 0x144538670);
_KB_DECLARE_TYPEINFO(SyncedFloatEntityData, 0x1445386F0);
_KB_DECLARE_TYPEINFO(SyncedBoolEntityData, 0x144538770);

#undef _KB_DECLARE_TYPEINFO
}
