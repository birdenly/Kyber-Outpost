namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(MonitorNodeConfigData, 0x144400730);
_KB_DECLARE_TYPEINFO(MonitorNodeData, 0x1444007B0);
_KB_DECLARE_TYPEINFO(MonitoredNodeMetaData, 0x1444008F0);
_KB_DECLARE_TYPEINFO(MonitoredNodePortMetaData, 0x144400940);
_KB_DECLARE_TYPEINFO(MonitoredNodePortType, 0x144400830);
_KB_DECLARE_TYPEINFO(MonitoringSortType, 0x144400870);
_KB_DECLARE_TYPEINFO(DebugRenderingSelection, 0x1444008B0);

#undef _KB_DECLARE_TYPEINFO
}
