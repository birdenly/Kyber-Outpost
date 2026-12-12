namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(AutoPlayerActionObjectiveEntity, 0x1444026F0);
_KB_DECLARE_TYPEINFO(AutoPlayerListenerEntity, 0x1444027C0);
_KB_DECLARE_TYPEINFO(AutoPlayerObjectiveEntityData, 0x144402280);
_KB_DECLARE_TYPEINFO(AutoPlayerMoveMode, 0x144402240);
_KB_DECLARE_TYPEINFO(AutoPlayerMoveObjectiveEntityData, 0x144402300);
_KB_DECLARE_TYPEINFO(AutoPlayerInteractObjectiveEntityData, 0x144402380);
_KB_DECLARE_TYPEINFO(AutoPlayerFollowObjectiveEntityData, 0x144402400);
_KB_DECLARE_TYPEINFO(AutoPlayerDefendObjectiveEntityData, 0x144402480);
_KB_DECLARE_TYPEINFO(AutoPlayerAttackObjectiveEntityData, 0x144402500);
_KB_DECLARE_TYPEINFO(AutoPlayerActionObjectiveEntityData, 0x144401480);
_KB_DECLARE_TYPEINFO(AutoPlayerSettingsEntityData, 0x144401500);
_KB_DECLARE_TYPEINFO(AutoPlayerSettingsChoice, 0x144401430);
_KB_DECLARE_TYPEINFO(AutoPlayerSettingsKind, 0x1444013F0);
_KB_DECLARE_TYPEINFO(AutoPlayerManagerEntityData, 0x144401580);
_KB_DECLARE_TYPEINFO(AutoPlayerEntityData, 0x144401600);
_KB_DECLARE_TYPEINFO(AutoPlayerSettings, 0x144401680);
_KB_DECLARE_TYPEINFO(ServerAutoPlayerSettingsEntity, 0x144401700);
_KB_DECLARE_TYPEINFO(ServerAutoPlayerManagerEntity, 0x1444017D0);
_KB_DECLARE_TYPEINFO(AutoPlayerObjectiveEntityBase, 0x1444018A0);
_KB_DECLARE_TYPEINFO(AutoPlayerMoveObjectiveEntity, 0x144401970);
_KB_DECLARE_TYPEINFO(AutoPlayerInteractObjectiveEntity, 0x144401A40);
_KB_DECLARE_TYPEINFO(AutoPlayerFollowObjectiveEntity, 0x144401B10);
_KB_DECLARE_TYPEINFO(AutoPlayerDefendObjectiveEntity, 0x144401BE0);
_KB_DECLARE_TYPEINFO(AutoPlayerAttackObjectiveEntity, 0x144401CB0);

#undef _KB_DECLARE_TYPEINFO
}
