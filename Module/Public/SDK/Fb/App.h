namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(InputConfiguration, 0x1443FFE40);
_KB_DECLARE_TYPEINFO(InputSet, 0x1443FFEC0);
_KB_DECLARE_TYPEINFO(InputBinding, 0x1443FFF40);
_KB_DECLARE_TYPEINFO(WindowSettings, 0x1443FFFC0);
_KB_DECLARE_TYPEINFO(ApplicationWindowFullscreenRequestMessage, 0x1444000C0);
_KB_DECLARE_TYPEINFO(ApplicationWindowResizeEndMessage, 0x144400110);
_KB_DECLARE_TYPEINFO(ApplicationWindowStyleChangedMessage, 0x144400160);
_KB_DECLARE_TYPEINFO(ApplicationWindowClosedMessage, 0x1444001B0);
_KB_DECLARE_TYPEINFO(ApplicationWindowCreatedMessage, 0x144400200);
_KB_DECLARE_TYPEINFO(WindowFullscreenMode, 0x144400040);
_KB_DECLARE_TYPEINFO(WindowResizeType, 0x144400080);
_KB_DECLARE_TYPEINFO(Window, 0x1444002D0);
_KB_DECLARE_TYPEINFO(Win32Window, 0x144400250);

#undef _KB_DECLARE_TYPEINFO
}
