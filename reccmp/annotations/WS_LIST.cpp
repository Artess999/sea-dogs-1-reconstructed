// reccmp catalogue for WS_LIST.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py and the raw vtable layout: the export, the
// RECT_F helpers, the derived WS_LIST bodies, the folded Entity base bodies and
// the four scroll/selection helpers. 0x10001db0 is the ProcessMessage switch
// data, not a body; the real slot-5 body starts at 0x10001dd0.

// FUNCTION: WS_LIST 0x10001000 SYMBOL
// ?Offset@RECT_F@@QAEXMM@Z
// FUNCTION: WS_LIST 0x10001030 SYMBOL
// ?Floor@RECT_F@@QAEXXZ
// FUNCTION: WS_LIST 0x10001080 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z
// FUNCTION: WS_LIST 0x100010c0 SYMBOL
// ?ProcessMessage@Entity@@UAEKPAE@Z
// FUNCTION: WS_LIST 0x100010d0 SYMBOL
// ??_GWS_LIST@@UAEPAXI@Z
// FUNCTION: WS_LIST 0x10001120 SYMBOL
// ?Init@Entity@@UAEKPAX@Z
// FUNCTION: WS_LIST 0x10001130 SYMBOL
// ?CreateState@Entity@@UAEKKK@Z
// FUNCTION: WS_LIST 0x10001140 SYMBOL
// ?ProcessMessage@Entity@@UAEKKKK@Z
// FUNCTION: WS_LIST 0x10001150 SYMBOL
// ??_GEntity@@UAEPAXI@Z
// FUNCTION: WS_LIST 0x10001170 SYMBOL
// ?Init@WS_LIST@@UAEKPAX@Z
// FUNCTION: WS_LIST 0x100014c0 SYMBOL
// ?Draw@WS_LIST@@QAEXXZ
// FUNCTION: WS_LIST 0x10001720 SYMBOL
// ?Realize@WS_LIST@@UAEKKK@Z
// FUNCTION: WS_LIST 0x100018a0 SYMBOL
// ?ProcessMessage@WS_LIST@@UAEKPAE@Z
// FUNCTION: WS_LIST 0x10001dd0 SYMBOL
// ?ProcessMessage@WS_LIST@@UAEKKKK@Z
// FUNCTION: WS_LIST 0x10002530 SYMBOL
// ?UpdateHoverFace@WS_LIST@@QAEXJ@Z
// FUNCTION: WS_LIST 0x10002610 SYMBOL
// ?UpdateSelectedFace@WS_LIST@@QAEXJ@Z
// FUNCTION: WS_LIST 0x100026f0 SYMBOL
// ?LayoutArrows@WS_LIST@@QAEXXZ
// FUNCTION: WS_LIST 0x10002840 SYMBOL
// ?DrawArrows@WS_LIST@@QAEXXZ

// LIBRARY: WS_LIST 0x10002960 SYMBOL
// _floor
// LIBRARY: WS_LIST 0x10002a2f SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: WS_LIST 0x10002a3d SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: WS_LIST 0x10002a48 SYMBOL
// __ftol
// LIBRARY: WS_LIST 0x10002a6f SYMBOL
// __CRT_INIT@12
// LIBRARY: WS_LIST 0x10002b27 SYMBOL
// __DllMainCRTStartup@12
// LIBRARY: WS_LIST 0x100041a6 SYMBOL
// _DllMain@12
// LIBRARY: WS_LIST 0x10004c80 SYMBOL
// _memset
// LIBRARY: WS_LIST 0x10004ce0 SYMBOL
// _memcpy
// LIBRARY: WS_LIST 0x10005020 SYMBOL
// _strlen

// GLOBAL: WS_LIST 0x10009030
char g_wsBackground[14];
// GLOBAL: WS_LIST 0x10009040
char g_ll[3];
// GLOBAL: WS_LIST 0x10009044
char g_slineTf[9];
// GLOBAL: WS_LIST 0x10009050
char g_slineGrayTf[14];
// GLOBAL: WS_LIST 0x10009060
char g_arrowUpTf[12];
// GLOBAL: WS_LIST 0x1000906c
char g_arrowDnTf[12];
// GLOBAL: WS_LIST 0x10009078
char g_l398[2];
// GLOBAL: WS_LIST 0x1000907c
char g_l385[2];
// GLOBAL: WS_LIST 0x10009080
char g_lls38D[4];
// GLOBAL: WS_LIST 0x10009084
char g_s387[2];
// GLOBAL: WS_LIST 0x10009088
char g_s388[2];
// GLOBAL: WS_LIST 0x1000908c
char g_lls396[4];
// GLOBAL: WS_LIST 0x10009090
char g_l394[2];
// GLOBAL: WS_LIST 0x10009094
char g_llsHover[4];
// GLOBAL: WS_LIST 0x10009098
char g_l397[2];

// VTABLE: WS_LIST 0x100080a8
class WS_LIST {};
// VTABLE: WS_LIST 0x100080cc
class Entity {};

// Not functions: 0x10001db0 is ProcessMessage's 20-byte byte-index switch
// table with its nine-dword jump table at 0x10001d8c; the slot-5 body starts at
// 0x10001dd0 after the NOP alignment.

