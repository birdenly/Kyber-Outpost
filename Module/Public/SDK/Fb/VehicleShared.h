namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(FlapComponentData, 0x14460C6E0);
_KB_DECLARE_TYPEINFO(WingComponentData, 0x14460C760);

#undef _KB_DECLARE_TYPEINFO
}
