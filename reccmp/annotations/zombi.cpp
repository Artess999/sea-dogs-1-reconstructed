// reccmp catalogue for zombi.
// Nameref markers only: not compiled and in no project.
//
// Non-function bytes in the module code range:
// - 0x100011c0..0x1000126f contains ZOMBI_IDF::~ZOMBI_IDF and Open;
//   IDA merged them with the tail-jump destructor at 0x100011c0.
// - 0x10001660..0x100016e3 contains CreateEntity, ~ZOMBI, the scalar
//   deleting destructor and ZOMBI::ZOMBI; IDA merged the four bodies.
// - 0x10003e10..0x10003e1b: alignment padding before the Realize jump
//   table at 0x10003e10; 0x10003e1c..0x10003e75 is the 91-byte case
//   index table and 0x10003e76..0x10003e7f padding. IDA mis-split
//   0x10003e1c as a function; it is data, not a body.

// FUNCTION: zombi 0x10001000 SYMBOL
// ??0ZOMBI_BASE@@QAE@XZ

// FUNCTION: zombi 0x10001050 SYMBOL
// ?Init@Entity@@UAEKPAX@Z

// FUNCTION: zombi 0x10001060 SYMBOL
// ?ProcessMessage@Entity@@UAEKPAE@Z

// FUNCTION: zombi 0x10001070 SYMBOL
// ?Realize@Entity@@UAEJKJ@Z

// FUNCTION: zombi 0x10001080 SYMBOL
// ?ProcessMessage@Entity@@UAEKKKK@Z

// FUNCTION: zombi 0x10001090 SYMBOL
// ??_EZOMBI_BASE@@UAEPAXI@Z

// FUNCTION: zombi 0x100010b0 SYMBOL
// ?Init@ZOMBI_BASE@@UAEKPAX@Z

// FUNCTION: zombi 0x100010c0 SYMBOL
// ?ProcessMessage@ZOMBI_BASE@@UAEKPAE@Z

// FUNCTION: zombi 0x100010d0 SYMBOL
// ?SetAllValues@ZOMBI_BASE@@UAEKMMMMMM@Z

// FUNCTION: zombi 0x10001120 SYMBOL
// ?SetValue@ZOMBI_BASE@@UAEKKM@Z

// FUNCTION: zombi 0x10001140 SYMBOL
// ?Realize@ZOMBI_BASE@@UAEJKJ@Z

// FUNCTION: zombi 0x10001150 SYMBOL
// ??0ZOMBI_IDF@@QAE@XZ

// FUNCTION: zombi 0x100011a0 SYMBOL
// ??_EZOMBI_IDF@@UAEPAXI@Z

// FUNCTION: zombi 0x100011c0 SYMBOL
// ??1ZOMBI_IDF@@UAE@XZ

// FUNCTION: zombi 0x100011d0 SYMBOL
// ?Open@ZOMBI_IDF@@UAEHPBD@Z

// FUNCTION: zombi 0x10001270 SYMBOL
// ?Close@ZOMBI_IDF@@QAEXXZ

// FUNCTION: zombi 0x100012d0 SYMBOL
// ?LoadIndex@ZOMBI_IDF@@QAEHXZ

// FUNCTION: zombi 0x100013a0 SYMBOL
// ?ReadHeader@ZOMBI_IDF@@QAEHXZ

// FUNCTION: zombi 0x100013e0 SYMBOL
// ?LoadRecord@ZOMBI_IDF@@QAEHH@Z

// FUNCTION: zombi 0x100015c0 SYMBOL
// ?FindField@ZOMBI_IDF@@QAEPBDHPBD@Z

// FUNCTION: zombi 0x10001630 SYMBOL
// ?CalcDistance@@YGMMMMM@Z

// FUNCTION: zombi 0x10001660 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z

// FUNCTION: zombi 0x10001680 SYMBOL
// ??1ZOMBI@@UAE@XZ

// FUNCTION: zombi 0x100016a0 SYMBOL
// ??_GZOMBI@@UAEPAXI@Z

