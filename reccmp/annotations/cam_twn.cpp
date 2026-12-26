// reccmp catalogue for cam_twn.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py and the reference disassembly: the base class
// methods, the shared Entity bodies, the export, the CAM_TWN destructor and
// methods, and the control-table lookup helper.

// FUNCTION: cam_twn 0x10001000 SYMBOL
// ??0CAM_TWN_BASE@@QAE@XZ
// FUNCTION: cam_twn 0x10001050 SYMBOL
// ?Init@Entity@@UAEKPAX@Z
// FUNCTION: cam_twn 0x10001060 SYMBOL
// ?Realize@Entity@@UAEJKJ@Z
// FUNCTION: cam_twn 0x10001070 SYMBOL
// ?LoadState@Entity@@UAEKK@Z
// FUNCTION: cam_twn 0x10001080 SYMBOL
// ?ProcessMessage@Entity@@UAEKKKK@Z
// FUNCTION: cam_twn 0x10001090 SYMBOL
// ??_GEntity@@UAEPAXI@Z
// FUNCTION: cam_twn 0x100010b0 SYMBOL
// ?Init@CAM_TWN_BASE@@UAEKPAX@Z
// FUNCTION: cam_twn 0x100010c0 SYMBOL
// ?Execute@CAM_TWN_BASE@@UAEKK@Z
// FUNCTION: cam_twn 0x100010d0 SYMBOL
// ?SetAllValues@CAM_TWN_BASE@@UAEKMMMMMM@Z
// FUNCTION: cam_twn 0x10001120 SYMBOL
// ?SetValue@CAM_TWN_BASE@@UAEKKM@Z
// FUNCTION: cam_twn 0x10001140 SYMBOL
// ?Realize@CAM_TWN_BASE@@UAEJKJ@Z
// FUNCTION: cam_twn 0x10001150 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z
// FUNCTION: cam_twn 0x10001180 SYMBOL
// ?Init@CAM_TWN@@UAEKPAX@Z
// FUNCTION: cam_twn 0x10001490 SYMBOL
// ??_GCAM_TWN@@UAEPAXI@Z
// FUNCTION: cam_twn 0x100014e0 SYMBOL
// ?CheckZombi@CAM_TWN@@QAEHXZ
// FUNCTION: cam_twn 0x10001670 SYMBOL
// ?Execute@CAM_TWN@@UAEKK@Z
// FUNCTION: cam_twn 0x10001d70 SYMBOL
// ?xyztoaxay@CAM_TWN@@QAEXMMMMMMPAM0@Z
// FUNCTION: cam_twn 0x10001f50 SYMBOL
// ?ProcessMessage@CAM_TWN@@UAEKKKK@Z
// FUNCTION: cam_twn 0x100021b0 SYMBOL
// ?chaek_free_pos@CAM_TWN@@QAEMHH@Z
// FUNCTION: cam_twn 0x100025a0 SYMBOL
// ?ProcessMessage@CAM_TWN@@UAEKPAE@Z
// FUNCTION: cam_twn 0x100028f0 SYMBOL
// ?Find@CAM_TWN_CONTROLS@@QAEHHH@Z

// LIBRARY: cam_twn 0x10002920 SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: cam_twn 0x1000292b SYMBOL
// __fpmath
// LIBRARY: cam_twn 0x10002943 SYMBOL
// __cfltcvt_init
// LIBRARY: cam_twn 0x1000297b SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: cam_twn 0x10002d8e SYMBOL
// __CxxThrowException@8
// LIBRARY: cam_twn 0x10002dc8 SYMBOL
// __CRT_INIT@12
// LIBRARY: cam_twn 0x10002e80 SYMBOL
// __DllMainCRTStartup@12
// LIBRARY: cam_twn 0x100046c2 SYMBOL
// _DllMain@12
// LIBRARY: cam_twn 0x10005750 SYMBOL
// _strcpy
// LIBRARY: cam_twn 0x100059e0 SYMBOL
// _memset
// LIBRARY: cam_twn 0x10005a40 SYMBOL
// _memcpy

// GLOBAL: cam_twn 0x10009110
const char g_funcInitName[32];
// GLOBAL: cam_twn 0x10009130
const char g_funcCheckName[26];
// GLOBAL: cam_twn 0x1000914c
const char g_funcExecuteName[34];
// GLOBAL: cam_twn 0x10009170
const char g_funcXyzName[96];
// GLOBAL: cam_twn 0x100091d0
const char g_funcSetVertName[97];
// GLOBAL: cam_twn 0x10009234
const char g_funcProcessName[66];
// GLOBAL: cam_twn 0x10009278
const char g_funcCheckPosName[43];
// GLOBAL: cam_twn 0x100092a4
const char g_funcFreePosName[47];
// GLOBAL: cam_twn 0x100092d4
const char g_funcProcessDataName[42];

// GLOBAL: cam_twn 0x1000b040
char g_model[6];
// GLOBAL: cam_twn 0x1000b048
char g_ballCff[9];
// GLOBAL: cam_twn 0x1000b054
char g_zombi[6];
// GLOBAL: cam_twn 0x1000b05c
char g_drunkard[9];
// GLOBAL: cam_twn 0x1000b068
char g_manExec[4];
// GLOBAL: cam_twn 0x1000b06c
char g_lOn[2];
// GLOBAL: cam_twn 0x1000b070
char g_manOn[4];
// GLOBAL: cam_twn 0x1000b074
char g_lOff[2];
// GLOBAL: cam_twn 0x1000b078
char g_manOff[4];
// GLOBAL: cam_twn 0x1000b07c
char g_manDead[4];
// GLOBAL: cam_twn 0x1000b080
char g_manProcA[4];
// GLOBAL: cam_twn 0x1000b084
char g_manProcB[4];
// GLOBAL: cam_twn 0x1000b0a4
char g_controlsIni[26];
// GLOBAL: cam_twn 0x1000b0c0
char g_controlFormat[10];
// GLOBAL: cam_twn 0x1000b0cc
char g_controlsSection[9];
// GLOBAL: cam_twn 0x1000b0d8
char g_controlsValuesFormat[15];
// GLOBAL: cam_twn 0x1000bcb0
void * g_log;
// GLOBAL: cam_twn 0x1000bcb4
void * g_controls;
// GLOBAL: cam_twn 0x100098f8
void * _TI1H;

// VTABLE: cam_twn 0x100090c0
// class CAM_TWN_BASE {};
// VTABLE: cam_twn 0x100090ec
// class Entity {};
// VTABLE: cam_twn 0x10009300
// class CAM_TWN {};
