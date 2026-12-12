namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(ServerWingComponent, 0x14460C370);
_KB_DECLARE_TYPEINFO(ServerFlapComponent, 0x14460C3F0);
_KB_DECLARE_TYPEINFO(ClientWingComponent, 0x14460C470);
_KB_DECLARE_TYPEINFO(ClientFlapComponent, 0x14460C4F0);

#undef _KB_DECLARE_TYPEINFO
}
