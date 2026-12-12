namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(LinearMediaSettings, 0x144534990);
_KB_DECLARE_TYPEINFO(LinearMediaAssetDesc, 0x144534A10);
_KB_DECLARE_TYPEINFO(LinearMediaRuntimeResource, 0x144534AD0);
_KB_DECLARE_TYPEINFO(LinearMediaPipelineAssetDescAttributeSamplingRate, 0x144534A90);
_KB_DECLARE_TYPEINFO(LinearMediaChannelRuntime, 0x144534BA0);
_KB_DECLARE_TYPEINFO(LinearMediaAsset, 0x144534B20);

#undef _KB_DECLARE_TYPEINFO
}
