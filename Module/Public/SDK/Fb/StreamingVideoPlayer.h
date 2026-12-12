namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(StreamingVideoDynamicState, 0x1445F38F0);
_KB_DECLARE_TYPEINFO(StreamingVideoStaticState, 0x1445F3940);
_KB_DECLARE_TYPEINFO(StreamingVideoHandle, 0x1445F3990);
_KB_DECLARE_TYPEINFO(StreamingVideoPlayerEntity, 0x1445F39E0);

#undef _KB_DECLARE_TYPEINFO
}
