// reccmp catalogue for MAN.
// Nameref markers only: not compiled and in no project.
//
// Non-function bytes in the module code range (documented for the PE audit):
// - 0x100011a3..0x100011af: alignment NOPs before the MAN_IDF scalar deleting
//   destructor at 0x100011b0.
// - 0x100020c3: alignment NOP after MAN::ProcessMessage.
// - 0x100020c4..0x100020d7: 5-entry switch jump table for ProcessMessage
//   (the indirect jump at 0x1000201d).
// - 0x100020d3 and 0x100020d8..0x10002147: byte case-index table read at
//   0x10002017.  The 0x100020d8 IDA mis-split also covers 0x10002153, an
//   interior address of MAN::f5 whose real start is 0x10002150.
// - 0x10002148..0x1000214f: alignment NOPs before MAN::f5.
// - 0x100024e7..0x100024e8: alignment NOP and 7-entry switch jump table for
//   MAN::f5 (indirect jump at 0x100023a7).  0x10002503 is the last byte of
//   that table's last dword; 0x10002504..0x10002513 is the 16-byte case-index
//   table read at 0x100023a1; 0x10002514..0x1000251f are alignment NOPs.
// - 0x10003dab: alignment NOP after MAN::Realize.  0x10003dac..0x10003eef
//   holds Realize's switch tables (jump/byte tables at 0x10003dac,
//   0x10003db8, 0x10003dd4, 0x10003de0, 0x10003e04, 0x10003e18,
//   0x10003e40, 0x10003e48, 0x10003e68 and 0x10003e74).
// - 0x10003ef0 is the MAN::Execute stub between the tables and LoadActions.

// FUNCTION: MAN 0x10001000 SYMBOL
// ??0MAN_BASE@@QAE@XZ

// FUNCTION: MAN 0x10001050 SYMBOL
// ?Init@Entity@@UAEKPAX@Z

// FUNCTION: MAN 0x10001060 SYMBOL
// ?CreateState@Entity@@UAEKKK@Z

// FUNCTION: MAN 0x10001070 SYMBOL
// ?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z

// FUNCTION: MAN 0x10001080 SYMBOL
// ?f5@Entity@@UAEKKKK@Z

// FUNCTION: MAN 0x10001090 SYMBOL
// ?Init@MAN_BASE@@UAEKPAX@Z

// FUNCTION: MAN 0x100010a0 SYMBOL
// ?ProcessMessage@MAN_BASE@@UAEKPAUMESSAGE@@@Z

// FUNCTION: MAN 0x100010b0 SYMBOL
// ?Set6@MAN_BASE@@UAEKMMMMMM@Z

// FUNCTION: MAN 0x10001100 SYMBOL
// ?SetValue@MAN_BASE@@UAEKKM@Z

// FUNCTION: MAN 0x10001120 SYMBOL
// ?f4@MAN_BASE@@UAEKKK@Z

// FUNCTION: MAN 0x10001130 SYMBOL
// ?Find@MAN_CONTROLS@@QAEHHH@Z

// FUNCTION: MAN 0x10001160 SYMBOL
// ??0MAN_IDF@@QAE@XZ

// FUNCTION: MAN 0x100011b0 SYMBOL
// ??_EMAN_IDF@@UAEPAXI@Z

// FUNCTION: MAN 0x10001230 SYMBOL
// ??1MAN_IDF@@UAE@XZ

// FUNCTION: MAN 0x100012a0 SYMBOL
// ?Open@MAN_IDF@@UAEHPBD@Z

// FUNCTION: MAN 0x10001370 SYMBOL
// ?Close@MAN_IDF@@QAEXXZ

// FUNCTION: MAN 0x100013d0 SYMBOL
// ?LoadIndex@MAN_IDF@@QAEHXZ

// FUNCTION: MAN 0x100014a0 SYMBOL
// ?LoadRecord@MAN_IDF@@QAEHH@Z

// FUNCTION: MAN 0x10001680 SYMBOL
// ?FindField@MAN_IDF@@QAEPBDHPBD@Z

// FUNCTION: MAN 0x100016f0 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z

// FUNCTION: MAN 0x10001710 SYMBOL
// ??_GMAN@@UAEPAXI@Z

