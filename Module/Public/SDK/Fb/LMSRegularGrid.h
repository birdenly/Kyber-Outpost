namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(LMSRegularGridRescaleNodeFilteringMethod, 0x144591A70);
_KB_DECLARE_TYPEINFO(LMSRegularGridBindFlags, 0x144591AB0);
_KB_DECLARE_TYPEINFO(LMSRegularGridOutputAttributeMode, 0x144591AF0);
_KB_DECLARE_TYPEINFO(LMSRegularGridSegmentTargetSurfaceImpCpuArrayBase, 0x144591CB0);
_KB_DECLARE_TYPEINFO(LMSDynaPackRuntime, 0x144591B30);
_KB_DECLARE_TYPEINFO(LMSRegularGridRuntime, 0x144591BB0);
_KB_DECLARE_TYPEINFO(LMSRegularGridCodecRuntime, 0x144591F30);
_KB_DECLARE_TYPEINFO(LMSRegularGridSurfaceCpuArrayImpDecoderTemp, 0x144591D30);
_KB_DECLARE_TYPEINFO(LMSRegularGridSurfaceGpuTexture, 0x144591FB0);
_KB_DECLARE_TYPEINFO(LMSRegularGridSurfaceGpuBuffer, 0x144592030);
_KB_DECLARE_TYPEINFO(LMSRegularGridSurfaceCpuArray, 0x1445920B0);
_KB_DECLARE_TYPEINFO(LMSRegularGridSurface, 0x144592130);
_KB_DECLARE_TYPEINFO(LMSRegularGridCPUArray, 0x144591DB0);
_KB_DECLARE_TYPEINFO(LMSEffectsDataArray, 0x144591E30);
_KB_DECLARE_TYPEINFO(LMSRegularGridDefaultCodecRuntime, 0x144591C30);
_KB_DECLARE_TYPEINFO(LMSRegularGridVp6CodecRuntime, 0x144591EB0);

#undef _KB_DECLARE_TYPEINFO
}
