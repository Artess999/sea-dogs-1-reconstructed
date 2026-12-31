// reccmp catalogue for nsea.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module prefix 0x10001000..0x10005bb0
// includes the split CreateEntity/Init/NSEA constructor inside IDA's merged
// 0x10001480 procedure, the four compiler dynamic initializer pairs, the array
// constructor/destructor iterators and the two empty element ctor/dtor stubs.

// FUNCTION: nsea 0x10001000 SYMBOL
// ??0GAME_ENTITY@@QAE@XZ
// FUNCTION: nsea 0x10001050 SYMBOL
// ??_GNSEA_MID@@UAEPAXI@Z
// FUNCTION: nsea 0x10001070 SYMBOL
// ?Init@Entity@@UAEHPAX@Z
// FUNCTION: nsea 0x10001080 SYMBOL
// ?Realize@Entity@@UAEJKJ@Z
// FUNCTION: nsea 0x10001090 SYMBOL
// ?ProcessMessage@Entity@@UAEJPAE@Z
// FUNCTION: nsea 0x100010a0 SYMBOL
// ?ProcessMessage@Entity@@UAEJKKK@Z
// FUNCTION: nsea 0x100010b0 SYMBOL
// ?Init@GAME_ENTITY@@UAEHPAX@Z
// FUNCTION: nsea 0x100010c0 SYMBOL
// ?Execute@GAME_ENTITY@@UAEJK@Z
// FUNCTION: nsea 0x100010d0 SYMBOL
// ?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z
// FUNCTION: nsea 0x10001120 SYMBOL
// ?SetValue@GAME_ENTITY@@UAEKKM@Z
// FUNCTION: nsea 0x10001140 SYMBOL
// ?Realize@GAME_ENTITY@@UAEJKJ@Z
// FUNCTION: nsea 0x10001150 SYMBOL
// ?Mat3MulVec@@YIPAUCVECTOR@@PAU1@PBUNSEA_MAT3@@PBU1@@Z
// FUNCTION: nsea 0x100011c0 SYMBOL
// ?Mat3MulMat@@YIPAUNSEA_MAT3@@PAU1@PBU1@1@Z
// FUNCTION: nsea 0x100012d0 SYMBOL
// ?Mat3Scale@@YIPAUNSEA_MAT3@@PAU1@PBUCVECTOR@@@Z
// FUNCTION: nsea 0x10001330
// $E2
// FUNCTION: nsea 0x10001340
// $E1
// FUNCTION: nsea 0x10001390
// $E5
// FUNCTION: nsea 0x100013a0
// $E4
// FUNCTION: nsea 0x100013e0
// $E8
// FUNCTION: nsea 0x100013f0
// $E7
// FUNCTION: nsea 0x10001430
// $E11
// FUNCTION: nsea 0x10001440
// $E10
// FUNCTION: nsea 0x10001480 SYMBOL
// ?CreateEntity@@YAPAVEntity@@XZ
// FUNCTION: nsea 0x100014a0 SYMBOL
// ?Init@NSEA@@UAEHPAX@Z
// FUNCTION: nsea 0x10001560 SYMBOL
// ??0NSEA@@QAE@XZ
// FUNCTION: nsea 0x10001780 SYMBOL
// ?GetHeight@NSEA_MID@@UAEMKK@Z
// FUNCTION: nsea 0x10001790 SYMBOL
// ?GetFlags@NSEA_MID@@UAEKXZ
// FUNCTION: nsea 0x100017a0 SYMBOL
// ?SetData@NSEA_MID@@UAEXKKKKK@Z
// FUNCTION: nsea 0x100017b0 SYMBOL
// ??_GNSEA@@UAEPAXI@Z
// FUNCTION: nsea 0x100017d0 SYMBOL
// ??_H@YGXPAXIHP6EX0@Z@Z
// FUNCTION: nsea 0x10001800 SYMBOL
// ??_I@YGXPAXIHP6EX0@Z@Z
// FUNCTION: nsea 0x10001840 SYMBOL
// ??1NSEA@@UAE@XZ
// FUNCTION: nsea 0x10001900 SYMBOL
// ?Realize@NSEA@@UAEJKJ@Z
// FUNCTION: nsea 0x10001a50 SYMBOL
// ?Execute@NSEA@@UAEJK@Z
// FUNCTION: nsea 0x10001ac0 SYMBOL
// ?ProcessMessage@NSEA@@UAEJPAE@Z
// FUNCTION: nsea 0x10001ad0 SYMBOL
// ?UpdateTransform@NSEA@@QAEXMMMMMMMMMM@Z
// FUNCTION: nsea 0x100021b0 SYMBOL
// ?CalcDistanceFactor@NSEA@@QAEMUCVECTOR@@@Z
// FUNCTION: nsea 0x10002370 SYMBOL
// ?UpdateLodLevels@NSEA@@QAEXUCVECTOR@@0@Z
// FUNCTION: nsea 0x10002540 SYMBOL
// ?TestPoint@NSEA@@QAEHUCVECTOR@@@Z
// FUNCTION: nsea 0x100026c0 SYMBOL
// ?TestBox@NSEA@@QAEHUCVECTOR@@0@Z
// FUNCTION: nsea 0x100028d0 SYMBOL
// ?BuildQuadtree@NSEA@@QAEXHHHH@Z
// FUNCTION: nsea 0x10002b20 SYMBOL
// ?NeighborBottom@NSEA@@QAEDHHH@Z
// FUNCTION: nsea 0x10002bb0 SYMBOL
// ?NeighborTop@NSEA@@QAEDHHH@Z
// FUNCTION: nsea 0x10002c50 SYMBOL
// ?NeighborLeft@NSEA@@QAEDHHH@Z
// FUNCTION: nsea 0x10002cf0 SYMBOL
// ?NeighborRight@NSEA@@QAEDHHH@Z
// FUNCTION: nsea 0x10002d80 SYMBOL
// ?NeighborBottomLeft@NSEA@@QAEDHHH@Z
// FUNCTION: nsea 0x10002df0 SYMBOL
// ?NeighborBottomRight@NSEA@@QAEDHHH@Z
// FUNCTION: nsea 0x10002e60 SYMBOL
// ?NeighborTopLeft@NSEA@@QAEDHHH@Z
// FUNCTION: nsea 0x10002ed0 SYMBOL
// ?NeighborTopRight@NSEA@@QAEDHHH@Z
// FUNCTION: nsea 0x10002f40 SYMBOL
// ?GeneratePatch@NSEA@@QAEXHHH@Z
// FUNCTION: nsea 0x10003320 SYMBOL
// ?FillPatchVertices@NSEA@@QAEXPAUNSEA_VERTEX@@HHHH@Z
// FUNCTION: nsea 0x100038b0 SYMBOL
// ?AddRowCorrection@NSEA@@QAEXPAUNSEA_VERTEX@@HHHH@Z
// FUNCTION: nsea 0x10003b10 SYMBOL
// ?AddColumnCorrection@NSEA@@QAEXPAUNSEA_VERTEX@@HHHH@Z
// FUNCTION: nsea 0x10003da0 SYMBOL
// ?AddCornerVertex@NSEA@@QAEXPAUNSEA_VERTEX@@HHH@Z
// FUNCTION: nsea 0x10003ed0 SYMBOL
// ?ColorizeVertices@NSEA@@QAEXXZ
// FUNCTION: nsea 0x100041a0 SYMBOL
// ?Vec3Set@@YIPAUCVECTOR@@PAU1@MMM@Z
// FUNCTION: nsea 0x100041c0 SYMBOL
// ?Copy@CVECTOR@@QAEPAU1@PBU1@@Z
// FUNCTION: nsea 0x100041e0 SYMBOL
// ?Vec3Div@@YIPAUCVECTOR@@PAU1@PBU1@M@Z
// FUNCTION: nsea 0x10004220 SYMBOL
// ?BuildPatch@NSEA@@QAEXHHHHH@Z
// FUNCTION: nsea 0x10005200
// NormalRandom
// FUNCTION: nsea 0x10005250 SYMBOL
// ??0NSEA_GRID_CELL@@QAE@XZ
// FUNCTION: nsea 0x10005260 SYMBOL
// ??1NSEA_COMPLEX@@QAE@XZ
// FUNCTION: nsea 0x10005270 SYMBOL
// ?GenerateSpectrum@NSEA_LOD@@QAEXMMMMM@Z
// FUNCTION: nsea 0x100053e0 SYMBOL
// ?FFT1D@@YIXHPAUNSEA_GRID_CELL@@H@Z
// FUNCTION: nsea 0x10005690 SYMBOL
// ?Copy@NSEA_COMPLEX@@QAEPAU1@PBU1@@Z
// FUNCTION: nsea 0x100056b0 SYMBOL
// ?FFT2D@@YIXHPAUNSEA_GRID_CELL@@@Z
// FUNCTION: nsea 0x10005700 SYMBOL
// ?Update@NSEA_LOD@@QAEXM@Z
// FUNCTION: nsea 0x10005b60 SYMBOL
// ?UpdateBounds@NSEA_LOD@@QAEXXZ
// FUNCTION: nsea 0x10005bb0 SYMBOL
// ?GetHeight@NSEA@@UAEMKK@Z
// LIBRARY: nsea 0x10005bc0 SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: nsea 0x10005bcb SYMBOL
// __fpmath
// LIBRARY: nsea 0x10005be2 SYMBOL
// nullsub_3
// LIBRARY: nsea 0x10005be3 SYMBOL
// __cfltcvt_init
// LIBRARY: nsea 0x10005c1b SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: nsea 0x10005c2c SYMBOL
// __ftol
// LIBRARY: nsea 0x10005c53 SYMBOL
// _rand
// LIBRARY: nsea 0x10005c71 SYMBOL
// __CRT_INIT@12
// LIBRARY: nsea 0x10005d29 SYMBOL
// DllEntryPoint
// LIBRARY: nsea 0x10005dc6 SYMBOL
// __amsg_exit
// LIBRARY: nsea 0x10005df9 SYMBOL
// _free
// LIBRARY: nsea 0x10005e28 SYMBOL
// __setdefaultprecision
// LIBRARY: nsea 0x10005e3a SYMBOL
// __ms_p5_test_fdiv
// LIBRARY: nsea 0x10005e78 SYMBOL
// __ms_p5_mp_test_fdiv
// LIBRARY: nsea 0x10005ea1 SYMBOL
// __forcdecpt
// LIBRARY: nsea 0x10005efb SYMBOL
// __cropzeros
// LIBRARY: nsea 0x10005f49 SYMBOL
// __positive
// LIBRARY: nsea 0x10005f61 SYMBOL
// __fassign
// LIBRARY: nsea 0x10005f9f SYMBOL
// __cftoe
// LIBRARY: nsea 0x100060a3 SYMBOL
// __cftof
// LIBRARY: nsea 0x10006181 SYMBOL
// __cftog
// LIBRARY: nsea 0x1000621c SYMBOL
// __cftoe_g
// LIBRARY: nsea 0x10006243 SYMBOL
// __cftof_g
// LIBRARY: nsea 0x10006266 SYMBOL
// __cfltcvt
// LIBRARY: nsea 0x100062b7 SYMBOL
// __shift
// LIBRARY: nsea 0x100062dc SYMBOL
// _malloc
// LIBRARY: nsea 0x100062ee SYMBOL
// __nh_malloc
// LIBRARY: nsea 0x1000631a SYMBOL
// __heap_alloc
// LIBRARY: nsea 0x10006350 SYMBOL
// __cinit
// LIBRARY: nsea 0x1000637d SYMBOL
// __exit
// LIBRARY: nsea 0x1000638e SYMBOL
// __cexit
// LIBRARY: nsea 0x1000639d SYMBOL
// _doexit
// LIBRARY: nsea 0x10006436 SYMBOL
// __initterm
// LIBRARY: nsea 0x10006450 SYMBOL
// __heap_init
// LIBRARY: nsea 0x1000648c SYMBOL
// __heap_term
// LIBRARY: nsea 0x10006501 SYMBOL
// __ioinit
// LIBRARY: nsea 0x100066ac SYMBOL
// __ioterm
// LIBRARY: nsea 0x100066cf SYMBOL
// __setenvp
// LIBRARY: nsea 0x10006788 SYMBOL
// __setargv
// LIBRARY: nsea 0x10006821 SYMBOL
// _parse_cmdline
// LIBRARY: nsea 0x100069d5 SYMBOL
// ___crtGetEnvironmentStringsA
// LIBRARY: nsea 0x10006b07 SYMBOL
// _DllMain@12
// LIBRARY: nsea 0x10006b27 SYMBOL
// __FF_MSGBANNER
// LIBRARY: nsea 0x10006b60 SYMBOL
// __NMSG_WRITE
// LIBRARY: nsea 0x10006cb3 SYMBOL
// ___sbh_heap_init
// LIBRARY: nsea 0x10006cf1 SYMBOL
// ___sbh_find_block
// LIBRARY: nsea 0x10006d1c SYMBOL
// ___sbh_free_block
// LIBRARY: nsea 0x10007047 SYMBOL
// ___sbh_alloc_block
// LIBRARY: nsea 0x10007350 SYMBOL
// ___sbh_alloc_new_region
// LIBRARY: nsea 0x10007401 SYMBOL
// ___sbh_alloc_new_group
// LIBRARY: nsea 0x100074fc SYMBOL
// __control87
// LIBRARY: nsea 0x10007531 SYMBOL
// __controlfp
// LIBRARY: nsea 0x10007547 SYMBOL
// __abstract_cw
// LIBRARY: nsea 0x100075d9 SYMBOL
// __hw_cw
// LIBRARY: nsea 0x10007662 SYMBOL
// __isctype
// LIBRARY: nsea 0x100076d7 SYMBOL
// _tolower
// LIBRARY: nsea 0x100077a2 SYMBOL
// __ZeroTail
// LIBRARY: nsea 0x100077eb SYMBOL
// __IncMan
// LIBRARY: nsea 0x10007841 SYMBOL
// __RoundMan
// LIBRARY: nsea 0x100078cd SYMBOL
// __CopyMan
// LIBRARY: nsea 0x100078e8 SYMBOL
// __FillZeroMan
// LIBRARY: nsea 0x100078f4 SYMBOL
// __IsZeroMan
// LIBRARY: nsea 0x1000790f SYMBOL
// __ShrMan
// LIBRARY: nsea 0x1000799c SYMBOL
// __ld12cvt
// LIBRARY: nsea 0x10007b08 SYMBOL
// sub_10007B08
// LIBRARY: nsea 0x10007b1e SYMBOL
// sub_10007B1E
// LIBRARY: nsea 0x10007b34 SYMBOL
// sub_10007B34
// LIBRARY: nsea 0x10007b61 SYMBOL
// sub_10007B61
// LIBRARY: nsea 0x10007b90 SYMBOL
// _strcpy
// LIBRARY: nsea 0x10007ba0 SYMBOL
// _strcat
// LIBRARY: nsea 0x10007c80 SYMBOL
// __fptostr
// LIBRARY: nsea 0x10007cf7 SYMBOL
// __fltout
// LIBRARY: nsea 0x10007d5b SYMBOL
// ___dtold
// LIBRARY: nsea 0x10007e20 SYMBOL
// _memset
// LIBRARY: nsea 0x10007e80 SYMBOL
// _memcpy
// LIBRARY: nsea 0x100081c0 SYMBOL
// _strlen
// LIBRARY: nsea 0x1000823b SYMBOL
// __fptrap
// LIBRARY: nsea 0x10008242 SYMBOL
// sub_10008242
// LIBRARY: nsea 0x10008244 SYMBOL
// __callnewh
// LIBRARY: nsea 0x1000825f SYMBOL
// __setmbcp
// LIBRARY: nsea 0x100083f8 SYMBOL
// _getSystemCP
// LIBRARY: nsea 0x10008442 SYMBOL
// _CPtoLCID
// LIBRARY: nsea 0x10008475 SYMBOL
// _setSBCS
// LIBRARY: nsea 0x1000849e SYMBOL
// _setSBUpLow
// LIBRARY: nsea 0x10008623 SYMBOL
// ___initmbctable
// LIBRARY: nsea 0x10008640 SYMBOL
// _memcpy_0
// LIBRARY: nsea 0x10008975 SYMBOL
// ___crtMessageBoxA
// LIBRARY: nsea 0x10008a00 SYMBOL
// _strncpy
// LIBRARY: nsea 0x10008afe SYMBOL
// ___crtGetStringTypeA
// LIBRARY: nsea 0x10008c47 SYMBOL
// ___crtLCMapStringA
// LIBRARY: nsea 0x10008e6b SYMBOL
// _strncnt
// LIBRARY: nsea 0x10008e96 SYMBOL
// ___addl
// LIBRARY: nsea 0x10008eb7 SYMBOL
// ___add_12
// LIBRARY: nsea 0x10008f15 SYMBOL
// ___shl_12
// LIBRARY: nsea 0x10008f43 SYMBOL
// ___shr_12
// LIBRARY: nsea 0x10008f70 SYMBOL
// ___mtold12
// LIBRARY: nsea 0x10009037 SYMBOL
// ___strgtold12
// LIBRARY: nsea 0x10009508 SYMBOL
// _$I10_OUTPUT
// LIBRARY: nsea 0x1000979c SYMBOL
// __global_unwind2
// LIBRARY: nsea 0x100097bc SYMBOL
// __unwind_handler
// LIBRARY: nsea 0x100097de SYMBOL
// __local_unwind2
// LIBRARY: nsea 0x10009846 SYMBOL
// __abnormal_termination
// LIBRARY: nsea 0x10009869 SYMBOL
// __NLG_Notify1
// LIBRARY: nsea 0x10009872 SYMBOL
// __NLG_Notify
// LIBRARY: nsea 0x10009894 SYMBOL
// __except_handler3
// LIBRARY: nsea 0x10009951 SYMBOL
// __seh_longjmp_unwind@4
// LIBRARY: nsea 0x10009970 SYMBOL
// __alloca_probe
// LIBRARY: nsea 0x1000999f SYMBOL
// ___ld12mul
// LIBRARY: nsea 0x10009bbf SYMBOL
// ___multtenpow12
// LIBRARY: nsea 0x10009c3c SYMBOL
// RtlUnwind

// STRING: nsea 0x1000b040
// "\\sky\\sky_env.tf"
// GLOBAL: nsea 0x1000b7d0
NSEA_VEC3 g_ambientColor;
// GLOBAL: nsea 0x1000b7e0
NSEA_VEC3 g_specularTint;
// GLOBAL: nsea 0x1000b7f0
NSEA_VEC3 g_deadVecC;
// GLOBAL: nsea 0x1000b800
NSEA_VEC3 g_deadVecB;
// GLOBAL: nsea 0x1000b80c
float g_nseaTime;

// VTABLE: nsea 0x1000a098
class GAME_ENTITY {};
// VTABLE: nsea 0x1000a0c4
class Entity {};
// VTABLE: nsea 0x1000a100
class NSEA {};
// VTABLE: nsea 0x1000a138
class NSEA_MID {};
