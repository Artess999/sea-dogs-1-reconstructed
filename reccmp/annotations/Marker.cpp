// reccmp catalogue for Marker.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py: the export (with the MARKER constructor inlined
// into it), the MARKER functions in the 0x10006098 table, the shared Entity
// bodies in the 0x100060bc table, and the MARKER_ELEMENT bodies in TU2 (its
// own one-slot vtable at 0x100060e4).

// FUNCTION: Marker 0x10001000 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z
// FUNCTION: Marker 0x10001020 SYMBOL
// ??0MARKER@@QAE@XZ
// FUNCTION: Marker 0x10001050 SYMBOL
// ?Init@Entity@@UAEHPAX@Z
// FUNCTION: Marker 0x10001060 SYMBOL
// ?ProcessMessage@Entity@@UAEJKKK@Z
// FUNCTION: Marker 0x10001070 SYMBOL
// ?f2@Entity@@UAEKK@Z
// FUNCTION: Marker 0x10001080 SYMBOL
// ?Realize@Entity@@UAEJKJ@Z
// FUNCTION: Marker 0x10001090 SYMBOL
// ??_GEntity@@UAEPAXI@Z
// FUNCTION: Marker 0x100010b0 SYMBOL
// ??_EMARKER@@UAEPAXI@Z
// FUNCTION: Marker 0x100010d0 SYMBOL
// ??1MARKER@@UAE@XZ
// FUNCTION: Marker 0x10001100 SYMBOL
// ?Init@MARKER@@UAEHPAX@Z
// FUNCTION: Marker 0x10001180 SYMBOL
// ?ProcessMessage@MARKER@@UAEJPAE@Z
// FUNCTION: Marker 0x10001260 SYMBOL
// ?Realize@MARKER@@UAEJKJ@Z
// FUNCTION: Marker 0x10001350 SYMBOL
// ?Execute@MARKER@@UAEJK@Z
// FUNCTION: Marker 0x10001360 SYMBOL
// ??0MARKER_ELEMENT@@QAE@XZ
// FUNCTION: Marker 0x10001390 SYMBOL
// ??_GMARKER_ELEMENT@@UAEPAXI@Z
// Coverage note: the IDA before-gap 0x10001385..0x100013b0 is the 11 bytes of
// 0x90 alignment padding after the MARKER_ELEMENT constructor (0x10001360..0x10001385),
// followed by this deleting destructor; the gap's own byte evidence is padding.
// FUNCTION: Marker 0x100013b0 SYMBOL
// ??1MARKER_ELEMENT@@UAE@XZ
// FUNCTION: Marker 0x100013c0 SYMBOL
// ?Spawn@MARKER_ELEMENT@@QAEXK@Z
// FUNCTION: Marker 0x10001400 SYMBOL
// ?Kill@MARKER_ELEMENT@@QAEXXZ
// FUNCTION: Marker 0x10001410 SYMBOL
// ?Realize@MARKER_ELEMENT@@QAEXM@Z
// FUNCTION: Marker 0x100014e0 SYMBOL
// ?UpdatePosition@MARKER_ELEMENT@@QAEXXZ
// FUNCTION: Marker 0x10001540 SYMBOL
// ?GetOffset@MARKER_ELEMENT@@QAEMXZ

// LIBRARY: Marker 0x100015a0 SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: Marker 0x100015ae SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: Marker 0x1000160c SYMBOL
// __ftol
// LIBRARY: Marker 0x10001633 SYMBOL
// __CRT_INIT@12
// LIBRARY: Marker 0x100016eb SYMBOL
// __DllMainCRTStartup@12
// LIBRARY: Marker 0x100024c9 SYMBOL
// _DllMain@12

// VTABLE: Marker 0x10006098
// class MARKER {};
// VTABLE: Marker 0x100060bc
// class Entity {};
// VTABLE: Marker 0x100060e4
// class MARKER_ELEMENT {};

// GLOBAL: Marker 0x10007030
long g_texture;
// STRING: Marker 0x10007034
// "pointer.tf"
