// reccmp catalogue for Rain.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py: the export, the RAIN_BASE/RAIN class functions
// in the 0x10007098 and 0x100070e8 tables, and the shared Entity base bodies
// in the 0x100070c4 table. The nullsub at 0x10001b40 is the compiler-generated
// destructor of the local static draw buffer.

// FUNCTION: Rain 0x10001000 SYMBOL
// ??0RAIN_BASE@@QAE@XZ
// FUNCTION: Rain 0x10001050 SYMBOL
// ?Init@Entity@@UAEKPAX@Z
// FUNCTION: Rain 0x10001060 SYMBOL
// ?Realize@Entity@@UAEKKK@Z
// FUNCTION: Rain 0x10001070 SYMBOL
// ?ProcessMessage@Entity@@UAEKPAE@Z
// FUNCTION: Rain 0x10001080 SYMBOL
// ?ProcessMessage@Entity@@UAEKKKK@Z
// FUNCTION: Rain 0x10001090 SYMBOL
// ??_ERAIN_BASE@@UAEPAXI@Z
// FUNCTION: Rain 0x100010b0 SYMBOL
// ?Init@RAIN_BASE@@UAEKPAX@Z
// FUNCTION: Rain 0x100010c0 SYMBOL
// ?ProcessMessage@RAIN_BASE@@UAEKPAE@Z
// FUNCTION: Rain 0x100010d0 SYMBOL
// ?SetAllValues@RAIN_BASE@@UAEKKKKKKK@Z
// FUNCTION: Rain 0x10001120 SYMBOL
// ?SetValue@RAIN_BASE@@UAEKKM@Z
// FUNCTION: Rain 0x10001140 SYMBOL
// ?Realize@RAIN_BASE@@UAEKKK@Z
// FUNCTION: Rain 0x10001150 SYMBOL
// ?CreateEntity@@YAPAVEntity@@XZ
// FUNCTION: Rain 0x100011b0 SYMBOL
// ??_GRAIN@@UAEPAXI@Z
// FUNCTION: Rain 0x100011f0 SYMBOL
// ?Init@RAIN@@UAEKPAX@Z
// FUNCTION: Rain 0x10001380 SYMBOL
// ?Realize@RAIN@@UAEKKK@Z
// FUNCTION: Rain 0x10001490 SYMBOL
// ?DrawDrops@RAIN@@QAEXXZ
// FUNCTION: Rain 0x10001b40
// $E2
// FUNCTION: Rain 0x10001b50 SYMBOL
// ?Execute@RAIN@@UAEKK@Z

// LIBRARY: Rain 0x10001e30 SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: Rain 0x10001e3b SYMBOL
// __fpmath
// LIBRARY: Rain 0x10001e8b SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: Rain 0x10001f06 SYMBOL
// _atexit
// LIBRARY: Rain 0x10001f47 SYMBOL
// _rand
// LIBRARY: Rain 0x10001f65 SYMBOL
// __CRT_INIT@12
// LIBRARY: Rain 0x1000201d SYMBOL
// __DllMainCRTStartup@12
// LIBRARY: Rain 0x10002f44 SYMBOL
// _DllMain@12

// GLOBAL: Rain 0x100087e0
RAIN_DRAW_BUFFER buffer;
// GLOBAL: Rain 0x1004a1e8
// ?$S1@?1??DrawDrops@RAIN@@QAEXXZ@4EA

// VTABLE: Rain 0x10007098
// class RAIN_BASE {};
// VTABLE: Rain 0x100070c4
// class Entity {};
// VTABLE: Rain 0x100070e8
// class RAIN {};
