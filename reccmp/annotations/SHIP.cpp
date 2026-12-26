// reccmp catalogue for SHIP.
// Nameref markers only: not compiled and in no project.
//
// Documented unannotated library/fragment rows (not game code):
// - 0x100093a0 sub_100093A0: 48-byte switch jump table in the library
//   region (no game body; all targets are CRT bodies).
// - 0x1001a670 SEH_10001160, 0x1001a680 SEH_10001990,
//   0x1001a690 SEH_100040D0, 0x1001a6a0 SEH_10004810,
//   0x1001a6b0 SEH_100051A0, 0x1001a6c0 SEH_10009400,
//   0x1001a6d0 SEH_1000B990, 0x1001a6e0 SEH_1000D290:
//   compiler-generated C++ exception-handler funclets in the library
//   region; not standalone game bodies.
//
// Module code-range alignment gaps and non-code spans:
// - 0x10002bd9..0x10002bdb: 3 bytes of padding after SHIP_FindDelimiter
//   in the library transition (no game code).
// - 0x10002fc3..0x10002fd0: padding before SHIP_IDF's scalar deleting
//   destructor (documented gap start 0x10002fc3).
// - 0x1000938d..0x1000b6f0: switch/jump tables, alignment padding and
//   compiler-generated cleanup data belonging to Move and the
//   ProcessMessage overloads; no standalone game body (documented gap start
//   0x1000938d).
// - 0x100157ee..0x100157f0: padding before the CRTDLL procedure at
//   0x100157f0 in the library region.
// - 0x1001a66c..0x1001b000: padding, SEH funclets and CRT save area after
//   the CRT library bodies; no game code (documented gap start
//   0x1001a66c).

// FUNCTION: SHIP 0x10001000 SYMBOL
// ??0SHIP_BASE@@QAE@XZ

// FUNCTION: SHIP 0x10001050 SYMBOL
// ?CreateState@Entity@@UAEKKK@Z

// FUNCTION: SHIP 0x10001060 SYMBOL
// ?ProcessMessage@Entity@@UAEKKKK@Z

// FUNCTION: SHIP 0x10001070 SYMBOL
// ?Init@Entity@@UAEKPAX@Z

// FUNCTION: SHIP 0x10001080 SYMBOL
// ?LoadState@Entity@@UAEKK@Z

// FUNCTION: SHIP 0x10001090 SYMBOL
// ?Init@SHIP_BASE@@UAEKPAX@Z

// FUNCTION: SHIP 0x100010a0 SYMBOL
// ?ProcessMessage@SHIP_BASE@@UAEKPAE@Z

// FUNCTION: SHIP 0x100010b0 SYMBOL
// ?SetAllValues@SHIP_BASE@@UAEKMMMMMM@Z

// FUNCTION: SHIP 0x10001100 SYMBOL
// ?SetValue@SHIP_BASE@@UAEKKM@Z

// FUNCTION: SHIP 0x10001120 SYMBOL
// ?Realize@SHIP_BASE@@UAEJKJ@Z

// FUNCTION: SHIP 0x10001130 SYMBOL
// ?FindControl@SHIP_CONTROLS@@QAEHKK@Z

// FUNCTION: SHIP 0x10001160 SYMBOL
// ?Update@SHIP@@QAEHPAUSHIP_STATE@@PAUCVECTOR@@M@Z

// FUNCTION: SHIP 0x10001970 SYMBOL
// ?Set@CVECTOR@@QAEAAU1@MMM@Z

// FUNCTION: SHIP 0x10001990 SYMBOL
// ?WaveMotion@SHIP@@UAEXM@Z

// FUNCTION: SHIP 0x10001e60 SYMBOL
// ?LoadDef@SHIP@@QAEHXZ

// FUNCTION: SHIP 0x10002c20 SYMBOL
// ?SHIP_FindDelimiter@@YIPBDPBD0@Z

// LIBRARY: SHIP 0x10002ce0 SYMBOL
// ??1SHIP_PATH@@QAE@XZ

// FUNCTION: SHIP 0x10002cf0 SYMBOL
// ??0SHIP_PATH@@QAE@PBD00@Z

// FUNCTION: SHIP 0x10002dd0 SYMBOL
// ?ResolveIni@SHIP_PATH@@QAEXPAD@Z

// FUNCTION: SHIP 0x10002f50 SYMBOL
// ?ResolveText@SHIP_PATH@@QAEXPADPBD@Z

// FUNCTION: SHIP 0x10002f80 SYMBOL
// ??0SHIP_IDF@@QAE@XZ

// FUNCTION: SHIP 0x10002fd0 SYMBOL
// ??_GSHIP_IDF@@UAEPAXI@Z

// FUNCTION: SHIP 0x10003050 SYMBOL
// ??1SHIP_IDF@@UAE@XZ

// FUNCTION: SHIP 0x100030c0 SYMBOL
// ?Open@SHIP_IDF@@UAEHPBD@Z

// FUNCTION: SHIP 0x10003190 SYMBOL
// ?Close@SHIP_IDF@@QAEXXZ

// FUNCTION: SHIP 0x100031f0 SYMBOL
// ?LoadIndex@SHIP_IDF@@QAEHXZ

// FUNCTION: SHIP 0x100032c0 SYMBOL
// ?LoadRecord@SHIP_IDF@@QAEHH@Z

// FUNCTION: SHIP 0x100034a0 SYMBOL
// ?FindRecord@SHIP_IDF@@QAEHPBD0@Z

// FUNCTION: SHIP 0x10003520 SYMBOL
// ?GetField@SHIP_IDF@@QAEPBDHPBD@Z

// FUNCTION: SHIP 0x10003590 SYMBOL
// ?TakeGoods@PLAYER@@QAEHPBDH@Z

// FUNCTION: SHIP 0x10003620 SYMBOL
// ?UpdateExperience@PLAYER@@QAEHH@Z

// FUNCTION: SHIP 0x10003780 SYMBOL
// ?ApplyDamage@PLAYER@@QAEXHH@Z

// FUNCTION: SHIP 0x10003810 SYMBOL
// ?UpdateExperienceFor@PLAYER@@QAEHHPAV1@H@Z

// FUNCTION: SHIP 0x10003880 SYMBOL
// ?GetStat@PLAYER@@QAEHH@Z

// FUNCTION: SHIP 0x100038e0 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z

// FUNCTION: SHIP 0x10003900 SYMBOL
// ??0SHIP@@QAE@XZ

// FUNCTION: SHIP 0x10003a50 SYMBOL
// ?OnWave@SHIP_MID@@UAEXM@Z

// FUNCTION: SHIP 0x10003a60 SYMBOL
// ??_ESHIP_MID@@UAEPAXI@Z

// FUNCTION: SHIP 0x10003a80 SYMBOL
// ??_ESHIP@@UAEPAXI@Z

// FUNCTION: SHIP 0x10003aa0 SYMBOL
// ??1SHIP@@UAE@XZ

// FUNCTION: SHIP 0x10003bc0 SYMBOL
// ?Init@SHIP@@UAEKPAX@Z

