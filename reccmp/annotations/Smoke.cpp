// reccmp catalogue for Smoke.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py plus the two scalar deleting destructors that
// the inventory leaves as unknown, the IDA/Ghidra split of the catch funclets
// inside CSmokeContainer::ProcessMessage, and the compiler-generated SEH
// handler at the tail of .text.

// FUNCTION: Smoke 0x10001000 SYMBOL
// ??0GAME_ENTITY@@QAE@XZ
// FUNCTION: Smoke 0x10001050 SYMBOL
// ?Init@Entity@@UAEHPAX@Z
// FUNCTION: Smoke 0x10001060 SYMBOL
// ?Realize@Entity@@UAEJKJ@Z
// FUNCTION: Smoke 0x10001070 SYMBOL
// ?ProcessMessage@Entity@@UAEJPAE@Z
// FUNCTION: Smoke 0x10001080 SYMBOL
// ?ProcessMessage@Entity@@UAEJKKK@Z
// FUNCTION: Smoke 0x10001090 SYMBOL
// ??_EGAME_ENTITY@@UAEPAXI@Z
// FUNCTION: Smoke 0x100010b0 SYMBOL
// ?Init@GAME_ENTITY@@UAEHPAX@Z
// FUNCTION: Smoke 0x100010c0 SYMBOL
// ?Execute@GAME_ENTITY@@UAEJK@Z
// FUNCTION: Smoke 0x100010d0 SYMBOL
// ?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z
// FUNCTION: Smoke 0x10001120 SYMBOL
// ?SetValue@GAME_ENTITY@@UAEKKM@Z
// FUNCTION: Smoke 0x10001140 SYMBOL
// ?Realize@GAME_ENTITY@@UAEJKJ@Z
// FUNCTION: Smoke 0x10001150 SYMBOL
// ??0CFireFort@@QAE@XZ
// FUNCTION: Smoke 0x10001180 SYMBOL
// ??_GCFireFort@@UAEPAXI@Z
// FUNCTION: Smoke 0x100011c0 SYMBOL
// ??1CFireFort@@UAE@XZ
// FUNCTION: Smoke 0x100011f0 SYMBOL
// ?Init@CFireFort@@QAEXMMMJ@Z
// FUNCTION: Smoke 0x10001290 SYMBOL
// ?Reset@CFireFort@@QAEXXZ
// FUNCTION: Smoke 0x100012d0 SYMBOL
// ?Update@CFireFort@@QAEXMMMH@Z
// FUNCTION: Smoke 0x10001440 SYMBOL
// ?SetUV@CFireFort@@QAEXHH@Z
// FUNCTION: Smoke 0x100014d0 SYMBOL
// ?Prepare@CFireFort@@QAEXMMM@Z
// FUNCTION: Smoke 0x10001740 SYMBOL
// ?SetQuad@CFireFort@@QAEXHMMMMMM@Z
// FUNCTION: Smoke 0x100017d0 SYMBOL
// ?Draw@CFireFort@@QAEXPAVSERVICE@@@Z
// FUNCTION: Smoke 0x100018c0 SYMBOL
// ??0CSmoke@@QAE@XZ
// FUNCTION: Smoke 0x10001920 SYMBOL
// ??_GCSmoke@@UAEPAXI@Z
// FUNCTION: Smoke 0x10001950 SYMBOL
// ??1CSmoke@@UAE@XZ
// FUNCTION: Smoke 0x10001970 SYMBOL
// ?Init@CSmoke@@QAEXMMMHPAMJKMM@Z
// FUNCTION: Smoke 0x10001a70 SYMBOL
// ?Transform@CSmoke@@QAEXPAM@Z
// FUNCTION: Smoke 0x10001ad0 SYMBOL
// ?Update@CSmoke@@QAEXKMM@Z
// FUNCTION: Smoke 0x10001d10 SYMBOL
// ?Draw@CSmoke@@QAEXPAVSERVICE@@@Z
// FUNCTION: Smoke 0x10001e90 SYMBOL
// ?SpawnParticle@CSmoke@@QAEEHMM@Z
// FUNCTION: Smoke 0x100020d0 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z
// FUNCTION: Smoke 0x10002120 SYMBOL
// ??_GCSmokeContainer@@UAEPAXI@Z
// FUNCTION: Smoke 0x10002160 SYMBOL
// ?Init@CSmokeContainer@@UAEHPAX@Z
// FUNCTION: Smoke 0x10002220 SYMBOL
// ?ProcessMessage@CSmokeContainer@@UAEJPAE@Z
// FUNCTION: Smoke 0x100023c0 SYMBOL
// ?Realize@CSmokeContainer@@UAEJKJ@Z
// FUNCTION: Smoke 0x10002400 SYMBOL
// ?Execute@CSmokeContainer@@UAEJK@Z

// LIBRARY: Smoke 0x10002490 SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: Smoke 0x1000249b SYMBOL
// __fpmath
// LIBRARY: Smoke 0x100024b3 SYMBOL
// __cfltcvt_init
// LIBRARY: Smoke 0x100024ec SYMBOL
// __ftol
// LIBRARY: Smoke 0x10002513 SYMBOL
// _rand
// LIBRARY: Smoke 0x10002531 SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: Smoke 0x10002942 SYMBOL
// __CxxThrowException@8
// LIBRARY: Smoke 0x1000297c SYMBOL
// __CRT_INIT@12
// LIBRARY: Smoke 0x10002a34 SYMBOL
// DllEntryPoint
// LIBRARY: Smoke 0x100041f3 SYMBOL
// _DllMain@12

// GLOBAL: Smoke 0x100080f8
const float s_firePhaseSpeed[4];
// GLOBAL: Smoke 0x10008178
const char s_processMessageName[45];
// GLOBAL: Smoke 0x100086b8
void * _TI1H;
// GLOBAL: Smoke 0x10009030
long g_fireFortTexture;
// STRING: Smoke 0x10009034
// "fortfire"
// STRING: Smoke 0x10009040
// "fire_fort.tf"
// STRING: Smoke 0x10009050
// "smoke_n.tf"
// STRING: Smoke 0x1000905c
// "coordinator"
// STRING: Smoke 0x10009068
// "coordinator"
// GLOBAL: Smoke 0x10009860
SOUND_API * g_soundService;
// GLOBAL: Smoke 0x10009864
LOG * g_log;

// VTABLE: Smoke 0x100080a8
// class GAME_ENTITY {};
// VTABLE: Smoke 0x100080d4
// class Entity {};
// VTABLE: Smoke 0x10008108
// class CFireFort {};
// VTABLE: Smoke 0x10008138
// class CSmoke {};
// VTABLE: Smoke 0x100081a8
// class CSmokeContainer {};