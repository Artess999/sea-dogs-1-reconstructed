// reccmp catalogue for Cinema.
// Nameref markers only; not compiled and in no project.

// FUNCTION: Cinema 0x10001000 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z

// FUNCTION: Cinema 0x10001020 SYMBOL
// ??_GCINEMA@@UAEPAXI@Z

// FUNCTION: Cinema 0x10001040 SYMBOL
// ?Init@CINEMA@@UAEKPAX@Z

// FUNCTION: Cinema 0x10001190 SYMBOL
// ??1CINEMA@@UAE@XZ

// FUNCTION: Cinema 0x10001280 SYMBOL
// ?Execute@CINEMA@@UAEKK@Z

// FUNCTION: Cinema 0x10001290 SYMBOL
// ?LoadState@Entity@@UAEKK@Z

// FUNCTION: Cinema 0x100012a0 SYMBOL
// ?CreateState@Entity@@UAEKKK@Z

// FUNCTION: Cinema 0x100012b0 SYMBOL
// ?f5@Entity@@UAEKKKK@Z

// FUNCTION: Cinema 0x100012c0 SYMBOL
// ??_GEntity@@UAEPAXI@Z

// FUNCTION: Cinema 0x100012e0 SYMBOL
// ?Realize@CINEMA@@UAEKK@Z

// FUNCTION: Cinema 0x10001580 SYMBOL
// ?f4@CINEMA@@UAEKKK@Z

// FUNCTION: Cinema 0x10001590 SYMBOL
// ?ProcessMessage@CINEMA@@UAEKPAUMESSAGE@@@Z

// FUNCTION: Cinema 0x10001630 SYMBOL
// ?f5@CINEMA@@UAEKKKK@Z

// FUNCTION: Cinema 0x10001670 SYMBOL
// ?StartEffect@CINEMA@@QAEXH@Z

// FUNCTION: Cinema 0x10001860 SYMBOL
// ?Next@CINEMA@@QAEKH@Z

// FUNCTION: Cinema 0x10001910 SYMBOL
// ?Load@CINEMA@@QAEXPBD@Z

// FUNCTION: Cinema 0x10001af0 SYMBOL
// ?Seek@CINEMA@@QAEKH@Z

// FUNCTION: Cinema 0x10001bb0 SYMBOL
// ?Dispatch@CINEMA@@QAEXKPBX@Z

// FUNCTION: Cinema 0x10002310 SYMBOL
// ?CreateFrameA@CINEMA@@QAEXPBD@Z

// FUNCTION: Cinema 0x100024b0 SYMBOL
// ??_ECINEMA_FRAME@@UAEPAXI@Z

// FUNCTION: Cinema 0x100024d0 SYMBOL
// ?CreateFrameB@CINEMA@@QAEXPBD@Z

// FUNCTION: Cinema 0x10002680 SYMBOL
// ?CreateFrameC@CINEMA@@QAEXPBD@Z

// FUNCTION: Cinema 0x10002860 SYMBOL
// ?Init@CINEMA_FRAME@@UAEKPAX@Z

// FUNCTION: Cinema 0x10002a20 SYMBOL
// ??1CINEMA_FRAME@@UAE@XZ

// FUNCTION: Cinema 0x10002bb0 SYMBOL
// ?OpenFile@CINEMA_FRAME@@QAEXPBD@Z

// FUNCTION: Cinema 0x10002d90 SYMBOL
// ?ParseRecords@CINEMA_FRAME@@QAEXPAXH@Z

// FUNCTION: Cinema 0x10002f50 SYMBOL
// ?CreateEventA@CINEMA_FRAME@@QAEKUCINEMA_RECORD@@PAX@Z

// FUNCTION: Cinema 0x10003060 SYMBOL
// ?Advance@CINEMA_FRAME@@QAEKPAM@Z

// FUNCTION: Cinema 0x10003150 SYMBOL
// ?ApplyEvent@CINEMA_FRAME@@QAEKUCINEMA_RECORD@@PAX@Z

// FUNCTION: Cinema 0x10003e90 SYMBOL
// ?LoadModel@CINEMA_FRAME@@QAEXPAX@Z

// FUNCTION: Cinema 0x10004110 SYMBOL
// ?Realize@CINEMA_FRAME@@UAEKK@Z

// FUNCTION: Cinema 0x10004260 SYMBOL
// ?UpdateModel@CINEMA_FRAME@@QAEXXZ

// FUNCTION: Cinema 0x100043c0 SYMBOL
// ?GetRatio@CINEMA_FRAME@@QAEHPAM@Z

// FUNCTION: Cinema 0x100044d0 SYMBOL
// ?Cleanup@CINEMA_FRAME@@QAEXXZ

// FUNCTION: Cinema 0x10004530 SYMBOL
// ?Lerp@CINEMA_FRAME@@QAEMMMM@Z

