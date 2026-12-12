namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(LocalizationLanguageChangedMessage, 0x14458A700);
_KB_DECLARE_TYPEINFO(FsUITextDatabase, 0x14458A600);
_KB_DECLARE_TYPEINFO(FsLocalizationAsset, 0x14458A680);

#undef _KB_DECLARE_TYPEINFO
}
