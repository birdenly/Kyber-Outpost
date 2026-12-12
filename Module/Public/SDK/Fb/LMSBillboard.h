namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(LinearMediaBillboardSettings, 0x14458E400);
_KB_DECLARE_TYPEINFO(LinearMediaBillboardClientEntityData, 0x14458E480);
_KB_DECLARE_TYPEINFO(LinearMediaBillboardOverrideFeedEntityData, 0x14458E500);
_KB_DECLARE_TYPEINFO(LinearMediaBillboardFeedEntityData, 0x14458E580);
_KB_DECLARE_TYPEINFO(LinearMediaLODCodes, 0x14458E6C0);
_KB_DECLARE_TYPEINFO(LinearMediaBillboardProviderEntityData, 0x14458E380);
_KB_DECLARE_TYPEINFO(LMSBillboardAsset, 0x14458E600);
_KB_DECLARE_TYPEINFO(LODDimension, 0x14458E710);
_KB_DECLARE_TYPEINFO(LinearMediaBillboardDefs, 0x14458E680);
_KB_DECLARE_TYPEINFO(LinearMediaBillboardProviderEntity, 0x14458E760);
_KB_DECLARE_TYPEINFO(LinearMediaBillboardOverrideFeedEntity, 0x14458E830);
_KB_DECLARE_TYPEINFO(LinearMediaBillboardFeedEntity, 0x14458E900);
_KB_DECLARE_TYPEINFO(LinearMediaBillboardClientEntity, 0x14458E9D0);

#undef _KB_DECLARE_TYPEINFO
}