// FUNCTION: MAN 0x10001750 SYMBOL
// ??0MAN@@QAE@XZ

// FUNCTION: MAN 0x10001780 SYMBOL
// ??_GEntity@@UAEPAXI@Z

// FUNCTION: MAN 0x100017a0 SYMBOL
// ?Init@MAN@@UAEKPAX@Z

// FUNCTION: MAN 0x10001a80 SYMBOL
// ?ProcessMessage@MAN@@UAEKPAUMESSAGE@@@Z

// FUNCTION: MAN 0x10002150 SYMBOL
// ?f5@MAN@@UAEKKKK@Z

// FUNCTION: MAN 0x10002520 SYMBOL
// ?Update@MAN@@QAEXH@Z

// FUNCTION: MAN 0x100029b0 SYMBOL
// ?CheckCollision@MAN@@QAEXXZ

// FUNCTION: MAN 0x100031a0 SYMBOL
// ?Realize@MAN@@UAEKK@Z

// FUNCTION: MAN 0x10003ef0 SYMBOL
// ?Execute@MAN@@UAEKK@Z

// FUNCTION: MAN 0x10003f00 SYMBOL
// ?LoadActions@MAN@@QAEXPBD@Z

// FUNCTION: MAN 0x10004980 SYMBOL
// ?LoadSnd@MAN@@QAEXPBD@Z


// CRT/library bodies.

// LIBRARY: MAN 0x10004b00 SYMBOL
// ??3@YAXPAX@Z

// LIBRARY: MAN 0x10004b0b SYMBOL
// __fpmath

// LIBRARY: MAN 0x10004b22 SYMBOL
// __fpclear

// LIBRARY: MAN 0x10004b23 SYMBOL
// __cfltcvt_init

// LIBRARY: MAN 0x10004b5b SYMBOL
// _sscanf

// LIBRARY: MAN 0x10004b8f SYMBOL
// _sprintf

// LIBRARY: MAN 0x10004be1 SYMBOL
// _free

// LIBRARY: MAN 0x10004c10 SYMBOL
// _malloc

// LIBRARY: MAN 0x10004c22 SYMBOL
// __nh_malloc

// LIBRARY: MAN 0x10004c4e SYMBOL
// __heap_alloc

// LIBRARY: MAN 0x10004c84 SYMBOL
// ??2@YAPAXI@Z

// LIBRARY: MAN 0x10004c92 SYMBOL
// _srand

// LIBRARY: MAN 0x10004c9c SYMBOL
// _rand

// LIBRARY: MAN 0x10004cba SYMBOL
// _fclose

// LIBRARY: MAN 0x10004d10 SYMBOL
// _fscanf

// LIBRARY: MAN 0x10004d26 SYMBOL
// __fsopen

// LIBRARY: MAN 0x10004d46 SYMBOL
// _fopen

// LIBRARY: MAN 0x10004d5c SYMBOL
// __ftol

// LIBRARY: MAN 0x10004d83 SYMBOL
// __CRT_INIT@12

// LIBRARY: MAN 0x10004e3b SYMBOL
// __DllMainCRTStartup@12

// LIBRARY: MAN 0x10004ed8 SYMBOL
// __amsg_exit

// LIBRARY: MAN 0x10004f0b SYMBOL
// __setdefaultprecision

// LIBRARY: MAN 0x10004f1d SYMBOL
// __ms_p5_test_fdiv

// LIBRARY: MAN 0x10004f5b SYMBOL
// __ms_p5_mp_test_fdiv

// LIBRARY: MAN 0x10004f84 SYMBOL
// __forcdecpt

// LIBRARY: MAN 0x10004fde SYMBOL
// __cropzeros

// LIBRARY: MAN 0x1000502c SYMBOL
// __positive

// LIBRARY: MAN 0x10005044 SYMBOL
// __fassign

// LIBRARY: MAN 0x10005082 SYMBOL
// __cftoe

// LIBRARY: MAN 0x10005186 SYMBOL
// __cftof

// LIBRARY: MAN 0x10005264 SYMBOL
// __cftog

// LIBRARY: MAN 0x100052ff SYMBOL
// __cftoe_g

// LIBRARY: MAN 0x10005326 SYMBOL
// __cftof_g

