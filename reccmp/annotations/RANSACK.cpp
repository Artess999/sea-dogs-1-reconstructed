// reccmp catalogue for RANSACK (first pass, in progress).
// Nameref markers only: not compiled and in no project.
// Addresses are the reference image's.
//
// Audit documentation (non-marker evidence; see notes/ransack.md):
// UNCOVERED: 0x10001bb8 is the 40-byte switch case map for
// RansackWindow::Input (0x10001a10); table data, not a game body.
// The same switch table block starts at 0x10001ba1 (3-byte 0x90/0x8d4900
// alignment padding, 0x10001ba4 jump table of five 32-bit targets, 0x10001bb7
// is the last byte of the fifth pointer, 0x10001bb8 case map); the following
// 0x10001be0 is the real RansackWindow::OpenDialog body (marked below).
// UNCOVERED: 0x10002fa2 is the shared return-1 tail of RansackEntity::f5
// (0x10002F80, reference jz target); no separate source function.
// UNCOVERED: 0x10009d8b is the alignment gap before the RansackTransfer::Input
// switch table at 0x10009d8c; 0x10009da4 is the table case-map byte area.
// UNCOVERED: 0x1000adf0 is the RansackButton::Process switch jump table
// (0x1000abb0) and 0x1000ae04 is its switch case-map block; table data, not
// a game body.
// UNCOVERED: 0x1000b80d is the alignment gap before the RansackTextPanel
// HandleKey pointer table at 0x1000b810 and case map at 0x1000b82c;
// 0x1000b866 (sub_1000b866) is an interior split of RansackTextPanel::OnEvent
// that starts at 0x1000b860 (marked below).
// UNCOVERED: 0x1000f9bd (DllEntryPoint, CRT __DllMainCRTStartup@12) is the
// library entry point; reccmp pairs the module entry point automatically, so
// it is deliberately not given a LIBRARY marker here.
// UNCOVERED: 0x10001043, 0x100016cd, 0x100022eb, 0x1000460f, 0x1000815b,
// 0x1000a90c, 0x1000f54f are 0x90 alignment padding immediately before the
// next procedure (0x10001050, 0x100016d0, 0x100022f0, 0x10004610, 0x10008160,
// 0x1000a910, 0x1000f550); they are not separate bodies.

// Module data.

// GLOBAL: RANSACK 0x10018210
dword dword_10018210;
// GLOBAL: RANSACK 0x10018218
dword dword_10018218;
// GLOBAL: RANSACK 0x1001821c
dword dword_1001821C;
// GLOBAL: RANSACK 0x10018240
dword dword_10018240;
// GLOBAL: RANSACK 0x10018ccc
dword dword_10018CCC;
// GLOBAL: RANSACK 0x10019a8c
word word_10019A8C;
// GLOBAL: RANSACK 0x10019a90
word word_10019A90;
// GLOBAL: RANSACK 0x10019b10
word word_10019B10;
// GLOBAL: RANSACK 0x10019b3c
char byte_10019B3C;
// GLOBAL: RANSACK 0x10019b60
char byte_10019B60;
// GLOBAL: RANSACK 0x10019c08
dword dword_10019C08;
// GLOBAL: RANSACK 0x10019c0c
dword dword_10019C0C;
// GLOBAL: RANSACK 0x10019c14
float flt_10019C14;
// GLOBAL: RANSACK 0x10019c18
float flt_10019C18;
// GLOBAL: RANSACK 0x10019c1c
dword dword_10019C1C;
// GLOBAL: RANSACK 0x10019c38
char byte_10019C38;
// GLOBAL: RANSACK 0x1001a828
dword dword_1001A828;
// GLOBAL: RANSACK 0x1001a82c
dword dword_1001A82C;
// GLOBAL: RANSACK 0x1001a830
dword dword_1001A830;
// GLOBAL: RANSACK 0x1001a834
dword dword_1001A834;
// GLOBAL: RANSACK 0x1001a838
dword dword_1001A838;
// GLOBAL: RANSACK 0x1001a840
RANSACK_UI_MANAGER unk_1001A840;
// GLOBAL: RANSACK 0x1001a890
dword dword_1001A890;
// GLOBAL: RANSACK 0x1001a894
RansackWorld * dword_1001A894;
// GLOBAL: RANSACK 0x1001a898
char ReturnedString [4112];
// GLOBAL: RANSACK 0x1001b8a8
dword dword_1001B8A8;
// GLOBAL: RANSACK 0x1001b8ac
dword unk_1001B8AC [32][8];
// GLOBAL: RANSACK 0x1001b8bc
dword dword_1001B8BC [0x800];
// GLOBAL: RANSACK 0x1001bcac
float flt_1001BCAC;
// GLOBAL: RANSACK 0x1001bcf0
float flt_1001BCF0;
// GLOBAL: RANSACK 0x1001bcf4
dword dword_1001BCF4 [10][8];
// GLOBAL: RANSACK 0x1001bd24
dword dword_1001BD24;
// GLOBAL: RANSACK 0x1001bd28
dword dword_1001BD28;
// GLOBAL: RANSACK 0x1001bd2c
dword dword_1001BD2C;
// GLOBAL: RANSACK 0x1001bd44
dword dword_1001BD44;
// GLOBAL: RANSACK 0x1001bd48
dword dword_1001BD48;
// GLOBAL: RANSACK 0x1001bd4c
dword dword_1001BD4C;
// GLOBAL: RANSACK 0x1001be34
dword dword_1001BE34;
// GLOBAL: RANSACK 0x1001be38
dword unk_1001BE38 [3];
// GLOBAL: RANSACK 0x1001be44
dword dword_1001BE44;
// GLOBAL: RANSACK 0x1001be4c
dword dword_1001BE4C;
// GLOBAL: RANSACK 0x1001be50
dword dword_1001BE50;
// GLOBAL: RANSACK 0x1001be54
dword dword_1001BE54;
// GLOBAL: RANSACK 0x1001be60
dword dword_1001BE60;
// GLOBAL: RANSACK 0x1001be64
dword dword_1001BE64;
// GLOBAL: RANSACK 0x1001be68
dword dword_1001BE68;
// GLOBAL: RANSACK 0x1001be74
dword dword_1001BE74;
// GLOBAL: RANSACK 0x1001be8c
void * dword_1001BE8C [32];
// GLOBAL: RANSACK 0x1001c034
RansackPath * lpFileName;
// GLOBAL: RANSACK 0x1001c038
RANSACK_API * dword_1001C038;
// GLOBAL: RANSACK 0x1001c03c
RANSACK_DISPATCH * dword_1001C03C;
// GLOBAL: RANSACK 0x1001c040
RANSACK_API2D * dword_1001C040;
// GLOBAL: RANSACK 0x1001c044
RANSACK_SOUND_API * dword_1001C044;
// GLOBAL: RANSACK 0x1001c048
dword dword_1001C048;
// GLOBAL: RANSACK 0x1001c050
dword dword_1001C050;
// GLOBAL: RANSACK 0x1001c054
RansackFont * ArgList;
// GLOBAL: RANSACK 0x1001c058
void * dword_1001C058;
// GLOBAL: RANSACK 0x1001c05c
void * dword_1001C05C;
// GLOBAL: RANSACK 0x1001c060
void * dword_1001C060;
// GLOBAL: RANSACK 0x1001c064
void * dword_1001C064;
// GLOBAL: RANSACK 0x1001c068
void * dword_1001C068;
// GLOBAL: RANSACK 0x1001c06c
dword dword_1001C06C;
// GLOBAL: RANSACK 0x1001c070
dword dword_1001C070;
// GLOBAL: RANSACK 0x1001c074
dword dword_1001C074;
// GLOBAL: RANSACK 0x1001c078
dword dword_1001C078;
// GLOBAL: RANSACK 0x1001c07c
dword dword_1001C07C;
// GLOBAL: RANSACK 0x1001c080
char unk_1001C080 [4];
// GLOBAL: RANSACK 0x1001c084
char unk_1001C084 [4];
// GLOBAL: RANSACK 0x1001c088
char unk_1001C088 [4];
// GLOBAL: RANSACK 0x1001c08c
char unk_1001C08C [4];
// GLOBAL: RANSACK 0x1001c090
char unk_1001C090 [4];
// GLOBAL: RANSACK 0x1001c094
char unk_1001C094 [4];
// GLOBAL: RANSACK 0x1001c098
char byte_1001C098 [4];
// GLOBAL: RANSACK 0x1001c09c
char byte_1001C09C [4];
// GLOBAL: RANSACK 0x1001c0a0
dword dword_1001C0A0;
// GLOBAL: RANSACK 0x1001c0a4
dword dword_1001C0A4;
// GLOBAL: RANSACK 0x1001c0a8
dword dword_1001C0A8;
// GLOBAL: RANSACK 0x1001c0ac
dword dword_1001C0AC;
// GLOBAL: RANSACK 0x1001c0b8
char byte_1001C0B8 [4];
// GLOBAL: RANSACK 0x1001c0bc
char byte_1001C0BC [4];
// GLOBAL: RANSACK 0x1001c0c0
dword dword_1001C0C0;
// GLOBAL: RANSACK 0x1001c0c4
dword dword_1001C0C4;
// GLOBAL: RANSACK 0x1001c0c8
dword dword_1001C0C8;
// GLOBAL: RANSACK 0x1001c0cc
dword dword_1001C0CC;
// GLOBAL: RANSACK 0x1001c0d0
dword dword_1001C0D0;
// GLOBAL: RANSACK 0x1001c0e8
dword dword_1001C0E8;
// GLOBAL: RANSACK 0x1001c0f0
dword dword_1001C0F0;
// GLOBAL: RANSACK 0x1001c0f4
dword dword_1001C0F4;
// GLOBAL: RANSACK 0x1001c0f8
char byte_1001C0F8 [4];
// GLOBAL: RANSACK 0x1001c0fc
dword dword_1001C0FC;
// GLOBAL: RANSACK 0x1001c100
dword dword_1001C100;
// GLOBAL: RANSACK 0x1001c104
char byte_1001C104 [4];
// GLOBAL: RANSACK 0x1001c108
char unk_1001C108 [0x400][128];
// GLOBAL: RANSACK 0x1003c108
dword dword_1003C108 [0x400];
// GLOBAL: RANSACK 0x1003d108
dword dword_1003D108;
// GLOBAL: RANSACK 0x1003e814
RANSACK_API2D * dword_1003E814;
// GLOBAL: RANSACK 0x1003e818
word word_1003E818;
// GLOBAL: RANSACK 0x1003e81c
word word_1003E81C;

// GLOBAL: RANSACK 0x1001c0b4
char Default[4];
// GLOBAL: RANSACK 0x10019c10
dword dword_10019C10;
// GLOBAL: RANSACK 0x100187ac
char s_fmtFloat_100187AC[3];
// GLOBAL: RANSACK 0x100187bc
char s_fmtFloat_100187BC[3];
// GLOBAL: RANSACK 0x100188d0
char s_fmtFloat_100188D0[3];

// Strings.

