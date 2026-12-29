// reccmp catalogue for shelf.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from the
// IDA/Ghidra dump, the reference disassembly (CreateEntity/Init/constructor
// split inside the 540-byte IDA procedure, the shared Entity bodies, the
// compiler dynamic initializer at 0x100012d0 and the recursive height
// generator at 0x10001fd0). The module object is one translation unit.

// FUNCTION: shelf 0x10001000 SYMBOL
// ?CreateEntity@@YAPAVEntity@@XZ
// FUNCTION: shelf 0x10001020 SYMBOL
// ?Init@SHELF@@UAEHPAX@Z
// FUNCTION: shelf 0x10001080 SYMBOL
// ??0SHELF@@QAE@XZ
// FUNCTION: shelf 0x10001220 SYMBOL
// ?ProcessMessage@Entity@@UAEJKKK@Z
// FUNCTION: shelf 0x10001230 SYMBOL
// ??_GSHELF@@UAEPAXI@Z
// FUNCTION: shelf 0x10001280 SYMBOL
// ?Init@Entity@@UAEHPAX@Z
// FUNCTION: shelf 0x10001290 SYMBOL
// ?CreateState@Entity@@UAEKKK@Z
// FUNCTION: shelf 0x100012a0 SYMBOL
// ?Execute@Entity@@UAEJK@Z
// FUNCTION: shelf 0x100012b0 SYMBOL
// ??_GEntity@@UAEPAXI@Z
// FUNCTION: shelf 0x100012d0
// $E3
// FUNCTION: shelf 0x10001310 SYMBOL
// ?Realize@SHELF@@UAEJKJ@Z
// FUNCTION: shelf 0x10001f80 SYMBOL
// ?ProcessMessage@SHELF@@UAEJPAE@Z
// FUNCTION: shelf 0x10001fd0
// GenerateHeights

// LIBRARY: shelf 0x10002310 SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: shelf 0x1000231e SYMBOL
// _srand
// LIBRARY: shelf 0x10002328 SYMBOL
// _rand
// LIBRARY: shelf 0x10002346 SYMBOL
// __fpmath
// LIBRARY: shelf 0x1000235e SYMBOL
// __cfltcvt_init
// LIBRARY: shelf 0x10002396 SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: shelf 0x100023a4 SYMBOL
// __ftol
// LIBRARY: shelf 0x100023cb SYMBOL
// __CRT_INIT@12
// LIBRARY: shelf 0x10002483 SYMBOL
// __DllMainCRTStartup@12
// LIBRARY: shelf 0x10003261 SYMBOL
// _DllMain@12

// STRING: shelf 0x10008030
// "shelf.tf"
// STRING: shelf 0x1000803c
// "ISLAND"
// GLOBAL: shelf 0x100087d0
CVECTOR g_zero;
// GLOBAL: shelf 0x100087e0
byte * g_height;

// VTABLE: shelf 0x10007098
// class SHELF {};
// VTABLE: shelf 0x100070bc
// class Entity {};
