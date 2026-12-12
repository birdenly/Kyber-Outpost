namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(MovieEntityData, 0x1445377F0);
_KB_DECLARE_TYPEINFO(ClientMovieEntity, 0x144537870);

#undef _KB_DECLARE_TYPEINFO
}
