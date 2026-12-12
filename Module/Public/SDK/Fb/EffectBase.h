namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(EffectReferenceObjectData, 0x1444B60F0);
_KB_DECLARE_TYPEINFO(EffectBlueprint, 0x1444B6170);
_KB_DECLARE_TYPEINFO(EmitterParameter, 0x1444B62F0);
_KB_DECLARE_TYPEINFO(MeshEmitterMaskBaseAsset, 0x1444B5FF0);
_KB_DECLARE_TYPEINFO(MeshEmitterBaseAsset, 0x1444B6070);
_KB_DECLARE_TYPEINFO(EffectTransformSpaceParam, 0x1444B6370);
_KB_DECLARE_TYPEINFO(EffectParams, 0x1444B63C0);
_KB_DECLARE_TYPEINFO(EffectParameterList, 0x1444B4410);
_KB_DECLARE_TYPEINFO(EffectParameter, 0x1444B6270);
_KB_DECLARE_TYPEINFO(EffectParameterScopeType, 0x1444B5F70);
_KB_DECLARE_TYPEINFO(EffectParameterType, 0x1444B5FB0);
_KB_DECLARE_TYPEINFO(EmitterGraphParamType, 0x1444B6330);
_KB_DECLARE_TYPEINFO(EmitterExposedTextureInput, 0x1444B6410);
_KB_DECLARE_TYPEINFO(EmitterExposedInput, 0x1444B6460);
_KB_DECLARE_TYPEINFO(EmitterGraphOverrides, 0x1444B64B0);
_KB_DECLARE_TYPEINFO(EffectHandle, 0x1444B6500);

#undef _KB_DECLARE_TYPEINFO
}