// FUNCTION: SHIP 0x100040b0 SYMBOL
// ?f2@SHIP@@UAEKK@Z

// FUNCTION: SHIP 0x100040d0 SYMBOL
// ?Execute@SHIP@@UAEKK@Z

// FUNCTION: SHIP 0x10004810 SYMBOL
// ?AdvancedExecute@SHIP@@QAEHK@Z

// FUNCTION: SHIP 0x100051a0 SYMBOL
// ?Move@SHIP@@UAEXM@Z

// FUNCTION: SHIP 0x100093d0 SYMBOL
// ?LengthSq@CVECTOR@@QBEMXZ

// FUNCTION: SHIP 0x100093f0 SYMBOL
// ?Realize@SHIP@@UAEJKJ@Z

// FUNCTION: SHIP 0x10009400 SYMBOL
// ?ProcessMessage@SHIP@@UAEKPAE@Z

// FUNCTION: SHIP 0x1000b6f0 SYMBOL
// ?ProcessMessage@SHIP@@UAEKKKK@Z

// FUNCTION: SHIP 0x1000b990 SYMBOL
// ?PointMove@SHIP@@UAEXXZ

// FUNCTION: SHIP 0x1000cb70 SYMBOL
// ?HitEffect@SHIP@@QAEXMMMD@Z

// FUNCTION: SHIP 0x1000cf80 SYMBOL
// ?IsMode@SHIP@@QAE_NH@Z

// FUNCTION: SHIP 0x1000cfc0 SYMBOL
// ?Sink@SHIP@@UAEXPAVPLAYER@@@Z

// FUNCTION: SHIP 0x1000d290 SYMBOL
// ?CriticalHit@SHIP@@QAE_NPAVPLAYER@@0UCVECTOR@@@Z

// FUNCTION: SHIP 0x1000d7e0 SYMBOL
// ?UpdateSails@SHIP@@QAEHXZ

// FUNCTION: SHIP 0x1000d990 SYMBOL
// ?OnWave@SHIP@@UAEXM@Z

// FUNCTION: SHIP 0x10010330 SYMBOL
// ?VecDivide@@YIPAUCVECTOR@@PAU1@PBU1@M@Z

// LIBRARY: SHIP 0x10010370 SYMBOL
// ??3@YAXPAX@Z

// LIBRARY: SHIP 0x1001037b SYMBOL
// __fpmath

// LIBRARY: SHIP 0x10010392 SYMBOL
// nullsub_3

// LIBRARY: SHIP 0x10010393 SYMBOL
// __cfltcvt_init

// LIBRARY: SHIP 0x100103cb SYMBOL
// _sscanf

// LIBRARY: SHIP 0x100103ff SYMBOL
// _sprintf

// LIBRARY: SHIP 0x10010451 SYMBOL
// ??1type_info@@UAE@XZ

// LIBRARY: SHIP 0x10010466 SYMBOL
// ??_Gtype_info@@UAEPAXI@Z

// LIBRARY: SHIP 0x10010482 SYMBOL
// ?_JumpToContinuation@@YGXPAXPAUEHRegistrationNode@@@Z

// LIBRARY: SHIP 0x100104af SYMBOL
// sub_100104AF

// LIBRARY: SHIP 0x100104b6 SYMBOL
// sub_100104B6

// LIBRARY: SHIP 0x100104bd SYMBOL
// sub_100104BD

// LIBRARY: SHIP 0x100104c4 SYMBOL
// ?_UnwindNestedFrames@@YGXPAUEHRegistrationNode@@PAUEHExceptionRecord@@@Z

// LIBRARY: SHIP 0x10010513 SYMBOL
// ___CxxFrameHandler

// LIBRARY: SHIP 0x10010549 SYMBOL
// ?_CallCatchBlock2@@YAPAXPAUEHRegistrationNode@@PBU_s_FuncInfo@@PAXHK@Z

// LIBRARY: SHIP 0x1001059d SYMBOL
// ?CatchGuardHandler@@YA?AW4_EXCEPTION_DISPOSITION@@PAUEHExceptionRecord@@PAUCatchGuardRN@@PAX2@Z

// LIBRARY: SHIP 0x100105c2 SYMBOL
// ?_CallSETranslator@@YAHPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAX2PBU_s_FuncInfo@@H1@Z

// LIBRARY: SHIP 0x10010676 SYMBOL
// ?TranslatorGuardHandler@@YA?AW4_EXCEPTION_DISPOSITION@@PAUEHExceptionRecord@@PAUTranslatorGuardRN@@PAX2@Z

// LIBRARY: SHIP 0x100106eb SYMBOL
// ?_GetRangeOfTrysToCheck@@YAPBU_s_TryBlockMapEntry@@PBU_s_FuncInfo@@HHPAI1@Z

// LIBRARY: SHIP 0x10010768 SYMBOL
// __global_unwind2

// LIBRARY: SHIP 0x10010788 SYMBOL
// __unwind_handler

// LIBRARY: SHIP 0x100107aa SYMBOL
// __local_unwind2

// LIBRARY: SHIP 0x10010812 SYMBOL
// __abnormal_termination

// LIBRARY: SHIP 0x10010835 SYMBOL
// __NLG_Notify1

// LIBRARY: SHIP 0x1001083e SYMBOL
// __NLG_Notify

// LIBRARY: SHIP 0x10010860 SYMBOL
// __CIacos

// LIBRARY: SHIP 0x10010874 SYMBOL
// _acos

// LIBRARY: SHIP 0x1001087d SYMBOL
// sub_1001087D

// LIBRARY: SHIP 0x1001092b SYMBOL
// __CxxThrowException@8

// LIBRARY: SHIP 0x10010965 SYMBOL
// _malloc

// LIBRARY: SHIP 0x10010977 SYMBOL
// __nh_malloc

// LIBRARY: SHIP 0x100109a3 SYMBOL
// __heap_alloc

// LIBRARY: SHIP 0x100109d9 SYMBOL
// _free

// LIBRARY: SHIP 0x10010a10 SYMBOL
// _strncat

// LIBRARY: SHIP 0x10010b40 SYMBOL
// __chkstk

// LIBRARY: SHIP 0x10010b70 SYMBOL
// __ftol

// LIBRARY: SHIP 0x10010b97 SYMBOL
// ??2@YAPAXI@Z

// LIBRARY: SHIP 0x10010ba5 SYMBOL
// _fclose

// LIBRARY: SHIP 0x10010bfb SYMBOL
// _fread

// FUNCTION: SHIP 0x10010ce3 SYMBOL
// __fsopen

// FUNCTION: SHIP 0x10010d03 SYMBOL
// _fopen

// LIBRARY: SHIP 0x10010d16 SYMBOL
// _ceil

// FUNCTION: SHIP 0x10010de5 SYMBOL
// _srand

// LIBRARY: SHIP 0x10010def SYMBOL
// _rand

// LIBRARY: SHIP 0x10010e10 SYMBOL
// __CIpow

// LIBRARY: SHIP 0x10010e29 SYMBOL
// _pow

// LIBRARY: SHIP 0x10010e32 SYMBOL
// sub_10010E32

// LIBRARY: SHIP 0x10011005 SYMBOL
// sub_10011005

