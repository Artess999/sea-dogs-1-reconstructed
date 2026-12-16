// reccmp catalogue for sea.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py: 24 module bodies in the prefix
// 0x10001000..0x100033C0, then the CRT/library.

// FUNCTION: sea 0x10001000 SYMBOL
// ??0SEA_BASE@@QAE@XZ
// FUNCTION: sea 0x10001050 SYMBOL
// ?f4@Entity@@UAEKKK@Z
// FUNCTION: sea 0x10001060 SYMBOL
// ?Init@Entity@@UAEKPAX@Z
// FUNCTION: sea 0x10001070 SYMBOL
// ?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z
// FUNCTION: sea 0x10001080 SYMBOL
// ?f5@Entity@@UAEKKKK@Z
// FUNCTION: sea 0x10001090 SYMBOL
// ??_GEntity@@UAEPAXI@Z
// FUNCTION: sea 0x100010b0 SYMBOL
// ?Init@SEA_BASE@@UAEKPAX@Z
// FUNCTION: sea 0x100010c0 SYMBOL
// ?ProcessMessage@SEA_BASE@@UAEKPAUMESSAGE@@@Z
// FUNCTION: sea 0x100010d0 SYMBOL
// ?Set6@SEA_BASE@@UAEKMMMMMM@Z
// FUNCTION: sea 0x10001120 SYMBOL
// ?SetValue@SEA_BASE@@UAEKKM@Z
// FUNCTION: sea 0x10001140 SYMBOL
// ?f4@SEA_BASE@@UAEKKK@Z
// FUNCTION: sea 0x10001150 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z
// FUNCTION: sea 0x10001190 SYMBOL
// ?f9@SEA@@UAEXKKKKK@Z
// FUNCTION: sea 0x100011a0 SYMBOL
// ?Init@SEA@@UAEKPAX@Z
// FUNCTION: sea 0x10001530 SYMBOL
// ?GetSaved@SEA@@UAEKXZ
// FUNCTION: sea 0x10001540 SYMBOL
// ??_GSEA@@UAEPAXI@Z
// FUNCTION: sea 0x100015c0 SYMBOL
// ?f4@SEA@@UAEKKK@Z
// FUNCTION: sea 0x10002830 SYMBOL
// ?Realize@SEA@@UAEKK@Z
// FUNCTION: sea 0x10002c50 SYMBOL
// ?BuildWaveTables@SEA@@QAEXXZ
// FUNCTION: sea 0x10002e70 SYMBOL
// ?GenerateCosTable@SEA@@QAEXXZ
// FUNCTION: sea 0x10002f60 SYMBOL
// ?WaveHeight@SEA@@UAEMMM@Z
// FUNCTION: sea 0x10003040 SYMBOL
// ?ProcessMessage@SEA@@UAEKPAUMESSAGE@@@Z
// FUNCTION: sea 0x100032d0 SYMBOL
// ?SetSaved@SEA@@UAEKK@Z
// FUNCTION: sea 0x100032f0 SYMBOL
// ?Build@SEA_MATRIX@@QAEXMMMMMMM@Z

// LIBRARY: sea 0x100033c0 SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: sea 0x1000341b SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: sea 0x10003429 SYMBOL
// _floor
// LIBRARY: sea 0x100034f8 SYMBOL
// _ceil
// LIBRARY: sea 0x100035c8 SYMBOL
// __ftol
// LIBRARY: sea 0x100035ef SYMBOL
// _rand
// LIBRARY: sea 0x10003610 SYMBOL
// __CIpow
// LIBRARY: sea 0x10003629 SYMBOL
// _pow
// LIBRARY: sea 0x1000382d SYMBOL
// __CRT_INIT@12
// LIBRARY: sea 0x100038e5 SYMBOL
// __DllMainCRTStartup@12
// LIBRARY: sea 0x100056c8 SYMBOL
// _DllMain@12
// LIBRARY: sea 0x100069e0 SYMBOL
// _memset

// GLOBAL: sea 0x1000b030
char g_coordinatorInit[12];
// GLOBAL: sea 0x1000b03c
char g_coordinator[12];
// GLOBAL: sea 0x1000b048
char g_island[7];
// GLOBAL: sea 0x1000bb14
float g_waveCoef[14];
// GLOBAL: sea 0x1000bb50
float g_ampSq[4];
// GLOBAL: sea 0x1000bb60
float g_amp[4];
// GLOBAL: sea 0x1000bb70
float g_waveTime;
// GLOBAL: sea 0x1000bb74
float g_cosTable[1024];
// GLOBAL: sea 0x1000cb70
float g_sinWave[4];
// GLOBAL: sea 0x1000cb74
// ___fastflag
// GLOBAL: sea 0x1000cb84
float g_heightAbs;
// GLOBAL: sea 0x1000cb8c
float g_heightSum;
// GLOBAL: sea 0x1000cba0
float g_heightInv;
// GLOBAL: sea 0x1000cba8
float g_phaseData[14];
// GLOBAL: sea 0x1000cbe0
float g_cosWave[4];
// GLOBAL: sea 0x1000cbf4
float g_tableScale;

// VTABLE: sea 0x1000a0a0
// class SEA_BASE {};
// VTABLE: sea 0x1000a0cc
// class Entity {};
// VTABLE: sea 0x1000a0f0
// class SEA {};
