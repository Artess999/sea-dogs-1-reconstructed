// reccmp catalogue for WS_VMENU.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py: the export, the derived overrides, the shared
// Entity base bodies in the 0x10007098/0x100070BC tables and the three static
// helpers (Floor, DrawList, Layout) that only the module calls.

// FUNCTION: WS_VMENU 0x10001000 SYMBOL
// ?Floor@RECT_F@@QAEXXZ
// FUNCTION: WS_VMENU 0x10001050 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z
// FUNCTION: WS_VMENU 0x10001080 SYMBOL
// ?ProcessMessage@Entity@@UAEJPAE@Z
// FUNCTION: WS_VMENU 0x10001090 SYMBOL
// ?Realize@Entity@@UAEJKJ@Z
// FUNCTION: WS_VMENU 0x100010a0 SYMBOL
// ??_GEntity@@UAEPAXI@Z
// FUNCTION: WS_VMENU 0x100010c0 SYMBOL
// ?Init@Entity@@UAEHPAX@Z
// FUNCTION: WS_VMENU 0x100010d0 SYMBOL
// ?ProcessMessage@Entity@@UAEJKKK@Z
// FUNCTION: WS_VMENU 0x100010e0 SYMBOL
// ?Init@WS_VMENU@@UAEHPAX@Z
// FUNCTION: WS_VMENU 0x100012a0 SYMBOL
// ?DrawList@WS_VMENU@@QAEXXZ
// FUNCTION: WS_VMENU 0x10001440 SYMBOL
// ?Realize@WS_VMENU@@UAEJKJ@Z
// FUNCTION: WS_VMENU 0x10001450 SYMBOL
// ?ProcessMessage@WS_VMENU@@UAEJPAE@Z
// FUNCTION: WS_VMENU 0x10001910 SYMBOL
// ?ProcessMessage@WS_VMENU@@UAEJKKK@Z
// FUNCTION: WS_VMENU 0x10001ac0 SYMBOL
// ?Layout@WS_VMENU@@QAEXJ@Z

// LIBRARY: WS_VMENU 0x10001cd8 SYMBOL
// __CRT_INIT@12
// LIBRARY: WS_VMENU 0x1000340f SYMBOL
// _DllMain@12
// LIBRARY: WS_VMENU 0x10001bf0 SYMBOL
// _floor
// LIBRARY: WS_VMENU 0x10001cbf SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: WS_VMENU 0x10001ccd SYMBOL
// ??3@YAXPAX@Z

// LIBRARY: WS_VMENU 0x10001d90 SYMBOL
// __DllMainCRTStartup@12

// LIBRARY: WS_VMENU 0x10003c50 SYMBOL
// _strcpy

// LIBRARY: WS_VMENU 0x10003c60 SYMBOL
// _strcat

// LIBRARY: WS_VMENU 0x10003ee0 SYMBOL
// _memset

// LIBRARY: WS_VMENU 0x10003f40 SYMBOL
// _memcpy

// LIBRARY: WS_VMENU 0x10004280 SYMBOL
// _strlen

// LIBRARY: WS_VMENU 0x10005310 SYMBOL
// _strncpy

// STRING: WS_VMENU 0x10008030
// "ws_background"
// STRING: WS_VMENU 0x10008040
// "ll"
// STRING: WS_VMENU 0x10008044
// "sline.tf"
// STRING: WS_VMENU 0x10008050
// "l"
// STRING: WS_VMENU 0x10008054
// "s"
// STRING: WS_VMENU 0x10008058
// "s"
// STRING: WS_VMENU 0x1000805c
// "s"
// STRING: WS_VMENU 0x10008060
// "s"
// STRING: WS_VMENU 0x10008064
// "ll"
// GLOBAL: WS_VMENU 0x10008900
void * g_widget;

// GLOBAL: WS_VMENU 0x100089c0
int __osver;
// GLOBAL: WS_VMENU 0x100089c4
int __winver;
// GLOBAL: WS_VMENU 0x100089c8
int __winmajor;
// GLOBAL: WS_VMENU 0x100089cc
int __winminor;
// GLOBAL: WS_VMENU 0x10008e5c
void * __pRawDllMain;

// VTABLE: WS_VMENU 0x10007098
class WS_VMENU {};
// VTABLE: WS_VMENU 0x100070bc
class Entity {};

// Not functions: the slot-5 switch data the dump leaves as a coverage gap.
// 0x100018e1..0x10001900 is the gap (3 filler bytes, then the jump table at
// 0x100018e4, 7 dwords), and the 14-byte index table sits at 0x10001900.