// GLOBAL: RANSACK 0x10018040
char aBackground[11];
// GLOBAL: RANSACK 0x1001804c
char aMessagebox[11];
// GLOBAL: RANSACK 0x10018058
char aFonRect[9];
// GLOBAL: RANSACK 0x10018064
char aMessagebox_0[11];
// GLOBAL: RANSACK 0x10018070
char aEdittext[9];
// GLOBAL: RANSACK 0x1001807c
char aMessagebox_1[11];
// GLOBAL: RANSACK 0x10018088
char aLbYes[7];
// GLOBAL: RANSACK 0x10018090
char aMessagebox_2[11];
// GLOBAL: RANSACK 0x1001809c
char aLbOk[6];
// GLOBAL: RANSACK 0x100180a4
char aMessagebox_3[11];
// GLOBAL: RANSACK 0x100180b0
char aLbNo[6];
// GLOBAL: RANSACK 0x100180b8
char aMessagebox_4[11];
// GLOBAL: RANSACK 0x100180c4
char aLbCancel[10];
// GLOBAL: RANSACK 0x100180d0
char aMessagebox_5[11];
// GLOBAL: RANSACK 0x100180dc
char aLbRetry[9];
// GLOBAL: RANSACK 0x100180e8
char aMessagebox_6[11];
// GLOBAL: RANSACK 0x100180f4
char aAbcd[5];
// GLOBAL: RANSACK 0x100180fc
char aS[3];
// GLOBAL: RANSACK 0x10018130
char aJanuary[8];
// GLOBAL: RANSACK 0x10018138
char aFebruary[9];
// GLOBAL: RANSACK 0x10018144
char aMarch[6];
// GLOBAL: RANSACK 0x1001814c
char aApril[6];
// GLOBAL: RANSACK 0x10018154
char aMay[4];
// GLOBAL: RANSACK 0x10018158
char aJune[5];
// GLOBAL: RANSACK 0x10018160
char aJuly[5];
// GLOBAL: RANSACK 0x10018168
char aAugust[7];
// GLOBAL: RANSACK 0x10018170
char aSeptember[10];
// GLOBAL: RANSACK 0x1001817c
char aOctober[8];
// GLOBAL: RANSACK 0x10018184
char aNovember[9];
// GLOBAL: RANSACK 0x10018190
char aDecember[9];
// GLOBAL: RANSACK 0x1001819c
char aSDDDD[17];
// GLOBAL: RANSACK 0x100181c0
char RansackButtonSuffixes[4][20];
// GLOBAL: RANSACK 0x10018220
char aJonhGorynuch[14];
// GLOBAL: RANSACK 0x1001824c
char aUpLine[8][16];
// GLOBAL: RANSACK 0x100182cc
char aLeft[7][16];
// GLOBAL: RANSACK 0x1001833c
char aMain[5];
// GLOBAL: RANSACK 0x10018344
char aResourceIniRan[25];
// GLOBAL: RANSACK 0x10018360
char OutputString[34];
// GLOBAL: RANSACK 0x10018384
char KeyName[5];
// GLOBAL: RANSACK 0x1001838c
char aCommon_2[7];
// GLOBAL: RANSACK 0x10018394
char aCursor[7];
// GLOBAL: RANSACK 0x1001839c
char aCommon_3[7];
// GLOBAL: RANSACK 0x100183a4
char aTrans137Tga[14];
// GLOBAL: RANSACK 0x100183b4
char aWhite137Tga[14];
// GLOBAL: RANSACK 0x100183c4
char aScrollUp[10];
// GLOBAL: RANSACK 0x100183d0
char aCommon_4[7];
// GLOBAL: RANSACK 0x100183d8
char aNorTga[9];
// GLOBAL: RANSACK 0x100183e4
char aHiTga[8];
// GLOBAL: RANSACK 0x100183ec
char aDownTga[10];
// GLOBAL: RANSACK 0x100183f8
char aScrollDown[12];
// GLOBAL: RANSACK 0x10018404
char aCommon_5[7];
// GLOBAL: RANSACK 0x1001840c
char aNorTga_0[9];
// GLOBAL: RANSACK 0x10018418
char aHiTga_0[8];
// GLOBAL: RANSACK 0x10018420
char aDownTga_0[10];
// GLOBAL: RANSACK 0x1001842c
char aScrollPolzunD[16];
// GLOBAL: RANSACK 0x1001843c
char aCommon_6[7];
// GLOBAL: RANSACK 0x10018444
char aFramesSDTga[16];
// GLOBAL: RANSACK 0x10018454
char aFramesDecorSDT[22];
// GLOBAL: RANSACK 0x1001846c
char aDDDD_0[12];
// GLOBAL: RANSACK 0x10018478
char aDDDDD[15];
// GLOBAL: RANSACK 0x10018488
char aLl_1[3];
// GLOBAL: RANSACK 0x1001848c
char aXo_0[4];
// GLOBAL: RANSACK 0x10018490
char asc_10018490[2];
// GLOBAL: RANSACK 0x10018494
char aD_26[3];
// GLOBAL: RANSACK 0x10018498
char aYo_0[4];
// GLOBAL: RANSACK 0x1001849c
char asc_1001849C[2];
// GLOBAL: RANSACK 0x100184a0
char aD_27[3];
// GLOBAL: RANSACK 0x100184a4
char aXl_0[4];
// GLOBAL: RANSACK 0x100184a8
char asc_100184A8[2];
// GLOBAL: RANSACK 0x100184ac
char aD_28[3];
// GLOBAL: RANSACK 0x100184b0
char aYl_0[4];
// GLOBAL: RANSACK 0x100184b4
char asc_100184B4[2];
// GLOBAL: RANSACK 0x100184b8
char aD_29[3];
// GLOBAL: RANSACK 0x100184bc
char aXr_0[4];
// GLOBAL: RANSACK 0x100184c0
char asc_100184C0[2];
// GLOBAL: RANSACK 0x100184c4
char aD_30[3];
// GLOBAL: RANSACK 0x100184c8
char aYr_0[4];
// GLOBAL: RANSACK 0x100184cc
char asc_100184CC[2];
// GLOBAL: RANSACK 0x100184d0
char aD_31[3];
// GLOBAL: RANSACK 0x100184d4
char aFont_1[7];
// GLOBAL: RANSACK 0x100184dc
char asc_100184DC[2];
// GLOBAL: RANSACK 0x100184e0
char aDD_1[6];
// GLOBAL: RANSACK 0x100184e8
char aFile_0[7];
// GLOBAL: RANSACK 0x100184f0
char asc_100184F0[2];
// GLOBAL: RANSACK 0x100184f4
char aRgb_0[6];
// GLOBAL: RANSACK 0x100184fc
char aDDD_6[9];
// GLOBAL: RANSACK 0x10018508
char aTxt_0[6];
// GLOBAL: RANSACK 0x10018510
char asc_10018510[2];
// GLOBAL: RANSACK 0x10018514
char aRun_0[6];
// GLOBAL: RANSACK 0x1001851c
char asc_1001851C[2];
// GLOBAL: RANSACK 0x10018520
char aRgbfont_0[10];
// GLOBAL: RANSACK 0x1001852c
char aDDD_7[9];
// GLOBAL: RANSACK 0x10018538
char aFont[7];
// GLOBAL: RANSACK 0x10018540
char asc_10018540[2];
// GLOBAL: RANSACK 0x10018544
char aDD[6];
// GLOBAL: RANSACK 0x1001854c
char aType[6];
// GLOBAL: RANSACK 0x10018554
char asc_10018554[2];
// GLOBAL: RANSACK 0x10018558
char aD[3];
// GLOBAL: RANSACK 0x1001855c
char aShadow[8];
// GLOBAL: RANSACK 0x10018564
char asc_10018564[2];
// GLOBAL: RANSACK 0x10018568
char aD_0[3];
// GLOBAL: RANSACK 0x1001856c
char aDx[4];
// GLOBAL: RANSACK 0x10018570
char asc_10018570[2];
// GLOBAL: RANSACK 0x10018574
char aD_1[3];
// GLOBAL: RANSACK 0x10018578
char aDy[4];
// GLOBAL: RANSACK 0x1001857c
char asc_1001857C[2];
// GLOBAL: RANSACK 0x10018580
char aD_2[3];
// GLOBAL: RANSACK 0x10018584
char aRgb[6];
// GLOBAL: RANSACK 0x1001858c
char aDDD[9];
// GLOBAL: RANSACK 0x10018598
char aRgb1[7];
// GLOBAL: RANSACK 0x100185a0
char aDDD_0[9];
// GLOBAL: RANSACK 0x100185ac
char aFont_2[7];
// GLOBAL: RANSACK 0x100185b4
char asc_100185B4[2];
// GLOBAL: RANSACK 0x100185b8
char aDD_2[6];
// GLOBAL: RANSACK 0x100185c0
char aTxt_1[6];
// GLOBAL: RANSACK 0x100185c8
char asc_100185C8[2];
// GLOBAL: RANSACK 0x100185cc
char aDx_1[4];
// GLOBAL: RANSACK 0x100185d0
char asc_100185D0[2];
// GLOBAL: RANSACK 0x100185d4
char aD_6[3];
// GLOBAL: RANSACK 0x100185d8
char aDy_1[4];
// GLOBAL: RANSACK 0x100185dc
char asc_100185DC[2];
// GLOBAL: RANSACK 0x100185e0
char aD_7[3];
// GLOBAL: RANSACK 0x100185e4
char aXo[4];
// GLOBAL: RANSACK 0x100185e8
char aYo[4];
// GLOBAL: RANSACK 0x100185ec
char aXl[4];
// GLOBAL: RANSACK 0x100185f0
char aYl[4];
// GLOBAL: RANSACK 0x100185f4
char aXr[4];
// GLOBAL: RANSACK 0x100185f8
char aYr[4];
// GLOBAL: RANSACK 0x100185fc
char aRgb_1[6];
// GLOBAL: RANSACK 0x10018604
char aDDD_8[9];
// GLOBAL: RANSACK 0x10018610
char aRgbfont_1[10];
// GLOBAL: RANSACK 0x1001861c
char aDDD_9[9];
// GLOBAL: RANSACK 0x10018628
char aD_8[3];
// GLOBAL: RANSACK 0x1001862c
char aD_9[3];
// GLOBAL: RANSACK 0x10018630
char aFont_0[7];
// GLOBAL: RANSACK 0x10018638
char asc_10018638[2];
// GLOBAL: RANSACK 0x1001863c
char aDD_0[6];
// GLOBAL: RANSACK 0x10018644
char aFile[7];
// GLOBAL: RANSACK 0x1001864c
char asc_1001864C[2];
// GLOBAL: RANSACK 0x10018650
char Format[9];
// GLOBAL: RANSACK 0x1001865c
char aType_0[6];
// GLOBAL: RANSACK 0x10018664
char asc_10018664[2];
// GLOBAL: RANSACK 0x10018668
char aD_3[3];
// GLOBAL: RANSACK 0x1001866c
char aTxt1[7];
// GLOBAL: RANSACK 0x10018674
char asc_10018674[2];
// GLOBAL: RANSACK 0x10018678
char aTxt[6];
// GLOBAL: RANSACK 0x10018680
char asc_10018680[2];
// GLOBAL: RANSACK 0x10018684
char aASa[5];
// GLOBAL: RANSACK 0x1001868c
char aS_0[3];
// GLOBAL: RANSACK 0x10018690
char aDx_0[4];
// GLOBAL: RANSACK 0x10018694
char aD_4[3];
// GLOBAL: RANSACK 0x10018698
char aDy_0[4];
// GLOBAL: RANSACK 0x1001869c
char aD_5[3];
// GLOBAL: RANSACK 0x100186a0
char aRun[6];
// GLOBAL: RANSACK 0x100186a8
char asc_100186A8[2];
// GLOBAL: RANSACK 0x100186ac
char aRgbn[7];
// GLOBAL: RANSACK 0x100186b4
char aDDD_1[9];
// GLOBAL: RANSACK 0x100186c0
char aRgba[7];
// GLOBAL: RANSACK 0x100186c8
char aDDD_2[9];
// GLOBAL: RANSACK 0x100186d4
char aRgbd[7];
// GLOBAL: RANSACK 0x100186dc
char aDDD_3[9];
// GLOBAL: RANSACK 0x100186e8
char aRgbi[7];
// GLOBAL: RANSACK 0x100186f0
char aDDD_4[9];
// GLOBAL: RANSACK 0x100186fc
char aRgbfont[10];
// GLOBAL: RANSACK 0x10018708
char aDDD_5[9];
// GLOBAL: RANSACK 0x10018714
char aS_12[3];
// GLOBAL: RANSACK 0x10018718
char aS_13[3];
// GLOBAL: RANSACK 0x1001871c
char aDDDD_1[12];
// GLOBAL: RANSACK 0x10018728
char aDDD_13[9];
// GLOBAL: RANSACK 0x10018734
char aResourceWorlds_1[26];
// GLOBAL: RANSACK 0x10018750
char String1[6];
// GLOBAL: RANSACK 0x10018758
char aD_32[3];
// GLOBAL: RANSACK 0x1001875c
char aClass_1[6];
// GLOBAL: RANSACK 0x10018764
char aD_33[3];
// GLOBAL: RANSACK 0x10018768
char aName_1[5];
// GLOBAL: RANSACK 0x10018770
char aType_3[5];
// GLOBAL: RANSACK 0x10018778
char aD_34[3];
// GLOBAL: RANSACK 0x1001877c
char aCapacity[9];
// GLOBAL: RANSACK 0x10018788
char aD_35[3];
// GLOBAL: RANSACK 0x1001878c
char aMaxcrew[8];
// GLOBAL: RANSACK 0x10018794
char aD_36[3];
// GLOBAL: RANSACK 0x10018798
char aMincrew[8];
// GLOBAL: RANSACK 0x100187a0
char aD_37[3];
// GLOBAL: RANSACK 0x100187a4
char aLength[7];
// GLOBAL: RANSACK 0x100187b0
char aSpeedrate[10];
// GLOBAL: RANSACK 0x100187c0
char aTurnrate[9];
// GLOBAL: RANSACK 0x100187cc
char aD_38[3];
// GLOBAL: RANSACK 0x100187d0
char aHitpoint[9];
// GLOBAL: RANSACK 0x100187dc
char aDD_3[6];
// GLOBAL: RANSACK 0x100187e4
char aDraft[6];
// GLOBAL: RANSACK 0x100187ec
char aD_39[3];
// GLOBAL: RANSACK 0x100187f0
char aDamagemin[10];
// GLOBAL: RANSACK 0x100187fc
char aDDD_10[9];
// GLOBAL: RANSACK 0x10018808
char aCannonback[11];
// GLOBAL: RANSACK 0x10018814
char aD_40[3];
// GLOBAL: RANSACK 0x10018818
char aCannonforward[14];
// GLOBAL: RANSACK 0x10018828
char aD_41[3];
// GLOBAL: RANSACK 0x1001882c
char aCannonstotal[13];
// GLOBAL: RANSACK 0x1001883c
char aD_42[3];
// GLOBAL: RANSACK 0x10018840
char aBuyprice[9];
// GLOBAL: RANSACK 0x1001884c
char aD_43[3];
// GLOBAL: RANSACK 0x10018850
char aSellprice[10];
// GLOBAL: RANSACK 0x1001885c
char aD_44[3];
// GLOBAL: RANSACK 0x10018860
char aWeaponType[12];
// GLOBAL: RANSACK 0x1001886c
char aDDD_11[9];
// GLOBAL: RANSACK 0x10018878
char aDeckcannons[12];
// GLOBAL: RANSACK 0x10018884
char aFilename_0[9];
// GLOBAL: RANSACK 0x10018890
char aResourceWorlds_2[28];
// GLOBAL: RANSACK 0x100188ac
char aName_2[5];
// GLOBAL: RANSACK 0x100188b4
char aFilename_1[9];
// GLOBAL: RANSACK 0x100188c0
char aD_45[3];
// GLOBAL: RANSACK 0x100188c4
char aFirerange[10];
// GLOBAL: RANSACK 0x100188d4
char aDamage[7];
// GLOBAL: RANSACK 0x100188dc
char aD_46[3];
// GLOBAL: RANSACK 0x100188e0
char aReloadtime[11];
// GLOBAL: RANSACK 0x100188ec
char aD_47[3];
// GLOBAL: RANSACK 0x100188f0
char aWeight_0[7];
// GLOBAL: RANSACK 0x100188f8
char aD_48[3];
// GLOBAL: RANSACK 0x100188fc
char aPrice_0[6];
// GLOBAL: RANSACK 0x10018904
char aDDDDD_1[15];
// GLOBAL: RANSACK 0x10018914
char aParams_0[7];
// GLOBAL: RANSACK 0x1001891c
char aFilename_2[9];
// GLOBAL: RANSACK 0x10018928
char aResourceWorlds_8[27];
// GLOBAL: RANSACK 0x10018944
char aShelltypes[11];
// GLOBAL: RANSACK 0x10018950
char aD_68[3];
// GLOBAL: RANSACK 0x10018954
char aClass_4[6];
// GLOBAL: RANSACK 0x1001895c
char aShellD[8];
// GLOBAL: RANSACK 0x10018964
char aD_69[3];
// GLOBAL: RANSACK 0x10018968
char aHull[5];
// GLOBAL: RANSACK 0x10018970
char aD_70[3];
// GLOBAL: RANSACK 0x10018974
char aRigging[8];
// GLOBAL: RANSACK 0x1001897c
char aD_71[3];
// GLOBAL: RANSACK 0x10018980
char aCrew[5];
// GLOBAL: RANSACK 0x10018988
char aD_72[3];
// GLOBAL: RANSACK 0x1001898c
char aWeight_1[7];
// GLOBAL: RANSACK 0x10018994
char aD_73[3];
// GLOBAL: RANSACK 0x10018998
char aBuy[4];
// GLOBAL: RANSACK 0x1001899c
char aD_74[3];
// GLOBAL: RANSACK 0x100189a0
char aSell[5];
// GLOBAL: RANSACK 0x100189a8
char aD_75[3];
// GLOBAL: RANSACK 0x100189ac
char aRangeadjust[12];
// GLOBAL: RANSACK 0x100189b8
char aFilename_7[9];
// GLOBAL: RANSACK 0x100189c4
char aResourceWorlds_3[28];
// GLOBAL: RANSACK 0x100189e0
char aName_3[5];
// GLOBAL: RANSACK 0x100189e8
char aFilename_3[9];
// GLOBAL: RANSACK 0x100189f4
char aText[5];
// GLOBAL: RANSACK 0x100189fc
char aMusic[6];
// GLOBAL: RANSACK 0x10018a04
char aResourceWorlds_9[25];
// GLOBAL: RANSACK 0x10018a20
char aCrewtypes[10];
// GLOBAL: RANSACK 0x10018a2c
char aD_76[3];
// GLOBAL: RANSACK 0x10018a30
char aClass_5[6];
// GLOBAL: RANSACK 0x10018a38
char aCrewD[7];
// GLOBAL: RANSACK 0x10018a40
char aD_77[3];
// GLOBAL: RANSACK 0x10018a44
char aBuy_0[4];
// GLOBAL: RANSACK 0x10018a48
char aResourceWorlds_4[28];
// GLOBAL: RANSACK 0x10018a64
char aName_4[5];
// GLOBAL: RANSACK 0x10018a6c
char aD_49[3];
// GLOBAL: RANSACK 0x10018a70
char aClass_2[6];
// GLOBAL: RANSACK 0x10018a78
char aD_50[3];
// GLOBAL: RANSACK 0x10018a7c
char aShipclass[10];
// GLOBAL: RANSACK 0x10018a88
char aD_51[3];
// GLOBAL: RANSACK 0x10018a8c
char aGradation[10];
// GLOBAL: RANSACK 0x10018a98
char aD_52[3];
// GLOBAL: RANSACK 0x10018a9c
char aMin[4];
// GLOBAL: RANSACK 0x10018aa0
char aD_58[3];
// GLOBAL: RANSACK 0x10018aa4
char aMax[4];
// GLOBAL: RANSACK 0x10018aa8
char aD_59[3];
// GLOBAL: RANSACK 0x10018aac
char aSalary[7];
// GLOBAL: RANSACK 0x10018ab4
char aText_0[5];
// GLOBAL: RANSACK 0x10018abc
char aNoExitsText[14];
// GLOBAL: RANSACK 0x10018acc
char aS_7[3];
// GLOBAL: RANSACK 0x10018ad0
char aFilename_4[9];
// GLOBAL: RANSACK 0x10018adc
char a0[2];
// GLOBAL: RANSACK 0x10018ae0
char aResourceWorlds_5[26];
// GLOBAL: RANSACK 0x10018afc
char aName_5[5];
// GLOBAL: RANSACK 0x10018b04
char aFilename_5[9];
// GLOBAL: RANSACK 0x10018b10
char aS_8[3];
// GLOBAL: RANSACK 0x10018b14
char aDescription[12];
// GLOBAL: RANSACK 0x10018b20
char aS_9[3];
// GLOBAL: RANSACK 0x10018b24
char aResourceWorlds_6[27];
// GLOBAL: RANSACK 0x10018b40
char aName_6[5];
// GLOBAL: RANSACK 0x10018b48
char aS_10[3];
// GLOBAL: RANSACK 0x10018b4c
char aFilename_6[9];
// GLOBAL: RANSACK 0x10018b58
char aD_53[3];
// GLOBAL: RANSACK 0x10018b5c
char aUpgradePerPoin[18];
// GLOBAL: RANSACK 0x10018b70
char aD_54[3];
// GLOBAL: RANSACK 0x10018b74
char aMinValue[10];
// GLOBAL: RANSACK 0x10018b80
char aD_55[3];
// GLOBAL: RANSACK 0x10018b84
char aMaxValue[10];
// GLOBAL: RANSACK 0x10018b90
char aS_11[3];
// GLOBAL: RANSACK 0x10018b94
char aText_1[5];
// GLOBAL: RANSACK 0x10018b9c
char aResourceWorlds_7[30];
// GLOBAL: RANSACK 0x10018bbc
char aName_7[5];
// GLOBAL: RANSACK 0x10018bc4
char aClass_3[6];
// GLOBAL: RANSACK 0x10018bcc
char aD_56[3];
// GLOBAL: RANSACK 0x10018bd0
char aMapCell[9];
// GLOBAL: RANSACK 0x10018bdc
char aDDD_12[9];
// GLOBAL: RANSACK 0x10018be8
char aType_4[5];
// GLOBAL: RANSACK 0x10018bf0
char aTradeName[11];
// GLOBAL: RANSACK 0x10018bfc
char aTown[5];
// GLOBAL: RANSACK 0x10018c04
char aD_57[3];
// GLOBAL: RANSACK 0x10018c08
char aNation[7];
// GLOBAL: RANSACK 0x10018c10
char aErrorCheckShip[24];
// GLOBAL: RANSACK 0x10018c28
char aErrorCheckCann[26];
// GLOBAL: RANSACK 0x10018c44
char aErrorCheckNati[26];
// GLOBAL: RANSACK 0x10018c60
char aErrorCheckOffi[27];
// GLOBAL: RANSACK 0x10018c7c
char aErrorCheckItem[24];
// GLOBAL: RANSACK 0x10018c94
char aErrorCheckSkil[25];
// GLOBAL: RANSACK 0x10018cb0
char aErrorCheckIsla[28];
// GLOBAL: RANSACK 0x10018cd0
char aBackground_0[11];
// GLOBAL: RANSACK 0x10018cdc
char aShipexchange[13];
// GLOBAL: RANSACK 0x10018cec
char aEdithelp[9];
// GLOBAL: RANSACK 0x10018cf8
char aCommon[7];
// GLOBAL: RANSACK 0x10018d00
char aLbExit[8];
// GLOBAL: RANSACK 0x10018d08
char aTransfer[9];
// GLOBAL: RANSACK 0x10018d14
char aLbGoods[9];
// GLOBAL: RANSACK 0x10018d20
char aTransfer_0[9];
// GLOBAL: RANSACK 0x10018d2c
char aLbChangeship[14];
// GLOBAL: RANSACK 0x10018d3c
char aShipexchange_0[13];
// GLOBAL: RANSACK 0x10018d4c
char aTitle0[7];
// GLOBAL: RANSACK 0x10018d54
char aShipexchange_1[13];
// GLOBAL: RANSACK 0x10018d64
char aVignetteMain[14];
// GLOBAL: RANSACK 0x10018d74
char aCommon_0[7];
// GLOBAL: RANSACK 0x10018d7c
char aVignette0[10];
// GLOBAL: RANSACK 0x10018d88
char aShipexchange_2[13];
// GLOBAL: RANSACK 0x10018d98
char aVignette1[10];
// GLOBAL: RANSACK 0x10018da4
char aShipexchange_3[13];
// GLOBAL: RANSACK 0x10018db4
char aVignetteDesc[14];
// GLOBAL: RANSACK 0x10018dc4
char aCommon_1[7];
// GLOBAL: RANSACK 0x10018dcc
char aTitleD[8];
// GLOBAL: RANSACK 0x10018dd4
char aShipexchange_4[13];
// GLOBAL: RANSACK 0x10018de4
char aLbCurrentship[15];
// GLOBAL: RANSACK 0x10018df4
char aShipexchange_5[13];
// GLOBAL: RANSACK 0x10018e04
char aLbTargetship[14];
// GLOBAL: RANSACK 0x10018e14
char aShipexchange_6[13];
// GLOBAL: RANSACK 0x10018e24
char aLbTakeprize[13];
// GLOBAL: RANSACK 0x10018e34
char aShipexchange_7[13];
// GLOBAL: RANSACK 0x10018e44
char aLbDescup[10];
// GLOBAL: RANSACK 0x10018e50
char aShipexchange_8[13];
// GLOBAL: RANSACK 0x10018e60
char aLbDescdown[12];
// GLOBAL: RANSACK 0x10018e6c
char aShipexchange_9[13];
// GLOBAL: RANSACK 0x10018e7c
char aEditcenterstyp[16];
// GLOBAL: RANSACK 0x10018e8c
char aShipexchange_10[13];
// GLOBAL: RANSACK 0x10018e9c
char aEditcentersnam[16];
// GLOBAL: RANSACK 0x10018eac
char aShipexchange_11[13];
// GLOBAL: RANSACK 0x10018ebc
char aRamka[6];
// GLOBAL: RANSACK 0x10018ec4
char aShipexchange_12[13];
// GLOBAL: RANSACK 0x10018ed4
char aEditchar[9];
// GLOBAL: RANSACK 0x10018ee0
char aShipexchange_13[13];
// GLOBAL: RANSACK 0x10018ef0
char aEditdesc[9];
// GLOBAL: RANSACK 0x10018efc
char aShipexchange_14[13];
// GLOBAL: RANSACK 0x10018f0c
char aSShipD[9];
// GLOBAL: RANSACK 0x10018f18
char aShipexchange_15[13];
// GLOBAL: RANSACK 0x10018f28
char aSRect[7];
// GLOBAL: RANSACK 0x10018f30
char aShipexchange_16[13];
// GLOBAL: RANSACK 0x10018f40
char aSType[7];
// GLOBAL: RANSACK 0x10018f48
char aShipexchange_17[13];
// GLOBAL: RANSACK 0x10018f58
char aSClass[8];
// GLOBAL: RANSACK 0x10018f60
char aShipexchange_18[13];
// GLOBAL: RANSACK 0x10018f70
char aSHitpoints[12];
// GLOBAL: RANSACK 0x10018f7c
char aShipexchange_19[13];
// GLOBAL: RANSACK 0x10018f8c
char aSSpeedrate[12];
// GLOBAL: RANSACK 0x10018f98
char aShipexchange_20[13];
// GLOBAL: RANSACK 0x10018fa8
char aSTurnrate[11];
// GLOBAL: RANSACK 0x10018fb4
char aShipexchange_21[13];
// GLOBAL: RANSACK 0x10018fc4
char aSMaxcrew[10];
// GLOBAL: RANSACK 0x10018fd0
char aShipexchange_22[13];
// GLOBAL: RANSACK 0x10018fe0
char aSMincrew[10];
// GLOBAL: RANSACK 0x10018fec
char aShipexchange_23[13];
// GLOBAL: RANSACK 0x10018ffc
char aSCapacity[11];
// GLOBAL: RANSACK 0x10019008
char aShipexchange_24[13];
// GLOBAL: RANSACK 0x10019018
char aSGunports[11];
// GLOBAL: RANSACK 0x10019024
char aShipexchange_25[13];
// GLOBAL: RANSACK 0x10019034
char aSWeight[9];
// GLOBAL: RANSACK 0x10019040
char aShipexchange_26[13];
// GLOBAL: RANSACK 0x10019050
char aSHull[7];
// GLOBAL: RANSACK 0x10019058
char aShipexchange_27[13];
// GLOBAL: RANSACK 0x10019068
char aSRig[6];
// GLOBAL: RANSACK 0x10019070
char aShipexchange_28[13];
// GLOBAL: RANSACK 0x10019080
char aSShiptypename[15];
// GLOBAL: RANSACK 0x10019090
char aShipexchange_29[13];
// GLOBAL: RANSACK 0x100190a0
char aTGold[7];
// GLOBAL: RANSACK 0x100190a8
char aShipexchange_30[13];
// GLOBAL: RANSACK 0x100190b8
char aResourceTextsS[37];
// GLOBAL: RANSACK 0x100190e0
char aResourceTextsS_0[37];
// GLOBAL: RANSACK 0x10019108
char aEdithullpercen[16];
// GLOBAL: RANSACK 0x10019118
char aShipexchange_31[13];
// GLOBAL: RANSACK 0x10019128
char aEditrigpercent[15];
// GLOBAL: RANSACK 0x10019138
char aShipexchange_32[13];
// GLOBAL: RANSACK 0x10019148
char aEdithullhp[11];
// GLOBAL: RANSACK 0x10019154
char aShipexchange_33[13];
// GLOBAL: RANSACK 0x10019164
char aEditrighp[10];
// GLOBAL: RANSACK 0x10019170
char aShipexchange_34[13];
// GLOBAL: RANSACK 0x10019180
char aEdithullrepair[15];
// GLOBAL: RANSACK 0x10019190
char aShipexchange_35[13];
// GLOBAL: RANSACK 0x100191a0
char aEditrigrepair[14];
// GLOBAL: RANSACK 0x100191b0
char aShipexchange_36[13];
// GLOBAL: RANSACK 0x100191c0
char aEdithullupgrad[16];
// GLOBAL: RANSACK 0x100191d0
char aShipexchange_37[13];
// GLOBAL: RANSACK 0x100191e0
char aEdithullpercen_0[17];
// GLOBAL: RANSACK 0x100191f4
char aShipexchange_38[13];
// GLOBAL: RANSACK 0x10019204
char aEditrigpercent_0[16];
// GLOBAL: RANSACK 0x10019214
char aShipexchange_39[13];
// GLOBAL: RANSACK 0x10019224
char aEdithullhp1[12];
// GLOBAL: RANSACK 0x10019230
char aShipexchange_40[13];
// GLOBAL: RANSACK 0x10019240
char aEditrighp1[11];
// GLOBAL: RANSACK 0x1001924c
char aShipexchange_41[13];
// GLOBAL: RANSACK 0x1001925c
char aEdithullrepair_0[16];
// GLOBAL: RANSACK 0x1001926c
char aShipexchange_42[13];
// GLOBAL: RANSACK 0x1001927c
char aEditrigrepair1[15];
// GLOBAL: RANSACK 0x1001928c
char aShipexchange_43[13];
// GLOBAL: RANSACK 0x1001929c
char aEdithullupgrad_0[17];
// GLOBAL: RANSACK 0x100192b0
char aShipexchange_44[13];
// GLOBAL: RANSACK 0x100192c0
char aRansackchangeb[24];
// GLOBAL: RANSACK 0x100192d8
char aRanshipBuybutc[22];
// GLOBAL: RANSACK 0x100192f0
char aRansackGetship[25];
// GLOBAL: RANSACK 0x1001930c
char aRanshipPrizebu[23];
// GLOBAL: RANSACK 0x10019324
char aShipspriteRect[16];
// GLOBAL: RANSACK 0x10019334
char aShipexchange_45[13];
// GLOBAL: RANSACK 0x10019344
char aGoodsShipsSLgT[22];
// GLOBAL: RANSACK 0x1001935c
char aS_14[3];
// GLOBAL: RANSACK 0x10019360
char aD_60[3];
// GLOBAL: RANSACK 0x10019364
char aD_61[3];
// GLOBAL: RANSACK 0x10019368
char a1f[5];
// GLOBAL: RANSACK 0x10019370
char a1f_0[5];
// GLOBAL: RANSACK 0x10019378
char aD_62[3];
// GLOBAL: RANSACK 0x1001937c
char aD_63[3];
// GLOBAL: RANSACK 0x10019380
char aD_64[3];
// GLOBAL: RANSACK 0x10019384
char aD_65[3];
// GLOBAL: RANSACK 0x10019388
char aS_15[3];
// GLOBAL: RANSACK 0x1001938c
char aRanshiphp[12];
// GLOBAL: RANSACK 0x10019398
char a0f[7];
// GLOBAL: RANSACK 0x100193a0
char a0f_0[7];
// GLOBAL: RANSACK 0x100193a8
char aDDS[11];
// GLOBAL: RANSACK 0x100193b4
char aDDS_0[11];
// GLOBAL: RANSACK 0x100193c0
char aSHullrepair0[14];
// GLOBAL: RANSACK 0x100193d0
char aShipexchange_46[13];
// GLOBAL: RANSACK 0x100193e0
char aSHullrepair1[14];
// GLOBAL: RANSACK 0x100193f0
char aShipexchange_47[13];
// GLOBAL: RANSACK 0x10019400
char aSRigrepair0[13];
// GLOBAL: RANSACK 0x10019410
char aShipexchange_48[13];
// GLOBAL: RANSACK 0x10019420
char aSRigrepair1[13];
// GLOBAL: RANSACK 0x10019430
char aShipexchange_49[13];
// GLOBAL: RANSACK 0x10019440
char asc_10019440[2];
// GLOBAL: RANSACK 0x10019444
char aNavigator[10];
// GLOBAL: RANSACK 0x10019450
char aS_1[2];
// GLOBAL: RANSACK 0x10019454
char aLl[3];
// GLOBAL: RANSACK 0x10019458
char aCameraFollow[14];
// GLOBAL: RANSACK 0x10019468
char aLl_0[3];
// GLOBAL: RANSACK 0x1001946c
char aCameraFollow_0[14];
// GLOBAL: RANSACK 0x1001947c
char aSquadControl_0[14];
// GLOBAL: RANSACK 0x1001948c
char aSquadControl[14];
// GLOBAL: RANSACK 0x1001949c
char aAbcd_1[5];
// GLOBAL: RANSACK 0x100194a4
char aS_2[3];
// GLOBAL: RANSACK 0x100194a8
char aBackground_1[11];
// GLOBAL: RANSACK 0x100194b4
char aTransfer_1[9];
// GLOBAL: RANSACK 0x100194c0
char aTitle0_0[7];
// GLOBAL: RANSACK 0x100194c8
char aTransfer_2[9];
// GLOBAL: RANSACK 0x100194d4
char aTitleD_0[8];
// GLOBAL: RANSACK 0x100194dc
char aTransfer_3[9];
// GLOBAL: RANSACK 0x100194e8
char aLbWonboard[12];
// GLOBAL: RANSACK 0x100194f4
char aTransfer_4[9];
// GLOBAL: RANSACK 0x10019500
char aLbWallowed[12];
// GLOBAL: RANSACK 0x1001950c
char aTransfer_5[9];
// GLOBAL: RANSACK 0x10019518
char aLbExit_0[8];
// GLOBAL: RANSACK 0x10019520
char aTransfer_6[9];
// GLOBAL: RANSACK 0x1001952c
char aLbLeft[8];
// GLOBAL: RANSACK 0x10019534
char aTransfer_7[9];
// GLOBAL: RANSACK 0x10019540
char aLbRight[9];
// GLOBAL: RANSACK 0x1001954c
char aTransfer_8[9];
// GLOBAL: RANSACK 0x10019558
char aLbShips[9];
// GLOBAL: RANSACK 0x10019564
char aTransfer_9[9];
// GLOBAL: RANSACK 0x10019570
char aLbLoadall[11];
// GLOBAL: RANSACK 0x1001957c
char aTransfer_10[9];
// GLOBAL: RANSACK 0x10019588
char aLbTovarup[11];
// GLOBAL: RANSACK 0x10019594
char aTransfer_11[9];
// GLOBAL: RANSACK 0x100195a0
char aLbTovardown[13];
// GLOBAL: RANSACK 0x100195b0
char aTransfer_12[9];
// GLOBAL: RANSACK 0x100195bc
char aLbTovarup1[12];
// GLOBAL: RANSACK 0x100195c8
char aTransfer_13[9];
// GLOBAL: RANSACK 0x100195d4
char aLbTovardown1[14];
// GLOBAL: RANSACK 0x100195e4
char aTransfer_14[9];
// GLOBAL: RANSACK 0x100195f0
char aEditdesc_0[9];
// GLOBAL: RANSACK 0x100195fc
char aTransfer_15[9];
// GLOBAL: RANSACK 0x10019608
char aEditchars[10];
// GLOBAL: RANSACK 0x10019614
char aTransfer_16[9];
// GLOBAL: RANSACK 0x10019620
char aEditourmoney[13];
// GLOBAL: RANSACK 0x10019630
char aTransfer_17[9];
// GLOBAL: RANSACK 0x1001963c
char aEditourweight[14];
// GLOBAL: RANSACK 0x1001964c
char aTransfer_18[9];
// GLOBAL: RANSACK 0x10019658
char aEditourcapacit[16];
// GLOBAL: RANSACK 0x10019668
char aTransfer_19[9];
// GLOBAL: RANSACK 0x10019674
char aEditenemyweigh[16];
// GLOBAL: RANSACK 0x10019684
char aTransfer_20[9];
// GLOBAL: RANSACK 0x10019690
char aEditenemycapac[18];
// GLOBAL: RANSACK 0x100196a4
char aTransfer_21[9];
// GLOBAL: RANSACK 0x100196b0
char aRamka_0[6];
// GLOBAL: RANSACK 0x100196b8
char aTransfer_22[9];
// GLOBAL: RANSACK 0x100196c4
char aRamkaTavern[13];
// GLOBAL: RANSACK 0x100196d4
char aTransfer_23[9];
// GLOBAL: RANSACK 0x100196e0
char aRamkaShip[11];
// GLOBAL: RANSACK 0x100196ec
char aTransfer_24[9];
// GLOBAL: RANSACK 0x100196f8
char aRectTovar[11];
// GLOBAL: RANSACK 0x10019704
char aTransfer_25[9];
// GLOBAL: RANSACK 0x10019710
char aEditshiptovars[15];
// GLOBAL: RANSACK 0x10019720
char aTransfer_26[9];
// GLOBAL: RANSACK 0x1001972c
char aEditshoptovars[15];
// GLOBAL: RANSACK 0x1001973c
char aTransfer_27[9];
// GLOBAL: RANSACK 0x10019748
char aD_10[3];
// GLOBAL: RANSACK 0x1001974c
char aPShiptovarname[16];
// GLOBAL: RANSACK 0x1001975c
char aTransfer_28[9];
// GLOBAL: RANSACK 0x10019768
char aD_11[3];
// GLOBAL: RANSACK 0x1001976c
char aPShiptovarname_0[17];
// GLOBAL: RANSACK 0x10019780
char aTransfer_29[9];
// GLOBAL: RANSACK 0x1001978c
char aD_12[3];
// GLOBAL: RANSACK 0x10019790
char aPShipprice[12];
// GLOBAL: RANSACK 0x1001979c
char aTransfer_30[9];
// GLOBAL: RANSACK 0x100197a8
char aD_13[3];
// GLOBAL: RANSACK 0x100197ac
char aPShiponboard[14];
// GLOBAL: RANSACK 0x100197bc
char aTransfer_31[9];
// GLOBAL: RANSACK 0x100197c8
char aD_14[3];
// GLOBAL: RANSACK 0x100197cc
char aPShopstore[12];
// GLOBAL: RANSACK 0x100197d8
char aTransfer_32[9];
// GLOBAL: RANSACK 0x100197e4
char aD_15[3];
// GLOBAL: RANSACK 0x100197e8
char aPShopbuyprice[15];
// GLOBAL: RANSACK 0x100197f8
char aTransfer_33[9];
// GLOBAL: RANSACK 0x10019804
char aD_16[3];
// GLOBAL: RANSACK 0x10019808
char aPShopbalance[14];
// GLOBAL: RANSACK 0x10019818
char aTransfer_34[9];
// GLOBAL: RANSACK 0x10019824
char aRansackmoneyfo[20];
// GLOBAL: RANSACK 0x10019838
char aRansackitemfou[19];
// GLOBAL: RANSACK 0x1001984c
char aRansackmoreite[23];
// GLOBAL: RANSACK 0x10019864
char FileName[26];
// GLOBAL: RANSACK 0x10019880
char aResourceWorlds_0[30];
// GLOBAL: RANSACK 0x100198a0
char aName[5];
// GLOBAL: RANSACK 0x100198a8
char aType_1[5];
// GLOBAL: RANSACK 0x100198b0
char aName_0[5];
// GLOBAL: RANSACK 0x100198b8
char aFilename[9];
// GLOBAL: RANSACK 0x100198c4
char aResourceTextsS_1[37];
// GLOBAL: RANSACK 0x100198ec
char aGoodsGoodsS64T[21];
// GLOBAL: RANSACK 0x10019904
char aD_17[3];
// GLOBAL: RANSACK 0x10019908
char aClass[6];
// GLOBAL: RANSACK 0x10019910
char aResourceTextsS_2[37];
// GLOBAL: RANSACK 0x10019938
char aD_18[3];
// GLOBAL: RANSACK 0x1001993c
char aPrice[6];
// GLOBAL: RANSACK 0x10019944
char aD_19[3];
// GLOBAL: RANSACK 0x10019948
char aType_2[5];
// GLOBAL: RANSACK 0x10019950
char aDDDDD_0[15];
// GLOBAL: RANSACK 0x10019960
char aParams[7];
// GLOBAL: RANSACK 0x10019968
char aD_20[3];
// GLOBAL: RANSACK 0x1001996c
char aWeight[7];
// GLOBAL: RANSACK 0x10019974
char aScrollTovar[13];
// GLOBAL: RANSACK 0x10019984
char aTransfer_35[9];
// GLOBAL: RANSACK 0x10019990
char aEditshipname[13];
// GLOBAL: RANSACK 0x100199a0
char aTransfer_36[9];
// GLOBAL: RANSACK 0x100199ac
char aEditshopname[13];
// GLOBAL: RANSACK 0x100199bc
char aTransfer_37[9];
// GLOBAL: RANSACK 0x100199c8
char aEditshipsname[14];
// GLOBAL: RANSACK 0x100199d8
char aTransfer_38[9];
// GLOBAL: RANSACK 0x100199e4
char aEditshopsname[14];
// GLOBAL: RANSACK 0x100199f4
char aTransfer_39[9];
// GLOBAL: RANSACK 0x10019a00
char aRect0[7];
// GLOBAL: RANSACK 0x10019a08
char aTransfer_40[9];
// GLOBAL: RANSACK 0x10019a14
char aRect1[7];
// GLOBAL: RANSACK 0x10019a1c
char aTransfer_41[9];
// GLOBAL: RANSACK 0x10019a28
char aTD[5];
// GLOBAL: RANSACK 0x10019a30
char aTransfer_42[9];
// GLOBAL: RANSACK 0x10019a3c
char aResourceTextsS_4[37];
// GLOBAL: RANSACK 0x10019a64
char aResourceTextsS_5[37];
// GLOBAL: RANSACK 0x10019a94
char aWicked_0[7];
// GLOBAL: RANSACK 0x10019a9c
char aD_66[3];
// GLOBAL: RANSACK 0x10019aa0
char aD_67[3];
// GLOBAL: RANSACK 0x10019aa4
char a012345[7];
// GLOBAL: RANSACK 0x10019aac
char aD_21[3];
// GLOBAL: RANSACK 0x10019ab0
char aD_22[3];
// GLOBAL: RANSACK 0x10019ab4
char aWicked[7];
// GLOBAL: RANSACK 0x10019abc
char aD_23[3];
// GLOBAL: RANSACK 0x10019ac0
char aD_24[3];
// GLOBAL: RANSACK 0x10019ac4
char aAbcd_2[5];
// GLOBAL: RANSACK 0x10019acc
char aS_4[3];
// GLOBAL: RANSACK 0x10019ad0
char aAbcd_3[5];
// GLOBAL: RANSACK 0x10019ad8
char aS_5[3];
// GLOBAL: RANSACK 0x10019adc
char aAbcd_4[5];
// GLOBAL: RANSACK 0x10019ae4
char aS_6[3];
// GLOBAL: RANSACK 0x10019ae8
char aClick[6];
// GLOBAL: RANSACK 0x10019af0
char aAbcd_0[5];
// GLOBAL: RANSACK 0x10019af8
char asc_10019AF8[17];
// GLOBAL: RANSACK 0x10019b0c
char aD_25[3];
// GLOBAL: RANSACK 0x10019b14
char aResourceTextsS_3[36];
// GLOBAL: RANSACK 0x10019b38
char asc_10019B38[2];
// GLOBAL: RANSACK 0x10019b40
char AppName[5];
// GLOBAL: RANSACK 0x10019b48
char asc_10019B48[2];
// GLOBAL: RANSACK 0x10019b4c
char aS_16[5];
// GLOBAL: RANSACK 0x10019b54
char aS_3[5];
// GLOBAL: RANSACK 0x10019b5c
char asc_10019B5C[2];
// GLOBAL: RANSACK 0x10019b84
char aDDDD[12];
// GLOBAL: RANSACK 0x10019b90
char aDDDDS[15];
// GLOBAL: RANSACK 0x10019ba0
char aDD_4[6];
// GLOBAL: RANSACK 0x10019ba8
char aD_78[3];
// GLOBAL: RANSACK 0x10019bac
char aErrorNewfontAp[39];
// GLOBAL: RANSACK 0x10019bd4
char aResourceIni[14];
// GLOBAL: RANSACK 0x10019be4
char aFontsIni[10];
// GLOBAL: RANSACK 0x10019bf0
char aFDDS[12];
// GLOBAL: RANSACK 0x10019bfc
char String2[8];
// GLOBAL: RANSACK 0x10019c34
char aR[2];
// GLOBAL: RANSACK 0x10019c3c
char aSS[5];
// GLOBAL: RANSACK 0x10019c44
char aSS_0[5];
// GLOBAL: RANSACK 0x10019c4c
char Mode[3];
// GLOBAL: RANSACK 0x10019c50
char aWB[4];

