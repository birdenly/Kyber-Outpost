namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(UIImScreenDynamicState, 0x1444C17D0);
_KB_DECLARE_TYPEINFO(UIScreenSamplerSettings, 0x1444C1600);
_KB_DECLARE_TYPEINFO(UIImScreenStaticState, 0x1444C1820);
_KB_DECLARE_TYPEINFO(UIImReverseHandle, 0x1444C1870);
_KB_DECLARE_TYPEINFO(UIImCommandHandle, 0x1444C18C0);
_KB_DECLARE_TYPEINFO(UIImScreenHandle, 0x1444C1910);
_KB_DECLARE_TYPEINFO(UIImTextCommandConfig, 0x1444C1960);
_KB_DECLARE_TYPEINFO(UITextureMappingAssetBinding, 0x1444C19B0);
_KB_DECLARE_TYPEINFO(UIElementFontEffectBaseAsset, 0x1444C1650);
_KB_DECLARE_TYPEINFO(UIElementFontStyleBaseAsset, 0x1444C16D0);
_KB_DECLARE_TYPEINFO(UITextureMappingBaseAsset, 0x1444C1750);
_KB_DECLARE_TYPEINFO(UIScreenProjectionMode, 0x1444C1580);
_KB_DECLARE_TYPEINFO(UIElementAlignment, 0x1444C15C0);

#undef _KB_DECLARE_TYPEINFO
}