// FUNCTION: zombi 0x100016c0 SYMBOL
// ??0ZOMBI@@QAE@XZ

// FUNCTION: zombi 0x100016f0 SYMBOL
// ?Init@ZOMBI@@UAEKPAX@Z

// FUNCTION: zombi 0x10001930 SYMBOL
// ?ProcessMessage@ZOMBI@@UAEKPAE@Z

// FUNCTION: zombi 0x10002130 SYMBOL
// ?ProcessMessage@ZOMBI@@UAEKKKK@Z

// FUNCTION: zombi 0x10002140 SYMBOL
// ?CheckPathPoint@ZOMBI@@QAEHXZ

// FUNCTION: zombi 0x100022e0 SYMBOL
// ?ScanZombies@ZOMBI@@QAEHXZ

// FUNCTION: zombi 0x10002480 SYMBOL
// ?ScanMen@ZOMBI@@QAEHXZ

// FUNCTION: zombi 0x10002620 SYMBOL
// ?IsFacing@ZOMBI@@QAEHH@Z

// FUNCTION: zombi 0x100026b0 SYMBOL
// ?AvoidCollisions@ZOMBI@@QAEHXZ

// FUNCTION: zombi 0x10002e60 SYMBOL
// ?SelectPathPoint@ZOMBI@@QAEHXZ

// FUNCTION: zombi 0x10002fa0 SYMBOL
// ?UpdateAI@ZOMBI@@QAEXK@Z

// FUNCTION: zombi 0x100032e0 SYMBOL
// ?Execute@ZOMBI@@UAEKK@Z

// FUNCTION: zombi 0x10003e80 SYMBOL
// ?SetRingActions@ZOMBI@@QAEXHHHH@Z

// FUNCTION: zombi 0x10003f10 SYMBOL
// ?Realize@ZOMBI@@UAEJKJ@Z

// FUNCTION: zombi 0x100042f0 SYMBOL
// ?f2@ZOMBI@@UAEKK@Z

// FUNCTION: zombi 0x10004300 SYMBOL
// ?LoadActions@ZOMBI@@QAEXPBD@Z

// FUNCTION: zombi 0x10004df0 SYMBOL
// ?AddTrajectoryPoint@ZOMBI@@QAEXMM@Z

// FUNCTION: zombi 0x10004e40 SYMBOL
// ?LoadSounds@ZOMBI@@QAEXPBD@Z

// CRT and library bodies.

// LIBRARY: zombi 0x10004fc0 SYMBOL
// ??3@YAXPAX@Z

// LIBRARY: zombi 0x10004fcb SYMBOL
// __fpmath

// LIBRARY: zombi 0x10004fe2 SYMBOL
// nullsub_1

// LIBRARY: zombi 0x10004fe3 SYMBOL
// __cfltcvt_init

// LIBRARY: zombi 0x1000501b SYMBOL
// _free

// LIBRARY: zombi 0x1000504a SYMBOL
// _malloc

// LIBRARY: zombi 0x1000505c SYMBOL
// __nh_malloc

// LIBRARY: zombi 0x10005088 SYMBOL
// __heap_alloc

// LIBRARY: zombi 0x100050c0 SYMBOL
// __ftol

// LIBRARY: zombi 0x100050e7 SYMBOL
// ??2@YAPAXI@Z

// LIBRARY: zombi 0x100050f5 SYMBOL
// _sprintf

// LIBRARY: zombi 0x10005147 SYMBOL
// _srand

// LIBRARY: zombi 0x10005151 SYMBOL
// _rand

// LIBRARY: zombi 0x1000516f SYMBOL
// _sscanf

// LIBRARY: zombi 0x100051a3 SYMBOL
// _fclose

// LIBRARY: zombi 0x100051f9 SYMBOL
// _fscanf

// LIBRARY: zombi 0x1000520f SYMBOL
// __fsopen

// LIBRARY: zombi 0x1000522f SYMBOL
// _fopen

// LIBRARY: zombi 0x10005242 SYMBOL
// __CRT_INIT@12

