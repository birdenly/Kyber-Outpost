namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(VisualEnvironmentEffectEntityData, 0x1444B50D0);
_KB_DECLARE_TYPEINFO(SoundDynamicState, 0x1444B5550);
_KB_DECLARE_TYPEINFO(SoundState, 0x1444B5010);
_KB_DECLARE_TYPEINFO(SoundStaticState, 0x1444B55A0);
_KB_DECLARE_TYPEINFO(LocationEffectEntityData, 0x1444B5150);
_KB_DECLARE_TYPEINFO(LocationType, 0x1444B5050);
_KB_DECLARE_TYPEINFO(LightEffectEntityData, 0x1444B51D0);
_KB_DECLARE_TYPEINFO(EmitterSystemComponent, 0x1444B5250);
_KB_DECLARE_TYPEINFO(EmitterExclusionVolumeData, 0x1444B52D0);
_KB_DECLARE_TYPEINFO(EmitterEntityData, 0x1444B5350);
_KB_DECLARE_TYPEINFO(EmitterGraphEntityData, 0x1444B53D0);
_KB_DECLARE_TYPEINFO(EmitterChildEffectEntityData, 0x1444B5450);
_KB_DECLARE_TYPEINFO(SpawnProbabilityRandomType, 0x1444B5090);
_KB_DECLARE_TYPEINFO(EffectSystemSettings, 0x1444B54D0);
_KB_DECLARE_TYPEINFO(EffectSystemComponent, 0x1444B4460);
_KB_DECLARE_TYPEINFO(BlueprintEffectEntityData, 0x1444B44E0);
_KB_DECLARE_TYPEINFO(EffectAsset, 0x1444B4560);
_KB_DECLARE_TYPEINFO(EffectEntityData, 0x1444B45E0);
_KB_DECLARE_TYPEINFO(EffectEntity, 0x1444B4660);

#undef _KB_DECLARE_TYPEINFO
}
