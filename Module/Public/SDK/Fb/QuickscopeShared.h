namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(QuickscopeControlEntityData, 0x1445B09F0);
_KB_DECLARE_TYPEINFO(QuickscopeTest, 0x1445B0A70);
_KB_DECLARE_TYPEINFO(QuickscopeBudgetsAsset, 0x1445B0AF0);
_KB_DECLARE_TYPEINFO(QuickscopeBudgetEntry, 0x1445B0C70);
_KB_DECLARE_TYPEINFO(QuickscopePlatformValue, 0x1445B0CC0);
_KB_DECLARE_TYPEINFO(QuickscopePlatform, 0x1445B0930);
_KB_DECLARE_TYPEINFO(QuickscopeCategoriesAsset, 0x1445B0B70);
_KB_DECLARE_TYPEINFO(QuickscopeCategory, 0x1445B0D10);
_KB_DECLARE_TYPEINFO(QuickscopeLevelData, 0x1445B0BF0);
_KB_DECLARE_TYPEINFO(QuickscopeProcessorType, 0x1445B0970);
_KB_DECLARE_TYPEINFO(QuickscopeFrameType, 0x1445B09B0);

#undef _KB_DECLARE_TYPEINFO
}
