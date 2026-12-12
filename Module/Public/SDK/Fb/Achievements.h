namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(PresenceAchievementServiceData, 0x14473E380);
_KB_DECLARE_TYPEINFO(PresenceAchievementRequestMessageBase, 0x14473E500);
_KB_DECLARE_TYPEINFO(PresenceAchievementMessageBase, 0x14473E550);
_KB_DECLARE_TYPEINFO(Xb1AchievementsBackendData, 0x14473E400);
_KB_DECLARE_TYPEINFO(Ps4TrophyBackendData, 0x14473E480);
_KB_DECLARE_TYPEINFO(ClientAchievementService, 0x14473E620);
_KB_DECLARE_TYPEINFO(PresenceUpdateAchievementsRequestParameters, 0x14473E6A0);
_KB_DECLARE_TYPEINFO(PresenceUnlockAchievementsRequestParameters, 0x14473E5A0);

#undef _KB_DECLARE_TYPEINFO
}
