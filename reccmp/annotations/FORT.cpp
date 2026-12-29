// reccmp catalogue for FORT.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py and the reference disassembly: the GAME_ENTITY
// methods, the shared Entity bodies, the export, the FORT destructor, Init,
// ProcessMessage, f4, Realize and the four target helpers.

// FUNCTION: FORT 0x10001000 SYMBOL
// ??0GAME_ENTITY@@QAE@XZ
// FUNCTION: FORT 0x10001050 SYMBOL
// ?f2@Entity@@UAEKK@Z
// FUNCTION: FORT 0x10001060 SYMBOL
// ?CreateState@Entity@@UAEKKK@Z
// FUNCTION: FORT 0x10001070 SYMBOL
// ?ProcessMessage@Entity@@UAEJKKK@Z
// FUNCTION: FORT 0x10001080 SYMBOL
// ?Init@Entity@@UAEHPAX@Z
// FUNCTION: FORT 0x10001090 SYMBOL
// ??_GEntity@@UAEPAXI@Z
// FUNCTION: FORT 0x100010b0 SYMBOL
// ?Init@GAME_ENTITY@@UAEHPAX@Z
// FUNCTION: FORT 0x100010c0 SYMBOL
// ?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z
// FUNCTION: FORT 0x10001110 SYMBOL
// ?SetValue@GAME_ENTITY@@UAEKKM@Z
// FUNCTION: FORT 0x10001130 SYMBOL
// ?ProcessMessage@GAME_ENTITY@@UAEJPAE@Z
// FUNCTION: FORT 0x10001140 SYMBOL
// ?Realize@GAME_ENTITY@@UAEJKJ@Z
// FUNCTION: FORT 0x10001150 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z
// FUNCTION: FORT 0x10001180 SYMBOL
// ??_EFORT@@UAEPAXI@Z
// FUNCTION: FORT 0x100011e0 SYMBOL
// ?Init@FORT@@UAEHPAX@Z
// FUNCTION: FORT 0x10001370 SYMBOL
// ?ProcessMessage@FORT@@UAEJPAE@Z
// FUNCTION: FORT 0x100017e0 SYMBOL
// ?Realize@FORT@@UAEJKJ@Z
// FUNCTION: FORT 0x10001820 SYMBOL
// ?Execute@FORT@@UAEJK@Z
// FUNCTION: FORT 0x10001900 SYMBOL
// ?FindTarget@FORT@@QAEXMMMMM@Z
// FUNCTION: FORT 0x10001c90 SYMBOL
// ?UpdateTarget@FORT@@QAEDKH@Z
// FUNCTION: FORT 0x10001e10 SYMBOL
// ?CollectTargets@FORT@@QAEXHMMM@Z
// FUNCTION: FORT 0x10001fa0 SYMBOL
// ?ReleaseTargets@FORT@@QAEXH@Z

// LIBRARY: FORT 0x10002060 SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: FORT 0x1000206b SYMBOL
// __fpmath
// LIBRARY: FORT 0x10002083 SYMBOL
// __cfltcvt_init
// LIBRARY: FORT 0x100020bb SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: FORT 0x10002508 SYMBOL
// _rand
// LIBRARY: FORT 0x100024ce SYMBOL
// __CxxThrowException@8
// LIBRARY: FORT 0x100025c3 SYMBOL
// __CRT_INIT@12
// LIBRARY: FORT 0x1000267b SYMBOL
// __DllMainCRTStartup@12
// LIBRARY: FORT 0x10004627 SYMBOL
// _DllMain@12
// LIBRARY: FORT 0x10004e70 SYMBOL
// _strcpy
// LIBRARY: FORT 0x10005100 SYMBOL
// _memset

// STRING: FORT 0x100080f8
// "FORT::Init(void * _API)"
// STRING: FORT 0x10008110
// "FORT::ProcessMessage(LPBYTE pData)"
// STRING: FORT 0x10008134
// "FORT::Execute(DWORD Time)"
// STRING: FORT 0x10009030
// "smoke"
// STRING: FORT 0x10009038
// "damage"
// STRING: FORT 0x10009040
// "fort_cannon"
// STRING: FORT 0x1000904c
// "fort_cannon"
// STRING: FORT 0x10009058
// "fort"
// STRING: FORT 0x10009060
// "fsll"
// STRING: FORT 0x10009068
// "ll_fff"
// STRING: FORT 0x10009070
// "fhit"
// STRING: FORT 0x10009078
// "FORT::Execute(SystemData[LOGIC_POINTER] == 0)"
// STRING: FORT 0x100090a8
// "ss"
// STRING: FORT 0x100090ac
// "explosion"
// STRING: FORT 0x100090b8
// "l_l_fff_ff"
// GLOBAL: FORT 0x10009960
void * g_log;
// GLOBAL: FORT 0x10008678
void * _TI1H;
// GLOBAL: FORT 0x100087a8
void * _TI2PAD;

// VTABLE: FORT 0x100080a8
// class GAME_ENTITY {};
// VTABLE: FORT 0x100080d4
// class Entity {};
// VTABLE: FORT 0x10008150
// class FORT {};