// LIBRARY: zombi 0x100052fa SYMBOL
// DllEntryPoint

// LIBRARY: zombi 0x10005397 SYMBOL
// __amsg_exit

// LIBRARY: zombi 0x100053ca SYMBOL
// __setdefaultprecision

// LIBRARY: zombi 0x100053dc SYMBOL
// __ms_p5_test_fdiv

// LIBRARY: zombi 0x1000541a SYMBOL
// __ms_p5_mp_test_fdiv

// LIBRARY: zombi 0x10005443 SYMBOL
// __forcdecpt

// LIBRARY: zombi 0x1000549d SYMBOL
// __cropzeros

// LIBRARY: zombi 0x100054eb SYMBOL
// __positive

// LIBRARY: zombi 0x10005503 SYMBOL
// __fassign

// LIBRARY: zombi 0x10005541 SYMBOL
// __cftoe

// LIBRARY: zombi 0x10005645 SYMBOL
// __cftof

// LIBRARY: zombi 0x10005723 SYMBOL
// __cftog

// LIBRARY: zombi 0x100057be SYMBOL
// __cftoe_g

// LIBRARY: zombi 0x100057e5 SYMBOL
// __cftof_g

// LIBRARY: zombi 0x10005808 SYMBOL
// __cfltcvt

// LIBRARY: zombi 0x10005859 SYMBOL
// __shift

// LIBRARY: zombi 0x1000587e SYMBOL
// __heap_init

// LIBRARY: zombi 0x100058ba SYMBOL
// __heap_term

// LIBRARY: zombi 0x1000592f SYMBOL
// ___sbh_heap_init

// LIBRARY: zombi 0x1000596d SYMBOL
// ___sbh_find_block

// LIBRARY: zombi 0x10005998 SYMBOL
// ___sbh_free_block

// LIBRARY: zombi 0x10005cc3 SYMBOL
// ___sbh_alloc_block

// LIBRARY: zombi 0x10005fcc SYMBOL
// ___sbh_alloc_new_region

// LIBRARY: zombi 0x1000607d SYMBOL
// ___sbh_alloc_new_group

// LIBRARY: zombi 0x10006178 SYMBOL
// __callnewh

// LIBRARY: zombi 0x10006193 SYMBOL
// __isctype

// LIBRARY: zombi 0x10006210 SYMBOL
// __allmul

// LIBRARY: zombi 0x10006250 SYMBOL
// _strlen

// LIBRARY: zombi 0x100062cb SYMBOL
// __flsbuf

// LIBRARY: zombi 0x100063e0 SYMBOL
// __output

// LIBRARY: zombi 0x10006b21 SYMBOL
// _write_char

// LIBRARY: zombi 0x10006b56 SYMBOL
// _write_multi_char

// LIBRARY: zombi 0x10006b87 SYMBOL
// _write_string

// LIBRARY: zombi 0x10006bbf SYMBOL
// _get_int_arg

// LIBRARY: zombi 0x10006bcc SYMBOL
// _get_int64_arg

// LIBRARY: zombi 0x10006bdc SYMBOL
// _get_short_arg

// LIBRARY: zombi 0x10006bea SYMBOL
// __input

// LIBRARY: zombi 0x1000760f SYMBOL
// __hextodec

// LIBRARY: zombi 0x10007646 SYMBOL
// _fgetc

// LIBRARY: zombi 0x10007660 SYMBOL
// __un_inc

// LIBRARY: zombi 0x10007677 SYMBOL
// __whiteout

// LIBRARY: zombi 0x1000769b SYMBOL
// __close

// LIBRARY: zombi 0x1000774e SYMBOL
// __freebuf

// LIBRARY: zombi 0x10007779 SYMBOL
// _fflush

// LIBRARY: zombi 0x100077b4 SYMBOL
// __flush

// LIBRARY: zombi 0x10007810 SYMBOL
// sub_10007810

// LIBRARY: zombi 0x10007819 SYMBOL
// _flsall

// LIBRARY: zombi 0x10007886 SYMBOL
// __openfile

// LIBRARY: zombi 0x100079f6 SYMBOL
// __getstream

