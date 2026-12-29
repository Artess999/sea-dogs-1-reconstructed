// reccmp catalogue for animal.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py: the export, the GAME_ENTITY/ANIMAL class
// functions in the 0x10006098 and 0x100060e8 tables, and the shared Entity base
// bodies in the 0x100060c4 table.

// FUNCTION: animal 0x10001000 SYMBOL
// ??0GAME_ENTITY@@QAE@XZ
// The four Entity base stubs are ICF survivors. The reference order is Init
// 0x50, f4/CreateState 0x60, Execute/Realize/ProcessMessage/LoadState 0x70,
// f5 0x80, but our PDB keeps the names where the bodies landed (f5 0x50,
// Init 0x60, Realize 0x70, f4 0x80). The catalogue pairs the names, so each
// reference address takes the name of the recompiled body with the same bytes.
// FUNCTION: animal 0x10001050 SYMBOL
// ?Init@Entity@@UAEHPAX@Z
// FUNCTION: animal 0x10001060 SYMBOL
// ?Realize@Entity@@UAEJKJ@Z
// FUNCTION: animal 0x10001070 SYMBOL
// ?Execute@Entity@@UAEJK@Z
// FUNCTION: animal 0x10001080 SYMBOL
// ?ProcessMessage@Entity@@UAEJKKK@Z
// FUNCTION: animal 0x10001090 SYMBOL
// ??_GEntity@@UAEPAXI@Z
// FUNCTION: animal 0x100010b0 SYMBOL
// ?Init@GAME_ENTITY@@UAEHPAX@Z
// FUNCTION: animal 0x100010c0 SYMBOL
// ?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z
// FUNCTION: animal 0x10001110 SYMBOL
// ?SetValue@GAME_ENTITY@@UAEKKM@Z
// FUNCTION: animal 0x10001130 SYMBOL
// ?Execute@GAME_ENTITY@@UAEJK@Z
// FUNCTION: animal 0x10001140 SYMBOL
// ?Realize@GAME_ENTITY@@UAEJKJ@Z
// FUNCTION: animal 0x10001150 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z
// FUNCTION: animal 0x10001180 SYMBOL
// ?Init@ANIMAL@@UAEHPAX@Z
// FUNCTION: animal 0x10001360 SYMBOL
// ?Execute@ANIMAL@@UAEJK@Z
// FUNCTION: animal 0x100015b0 SYMBOL
// ?ProcessMessage@ANIMAL@@UAEJPAE@Z

// LIBRARY: animal 0x10001610 SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: animal 0x1000166b SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: animal 0x10001679 SYMBOL
// _rand
// LIBRARY: animal 0x10001697 SYMBOL
// __CRT_INIT@12
// LIBRARY: animal 0x1000174f SYMBOL
// __DllMainCRTStartup@12

// STRING: animal 0x10007030
// "albatros.cff"
// STRING: animal 0x10007040
// "seal"
// VTABLE: animal 0x10006098
// class GAME_ENTITY {};
// VTABLE: animal 0x100060c4
// class Entity {};
// VTABLE: animal 0x100060e8
// class ANIMAL {};