// FUNCTION: Cinema 0x10004550 SYMBOL
// ?LerpAngle@CINEMA_FRAME@@QAEMMMM@Z

// FUNCTION: Cinema 0x10004636 SYMBOL
// ??_Eifstream@@UAEPAXI@Z

// FUNCTION: Cinema 0x10004718 SYMBOL
// ??1ifstream@@UAE@XZ

// FUNCTION: Cinema 0x1000472b SYMBOL
// ?close@ifstream@@QAEXXZ

// Coverage-gap evidence in the module code range:
// 0x1000101b..0x1000103f: 5 bytes of 0x90 alignment padding, the catalogued
//   CINEMA scalar deleting destructor at 0x10001020, and 2 bytes of padding
//   before CINEMA::Init at 0x10001040; no missing function.
// 0x100022b5..0x100024cf: 3 bytes of 0x90 padding, CINEMA::Dispatch jump table
//   at 0x100022b8 (12 dwords), 40-byte switch byte table at 0x100022e8,
//   the catalogued CINEMA::CreateFrameA at 0x10002310 and CINEMA_FRAME scalar
//   deleting destructor at 0x100024b0, plus alignment padding; no missing
//   function.
// 0x10003ded..0x10003e8f: 3 bytes of 0x90 padding, CINEMA_FRAME::ApplyEvent
//   jump table at 0x10003df0 (39 dwords) and 4 bytes of 0x90 padding.
// 0x10003e99..0x10003e9e is not a separate span: it is the first six bytes of
//   the 7-byte prologue instruction `mov esi, [esp+0x274]` in
//   0x10003e90 CINEMA_FRAME::LoadModel (the structural sweep's span boundary
//   splits this instruction; IDA decodes it as one instruction).
// 0x1000b1da..0x1000bfff: CRT/exception-helper library bytes and 0xCC padding,
//   outside the module bodies; no game code.
// 0x100022e8 is the 40-byte switch byte table of CINEMA::Dispatch (data in .text), not a function.


// CRT and library bodies.

// LIBRARY: Cinema 0x1000165f SYMBOL
// _DllMain@12_1

// LIBRARY: Cinema 0x10004590 SYMBOL
// ??0ios@@IAE@XZ

// LIBRARY: Cinema 0x100045c2 SYMBOL
// ??_Gios@@UAEPAXI@Z

// LIBRARY: Cinema 0x100045de SYMBOL
// ??1ios@@UAE@XZ

// LIBRARY: Cinema 0x10004607 SYMBOL
// ?init@ios@@IAEXPAVstreambuf@@@Z

// LIBRARY: Cinema 0x10004661 SYMBOL
// ??0ifstream@@QAE@PBDHH@Z

// LIBRARY: Cinema 0x1000475a SYMBOL
// ?sputc@streambuf@@QAEHH@Z

// LIBRARY: Cinema 0x1000477c SYMBOL
// ?seekg@istream@@QAEAAV1@J@Z

// LIBRARY: Cinema 0x100047ac SYMBOL
// ?tellg@istream@@QAEJXZ

// LIBRARY: Cinema 0x100047d8 SYMBOL
// ?read@istream@@QAEAAV1@PADH@Z

// LIBRARY: Cinema 0x10004819 SYMBOL
// ??0filebuf@@QAE@XZ

// LIBRARY: Cinema 0x10004833 SYMBOL
// ??_Gfilebuf@@UAEPAXI@Z

// LIBRARY: Cinema 0x1000484f SYMBOL
// ??1filebuf@@UAE@XZ

// LIBRARY: Cinema 0x10004894 SYMBOL
// ?close@filebuf@@QAEPAV1@XZ

// LIBRARY: Cinema 0x100048c5 SYMBOL
// ?overflow@filebuf@@UAEHH@Z

// LIBRARY: Cinema 0x10004936 SYMBOL
// ?underflow@filebuf@@UAEHXZ

// LIBRARY: Cinema 0x100049c6 SYMBOL
// ?in_avail@streambuf@@QBEHXZ

// LIBRARY: Cinema 0x100049d6 SYMBOL
// ?seekoff@filebuf@@UAEJJW4seek_dir@ios@@H@Z

// LIBRARY: Cinema 0x10004a1a SYMBOL
// ?sync@filebuf@@UAEHXZ

// LIBRARY: Cinema 0x10004af2 SYMBOL
// ?setbuf@filebuf@@UAEPAVstreambuf@@PADH@Z

// LIBRARY: Cinema 0x10004b31 SYMBOL
// ??_Gistream@@UAEPAXI@Z

// LIBRARY: Cinema 0x10004b5c SYMBOL
// ??0istream@@QAE@PAVstreambuf@@@Z

// LIBRARY: Cinema 0x10004bd2 SYMBOL
// ??1istream@@UAE@XZ

// LIBRARY: Cinema 0x10004be1 SYMBOL
// ?ipfx@istream@@QAEHH@Z