// LIBRARY: SHIP 0x1001102d SYMBOL
// _strtol

// LIBRARY: SHIP 0x10011044 SYMBOL
// _strtoxl

// LIBRARY: SHIP 0x1001124c SYMBOL
// _strtod

// LIBRARY: SHIP 0x100112e6 SYMBOL
// __CRT_INIT@12

// LIBRARY: SHIP 0x1001139e SYMBOL
// DllEntryPoint

// LIBRARY: SHIP 0x1001143b SYMBOL
// __amsg_exit

// LIBRARY: SHIP 0x1001146e SYMBOL
// __setdefaultprecision

// LIBRARY: SHIP 0x10011480 SYMBOL
// __ms_p5_test_fdiv

// LIBRARY: SHIP 0x100114be SYMBOL
// __ms_p5_mp_test_fdiv

// LIBRARY: SHIP 0x100114e7 SYMBOL
// __forcdecpt

// LIBRARY: SHIP 0x10011541 SYMBOL
// __cropzeros

// LIBRARY: SHIP 0x1001158f SYMBOL
// __positive

// LIBRARY: SHIP 0x100115a7 SYMBOL
// __fassign

// LIBRARY: SHIP 0x100115e5 SYMBOL
// __cftoe

// LIBRARY: SHIP 0x100116e9 SYMBOL
// __cftof

// LIBRARY: SHIP 0x100117c7 SYMBOL
// __cftog

// LIBRARY: SHIP 0x10011862 SYMBOL
// __cftoe_g

// LIBRARY: SHIP 0x10011889 SYMBOL
// __cftof_g

// LIBRARY: SHIP 0x100118ac SYMBOL
// __cfltcvt

// LIBRARY: SHIP 0x100118fd SYMBOL
// __shift

// LIBRARY: SHIP 0x10011922 SYMBOL
// __input

// LIBRARY: SHIP 0x10012347 SYMBOL
// __hextodec

// LIBRARY: SHIP 0x1001237e SYMBOL
// _fgetc

// LIBRARY: SHIP 0x10012398 SYMBOL
// __un_inc

// LIBRARY: SHIP 0x100123af SYMBOL
// __whiteout

// LIBRARY: SHIP 0x100123e0 SYMBOL
// _strlen

// LIBRARY: SHIP 0x1001245b SYMBOL
// __flsbuf

// LIBRARY: SHIP 0x10012570 SYMBOL
// __output

// LIBRARY: SHIP 0x10012cb1 SYMBOL
// _write_char

// LIBRARY: SHIP 0x10012ce6 SYMBOL
// _write_multi_char

// LIBRARY: SHIP 0x10012d17 SYMBOL
// _write_string

// LIBRARY: SHIP 0x10012d4f SYMBOL
// _get_int_arg

// LIBRARY: SHIP 0x10012d5c SYMBOL
// _get_int64_arg

// LIBRARY: SHIP 0x10012d6c SYMBOL
// _get_short_arg

// LIBRARY: SHIP 0x10012d80 SYMBOL
// _strcmp

// LIBRARY: SHIP 0x10012e04 SYMBOL
// ___InternalCxxFrameHandler

// LIBRARY: SHIP 0x10012e9f SYMBOL
// ?FindHandler@@YAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAU_CONTEXT@@PAXPBU_s_FuncInfo@@EH1@Z

// LIBRARY: SHIP 0x10013046 SYMBOL
// ?FindHandlerForForeignException@@YAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAU_CONTEXT@@PAXPBU_s_FuncInfo@@HH1@Z

// LIBRARY: SHIP 0x100130ee SYMBOL
// ?TypeMatch@@YAHPBU_s_HandlerType@@PBU_s_CatchableType@@PBU_s_ThrowInfo@@@Z

// LIBRARY: SHIP 0x1001314b SYMBOL
// ___FrameUnwindToState

// LIBRARY: SHIP 0x100131e9 SYMBOL
// unknown_libname_1

// LIBRARY: SHIP 0x100131ff SYMBOL
// ?CatchIt@@YAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAU_CONTEXT@@PAXPBU_s_FuncInfo@@PBU_s_HandlerType@@PBU_s_CatchableType@@PBU_s_TryBlockMapEntry@@H1E@Z

// LIBRARY: SHIP 0x1001327a SYMBOL
// ?CallCatchBlock@@YAPAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAU_CONTEXT@@PBU_s_FuncInfo@@PAXHK@Z

// LIBRARY: SHIP 0x10013340 SYMBOL
// 

// LIBRARY: SHIP 0x10013386 SYMBOL
// ?ExFilterRethrow@@YAHPAU_EXCEPTION_POINTERS@@@Z

// LIBRARY: SHIP 0x100133b0 SYMBOL
// ?BuildCatchObject@@YAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PBU_s_HandlerType@@PBU_s_CatchableType@@@Z

// LIBRARY: SHIP 0x10013574 SYMBOL
// unknown_libname_2

// LIBRARY: SHIP 0x100135db SYMBOL
// ?AdjustPointer@@YAPAXPAXABUPMD@@@Z

// LIBRARY: SHIP 0x10013600 SYMBOL
// __CallSettingFrame@12

// LIBRARY: SHIP 0x1001364c SYMBOL
// sub_1001364C

// LIBRARY: SHIP 0x100136a2 SYMBOL
// sub_100136A2

// LIBRARY: SHIP 0x10013700 SYMBOL
// __trandisp1

// LIBRARY: SHIP 0x10013767 SYMBOL
// __trandisp2

// LIBRARY: SHIP 0x100137f3 SYMBOL
// __rttospopde

// LIBRARY: SHIP 0x100137f8 SYMBOL
// __rttospop

// LIBRARY: SHIP 0x100137fd SYMBOL
// __rtnospopde

// LIBRARY: SHIP 0x10013804 SYMBOL
// __rtzeropop

// LIBRARY: SHIP 0x10013806 SYMBOL
// __rtzeronpop

// LIBRARY: SHIP 0x1001380b SYMBOL
// __rtonepop

// LIBRARY: SHIP 0x1001380d SYMBOL
// __rtonenpop

// LIBRARY: SHIP 0x10013812 SYMBOL
// __tosnan1

// LIBRARY: SHIP 0x1001383d SYMBOL
// __nosnan2

// LIBRARY: SHIP 0x10013867 SYMBOL
// __nan2

// LIBRARY: SHIP 0x1001389c SYMBOL
// _snan2

// LIBRARY: SHIP 0x100138a6 SYMBOL
// __rtindfpop

// LIBRARY: SHIP 0x100138b9 SYMBOL
// __rttosnpopde

// LIBRARY: SHIP 0x100138c3 SYMBOL
// __rtchsifneg

// LIBRARY: SHIP 0x100138c9 SYMBOL
// chsifnegret

// LIBRARY: SHIP 0x100138d0 SYMBOL
// __startTwoArgErrorHandling

// LIBRARY: SHIP 0x100138e7 SYMBOL
// __startOneArgErrorHandling

// LIBRARY: SHIP 0x10013930 SYMBOL
// __twoToTOS

