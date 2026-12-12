namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(PresenceOverlayServiceData, 0x1447404B0);
_KB_DECLARE_TYPEINFO(PresenceOverlayRequestMessageBase, 0x144740530);
_KB_DECLARE_TYPEINFO(PresenceOverlayMessageBase, 0x144740580);
_KB_DECLARE_TYPEINFO(PresenceShowInviteUIRequestParameters, 0x1447405D0);
_KB_DECLARE_TYPEINFO(PresenceDisplayFriendRequestDialogRequestParameters, 0x144740650);
_KB_DECLARE_TYPEINFO(PresenceDisplayFriendsDialogRequestParameters, 0x1447406D0);
_KB_DECLARE_TYPEINFO(PresenceDisplayUserProfileRequestParameters, 0x144740750);
_KB_DECLARE_TYPEINFO(ClientOverlayService, 0x1447407D0);

#undef _KB_DECLARE_TYPEINFO
}