// LIBRARY: zombi 0x10007a6e SYMBOL
// __cinit

// LIBRARY: zombi 0x10007a9b SYMBOL
// __exit

// LIBRARY: zombi 0x10007aac SYMBOL
// __cexit

// LIBRARY: zombi 0x10007abb SYMBOL
// _doexit

// LIBRARY: zombi 0x10007b54 SYMBOL
// __initterm

// LIBRARY: zombi 0x10007b6e SYMBOL
// __ioinit

// LIBRARY: zombi 0x10007d19 SYMBOL
// __ioterm

// LIBRARY: zombi 0x10007d3c SYMBOL
// __setenvp

// LIBRARY: zombi 0x10007df5 SYMBOL
// __setargv

// LIBRARY: zombi 0x10007e8e SYMBOL
// _parse_cmdline

// LIBRARY: zombi 0x10008042 SYMBOL
// ___crtGetEnvironmentStringsA

// LIBRARY: zombi 0x10008174 SYMBOL
// _DllMain@12

// LIBRARY: zombi 0x10008194 SYMBOL
// __FF_MSGBANNER

// LIBRARY: zombi 0x100081cd SYMBOL
// __NMSG_WRITE

// LIBRARY: zombi 0x10008320 SYMBOL
// __control87

// LIBRARY: zombi 0x10008355 SYMBOL
// __controlfp

// LIBRARY: zombi 0x1000836b SYMBOL
// __abstract_cw

// LIBRARY: zombi 0x100083fd SYMBOL
// __hw_cw

// LIBRARY: zombi 0x10008486 SYMBOL
// _tolower

// LIBRARY: zombi 0x10008551 SYMBOL
// __ZeroTail

// LIBRARY: zombi 0x1000859a SYMBOL
// __IncMan

// LIBRARY: zombi 0x100085f0 SYMBOL
// __RoundMan

// LIBRARY: zombi 0x1000867c SYMBOL
// __CopyMan

// LIBRARY: zombi 0x10008697 SYMBOL
// __FillZeroMan

// LIBRARY: zombi 0x100086a3 SYMBOL
// __IsZeroMan

// LIBRARY: zombi 0x100086be SYMBOL
// __ShrMan

// LIBRARY: zombi 0x1000874b SYMBOL
// __ld12cvt

// LIBRARY: zombi 0x100088b7 SYMBOL
// sub_100088B7

// LIBRARY: zombi 0x100088cd SYMBOL
// sub_100088CD

// LIBRARY: zombi 0x100088e3 SYMBOL
// sub_100088E3

// LIBRARY: zombi 0x10008910 SYMBOL
// sub_10008910

// LIBRARY: zombi 0x10008940 SYMBOL
// _strcpy

// LIBRARY: zombi 0x10008950 SYMBOL
// _strcat

// LIBRARY: zombi 0x10008a30 SYMBOL
// __fptostr

// LIBRARY: zombi 0x10008aa7 SYMBOL
// __fltout

// LIBRARY: zombi 0x10008b0b SYMBOL
// ___dtold

// LIBRARY: zombi 0x10008bd0 SYMBOL
// _memset

// LIBRARY: zombi 0x10008c30 SYMBOL
// _memcpy

// LIBRARY: zombi 0x10008f65 SYMBOL
// __fptrap

// LIBRARY: zombi 0x10008f6c SYMBOL
// sub_10008F6C

// LIBRARY: zombi 0x10008f6e SYMBOL
// ___crtGetStringTypeA

// LIBRARY: zombi 0x100090b7 SYMBOL
// ___strgtold12

// LIBRARY: zombi 0x10009588 SYMBOL
// __lseek

// LIBRARY: zombi 0x10009622 SYMBOL
// __write

// LIBRARY: zombi 0x100097cf SYMBOL
// __getbuf

// LIBRARY: zombi 0x10009813 SYMBOL
// __isatty

// LIBRARY: zombi 0x10009839 SYMBOL
// ___initstdio

// LIBRARY: zombi 0x100098de SYMBOL
// ___endstdio

