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
// ?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z
// FUNCTION: WS_VCHECK 0x100010a0 SYMBOL
// ?CreateState@Entity@@UAEKKK@Z
// FUNCTION: WS_VCHECK 0x100010b0 SYMBOL
// ?Init@Entity@@UAEKPAX@Z
// FUNCTION: WS_VCHECK 0x100010c0 SYMBOL
// ?f5@Entity@@UAEKKKK@Z
// FUNCTION: WS_VCHECK 0x100010d0 SYMBOL
// ?Delete@Entity@@UAEKK@Z
// FUNCTION: WS_VCHECK 0x100010f0 SYMBOL
// ?Init@WS_VCHECK@@UAEKPAX@Z
// FUNCTION: WS_VCHECK 0x10001320 SYMBOL
// ?DrawList@WS_VCHECK@@QAEXXZ
// FUNCTION: WS_VCHECK 0x100014c0 SYMBOL
// ?f4@WS_VCHECK@@UAEKKK@Z
// FUNCTION: WS_VCHECK 0x100014d0 SYMBOL
// ?ProcessMessage@WS_VCHECK@@UAEKPAUMESSAGE@@@Z
// FUNCTION: WS_VCHECK 0x10001a40 SYMBOL
// ?f5@WS_VCHECK@@UAEKKKK@Z
// FUNCTION: WS_VCHECK 0x10001af0 SYMBOL
// ?Layout@WS_VCHECK@@QAEXJ@Z

// LIBRARY: WS_VCHECK 0x10001c20 SYMBOL
// _floor
// LIBRARY: WS_VCHECK 0x10001cef SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: WS_VCHECK 0x10001cfd SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: WS_VCHECK 0x10001dc0 SYMBOL
// __DllMainCRTStartup@12

// GLOBAL: WS_VCHECK 0x10008980
void * g_widget;

// VTABLE: WS_VCHECK 0x10007098
class WS_VCHECK {};
// VTABLE: WS_VCHECK 0x100070bc
class Entity {};