// LIBRARY: SHIP 0x10013945 SYMBOL
// __load_CW

// LIBRARY: SHIP 0x1001395c SYMBOL
// __convertTOStoQNaN

// LIBRARY: SHIP 0x10013975 SYMBOL
// __fload_withFB

// LIBRARY: SHIP 0x100139b8 SYMBOL
// __checkTOS_withFB

// LIBRARY: SHIP 0x100139ce SYMBOL
// __fast_exit

// LIBRARY: SHIP 0x100139db SYMBOL
// __math_exit

// LIBRARY: SHIP 0x10013a05 SYMBOL
// __check_overflow_exit

// LIBRARY: SHIP 0x10013a19 SYMBOL
// __check_range_exit

// LIBRARY: SHIP 0x10013abc SYMBOL
// ?__CxxUnhandledExceptionFilter@@YGJPAU_EXCEPTION_POINTERS@@@Z

// LIBRARY: SHIP 0x10013b02 SYMBOL
// sub_10013B02

// LIBRARY: SHIP 0x10013b13 SYMBOL
// sub_10013B13

// LIBRARY: SHIP 0x10013b20 SYMBOL
// __callnewh

// LIBRARY: SHIP 0x10013b3b SYMBOL
// __heap_init

// LIBRARY: SHIP 0x10013b77 SYMBOL
// __heap_term

// LIBRARY: SHIP 0x10013bec SYMBOL
// ___sbh_heap_init

// LIBRARY: SHIP 0x10013c2a SYMBOL
// ___sbh_find_block

// LIBRARY: SHIP 0x10013c55 SYMBOL
// ___sbh_free_block

// LIBRARY: SHIP 0x10013f80 SYMBOL
// ___sbh_alloc_block

// LIBRARY: SHIP 0x10014289 SYMBOL
// ___sbh_alloc_new_region

// LIBRARY: SHIP 0x1001433a SYMBOL
// ___sbh_alloc_new_group

// LIBRARY: SHIP 0x10014435 SYMBOL
// __isctype

// LIBRARY: SHIP 0x100144b0 SYMBOL
// __allmul

// LIBRARY: SHIP 0x100144e4 SYMBOL
// __fltin

// LIBRARY: SHIP 0x10014575 SYMBOL
// __close

// LIBRARY: SHIP 0x10014628 SYMBOL
// __freebuf

// LIBRARY: SHIP 0x10014653 SYMBOL
// _fflush

// LIBRARY: SHIP 0x1001468e SYMBOL
// __flush

// LIBRARY: SHIP 0x100146ea SYMBOL
// sub_100146EA

// LIBRARY: SHIP 0x100146f3 SYMBOL
// _flsall

// LIBRARY: SHIP 0x10014760 SYMBOL
// __filbuf

// LIBRARY: SHIP 0x10014839 SYMBOL
// __read

// LIBRARY: SHIP 0x10014a30 SYMBOL
// _memcpy

// LIBRARY: SHIP 0x10014d65 SYMBOL
// __openfile

// LIBRARY: SHIP 0x10014ed5 SYMBOL
// __getstream

// LIBRARY: SHIP 0x10014f4d SYMBOL
// __handle_qnan1

// LIBRARY: SHIP 0x10014fa0 SYMBOL
// __except1

// LIBRARY: SHIP 0x10015038 SYMBOL
// __raise_exc

// LIBRARY: SHIP 0x100152eb SYMBOL
// __handle_exc

// LIBRARY: SHIP 0x10015502 SYMBOL
// __umatherr

// LIBRARY: SHIP 0x1001558a SYMBOL
// __set_errno

// LIBRARY: SHIP 0x100155b0 SYMBOL
// __get_fname

// LIBRARY: SHIP 0x100155d5 SYMBOL
// __errcode

// LIBRARY: SHIP 0x10015602 SYMBOL
// __frnd

// LIBRARY: SHIP 0x10015614 SYMBOL
// __set_exp

// LIBRARY: SHIP 0x1001563d SYMBOL
// __sptype

// LIBRARY: SHIP 0x10015697 SYMBOL
// __decomp

// LIBRARY: SHIP 0x10015758 SYMBOL
// __statfp

// LIBRARY: SHIP 0x10015766 SYMBOL
// __clrfp

// LIBRARY: SHIP 0x10015775 SYMBOL
// __ctrlfp

// LIBRARY: SHIP 0x10015798 SYMBOL
// __set_statfp

// LIBRARY: SHIP 0x100157f0 SYMBOL
// fFYTOX

// LIBRARY: SHIP 0x10015801 SYMBOL
// __fFEXP

// LIBRARY: SHIP 0x10015846 SYMBOL
// negYTOX

// LIBRARY: SHIP 0x1001585e SYMBOL
// _rtfor0to0

// LIBRARY: SHIP 0x10015863 SYMBOL
// negYTOXerror

// LIBRARY: SHIP 0x10015868 SYMBOL
// __rtinfpopse

// LIBRARY: SHIP 0x1001587a SYMBOL
// __fFLN

// LIBRARY: SHIP 0x10015894 SYMBOL
// _rtforln0

// LIBRARY: SHIP 0x100158a4 SYMBOL
// _rtforloginf

// LIBRARY: SHIP 0x100158a9 SYMBOL
// fFLOGm

// LIBRARY: SHIP 0x100158ad SYMBOL
// fFLNm

// LIBRARY: SHIP 0x100158af SYMBOL
// fFYL2Xm

// LIBRARY: SHIP 0x100158b8 SYMBOL
// _rtforyto0

// LIBRARY: SHIP 0x100158bd SYMBOL
// _rtfor0tox

// LIBRARY: SHIP 0x100158d7 SYMBOL
// zerotoxdone

// LIBRARY: SHIP 0x100158d8 SYMBOL
// _rtfor0toneg

// LIBRARY: SHIP 0x100158f2 SYMBOL
// tranzeropop

// LIBRARY: SHIP 0x100158f4 SYMBOL
// tranzeronpop

// LIBRARY: SHIP 0x100158f9 SYMBOL
// tranindfpop

// LIBRARY: SHIP 0x100158fb SYMBOL
// tranindfnpop

// LIBRARY: SHIP 0x10015900 SYMBOL
// ExpArgOutOfRange

// LIBRARY: SHIP 0x10015922 SYMBOL
// _expbigret

// LIBRARY: SHIP 0x10015923 SYMBOL
// zeronpopue

// LIBRARY: SHIP 0x1001592f SYMBOL
// __rtinfpop

// LIBRARY: SHIP 0x10015941 SYMBOL
// _rtforexpinf

// LIBRARY: SHIP 0x1001594e SYMBOL
// __ffexpm1

// LIBRARY: SHIP 0x10015991 SYMBOL
// _isintTOS

// LIBRARY: SHIP 0x100159b6 SYMBOL
// _isintTOSret

// LIBRARY: SHIP 0x100159b7 SYMBOL
// notanint

// LIBRARY: SHIP 0x100159be SYMBOL
// evenint

// LIBRARY: SHIP 0x100159c5 SYMBOL
// _usepowhlp

// LIBRARY: SHIP 0x100159f7 SYMBOL
// __powhlp