// LIBRARY: MAN 0x10005349 SYMBOL
// __cfltcvt

// LIBRARY: MAN 0x1000539a SYMBOL
// __shift

// LIBRARY: MAN 0x100053bf SYMBOL
// __input

// LIBRARY: MAN 0x10005de4 SYMBOL
// __hextodec

// LIBRARY: MAN 0x10005e1b SYMBOL
// _fgetc

// LIBRARY: MAN 0x10005e35 SYMBOL
// __un_inc

// LIBRARY: MAN 0x10005e4c SYMBOL
// __whiteout

// LIBRARY: MAN 0x10005e70 SYMBOL
// _strlen

// LIBRARY: MAN 0x10005eeb SYMBOL
// __flsbuf

// LIBRARY: MAN 0x10006000 SYMBOL
// __output

// LIBRARY: MAN 0x10006741 SYMBOL
// _write_char

// LIBRARY: MAN 0x10006776 SYMBOL
// _write_multi_char

// LIBRARY: MAN 0x100067a7 SYMBOL
// _write_string

// LIBRARY: MAN 0x100067df SYMBOL
// _get_int_arg

// LIBRARY: MAN 0x100067ec SYMBOL
// _get_int64_arg

// LIBRARY: MAN 0x100067fc SYMBOL
// _get_short_arg

// LIBRARY: MAN 0x1000680a SYMBOL
// __heap_init

// LIBRARY: MAN 0x10006846 SYMBOL
// __heap_term

// LIBRARY: MAN 0x100068bb SYMBOL
// ___sbh_heap_init

// LIBRARY: MAN 0x100068f9 SYMBOL
// ___sbh_find_block

// LIBRARY: MAN 0x10006924 SYMBOL
// ___sbh_free_block

// LIBRARY: MAN 0x10006c4f SYMBOL
// ___sbh_alloc_block

// LIBRARY: MAN 0x10006f58 SYMBOL
// ___sbh_alloc_new_region

// LIBRARY: MAN 0x10007009 SYMBOL
// ___sbh_alloc_new_group

// LIBRARY: MAN 0x10007104 SYMBOL
// __callnewh

// LIBRARY: MAN 0x1000711f SYMBOL
// __isctype

// LIBRARY: MAN 0x100071a0 SYMBOL
// __allmul

// LIBRARY: MAN 0x100071d4 SYMBOL
// __close

// LIBRARY: MAN 0x10007287 SYMBOL
// __freebuf

// LIBRARY: MAN 0x100072b2 SYMBOL
// _fflush

// LIBRARY: MAN 0x100072ed SYMBOL
// __flush

// LIBRARY: MAN 0x10007349 SYMBOL
// _write_char

// LIBRARY: MAN 0x10007352 SYMBOL
// _flsall

// LIBRARY: MAN 0x100073bf SYMBOL
// __openfile

// LIBRARY: MAN 0x1000752f SYMBOL
// __getstream

// LIBRARY: MAN 0x100075a7 SYMBOL
// __cinit

// LIBRARY: MAN 0x100075d4 SYMBOL
// __exit

// LIBRARY: MAN 0x100075e5 SYMBOL
// __cexit

// LIBRARY: MAN 0x100075f4 SYMBOL
// _doexit

// LIBRARY: MAN 0x1000768d SYMBOL
// __initterm

// LIBRARY: MAN 0x100076a7 SYMBOL
// __ioinit

// LIBRARY: MAN 0x10007852 SYMBOL
// __ioterm

// LIBRARY: MAN 0x10007875 SYMBOL
// __setenvp

// LIBRARY: MAN 0x1000792e SYMBOL
// __setargv

// LIBRARY: MAN 0x100079c7 SYMBOL
// _parse_cmdline

// LIBRARY: MAN 0x10007b7b SYMBOL
// ___crtGetEnvironmentStringsA

// LIBRARY: MAN 0x10007cad SYMBOL
// _DllMain@12

// LIBRARY: MAN 0x10007ccd SYMBOL
// __FF_MSGBANNER

// LIBRARY: MAN 0x10007d06 SYMBOL
// __NMSG_WRITE

// LIBRARY: MAN 0x10007e59 SYMBOL
// __control87

// LIBRARY: MAN 0x10007e8e SYMBOL
// __controlfp

