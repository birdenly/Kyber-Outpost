namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(StaticMorphEntityData, 0x1445360E0);
_KB_DECLARE_TYPEINFO(StaticMorphSaveGameStorageEntityData, 0x144536160);
_KB_DECLARE_TYPEINFO(StaticMorphStorageEntityData, 0x1445361E0);
_KB_DECLARE_TYPEINFO(StaticMorphBlendEntityData, 0x144536260);
_KB_DECLARE_TYPEINFO(StoredStaticMorphComponentData, 0x1445362E0);
_KB_DECLARE_TYPEINFO(StoredStaticMorphPreset, 0x1445364E0);
_KB_DECLARE_TYPEINFO(StoredStaticMorphBaseComponentData, 0x144535F60);
_KB_DECLARE_TYPEINFO(StaticMorphGeneratorComponentData, 0x144535FE0);
_KB_DECLARE_TYPEINFO(StaticMorphComponentData, 0x144536360);
_KB_DECLARE_TYPEINFO(ServerStaticMorphSaveGameStorageEntity, 0x1445365B0);
_KB_DECLARE_TYPEINFO(ClientStoredStaticMorphComponent, 0x1445363E0);
_KB_DECLARE_TYPEINFO(ClientStoredStaticMorphBaseComponent, 0x144536530);
_KB_DECLARE_TYPEINFO(ClientStaticMorphStorageEntity, 0x144536680);
_KB_DECLARE_TYPEINFO(ClientStaticMorphSaveGameStorageEntity, 0x144536750);
_KB_DECLARE_TYPEINFO(ClientStaticMorphGeneratorComponent, 0x144536060);
_KB_DECLARE_TYPEINFO(ClientStaticMorphComponent, 0x144536460);
_KB_DECLARE_TYPEINFO(ClientStaticMorphBlendEntity, 0x144536820);

#undef _KB_DECLARE_TYPEINFO
}
