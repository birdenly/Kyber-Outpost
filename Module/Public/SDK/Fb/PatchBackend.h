namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(LiveContentUpdateSettings, 0x14459EDE0);
_KB_DECLARE_TYPEINFO(LCUServiceMessageProgressMessage, 0x14459EEE0);
_KB_DECLARE_TYPEINFO(LCUServiceMessageStateChangedMessage, 0x14459EF30);
_KB_DECLARE_TYPEINFO(LCUEntityData, 0x14459EE60);
_KB_DECLARE_TYPEINFO(ClientLCUEntity, 0x14459EF80);

#undef _KB_DECLARE_TYPEINFO
}
