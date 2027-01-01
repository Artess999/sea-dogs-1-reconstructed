// reccmp catalogue for WS_EDITSTRING.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py: the two RECT_F helpers, the export, the two
// class destructors, the folded Entity base bodies, Init/Realize/f4/Layout,
// ProcessMessage, the three text helpers and slot 5.

// FUNCTION: WS_EDITSTRING 0x10001000 SYMBOL
// ?IsInside@RECT_F@@QAEKJJ@Z
// FUNCTION: WS_EDITSTRING 0x10001040 SYMBOL
// ?Floor@RECT_F@@QAEXXZ
// FUNCTION: WS_EDITSTRING 0x10001090 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z
// FUNCTION: WS_EDITSTRING 0x100010c0 SYMBOL
// ?Realize@Entity@@UAEJKJ@Z
// FUNCTION: WS_EDITSTRING 0x100010d0 SYMBOL
// ?Init@Entity@@UAEHPAX@Z
// FUNCTION: WS_EDITSTRING 0x100010e0 SYMBOL
// ?LoadState@Entity@@UAEKK@Z
// FUNCTION: WS_EDITSTRING 0x100010f0 SYMBOL
// ?ProcessMessage@Entity@@UAEJKKK@Z
// FUNCTION: WS_EDITSTRING 0x10001100 SYMBOL
// ??_GEntity@@UAEPAXI@Z
// FUNCTION: WS_EDITSTRING 0x10001120 SYMBOL
// ??_GWS_EDITSTRING@@UAEPAXI@Z
// FUNCTION: WS_EDITSTRING 0x10001170 SYMBOL
// ?Init@WS_EDITSTRING@@UAEHPAX@Z
// FUNCTION: WS_EDITSTRING 0x100012d0 SYMBOL
// ?Execute@WS_EDITSTRING@@UAEJK@Z
// FUNCTION: WS_EDITSTRING 0x100012f0 SYMBOL
// ?Realize@WS_EDITSTRING@@UAEJKJ@Z
// FUNCTION: WS_EDITSTRING 0x100015a0 SYMBOL
// ?Layout@WS_EDITSTRING@@QAEXXZ
// FUNCTION: WS_EDITSTRING 0x100016d0 SYMBOL
// ?ProcessMessage@WS_EDITSTRING@@UAEJPAE@Z
// FUNCTION: WS_EDITSTRING 0x10001ae0 SYMBOL
// ?AdjustScroll@WS_EDITSTRING@@QAEXXZ
// FUNCTION: WS_EDITSTRING 0x10001bc0 SYMBOL
// ?InsertChar@WS_EDITSTRING@@QAEXK@Z
// FUNCTION: WS_EDITSTRING 0x10001cc0 SYMBOL
// ?KeyPress@WS_EDITSTRING@@QAEXK@Z
// FUNCTION: WS_EDITSTRING 0x10001f30 SYMBOL
// ?ProcessMessage@WS_EDITSTRING@@UAEJKKK@Z

// LIBRARY: WS_EDITSTRING 0x10002060 SYMBOL
// _floor
// LIBRARY: WS_EDITSTRING 0x1000212f SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: WS_EDITSTRING 0x1000213d SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: WS_EDITSTRING 0x10002150 SYMBOL
// _strncpy
// LIBRARY: WS_EDITSTRING 0x1000224e SYMBOL
// __CRT_INIT@12
// LIBRARY: WS_EDITSTRING 0x10002306 SYMBOL
// __DllMainCRTStartup@12
// LIBRARY: WS_EDITSTRING 0x10003985 SYMBOL
// _DllMain@12
// LIBRARY: WS_EDITSTRING 0x100041d0 SYMBOL
// _strcpy
// LIBRARY: WS_EDITSTRING 0x100041e0 SYMBOL
// _strcat
// LIBRARY: WS_EDITSTRING 0x10004460 SYMBOL
// _memset
// LIBRARY: WS_EDITSTRING 0x100044c0 SYMBOL
// _memcpy
// LIBRARY: WS_EDITSTRING 0x10004800 SYMBOL
// _strlen

// STRING: WS_EDITSTRING 0x10008030
// "ws_background"
// STRING: WS_EDITSTRING 0x10008040
// "l"
// STRING: WS_EDITSTRING 0x10008044
// "|"
// STRING: WS_EDITSTRING 0x10008048
// "s"
// STRING: WS_EDITSTRING 0x1000804c
// "l"
// STRING: WS_EDITSTRING 0x10008050
// "f"
// STRING: WS_EDITSTRING 0x10008054
// "l"
// STRING: WS_EDITSTRING 0x10008058
// "s"
// STRING: WS_EDITSTRING 0x1000805c
// "s"
// STRING: WS_EDITSTRING 0x10008060
// "s"
// STRING: WS_EDITSTRING 0x10008064
// "s"
// GLOBAL: WS_EDITSTRING 0x10008900
void * g_widget;
// GLOBAL: WS_EDITSTRING 0x10008908
float g_rowHeight;

// VTABLE: WS_EDITSTRING 0x100070a8
class WS_EDITSTRING {};
// VTABLE: WS_EDITSTRING 0x100070cc
class Entity {};

// Not functions: 0x10001ab5 is 3 bytes of alignment padding (8d 49 00) before
// ProcessMessage(unsigned char *)'s 6-dword jump table at 0x10001ab8 and its
// 15-byte byte-index table at 0x10001ad0 (types 0x38c..0x39a), followed by a
// 0x90 byte at 0x10001adf and the AdjustScroll body 0x10001ae0..0x10001bb5
// plus 11 bytes of 0x90 padding to 0x10001bc0. 0x10001ed9 is 3 bytes of
// alignment padding before KeyPress's 9-dword jump table at 0x10001edc and its
// 39-byte byte-index table at 0x10001f00 (keys 0x08..0x2e), followed by 9 bytes
// of 0x90 padding to the ProcessMessage(dword,dword,dword) body at 0x10001f30.
