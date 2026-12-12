namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(OriginSettings, 0x14459DB90);
_KB_DECLARE_TYPEINFO(OriginCoreNotAvailableMessage, 0x14459DC10);
_KB_DECLARE_TYPEINFO(OriginNotLoadedMessage, 0x14459DC60);
_KB_DECLARE_TYPEINFO(OriginOnlineMessage, 0x14459DCB0);
_KB_DECLARE_TYPEINFO(OriginResponseMessageBase, 0x14459DD00);
_KB_DECLARE_TYPEINFO(OriginRequestMessageBase, 0x14459DD50);
_KB_DECLARE_TYPEINFO(OriginJoinableMessageBase, 0x14459DDA0);
_KB_DECLARE_TYPEINFO(OriginErrorMessage, 0x14459DDF0);

#undef _KB_DECLARE_TYPEINFO
}