// LIBRARY: MAN 0x10007ea4 SYMBOL
// __abstract_cw

// LIBRARY: MAN 0x10007f36 SYMBOL
// __hw_cw

// LIBRARY: MAN 0x10007fbf SYMBOL
// _tolower

// LIBRARY: MAN 0x1000808a SYMBOL
// __ZeroTail

// LIBRARY: MAN 0x100080d3 SYMBOL
// __IncMan

// LIBRARY: MAN 0x10008129 SYMBOL
// __RoundMan

// LIBRARY: MAN 0x100081b5 SYMBOL
// __CopyMan

// LIBRARY: MAN 0x100081d0 SYMBOL
// __FillZeroMan

// LIBRARY: MAN 0x100081dc SYMBOL
// __IsZeroMan

// LIBRARY: MAN 0x100081f7 SYMBOL
// __ShrMan

// LIBRARY: MAN 0x10008284 SYMBOL
// __ld12cvt

// LIBRARY: MAN 0x100083f0 SYMBOL
// sub_100083F0

// LIBRARY: MAN 0x10008406 SYMBOL
// sub_10008406

// LIBRARY: MAN 0x1000841c SYMBOL
// sub_1000841C

// LIBRARY: MAN 0x10008449 SYMBOL
// sub_10008449

// LIBRARY: MAN 0x10008480 SYMBOL
// _strcpy

// LIBRARY: MAN 0x10008490 SYMBOL
// _strcat

// LIBRARY: MAN 0x10008570 SYMBOL
// __fptostr

// LIBRARY: MAN 0x100085e7 SYMBOL
// __fltout

// LIBRARY: MAN 0x1000864b SYMBOL
// ___dtold

// LIBRARY: MAN 0x10008710 SYMBOL
// _memset

// LIBRARY: MAN 0x10008770 SYMBOL
// _memcpy

// LIBRARY: MAN 0x10008aa5 SYMBOL
// __fptrap

// LIBRARY: MAN 0x10008aac SYMBOL
// sub_10008AAC

// LIBRARY: MAN 0x10008aae SYMBOL
// _mbtowc

// LIBRARY: MAN 0x10008b76 SYMBOL
// _isspace

// LIBRARY: MAN 0x10008ba0 SYMBOL
// __allshl

// LIBRARY: MAN 0x10008bbf SYMBOL
// __filbuf

// LIBRARY: MAN 0x10008c98 SYMBOL
// _ungetc

// LIBRARY: MAN 0x10008d06 SYMBOL
// __lseek

// LIBRARY: MAN 0x10008da0 SYMBOL
// __write

// LIBRARY: MAN 0x10008f4d SYMBOL
// __getbuf

// LIBRARY: MAN 0x10008f91 SYMBOL
// __isatty

// LIBRARY: MAN 0x10008fb7 SYMBOL
// ___initstdio

// LIBRARY: MAN 0x1000905c SYMBOL
// ___endstdio

// LIBRARY: MAN 0x10009070 SYMBOL
// _wctomb

// LIBRARY: MAN 0x100090e0 SYMBOL
// __aulldiv

// LIBRARY: MAN 0x10009150 SYMBOL
// __aullrem

// LIBRARY: MAN 0x100091c5 SYMBOL
// ___crtGetStringTypeA

// LIBRARY: MAN 0x1000930e SYMBOL
// ___strgtold12

// LIBRARY: MAN 0x100097df SYMBOL
// __dosmaperr

// LIBRARY: MAN 0x10009846 SYMBOL
// __alloc_osfhnd

// LIBRARY: MAN 0x100098db SYMBOL
// __set_osfhnd

// LIBRARY: MAN 0x10009952 SYMBOL
// __free_osfhnd

// LIBRARY: MAN 0x100099cc SYMBOL
// __get_osfhandle

// LIBRARY: MAN 0x10009a09 SYMBOL
// __commit

// LIBRARY: MAN 0x10009a60 SYMBOL
// __sopen

// LIBRARY: MAN 0x10009d19 SYMBOL
// __setmbcp

// LIBRARY: MAN 0x10009eb2 SYMBOL
// _getSystemCP

// LIBRARY: MAN 0x10009efc SYMBOL
// _CPtoLCID

