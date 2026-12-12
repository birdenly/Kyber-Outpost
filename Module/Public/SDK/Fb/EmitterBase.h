namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(EmitterHandle, 0x1444C0B90);
_KB_DECLARE_TYPEINFO(EmitterCreateState, 0x1444C0BE0);
_KB_DECLARE_TYPEINFO(EmitterDynamicState, 0x1444C0C30);
_KB_DECLARE_TYPEINFO(EmitterControlPoint, 0x1444C0C80);
_KB_DECLARE_TYPEINFO(EmitterState, 0x1444C0890);
_KB_DECLARE_TYPEINFO(EmitterStaticState, 0x1444C0CD0);
_KB_DECLARE_TYPEINFO(EmitterExclusionVolumesBaseAsset, 0x1444C0990);
_KB_DECLARE_TYPEINFO(EmitterTag, 0x1444C0A10);
_KB_DECLARE_TYPEINFO(EmitterGraphBaseAsset, 0x1444C0A90);
_KB_DECLARE_TYPEINFO(EmitterBaseAsset, 0x1444C0B10);
_KB_DECLARE_TYPEINFO(PropertyIdLookup, 0x1444C0D20);
_KB_DECLARE_TYPEINFO(EmitterExposableType, 0x1444C08D0);
_KB_DECLARE_TYPEINFO(EmitterExclusionVolumeResultData, 0x1444C0D70);
_KB_DECLARE_TYPEINFO(LightProbeSampleOffsetMethod, 0x1444C0910);
_KB_DECLARE_TYPEINFO(LightProbeSampleMethod, 0x1444C0950);

#undef _KB_DECLARE_TYPEINFO
}
