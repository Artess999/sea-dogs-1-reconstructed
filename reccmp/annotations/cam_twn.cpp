// reccmp catalogue for cam_twn.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py and the reference disassembly: the base class
// methods, the shared Entity bodies, the export, the CAM_TWN destructor and
// methods, and the control-table lookup helper.

// FUNCTION: cam_twn 0x10001000 SYMBOL
// ??0GAME_ENTITY@@QAE@XZ
// FUNCTION: cam_twn 0x10001050 SYMBOL
// ?Init@Entity@@UAEHPAX@Z
// FUNCTION: cam_twn 0x10001060 SYMBOL
// ?Realize@Entity@@UAEJKJ@Z
// FUNCTION: cam_twn 0x10001070 SYMBOL
// ?LoadState@Entity@@UAEKK@Z
// FUNCTION: cam_twn 0x10001080 SYMBOL
// ?ProcessMessage@Entity@@UAEJKKK@Z
// FUNCTION: cam_twn 0x10001090 SYMBOL
// ??_GEntity@@UAEPAXI@Z
// FUNCTION: cam_twn 0x100010b0 SYMBOL
// ?Init@GAME_ENTITY@@UAEHPAX@Z
// FUNCTION: cam_twn 0x100010c0 SYMBOL
// ?Execute@GAME_ENTITY@@UAEJK@Z
// FUNCTION: cam_twn 0x100010d0 SYMBOL
// ?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z
// FUNCTION: cam_twn 0x10001120 SYMBOL
// ?SetValue@GAME_ENTITY@@UAEKKM@Z
// FUNCTION: cam_twn 0x10001140 SYMBOL
// ?Realize@GAME_ENTITY@@UAEJKJ@Z
// FUNCTION: cam_twn 0x10001150 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z
// FUNCTION: cam_twn 0x10001180 SYMBOL
// ?Init@CAM_TWN@@UAEHPAX@Z
// FUNCTION: cam_twn 0x10001490 SYMBOL
// ??_GCAM_TWN@@UAEPAXI@Z
// FUNCTION: cam_twn 0x100014e0 SYMBOL
// ?CheckZombi@CAM_TWN@@QAEHXZ
// FUNCTION: cam_twn 0x10001670 SYMBOL
// ?Execute@CAM_TWN@@UAEJK@Z
// FUNCTION: cam_twn 0x10001d70 SYMBOL
// ?xyztoaxay@CAM_TWN@@QAEXMMMMMMPAM0@Z
// FUNCTION: cam_twn 0x10001f50 SYMBOL
// ?ProcessMessage@CAM_TWN@@UAEJKKK@Z
// FUNCTION: cam_twn 0x100021b0 SYMBOL
// ?chaek_free_pos@CAM_TWN@@QAEMHH@Z
// FUNCTION: cam_twn 0x100025a0 SYMBOL
// ?ProcessMessage@CAM_TWN@@UAEJPAE@Z
// FUNCTION: cam_twn 0x100028f0 SYMBOL
// ?Find@KEY_TABLE@@QAEKKK@Z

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

// STRING: cam_twn 0x10009110
// "BOOL CAM_TWN::Init(void * _API)"
// STRING: cam_twn 0x10009130
// "int CAM_TWN::CheckZombi()"
// STRING: cam_twn 0x1000914c
// "long CAM_TWN::Execute(DWORD time)"
// GLOBAL: cam_twn 0x10009170
const char g_funcXyzName[96];
// GLOBAL: cam_twn 0x100091d0
const char g_funcSetVertName[97];
// STRING: cam_twn 0x10009234
// "long CAM_TWN::ProcessMessage(DWORD Msg,DWORD wParam,DWORD lParam)"
// GLOBAL: cam_twn 0x10009278
const char g_funcCheckPosName[43];
// STRING: cam_twn 0x100092a4
// "float CAM_TWN::chaek_free_pos(int id1,int id2)"
// STRING: cam_twn 0x100092d4
// "long CAM_TWN::ProcessMessage(BYTE* pData)"

// STRING: cam_twn 0x1000b040
// "model"
// STRING: cam_twn 0x1000b048
// "ball.cff"
// STRING: cam_twn 0x1000b054
// "zombi"
// STRING: cam_twn 0x1000b05c
// "drunkard"
// STRING: cam_twn 0x1000b068
// "man"
// STRING: cam_twn 0x1000b06c
// "l"
// STRING: cam_twn 0x1000b070
// "man"
// STRING: cam_twn 0x1000b074
// "l"
// STRING: cam_twn 0x1000b078
// "man"
// STRING: cam_twn 0x1000b07c
// "man"
// STRING: cam_twn 0x1000b080
// "man"
// STRING: cam_twn 0x1000b084
// "man"
// STRING: cam_twn 0x1000b0a4
// "RESOURCE\\INI\\controls.ini"
// STRING: cam_twn 0x1000b0c0
// "control%d"
// STRING: cam_twn 0x1000b0cc
// "Controls"
// STRING: cam_twn 0x1000b0d8
// "%d,%d,%d,%d,%d"
// GLOBAL: cam_twn 0x1000bcb0
LOG * g_log;
// GLOBAL: cam_twn 0x1000bcb4
void * g_controls;
// GLOBAL: cam_twn 0x100098f8
void * _TI1H;

// VTABLE: cam_twn 0x100090c0
// class GAME_ENTITY {};
// VTABLE: cam_twn 0x100090ec
// class Entity {};
// VTABLE: cam_twn 0x10009300
// class CAM_TWN {};