// LIBRARY: MAN 0x10009f2f SYMBOL
// _setSBCS

// LIBRARY: MAN 0x10009f58 SYMBOL
// _setSBUpLow

// LIBRARY: MAN 0x1000a0dd SYMBOL
// ___initmbctable

// LIBRARY: MAN 0x1000a100 SYMBOL
// _memcpy

// LIBRARY: MAN 0x1000a435 SYMBOL
// ___crtMessageBoxA

// LIBRARY: MAN 0x1000a4c0 SYMBOL
// _strncpy

// LIBRARY: MAN 0x1000a5be SYMBOL
// ___crtLCMapStringA

// LIBRARY: MAN 0x1000a7e2 SYMBOL
// _strncnt

// LIBRARY: MAN 0x1000a80d SYMBOL
// ___addl

// LIBRARY: MAN 0x1000a82e SYMBOL
// ___add_12

// LIBRARY: MAN 0x1000a88c SYMBOL
// ___shl_12

// LIBRARY: MAN 0x1000a8ba SYMBOL
// ___shr_12

// LIBRARY: MAN 0x1000a8e7 SYMBOL
// ___mtold12

// LIBRARY: MAN 0x1000a9ae SYMBOL
// _$I10_OUTPUT

// LIBRARY: MAN 0x1000ac41 SYMBOL
// __read

// LIBRARY: MAN 0x1000ae37 SYMBOL
// _calloc

// LIBRARY: MAN 0x1000aeb4 SYMBOL
// __fcloseall

// LIBRARY: MAN 0x1000af0c SYMBOL
// __global_unwind2

// LIBRARY: MAN 0x1000af2c SYMBOL
// __unwind_handler

// LIBRARY: MAN 0x1000af4e SYMBOL
// __local_unwind2

// LIBRARY: MAN 0x1000afb6 SYMBOL
// __abnormal_termination

// LIBRARY: MAN 0x1000afd9 SYMBOL
// __NLG_Notify1

// LIBRARY: MAN 0x1000afe2 SYMBOL
// __NLG_Notify

// LIBRARY: MAN 0x1000b004 SYMBOL
// __except_handler3

// LIBRARY: MAN 0x1000b0c1 SYMBOL
// __seh_longjmp_unwind@4

// LIBRARY: MAN 0x1000b0e0 SYMBOL
// __alloca_probe

// LIBRARY: MAN 0x1000b10f SYMBOL
// ___ld12mul

// LIBRARY: MAN 0x1000b32f SYMBOL
// ___multtenpow12

// LIBRARY: MAN 0x1000b3ab SYMBOL
// __chsize

// LIBRARY: MAN 0x1000b4f1 SYMBOL
// __setmode

// LIBRARY: MAN 0x1000b570 SYMBOL
// RtlUnwind@16

// LIBRARY: MAN 0x1000b580 SYMBOL
// __strcmpi



// Module globals (.data).

// GLOBAL: MAN 0x1000d030
char g_s_controlsIni[26];

// GLOBAL: MAN 0x1000d04c
char g_s_controlFmt[10];

// GLOBAL: MAN 0x1000d058
char g_s_controls[9];

// GLOBAL: MAN 0x1000d064
char g_s_controlLayout[15];

// GLOBAL: MAN 0x1000d074
int g_deadControlCount;

// GLOBAL: MAN 0x1000d078
char g_s_deadModel[6];

// GLOBAL: MAN 0x1000d398
char * g_months[12];

// GLOBAL: MAN 0x1000d3c8
char g_month_jan[8];

// GLOBAL: MAN 0x1000d3d0
char g_month_feb[9];

// GLOBAL: MAN 0x1000d3dc
char g_month_mar[6];

// GLOBAL: MAN 0x1000d3e4
char g_month_apr[6];

// GLOBAL: MAN 0x1000d3ec
char g_month_may[4];

// GLOBAL: MAN 0x1000d3f0
char g_month_jun[5];

// GLOBAL: MAN 0x1000d3f8
char g_month_jul[5];

// GLOBAL: MAN 0x1000d400
char g_month_aug[7];

// GLOBAL: MAN 0x1000d408
char g_month_sep[10];

// GLOBAL: MAN 0x1000d414
char g_month_oct[8];

