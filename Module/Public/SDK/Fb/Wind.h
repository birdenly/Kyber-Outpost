namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(Baked3DAs2x2DTexWindForceBase, 0x144549570);
_KB_DECLARE_TYPEINFO(ConeWindForceBase, 0x1445495C0);
_KB_DECLARE_TYPEINFO(SphereWindForceBase, 0x144549610);
_KB_DECLARE_TYPEINFO(LocalWindForce, 0x144549660);
_KB_DECLARE_TYPEINFO(DirectionWindForceBase, 0x1445496B0);
_KB_DECLARE_TYPEINFO(LocalWindForceGroup, 0x1445494F0);
_KB_DECLARE_TYPEINFO(LocalWindForceType, 0x144549530);

#undef _KB_DECLARE_TYPEINFO
}