// Module functions and vtables.

// FUNCTION: RANSACK 0x10001000 SYMBOL
// ??0RansackIdf@@QAE@XZ

// FUNCTION: RANSACK 0x10001050 SYMBOL
// ??_ERansackIdf@@UAEPAXI@Z

// FUNCTION: RANSACK 0x100010d0 SYMBOL
// ??1RansackIdf@@UAE@XZ

// FUNCTION: RANSACK 0x10001140 SYMBOL
// ?Open@RansackIdf@@UAEHPBD@Z

// FUNCTION: RANSACK 0x10001210 SYMBOL
// ?Close@RansackIdf@@QAEXXZ

// FUNCTION: RANSACK 0x10001270 SYMBOL
// ?LoadIndex@RansackIdf@@QAEHXZ

// FUNCTION: RANSACK 0x10001340 SYMBOL
// ?LoadRecord@RansackIdf@@QAEHH@Z

// FUNCTION: RANSACK 0x10001520 SYMBOL
// ?FindRecord@RansackIdf@@QAEHPBD0@Z

// FUNCTION: RANSACK 0x100015a0 SYMBOL
// ?GetField@RansackIdf@@QAEPBDHPBD@Z

// FUNCTION: RANSACK 0x10001610 SYMBOL
// ??0RansackWindow@@QAE@XZ

