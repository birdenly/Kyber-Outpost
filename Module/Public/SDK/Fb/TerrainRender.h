namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(MeshScatteringTree, 0x144545990);
_KB_DECLARE_TYPEINFO(DisplacementTextureTree, 0x144545A10);
_KB_DECLARE_TYPEINFO(VisualTerrainSettings, 0x1445457A0);
_KB_DECLARE_TYPEINFO(TerrainRenderMode, 0x144545760);
_KB_DECLARE_TYPEINFO(VisualTerrain, 0x1445454C0);
_KB_DECLARE_TYPEINFO(TerrainLayerCombinations, 0x1445453C0);
_KB_DECLARE_TYPEINFO(TerrainDecals, 0x144545440);
_KB_DECLARE_TYPEINFO(IVisualTerrain, 0x144545540);
_KB_DECLARE_TYPEINFO(TerrainTextureTree, 0x1445455C0);

#undef _KB_DECLARE_TYPEINFO
}
