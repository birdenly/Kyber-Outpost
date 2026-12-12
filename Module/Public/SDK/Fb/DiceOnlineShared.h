namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(DiceOnlineSettings, 0x14444B1B0);
_KB_DECLARE_TYPEINFO(DiceOnlineLogLevelT, 0x14444B170);
_KB_DECLARE_TYPEINFO(AwardGroup, 0x14444B230);
_KB_DECLARE_TYPEINFO(StarLevelCategory, 0x14444B270);
_KB_DECLARE_TYPEINFO(WSClass, 0x14444B2B0);
_KB_DECLARE_TYPEINFO(InventoryProgress, 0x14444B2F0);
_KB_DECLARE_TYPEINFO(OnlineItemType, 0x14444B330);
_KB_DECLARE_TYPEINFO(VirtualCurrency, 0x14444B370);
_KB_DECLARE_TYPEINFO(RarityType, 0x14444B3B0);

#undef _KB_DECLARE_TYPEINFO
}