// FUNCTION: RANSACK 0x10001660 SYMBOL
// ?AlwaysOne@RansackWindowBase@@UAEHXZ

// FUNCTION: RANSACK 0x10001670 SYMBOL
// ?NoopArg@RansackWindowBase@@UAEXH@Z

// FUNCTION: RANSACK 0x10001680 SYMBOL
// ?GetCallback@RansackControl@@UAEXXZ

// FUNCTION: RANSACK 0x10001690 SYMBOL
// ??1RansackWindow@@QAE@XZ

// FUNCTION: RANSACK 0x100016d0 SYMBOL
// ?Create@RansackWindow@@UAEHXZ

// FUNCTION: RANSACK 0x100018c0 SYMBOL
// ?Show@RansackWindow@@UAEHXZ

// FUNCTION: RANSACK 0x10001920 SYMBOL
// ?Activate@RansackWindow@@UAEHXZ

// FUNCTION: RANSACK 0x10001930 SYMBOL
// ?Update@RansackWindow@@UAEHXZ

// FUNCTION: RANSACK 0x100019c0 SYMBOL
// ?MouseMove@RansackWindow@@UAEHH@Z

// FUNCTION: RANSACK 0x10001a00 SYMBOL
// ?OnNotify@RansackWindow@@UAEHPAX@Z