// LIBRARY: Cinema 0x10004c63 SYMBOL
// ?sputbackc@streambuf@@QAEHD@Z

// LIBRARY: Cinema 0x10004c88 SYMBOL
// ?eatwhite@istream@@QAEXXZ

// LIBRARY: Cinema 0x10004cc9 SYMBOL
// ?open@filebuf@@QAEPAV1@PBDHH@Z

// LIBRARY: Cinema 0x10004e12 SYMBOL
// ?snextc@streambuf@@QAEHXZ

// LIBRARY: Cinema 0x10004e5e SYMBOL
// ?sgetc@streambuf@@QAEHXZ

// LIBRARY: Cinema 0x10004e83 SYMBOL
// ??0streambuf@@IAE@XZ

// LIBRARY: Cinema 0x10004eb0 SYMBOL
// ??_Gstreambuf@@UAEPAXI@Z

// LIBRARY: Cinema 0x10004ecc SYMBOL
// ??1streambuf@@UAE@XZ

// LIBRARY: Cinema 0x10004ef0 SYMBOL
// ?setbuf@streambuf@@UAEPAV1@PADH@Z

// LIBRARY: Cinema 0x10004f24 SYMBOL
// ?xsputn@streambuf@@UAEHPBDH@Z

// LIBRARY: Cinema 0x10004f7a SYMBOL
// ?xsgetn@streambuf@@UAEHPADH@Z

// LIBRARY: Cinema 0x10005011 SYMBOL
// ?sync@streambuf@@UAEHXZ

// LIBRARY: Cinema 0x10005028 SYMBOL
// ?allocate@streambuf@@IAEHXZ

// LIBRARY: Cinema 0x10005046 SYMBOL
// ?doallocate@streambuf@@MAEHXZ

// LIBRARY: Cinema 0x10005073 SYMBOL
// ?setb@streambuf@@IAEXPAD0H@Z

// LIBRARY: Cinema 0x100050a3 SYMBOL
// sub_100050A3

// LIBRARY: Cinema 0x100050a9 SYMBOL
// ?seekpos@streambuf@@UAEJJH@Z

// LIBRARY: Cinema 0x100050bb SYMBOL
// ?pbackfail@streambuf@@UAEHH@Z

// LIBRARY: Cinema 0x10005117 SYMBOL
// ?flush@ostream@@QAEAAV1@XZ

// LIBRARY: Cinema 0x1000513f SYMBOL
// ??2@YAPAXI@Z

// LIBRARY: Cinema 0x1000514d SYMBOL
// ??3@YAXPAX@Z

// LIBRARY: Cinema 0x10005158 SYMBOL
// __fpmath

// LIBRARY: Cinema 0x1000516f SYMBOL
// nullsub_1

// LIBRARY: Cinema 0x10005170 SYMBOL
// __cfltcvt_init

// LIBRARY: Cinema 0x100051a8 SYMBOL
// __ftol

// LIBRARY: Cinema 0x100051d0 SYMBOL
// _strrchr

// LIBRARY: Cinema 0x100051f7 SYMBOL
// __splitpath

// LIBRARY: Cinema 0x1000533e SYMBOL
// __CRT_INIT@12

// LIBRARY: Cinema 0x100053f6 SYMBOL
// __DllMainCRTStartup@12

// LIBRARY: Cinema 0x10005493 SYMBOL
// __amsg_exit

// LIBRARY: Cinema 0x100054c6 SYMBOL
// ??1type_info@@UAE@XZ

// LIBRARY: Cinema 0x100054db SYMBOL
// ??_Gtype_info@@UAEPAXI@Z

// LIBRARY: Cinema 0x100054f7 SYMBOL
// ?_JumpToContinuation@@YGXPAXPAUEHRegistrationNode@@@Z

// LIBRARY: Cinema 0x10005524 SYMBOL
// sub_10005524

// LIBRARY: Cinema 0x1000552b SYMBOL
// sub_1000552B

// LIBRARY: Cinema 0x10005532 SYMBOL
// sub_10005532

// LIBRARY: Cinema 0x10005539 SYMBOL
// ?_UnwindNestedFrames@@YGXPAUEHRegistrationNode@@PAUEHExceptionRecord@@@Z

// LIBRARY: Cinema 0x10005588 SYMBOL
// ___CxxFrameHandler

// LIBRARY: Cinema 0x100055be SYMBOL
// ?_CallCatchBlock2@@YAPAXPAUEHRegistrationNode@@PBU_s_FuncInfo@@PAXHK@Z

// LIBRARY: Cinema 0x10005612 SYMBOL
// ?CatchGuardHandler@@YA?AW4_EXCEPTION_DISPOSITION@@PAUEHExceptionRecord@@PAUCatchGuardRN@@PAX2@Z

