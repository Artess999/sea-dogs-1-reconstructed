// reccmp catalogue for TOOLS_LAUNCHER.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py: the export, the derived overrides, the two
// out-of-line helpers (BuildMenu, Load) that only the module calls, and the
// shared Entity base bodies in the 0x100060a0/0x100060c4 tables.
//
// 0x10001060 is the scalar deleting destructor shared by both tables: the
// derived class declares no destructor, so Entity's inline ??_G is the only
// body and our PDB names it ??_GEntity. 0x10001020 is the folded `ret 4` group
// (Execute/Realize/ProcessMessage/LoadState; survivor ?ProcessMessage@Entity),
// 0x10001030 the folded `ret 8` pair (f4/CreateState; survivor ?CreateState),
// 0x10001040 Entity::Init and 0x10001050 Entity::f5. The derived f4/f5
// (0x10001380/0x10001240) are out-of-line definitions, so they are separate
// non-COMDAT bodies with the same bytes as the base stubs.

// FUNCTION: TOOLS_LAUNCHER 0x10001000 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z
// FUNCTION: TOOLS_LAUNCHER 0x10001020 SYMBOL
// ?ProcessMessage@Entity@@UAEKPAE@Z
// FUNCTION: TOOLS_LAUNCHER 0x10001030 SYMBOL
// ?CreateState@Entity@@UAEKKK@Z
// FUNCTION: TOOLS_LAUNCHER 0x10001040 SYMBOL
// ?Init@Entity@@UAEKPAX@Z
// FUNCTION: TOOLS_LAUNCHER 0x10001050 SYMBOL
// ?ProcessMessage@Entity@@UAEKKKK@Z
// FUNCTION: TOOLS_LAUNCHER 0x10001060 SYMBOL
// ??_GEntity@@UAEPAXI@Z
// FUNCTION: TOOLS_LAUNCHER 0x10001080 SYMBOL
// ?Init@TOOLS_LAUNCHER@@UAEKPAX@Z
// FUNCTION: TOOLS_LAUNCHER 0x10001150 SYMBOL
// ?Execute@TOOLS_LAUNCHER@@UAEKK@Z
// FUNCTION: TOOLS_LAUNCHER 0x10001240 SYMBOL
// ?ProcessMessage@TOOLS_LAUNCHER@@UAEKKKK@Z
// FUNCTION: TOOLS_LAUNCHER 0x10001250 SYMBOL
// ?ProcessMessage@TOOLS_LAUNCHER@@UAEKPAE@Z
// FUNCTION: TOOLS_LAUNCHER 0x10001380 SYMBOL
// ?Realize@TOOLS_LAUNCHER@@UAEKKK@Z
// FUNCTION: TOOLS_LAUNCHER 0x10001390 SYMBOL
// ?BuildMenu@TOOLS_LAUNCHER@@QAEKXZ
// FUNCTION: TOOLS_LAUNCHER 0x10001600 SYMBOL
// ?Load@TOOLS_LAUNCHER@@QAEPAXPAD@Z

// LIBRARY: TOOLS_LAUNCHER 0x10001700 SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: TOOLS_LAUNCHER 0x1000170e SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: TOOLS_LAUNCHER 0x10001719 SYMBOL
// __fpmath
// LIBRARY: TOOLS_LAUNCHER 0x10001731 SYMBOL
// __cfltcvt_init
// LIBRARY: TOOLS_LAUNCHER 0x1000176c SYMBOL
// __ftol
// LIBRARY: TOOLS_LAUNCHER 0x10001793 SYMBOL
// __CRT_INIT@12
// LIBRARY: TOOLS_LAUNCHER 0x1000184b SYMBOL
// __DllMainCRTStartup@12
// LIBRARY: TOOLS_LAUNCHER 0x10002629 SYMBOL
// _DllMain@12
// LIBRARY: TOOLS_LAUNCHER 0x100036d0 SYMBOL
// _strcpy
// LIBRARY: TOOLS_LAUNCHER 0x10003960 SYMBOL
// _memset
// LIBRARY: TOOLS_LAUNCHER 0x100039c0 SYMBOL
// _memcpy
// LIBRARY: TOOLS_LAUNCHER 0x10003d00 SYMBOL
// _strlen

// GLOBAL: TOOLS_LAUNCHER 0x10007030
char * g_items[9];

// VTABLE: TOOLS_LAUNCHER 0x100060a0
// class TOOLS_LAUNCHER {};
// VTABLE: TOOLS_LAUNCHER 0x100060c4
// class Entity {};