// FUNCTION: RANSACK 0x10001a10 SYMBOL
// ?Input@RansackWindow@@UAEHHHH@Z

// FUNCTION: RANSACK 0x10001be0 SYMBOL
// ?OpenDialog@RansackWindow@@QAEHHPADHHH@Z

// FUNCTION: RANSACK 0x10001ef0 SYMBOL
// ?RansackWindowButtonNotify@@YIHPAVRansackButton@@PAVRansackWindow@@@Z

// FUNCTION: RANSACK 0x10002010 SYMBOL
// ?RansackWindowEditNotify@@YIHPAVRansackTextPanel@@PAVRansackWindow@@@Z

// FUNCTION: RANSACK 0x10002160 SYMBOL
// ?Init@Entity@@UAEKPAX@Z

// FUNCTION: RANSACK 0x10002170 SYMBOL
// ?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z

// FUNCTION: RANSACK 0x10002180 SYMBOL
// ?CreateState@Entity@@UAEKKK@Z

// FUNCTION: RANSACK 0x10002190 SYMBOL
// ?f5@Entity@@UAEKKKK@Z

// FUNCTION: RANSACK 0x100021a0 SYMBOL
// ??_GEntity@@UAEPAXI@Z

// FUNCTION: RANSACK 0x100021c0 SYMBOL
// ?RansackFleetAddShip@@YIHPAX0@Z

// FUNCTION: RANSACK 0x10002280 SYMBOL
// ?RansackFleetRemoveSlot@@YIHPAX0@Z

// FUNCTION: RANSACK 0x100022d0 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z

// FUNCTION: RANSACK 0x100022f0 SYMBOL
// ??_GRansackEntity@@UAEPAXI@Z

// FUNCTION: RANSACK 0x10002310
// $E4

// FUNCTION: RANSACK 0x10002330
// $E2

// FUNCTION: RANSACK 0x10002340 SYMBOL
// ??1RansackEntity@@UAE@XZ

// FUNCTION: RANSACK 0x10002410 SYMBOL
// ?Init@RansackEntity@@UAEKPAX@Z

// FUNCTION: RANSACK 0x10002980 SYMBOL
// ?RansackSyncLayoutRect@@YIHPBD0H@Z

// FUNCTION: RANSACK 0x10002a20 SYMBOL
// ?RansackFillRect@@YIXHHHHHHPAUtagRECT@@@Z

// FUNCTION: RANSACK 0x10002a80 SYMBOL
// ?RansackLoadLayoutRect@@YIHPBD0HHHHPAUtagRECT@@@Z

// FUNCTION: RANSACK 0x10002b70 SYMBOL
// ?RansackSwitchScreen@@YIHH@Z

// FUNCTION: RANSACK 0x10002ba0 SYMBOL
// ?Realize@RansackEntity@@UAEKK@Z

// FUNCTION: RANSACK 0x10002dd0 SYMBOL
// ?f4@RansackEntity@@UAEKKK@Z