// LIBRARY: SHIP 0x10015b27 SYMBOL
// __d_inttype

// LIBRARY: SHIP 0x10015b8c SYMBOL
// __cinit

// LIBRARY: SHIP 0x10015bb9 SYMBOL
// __exit

// LIBRARY: SHIP 0x10015bca SYMBOL
// __cexit

// LIBRARY: SHIP 0x10015bd9 SYMBOL
// _doexit

// LIBRARY: SHIP 0x10015c72 SYMBOL
// __initterm

// LIBRARY: SHIP 0x10015c8c SYMBOL
// _toupper

// LIBRARY: SHIP 0x10015d58 SYMBOL
// __ioinit

// LIBRARY: SHIP 0x10015f03 SYMBOL
// __ioterm

// LIBRARY: SHIP 0x10015f26 SYMBOL
// __setenvp

// LIBRARY: SHIP 0x10015fdf SYMBOL
// __setargv

// LIBRARY: SHIP 0x10016078 SYMBOL
// _parse_cmdline

// LIBRARY: SHIP 0x1001622c SYMBOL
// ___crtGetEnvironmentStringsA

// LIBRARY: SHIP 0x1001635e SYMBOL
// _DllMain@12

// LIBRARY: SHIP 0x1001637e SYMBOL
// __FF_MSGBANNER

// LIBRARY: SHIP 0x100163b7 SYMBOL
// __NMSG_WRITE

// LIBRARY: SHIP 0x1001650a SYMBOL
// __control87

// LIBRARY: SHIP 0x1001653f SYMBOL
// __controlfp

// LIBRARY: SHIP 0x10016555 SYMBOL
// __abstract_cw

// LIBRARY: SHIP 0x100165e7 SYMBOL
// __hw_cw

// LIBRARY: SHIP 0x10016670 SYMBOL
// _tolower

// LIBRARY: SHIP 0x1001673b SYMBOL
// __ZeroTail

// LIBRARY: SHIP 0x10016784 SYMBOL
// __IncMan

// LIBRARY: SHIP 0x100167da SYMBOL
// __RoundMan

// LIBRARY: SHIP 0x10016866 SYMBOL
// __CopyMan

// LIBRARY: SHIP 0x10016881 SYMBOL
// __FillZeroMan

// LIBRARY: SHIP 0x1001688d SYMBOL
// __IsZeroMan

// LIBRARY: SHIP 0x100168a8 SYMBOL
// __ShrMan

// LIBRARY: SHIP 0x10016935 SYMBOL
// __ld12cvt

// LIBRARY: SHIP 0x10016aa1 SYMBOL
// sub_10016AA1

// LIBRARY: SHIP 0x10016ab7 SYMBOL
// sub_10016AB7

// LIBRARY: SHIP 0x10016acd SYMBOL
// sub_10016ACD

// LIBRARY: SHIP 0x10016afa SYMBOL
// sub_10016AFA

// LIBRARY: SHIP 0x10016b30 SYMBOL
// _strcpy

// LIBRARY: SHIP 0x10016b40 SYMBOL
// _strcat

// LIBRARY: SHIP 0x10016c20 SYMBOL
// __fptostr

// LIBRARY: SHIP 0x10016c97 SYMBOL
// __fltout

// LIBRARY: SHIP 0x10016cfb SYMBOL
// ___dtold

// LIBRARY: SHIP 0x10016dc0 SYMBOL
// _memset

// LIBRARY: SHIP 0x10016e20 SYMBOL
// _memcpy_0

// LIBRARY: SHIP 0x10017155 SYMBOL
// __fptrap

// LIBRARY: SHIP 0x1001715c SYMBOL
// sub_1001715C

// LIBRARY: SHIP 0x1001715e SYMBOL
// _mbtowc

// LIBRARY: SHIP 0x10017226 SYMBOL
// _isspace

// LIBRARY: SHIP 0x10017250 SYMBOL
// __allshl

// LIBRARY: SHIP 0x1001726f SYMBOL
// _ungetc

// LIBRARY: SHIP 0x100172dd SYMBOL
// __lseek

// LIBRARY: SHIP 0x10017377 SYMBOL
// __write

// LIBRARY: SHIP 0x10017524 SYMBOL
// __getbuf

// LIBRARY: SHIP 0x10017568 SYMBOL
// __isatty

// LIBRARY: SHIP 0x1001758e SYMBOL
// ___initstdio

// LIBRARY: SHIP 0x10017633 SYMBOL
// ___endstdio

// LIBRARY: SHIP 0x10017647 SYMBOL
// _wctomb

// LIBRARY: SHIP 0x100176b0 SYMBOL
// __aulldiv

// LIBRARY: SHIP 0x10017720 SYMBOL
// __aullrem

// LIBRARY: SHIP 0x10017795 SYMBOL
// ?_ValidateRead@@YAHPBXI@Z

// LIBRARY: SHIP 0x100177b1 SYMBOL
// ?_ValidateWrite@@YAHPAXI@Z

// LIBRARY: SHIP 0x100177cd SYMBOL
// ?_ValidateExecute@@YAHP6GHXZ@Z

// LIBRARY: SHIP 0x100177f0 SYMBOL
// __except_handler3

// LIBRARY: SHIP 0x100178ad SYMBOL
// __seh_longjmp_unwind@4

// LIBRARY: SHIP 0x100178c8 SYMBOL
// _abort

// LIBRARY: SHIP 0x100178df SYMBOL
// __87except

// LIBRARY: SHIP 0x100179af SYMBOL
// ___crtGetStringTypeA

// LIBRARY: SHIP 0x10017af8 SYMBOL
// ___strgtold12

// LIBRARY: SHIP 0x10017fc9 SYMBOL
// __dosmaperr

// LIBRARY: SHIP 0x10018030 SYMBOL
// __alloc_osfhnd

// LIBRARY: SHIP 0x100180c5 SYMBOL
// __set_osfhnd

// LIBRARY: SHIP 0x1001813c SYMBOL
// __free_osfhnd

// LIBRARY: SHIP 0x100181b6 SYMBOL
// __get_osfhandle

// LIBRARY: SHIP 0x100181f3 SYMBOL
// __commit

// LIBRARY: SHIP 0x1001824a SYMBOL
// __sopen

// LIBRARY: SHIP 0x10018503 SYMBOL
// sub_10018503

// LIBRARY: SHIP 0x10018510 SYMBOL
// unknown_libname_3

// LIBRARY: SHIP 0x10018627 SYMBOL
// unknown_libname_4

// LIBRARY: SHIP 0x10018ac6 SYMBOL
// unknown_libname_5

// LIBRARY: SHIP 0x10018ad9 SYMBOL
// unknown_libname_6

// LIBRARY: SHIP 0x10018aec SYMBOL
// unknown_libname_7

// LIBRARY: SHIP 0x10018b38 SYMBOL
// unknown_libname_8

// LIBRARY: SHIP 0x10018b5f SYMBOL
// sub_10018B5F

// LIBRARY: SHIP 0x10018b7c SYMBOL
// sub_10018B7C

