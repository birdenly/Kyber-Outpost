namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(InputSettings, 0x14458CD30);
_KB_DECLARE_TYPEINFO(ClientInputRemotePadChangedMessage, 0x14458D6F0);
_KB_DECLARE_TYPEINFO(ClientInputSettingsRefreshMessage, 0x14458D740);
_KB_DECLARE_TYPEINFO(ClientInputUnchangedInputMessage, 0x14458D790);
_KB_DECLARE_TYPEINFO(InputMessagesResetJoystickSimValuesMessage, 0x14458D7E0);
_KB_DECLARE_TYPEINFO(InputMessagesKeyboardLayoutChangedMessage, 0x14458D830);
_KB_DECLARE_TYPEINFO(InputMessagesSingleInputEventMessage, 0x14458D880);
_KB_DECLARE_TYPEINFO(InputGraph, 0x14458CDB0);
_KB_DECLARE_TYPEINFO(EntryInputActionNodePorts, 0x14458D8D0);
_KB_DECLARE_TYPEINFO(InputConceptNodePorts, 0x14458D920);
_KB_DECLARE_TYPEINFO(InputConceptToEntryInputActionMappings, 0x14458CE30);
_KB_DECLARE_TYPEINFO(InputConceptToEntryInputActionMappingStruct, 0x14458D970);
_KB_DECLARE_TYPEINFO(InputDeviceKeys, 0x14458CAF0);
_KB_DECLARE_TYPEINFO(CursorStyle, 0x14458D6B0);
_KB_DECLARE_TYPEINFO(InputDeviceMouseButtons, 0x14458CB30);
_KB_DECLARE_TYPEINFO(InputDeviceMotionControllerButtons, 0x14458CB70);
_KB_DECLARE_TYPEINFO(InputDeviceWheelButtons, 0x14458CBB0);
_KB_DECLARE_TYPEINFO(InputDevicePadButtons, 0x14458CBF0);
_KB_DECLARE_TYPEINFO(InputDeviceAxes, 0x14458CC30);
_KB_DECLARE_TYPEINFO(InputConfigurationAsset, 0x14458C320);
_KB_DECLARE_TYPEINFO(EditableActionMap, 0x14458D9C0);
_KB_DECLARE_TYPEINFO(InputActionMapsData, 0x14458CF30);
_KB_DECLARE_TYPEINFO(InputActionMapData, 0x14458CFB0);
_KB_DECLARE_TYPEINFO(InputActionsData, 0x14458D030);
_KB_DECLARE_TYPEINFO(MessageInputActionData, 0x14458D0B0);
_KB_DECLARE_TYPEINFO(MouseInputActionData, 0x14458D130);
_KB_DECLARE_TYPEINFO(KeyboardInputActionData, 0x14458D1B0);
_KB_DECLARE_TYPEINFO(WheelInputActionData, 0x14458D230);
_KB_DECLARE_TYPEINFO(VrInputActionData, 0x14458D2B0);
_KB_DECLARE_TYPEINFO(MotionControllerInputActionData, 0x14458D330);
_KB_DECLARE_TYPEINFO(JoystickInputActionData, 0x14458D3B0);
_KB_DECLARE_TYPEINFO(PadInputActionData, 0x14458D430);
_KB_DECLARE_TYPEINFO(AxesInputActionData, 0x14458D4B0);
_KB_DECLARE_TYPEINFO(InputActionData, 0x14458D530);
_KB_DECLARE_TYPEINFO(InputActionMapSlot, 0x14458CC70);
_KB_DECLARE_TYPEINFO(InputActionMapPlatform, 0x14458CCB0);
_KB_DECLARE_TYPEINFO(EntryInputActionBindingsData, 0x14458D5B0);
_KB_DECLARE_TYPEINFO(EntryInputActionBinding, 0x14458DA10);
_KB_DECLARE_TYPEINFO(EntryInputActionType, 0x14458CCF0);
_KB_DECLARE_TYPEINFO(EntryInputActionIndexPair, 0x14458DA60);
_KB_DECLARE_TYPEINFO(BaseInputSettings, 0x14458D630);

#undef _KB_DECLARE_TYPEINFO
}