// LIBRARY: Cinema 0x10005637 SYMBOL
// ?_CallSETranslator@@YAHPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAX2PBU_s_FuncInfo@@H1@Z

// LIBRARY: Cinema 0x100056eb SYMBOL
// ?TranslatorGuardHandler@@YA?AW4_EXCEPTION_DISPOSITION@@PAUEHExceptionRecord@@PAUTranslatorGuardRN@@PAX2@Z

// LIBRARY: Cinema 0x10005760 SYMBOL
// ?_GetRangeOfTrysToCheck@@YAPBU_s_TryBlockMapEntry@@PBU_s_FuncInfo@@HHPAI1@Z

// LIBRARY: Cinema 0x100057dc SYMBOL
// __global_unwind2

// LIBRARY: Cinema 0x100057fc SYMBOL
// __unwind_handler

// LIBRARY: Cinema 0x1000581e SYMBOL
// __local_unwind2

// LIBRARY: Cinema 0x10005886 SYMBOL
// __abnormal_termination

// LIBRARY: Cinema 0x100058a9 SYMBOL
// __NLG_Notify1

// LIBRARY: Cinema 0x100058b2 SYMBOL
// __NLG_Notify

// LIBRARY: Cinema 0x100058cc SYMBOL
// __EH_prolog

// LIBRARY: Cinema 0x100058eb SYMBOL
// __close

// LIBRARY: Cinema 0x1000599e SYMBOL
// __write

// LIBRARY: Cinema 0x10005b4b SYMBOL
// __read

// LIBRARY: Cinema 0x10005d41 SYMBOL
// __lseek

// LIBRARY: Cinema 0x10005ddb SYMBOL
// __ioinit

// LIBRARY: Cinema 0x10005f86 SYMBOL
// __ioterm

// LIBRARY: Cinema 0x10005fb0 SYMBOL
// _memcpy

// LIBRARY: Cinema 0x100062e5 SYMBOL
// _isspace

// LIBRARY: Cinema 0x1000630d SYMBOL
// __sopen

// LIBRARY: Cinema 0x100065c6 SYMBOL
// __setmode

// LIBRARY: Cinema 0x1000663c SYMBOL
// sub_1000663C

// LIBRARY: Cinema 0x10006643 SYMBOL
// sub_10006643

// LIBRARY: Cinema 0x10006650 SYMBOL
// _memcpy_0

// LIBRARY: Cinema 0x10006985 SYMBOL
// _fflush

// LIBRARY: Cinema 0x100069c0 SYMBOL
// __flush

// LIBRARY: Cinema 0x10006a1c SYMBOL
// sub_10006A1C

// LIBRARY: Cinema 0x10006a25 SYMBOL
// _flsall

// LIBRARY: Cinema 0x10006a92 SYMBOL
// ___initstdio

// LIBRARY: Cinema 0x10006b37 SYMBOL
// ___endstdio

// LIBRARY: Cinema 0x10006b50 SYMBOL
// _strlen

// LIBRARY: Cinema 0x10006bcb SYMBOL
// _malloc

// LIBRARY: Cinema 0x10006bdd SYMBOL
// __nh_malloc

// LIBRARY: Cinema 0x10006c09 SYMBOL
// __heap_alloc

// LIBRARY: Cinema 0x10006c3f SYMBOL
// _free

// LIBRARY: Cinema 0x10006c6e SYMBOL
// __setdefaultprecision

// LIBRARY: Cinema 0x10006c80 SYMBOL
// __ms_p5_test_fdiv

// LIBRARY: Cinema 0x10006cbe SYMBOL
// __ms_p5_mp_test_fdiv

// LIBRARY: Cinema 0x10006ce7 SYMBOL
// __forcdecpt

// LIBRARY: Cinema 0x10006d41 SYMBOL
// __cropzeros

// LIBRARY: Cinema 0x10006d8f SYMBOL
// __positive

// LIBRARY: Cinema 0x10006da7 SYMBOL
// __fassign

// LIBRARY: Cinema 0x10006de5 SYMBOL
// __cftoe

// LIBRARY: Cinema 0x10006ee9 SYMBOL
// __cftof

// LIBRARY: Cinema 0x10006fc7 SYMBOL
// __cftog

// LIBRARY: Cinema 0x10007062 SYMBOL
// __cftoe_g

// LIBRARY: Cinema 0x10007089 SYMBOL
// __cftof_g

// LIBRARY: Cinema 0x100070ac SYMBOL
// __cfltcvt

// LIBRARY: Cinema 0x100070fd SYMBOL
// __shift

// LIBRARY: Cinema 0x10007122 SYMBOL
// __setmbcp

// LIBRARY: Cinema 0x100072bb SYMBOL
// _getSystemCP

// LIBRARY: Cinema 0x10007305 SYMBOL
// _CPtoLCID

// LIBRARY: Cinema 0x10007338 SYMBOL
// _setSBCS