// LIBRARY: SHIP 0x10018b84 SYMBOL
// unknown_libname_9

// LIBRARY: SHIP 0x10018b9b SYMBOL
// sub_10018B9B

// LIBRARY: SHIP 0x10018bb8 SYMBOL
// unknown_libname_10

// LIBRARY: SHIP 0x10018bcf SYMBOL
// sub_10018BCF

// LIBRARY: SHIP 0x10018bec SYMBOL
// unknown_libname_11

// LIBRARY: SHIP 0x10018c13 SYMBOL
// sub_10018C13

// LIBRARY: SHIP 0x10018c30 SYMBOL
// sub_10018C30

// LIBRARY: SHIP 0x10018c38 SYMBOL
// unknown_libname_12

// LIBRARY: SHIP 0x10018c5f SYMBOL
// sub_10018C5F

// LIBRARY: SHIP 0x10018c7c SYMBOL
// sub_10018C7C

// LIBRARY: SHIP 0x10018c84 SYMBOL
// unknown_libname_13

// LIBRARY: SHIP 0x10018c9b SYMBOL
// sub_10018C9B

// LIBRARY: SHIP 0x10018cb8 SYMBOL
// unknown_libname_14

// LIBRARY: SHIP 0x10018ccf SYMBOL
// sub_10018CCF

// LIBRARY: SHIP 0x10018cec SYMBOL
// unknown_libname_15

// LIBRARY: SHIP 0x10018d01 SYMBOL
// unknown_libname_16

// LIBRARY: SHIP 0x10018d16 SYMBOL
// unknown_libname_17

// LIBRARY: SHIP 0x10018f1c SYMBOL
// unknown_libname_18

// LIBRARY: SHIP 0x10018fce SYMBOL
// unknown_libname_19

// LIBRARY: SHIP 0x100191d4 SYMBOL
// unknown_libname_20

// LIBRARY: SHIP 0x10019289 SYMBOL
// unknown_libname_21

// LIBRARY: SHIP 0x1001928f SYMBOL
// unknown_libname_22

// LIBRARY: SHIP 0x10019295 SYMBOL
// unknown_libname_23

// LIBRARY: SHIP 0x10019298 SYMBOL
// unknown_libname_24

// LIBRARY: SHIP 0x1001929b SYMBOL
// __fpclass

// LIBRARY: SHIP 0x1001932d SYMBOL
// ___crtLCMapStringA

// LIBRARY: SHIP 0x10019551 SYMBOL
// _strncnt

// LIBRARY: SHIP 0x1001957c SYMBOL
// __setmbcp

// LIBRARY: SHIP 0x10019715 SYMBOL
// _getSystemCP

// LIBRARY: SHIP 0x1001975f SYMBOL
// _CPtoLCID

// LIBRARY: SHIP 0x10019792 SYMBOL
// _setSBCS

// LIBRARY: SHIP 0x100197bb SYMBOL
// _setSBUpLow

// LIBRARY: SHIP 0x10019940 SYMBOL
// ___initmbctable

// LIBRARY: SHIP 0x1001995c SYMBOL
// ___crtMessageBoxA

// LIBRARY: SHIP 0x100199f0 SYMBOL
// _strncpy

// LIBRARY: SHIP 0x10019aee SYMBOL
// ___addl

// LIBRARY: SHIP 0x10019b0f SYMBOL
// ___add_12

// LIBRARY: SHIP 0x10019b6d SYMBOL
// ___shl_12

// LIBRARY: SHIP 0x10019b9b SYMBOL
// ___shr_12

// LIBRARY: SHIP 0x10019bc8 SYMBOL
// ___mtold12

// LIBRARY: SHIP 0x10019c8f SYMBOL
// _$I10_OUTPUT

// LIBRARY: SHIP 0x10019f22 SYMBOL
// _calloc

// LIBRARY: SHIP 0x10019f9f SYMBOL
// __fcloseall

// LIBRARY: SHIP 0x10019ff7 SYMBOL
// _raise

// LIBRARY: SHIP 0x1001a124 SYMBOL
// _siglookup

// LIBRARY: SHIP 0x1001a169 SYMBOL
// ___ld12mul

// LIBRARY: SHIP 0x1001a389 SYMBOL
// ___multtenpow12

// LIBRARY: SHIP 0x1001a405 SYMBOL
// __chsize

// LIBRARY: SHIP 0x1001a54b SYMBOL
// __setmode

// LIBRARY: SHIP 0x1001a5d0 SYMBOL
// RtlUnwind

// LIBRARY: SHIP 0x1001a5e0 SYMBOL
// __strcmpi

// Module data globals.

// GLOBAL: SHIP 0x1001d040
char g_strControlsIniPath[26];

// GLOBAL: SHIP 0x1001d05c
char g_strControlKeyFormat[10];

// GLOBAL: SHIP 0x1001d068
char g_strControlsSection[9];

// GLOBAL: SHIP 0x1001d074
char g_strFormatInt5[15];

// GLOBAL: SHIP 0x1001d084
char g_strEntityTypeSea[4];

// GLOBAL: SHIP 0x1001d088
char g_strEntityTypeModel[6];

// GLOBAL: SHIP 0x1001d090
char g_strEntityTypeModel_0[6];

// GLOBAL: SHIP 0x1001d098
char g_strEntityTypeSail[5];

// GLOBAL: SHIP 0x1001d0a0
char g_strEntityTypeCannon[7];

// GLOBAL: SHIP 0x1001d0a8
char g_strEntityTypeFlag[5];

// GLOBAL: SHIP 0x1001d0b0
char g_strEntityTypeModel_1[6];

// GLOBAL: SHIP 0x1001d0b8
char g_strResourceDescDirectory[15];

// GLOBAL: SHIP 0x1001d0d0
char g_strMissingDefFileFormat[21];

// GLOBAL: SHIP 0x1001d0e8
char g_strWorldsNationsIdf[28];

// GLOBAL: SHIP 0x1001d104
char g_strWatertrailEventFormat[8];

// GLOBAL: SHIP 0x1001d10c
char g_strCannonLinkEventFormat[7];

// GLOBAL: SHIP 0x1001d114
char g_strFormatSlice[2];

// GLOBAL: SHIP 0x1001d118
char g_strFormatLong2[3];

// GLOBAL: SHIP 0x1001d11c
char g_strCameraFollowEntity[14];

// GLOBAL: SHIP 0x1001d130
char g_strFieldSail_0[5];

// GLOBAL: SHIP 0x1001d138
char g_strFieldEmbSail[9];

// GLOBAL: SHIP 0x1001d144
char g_strSailBaseFallback[9];

// GLOBAL: SHIP 0x1001d150
char g_strSailDirkTextureFormat[11];

// GLOBAL: SHIP 0x1001d15c
char g_strSailTextureFormat[6];

// GLOBAL: SHIP 0x1001d164
char g_strSailEventFormat[8];

// GLOBAL: SHIP 0x1001d16c
char g_strFieldFlag_0[5];

// GLOBAL: SHIP 0x1001d174
char g_strCheckerTextureFile[11];

// GLOBAL: SHIP 0x1001d180
char g_strCommandBw[3];

