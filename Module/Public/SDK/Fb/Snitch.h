namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(SnitchSettings, 0x1445D5610);
_KB_DECLARE_TYPEINFO(LiveScoreboardProviderSettings, 0x1445D5690);
_KB_DECLARE_TYPEINFO(DistroProviderSettings, 0x1445D5710);
_KB_DECLARE_TYPEINFO(StatsDProviderSettings, 0x1445D5790);
_KB_DECLARE_TYPEINFO(ContactProviderSettings, 0x1445D5810);
_KB_DECLARE_TYPEINFO(LogTransmitterProviderSettings, 0x1445D5890);
_KB_DECLARE_TYPEINFO(LiveScoreboardProviderDisableMessage, 0x1445D5910);
_KB_DECLARE_TYPEINFO(LiveScoreboardProviderEnableMessage, 0x1445D5960);
_KB_DECLARE_TYPEINFO(MetricsProviderStringMetricMessage, 0x1445D59B0);
_KB_DECLARE_TYPEINFO(MetricsProviderCounterMetricMessage, 0x1445D5A00);
_KB_DECLARE_TYPEINFO(MetricsProviderGaugeMetricMessage, 0x1445D5A50);
_KB_DECLARE_TYPEINFO(MetricsProviderTagMetricMessage, 0x1445D5AA0);
_KB_DECLARE_TYPEINFO(SnitchSettingsUpdatedMessage, 0x1445D5AF0);

#undef _KB_DECLARE_TYPEINFO
}
