// reccmp catalogue for SHADER.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py: 17 bodies in the prefix 0x10001000..0x10001725,
// then the CRT. The first translation unit (BASE.cpp) holds SHADER_BASE and the
// export, the second (SHADER.cpp) the derived class, so the reference order is
// base bodies first, CreateEntity at 0x10001150, derived bodies after it.
//
// 0x10001050 is the shared Entity scalar deleting destructor (the derived class
// declares no destructor of its own and SHADER_BASE has none either), 0x10001080
// the folded `ret 8` pair (survivor ?f4@Entity), 0x10001090 the folded `ret 4`
// group (survivor ?ProcessMessage@Entity) and 0x100010a0 Entity::f5.

// FUNCTION: SHADER 0x10001000 SYMBOL
// ??0SHADER_BASE@@QAE@XZ
// FUNCTION: SHADER 0x10001050 SYMBOL
// ??_GSHADER_BASE@@UAEPAXI@Z
// FUNCTION: SHADER 0x10001070 SYMBOL
// ?Init@Entity@@UAEKPAX@Z
// FUNCTION: SHADER 0x10001080 SYMBOL
// ?Realize@Entity@@UAEJKJ@Z
// FUNCTION: SHADER 0x10001090 SYMBOL
// ?ProcessMessage@Entity@@UAEKPAE@Z
// FUNCTION: SHADER 0x100010a0 SYMBOL
// ?ProcessMessage@Entity@@UAEKKKK@Z
// FUNCTION: SHADER 0x100010b0 SYMBOL
// ?Init@SHADER_BASE@@UAEKPAX@Z
// FUNCTION: SHADER 0x100010c0 SYMBOL
// ?SetAllValues@SHADER_BASE@@UAEKMMMMMM@Z
// FUNCTION: SHADER 0x10001110 SYMBOL
// ?SetValue@SHADER_BASE@@UAEKKM@Z
// FUNCTION: SHADER 0x10001130 SYMBOL
// ?Execute@SHADER_BASE@@UAEKK@Z
// FUNCTION: SHADER 0x10001140 SYMBOL
// ?Realize@SHADER_BASE@@UAEJKJ@Z
// FUNCTION: SHADER 0x10001150 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z
// FUNCTION: SHADER 0x10001180 SYMBOL
// ??_ESHADER@@UAEPAXI@Z
// FUNCTION: SHADER 0x100011c0 SYMBOL
// ?Init@SHADER@@UAEKPAX@Z
// FUNCTION: SHADER 0x10001420 SYMBOL
// ?Execute@SHADER@@UAEKK@Z
// FUNCTION: SHADER 0x10001430 SYMBOL
// ?Realize@SHADER@@UAEJKJ@Z
// FUNCTION: SHADER 0x100015e0 SYMBOL
// ?ProcessMessage@SHADER@@UAEKPAE@Z

// LIBRARY: SHADER 0x10001730 SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: SHADER 0x1000178b SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: SHADER 0x1000179c SYMBOL
// __ftol
// LIBRARY: SHADER 0x100017c3 SYMBOL
// __CRT_INIT@12
// LIBRARY: SHADER 0x1000187b SYMBOL
// __DllMainCRTStartup@12
// LIBRARY: SHADER 0x10002659 SYMBOL
// _DllMain@12

// GLOBAL: SHADER 0x100077d0
TEXTURED_FACE g_face[5];
// GLOBAL: SHADER 0x10007878
char g_interface[0xE4];
// GLOBAL: SHADER 0x1000795c
dword g_texture;

// VTABLE: SHADER 0x10006098
// class SHADER_BASE {};
// VTABLE: SHADER 0x100060c4
// class Entity {};
// VTABLE: SHADER 0x100060e8
// class SHADER {};