// LIBRARY: Cinema 0x10007361 SYMBOL
// _setSBUpLow

// LIBRARY: Cinema 0x100074e6 SYMBOL
// ___initmbctable

// LIBRARY: Cinema 0x10007502 SYMBOL
// __mbsnbcpy

// LIBRARY: Cinema 0x1000758c SYMBOL
// __cinit

// LIBRARY: Cinema 0x100075b9 SYMBOL
// __exit

// LIBRARY: Cinema 0x100075ca SYMBOL
// __cexit

// LIBRARY: Cinema 0x100075d9 SYMBOL
// _doexit

// LIBRARY: Cinema 0x10007672 SYMBOL
// __initterm

// LIBRARY: Cinema 0x1000768c SYMBOL
// __heap_init

// LIBRARY: Cinema 0x100076c8 SYMBOL
// __heap_term

// LIBRARY: Cinema 0x1000773d SYMBOL
// __setenvp

// LIBRARY: Cinema 0x100077f6 SYMBOL
// __setargv

// LIBRARY: Cinema 0x1000788f SYMBOL
// _parse_cmdline

// LIBRARY: Cinema 0x10007a43 SYMBOL
// ___crtGetEnvironmentStringsA

// LIBRARY: Cinema 0x10007b75 SYMBOL
// _DllMain@12

// LIBRARY: Cinema 0x10007b95 SYMBOL
// __FF_MSGBANNER

// LIBRARY: Cinema 0x10007bce SYMBOL
// __NMSG_WRITE

// LIBRARY: Cinema 0x10007d30 SYMBOL
// _strcmp

// LIBRARY: Cinema 0x10007db4 SYMBOL
// ___InternalCxxFrameHandler

// LIBRARY: Cinema 0x10007e4f SYMBOL
// ?FindHandler@@YAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAU_CONTEXT@@PAXPBU_s_FuncInfo@@EH1@Z

// LIBRARY: Cinema 0x10007ff6 SYMBOL
// ?FindHandlerForForeignException@@YAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAU_CONTEXT@@PAXPBU_s_FuncInfo@@HH1@Z

// LIBRARY: Cinema 0x1000809e SYMBOL
// ?TypeMatch@@YAHPBU_s_HandlerType@@PBU_s_CatchableType@@PBU_s_ThrowInfo@@@Z

// LIBRARY: Cinema 0x100080fb SYMBOL
// ___FrameUnwindToState

// LIBRARY: Cinema 0x10008199 SYMBOL
// unknown_libname_2

// LIBRARY: Cinema 0x100081af SYMBOL
// ?CatchIt@@YAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAU_CONTEXT@@PAXPBU_s_FuncInfo@@PBU_s_HandlerType@@PBU_s_CatchableType@@PBU_s_TryBlockMapEntry@@H1E@Z

// LIBRARY: Cinema 0x1000822a SYMBOL
// ?CallCatchBlock@@YAPAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAU_CONTEXT@@PBU_s_FuncInfo@@PAXHK@Z

// LIBRARY: Cinema 0x100082f0 SYMBOL
// sub_100082f0

// LIBRARY: Cinema 0x10008336 SYMBOL
// ?ExFilterRethrow@@YAHPAU_EXCEPTION_POINTERS@@@Z

// LIBRARY: Cinema 0x10008360 SYMBOL
// ?BuildCatchObject@@YAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PBU_s_HandlerType@@PBU_s_CatchableType@@@Z

// LIBRARY: Cinema 0x10008524 SYMBOL
// unknown_libname_3

// LIBRARY: Cinema 0x1000858b SYMBOL
// ?AdjustPointer@@YAPAXPAXABUPMD@@@Z

// LIBRARY: Cinema 0x100085b0 SYMBOL
// __CallSettingFrame@12

// LIBRARY: Cinema 0x100085fc SYMBOL
// sub_100085FC

// LIBRARY: Cinema 0x10008652 SYMBOL
// sub_10008652

// LIBRARY: Cinema 0x100086a8 SYMBOL
// __dosmaperr

// LIBRARY: Cinema 0x1000870f SYMBOL
// __alloc_osfhnd

// LIBRARY: Cinema 0x100087a4 SYMBOL
// __set_osfhnd

// LIBRARY: Cinema 0x1000881b SYMBOL
// __free_osfhnd

// LIBRARY: Cinema 0x10008895 SYMBOL
// __get_osfhandle

// LIBRARY: Cinema 0x100088d2 SYMBOL
// __isctype

// LIBRARY: Cinema 0x10008947 SYMBOL
// __chsize

// LIBRARY: Cinema 0x10008a8d SYMBOL
// __commit

// LIBRARY: Cinema 0x10008ae4 SYMBOL
// _calloc

// LIBRARY: Cinema 0x10008b61 SYMBOL
// __fcloseall

// LIBRARY: Cinema 0x10008bb9 SYMBOL
// __callnewh