// LIBRARY: zombi 0x100098f2 SYMBOL
// _wctomb

// LIBRARY: zombi 0x10009960 SYMBOL
// __aulldiv

// LIBRARY: zombi 0x100099d0 SYMBOL
// __aullrem

// LIBRARY: zombi 0x10009a45 SYMBOL
// _mbtowc

// LIBRARY: zombi 0x10009b0d SYMBOL
// _isspace

// LIBRARY: zombi 0x10009b40 SYMBOL
// __allshl

// LIBRARY: zombi 0x10009b5f SYMBOL
// __filbuf

// LIBRARY: zombi 0x10009c38 SYMBOL
// _ungetc

// LIBRARY: zombi 0x10009ca6 SYMBOL
// __dosmaperr

// LIBRARY: zombi 0x10009d0d SYMBOL
// __alloc_osfhnd

// LIBRARY: zombi 0x10009da2 SYMBOL
// __set_osfhnd

// LIBRARY: zombi 0x10009e19 SYMBOL
// __free_osfhnd

// LIBRARY: zombi 0x10009e93 SYMBOL
// __get_osfhandle

// LIBRARY: zombi 0x10009ed0 SYMBOL
// __commit

// LIBRARY: zombi 0x10009f27 SYMBOL
// __sopen

// LIBRARY: zombi 0x1000a1e0 SYMBOL
// __setmbcp

// LIBRARY: zombi 0x1000a379 SYMBOL
// _getSystemCP

// LIBRARY: zombi 0x1000a3c3 SYMBOL
// _CPtoLCID

// LIBRARY: zombi 0x1000a3f6 SYMBOL
// _setSBCS

// LIBRARY: zombi 0x1000a41f SYMBOL
// _setSBUpLow

// LIBRARY: zombi 0x1000a5a4 SYMBOL
// ___initmbctable

// LIBRARY: zombi 0x1000a5c0 SYMBOL
// _memcpy_0

// LIBRARY: zombi 0x1000a8f5 SYMBOL
// ___crtMessageBoxA

// LIBRARY: zombi 0x1000a980 SYMBOL
// _strncpy

// LIBRARY: zombi 0x1000aa7e SYMBOL
// ___crtLCMapStringA

// LIBRARY: zombi 0x1000aca2 SYMBOL
// _strncnt

// LIBRARY: zombi 0x1000accd SYMBOL
// ___addl

// LIBRARY: zombi 0x1000acee SYMBOL
// ___add_12

// LIBRARY: zombi 0x1000ad4c SYMBOL
// ___shl_12

// LIBRARY: zombi 0x1000ad7a SYMBOL
// ___shr_12

// LIBRARY: zombi 0x1000ada7 SYMBOL
// ___mtold12

// LIBRARY: zombi 0x1000ae6e SYMBOL
// _$I10_OUTPUT

// LIBRARY: zombi 0x1000b104 SYMBOL
// __global_unwind2

// LIBRARY: zombi 0x1000b124 SYMBOL
// __unwind_handler

// LIBRARY: zombi 0x1000b146 SYMBOL
// __local_unwind2

// LIBRARY: zombi 0x1000b1ae SYMBOL
// __abnormal_termination

// LIBRARY: zombi 0x1000b1d1 SYMBOL
// __NLG_Notify1

// LIBRARY: zombi 0x1000b1da SYMBOL
// __NLG_Notify

// LIBRARY: zombi 0x1000b1fc SYMBOL
// __except_handler3

// LIBRARY: zombi 0x1000b2b9 SYMBOL
// __seh_longjmp_unwind@4

// LIBRARY: zombi 0x1000b2e0 SYMBOL
// __alloca_probe

// LIBRARY: zombi 0x1000b30f SYMBOL
// ___ld12mul

// LIBRARY: zombi 0x1000b52f SYMBOL
// ___multtenpow12

// LIBRARY: zombi 0x1000b5ab SYMBOL
// _calloc

// LIBRARY: zombi 0x1000b628 SYMBOL
// __fcloseall

