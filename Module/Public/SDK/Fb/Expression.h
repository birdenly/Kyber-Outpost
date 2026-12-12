namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(ExpressionConstantEmptyArrayPatch, 0x14458A100);
_KB_DECLARE_TYPEINFO(ExpressionConstantReferencePatch, 0x14458A150);
_KB_DECLARE_TYPEINFO(ExpressionNopPatch, 0x14458A1A0);
_KB_DECLARE_TYPEINFO(ExpressionStateData, 0x14458A1F0);
_KB_DECLARE_TYPEINFO(ExpressionPropertyData, 0x14458A240);
_KB_DECLARE_TYPEINFO(ExpressionPortData, 0x14458A290);
_KB_DECLARE_TYPEINFO(ExpressionPortDirection, 0x144589FC0);
_KB_DECLARE_TYPEINFO(ExpressionNodeGraphData, 0x14458A000);
_KB_DECLARE_TYPEINFO(ReferencedType, 0x14458A2E0);
_KB_DECLARE_TYPEINFO(ExpressionFunctionTypeInfoAsset, 0x14458A080);
_KB_DECLARE_TYPEINFO(SerializedExpressionNodeGraph, 0x14458A330);
_KB_DECLARE_TYPEINFO(ExpressionRuntimeContext, 0x14458A3B0);

#undef _KB_DECLARE_TYPEINFO
}