// FUNCTION: RANSACK 0x10002e50 SYMBOL
// ?ProcessMessage@RansackEntity@@UAEKPAUMESSAGE@@@Z

// FUNCTION: RANSACK 0x10002f80 SYMBOL
// ?f5@RansackEntity@@UAEKKKK@Z

// FUNCTION: RANSACK 0x10002fb0 SYMBOL
// ?RansackLayoutPositions@@YIHPBDPAUtagRECT@@PAH2@Z

// FUNCTION: RANSACK 0x100031e0 SYMBOL
// ?RansackParseFormat@@YIHPBD0HPAX@Z

// FUNCTION: RANSACK 0x100035f0 SYMBOL
// ?RansackCreateText@@YIHPBD0HHHHPAVRansack2D@@@Z

// FUNCTION: RANSACK 0x10003970 SYMBOL
// ?RansackParseFormatEx@@YIHPBD0HPAXHHHH@Z

// FUNCTION: RANSACK 0x10003e40 SYMBOL
// ?RansackCreateButton@@YIHPBD0HHHHHHPAXPAVRansack2D@@@Z

// FUNCTION: RANSACK 0x10004610 SYMBOL
// ?RansackDrawTextBlock@@YIHPAVRansackTextPanel@@PAVRansackWindow@@@Z

// FUNCTION: RANSACK 0x100049e0 SYMBOL
// ?RansackCreateTextBox@@YIHPBD0PAXPAVRansack2D@@H1HH@Z

// FUNCTION: RANSACK 0x10004c80 SYMBOL
// ?RansackFindShipIndex@@YAHPBX@Z

// FUNCTION: RANSACK 0x10004ce0 SYMBOL
// ??0RansackWorld@@QAE@XZ

// FUNCTION: RANSACK 0x10004d20 SYMBOL
// ??1RansackWorld@@QAE@XZ

// FUNCTION: RANSACK 0x10004d30 SYMBOL
// ?LoadShips@RansackWorld@@QAEHXZ

// FUNCTION: RANSACK 0x10005490 SYMBOL
// ?LoadCannons@RansackWorld@@QAEHXZ

// FUNCTION: RANSACK 0x100057f0 SYMBOL
// ?LoadNations@RansackWorld@@QAEHXZ

// FUNCTION: RANSACK 0x10005970 SYMBOL
// ?LoadOfficers@RansackWorld@@QAEHXZ

// FUNCTION: RANSACK 0x10005cf0 SYMBOL
// ?LoadItems@RansackWorld@@QAEHXZ

// FUNCTION: RANSACK 0x10005e60 SYMBOL
// ?FindShip@RansackWorld@@QAEHPBD@Z

// FUNCTION: RANSACK 0x10005ec0 SYMBOL
// ?LoadSkills@RansackWorld@@QAEHXZ

// FUNCTION: RANSACK 0x10006100 SYMBOL
// ?LoadIslands@RansackWorld@@QAEHXZ

// FUNCTION: RANSACK 0x10006430 SYMBOL
// ?CheckAll@RansackWorld@@QAEXXZ

// FUNCTION: RANSACK 0x100064c0 SYMBOL
// ??0RansackShipExchange@@QAE@XZ

// FUNCTION: RANSACK 0x10006500 SYMBOL
// ??1RansackShipExchange@@QAE@XZ

// FUNCTION: RANSACK 0x10006530 SYMBOL
// ?Create@RansackShipExchange@@UAEHXZ

// FUNCTION: RANSACK 0x10006ef0 SYMBOL
// ?UpdateShipDisplay@RansackShipExchange@@QAEXPAX@Z

// FUNCTION: RANSACK 0x10006fd0 SYMBOL
// ?Activate@RansackShipExchange@@UAEHXZ

// FUNCTION: RANSACK 0x10006fe0 SYMBOL
// ?Show@RansackShipExchange@@UAEHXZ

// FUNCTION: RANSACK 0x10007100 SYMBOL
// ?UpdateShipInfo@RansackShipExchange@@QAEHPAXH@Z

// FUNCTION: RANSACK 0x10007640 SYMBOL
// ?Update@RansackShipExchange@@UAEHXZ

// FUNCTION: RANSACK 0x100076d0 SYMBOL
// ?MouseMove@RansackShipExchange@@UAEHH@Z

// FUNCTION: RANSACK 0x10007760 SYMBOL
// ?OnNotify@RansackShipExchange@@UAEHPAX@Z

// FUNCTION: RANSACK 0x100077a0 SYMBOL
// ?Input@RansackShipExchange@@UAEHHHH@Z

// FUNCTION: RANSACK 0x10007800 SYMBOL
// ?SwapShips@RansackShipExchange@@QAEHXZ

// FUNCTION: RANSACK 0x10007bc0 SYMBOL
// ?RansackShipExchangeButtonNotify@@YIHPAVRansackButton@@PAVRansackShipExchange@@@Z

// FUNCTION: RANSACK 0x10007f60 SYMBOL
// ?RansackShipExchangeEditNotify@@YIHPAVRansackTextPanel@@PAVRansackShipExchange@@@Z

// FUNCTION: RANSACK 0x100080b0 SYMBOL
// ?RansackShipExchangeSwapCallback@@YIXKK@Z

// FUNCTION: RANSACK 0x100080c0 SYMBOL
// ??0RansackTransfer@@QAE@XZ

// FUNCTION: RANSACK 0x10008110 SYMBOL
// ?Activate@RansackTransfer@@UAEHXZ

// FUNCTION: RANSACK 0x10008120 SYMBOL
// ??1RansackTransfer@@QAE@XZ

// FUNCTION: RANSACK 0x10008160 SYMBOL
// ?Create@RansackTransfer@@UAEHXZ

// FUNCTION: RANSACK 0x10008df0 SYMBOL
// ?Show@RansackTransfer@@UAEHXZ

// FUNCTION: RANSACK 0x100090e0 SYMBOL
// ?Update@RansackTransfer@@UAEHXZ

// FUNCTION: RANSACK 0x100093e0 SYMBOL
// ?Render@RansackTransfer@@QAEPAVRansackFont@@XZ

// FUNCTION: RANSACK 0x10009610 SYMBOL
// ?UpdateRow@RansackTransfer@@QAEHHH@Z

// FUNCTION: RANSACK 0x100097d0 SYMBOL
// ?RenderList@RansackTransfer@@QAEHXZ

// FUNCTION: RANSACK 0x10009b00 SYMBOL
// ?MouseMove@RansackTransfer@@UAEHH@Z

// FUNCTION: RANSACK 0x10009bc0 SYMBOL
// ?OnNotify@RansackTransfer@@UAEHPAX@Z

// FUNCTION: RANSACK 0x10009c20 SYMBOL
// ?Input@RansackTransfer@@UAEHHHH@Z

// FUNCTION: RANSACK 0x10009dc0 SYMBOL
// ?AdjustItem@RansackTransfer@@QAEHHH@Z

// FUNCTION: RANSACK 0x1000a170 SYMBOL
// ?RansackTransferButtonNotify@@YIHPAVRansackButton@@PAVRansackTransfer@@@Z

// FUNCTION: RANSACK 0x1000a3d0 SYMBOL
// ?RansackTransferEditNotify@@YIHPAVRansackTextPanel@@PAVRansackTransfer@@@Z

// FUNCTION: RANSACK 0x1000a520 SYMBOL
// ?RansackTransferShipDescNotify@@YIHPAVRansackTextPanel@@PAVRansackTransfer@@@Z

// FUNCTION: RANSACK 0x1000a660 SYMBOL
// ?RansackTransferShopDescNotify@@YIHPAVRansackTextPanel@@PAVRansackTransfer@@@Z

// FUNCTION: RANSACK 0x1000a7a0 SYMBOL
// ?GetCallback@RansackEditBox@@UAEXXZ

// FUNCTION: RANSACK 0x1000a7b0 SYMBOL
// ?SelectItem@RansackTransfer@@QAEHH@Z

// FUNCTION: RANSACK 0x1000a870 SYMBOL
// ?RansackTransferListNotify@@YIHPAVRansackTextPanel@@PAVRansackTransfer@@@Z

// FUNCTION: RANSACK 0x1000a8c0 SYMBOL
// ??0RansackControl@@QAE@XZ

// FUNCTION: RANSACK 0x1000a910 SYMBOL
// ?SetText@RansackControl@@UAEXPBD@Z

// FUNCTION: RANSACK 0x1000a950 SYMBOL
// ?Process@RansackControl@@UAEHPAUtagPOINT@@HHH@Z

// FUNCTION: RANSACK 0x1000a960 SYMBOL
// ?SetActive@RansackControl@@UAEHH@Z

// FUNCTION: RANSACK 0x1000a970 SYMBOL
// ?PointInRect@RansackControl@@UAEHPAUtagRECT@@0@Z

// FUNCTION: RANSACK 0x1000a9b0 SYMBOL
// ?SetSize@RansackControl@@UAEHH@Z

// FUNCTION: RANSACK 0x1000a9c0 SYMBOL
// ?OffsetPosition@RansackControl@@UAEHHH@Z

// FUNCTION: RANSACK 0x1000aa00 SYMBOL
// ??0RansackButton@@QAE@PAX@Z

// FUNCTION: RANSACK 0x1000aa70 SYMBOL
// ?Setup@RansackButton@@QAEHHPAHHHHH@Z

// FUNCTION: RANSACK 0x1000aac0 SYMBOL
// ?GetCallback@RansackButton@@UAEXXZ

// FUNCTION: RANSACK 0x1000ab00 SYMBOL
// ?SetState@RansackButton@@QAEHH@Z

// FUNCTION: RANSACK 0x1000ab20 SYMBOL
// ?SetEnabledState@RansackButton@@QAEHH@Z

// FUNCTION: RANSACK 0x1000ab70 SYMBOL
// ?SetActive@RansackButton@@UAEHH@Z

// FUNCTION: RANSACK 0x1000aba0 SYMBOL
// ?PointInRect@RansackButton@@UAEHPAUtagRECT@@0@Z

// FUNCTION: RANSACK 0x1000abb0 SYMBOL
// ?Process@RansackButton@@UAEHPAUtagPOINT@@HHH@Z

// FUNCTION: RANSACK 0x1000af00 SYMBOL
// ??0RansackTextPanel@@QAE@XZ

// FUNCTION: RANSACK 0x1000af30 SYMBOL
// ??1RansackControl@@QAE@XZ

// FUNCTION: RANSACK 0x1000af40 SYMBOL
// ?Setup@RansackTextPanel@@QAEHHPAHPBDHHHH@Z

// FUNCTION: RANSACK 0x1000b090 SYMBOL
// ?Layout@RansackTextPanel@@QAEHHPBDH@Z

// FUNCTION: RANSACK 0x1000b280 SYMBOL
// ?SetText@RansackTextPanel@@QAEHPAD@Z

// FUNCTION: RANSACK 0x1000b300 SYMBOL
// ?SetText@RansackTextPanel@@QAEHH@Z

// FUNCTION: RANSACK 0x1000b3c0 SYMBOL
// ?SetInputEnabled@RansackTextPanel@@QAEHH@Z

// FUNCTION: RANSACK 0x1000b3d0 SYMBOL
// ?GetCallback@RansackTextPanel@@UAEXXZ

// FUNCTION: RANSACK 0x1000b520 SYMBOL
// ?SetActive@RansackTextPanel@@UAEHH@Z

// FUNCTION: RANSACK 0x1000b540 SYMBOL
// ?InputChar@RansackTextPanel@@QAEHI@Z

// FUNCTION: RANSACK 0x1000b640 SYMBOL
// ?HandleKey@RansackTextPanel@@QAEHH@Z

// FUNCTION: RANSACK 0x1000b860 SYMBOL
// ?OnEvent@RansackTextPanel@@UAEXXZ

// FUNCTION: RANSACK 0x1000b890 SYMBOL
// ?Process@RansackTextPanel@@UAEHPAUtagPOINT@@HHH@Z

// FUNCTION: RANSACK 0x1000ba60 SYMBOL
// ?RansackFindToken@@YIPBDPBD0@Z

// FUNCTION: RANSACK 0x1000bb20 SYMBOL
// ??0RansackPath@@QAE@PBD00@Z

// FUNCTION: RANSACK 0x1000bc00 SYMBOL
// ?ResolveTemplate@RansackPath@@QAEPBDPAD@Z

// FUNCTION: RANSACK 0x1000bd80 SYMBOL
// ?ResolveKey@RansackPath@@QAEPBDPADPBD@Z

// FUNCTION: RANSACK 0x1000bdb0 SYMBOL
// ?ResolveApp@RansackPath@@QAEPBDPBDPAD@Z

// FUNCTION: RANSACK 0x1000c020 SYMBOL
// ?ReadKey@RansackPath@@QAEPBDPBD0PAD@Z

