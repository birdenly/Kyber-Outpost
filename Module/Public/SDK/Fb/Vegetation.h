namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(VegetationSystemSettings, 0x144548C90);
_KB_DECLARE_TYPEINFO(VegetationTreeBreakNodeState, 0x144548E10);
_KB_DECLARE_TYPEINFO(VegetationTreeBreakNodeDestruction, 0x144548E60);
_KB_DECLARE_TYPEINFO(VegetationTreeEntityData, 0x144548D10);
_KB_DECLARE_TYPEINFO(VegetationEffectSlot, 0x144548C40);
_KB_DECLARE_TYPEINFO(VegetationBaseEntityData, 0x144548D90);
_KB_DECLARE_TYPEINFO(VegetationTreeEntity, 0x144548EB0);
_KB_DECLARE_TYPEINFO(ServerVegetationTreeEntity, 0x144548F80);
_KB_DECLARE_TYPEINFO(ClientVegetationTreeEntity, 0x144549050);

#undef _KB_DECLARE_TYPEINFO
}
