// reccmp catalogue for Fakel2.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py: the export, the FAKEL2_BASE/FAKEL2 class
// functions in the 0x10006098 and 0x100060e8 tables, and the shared Entity base
// bodies in the 0x100060c4 table. The four Entity stubs are ICF survivors, so
// each reference address takes the name of the recompiled body with the same
// bytes (the reference order is dtor 0x50, Init 0x70, ret-4 0x80, ret-8 0x90,
// f5 0xa0; our PDB keeps them at 0x50 f5, 0x60 ret-8, 0x70 Init, 0x80 ret-4,
// 0x90 dtor).

// FUNCTION: Fakel2 0x10001000 SYMBOL
// ??0FAKEL2_BASE@@QAE@XZ
// FUNCTION: Fakel2 0x10001050 SYMBOL
// ??_GEntity@@UAEPAXI@Z
// FUNCTION: Fakel2 0x10001070 SYMBOL
// ?Init@Entity@@UAEKPAX@Z
// FUNCTION: Fakel2 0x10001080 SYMBOL
// ?ProcessMessage@Entity@@UAEKPAE@Z
// FUNCTION: Fakel2 0x10001090 SYMBOL
// ?CreateState@Entity@@UAEKKK@Z
// FUNCTION: Fakel2 0x100010a0 SYMBOL
// ?ProcessMessage@Entity@@UAEKKKK@Z
// FUNCTION: Fakel2 0x100010b0 SYMBOL
// ?Init@FAKEL2_BASE@@UAEKPAX@Z
// FUNCTION: Fakel2 0x100010c0 SYMBOL
// ?Execute@FAKEL2_BASE@@UAEKK@Z
// FUNCTION: Fakel2 0x100010d0 SYMBOL
// ?SetAllValues@FAKEL2_BASE@@UAEKKKKKKK@Z
// FUNCTION: Fakel2 0x10001120 SYMBOL
// ?SetValue@FAKEL2_BASE@@UAEKKM@Z
// FUNCTION: Fakel2 0x10001140 SYMBOL
// ?Realize@FAKEL2_BASE@@UAEKKK@Z
// FUNCTION: Fakel2 0x10001150 SYMBOL
// ?CreateEntity@@YAPAVEntity@@XZ
// FUNCTION: Fakel2 0x10001180 SYMBOL
// ??_EFAKEL2@@UAEPAXI@Z
// FUNCTION: Fakel2 0x100011e0 SYMBOL
// ?Init@FAKEL2@@UAEKPAX@Z
// FUNCTION: Fakel2 0x100012c0 SYMBOL
// ?Realize@FAKEL2@@UAEKKK@Z
// FUNCTION: Fakel2 0x100014c0 SYMBOL
// ?ProcessMessage@FAKEL2@@UAEKPAE@Z
// FUNCTION: Fakel2 0x100016b0 SYMBOL
// ?Execute@FAKEL2@@UAEKK@Z

// LIBRARY: Fakel2 0x10001700 SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: Fakel2 0x1000175b SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: Fakel2 0x10001769 SYMBOL
// __CRT_INIT@12
// LIBRARY: Fakel2 0x10001821 SYMBOL
// __DllMainCRTStartup@12

// VTABLE: Fakel2 0x10006098
// class FAKEL2_BASE {};
// VTABLE: Fakel2 0x100060c4
// class Entity {};
// VTABLE: Fakel2 0x100060e8
// class FAKEL2 {};