// LIBRARY: Cinema 0x10008bd4 SYMBOL
// ___sbh_heap_init

// LIBRARY: Cinema 0x10008c12 SYMBOL
// ___sbh_find_block

// LIBRARY: Cinema 0x10008c3d SYMBOL
// ___sbh_free_block

// LIBRARY: Cinema 0x10008f68 SYMBOL
// ___sbh_alloc_block

// LIBRARY: Cinema 0x10009271 SYMBOL
// ___sbh_alloc_new_region

// LIBRARY: Cinema 0x10009322 SYMBOL
// ___sbh_alloc_new_group

// LIBRARY: Cinema 0x1000941d SYMBOL
// __control87

// LIBRARY: Cinema 0x10009452 SYMBOL
// __controlfp

// LIBRARY: Cinema 0x10009468 SYMBOL
// __abstract_cw

// LIBRARY: Cinema 0x100094fa SYMBOL
// __hw_cw

// LIBRARY: Cinema 0x10009583 SYMBOL
// _tolower

// LIBRARY: Cinema 0x1000964e SYMBOL
// __ZeroTail

// LIBRARY: Cinema 0x10009697 SYMBOL
// __IncMan

// LIBRARY: Cinema 0x100096ed SYMBOL
// __RoundMan

// LIBRARY: Cinema 0x10009779 SYMBOL
// __CopyMan

// LIBRARY: Cinema 0x10009794 SYMBOL
// __FillZeroMan

// LIBRARY: Cinema 0x100097a0 SYMBOL
// __IsZeroMan

// LIBRARY: Cinema 0x100097bb SYMBOL
// __ShrMan

// LIBRARY: Cinema 0x10009848 SYMBOL
// __ld12cvt

// LIBRARY: Cinema 0x100099b4 SYMBOL
// sub_100099B4

// LIBRARY: Cinema 0x100099ca SYMBOL
// sub_100099CA

// LIBRARY: Cinema 0x100099e0 SYMBOL
// sub_100099E0

// LIBRARY: Cinema 0x10009a0d SYMBOL
// sub_10009A0D

// LIBRARY: Cinema 0x10009a40 SYMBOL
// _strcpy

// LIBRARY: Cinema 0x10009a50 SYMBOL
// _strcat

// LIBRARY: Cinema 0x10009b30 SYMBOL
// __fptostr

// LIBRARY: Cinema 0x10009ba7 SYMBOL
// __fltout

// LIBRARY: Cinema 0x10009c0b SYMBOL
// ___dtold

// LIBRARY: Cinema 0x10009cd0 SYMBOL
// _memset

// LIBRARY: Cinema 0x10009d28 SYMBOL
// __fptrap

// LIBRARY: Cinema 0x10009d2f SYMBOL
// sub_10009D2F

// LIBRARY: Cinema 0x10009d31 SYMBOL
// ___crtLCMapStringA

// LIBRARY: Cinema 0x10009f55 SYMBOL
// _strncnt

// LIBRARY: Cinema 0x10009f80 SYMBOL
// ___crtGetStringTypeA

// LIBRARY: Cinema 0x1000a0d0 SYMBOL
// _strncpy

// LIBRARY: Cinema 0x1000a1ce SYMBOL
// ___crtMessageBoxA

// LIBRARY: Cinema 0x1000a257 SYMBOL
// ?__CxxUnhandledExceptionFilter@@YGJPAU_EXCEPTION_POINTERS@@@Z

// LIBRARY: Cinema 0x1000a29d SYMBOL
// sub_1000A29D

// LIBRARY: Cinema 0x1000a2ae SYMBOL
// sub_1000A2AE

// LIBRARY: Cinema 0x1000a2bb SYMBOL
// ?_ValidateRead@@YAHPBXI@Z

// LIBRARY: Cinema 0x1000a2d7 SYMBOL
// ?_ValidateWrite@@YAHPAXI@Z

// LIBRARY: Cinema 0x1000a2f3 SYMBOL
// ?_ValidateExecute@@YAHP6GHXZ@Z

// LIBRARY: Cinema 0x1000a314 SYMBOL
// __except_handler3

// LIBRARY: Cinema 0x1000a3d1 SYMBOL
// __seh_longjmp_unwind@4

// LIBRARY: Cinema 0x1000a3ec SYMBOL
// _abort

// LIBRARY: Cinema 0x1000a410 SYMBOL
// __alloca_probe

// LIBRARY: Cinema 0x1000a43f SYMBOL
// _fclose

// LIBRARY: Cinema 0x1000a495 SYMBOL
// ___addl

// LIBRARY: Cinema 0x1000a4b6 SYMBOL
// ___add_12

// LIBRARY: Cinema 0x1000a514 SYMBOL
// ___shl_12

// LIBRARY: Cinema 0x1000a542 SYMBOL
// ___shr_12

// LIBRARY: Cinema 0x1000a56f SYMBOL
// ___mtold12

