// reccmp catalogue for Binokular.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py: the export, Init, the 0x100010e0 per-frame slot,
// the member SetQuad helper and the shared Entity bodies in the
// 0x10006098/0x100060bc tables.
//
// The folded base rows carry the names our PDB actually keeps (AGENTS.md
// folded-name rule; the linker places the five folded bodies at different
// addresses than the reference, so the pairing is by name):
//   0x10001020  `xor eax,eax; ret 0Ch`      ?f5@Entity
//   0x10001030  folded `ret 4` group         ?Execute@Entity (survivor)
//   0x10001040  folded `ret 8` pair          ?CreateState@Entity (survivor)
//   0x10001050  scalar deleting destructor   ??_GEntity
//   0x10001070  `mov eax,1; ret 4`           ?Init@Entity

// FUNCTION: Binokular 0x10001000 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z
// FUNCTION: Binokular 0x10001020 SYMBOL
// ?ProcessMessage@Entity@@UAEJKKK@Z
// FUNCTION: Binokular 0x10001030 SYMBOL
// ?f2@Entity@@UAEKK@Z
// FUNCTION: Binokular 0x10001040 SYMBOL
// ?CreateState@Entity@@UAEKKK@Z
// FUNCTION: Binokular 0x10001050 SYMBOL
// ??_GEntity@@UAEPAXI@Z
// FUNCTION: Binokular 0x10001070 SYMBOL
// ?Init@Entity@@UAEHPAX@Z
// FUNCTION: Binokular 0x10001080 SYMBOL
// ?Init@BINOKULAR@@UAEHPAX@Z
// FUNCTION: Binokular 0x100010e0 SYMBOL
// ?Realize@BINOKULAR@@UAEJKJ@Z
// FUNCTION: Binokular 0x100012f0 SYMBOL
// ?SetQuad@BINOKULAR@@QAEXPAUTEXTURED_SPRITE_FACE@@MMMMMMKK@Z

// LIBRARY: Binokular 0x10001330 SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: Binokular 0x1000133e SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: Binokular 0x10001399 SYMBOL
// __CRT_INIT@12
// LIBRARY: Binokular 0x10001451 SYMBOL
// __DllMainCRTStartup@12

// STRING: Binokular 0x10007030
// "Binokular2.tf"
// VTABLE: Binokular 0x10006098
class BINOKULAR {};
// VTABLE: Binokular 0x100060bc
class Entity {};
