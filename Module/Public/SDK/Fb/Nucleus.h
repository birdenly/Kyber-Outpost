namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(NucleusPlatformConfiguration, 0x144593060);
_KB_DECLARE_TYPEINFO(NucleusCloseBrowserMessage, 0x1445930B0);
_KB_DECLARE_TYPEINFO(NucleusGetLoginStatusMessageBase, 0x144593100);
_KB_DECLARE_TYPEINFO(NucleusResponseLoginUIMessageBase, 0x144593150);
_KB_DECLARE_TYPEINFO(NucleusResponseMessageBase, 0x1445931A0);
_KB_DECLARE_TYPEINFO(NucleusRequestAuthCodeMessageBase, 0x1445931F0);
_KB_DECLARE_TYPEINFO(NucleusRequestLogoutMessageBase, 0x144593240);
_KB_DECLARE_TYPEINFO(NucleusRequestLoginMessageBase, 0x144593290);
_KB_DECLARE_TYPEINFO(NucleusAsyncRequestType, 0x144593020);

#undef _KB_DECLARE_TYPEINFO
}