// LIBRARY: Cinema 0x1000a636 SYMBOL
// ___strgtold12

// LIBRARY: Cinema 0x1000ab07 SYMBOL
// _$I10_OUTPUT

// LIBRARY: Cinema 0x1000ad9a SYMBOL
// _raise

// LIBRARY: Cinema 0x1000aec7 SYMBOL
// _siglookup

// LIBRARY: Cinema 0x1000af0c SYMBOL
// __freebuf

// LIBRARY: Cinema 0x1000af37 SYMBOL
// ___ld12mul

// LIBRARY: Cinema 0x1000b157 SYMBOL
// ___multtenpow12

// LIBRARY: Cinema 0x1000b1d4 SYMBOL
// RtlUnwind


// Module data globals and strings.

// GLOBAL: Cinema 0x1000d040
int g_1000D040;

// GLOBAL: Cinema 0x1000d044
int g_1000D044;

// GLOBAL: Cinema 0x1000d048
char g_l_048[2];

// GLOBAL: Cinema 0x1000d04c
char g_l_04c[2];

// GLOBAL: Cinema 0x1000d050
char g_l_050[2];

// GLOBAL: Cinema 0x1000d054
char g_shader_054[7];

// GLOBAL: Cinema 0x1000d05c
char g_lll_05c[4];

// GLOBAL: Cinema 0x1000d060
char g_l_060[2];

// GLOBAL: Cinema 0x1000d064
char g_shader_064[7];

// GLOBAL: Cinema 0x1000d06c
char g_lll_06c[4];

// GLOBAL: Cinema 0x1000d070
char g_desc_070[17];

// GLOBAL: Cinema 0x1000d080
char g_ani_080[5];

// GLOBAL: Cinema 0x1000d088
char g_desc_088[17];

// GLOBAL: Cinema 0x1000d098
char g_ani_098[5];

// GLOBAL: Cinema 0x1000d0a0
char g_desc_0a0[17];

// GLOBAL: Cinema 0x1000d0b0
char g_ani_0b0[5];

// GLOBAL: Cinema 0x1000d0b8
char g_desc_0b8[17];

// GLOBAL: Cinema 0x1000d0c8
char g_ani_0c8[5];

// GLOBAL: Cinema 0x1000d0d0
char g_shader_0d0[7];

// GLOBAL: Cinema 0x1000d0d8
char g_lll_0d8[4];

// GLOBAL: Cinema 0x1000d0dc
char g_model_0dc[6];

// GLOBAL: Cinema 0x1000d0e4
char g_alpha_0e4[13];

// GLOBAL: Cinema 0x1000d0f4
char g_sky_0f4[4];

// GLOBAL: Cinema 0x1000d0f8
char g_cinema_0f8[10];

// GLOBAL: Cinema 0x1000d104
char g_sea_104[4];

// GLOBAL: Cinema 0x1000d108
char g_coord_108[12];

// GLOBAL: Cinema 0x1000d114
char g_bino_114[10];

// GLOBAL: Cinema 0x1000d120
char g_shader_120[7];

// GLOBAL: Cinema 0x1000d128
char g_alpha_128[13];

// GLOBAL: Cinema 0x1000d138
char g_fireplace_138[11];

// GLOBAL: Cinema 0x1000d144
char g_ffffff_144[7];

// GLOBAL: Cinema 0x1000d14c
char g_ffl_14c[4];

// GLOBAL: Cinema 0x1000d150
char g_coord_150[12];

// GLOBAL: Cinema 0x1000d15c
char g_coord_15c[12];

// GLOBAL: Cinema 0x1000d168
char g_sky_168[4];

// GLOBAL: Cinema 0x1000d16c
char g_sky_16c[4];

// GLOBAL: Cinema 0x1000d170
char g_cinema_170[10];

// GLOBAL: Cinema 0x1000d17c
char g_cinema_17c[10];

// GLOBAL: Cinema 0x1000d188
char g_coord_188[12];

// GLOBAL: Cinema 0x1000d194
char g_coord_194[12];

// GLOBAL: Cinema 0x1000d1a0
char g_cinema_1a0[10];

// GLOBAL: Cinema 0x1000d1ac
char g_cinema_1ac[10];

// GLOBAL: Cinema 0x1000d1b8
char g_sea_1b8[4];

// GLOBAL: Cinema 0x1000d1bc
char g_sea_1bc[4];

// GLOBAL: Cinema 0x1000d1c0
char g_sky_1c0[4];

// GLOBAL: Cinema 0x1000d1c4
char g_sky_1c4[4];

// GLOBAL: Cinema 0x1000d1c8
char g_shader_1c8[7];

// GLOBAL: Cinema 0x1000d1d0
char g_lll_1d0[4];

// GLOBAL: Cinema 0x1000d1d4
char g_bino_1d4[10];