// LIBRARY: zombi 0x1000b680 SYMBOL
// __read

// LIBRARY: zombi 0x1000b876 SYMBOL
// __chsize

// LIBRARY: zombi 0x1000b9bc SYMBOL
// __setmode

// LIBRARY: zombi 0x1000ba40 SYMBOL
// RtlUnwind

// LIBRARY: zombi 0x1000ba50 SYMBOL
// __strcmpi

// Module globals (.data).

// GLOBAL: zombi 0x1000d030
char * g_months[12];

// GLOBAL: zombi 0x1000d060
char g_month_jan[8];

// GLOBAL: zombi 0x1000d068
char g_month_feb[9];

// GLOBAL: zombi 0x1000d074
char g_month_mar[6];

// GLOBAL: zombi 0x1000d07c
char g_month_apr[6];

// GLOBAL: zombi 0x1000d084
char g_month_may[4];

// GLOBAL: zombi 0x1000d088
char g_month_jun[5];

// GLOBAL: zombi 0x1000d090
char g_month_jul[5];

// GLOBAL: zombi 0x1000d098
char g_month_aug[7];

// GLOBAL: zombi 0x1000d0a0
char g_month_sep[10];

// GLOBAL: zombi 0x1000d0ac
char g_month_oct[8];

// GLOBAL: zombi 0x1000d0b4
char g_month_nov[9];

// GLOBAL: zombi 0x1000d0c0
char g_month_dec[9];

// GLOBAL: zombi 0x1000d0cc
int g_deadOne;

// Module string literals (.data).

// STRING: zombi 0x1000d0d0
// "zombi"

// STRING: zombi 0x1000d0d8
// "man"

// STRING: zombi 0x1000d0dc
// "man"

// STRING: zombi 0x1000d0e0
// "l"

// STRING: zombi 0x1000d0e4
// "RESOURCE\\WORLDS\\%s"

// STRING: zombi 0x1000d0f8
// "devka1.idf"

// STRING: zombi 0x1000d104
// "devka2.idf"

// STRING: zombi 0x1000d110
// "devka3.idf"

// STRING: zombi 0x1000d11c
// "citizen1.idf"

// STRING: zombi 0x1000d12c
// "citizen2.idf"

// STRING: zombi 0x1000d13c
// "citizen3.idf"

// STRING: zombi 0x1000d14c
// "citizen4.idf"

// STRING: zombi 0x1000d15c
// "doc.idf"

// STRING: zombi 0x1000d164
// "chicken.idf"

// STRING: zombi 0x1000d170
// "model"

// STRING: zombi 0x1000d178
// "_fk.cff"

// STRING: zombi 0x1000d180
// "fakel2"

// STRING: zombi 0x1000d188
// "l"

// STRING: zombi 0x1000d18c
// "sab1"

// STRING: zombi 0x1000d194
// "sab2"

// STRING: zombi 0x1000d19c
// "ll"

// STRING: zombi 0x1000d1a0
// "shadow"

// STRING: zombi 0x1000d1a8
// "zombi"

// STRING: zombi 0x1000d1b0
// "man"

// STRING: zombi 0x1000d1b4
// "nSpeech"

// STRING: zombi 0x1000d1bc
// "svist"

// STRING: zombi 0x1000d1c4
// "svist"

// STRING: zombi 0x1000d1cc
// "l"

// STRING: zombi 0x1000d1d0
// "land_sector"

// STRING: zombi 0x1000d1dc
// "stand_atack"

// STRING: zombi 0x1000d1e8
// "stand_calm"

// STRING: zombi 0x1000d1f4
// "start_walk"

// STRING: zombi 0x1000d200
// "cyrcle_walk"

// STRING: zombi 0x1000d20c
// "finish_walk"

// STRING: zombi 0x1000d218
// "stap_back_calm"

// STRING: zombi 0x1000d228
// "turn_right_calm"

// STRING: zombi 0x1000d238
// "turn_left_calm"

// STRING: zombi 0x1000d248
// "to_atack_pos"

// STRING: zombi 0x1000d258
// "to_stand_pos"