// GLOBAL: MAN 0x1000d41c
char g_month_nov[9];

// GLOBAL: MAN 0x1000d428
char g_month_dec[9];

// GLOBAL: MAN 0x1000d434
char g_dateFormat[17];

// Module string literals (.data).

// STRING: MAN 0x1000d080
// "toolbarB"

// STRING: MAN 0x1000d08c
// "RESOURCE\\WORLDS\\%s"

// STRING: MAN 0x1000d0a0
// ".idf"

// STRING: MAN 0x1000d0a8
// "model"

// STRING: MAN 0x1000d0b0
// "_fk.cff"

// STRING: MAN 0x1000d0b8
// "fakel2"

// STRING: MAN 0x1000d0c0
// "l"

// STRING: MAN 0x1000d0c4
// "sab1"

// STRING: MAN 0x1000d0cc
// "sab2"

// STRING: MAN 0x1000d0d4
// "ff"

// STRING: MAN 0x1000d0d8
// "cam_city"

// STRING: MAN 0x1000d0e4
// "ll"

// STRING: MAN 0x1000d0e8
// "shadow"

// STRING: MAN 0x1000d0f0
// "land_sector"

// STRING: MAN 0x1000d0fc
// "zombi"

// STRING: MAN 0x1000d104
// "l"

// STRING: MAN 0x1000d108
// "ff"

// STRING: MAN 0x1000d10c
// "cam_city"

// STRING: MAN 0x1000d118
// "l"

// STRING: MAN 0x1000d11c
// "land_sector"

// STRING: MAN 0x1000d128
// "lb"

// STRING: MAN 0x1000d12c
// "stand_atack"

// STRING: MAN 0x1000d138
// "stand_calm"

// STRING: MAN 0x1000d144
// "start_walk"

// STRING: MAN 0x1000d150
// "cyrcle_walk"

// STRING: MAN 0x1000d15c
// "finish_walk"

// STRING: MAN 0x1000d168
// "stap_back_calm"

// STRING: MAN 0x1000d178
// "turn_right_calm"

// STRING: MAN 0x1000d188
// "turn_left_calm"

// STRING: MAN 0x1000d198
// "to_atack_pos"

// STRING: MAN 0x1000d1a8
// "to_stand_pos"

// STRING: MAN 0x1000d1b8
// "stap_forward_atack"

// STRING: MAN 0x1000d1cc
// "stap_back_atack"

// STRING: MAN 0x1000d1dc
// "turn_right_atack"

// STRING: MAN 0x1000d1f0
// "turn_left_atack"

// STRING: MAN 0x1000d200
// "hit_1"

// STRING: MAN 0x1000d208
// "hit_2"

// STRING: MAN 0x1000d210
// "hit_3"

// STRING: MAN 0x1000d218
// "hit_4"

// STRING: MAN 0x1000d220
// "block_1"

// STRING: MAN 0x1000d228
// "block_2"

// STRING: MAN 0x1000d230
// "block_3"

// STRING: MAN 0x1000d238
// "block_4"

// STRING: MAN 0x1000d240
// "death_1"

// STRING: MAN 0x1000d248
// "death_2"

// STRING: MAN 0x1000d250
// "do_some1"

// STRING: MAN 0x1000d25c
// "do_some2"

// STRING: MAN 0x1000d268
// "do_some3"

// STRING: MAN 0x1000d274
// "hi_1"

// STRING: MAN 0x1000d27c
// "hi_2"

// STRING: MAN 0x1000d284
// "talk_1"

// STRING: MAN 0x1000d28c
// "talk_2"

// STRING: MAN 0x1000d294
// "talk_3"

// STRING: MAN 0x1000d29c
// "talk_4"

// STRING: MAN 0x1000d2a4
// "left_rot"

// STRING: MAN 0x1000d2b0
// "right_rot"

// STRING: MAN 0x1000d2bc
// "open_door"

// STRING: MAN 0x1000d2c8
// "start_run"

// STRING: MAN 0x1000d2d4
// "circle_run"

// STRING: MAN 0x1000d2e0
// "end_run"

// STRING: MAN 0x1000d2e8
// "0"

// STRING: MAN 0x1000d2ec
// "name"

// STRING: MAN 0x1000d2f4
// "name"

