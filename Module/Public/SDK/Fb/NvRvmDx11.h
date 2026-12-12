namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(Dx11NvDrawStateFTInstructionFactory, 0x144593AB0);
_KB_DECLARE_TYPEINFO(Dx11NvViewStateFTInstructionFactory, 0x144593B30);
_KB_DECLARE_TYPEINFO(Dx11NvDrawStateDepthInstructionFactory, 0x144593BB0);
_KB_DECLARE_TYPEINFO(Dx11NvViewStateDepthInstructionFactory, 0x144593C30);
_KB_DECLARE_TYPEINFO(RvmSerializedDb_ns_Dx11NvViewStateDepthInstructionData, 0x143FEB2F0);
_KB_DECLARE_TYPEINFO(RvmSerializedDb_ns_Dx11NvDrawStateInstructionData, 0x143FEB220);
_KB_DECLARE_TYPEINFO(RvmSerializedDb_ns_Dx11NvViewStateInstructionData, 0x143FEB150);
_KB_DECLARE_TYPEINFO(Dx11NvRvmBackendConfig, 0x1445939B0);
_KB_DECLARE_TYPEINFO(Dx11NvRvmDatabaseLoader, 0x144593CB0);
_KB_DECLARE_TYPEINFO(Dx11NvRvmDatabase, 0x144593A30);

#undef _KB_DECLARE_TYPEINFO
}