// STRING: zombi 0x1000d268
// "stap_forward_atack"

// STRING: zombi 0x1000d27c
// "stap_back_atack"

// STRING: zombi 0x1000d28c
// "turn_right_atack"

// STRING: zombi 0x1000d2a0
// "turn_left_atack"

// STRING: zombi 0x1000d2b0
// "hit_1"

// STRING: zombi 0x1000d2b8
// "hit_2"

// STRING: zombi 0x1000d2c0
// "hit_3"

// STRING: zombi 0x1000d2c8
// "hit_4"

// STRING: zombi 0x1000d2d0
// "block_1"

// STRING: zombi 0x1000d2d8
// "block_2"

// STRING: zombi 0x1000d2e0
// "block_3"

// STRING: zombi 0x1000d2e8
// "block_4"

// STRING: zombi 0x1000d2f0
// "death_1"

// STRING: zombi 0x1000d2f8
// "death_2"

// STRING: zombi 0x1000d300
// "do_some1"

// STRING: zombi 0x1000d30c
// "do_some2"

// STRING: zombi 0x1000d318
// "do_some3"

// STRING: zombi 0x1000d324
// "hi_1"

// STRING: zombi 0x1000d32c
// "hi_2"

// STRING: zombi 0x1000d334
// "talk_1"

// STRING: zombi 0x1000d33c
// "talk_2"

// STRING: zombi 0x1000d344
// "talk_3"

// STRING: zombi 0x1000d34c
// "talk_4"

// STRING: zombi 0x1000d354
// "0"

// STRING: zombi 0x1000d358
// "RESOURCE\\WORLDS\\anim_types.idf"

// STRING: zombi 0x1000d378
// "name"

// STRING: zombi 0x1000d380
// "RESOURCE\\WORLDS\\CHARACTERS\\"

// STRING: zombi 0x1000d39c
// "anim_file"

// STRING: zombi 0x1000d3a8
// "anim_file"

// STRING: zombi 0x1000d3b4
// "traktir_man.idf"

// STRING: zombi 0x1000d3c4
// "null"

// STRING: zombi 0x1000d3cc
// "name"

// STRING: zombi 0x1000d3d4
// "name"

// STRING: zombi 0x1000d3dc
// "0"

// STRING: zombi 0x1000d3e0
// "%s"

// STRING: zombi 0x1000d3e4
// "name"

// STRING: zombi 0x1000d3ec
// "%d"

// STRING: zombi 0x1000d3f0
// "start_action"

// STRING: zombi 0x1000d400
// "%d"

// STRING: zombi 0x1000d404
// "end_action"

// STRING: zombi 0x1000d410
// "%d"

// STRING: zombi 0x1000d414
// "speed"

// STRING: zombi 0x1000d41c
// "RESOURCE\\WORLDS\\locations\\snd\\"

// STRING: zombi 0x1000d43c
// ".snd"

// STRING: zombi 0x1000d444
// "r"

// STRING: zombi 0x1000d448
// "%s"

// STRING: zombi 0x1000d44c
// "%s"

// STRING: zombi 0x1000d450
// "%s"

// STRING: zombi 0x1000d454
// "%s"

// STRING: zombi 0x1000d458
// "%s"

// STRING: zombi 0x1000d45c
// "%s"

// STRING: zombi 0x1000d460
// "%s"

// STRING: zombi 0x1000d464
// "%s"

// STRING: zombi 0x1000d468
// "%s"

// STRING: zombi 0x1000d46c
// "%s"

// STRING: zombi 0x1000d470
// "%s"

// STRING: zombi 0x1000d474
// "%s"

// Vtables.

// VTABLE: zombi 0x1000c0c0
// class ZOMBI_BASE {};

// VTABLE: zombi 0x1000c0ec
// class Entity {};

// VTABLE: zombi 0x1000c110
// class ZOMBI_IDF {};

// VTABLE: zombi 0x1000c120
// class ZOMBI {};

// VTABLE: zombi 0x1000c14c
// class ZOMBI_CORE {};
