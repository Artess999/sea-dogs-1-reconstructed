// reccmp catalogue for FLAG.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py plus the folded Entity base bodies, the four
// vector helpers and the ProcessMessage switch data.

// FUNCTION: FLAG 0x10001000 SYMBOL
// ??0GAME_ENTITY@@QAE@XZ
// FUNCTION: FLAG 0x10001050 SYMBOL
// ?Realize@Entity@@UAEJKJ@Z
// FUNCTION: FLAG 0x10001060 SYMBOL
// ?Init@Entity@@UAEHPAX@Z
// FUNCTION: FLAG 0x10001070 SYMBOL
// ?LoadState@Entity@@UAEKK@Z
// FUNCTION: FLAG 0x10001080 SYMBOL
// ?ProcessMessage@Entity@@UAEJKKK@Z
// FUNCTION: FLAG 0x10001090 SYMBOL
// ??_GEntity@@UAEPAXI@Z
// FUNCTION: FLAG 0x100010b0 SYMBOL
// ?Init@GAME_ENTITY@@UAEHPAX@Z
// FUNCTION: FLAG 0x100010c0 SYMBOL
// ?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z
// FUNCTION: FLAG 0x10001110 SYMBOL
// ?SetValue@GAME_ENTITY@@UAEKKM@Z
// FUNCTION: FLAG 0x10001130 SYMBOL
// ?Execute@GAME_ENTITY@@UAEJK@Z
// FUNCTION: FLAG 0x10001140 SYMBOL
// ?Realize@GAME_ENTITY@@UAEJKJ@Z
// FUNCTION: FLAG 0x10001150 SYMBOL
// ?CreateEntity@@YAPAVEntity@@XZ
// FUNCTION: FLAG 0x10001180 SYMBOL
// ??_GFLAG@@UAEPAXI@Z
// FUNCTION: FLAG 0x100011e0 SYMBOL
// ?Init@FLAG@@UAEHPAX@Z
// FUNCTION: FLAG 0x100015f0 SYMBOL
// ?RebuildMesh@FLAG@@QAEXXZ
// FUNCTION: FLAG 0x10001800 SYMBOL
// ?Realize@FLAG@@UAEJKJ@Z
// FUNCTION: FLAG 0x100018f0 SYMBOL
// ?Render@FLAG@@QAEHKK@Z
// FUNCTION: FLAG 0x100032b0 SYMBOL
// ?FLAG_AddVectors@@YIAAUFLAG_VEC4@@AAU1@ABU1@1@Z
// FUNCTION: FLAG 0x10003310 SYMBOL
// ??0FLAG_VEC4@@QAE@NNNN@Z
// FUNCTION: FLAG 0x10003350 SYMBOL
// ??4FLAG_VEC4@@QAEAAU0@ABU0@@Z
// FUNCTION: FLAG 0x10003390 SYMBOL
// ??0FLAG_POINT@@QAE@NNN@Z
// FUNCTION: FLAG 0x100033d0 SYMBOL
// ??0FLAG_DIRECTION@@QAE@NNN@Z
// FUNCTION: FLAG 0x10003410 SYMBOL
// ?UpdateWave@FLAG@@QAEXK@Z
// FUNCTION: FLAG 0x10003530 SYMBOL
// ?ProcessMessage@FLAG@@UAEJPAE@Z

// LIBRARY: FLAG 0x100036e0 SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: FLAG 0x100036eb SYMBOL
// __fpmath
// LIBRARY: FLAG 0x10003703 SYMBOL
// __cfltcvt_init
// LIBRARY: FLAG 0x1000373b SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: FLAG 0x1000374c SYMBOL
// __ftol
// LIBRARY: FLAG 0x10003773 SYMBOL
// _rand
// LIBRARY: FLAG 0x100037a0 SYMBOL
// __CIpow
// LIBRARY: FLAG 0x100037b9 SYMBOL
// _pow
// LIBRARY: FLAG 0x100039bd SYMBOL
// __CRT_INIT@12
// LIBRARY: FLAG 0x10003a75 SYMBOL
// __DllMainCRTStartup@12
// LIBRARY: FLAG 0x10003b45 SYMBOL
// _free
// LIBRARY: FLAG 0x10004028 SYMBOL
// _malloc
// LIBRARY: FLAG 0x1000403a SYMBOL
// __nh_malloc
// LIBRARY: FLAG 0x10004066 SYMBOL
// __heap_alloc
// LIBRARY: FLAG 0x100062d0 SYMBOL
// _memset

// Coverage gaps documented for the structural audit:
// 0x10001179..0x100011e0 is alignment padding plus the FLAG scalar deleting
// destructor at 0x10001180 (already catalogued as ??_GFLAG).
// 0x100036af..0x10003703 is alignment padding, the ProcessMessage switch jump
// table 0x100036b0 and the 16-byte case table 0x100036c8; neither is a body.
// 0x1000409c..0x100040b1 is a CRT region gap before the library body
// 0x100040a0 (fFYTOX, outside the module range).

// GLOBAL: FLAG 0x1000b030
float g_waveBase;
// STRING: FLAG 0x1000b034
// "coordinator"
// STRING: FLAG 0x1000b040
// "coordinator"

// VTABLE: FLAG 0x1000a0a0
// class GAME_ENTITY {};
// VTABLE: FLAG 0x1000a0cc
// class Entity {};
// VTABLE: FLAG 0x1000a0f0
// class FLAG {};