// GLOBAL: SHIP 0x1001d184
char g_strCommandB[2];

// GLOBAL: SHIP 0x1001d188
char g_strCommandB_0[2];

// GLOBAL: SHIP 0x1001d18c
char g_strCommandBf[3];

// GLOBAL: SHIP 0x1001d190
char g_strEntityTypeDamage[7];

// GLOBAL: SHIP 0x1001d198
char g_strEntityTypeWatertrail[11];

// GLOBAL: SHIP 0x1001d1a4
char g_strEntityTypeSmoke[6];

// GLOBAL: SHIP 0x1001d1b0
char g_strCommandB_1[2];

// GLOBAL: SHIP 0x1001d1e0
char g_strPaxFileExtension[5];

// STRING: SHIP 0x1001d1e8
// "\\"
// GLOBAL: SHIP 0x1001d1ec
char g_strInterfaceIniPathFormat[36];

// GLOBAL: SHIP 0x1001d210
char g_iniHashDelimiter1[4];

// GLOBAL: SHIP 0x1001d214
char g_iniHashDelimiter2[4];

// GLOBAL: SHIP 0x1001d218
char g_strIniSectionMain[5];

// GLOBAL: SHIP 0x1001d220
char g_iniHashDelimiter3[4];

// GLOBAL: SHIP 0x1001d224
char g_strIniKeyFormat[5];

// GLOBAL: SHIP 0x1001d22c
char g_strIniKeyFormat_0[5];

// GLOBAL: SHIP 0x1001d240
char g_strFormatInt4[12];

// GLOBAL: SHIP 0x1001d24c
char g_strFormatInt4String[15];

// GLOBAL: SHIP 0x1001d25c
char g_strFormatInt4_0[12];

// GLOBAL: SHIP 0x1001d268
char g_strFormatInt4String_0[15];

// GLOBAL: SHIP 0x1001d278
char g_strFormatInt2[6];

// GLOBAL: SHIP 0x1001d2b0
char g_strMonthJanuary[8];

// GLOBAL: SHIP 0x1001d2b8
char g_strMonthFebruary[9];

// GLOBAL: SHIP 0x1001d2c4
char g_strMonthMarch[6];

// GLOBAL: SHIP 0x1001d2cc
char g_strMonthApril[6];

// GLOBAL: SHIP 0x1001d2d4
char g_strMonthMay[4];

// GLOBAL: SHIP 0x1001d2d8
char g_strMonthJune[5];

// GLOBAL: SHIP 0x1001d2e0
char g_strMonthJuly[5];

// GLOBAL: SHIP 0x1001d2e8
char g_strMonthAugust[7];

// GLOBAL: SHIP 0x1001d2f0
char g_strMonthSeptember[10];

// GLOBAL: SHIP 0x1001d2fc
char g_strMonthOctober[8];

// GLOBAL: SHIP 0x1001d304
char g_strMonthNovember[9];

// GLOBAL: SHIP 0x1001d310
char g_strMonthDecember[9];

// GLOBAL: SHIP 0x1001d31c
char g_strDateFormat[17];

// GLOBAL: SHIP 0x1001d338
char g_strEntityTypeAlphablender[13];

// GLOBAL: SHIP 0x1001d348
char g_strEntityNameExplosionX[12];

// GLOBAL: SHIP 0x1001d354
char g_strEntityTypeExplosionX[12];

// GLOBAL: SHIP 0x1001d360
char g_strEntityNameCoordinator_0[12];

// GLOBAL: SHIP 0x1001d36c
char g_strTextKeyShipHoldIsFull[16];

// GLOBAL: SHIP 0x1001d37c
char g_strTextKeyShipYouGot[12];

// GLOBAL: SHIP 0x1001d388
char g_strTextKeyShipDestroy[13];

// GLOBAL: SHIP 0x1001d398
char g_strTextKeyShipExpPoints[15];

// GLOBAL: SHIP 0x1001d3a8
char g_strTextKeyShipCriticalHit[18];

// GLOBAL: SHIP 0x1001d3bc
char g_strWorldsGoodsIdf[26];

// GLOBAL: SHIP 0x1001d3d8
char g_strFieldFileName[9];

// GLOBAL: SHIP 0x1001d3e4
char g_strPathGoodsNme[37];

// GLOBAL: SHIP 0x1001d40c
char g_strFileModeReadBinary[3];

// GLOBAL: SHIP 0x1001d410
char g_strErrorShipExecuteZeroLogic[39];

// GLOBAL: SHIP 0x1001d438
char g_strFormatLongSlice[3];

// GLOBAL: SHIP 0x1001d43c
char g_strGoodsPlanks[7];

// GLOBAL: SHIP 0x1001d444
char g_strSoundShip[11];

// GLOBAL: SHIP 0x1001d450
char g_strEntityNameItem[5];

// GLOBAL: SHIP 0x1001d458
char g_strWorldsGoodsIdf_0[26];

// GLOBAL: SHIP 0x1001d474
char g_strFieldName[5];

// GLOBAL: SHIP 0x1001d47c
char g_strFormatInt[3];

// GLOBAL: SHIP 0x1001d480
char g_strFieldType[5];

// GLOBAL: SHIP 0x1001d488
char g_strFormatInt_0[3];

// GLOBAL: SHIP 0x1001d48c
char g_strFieldWeight[7];

// GLOBAL: SHIP 0x1001d494
char g_strFormatLong2_0[3];

// GLOBAL: SHIP 0x1001d498
char g_strFormatInt_1[3];

// GLOBAL: SHIP 0x1001d49c
char g_strFieldWeight_0[7];

// GLOBAL: SHIP 0x1001d4a4
char g_strEntityNameMessageTerminal[17];

// GLOBAL: SHIP 0x1001d4b8
char g_strFormatSlice_0[2];

// GLOBAL: SHIP 0x1001d4bc
char g_strSoundShipItem[10];

// GLOBAL: SHIP 0x1001d4c8
char g_strSoundCatch[6];

// GLOBAL: SHIP 0x1001d4d0
char g_strEntityNameMessageTerminal_0[17];

// GLOBAL: SHIP 0x1001d4e4
char g_strFormatSlice_1[2];

// GLOBAL: SHIP 0x1001d4e8
char g_strSoundShipRotate[12];

// GLOBAL: SHIP 0x1001d4f4
char g_strEntityNameCoordinator[12];

// GLOBAL: SHIP 0x1001d500
char g_strEntityNameIsland[7];

// GLOBAL: SHIP 0x1001d508
char g_strEntityNameFort[5];

// GLOBAL: SHIP 0x1001d510
char g_strEntityNameNavigator[10];

// GLOBAL: SHIP 0x1001d51c
char g_strFormatLongSlice2[4];

// GLOBAL: SHIP 0x1001d520
char g_strFormatLongSlice_0[3];

// GLOBAL: SHIP 0x1001d524
char g_strWorldsGoodsIdf_1[26];

// GLOBAL: SHIP 0x1001d540
char g_strFieldFirerange[10];

// GLOBAL: SHIP 0x1001d54c
char g_strFieldFirerange_0[10];

