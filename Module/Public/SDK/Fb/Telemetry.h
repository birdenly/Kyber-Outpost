namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(TransactionalTelemetryHookEntity, 0x1445F4410);
_KB_DECLARE_TYPEINFO(TelemetryHookEntity, 0x1445F44E0);
_KB_DECLARE_TYPEINFO(TelemetryGenericHookEntity, 0x1445F45B0);
_KB_DECLARE_TYPEINFO(FixedStreamTelemetryHookEntity, 0x1445F4680);
_KB_DECLARE_TYPEINFO(TransactionalTelemetryStream, 0x1445F4290);
_KB_DECLARE_TYPEINFO(TelemetryStream, 0x1445F4310);
_KB_DECLARE_TYPEINFO(EventTelemetryStream, 0x1445F4390);
_KB_DECLARE_TYPEINFO(VarStreamTelemetryHookEntity, 0x1445F3CB0);

#undef _KB_DECLARE_TYPEINFO
}