// FUNCTION: RANSACK 0x1000c130 SYMBOL
// ?GetKey@RansackPath@@QAEPADPBD0@Z

// FUNCTION: RANSACK 0x1000c250 SYMBOL
// ?GetKeyInto@RansackPath@@QAEPBDPBD0PAD@Z

// FUNCTION: RANSACK 0x1000c3b0 SYMBOL
// ?GetRectKey@RansackPath@@QAEXPBD0PAHMM@Z

// FUNCTION: RANSACK 0x1000c550 SYMBOL
// ?GetIntList@RansackPath@@QAEXPBD0PAHH@Z

// FUNCTION: RANSACK 0x1000c6b0 SYMBOL
// ??0Ransack2D@@QAE@PAVRANSACK_API@@PAX@Z

// FUNCTION: RANSACK 0x1000c750 SYMBOL
// ??1Ransack2D@@QAE@XZ

// FUNCTION: RANSACK 0x1000c7b0 SYMBOL
// ?SetViewport@Ransack2D@@QAEXHH@Z

// FUNCTION: RANSACK 0x1000c7d0 SYMBOL
// ?CreateButton@Ransack2D@@QAEPAVRansackButton@@HPAUtagRECT@@HHHH@Z

// FUNCTION: RANSACK 0x1000c870 SYMBOL
// ?CreateTextPanel@Ransack2D@@QAEPAVRansackTextPanel@@HPAUtagRECT@@PAVRansackFont@@PBDHHHH@Z

// FUNCTION: RANSACK 0x1000c910 SYMBOL
// ?CreateEditBox@Ransack2D@@QAEPAVRansackEditBox@@HPAUtagRECT@@HHH@Z

// FUNCTION: RANSACK 0x1000c9b0 SYMBOL
// ?AttachEditBoxButtons@Ransack2D@@QAEXPAVRansackEditBox@@PAUtagRECT@@1HH@Z

// FUNCTION: RANSACK 0x1000cb30 SYMBOL
// ?Reset@Ransack2D@@QAEHXZ

// FUNCTION: RANSACK 0x1000cb90 SYMBOL
// ?SetModal@Ransack2D@@QAEHH@Z

// FUNCTION: RANSACK 0x1000cc50 SYMBOL
// ?ProcessEvent@Ransack2D@@QAEHPAUtagPOINT@@HHH@Z

// FUNCTION: RANSACK 0x1000d090 SYMBOL
// ?BlendSurfaces@RansackFont@@QAEXHH@Z

// FUNCTION: RANSACK 0x1000d330 SYMBOL
// ?ClipBlit@RansackFont@@QAEXHPAUtagRECT@@0@Z

// FUNCTION: RANSACK 0x1000d470 SYMBOL
// ??0RansackFont@@QAE@PAVRANSACK_API@@PAVRANSACK_API2D@@@Z

// FUNCTION: RANSACK 0x1000d560 SYMBOL
// ??1RansackFont@@QAE@XZ

// FUNCTION: RANSACK 0x1000d5e0 SYMBOL
// ?GetFont@RansackFont@@QAEHPADH@Z

// FUNCTION: RANSACK 0x1000d840 SYMBOL
// ?RansackDrawText@@YAJPAVRansackFont@@PADHHHHHHKPBDZZ

// FUNCTION: RANSACK 0x1000dc40 SYMBOL
// ?MeasureText@RansackFont@@QAEPAHPADHHPBDPAH2@Z

// FUNCTION: RANSACK 0x1000dd00 SYMBOL
// ?GetFontId@RansackFont@@QAEHPBDH@Z

// FUNCTION: RANSACK 0x1000dd20 SYMBOL
// ?MeasureFont@RansackFont@@QAEPAHHPBDPAH1@Z

// FUNCTION: RANSACK 0x1000ddd0 SYMBOL
// ?Reset@RansackEditBox@@QAEHXZ

// FUNCTION: RANSACK 0x1000ddf0 SYMBOL
// ??0RansackEditBox@@QAE@XZ

// FUNCTION: RANSACK 0x1000de10 SYMBOL
// ?Setup@RansackEditBox@@QAEHHPAUtagRECT@@HHH@Z

// FUNCTION: RANSACK 0x1000dea0 SYMBOL
// ?SetActive@RansackEditBox@@UAEHH@Z

// FUNCTION: RANSACK 0x1000deb0 SYMBOL
// ?UpdateScrollBar@RansackEditBox@@QAEHXZ

// FUNCTION: RANSACK 0x1000dfd0 SYMBOL
// ?SetPageSize@RansackEditBox@@QAEHH@Z

// FUNCTION: RANSACK 0x1000dff0 SYMBOL
// ?SetScrollPos@RansackEditBox@@QAEHH@Z

// FUNCTION: RANSACK 0x1000e070 SYMBOL
// ?SetScrollRange@RansackEditBox@@QAEHHHH@Z

// FUNCTION: RANSACK 0x1000e0d0 SYMBOL
// ?Process@RansackEditBox@@UAEHPAUtagPOINT@@HHH@Z

// FUNCTION: RANSACK 0x1000e0e0 SYMBOL
// ?RansackRegisterApi2D@@YIHPAVRANSACK_API2D@@@Z

// FUNCTION: RANSACK 0x1000e100 SYMBOL
// ?RansackSetCurrentSurface@@YIXK@Z

// FUNCTION: RANSACK 0x1000e110 SYMBOL
// ?RansackSetScale@@YGXMM@Z

// FUNCTION: RANSACK 0x1000e130 SYMBOL
// ?RansackFileExists@@YIHPBD@Z

// FUNCTION: RANSACK 0x1000e160 SYMBOL
// ?RansackBlitBackground@@YAXXZ

// FUNCTION: RANSACK 0x1000e1f0 SYMBOL
// ?RansackScaleRect@@YIXPAUtagRECT@@@Z

// FUNCTION: RANSACK 0x1000e240 SYMBOL
// ?RansackGetCursor@@YIHPAUtagPOINT@@@Z

// FUNCTION: RANSACK 0x1000e250 SYMBOL
// ?RansackLoadImageVariant@@YIHPBD00@Z

// FUNCTION: RANSACK 0x1000e2f0 SYMBOL
// ?RansackReleaseSurfaces@@YAXXZ

// FUNCTION: RANSACK 0x1000e350 SYMBOL
// ?RansackCreateSurface@@YIHPAUtagRECT@@@Z

// FUNCTION: RANSACK 0x1000e380 SYMBOL
// ?RansackCreateImage@@YIHPBD0@Z

// FUNCTION: RANSACK 0x1000e430 SYMBOL
// ?RansackLoadImage@@YIHPBD0@Z

// FUNCTION: RANSACK 0x1000e580 SYMBOL
// ?RansackReadFile@@YIPAU_iobuf@@PBDPAXI@Z

// FUNCTION: RANSACK 0x1000e5d0 SYMBOL
// ?RansackSplitToken@@YIPBDPBDPAD0@Z

// FUNCTION: RANSACK 0x1000e630 SYMBOL
// ?RansackClipScreenRects@@YIXPAUtagRECT@@0@Z

// FUNCTION: RANSACK 0x1000e780 SYMBOL
// ?RansackClipRects@@YIXPAUtagRECT@@00@Z

// FUNCTION: RANSACK 0x1000e900 SYMBOL
// ?RansackBlit@@YIHHHHH@Z

// FUNCTION: RANSACK 0x1000e990 SYMBOL
// ?RansackBlitImage@@YIHHHHHH@Z

// FUNCTION: RANSACK 0x1000ea20 SYMBOL
// ?RansackBlitRect@@YIHHHPAUtagRECT@@H@Z

// FUNCTION: RANSACK 0x1000ea80 SYMBOL
// ?RansackBlitRectOffset@@YIHHHPAUtagRECT@@HHH@Z

// FUNCTION: RANSACK 0x1000eaf0 SYMBOL
// ?RansackBlitScaled@@YIHHHPAUtagRECT@@HHH@Z

// FUNCTION: RANSACK 0x1000eb90 SYMBOL
// ?RansackBlitRects@@YIHHHPAUtagRECT@@0H@Z

// FUNCTION: RANSACK 0x1000ebd0 SYMBOL
// ??0RANSACK_UI_MANAGER@@QAE@XZ

// FUNCTION: RANSACK 0x1000ebf0 SYMBOL
// ?RansackUiAdd@@YIXPAURANSACK_UI_MANAGER@@PAX@Z

// FUNCTION: RANSACK 0x1000ec70 SYMBOL
// ?RansackUiRemove@@YIHPAURANSACK_UI_MANAGER@@PAX@Z

// FUNCTION: RANSACK 0x1000ecf0 SYMBOL
// ?RansackUiUpdate@@YIHPAURANSACK_UI_MANAGER@@@Z

// FUNCTION: RANSACK 0x1000edd0 SYMBOL
// ?RansackUiMouseMove@@YIHPAURANSACK_UI_MANAGER@@H@Z

// FUNCTION: RANSACK 0x1000eea0 SYMBOL
// ?RansackUiNotify@@YIHPAURANSACK_UI_MANAGER@@H@Z

// FUNCTION: RANSACK 0x1000eee0 SYMBOL
// ?RansackUiBringToFront@@YIXPAURANSACK_UI_MANAGER@@H@Z

// FUNCTION: RANSACK 0x1000ef50 SYMBOL
// ?RansackUiDispatch@@YIHPAURANSACK_UI_MANAGER@@HHH@Z

// VTABLE: RANSACK 0x10017100
class RansackIdf {};
// VTABLE: RANSACK 0x10017108
class RansackWindow {};
// VTABLE: RANSACK 0x10017140
class Entity {};
// VTABLE: RANSACK 0x10017164
class RansackEntity {};
// VTABLE: RANSACK 0x100171a8
class RansackShipExchange {};
// VTABLE: RANSACK 0x100171d8
class RansackTransfer {};
// VTABLE: RANSACK 0x10017218
class RansackControl {};
// VTABLE: RANSACK 0x10017238
class RansackButton {};
// VTABLE: RANSACK 0x10017258
class RansackTextPanel {};
// VTABLE: RANSACK 0x10017278
class RansackEditBox {};

// Library (CRT) functions after the module code range.