// GLOBAL: SHIP 0x1001d558
char g_strFieldFirerange_1[10];

// GLOBAL: SHIP 0x1001d564
char g_strFieldFirerangeModifier[22];

// GLOBAL: SHIP 0x1001d57c
char g_strFieldFirerangeModifier_0[22];

// GLOBAL: SHIP 0x1001d594
char g_strFieldFirerangeModifier_1[22];

// GLOBAL: SHIP 0x1001d5ac
char g_strFieldFirerangeModifier_2[22];

// GLOBAL: SHIP 0x1001d5c4
char g_strWorldsShipsIdf[26];

// GLOBAL: SHIP 0x1001d5e0
char g_strFieldFilename[9];

// GLOBAL: SHIP 0x1001d5ec
char g_strFieldSpeedrate[10];

// GLOBAL: SHIP 0x1001d5f8
char g_strFieldTurnrate[9];

// GLOBAL: SHIP 0x1001d604
char g_strFieldCapacity[9];

// GLOBAL: SHIP 0x1001d610
char g_strEntityNameShip[5];

// GLOBAL: SHIP 0x1001d618
char g_strEntityNameIsland_0[7];

// GLOBAL: SHIP 0x1001d624
char g_strDamageHitEventFormat[7];

// GLOBAL: SHIP 0x1001d62c
char g_strFormatSlice2[3];

// GLOBAL: SHIP 0x1001d630
char g_strEntityTypeExplosion[10];

// GLOBAL: SHIP 0x1001d63c
char g_strEntityNameMessageTerminal_1[17];

// GLOBAL: SHIP 0x1001d650
char g_strFormatSlice_2[2];

// GLOBAL: SHIP 0x1001d654
char g_strFormatSlice_3[2];

// GLOBAL: SHIP 0x1001d658
char g_strSoundShipDamage[12];

// GLOBAL: SHIP 0x1001d664
char g_strEntityTypeFall[5];

// GLOBAL: SHIP 0x1001d66c
char g_strSoundMastFall[10];

// GLOBAL: SHIP 0x1001d678
char g_strFallEventFormat[9];

// GLOBAL: SHIP 0x1001d694
char g_strFormatLongFloat[3];

// GLOBAL: SHIP 0x1001d698
char g_strCommandSetSail[8];

// GLOBAL: SHIP 0x1001d6a0
char g_strCommandSetSail_0[8];

// GLOBAL: SHIP 0x1001d6a8
char g_strCommandBreakSail[10];

// GLOBAL: SHIP 0x1001d6b4
char g_strCommandBreakSail_0[10];

// GLOBAL: SHIP 0x1001d6c0
char g_strSmokeEventFormat[8];

// GLOBAL: SHIP 0x1001d6d0
char g_strSoundShipDamageShort[6];

// GLOBAL: SHIP 0x1001d6d8
char g_strSoundShipSink[10];

// GLOBAL: SHIP 0x1001d6e4
char g_strSoundSayShipSink[14];

// GLOBAL: SHIP 0x1001d6f4
char g_strEntityTypeItem[5];

// GLOBAL: SHIP 0x1001d6fc
char g_strItemDropEventFormat[14];

// GLOBAL: SHIP 0x1001d710
char g_strModelNameFort[5];

// GLOBAL: SHIP 0x1001d718
char g_strFormatSlice_4[2];

// GLOBAL: SHIP 0x1001d71c
char g_strEntityNameMessageTerminal_2[17];

// GLOBAL: SHIP 0x1001d730
char g_strFormatSlice_5[2];

// GLOBAL: SHIP 0x1001d734
char g_strFormatSlice_6[2];

// GLOBAL: SHIP 0x1001d738
char g_strEntityNameMessageTerminal_3[17];

// GLOBAL: SHIP 0x1001d74c
char g_strSoundMastFall_0[10];

// GLOBAL: SHIP 0x1001d758
char g_strEntityTypeFall_0[5];

// GLOBAL: SHIP 0x1001d760
char g_strFallEventFormat_0[9];

// GLOBAL: SHIP 0x1001d770
char g_strCheckerTextureFile_0[11];

// GLOBAL: SHIP 0x1001d77c
char g_strWorldsNationsIdf_0[28];

// GLOBAL: SHIP 0x1001d798
char g_strFieldFlag_1[5];

// GLOBAL: SHIP 0x1001d7a0
char g_strCommandBw_0[3];

// GLOBAL: SHIP 0x1001d7a4
char g_strSailBaseFallback_0[9];

// GLOBAL: SHIP 0x1001d7b0
char g_strFieldEmbSail_0[9];

// GLOBAL: SHIP 0x1001d7bc
char g_strFieldSail_1[5];

// GLOBAL: SHIP 0x1001d7c4
char g_strSailDirkTextureFormat_0[11];

// GLOBAL: SHIP 0x1001d7d0
char g_strSailTextureFormat_0[6];

// GLOBAL: SHIP 0x1001d7d8
char g_strFormatLong3[4];

// GLOBAL: SHIP 0x1001d7dc
char g_strSoundShip2Ship[10];

// GLOBAL: SHIP 0x1001d7e8
char g_strEntityTypeIsland[7];

// GLOBAL: SHIP 0x1001d7f0
char g_strEntityTypeFort[5];

// GLOBAL: SHIP 0x1001d7f8
char g_strSoundShip2Island[12];

// GLOBAL: SHIP 0x1001d0c8
char g_strDefExtension[5];

// GLOBAL: SHIP 0x1001d334
char g_alphablenderFormat[4];

// GLOBAL: SHIP 0x1001d330
char g_avoidRangeNeedsInit;

// 0x1001d854 is the CRT `_holdrand` seed referenced by `_srand`/`_rand`; it has no
// module source symbol, so leave it unannotated (both sides render `<OFFSET1>`).

// GLOBAL: SHIP 0x1001e838
char g_strIniDefaultValue[12];

// GLOBAL: SHIP 0x1001e844
float g_avoidRangeTable[16];

// GLOBAL: SHIP 0x1001e984
LOG * g_log;

// GLOBAL: SHIP 0x1001e834
int g_waveOffsetRaw;

// GLOBAL: SHIP 0x1001e734
char g_defErrorBuffer[256];

// GLOBAL: SHIP 0x1001e990
char g_defaultEnemyName[4];

// GLOBAL: SHIP 0x1001e994
char g_defaultEntityName[4];

// GLOBAL: SHIP 0x1001e998
char g_controlsBuffer[4];

// GLOBAL: SHIP 0x1001e99c
char g_pathLogic[4];

// GLOBAL: SHIP 0x1001e9a0
char g_pathSub[4];

// GLOBAL: SHIP 0x1001bb40
void * _TI1H;

// GLOBAL: SHIP 0x1001bc70
void * _TI2PAD;

// Vtables.

// VTABLE: SHIP 0x1001b0e0
class SHIP_BASE {};

// VTABLE: SHIP 0x1001b10c
class Entity {};

// VTABLE: SHIP 0x1001b378
class SHIP_MID {};

// VTABLE: SHIP 0x1001b338
class SHIP {};

// VTABLE: SHIP 0x1001b21c
class SHIP_IDF {};
