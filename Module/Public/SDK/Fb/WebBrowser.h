namespace Kyber
{
class TypeInfo;
#define _KB_DECLARE_TYPEINFO(type, addr) inline const TypeInfo* typeInfo_##type = (const TypeInfo*)addr

_KB_DECLARE_TYPEINFO(LevelWebBrowserDescriptionComponent, 0x144617F30);
_KB_DECLARE_TYPEINFO(WebBrowserSettings, 0x144617FB0);
_KB_DECLARE_TYPEINFO(UIWebViewNotificationErrorMessage, 0x1446181F0);
_KB_DECLARE_TYPEINFO(WebViewError, 0x1446181B0);
_KB_DECLARE_TYPEINFO(UIWebViewNotificationUrlChangedMessage, 0x144618240);
_KB_DECLARE_TYPEINFO(UIWebViewRequestCloseViewMessage, 0x144618290);
_KB_DECLARE_TYPEINFO(UIWebViewRequestViewPageMessage, 0x1446182E0);
_KB_DECLARE_TYPEINFO(UIWebViewWidgetData, 0x144618030);
_KB_DECLARE_TYPEINFO(WebBrowserBundleAsset, 0x1446180B0);
_KB_DECLARE_TYPEINFO(WebBrowserLocalURLAsset, 0x144618130);
_KB_DECLARE_TYPEINFO(UIWebViewWidget, 0x144618330);

#undef _KB_DECLARE_TYPEINFO
}