// LIBRARY: RANSACK 0x1000f180 SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: RANSACK 0x1000f18b SYMBOL
// _free
// LIBRARY: RANSACK 0x1000f1ba SYMBOL
// _malloc
// LIBRARY: RANSACK 0x1000f1cc SYMBOL
// __nh_malloc
// LIBRARY: RANSACK 0x1000f1f8 SYMBOL
// __heap_alloc
// LIBRARY: RANSACK 0x1000f22e SYMBOL
// __fpmath
// LIBRARY: RANSACK 0x1000f245 SYMBOL
// nullsub_5
// LIBRARY: RANSACK 0x1000f246 SYMBOL
// __cfltcvt_init
// LIBRARY: RANSACK 0x1000f27e SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: RANSACK 0x1000f28c SYMBOL
// __ftol
// LIBRARY: RANSACK 0x1000f2c0 SYMBOL
// _strncpy
// LIBRARY: RANSACK 0x1000f3be SYMBOL
// __onexit
// LIBRARY: RANSACK 0x1000f42b SYMBOL
// _atexit
// LIBRARY: RANSACK 0x1000f43d SYMBOL
// ___onexitinit
// LIBRARY: RANSACK 0x1000f46c SYMBOL
// sub_1000F46C
// LIBRARY: RANSACK 0x1000f476 SYMBOL
// _rand
// LIBRARY: RANSACK 0x1000f494 SYMBOL
// _sprintf
// LIBRARY: RANSACK 0x1000f4e6 SYMBOL
// _sscanf
// LIBRARY: RANSACK 0x1000f520 SYMBOL
// __alloca_probe
// LIBRARY: RANSACK 0x1000f550 SYMBOL
// found_bx
// LIBRARY: RANSACK 0x1000f560 SYMBOL
// _strchr
// LIBRARY: RANSACK 0x1000f566 SYMBOL
// ___from_strstr_to_strchr
// LIBRARY: RANSACK 0x1000f620 SYMBOL
// _strncat
// LIBRARY: RANSACK 0x1000f743 SYMBOL
// _vsprintf
// LIBRARY: RANSACK 0x1000f794 SYMBOL
// _fclose
// LIBRARY: RANSACK 0x1000f7ea SYMBOL
// __fsopen
// LIBRARY: RANSACK 0x1000f80a SYMBOL
// _fopen
// LIBRARY: RANSACK 0x1000f81d SYMBOL
// _fread
// LIBRARY: RANSACK 0x1000f905 SYMBOL
// __CRT_INIT@12
// LIBRARY: RANSACK 0x1000fa5a SYMBOL
// __amsg_exit
// LIBRARY: RANSACK 0x1000fa8d SYMBOL
// __heap_init
// LIBRARY: RANSACK 0x1000fac9 SYMBOL
// __heap_term
// LIBRARY: RANSACK 0x1000fb3e SYMBOL
// ___sbh_heap_init
// LIBRARY: RANSACK 0x1000fb7c SYMBOL
// ___sbh_find_block
// LIBRARY: RANSACK 0x1000fba7 SYMBOL
// ___sbh_free_block
// LIBRARY: RANSACK 0x1000fed2 SYMBOL
// ___sbh_alloc_block
// LIBRARY: RANSACK 0x100101db SYMBOL
// ___sbh_alloc_new_region
// LIBRARY: RANSACK 0x1001028c SYMBOL
// ___sbh_alloc_new_group
// LIBRARY: RANSACK 0x10010387 SYMBOL
// ___sbh_resize_block
// LIBRARY: RANSACK 0x1001067d SYMBOL
// __callnewh
// LIBRARY: RANSACK 0x10010698 SYMBOL
// __isctype
// LIBRARY: RANSACK 0x10010710 SYMBOL
// __allmul
// LIBRARY: RANSACK 0x10010750 SYMBOL
// _strlen
// LIBRARY: RANSACK 0x100107cb SYMBOL
// __setdefaultprecision
// LIBRARY: RANSACK 0x100107dd SYMBOL
// __ms_p5_test_fdiv
// LIBRARY: RANSACK 0x1001081b SYMBOL
// __ms_p5_mp_test_fdiv
// LIBRARY: RANSACK 0x10010844 SYMBOL
// __forcdecpt
// LIBRARY: RANSACK 0x1001089e SYMBOL
// __cropzeros
// LIBRARY: RANSACK 0x100108ec SYMBOL
// __positive
// LIBRARY: RANSACK 0x10010904 SYMBOL
// __fassign
// LIBRARY: RANSACK 0x10010942 SYMBOL
// __cftoe
// LIBRARY: RANSACK 0x10010a46 SYMBOL
// __cftof
// LIBRARY: RANSACK 0x10010b24 SYMBOL
// __cftog
// LIBRARY: RANSACK 0x10010bbf SYMBOL
// __cftoe_g
// LIBRARY: RANSACK 0x10010be6 SYMBOL
// __cftof_g
// LIBRARY: RANSACK 0x10010c09 SYMBOL
// __cfltcvt
// LIBRARY: RANSACK 0x10010c5a SYMBOL
// __shift
// LIBRARY: RANSACK 0x10010c7f SYMBOL
// _realloc
// LIBRARY: RANSACK 0x10010d9f SYMBOL
// __cinit
// LIBRARY: RANSACK 0x10010dcc SYMBOL
// __exit
// LIBRARY: RANSACK 0x10010ddd SYMBOL
// __cexit
// LIBRARY: RANSACK 0x10010dec SYMBOL
// _doexit
// LIBRARY: RANSACK 0x10010e85 SYMBOL
// __initterm
// LIBRARY: RANSACK 0x10010e9f SYMBOL
// __msize
// LIBRARY: RANSACK 0x10010ec8 SYMBOL
// __flsbuf
// LIBRARY: RANSACK 0x10010fdd SYMBOL
// __output
// LIBRARY: RANSACK 0x1001171e SYMBOL
// _write_char
// LIBRARY: RANSACK 0x10011753 SYMBOL
// _write_multi_char
// LIBRARY: RANSACK 0x10011784 SYMBOL
// _write_string
// LIBRARY: RANSACK 0x100117bc SYMBOL
// _get_int_arg
// LIBRARY: RANSACK 0x100117c9 SYMBOL
// _get_int64_arg
// LIBRARY: RANSACK 0x100117d9 SYMBOL
// _get_short_arg
// LIBRARY: RANSACK 0x100117e7 SYMBOL
// __input
// LIBRARY: RANSACK 0x1001220c SYMBOL
// __hextodec
// LIBRARY: RANSACK 0x10012243 SYMBOL
// _fgetc
// LIBRARY: RANSACK 0x1001225d SYMBOL
// __un_inc
// LIBRARY: RANSACK 0x10012274 SYMBOL
// __whiteout
// LIBRARY: RANSACK 0x10012298 SYMBOL
// __close
// LIBRARY: RANSACK 0x1001234b SYMBOL
// __freebuf
// LIBRARY: RANSACK 0x10012376 SYMBOL
// _fflush
// LIBRARY: RANSACK 0x100123b1 SYMBOL
// __flush
// LIBRARY: RANSACK 0x1001240d SYMBOL
// sub_1001240D
// LIBRARY: RANSACK 0x10012416 SYMBOL
// _flsall
// LIBRARY: RANSACK 0x10012483 SYMBOL
// __openfile
// LIBRARY: RANSACK 0x100125f3 SYMBOL
// __getstream
// LIBRARY: RANSACK 0x1001266b SYMBOL
// __filbuf
// LIBRARY: RANSACK 0x10012744 SYMBOL
// __read
// LIBRARY: RANSACK 0x10012940 SYMBOL
// _memcpy
// LIBRARY: RANSACK 0x10012c75 SYMBOL
// __write
// LIBRARY: RANSACK 0x10012e22 SYMBOL
// __ioinit
// LIBRARY: RANSACK 0x10012fcd SYMBOL
// __ioterm
// LIBRARY: RANSACK 0x10012ff0 SYMBOL
// __setenvp
// LIBRARY: RANSACK 0x100130a9 SYMBOL
// __setargv
// LIBRARY: RANSACK 0x10013142 SYMBOL
// _parse_cmdline
// LIBRARY: RANSACK 0x100132f6 SYMBOL
// ___crtGetEnvironmentStringsA
// LIBRARY: RANSACK 0x10013428 SYMBOL
// _DllMain@12
// LIBRARY: RANSACK 0x10013448 SYMBOL
// __FF_MSGBANNER
// LIBRARY: RANSACK 0x10013481 SYMBOL
// __NMSG_WRITE
// LIBRARY: RANSACK 0x100135e0 SYMBOL
// _memcpy_0
// LIBRARY: RANSACK 0x10013915 SYMBOL
// ___crtGetStringTypeA
// LIBRARY: RANSACK 0x10013a5e SYMBOL
// __ZeroTail
// LIBRARY: RANSACK 0x10013aa7 SYMBOL
// __IncMan
// LIBRARY: RANSACK 0x10013afd SYMBOL
// __RoundMan
// LIBRARY: RANSACK 0x10013b89 SYMBOL
// __CopyMan
// LIBRARY: RANSACK 0x10013ba4 SYMBOL
// __FillZeroMan
// LIBRARY: RANSACK 0x10013bb0 SYMBOL
// __IsZeroMan
// LIBRARY: RANSACK 0x10013bcb SYMBOL
// __ShrMan
// LIBRARY: RANSACK 0x10013c58 SYMBOL
// __ld12cvt
// LIBRARY: RANSACK 0x10013dc4 SYMBOL
// sub_10013DC4
// LIBRARY: RANSACK 0x10013dda SYMBOL
// sub_10013DDA
// LIBRARY: RANSACK 0x10013df0 SYMBOL
// sub_10013DF0
// LIBRARY: RANSACK 0x10013e1d SYMBOL
// sub_10013E1D
// LIBRARY: RANSACK 0x10013e4a SYMBOL
// ___strgtold12
// LIBRARY: RANSACK 0x1001431b SYMBOL
// __control87
// LIBRARY: RANSACK 0x10014350 SYMBOL
// __controlfp
// LIBRARY: RANSACK 0x10014366 SYMBOL
// __abstract_cw
// LIBRARY: RANSACK 0x100143f8 SYMBOL
// __hw_cw
// LIBRARY: RANSACK 0x10014481 SYMBOL
// _tolower
// LIBRARY: RANSACK 0x10014550 SYMBOL
// _strcpy
// LIBRARY: RANSACK 0x10014560 SYMBOL
// _strcat
// LIBRARY: RANSACK 0x10014640 SYMBOL
// __fptostr
// LIBRARY: RANSACK 0x100146b7 SYMBOL
// __fltout
// LIBRARY: RANSACK 0x1001471b SYMBOL
// ___dtold
// LIBRARY: RANSACK 0x100147e0 SYMBOL
// _memset
// LIBRARY: RANSACK 0x10014838 SYMBOL
// __fptrap
// LIBRARY: RANSACK 0x1001483f SYMBOL
// sub_1001483F
// LIBRARY: RANSACK 0x10014841 SYMBOL
// __lseek
// LIBRARY: RANSACK 0x100148db SYMBOL
// __getbuf
// LIBRARY: RANSACK 0x1001491f SYMBOL
// __isatty
// LIBRARY: RANSACK 0x10014945 SYMBOL
// ___initstdio
// LIBRARY: RANSACK 0x100149ea SYMBOL
// ___endstdio
// LIBRARY: RANSACK 0x100149fe SYMBOL
// _wctomb
// LIBRARY: RANSACK 0x10014a70 SYMBOL
// __aulldiv
// LIBRARY: RANSACK 0x10014ae0 SYMBOL
// __aullrem
// LIBRARY: RANSACK 0x10014b55 SYMBOL
// _mbtowc
// LIBRARY: RANSACK 0x10014c1d SYMBOL
// _isspace
// LIBRARY: RANSACK 0x10014c50 SYMBOL
// __allshl
// LIBRARY: RANSACK 0x10014c6f SYMBOL
// _ungetc
// LIBRARY: RANSACK 0x10014cdd SYMBOL
// __dosmaperr
// LIBRARY: RANSACK 0x10014d44 SYMBOL
// __alloc_osfhnd
// LIBRARY: RANSACK 0x10014dd9 SYMBOL
// __set_osfhnd
// LIBRARY: RANSACK 0x10014e50 SYMBOL
// __free_osfhnd
// LIBRARY: RANSACK 0x10014eca SYMBOL
// __get_osfhandle
// LIBRARY: RANSACK 0x10014f07 SYMBOL
// __commit
// LIBRARY: RANSACK 0x10014f5e SYMBOL
// __sopen
// LIBRARY: RANSACK 0x10015217 SYMBOL
// __setmbcp
// LIBRARY: RANSACK 0x100153b0 SYMBOL
// _getSystemCP
// LIBRARY: RANSACK 0x100153fa SYMBOL
// _CPtoLCID
// LIBRARY: RANSACK 0x1001542d SYMBOL
// _setSBCS
// LIBRARY: RANSACK 0x10015456 SYMBOL
// _setSBUpLow
// LIBRARY: RANSACK 0x100155db SYMBOL
// ___initmbctable
// LIBRARY: RANSACK 0x100155f7 SYMBOL
// ___crtMessageBoxA
// LIBRARY: RANSACK 0x10015680 SYMBOL
// __global_unwind2
// LIBRARY: RANSACK 0x100156a0 SYMBOL
// __unwind_handler
// LIBRARY: RANSACK 0x100156c2 SYMBOL
// __local_unwind2
// LIBRARY: RANSACK 0x1001572a SYMBOL
// __abnormal_termination
// LIBRARY: RANSACK 0x1001574d SYMBOL
// __NLG_Notify1
// LIBRARY: RANSACK 0x10015756 SYMBOL
// __NLG_Notify
// LIBRARY: RANSACK 0x10015778 SYMBOL
// __except_handler3
// LIBRARY: RANSACK 0x10015835 SYMBOL
// __seh_longjmp_unwind@4
// LIBRARY: RANSACK 0x10015850 SYMBOL
// ___addl
// LIBRARY: RANSACK 0x10015871 SYMBOL
// ___add_12
// LIBRARY: RANSACK 0x100158cf SYMBOL
// ___shl_12
// LIBRARY: RANSACK 0x100158fd SYMBOL
// ___shr_12
// LIBRARY: RANSACK 0x1001592a SYMBOL
// ___mtold12
// LIBRARY: RANSACK 0x100159f1 SYMBOL
// ___ld12mul
// LIBRARY: RANSACK 0x10015c11 SYMBOL
// ___multtenpow12
// LIBRARY: RANSACK 0x10015c8d SYMBOL
// ___crtLCMapStringA
// LIBRARY: RANSACK 0x10015eb1 SYMBOL
// _strncnt
// LIBRARY: RANSACK 0x10015edc SYMBOL
// _$I10_OUTPUT
// LIBRARY: RANSACK 0x1001616f SYMBOL
// _calloc
// LIBRARY: RANSACK 0x100161ec SYMBOL
// __fcloseall
// LIBRARY: RANSACK 0x10016244 SYMBOL
// __chsize
// LIBRARY: RANSACK 0x1001638a SYMBOL
// __setmode
// LIBRARY: RANSACK 0x10016400 SYMBOL
// _RtlUnwind@16
// LIBRARY: RANSACK 0x10016410 SYMBOL
// __strcmpi
// LIBRARY: RANSACK 0x1001649c SYMBOL
// __strlwr