// GLOBAL: Cinema 0x1000d1e0
char g_shader_1e0[7];

// GLOBAL: Cinema 0x1000d1e8
char g_lll_1e8[4];

// GLOBAL: Cinema 0x1000d1ec
char g_shader_1ec[7];

// GLOBAL: Cinema 0x1000d1f4
char g_lll_1f4[4];

// GLOBAL: Cinema 0x1000d1f8
char g_flag_1f8[5];

// GLOBAL: Cinema 0x1000d200
char g_bw_200[3];

// GLOBAL: Cinema 0x1000d204
char g_b_204[2];

// GLOBAL: Cinema 0x1000d208
char g_coord_208[12];

// GLOBAL: Cinema 0x1000d214
char g_coord_214[12];

// GLOBAL: Cinema 0x1000d220
char g_bf_220[3];

// GLOBAL: Cinema 0x1000d224
char g_linker_224[7];

// GLOBAL: Cinema 0x1000d22c
char g_llfff_22c[6];

// GLOBAL: Cinema 0x1000d234
char g_fakels_234[13];

// GLOBAL: Cinema 0x1000d244
char g_fire1_244[10];

// GLOBAL: Cinema 0x1000d250
char g_fire1_250[10];

// GLOBAL: Cinema 0x1000d25c
char g_lml_25c[4];

// GLOBAL: Cinema 0x1000d260
char g_fmt_260[14];

// GLOBAL: Cinema 0x1000d270
char g_firecandle_270[13];

// GLOBAL: Cinema 0x1000d280
char g_fffl_280[5];

// GLOBAL: Cinema 0x1000d288
char g_fakels_288[13];

// GLOBAL: Cinema 0x1000d298
char g_fire1_298[10];

// GLOBAL: Cinema 0x1000d2a4
char g_fire1_2a4[10];

// GLOBAL: Cinema 0x1000d2b0
char g_fkl_2b0[4];

// GLOBAL: Cinema 0x1000d2b4
char g_fmt_2b4[14];

// GLOBAL: Cinema 0x1000d2c4
char g_fakels_2c4[13];

// GLOBAL: Cinema 0x1000d2d4
char g_fmt_2d4[14];

// GLOBAL: Cinema 0x1000d2e4
char g_coord_2e4[12];

// GLOBAL: Cinema 0x1000d2f0
char g_coord_2f0[12];

// GLOBAL: Cinema 0x1000d2fc
char g_cinema_2fc[10];

// GLOBAL: Cinema 0x1000d308
char g_cinema_308[10];

// GLOBAL: Cinema 0x1000d314
char g_s_314[2];

// GLOBAL: Cinema 0x1000d318
char g_cinema_318[10];

// GLOBAL: Cinema 0x1000d324
char g_s_324[2];

// GLOBAL: Cinema 0x1000d328
char g_coord_328[12];

// GLOBAL: Cinema 0x1000d334
char g_coord_334[12];

// GLOBAL: Cinema 0x1000d340
char g_cinema_340[10];

// GLOBAL: Cinema 0x1000d34c
char g_cinema_34c[10];

// GLOBAL: Cinema 0x1000d358
char g_ffl_358[4];

// GLOBAL: Cinema 0x1000d35c
char g_cinema_35c[10];

// GLOBAL: Cinema 0x1000d368
char g_f_368[2];

// GLOBAL: Cinema 0x1000d36c
char g_f_36c[2];

// GLOBAL: Cinema 0x1000d370
char g_blood_370[6];

// GLOBAL: Cinema 0x1000d378
char g_canclouds_378[10];

// GLOBAL: Cinema 0x1000d384
char g_ffffff_384[7];

// GLOBAL: Cinema 0x1000d38c
char g_explosion_38c[12];

// GLOBAL: Cinema 0x1000d398
char g_s_398[2];

// GLOBAL: Cinema 0x1000d39c
char g_model_39c[6];

// GLOBAL: Cinema 0x1000d3a4
char g_alpha_3a4[13];

// GLOBAL: Cinema 0x1000d3b4
char g_l_3b4[2];

// GLOBAL: Cinema 0x1000d3b8
char g_alpha_3b8[13];

// GLOBAL: Cinema 0x1000d3c8
char g_l_3c8[2];

// GLOBAL: Cinema 0x1000dffc
unsigned long g_bss_DFFC;

// GLOBAL: Cinema 0x1000e000
unsigned long g_bss_E000;

// GLOBAL: Cinema 0x1000e004
unsigned long g_bss_E004;

// GLOBAL: Cinema 0x1000c194
// filebuf::openprot


// Vtables.

// VTABLE: Cinema 0x1000c0c8
class CINEMA {};

// VTABLE: Cinema 0x1000c0ec
class Entity {};

// VTABLE: Cinema 0x1000c11c
class CINEMA_FRAME {};

// VTABLE: Cinema 0x1000c188
class ifstream {};
