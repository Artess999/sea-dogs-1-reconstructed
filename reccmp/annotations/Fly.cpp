// reccmp catalogue for Fly.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py: the export, the GAME_ENTITY/FLY class functions in
// the 0x10006098 and 0x100060e8 tables, and the shared Entity base bodies in
// the 0x100060c4 table. The export takes no argument
// (?CreateEntity@@YAPAVEntity@@XZ).

// FUNCTION: Fly 0x10001000 SYMBOL
// ??0GAME_ENTITY@@QAE@XZ
// FUNCTION: Fly 0x10001050 SYMBOL
// ??_EGAME_ENTITY@@UAEPAXI@Z
// FUNCTION: Fly 0x10001070 SYMBOL
// ?Init@Entity@@UAEHPAX@Z
// FUNCTION: Fly 0x10001080 SYMBOL
// ?CreateState@Entity@@UAEKKK@Z
// FUNCTION: Fly 0x10001090 SYMBOL
// ?f2@Entity@@UAEKK@Z
// FUNCTION: Fly 0x100010a0 SYMBOL
// ?ProcessMessage@Entity@@UAEJKKK@Z
// FUNCTION: Fly 0x100010b0 SYMBOL
// ?Init@GAME_ENTITY@@UAEHPAX@Z
// FUNCTION: Fly 0x100010c0 SYMBOL
// ?Execute@GAME_ENTITY@@UAEJK@Z
// FUNCTION: Fly 0x100010d0 SYMBOL
// ?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z
// FUNCTION: Fly 0x10001120 SYMBOL
// ?SetValue@GAME_ENTITY@@UAEKKM@Z
// FUNCTION: Fly 0x10001140 SYMBOL
// ?Realize@GAME_ENTITY@@UAEJKJ@Z
// FUNCTION: Fly 0x10001150 SYMBOL
// ?CreateEntity@@YAPAVEntity@@XZ
// FUNCTION: Fly 0x10001180 SYMBOL
// ??_EFLY@@UAEPAXI@Z
// Coverage note: the IDA before-gap 0x10001179..0x100011c0 is the 7 bytes of
// 0x90 alignment padding after CreateEntity (0x10001150..0x10001179), followed
// by this deleting destructor; the gap's own byte evidence is padding.
// FUNCTION: Fly 0x100011c0 SYMBOL
// ?Init@FLY@@UAEHPAX@Z
// FUNCTION: Fly 0x100012a0 SYMBOL
// ?Realize@FLY@@UAEJKJ@Z
// FUNCTION: Fly 0x10001380 SYMBOL
// ?ProcessMessage@FLY@@UAEJPAE@Z
// FUNCTION: Fly 0x100014c0 SYMBOL
// ?Execute@FLY@@UAEJK@Z

// LIBRARY: Fly 0x100016a0 SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: Fly 0x100016fb SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: Fly 0x10001709 SYMBOL
// _rand
// LIBRARY: Fly 0x10001727 SYMBOL
// __CRT_INIT@12
// LIBRARY: Fly 0x100017df SYMBOL
// __DllMainCRTStartup@12
// LIBRARY: Fly 0x100025bd SYMBOL
// _DllMain@12

// STRING: Fly 0x10007030
// "fly.tf"
// STRING: Fly 0x10007038
// "fly"
// STRING: Fly 0x1000703c
// "fly"
// VTABLE: Fly 0x10006098
// class GAME_ENTITY {};
// VTABLE: Fly 0x100060c4
// class Entity {};
// VTABLE: Fly 0x100060e8
// class FLY {};