// STRING: MAN 0x1000d2fc
// "0"

// STRING: MAN 0x1000d300
// "%s"

// STRING: MAN 0x1000d304
// "name"

// STRING: MAN 0x1000d30c
// "%d"

// STRING: MAN 0x1000d310
// "start_action"

// STRING: MAN 0x1000d320
// "%d"

// STRING: MAN 0x1000d324
// "end_action"

// STRING: MAN 0x1000d330
// "%d"

// STRING: MAN 0x1000d334
// "speed"

// STRING: MAN 0x1000d33c
// "RESOURCE\\WORLDS\\locations\\snd\\"

// STRING: MAN 0x1000d35c
// ".snd"

// STRING: MAN 0x1000d364
// "r"

// STRING: MAN 0x1000d368
// "%s"

// STRING: MAN 0x1000d36c
// "%s"

// STRING: MAN 0x1000d370
// "%s"

// STRING: MAN 0x1000d374
// "%s"

// STRING: MAN 0x1000d378
// "%s"

// STRING: MAN 0x1000d37c
// "%s"

// STRING: MAN 0x1000d380
// "%s"

// STRING: MAN 0x1000d384
// "%s"

// STRING: MAN 0x1000d388
// "%s"

// STRING: MAN 0x1000d38c
// "%s"

// STRING: MAN 0x1000d390
// "%s"

// STRING: MAN 0x1000d394
// "%s"

// Module constants (.rdata).

// GLOBAL: MAN 0x1000c170
float g_pi;

// GLOBAL: MAN 0x1000c174
float g_f_063;

// GLOBAL: MAN 0x1000c178
float g_f_neg01;

// GLOBAL: MAN 0x1000c17c
float g_f_01;

// GLOBAL: MAN 0x1000c180
float g_f_zero;

// GLOBAL: MAN 0x1000c184
float g_f_00015;

// GLOBAL: MAN 0x1000c188
double g_d_zero;

// GLOBAL: MAN 0x1000c190
float g_f_100;

// GLOBAL: MAN 0x1000c194
float g_f_05236;

// GLOBAL: MAN 0x1000c198
float g_f_pi2;

// GLOBAL: MAN 0x1000c19c
float g_f_03;

// GLOBAL: MAN 0x1000c1a0
float g_f_20944;

// GLOBAL: MAN 0x1000c1a8
double g_d_0091;

// GLOBAL: MAN 0x1000c1b0
double g_d_025;

// GLOBAL: MAN 0x1000c1b8
float g_f_042;

// GLOBAL: MAN 0x1000c1bc
float g_f_005236;

// GLOBAL: MAN 0x1000c1c0
float g_f_0395;

// GLOBAL: MAN 0x1000c1c4
float g_f_0375;

// GLOBAL: MAN 0x1000c1c8
float g_f_06;

// GLOBAL: MAN 0x1000c1d0
double g_d_05;

// GLOBAL: MAN 0x1000c1d8
float g_f_05;

// GLOBAL: MAN 0x1000c1dc
float g_f_1;

// GLOBAL: MAN 0x1000c1e0
double g_d_0395;

// GLOBAL: MAN 0x1000c1e8
float g_f_07854;

// GLOBAL: MAN 0x1000c1f0
double g_d_0375;

// GLOBAL: MAN 0x1000c1f8
double g_d_0275;

// GLOBAL: MAN 0x1000c200
double g_d_0285;

// GLOBAL: MAN 0x1000c208
float g_f_2;

// GLOBAL: MAN 0x1000c20c
float g_f_007854;

// GLOBAL: MAN 0x1000c210
float g_f_00012;

// GLOBAL: MAN 0x1000c214
float g_f_00005;

// GLOBAL: MAN 0x1000c218
float g_f_0001;

// GLOBAL: MAN 0x1000c21c
float g_f_00001;

// Vtables.

// VTABLE: MAN 0x1000c0c0
// class MAN_BASE {};

// VTABLE: MAN 0x1000c0ec
// class Entity {};

// VTABLE: MAN 0x1000c110
// class MAN_IDF {};

// VTABLE: MAN 0x1000c118
// class MAN {};

// VTABLE: MAN 0x1000c144
// class MAN_CORE {};
