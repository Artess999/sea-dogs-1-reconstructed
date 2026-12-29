// reccmp catalogue for WS_VCHECK.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py: the export, the derived overrides, the shared
// Entity base bodies in the 0x10007098/0x100070BC tables and the three static
// helpers (Floor, DrawList, Layout) that only the module calls.

// FUNCTION: WS_VCHECK 0x10001000 SYMBOL
// ?Floor@RECT_F@@QAEXXZ
// FUNCTION: WS_VCHECK 0x10001050 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z
// FUNCTION: WS_VCHECK 0x10001090 SYMBOL
// ?ProcessMessage@Entity@@UAEJPAE@Z
// FUNCTION: WS_VCHECK 0x100010a0 SYMBOL
// ?Realize@Entity@@UAEJKJ@Z
// FUNCTION: WS_VCHECK 0x100010b0 SYMBOL
// ?Init@Entity@@UAEHPAX@Z
// FUNCTION: WS_VCHECK 0x100010c0 SYMBOL
// ?ProcessMessage@Entity@@UAEJKKK@Z
// FUNCTION: WS_VCHECK 0x100010d0 SYMBOL
// ??_GEntity@@UAEPAXI@Z
// FUNCTION: WS_VCHECK 0x100010f0 SYMBOL
// ?Init@WS_VCHECK@@UAEHPAX@Z
// FUNCTION: WS_VCHECK 0x10001320 SYMBOL
// ?DrawList@WS_VCHECK@@QAEXXZ
// FUNCTION: WS_VCHECK 0x100014c0 SYMBOL
// ?Realize@WS_VCHECK@@UAEJKJ@Z
// FUNCTION: WS_VCHECK 0x100014d0 SYMBOL
// ?ProcessMessage@WS_VCHECK@@UAEJPAE@Z
// FUNCTION: WS_VCHECK 0x10001a40 SYMBOL
// ?ProcessMessage@WS_VCHECK@@UAEJKKK@Z
// FUNCTION: WS_VCHECK 0x10001af0 SYMBOL
// ?Layout@WS_VCHECK@@QAEXJ@Z

// LIBRARY: WS_VCHECK 0x10001d08 SYMBOL
// __CRT_INIT@12
// LIBRARY: WS_VCHECK 0x1000343f SYMBOL
// _DllMain@12
// LIBRARY: WS_VCHECK 0x10001c20 SYMBOL
// _floor
// LIBRARY: WS_VCHECK 0x10001cef SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: WS_VCHECK 0x10001cfd SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: WS_VCHECK 0x10001dc0 SYMBOL
// __DllMainCRTStartup@12

// LIBRARY: WS_VCHECK 0x10003c80 SYMBOL
// _strcpy

// LIBRARY: WS_VCHECK 0x10003c90 SYMBOL
// _strcat

// LIBRARY: WS_VCHECK 0x10003f10 SYMBOL
// _memset

// LIBRARY: WS_VCHECK 0x10003f70 SYMBOL
// _memcpy

// LIBRARY: WS_VCHECK 0x100042b0 SYMBOL
// _strlen

// LIBRARY: WS_VCHECK 0x10005340 SYMBOL
// _strncpy

// STRING: WS_VCHECK 0x10008030
// "ws_background"
// STRING: WS_VCHECK 0x10008040
// "sle\\_font_workv2.tff"
// STRING: WS_VCHECK 0x10008058
// "sle\\font12_black.tf"
// STRING: WS_VCHECK 0x1000806c
// "sle\\_font_workv2.tff"
// STRING: WS_VCHECK 0x10008084
// "sle\\font12_gray.tf"
// STRING: WS_VCHECK 0x10008098
// "ll"
// STRING: WS_VCHECK 0x1000809c
// "cloud843.tf"
// STRING: WS_VCHECK 0x100080a8
// "sle\\medium_fon.tf"
// STRING: WS_VCHECK 0x100080bc
// "sline.tf"
// STRING: WS_VCHECK 0x100080c8
// "lsl"
// STRING: WS_VCHECK 0x100080cc
// "l"
// STRING: WS_VCHECK 0x100080d0
// "s"
// STRING: WS_VCHECK 0x100080d4
// "s"
// STRING: WS_VCHECK 0x100080d8
// "s"
// STRING: WS_VCHECK 0x100080dc
// "s"
// GLOBAL: WS_VCHECK 0x10008980
void * g_widget;

// GLOBAL: WS_VCHECK 0x100089c0
int __osver;
// GLOBAL: WS_VCHECK 0x100089c4
int __winver;
// GLOBAL: WS_VCHECK 0x100089c8
int __winmajor;
// GLOBAL: WS_VCHECK 0x100089cc
int __winminor;
// GLOBAL: WS_VCHECK 0x10008edc
void * __pRawDllMain;

// VTABLE: WS_VCHECK 0x10007098
class WS_VCHECK {};
// VTABLE: WS_VCHECK 0x100070bc
class Entity {};



