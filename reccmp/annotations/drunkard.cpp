// reccmp catalogue for drunkard.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py: the shared base, the Entity stubs, the
// drunkard entity with its IDF file member, the exported factory and the CRT
// _srand wrapper pulled into the module prefix.

// FUNCTION: drunkard 0x10001000 SYMBOL
// ??0DRUNKARD_BASE@@QAE@XZ
// FUNCTION: drunkard 0x10001050 SYMBOL
// ?Init@Entity@@UAEKPAX@Z
// FUNCTION: drunkard 0x10001060 SYMBOL
// ?ProcessMessage@Entity@@UAEKPAE@Z
// FUNCTION: drunkard 0x10001070 SYMBOL
// ?Realize@Entity@@UAEJKJ@Z
// FUNCTION: drunkard 0x10001080 SYMBOL
// ?ProcessMessage@Entity@@UAEKKKK@Z
// FUNCTION: drunkard 0x10001090 SYMBOL
// ??_GEntity@@UAEPAXI@Z
// FUNCTION: drunkard 0x100010b0 SYMBOL
// ?Init@DRUNKARD_BASE@@UAEKPAX@Z
// FUNCTION: drunkard 0x100010c0 SYMBOL
// ?Execute@DRUNKARD_BASE@@UAEKK@Z
// FUNCTION: drunkard 0x100010d0 SYMBOL
// ?SetAllValues@DRUNKARD_BASE@@UAEKKKKKKK@Z
// FUNCTION: drunkard 0x10001120 SYMBOL
// ?SetValue@DRUNKARD_BASE@@UAEKKM@Z
// FUNCTION: drunkard 0x10001140 SYMBOL
// ?Realize@DRUNKARD_BASE@@UAEJKJ@Z
// FUNCTION: drunkard 0x10001150 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z
// FUNCTION: drunkard 0x10001190 SYMBOL
// ??_EDRUNKARD@@UAEPAXI@Z
// FUNCTION: drunkard 0x100011d0 SYMBOL
// ?Init@DRUNKARD@@UAEKPAX@Z
// FUNCTION: drunkard 0x100012f0 SYMBOL
// ?ProcessMessage@DRUNKARD@@UAEKPAE@Z
// FUNCTION: drunkard 0x100016e0 SYMBOL
// ?ProcessMessage@DRUNKARD@@UAEKKKK@Z
// FUNCTION: drunkard 0x100016f0 SYMBOL
// ?Execute@DRUNKARD@@UAEKK@Z
// FUNCTION: drunkard 0x10001bb0 SYMBOL
// ?f2@DRUNKARD@@UAEKK@Z
// FUNCTION: drunkard 0x10001bc0 SYMBOL
// ?LoadAnimSet@DRUNKARD@@QAEXPBD@Z
// FUNCTION: drunkard 0x10002430 SYMBOL
// ??0DRUNKARD_FILE@@QAE@XZ
// FUNCTION: drunkard 0x10002480 SYMBOL
// ??_EDRUNKARD_FILE@@UAEPAXI@Z
// FUNCTION: drunkard 0x10002500 SYMBOL
// ??1DRUNKARD_FILE@@UAE@XZ
// FUNCTION: drunkard 0x10002570 SYMBOL
// ?Open@DRUNKARD_FILE@@UAEHPBD@Z
// FUNCTION: drunkard 0x10002640 SYMBOL
// ?Close@DRUNKARD_FILE@@QAEXXZ
// FUNCTION: drunkard 0x100026a0 SYMBOL
// ?LoadIndex@DRUNKARD_FILE@@QAEHXZ
// FUNCTION: drunkard 0x10002770 SYMBOL
// ?LoadRecord@DRUNKARD_FILE@@QAEHH@Z
// FUNCTION: drunkard 0x10002950 SYMBOL
// ?FindField@DRUNKARD_FILE@@QAEPBDHPBD@Z
// FUNCTION: drunkard 0x10002a29 SYMBOL
// _srand

// LIBRARY: drunkard 0x100029c0 SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: drunkard 0x100029cb SYMBOL
// __fpmath
// LIBRARY: drunkard 0x100029e3 SYMBOL
// __cfltcvt_init
// LIBRARY: drunkard 0x10002a1b SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: drunkard 0x10002a33 SYMBOL
// _rand
// LIBRARY: drunkard 0x10002a51 SYMBOL
// _sprintf
// LIBRARY: drunkard 0x10002aa3 SYMBOL
// _sscanf
// LIBRARY: drunkard 0x10002ad7 SYMBOL
// _free
// LIBRARY: drunkard 0x10002b06 SYMBOL
// _malloc
// LIBRARY: drunkard 0x10002ba3 SYMBOL
// __CRT_INIT@12
// LIBRARY: drunkard 0x10002c5b SYMBOL
// __DllMainCRTStartup@12
// LIBRARY: drunkard 0x100056fa SYMBOL
// _DllMain@12
// LIBRARY: drunkard 0x10008c90 SYMBOL
// __strcmpi

// GLOBAL: drunkard 0x1000a034
char g_worldFormat[19];
// GLOBAL: drunkard 0x1000a048
char g_model[6];
// GLOBAL: drunkard 0x1000a050
char g_btl1[5];
// GLOBAL: drunkard 0x1000a058
char g_btl2[5];
// GLOBAL: drunkard 0x1000a060
char g_mug1[5];
// GLOBAL: drunkard 0x1000a068
char g_mug2[5];
// GLOBAL: drunkard 0x1000a070
char g_errorUpdate[6];
// GLOBAL: drunkard 0x1000a078
char g_maxPrior[12];
// GLOBAL: drunkard 0x1000a168
char g_animTypes[31];
// GLOBAL: drunkard 0x1000a188
char g_nameRecord[5];
// GLOBAL: drunkard 0x1000a190
char g_characters[28];
// GLOBAL: drunkard 0x1000a1ac
char g_animFileField[10];
// GLOBAL: drunkard 0x1000a1b8
char g_nameWhile[5];
// GLOBAL: drunkard 0x1000a1c0
char g_nameMatch[5];
// GLOBAL: drunkard 0x1000a1c8
char g_zero[2];
// GLOBAL: drunkard 0x1000a1cc
char g_fmtString[3];
// GLOBAL: drunkard 0x1000a1d0
char g_nameScan[5];
// GLOBAL: drunkard 0x1000a1d8
char g_fmtInt0[3];
// GLOBAL: drunkard 0x1000a1dc
char g_startAction[13];
// GLOBAL: drunkard 0x1000a1ec
char g_fmtInt1[3];
// GLOBAL: drunkard 0x1000a1f0
char g_endAction[11];
// GLOBAL: drunkard 0x1000a1fc
char g_fmtInt2[3];
// GLOBAL: drunkard 0x1000a200
char g_class[6];
// GLOBAL: drunkard 0x1000a208
char g_loadError[26];
// GLOBAL: drunkard 0x1000a224
char g_errorLoad[6];

// VTABLE: drunkard 0x100090c0
// class DRUNKARD_BASE {};
// VTABLE: drunkard 0x100090ec
// class Entity {};
// VTABLE: drunkard 0x10009110
// class DRUNKARD {};
// VTABLE: drunkard 0x1000913c
// class DRUNKARD_MIDDLE {};
// VTABLE: drunkard 0x10009168
// class DRUNKARD_FILE {};
