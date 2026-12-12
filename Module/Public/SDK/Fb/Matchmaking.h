namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(PresenceMatchmakingServiceData, 0x144742360);
_KB_DECLARE_TYPEINFO(PresenceMatchmakerMessageBase, 0x1447423E0);
_KB_DECLARE_TYPEINFO(PresenceMatchmakingRequestMessageBase, 0x144742430);
_KB_DECLARE_TYPEINFO(ClientMatchmakingService, 0x144742480);

#undef _KB_DECLARE_TYPEINFO
}
