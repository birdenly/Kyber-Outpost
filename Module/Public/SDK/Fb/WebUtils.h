namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(URLConfigData, 0x144618560);
_KB_DECLARE_TYPEINFO(WebUtilsEnvironment, 0x144618520);

#undef _KB_DECLARE_TYPEINFO
}
