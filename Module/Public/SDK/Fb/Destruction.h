namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(ConnectivityEntityData, 0x1444B36F0);
_KB_DECLARE_TYPEINFO(BreakablePartToStaticEntityPart, 0x1444B3AF0);
_KB_DECLARE_TYPEINFO(StaticModelToBreakableParts, 0x1444B3B40);
_KB_DECLARE_TYPEINFO(DestructionVolumeComponentData, 0x1444B3770);
_KB_DECLARE_TYPEINFO(DestructionComponentOnHealthTransitionTriggeredMessage, 0x1444B3B90);
_KB_DECLARE_TYPEINFO(HealthTransitionSpawnReferenceObjectData, 0x1444B3520);
_KB_DECLARE_TYPEINFO(HealthTransitionData, 0x1444B37F0);
_KB_DECLARE_TYPEINFO(HealthTransitionPartData, 0x1444B3870);
_KB_DECLARE_TYPEINFO(PartRadiosityMaterialData, 0x1444B3BE0);
_KB_DECLARE_TYPEINFO(CalculateConnectedPartsPipelineResult, 0x1444B38F0);
_KB_DECLARE_TYPEINFO(CalculateConnectedPartsPipelineParams, 0x1444B3970);
_KB_DECLARE_TYPEINFO(TouchingPartPair, 0x1444B3C30);
_KB_DECLARE_TYPEINFO(ConnectionConstraint, 0x1444B35A0);
_KB_DECLARE_TYPEINFO(SelfSupportConstraint, 0x1444B3620);
_KB_DECLARE_TYPEINFO(SupportConstraint, 0x1444B39F0);
_KB_DECLARE_TYPEINFO(DestructionComponentData, 0x1444B3A70);
_KB_DECLARE_TYPEINFO(EdgeModelInfo, 0x1444B36A0);
_KB_DECLARE_TYPEINFO(ServerHealthTransitionPart, 0x1444B3C80);
_KB_DECLARE_TYPEINFO(HealthTransitionPart, 0x1444B3D50);
_KB_DECLARE_TYPEINFO(HealthTransition, 0x1444B3E20);
_KB_DECLARE_TYPEINFO(EdgeModelOwner, 0x1444B3FC0);
_KB_DECLARE_TYPEINFO(DestructionComponent, 0x1444B4040);
_KB_DECLARE_TYPEINFO(ClientHealthTransitionPart, 0x1444B3EF0);

#undef _KB_DECLARE_TYPEINFO
}
