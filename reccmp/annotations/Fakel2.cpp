// reccmp catalogue for Fakel2.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py: the export, the GAME_ENTITY/FAKEL2 class
// functions in the 0x10006098 and 0x100060e8 tables, and the shared Entity base
// bodies in the 0x100060c4 table. The four Entity stubs are ICF survivors, so
// each reference address takes the name of the recompiled body with the same
// bytes (the reference order is dtor 0x50, Init 0x70, ret-4 0x80, ret-8 0x90,
// f5 0xa0; our PDB keeps them at 0x50 f5, 0x60 ret-8, 0x70 Init, 0x80 ret-4,
// 0x90 dtor).

// FUNCTION: Fakel2 0x10001000 SYMBOL
// ??0GAME_ENTITY@@QAE@XZ
// FUNCTION: Fakel2 0x10001050 SYMBOL
// ??_GEntity@@UAEPAXI@Z
// FUNCTION: Fakel2 0x10001070 SYMBOL
// ?Init@Entity@@UAEHPAX@Z
// FUNCTION: Fakel2 0x10001080 SYMBOL
// ?ProcessMessage@Entity@@UAEJPAE@Z
// FUNCTION: Fakel2 0x10001090 SYMBOL
// ?CreateState@Entity@@UAEKKK@Z
// FUNCTION: Fakel2 0x100010a0 SYMBOL
// ?ProcessMessage@Entity@@UAEJKKK@Z
// FUNCTION: Fakel2 0x100010b0 SYMBOL
// ?Init@GAME_ENTITY@@UAEHPAX@Z
// FUNCTION: Fakel2 0x100010c0 SYMBOL
// ?Execute@GAME_ENTITY@@UAEJK@Z
// FUNCTION: Fakel2 0x100010d0 SYMBOL
// ?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z
// FUNCTION: Fakel2 0x10001120 SYMBOL
// ?SetValue@GAME_ENTITY@@UAEKKM@Z
// FUNCTION: Fakel2 0x10001140 SYMBOL
// ?Realize@GAME_ENTITY@@UAEJKJ@Z
// FUNCTION: Fakel2 0x10001150 SYMBOL
// ?CreateEntity@@YAPAVEntity@@XZ
// FUNCTION: Fakel2 0x10001180 SYMBOL
// ??_EFAKEL2@@UAEPAXI@Z
// FUNCTION: Fakel2 0x100011e0 SYMBOL
// ?Init@FAKEL2@@UAEHPAX@Z
// FUNCTION: Fakel2 0x100012c0 SYMBOL
// ?Realize@FAKEL2@@UAEJKJ@Z
// FUNCTION: Fakel2 0x100014c0 SYMBOL
// ?ProcessMessage@FAKEL2@@UAEJPAE@Z
// FUNCTION: Fakel2 0x100016b0 SYMBOL
// ?Execute@FAKEL2@@UAEJK@Z

// LIBRARY: Fakel2 0x10001700 SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: Fakel2 0x1000175b SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: Fakel2 0x10001769 SYMBOL
// __CRT_INIT@12
// LIBRARY: Fakel2 0x10001821 SYMBOL
// __DllMainCRTStartup@12

// STRING: Fakel2 0x10007030
// "fire1.tf"
// STRING: Fakel2 0x1000703c
// "fkl"
// STRING: Fakel2 0x10007040
// "fire_fkl"
// VTABLE: Fakel2 0x10006098
// class GAME_ENTITY {};
// VTABLE: Fakel2 0x100060c4
// class Entity {};
// VTABLE: Fakel2 0x100060e8
// class FAKEL2 {};
