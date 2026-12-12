namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(ServerCreatureFollowWaypointsEntity, 0x14442EEB0);
_KB_DECLARE_TYPEINFO(ServerCreatureFollowWaypointSegmentEntity, 0x14442EF80);
_KB_DECLARE_TYPEINFO(ServerCreatureCollisionGroupEntity, 0x14442F050);
_KB_DECLARE_TYPEINFO(IMovementProvider, 0x14442F120);
_KB_DECLARE_TYPEINFO(ISteeringProvider, 0x14442F1A0);
_KB_DECLARE_TYPEINFO(CreatureWaypoint_PlayAnimation, 0x14442F220);
_KB_DECLARE_TYPEINFO(CreatureWaypoint_Pause, 0x14442F2A0);
_KB_DECLARE_TYPEINFO(CreatureWaypoint, 0x14442F320);
_KB_DECLARE_TYPEINFO(CL_ProceduralMotion, 0x14442F3A0);
_KB_DECLARE_TYPEINFO(CL_CurveSteering, 0x14442EE30);
_KB_DECLARE_TYPEINFO(CLColAvoidingSteering, 0x14442F420);
_KB_DECLARE_TYPEINFO(IAssessor, 0x14442F4A0);
_KB_DECLARE_TYPEINFO(CLClientState, 0x14442E410);
_KB_DECLARE_TYPEINFO(CLState, 0x14442E490);
_KB_DECLARE_TYPEINFO(CLConduitState, 0x14442E510);
_KB_DECLARE_TYPEINFO(ClientCreatureSpawnEntity, 0x14442E270);
_KB_DECLARE_TYPEINFO(ServerCreatureSpawnEntity, 0x14442E340);
_KB_DECLARE_TYPEINFO(CreatureLocoEntity, 0x14442D100);
_KB_DECLARE_TYPEINFO(CreatureFollowWaypointUnspawnEntity, 0x14442D510);
_KB_DECLARE_TYPEINFO(CreatureFollowBaseEntity, 0x14442D1D0);
_KB_DECLARE_TYPEINFO(ServerCreatureFollowWaypointProviderEntity, 0x14442D5E0);
_KB_DECLARE_TYPEINFO(ClientCreatureFollowWaypointProviderEntity, 0x14442D6B0);
_KB_DECLARE_TYPEINFO(CreatureFollowWaypointClosestChooserEntity, 0x14442D780);
_KB_DECLARE_TYPEINFO(CreatureFollowWaypointOccupancyChooserEntity, 0x14442D850);
_KB_DECLARE_TYPEINFO(CreatureFollowWaypointBoolChooserEntity, 0x14442D920);
_KB_DECLARE_TYPEINFO(CreatureConfigurationProviderEntity, 0x14442D2A0);
_KB_DECLARE_TYPEINFO(CreatureBaseWaypointProviderEntity, 0x14442D370);
_KB_DECLARE_TYPEINFO(CLInfluenceFilterEntity, 0x14442D440);
_KB_DECLARE_TYPEINFO(CLInfluenceCompareEntity, 0x14442D9F0);
_KB_DECLARE_TYPEINFO(CLApplyInfluenceEntity, 0x14442DAC0);
_KB_DECLARE_TYPEINFO(ClientCreatureLocoMotorEntity, 0x14442DB90);
_KB_DECLARE_TYPEINFO(ClientCreatureFollowWaypointsEntity, 0x14442DC60);
_KB_DECLARE_TYPEINFO(ClientCreatureFollowWaypointSegmentEntity, 0x14442DD30);
_KB_DECLARE_TYPEINFO(ClientCreatureCollisionGroupEntity, 0x14442DE00);
_KB_DECLARE_TYPEINFO(CreatureSpawnEntityData, 0x14442C370);
_KB_DECLARE_TYPEINFO(ServerCreatureLocoMotorEntity, 0x14442C3F0);

#undef _KB_DECLARE_TYPEINFO
}
