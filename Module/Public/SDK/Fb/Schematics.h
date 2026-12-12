namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(SetVariableTypeInfoAsset, 0x1445D3A40);
_KB_DECLARE_TYPEINFO(GetVariableTypeInfoAsset, 0x1445D3AC0);
_KB_DECLARE_TYPEINFO(SchematicsUpdatePassAsset, 0x1445D3B40);
_KB_DECLARE_TYPEINFO(SchematicsBasePatchData, 0x1445D3BC0);
_KB_DECLARE_TYPEINFO(SchematicsBaseAsset, 0x1445D3C40);
_KB_DECLARE_TYPEINFO(SchematicsPatchData, 0x1445D3CC0);
_KB_DECLARE_TYPEINFO(SchematicsObserverPatch, 0x1445D3DC0);
_KB_DECLARE_TYPEINFO(SchematicsNestedPatch, 0x1445D3E10);
_KB_DECLARE_TYPEINFO(SchematicsParameterPatch, 0x1445D3E60);
_KB_DECLARE_TYPEINFO(SchematicsFieldPatch, 0x1445D3EB0);
_KB_DECLARE_TYPEINFO(ConstField, 0x1445D3F00);
_KB_DECLARE_TYPEINFO(AutoCreatedDispatcher, 0x1445D3F50);
_KB_DECLARE_TYPEINFO(AutoCreatedField, 0x1445D3FA0);
_KB_DECLARE_TYPEINFO(EventObserverEntry, 0x1445D3FF0);
_KB_DECLARE_TYPEINFO(SchematicsAsset, 0x1445D3D40);
_KB_DECLARE_TYPEINFO(SchematicsInstance, 0x1445D41C0);
_KB_DECLARE_TYPEINFO(SchematicsEventDispatcher, 0x1445D4040);
_KB_DECLARE_TYPEINFO(SchematicsContext, 0x1445D40C0);
_KB_DECLARE_TYPEINFO(SchematicsPipelineBuilder, 0x1445D4140);

#undef _KB_DECLARE_TYPEINFO
}
