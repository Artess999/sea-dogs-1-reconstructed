// reccmp catalogue for MODULE_LOADER.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py: the export, Init/Realize and the three
// out-of-line stubs, plus the shared Entity base bodies in the
// 0x10006098/0x100060bc tables.
//
// The four base rows 0x10001020/0x10001030/0x10001040/0x10001060 are folded
// bodies and carry the names our PDB actually keeps (AGENTS.md folded-name
// rule): 0x10001020 is the `mov eax,1; ret 4` body (?Init@Entity), 0x10001030
// the folded `ret 8` pair (survivor ?CreateState@Entity), 0x10001040 the folded
// `ret 4` group (survivor ?ProcessMessage@Entity) and 0x10001060 the scalar
// deleting destructor (survivor ??_GMODULE_LOADER). The linker places those
// four bodies at different addresses in our image (notes/module_loader.md), so
// the pairs are name-based, not address-based.

// FUNCTION: MODULE_LOADER 0x10001000 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z
// FUNCTION: MODULE_LOADER 0x10001020 SYMBOL
// ?Init@Entity@@UAEHPAX@Z
// FUNCTION: MODULE_LOADER 0x10001030 SYMBOL
// ?CreateState@Entity@@UAEKKK@Z
// FUNCTION: MODULE_LOADER 0x10001040 SYMBOL
// ?ProcessMessage@Entity@@UAEJPAE@Z
// FUNCTION: MODULE_LOADER 0x10001050 SYMBOL
// ?ProcessMessage@Entity@@UAEJKKK@Z
// FUNCTION: MODULE_LOADER 0x10001060 SYMBOL
// ??_GMODULE_LOADER@@UAEPAXI@Z
// FUNCTION: MODULE_LOADER 0x10001080 SYMBOL
// ?Init@MODULE_LOADER@@UAEHPAX@Z
// FUNCTION: MODULE_LOADER 0x10001140 SYMBOL
// ?Execute@MODULE_LOADER@@UAEJK@Z
// FUNCTION: MODULE_LOADER 0x100012f0 SYMBOL
// ?ProcessMessage@MODULE_LOADER@@UAEJKKK@Z
// FUNCTION: MODULE_LOADER 0x10001300 SYMBOL
// ?ProcessMessage@MODULE_LOADER@@UAEJPAE@Z
// FUNCTION: MODULE_LOADER 0x10001310 SYMBOL
// ?Realize@MODULE_LOADER@@UAEJKJ@Z

// LIBRARY: MODULE_LOADER 0x10001320 SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: MODULE_LOADER 0x1000132e SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: MODULE_LOADER 0x10001389 SYMBOL
// __CRT_INIT@12
// LIBRARY: MODULE_LOADER 0x10001441 SYMBOL
// __DllMainCRTStartup@12
// LIBRARY: MODULE_LOADER 0x1000221f SYMBOL
// _DllMain@12

// STRING: MODULE_LOADER 0x10007030
// "coordinator"
// STRING: MODULE_LOADER 0x1000703c
// "sky"
// STRING: MODULE_LOADER 0x10007040
// "shelf"
// STRING: MODULE_LOADER 0x10007048
// "sea"
// STRING: MODULE_LOADER 0x1000704c
// "sun"
// STRING: MODULE_LOADER 0x10007050
// "coordinator"
// STRING: MODULE_LOADER 0x1000705c
// "ffl"
// STRING: MODULE_LOADER 0x10007060
// "camera_follow"
// STRING: MODULE_LOADER 0x10007070
// "camera_follow"
// GLOBAL: MODULE_LOADER 0x10007800
dword g_pending;

// VTABLE: MODULE_LOADER 0x10006098
class MODULE_LOADER {};
// VTABLE: MODULE_LOADER 0x100060bc
class Entity {};
