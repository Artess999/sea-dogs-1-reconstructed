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
dword g_requestedScreen;
// GLOBAL: RANSACK 0x10018218
dword g_ownShipIndex;
// GLOBAL: RANSACK 0x1001821c
dword g_targetShipIndex;
// GLOBAL: RANSACK 0x10018240
dword g_playerRankNum;
// GLOBAL: RANSACK 0x10018ccc
dword g_clearTargetHullOnExit;
// GLOBAL: RANSACK 0x10019a8c
word g_itemSeparator;
// GLOBAL: RANSACK 0x10019a90
word g_itemTerminator;
// GLOBAL: RANSACK 0x10019b3c
char g_templateDelimiter;
// GLOBAL: RANSACK 0x10019b60
char g_appDelimiter;
// GLOBAL: RANSACK 0x10019c08
dword g_backgroundImage;
// GLOBAL: RANSACK 0x10019c0c
dword g_backgroundOffsetX;
// GLOBAL: RANSACK 0x10019c14
float g_scaleX;
// GLOBAL: RANSACK 0x10019c18
float g_scaleY;
// GLOBAL: RANSACK 0x10019c1c
dword g_currentSurface;
// GLOBAL: RANSACK 0x10019c38
char g_assetDelimiter;
// GLOBAL: RANSACK 0x1001a828
dword g_screenLeft;
// GLOBAL: RANSACK 0x1001a82c
dword g_screenTop;
// GLOBAL: RANSACK 0x1001a830
dword g_screenRight;
// GLOBAL: RANSACK 0x1001a834
dword g_screenBottom;
// GLOBAL: RANSACK 0x1001a838
dword g_shadowImage;
// GLOBAL: RANSACK 0x1001a840
RANSACK_UI_MANAGER g_uiManager;
// GLOBAL: RANSACK 0x1001a890
dword g_whiteImage;
// GLOBAL: RANSACK 0x1001a894
RansackWorld * g_worldData;
// GLOBAL: RANSACK 0x1001a898
char g_pathPrefix[4112];
// GLOBAL: RANSACK 0x1001b8a8
dword g_activeScreen;
// GLOBAL: RANSACK 0x1001b8ac
dword g_frameImages[32][8];
// GLOBAL: RANSACK 0x1001b8bc
dword g_typeImages[0x800];
// GLOBAL: RANSACK 0x1001bcac
float g_uiScaleX;
// GLOBAL: RANSACK 0x1001bcf0
float g_uiScaleY;
// GLOBAL: RANSACK 0x1001bcf4
dword g_decorImages[10][8];
// GLOBAL: RANSACK 0x1001bd24
dword g_decorImageUp;
// GLOBAL: RANSACK 0x1001bd28
dword g_decorImageDown;
// GLOBAL: RANSACK 0x1001bd2c
dword g_decorImageVLine;
// GLOBAL: RANSACK 0x1001bd44
dword g_decorImageUp2;
// GLOBAL: RANSACK 0x1001bd48
dword g_decorImageDown2;
// GLOBAL: RANSACK 0x1001bd4c
dword g_decorImageVLine2;
// GLOBAL: RANSACK 0x1001be34
dword g_mainSurface;
// GLOBAL: RANSACK 0x1001be38
dword g_sliderImages[3];
// GLOBAL: RANSACK 0x1001be44
dword g_unk_1BE44;
// GLOBAL: RANSACK 0x1001be4c
dword g_scrollUpNormal;
// GLOBAL: RANSACK 0x1001be50
dword g_scrollUpHot;
// GLOBAL: RANSACK 0x1001be54
dword g_scrollUpDown;
// GLOBAL: RANSACK 0x1001be60
dword g_scrollDownNormal;
// GLOBAL: RANSACK 0x1001be64
dword g_scrollDownHot;
// GLOBAL: RANSACK 0x1001be68
dword g_scrollDownDown;
// GLOBAL: RANSACK 0x1001be74
dword g_gameInfo;
// GLOBAL: RANSACK 0x1001be8c
void * g_screenWindows[32];
// GLOBAL: RANSACK 0x1001c034
RansackPath * g_ransackPath;
// GLOBAL: RANSACK 0x1001c038
RANSACK_API * g_api;
// GLOBAL: RANSACK 0x1001c03c
VAPI_DISPATCH_OBJECT * g_dispatch;
// GLOBAL: RANSACK 0x1001c040
API2D * g_api2d;
// GLOBAL: RANSACK 0x1001c044
SOUND_API * g_soundApi;
// GLOBAL: RANSACK 0x1001c048
dword g_screenSwitchPending;
// GLOBAL: RANSACK 0x1001c050
dword g_lastFrameDelta;
// GLOBAL: RANSACK 0x1001c054
RansackFont * g_ransackFont;
// GLOBAL: RANSACK 0x1001c058
void * g_transferWindow;
// GLOBAL: RANSACK 0x1001c05c
void * g_shipExchangeWindow;
// GLOBAL: RANSACK 0x1001c060
void * g_dialogWindow;
// GLOBAL: RANSACK 0x1001c064
void * g_ownShip;
// GLOBAL: RANSACK 0x1001c068
void * g_targetShip;
// GLOBAL: RANSACK 0x1001c06c
dword g_goldPtr;
// GLOBAL: RANSACK 0x1001c070
dword g_crewCurPtr;
// GLOBAL: RANSACK 0x1001c074
dword g_framesPerSecond;
// GLOBAL: RANSACK 0x1001c078
dword g_secondAccumulator;
// GLOBAL: RANSACK 0x1001c07c
dword g_frameCounter;
// GLOBAL: RANSACK 0x1001c080
char g_emptyPathDir[4];
// GLOBAL: RANSACK 0x1001c084
char g_emptyFramePrefix[4];
// GLOBAL: RANSACK 0x1001c088
char g_emptyDecorPrefix[4];
// GLOBAL: RANSACK 0x1001c08c
char g_emptyShipImagePrefix[4];
// GLOBAL: RANSACK 0x1001c090
char g_emptyShipTypeName[4];
// GLOBAL: RANSACK 0x1001c094
char g_emptyGoodsPrefix[4];
// GLOBAL: RANSACK 0x1001c098
char g_emptyShipName[4];
// GLOBAL: RANSACK 0x1001c09c
char g_emptyShopName[4];
// GLOBAL: RANSACK 0x1001c0a0
dword g_ransack2dDispatch;
// GLOBAL: RANSACK 0x1001c0a4
dword g_ransack2dApi;
// GLOBAL: RANSACK 0x1001c0a8
dword g_ransack2dApi2d;
// GLOBAL: RANSACK 0x1001c0ac
dword g_ransack2dSound;
// GLOBAL: RANSACK 0x1001c0b8
char g_readKeyDefault[4];
// GLOBAL: RANSACK 0x1001c0bc
char g_getKeyDefault[4];
// GLOBAL: RANSACK 0x1001c0c0
dword g_blendPixel0;
// GLOBAL: RANSACK 0x1001c0c4
dword g_srcPitch;
// GLOBAL: RANSACK 0x1001c0c8
dword g_blendGreenMask;
// GLOBAL: RANSACK 0x1001c0cc
dword g_dstPitch;
// GLOBAL: RANSACK 0x1001c0d0
dword g_blendWidth;
// GLOBAL: RANSACK 0x1001c0e8
dword g_blendPixel1;
// GLOBAL: RANSACK 0x1001c0f0
dword g_blendHeight;
// GLOBAL: RANSACK 0x1001c0f4
dword g_blendCol;
// GLOBAL: RANSACK 0x1001c0f8
char g_blendShift[4];
// GLOBAL: RANSACK 0x1001c0fc
dword g_blendRow;
// GLOBAL: RANSACK 0x1001c100
dword g_blendFillColor;
// GLOBAL: RANSACK 0x1001c104
char g_fontLanguage[4];
// GLOBAL: RANSACK 0x1001c108
char g_surfacePathCache[0x400][128];
// GLOBAL: RANSACK 0x1003c108
dword g_trackedSurfaces[0x400];
// GLOBAL: RANSACK 0x1003d108
dword g_trackedSurfaceCount;
// GLOBAL: RANSACK 0x1003e814
API2D * g_renderer;
// GLOBAL: RANSACK 0x1003e818
word g_pathPrefixWordA;
// GLOBAL: RANSACK 0x1003e81c
word g_pathPrefixWordB;

// GLOBAL: RANSACK 0x1001c0b4
char g_templateDefault[4];
// GLOBAL: RANSACK 0x10019c10
dword g_backgroundOffsetY;
// GLOBAL: RANSACK 0x100187ac
char s_fmtSpeedRate[3];
// GLOBAL: RANSACK 0x100187bc
char s_fmtTurnRate[3];
// GLOBAL: RANSACK 0x100188d0
char s_fmtDamage[3];

// Strings.

// GLOBAL: RANSACK 0x10018040
char g_strBackground[11];
// GLOBAL: RANSACK 0x1001804c
char g_strMessageBox[11];
// GLOBAL: RANSACK 0x10018058
char g_strFonRect[9];
// GLOBAL: RANSACK 0x10018064
char g_strMessageBox_2[11];
// GLOBAL: RANSACK 0x10018070
char g_strEditText[9];
// GLOBAL: RANSACK 0x1001807c
char g_strMessageBox_3[11];
// GLOBAL: RANSACK 0x10018088
char g_strLbYes[7];
// GLOBAL: RANSACK 0x10018090
char g_strMessageBox_4[11];
// GLOBAL: RANSACK 0x1001809c
char g_strLbOk[6];
// GLOBAL: RANSACK 0x100180a4
char g_strMessageBox_5[11];
// GLOBAL: RANSACK 0x100180b0
char g_strLbNo[6];
// GLOBAL: RANSACK 0x100180b8
char g_strMessageBox_6[11];
// GLOBAL: RANSACK 0x100180c4
char g_strLbCancel[10];
// GLOBAL: RANSACK 0x100180d0
char g_strMessageBox_7[11];
// GLOBAL: RANSACK 0x100180dc
char g_strLbRetry[9];
// GLOBAL: RANSACK 0x100180e8
char g_strMessageBox_8[11];
// GLOBAL: RANSACK 0x100180f4
char g_strABCD[5];
// GLOBAL: RANSACK 0x100180fc
char g_strFormatStr[3];
// GLOBAL: RANSACK 0x10018130
char g_strJanuary[8];
// GLOBAL: RANSACK 0x10018138
char g_strFebruary[9];
// GLOBAL: RANSACK 0x10018144
char g_strMarch[6];
// GLOBAL: RANSACK 0x1001814c
char g_strApril[6];
// GLOBAL: RANSACK 0x10018154
char g_strMay[4];
// GLOBAL: RANSACK 0x10018158
char g_strJune[5];
// GLOBAL: RANSACK 0x10018160
char g_strJuly[5];
// GLOBAL: RANSACK 0x10018168
char g_strAugust[7];
// GLOBAL: RANSACK 0x10018170
char g_strSeptember[10];
// GLOBAL: RANSACK 0x1001817c
char g_strOctober[8];
// GLOBAL: RANSACK 0x10018184
char g_strNovember[9];
// GLOBAL: RANSACK 0x10018190
char g_strDecember[9];
// GLOBAL: RANSACK 0x1001819c
char g_strFormatDate[17];
// GLOBAL: RANSACK 0x100181c0
char RansackButtonSuffixes[4][20];
// GLOBAL: RANSACK 0x10018220
char g_strJonhGorynuch[14];
// GLOBAL: RANSACK 0x1001824c
char g_strUpLine[8][16];
// GLOBAL: RANSACK 0x100182cc
char g_strLeft[7][16];
// GLOBAL: RANSACK 0x1001833c
char g_strMain[5];
// GLOBAL: RANSACK 0x10018344
char g_strResourceIniRansackIni[25];
// GLOBAL: RANSACK 0x10018360
char g_strErrorNotFoundIniRansackIni[34];
// GLOBAL: RANSACK 0x10018384
char g_strPath[5];
// GLOBAL: RANSACK 0x1001838c
char g_strCommon[7];
// GLOBAL: RANSACK 0x10018394
char g_strCursor[7];
// GLOBAL: RANSACK 0x1001839c
char g_strCommon_2[7];
// GLOBAL: RANSACK 0x100183a4
char g_strTrans137Tga[14];
// GLOBAL: RANSACK 0x100183b4
char g_strWhite137Tga[14];
// GLOBAL: RANSACK 0x100183c4
char g_strScrollUp[10];
// GLOBAL: RANSACK 0x100183d0
char g_strCommon_3[7];
// GLOBAL: RANSACK 0x100183d8
char g_strNorTga[9];
// GLOBAL: RANSACK 0x100183e4
char g_strHiTga[8];
// GLOBAL: RANSACK 0x100183ec
char g_strDownTga[10];
// GLOBAL: RANSACK 0x100183f8
char g_strScrollDown[12];
// GLOBAL: RANSACK 0x10018404
char g_strCommon_4[7];
// GLOBAL: RANSACK 0x1001840c
char g_strNorTga_2[9];
// GLOBAL: RANSACK 0x10018418
char g_strHiTga_2[8];
// GLOBAL: RANSACK 0x10018420
char g_strDownTga_2[10];
// GLOBAL: RANSACK 0x1001842c
char g_strScrollPolzunD[16];
// GLOBAL: RANSACK 0x1001843c
char g_strCommon_5[7];
// GLOBAL: RANSACK 0x10018444
char g_strFramesSTga[16];
// GLOBAL: RANSACK 0x10018454
char g_strFramesDecorSTga[22];
// GLOBAL: RANSACK 0x1001846c
char g_strFormatInt4[12];
// GLOBAL: RANSACK 0x10018478
char g_strFormatInt5[15];
// GLOBAL: RANSACK 0x10018488
char g_strLl[3];
// GLOBAL: RANSACK 0x1001848c
char g_strXo[4];
// GLOBAL: RANSACK 0x10018490
char g_strComma[2];
// GLOBAL: RANSACK 0x10018494
char g_strFormatInt[3];
// GLOBAL: RANSACK 0x10018498
char g_strYo[4];
// GLOBAL: RANSACK 0x1001849c
char g_strComma_2[2];
// GLOBAL: RANSACK 0x100184a0
char g_strFormatInt_2[3];
// GLOBAL: RANSACK 0x100184a4
char g_strXl[4];
// GLOBAL: RANSACK 0x100184a8
char g_strComma_3[2];
// GLOBAL: RANSACK 0x100184ac
char g_strFormatInt_3[3];
// GLOBAL: RANSACK 0x100184b0
char g_strYl[4];
// GLOBAL: RANSACK 0x100184b4
char g_strComma_4[2];
// GLOBAL: RANSACK 0x100184b8
char g_strFormatInt_4[3];
// GLOBAL: RANSACK 0x100184bc
char g_strXr[4];
// GLOBAL: RANSACK 0x100184c0
char g_strComma_5[2];
// GLOBAL: RANSACK 0x100184c4
char g_strFormatInt_5[3];
// GLOBAL: RANSACK 0x100184c8
char g_strYr[4];
// GLOBAL: RANSACK 0x100184cc
char g_strComma_6[2];
// GLOBAL: RANSACK 0x100184d0
char g_strFormatInt_6[3];
// GLOBAL: RANSACK 0x100184d4
char g_strFont[7];
// GLOBAL: RANSACK 0x100184dc
char g_strComma_7[2];
// GLOBAL: RANSACK 0x100184e0
char g_strFormatInt2[6];
// GLOBAL: RANSACK 0x100184e8
char g_strFile[7];
// GLOBAL: RANSACK 0x100184f0
char g_strQuote[2];
// GLOBAL: RANSACK 0x100184f4
char g_strRgb[6];
// GLOBAL: RANSACK 0x100184fc
char g_strFormatInt3[9];
// GLOBAL: RANSACK 0x10018508
char g_strTxt[6];
// GLOBAL: RANSACK 0x10018510
char g_strQuote_2[2];
// GLOBAL: RANSACK 0x10018514
char g_strRun[6];
// GLOBAL: RANSACK 0x1001851c
char g_strQuote_3[2];
// GLOBAL: RANSACK 0x10018520
char g_strRgbfont[10];
// GLOBAL: RANSACK 0x1001852c
char g_strFormatInt3_2[9];
// GLOBAL: RANSACK 0x10018538
char g_strFont_2[7];
// GLOBAL: RANSACK 0x10018540
char g_strComma_8[2];
// GLOBAL: RANSACK 0x10018544
char g_strFormatInt2_2[6];
// GLOBAL: RANSACK 0x1001854c
char g_strType[6];
// GLOBAL: RANSACK 0x10018554
char g_strComma_9[2];
// GLOBAL: RANSACK 0x10018558
char g_strFormatInt_7[3];
// GLOBAL: RANSACK 0x1001855c
char g_strShadow[8];
// GLOBAL: RANSACK 0x10018564
char g_strComma_10[2];
// GLOBAL: RANSACK 0x10018568
char g_strFormatInt_8[3];
// GLOBAL: RANSACK 0x1001856c
char g_strDx[4];
// GLOBAL: RANSACK 0x10018570
char g_strQuote_4[2];
// GLOBAL: RANSACK 0x10018574
char g_strFormatInt_9[3];
// GLOBAL: RANSACK 0x10018578
char g_strDy[4];
// GLOBAL: RANSACK 0x1001857c
char g_strQuote_5[2];
// GLOBAL: RANSACK 0x10018580
char g_strFormatInt_10[3];
// GLOBAL: RANSACK 0x10018584
char g_strRgb_2[6];
// GLOBAL: RANSACK 0x1001858c
char g_strFormatInt3_3[9];
// GLOBAL: RANSACK 0x10018598
char g_strRgb1[7];
// GLOBAL: RANSACK 0x100185a0
char g_strFormatInt3_4[9];
// GLOBAL: RANSACK 0x100185ac
char g_strFont_3[7];
// GLOBAL: RANSACK 0x100185b4
char g_strComma_11[2];
// GLOBAL: RANSACK 0x100185b8
char g_strFormatInt2_3[6];
// GLOBAL: RANSACK 0x100185c0
char g_strTxt_2[6];
// GLOBAL: RANSACK 0x100185c8
char g_strQuote_6[2];
// GLOBAL: RANSACK 0x100185cc
char g_strDx_2[4];
// GLOBAL: RANSACK 0x100185d0
char g_strQuote_7[2];
// GLOBAL: RANSACK 0x100185d4
char g_strFormatInt_11[3];
// GLOBAL: RANSACK 0x100185d8
char g_strDy_2[4];
// GLOBAL: RANSACK 0x100185dc
char g_strQuote_8[2];
// GLOBAL: RANSACK 0x100185e0
char g_strFormatInt_12[3];
// GLOBAL: RANSACK 0x100185e4
char g_strXo_2[4];
// GLOBAL: RANSACK 0x100185e8
char g_strYo_2[4];
// GLOBAL: RANSACK 0x100185ec
char g_strXl_2[4];
// GLOBAL: RANSACK 0x100185f0
char g_strYl_2[4];
// GLOBAL: RANSACK 0x100185f4
char g_strXr_2[4];
// GLOBAL: RANSACK 0x100185f8
char g_strYr_2[4];
// GLOBAL: RANSACK 0x100185fc
char g_strRgb_3[6];
// GLOBAL: RANSACK 0x10018604
char g_strFormatInt3_5[9];
// GLOBAL: RANSACK 0x10018610
char g_strRgbfont_2[10];
// GLOBAL: RANSACK 0x1001861c
char g_strFormatInt3_6[9];
// GLOBAL: RANSACK 0x10018628
char g_strFormatInt_13[3];
// GLOBAL: RANSACK 0x1001862c
char g_strFormatInt_14[3];
// GLOBAL: RANSACK 0x10018630
char g_strFont_4[7];
// GLOBAL: RANSACK 0x10018638
char g_strComma_12[2];
// GLOBAL: RANSACK 0x1001863c
char g_strFormatInt2_4[6];
// GLOBAL: RANSACK 0x10018644
char g_strFile_2[7];
// GLOBAL: RANSACK 0x1001864c
char g_strQuote_9[2];
// GLOBAL: RANSACK 0x10018650
char g_strFormatStrStrTga[9];
// GLOBAL: RANSACK 0x1001865c
char g_strType_2[6];
// GLOBAL: RANSACK 0x10018664
char g_strComma_13[2];
// GLOBAL: RANSACK 0x10018668
char g_strFormatInt_15[3];
// GLOBAL: RANSACK 0x1001866c
char g_strTxt1[7];
// GLOBAL: RANSACK 0x10018674
char g_strQuote_10[2];
// GLOBAL: RANSACK 0x10018678
char g_strTxt_3[6];
// GLOBAL: RANSACK 0x10018680
char g_strQuote_11[2];
// GLOBAL: RANSACK 0x10018684
char g_strFormatASA[5];
// GLOBAL: RANSACK 0x1001868c
char g_strFormatStr_2[3];
// GLOBAL: RANSACK 0x10018690
char g_strDx_3[4];
// GLOBAL: RANSACK 0x10018694
char g_strFormatInt_16[3];
// GLOBAL: RANSACK 0x10018698
char g_strDy_3[4];
// GLOBAL: RANSACK 0x1001869c
char g_strFormatInt_17[3];
// GLOBAL: RANSACK 0x100186a0
char g_strRun_2[6];
// GLOBAL: RANSACK 0x100186a8
char g_strQuote_12[2];
// GLOBAL: RANSACK 0x100186ac
char g_strRgbn[7];
// GLOBAL: RANSACK 0x100186b4
char g_strFormatInt3_7[9];
// GLOBAL: RANSACK 0x100186c0
char g_strRgba[7];
// GLOBAL: RANSACK 0x100186c8
char g_strFormatInt3_8[9];
// GLOBAL: RANSACK 0x100186d4
char g_strRgbd[7];
// GLOBAL: RANSACK 0x100186dc
char g_strFormatInt3_9[9];
// GLOBAL: RANSACK 0x100186e8
char g_strRgbi[7];
// GLOBAL: RANSACK 0x100186f0
char g_strFormatInt3_10[9];
// GLOBAL: RANSACK 0x100186fc
char g_strRgbfont_3[10];
// GLOBAL: RANSACK 0x10018708
char g_strFormatInt3_11[9];
// GLOBAL: RANSACK 0x10018714
char g_strFormatStr_3[3];
// GLOBAL: RANSACK 0x10018718
char g_strFormatStr_4[3];
// GLOBAL: RANSACK 0x1001871c
char g_strFormatInt4_2[12];
// GLOBAL: RANSACK 0x10018728
char g_strFormatInt3_12[9];
// GLOBAL: RANSACK 0x10018734
char g_strResourceWorldsShipsIdf[26];
// GLOBAL: RANSACK 0x10018750
char g_strClass[6];
// GLOBAL: RANSACK 0x10018758
char g_strFormatInt_18[3];
// GLOBAL: RANSACK 0x1001875c
char g_strClass_2[6];
// GLOBAL: RANSACK 0x10018764
char g_strFormatInt_19[3];
// GLOBAL: RANSACK 0x10018768
char g_strName[5];
// GLOBAL: RANSACK 0x10018770
char g_strType_3[5];
// GLOBAL: RANSACK 0x10018778
char g_strFormatInt_20[3];
// GLOBAL: RANSACK 0x1001877c
char g_strCapacity[9];
// GLOBAL: RANSACK 0x10018788
char g_strFormatInt_21[3];
// GLOBAL: RANSACK 0x1001878c
char g_strMaxcrew[8];
// GLOBAL: RANSACK 0x10018794
char g_strFormatInt_22[3];
// GLOBAL: RANSACK 0x10018798
char g_strMincrew[8];
// GLOBAL: RANSACK 0x100187a0
char g_strFormatInt_23[3];
// GLOBAL: RANSACK 0x100187a4
char g_strLength[7];
// GLOBAL: RANSACK 0x100187b0
char g_strSpeedrate[10];
// GLOBAL: RANSACK 0x100187c0
char g_strTurnrate[9];
// GLOBAL: RANSACK 0x100187cc
char g_strFormatInt_24[3];
// GLOBAL: RANSACK 0x100187d0
char g_strHitpoint[9];
// GLOBAL: RANSACK 0x100187dc
char g_strFormatInt2_5[6];
// GLOBAL: RANSACK 0x100187e4
char g_strDraft[6];
// GLOBAL: RANSACK 0x100187ec
char g_strFormatInt_25[3];
// GLOBAL: RANSACK 0x100187f0
char g_strDamagemin[10];
// GLOBAL: RANSACK 0x100187fc
char g_strFormatInt3_13[9];
// GLOBAL: RANSACK 0x10018808
char g_strCannonback[11];
// GLOBAL: RANSACK 0x10018814
char g_strFormatInt_26[3];
// GLOBAL: RANSACK 0x10018818
char g_strCannonforward[14];
// GLOBAL: RANSACK 0x10018828
char g_strFormatInt_27[3];
// GLOBAL: RANSACK 0x1001882c
char g_strCannonstotal[13];
// GLOBAL: RANSACK 0x1001883c
char g_strFormatInt_28[3];
// GLOBAL: RANSACK 0x10018840
char g_strBuyprice[9];
// GLOBAL: RANSACK 0x1001884c
char g_strFormatInt_29[3];
// GLOBAL: RANSACK 0x10018850
char g_strSellprice[10];
// GLOBAL: RANSACK 0x1001885c
char g_strFormatInt_30[3];
// GLOBAL: RANSACK 0x10018860
char g_strWeaponType[12];
// GLOBAL: RANSACK 0x1001886c
char g_strFormatInt3_14[9];
// GLOBAL: RANSACK 0x10018878
char g_strDeckcannons[12];
// GLOBAL: RANSACK 0x10018884
char g_strFilename[9];
// GLOBAL: RANSACK 0x10018890
char g_strResourceWorldsCannonsIdf[28];
// GLOBAL: RANSACK 0x100188ac
char g_strName_2[5];
// GLOBAL: RANSACK 0x100188b4
char g_strFilename_2[9];
// GLOBAL: RANSACK 0x100188c0
char g_strFormatInt_31[3];
// GLOBAL: RANSACK 0x100188c4
char g_strFirerange[10];
// GLOBAL: RANSACK 0x100188d4
char g_strDamage[7];
// GLOBAL: RANSACK 0x100188dc
char g_strFormatInt_32[3];
// GLOBAL: RANSACK 0x100188e0
char g_strReloadtime[11];
// GLOBAL: RANSACK 0x100188ec
char g_strFormatInt_33[3];
// GLOBAL: RANSACK 0x100188f0
char g_strWeight[7];
// GLOBAL: RANSACK 0x100188f8
char g_strFormatInt_34[3];
// GLOBAL: RANSACK 0x100188fc
char g_strPrice[6];
// GLOBAL: RANSACK 0x10018904
char g_strFormatInt5_2[15];
// GLOBAL: RANSACK 0x10018914
char g_strParams[7];
// GLOBAL: RANSACK 0x1001891c
char g_strFilename_3[9];
// GLOBAL: RANSACK 0x10018928
char g_strResourceWorldsShellsIdf[27];
// GLOBAL: RANSACK 0x10018944
char g_strShelltypes[11];
// GLOBAL: RANSACK 0x10018950
char g_strFormatInt_35[3];
// GLOBAL: RANSACK 0x10018954
char g_strClass_3[6];
// GLOBAL: RANSACK 0x1001895c
char g_strShellD[8];
// GLOBAL: RANSACK 0x10018964
char g_strFormatInt_36[3];
// GLOBAL: RANSACK 0x10018968
char g_strHull[5];
// GLOBAL: RANSACK 0x10018970
char g_strFormatInt_37[3];
// GLOBAL: RANSACK 0x10018974
char g_strRigging[8];
// GLOBAL: RANSACK 0x1001897c
char g_strFormatInt_38[3];
// GLOBAL: RANSACK 0x10018980
char g_strCrew[5];
// GLOBAL: RANSACK 0x10018988
char g_strFormatInt_39[3];
// GLOBAL: RANSACK 0x1001898c
char g_strWeight_2[7];
// GLOBAL: RANSACK 0x10018994
char g_strFormatInt_40[3];
// GLOBAL: RANSACK 0x10018998
char g_strBuy[4];
// GLOBAL: RANSACK 0x1001899c
char g_strFormatInt_41[3];
// GLOBAL: RANSACK 0x100189a0
char g_strSell[5];
// GLOBAL: RANSACK 0x100189a8
char g_strFormatInt_42[3];
// GLOBAL: RANSACK 0x100189ac
char g_strRangeadjust[12];
// GLOBAL: RANSACK 0x100189b8
char g_strFilename_4[9];
// GLOBAL: RANSACK 0x100189c4
char g_strResourceWorldsNationsIdf[28];
// GLOBAL: RANSACK 0x100189e0
char g_strName_3[5];
// GLOBAL: RANSACK 0x100189e8
char g_strFilename_5[9];
// GLOBAL: RANSACK 0x100189f4
char g_strText[5];
// GLOBAL: RANSACK 0x100189fc
char g_strMusic[6];
// GLOBAL: RANSACK 0x10018a04
char g_strResourceWorldsCrewIdf[25];
// GLOBAL: RANSACK 0x10018a20
char g_strCrewtypes[10];
// GLOBAL: RANSACK 0x10018a2c
char g_strFormatInt_43[3];
// GLOBAL: RANSACK 0x10018a30
char g_strClass_4[6];
// GLOBAL: RANSACK 0x10018a38
char g_strCrewD[7];
// GLOBAL: RANSACK 0x10018a40
char g_strFormatInt_44[3];
// GLOBAL: RANSACK 0x10018a44
char g_strBuy_2[4];
// GLOBAL: RANSACK 0x10018a48
char g_strResourceWorldsOfficerIdf[28];
// GLOBAL: RANSACK 0x10018a64
char g_strName_4[5];
// GLOBAL: RANSACK 0x10018a6c
char g_strFormatInt_45[3];
// GLOBAL: RANSACK 0x10018a70
char g_strClass_5[6];
// GLOBAL: RANSACK 0x10018a78
char g_strFormatInt_46[3];
// GLOBAL: RANSACK 0x10018a7c
char g_strShipclass[10];
// GLOBAL: RANSACK 0x10018a88
char g_strFormatInt_47[3];
// GLOBAL: RANSACK 0x10018a8c
char g_strGradation[10];
// GLOBAL: RANSACK 0x10018a98
char g_strFormatInt_48[3];
// GLOBAL: RANSACK 0x10018a9c
char g_strMin[4];
// GLOBAL: RANSACK 0x10018aa0
char g_strFormatInt_49[3];
// GLOBAL: RANSACK 0x10018aa4
char g_strMax[4];
// GLOBAL: RANSACK 0x10018aa8
char g_strFormatInt_50[3];
// GLOBAL: RANSACK 0x10018aac
char g_strSalary[7];
// GLOBAL: RANSACK 0x10018ab4
char g_strText_2[5];
// GLOBAL: RANSACK 0x10018abc
char g_strNoExitsText[14];
// GLOBAL: RANSACK 0x10018acc
char g_strFormatStr_5[3];
// GLOBAL: RANSACK 0x10018ad0
char g_strFilename_6[9];
// GLOBAL: RANSACK 0x10018adc
char g_strZero[2];
// GLOBAL: RANSACK 0x10018ae0
char g_strResourceWorldsItemsIdf[26];
// GLOBAL: RANSACK 0x10018afc
char g_strName_5[5];
// GLOBAL: RANSACK 0x10018b04
char g_strFilename_7[9];
// GLOBAL: RANSACK 0x10018b10
char g_strFormatStr_6[3];
// GLOBAL: RANSACK 0x10018b14
char g_strDescription[12];
// GLOBAL: RANSACK 0x10018b20
char g_strFormatStr_7[3];
// GLOBAL: RANSACK 0x10018b24
char g_strResourceWorldsSkillsIdf[27];
// GLOBAL: RANSACK 0x10018b40
char g_strName_6[5];
// GLOBAL: RANSACK 0x10018b48
char g_strFormatStr_8[3];
// GLOBAL: RANSACK 0x10018b4c
char g_strFilename_8[9];
// GLOBAL: RANSACK 0x10018b58
char g_strFormatInt_51[3];
// GLOBAL: RANSACK 0x10018b5c
char g_strUpgradePerPoint[18];
// GLOBAL: RANSACK 0x10018b70
char g_strFormatInt_52[3];
// GLOBAL: RANSACK 0x10018b74
char g_strMinValue[10];
// GLOBAL: RANSACK 0x10018b80
char g_strFormatInt_53[3];
// GLOBAL: RANSACK 0x10018b84
char g_strMaxValue[10];
// GLOBAL: RANSACK 0x10018b90
char g_strFormatStr_9[3];
// GLOBAL: RANSACK 0x10018b94
char g_strText_3[5];
// GLOBAL: RANSACK 0x10018b9c
char g_strResourceWorldsIslandsXIdf[30];
// GLOBAL: RANSACK 0x10018bbc
char g_strName_7[5];
// GLOBAL: RANSACK 0x10018bc4
char g_strClass_6[6];
// GLOBAL: RANSACK 0x10018bcc
char g_strFormatInt_54[3];
// GLOBAL: RANSACK 0x10018bd0
char g_strMapCell[9];
// GLOBAL: RANSACK 0x10018bdc
char g_strFormatInt3_15[9];
// GLOBAL: RANSACK 0x10018be8
char g_strType_4[5];
// GLOBAL: RANSACK 0x10018bf0
char g_strTradeName[11];
// GLOBAL: RANSACK 0x10018bfc
char g_strTown[5];
// GLOBAL: RANSACK 0x10018c04
char g_strFormatInt_55[3];
// GLOBAL: RANSACK 0x10018c08
char g_strNation[7];
// GLOBAL: RANSACK 0x10018c10
char g_strErrorCheckShipsIdf[24];
// GLOBAL: RANSACK 0x10018c28
char g_strErrorCheckCannonsIdf[26];
// GLOBAL: RANSACK 0x10018c44
char g_strErrorCheckNationsIdf[26];
// GLOBAL: RANSACK 0x10018c60
char g_strErrorCheckOfficersIdf[27];
// GLOBAL: RANSACK 0x10018c7c
char g_strErrorCheckItemsIdf[24];
// GLOBAL: RANSACK 0x10018c94
char g_strErrorCheckSkillsIdf[25];
// GLOBAL: RANSACK 0x10018cb0
char g_strErrorCheckIslandsXIdf[28];
// GLOBAL: RANSACK 0x10018cd0
char g_strBackground_2[11];
// GLOBAL: RANSACK 0x10018cdc
char g_strShipExchange[13];
// GLOBAL: RANSACK 0x10018cec
char g_strEditHelp[9];
// GLOBAL: RANSACK 0x10018cf8
char g_strCommon_6[7];
// GLOBAL: RANSACK 0x10018d00
char g_strLbExit[8];
// GLOBAL: RANSACK 0x10018d08
char g_strTransfer[9];
// GLOBAL: RANSACK 0x10018d14
char g_strLbGoods[9];
// GLOBAL: RANSACK 0x10018d20
char g_strTransfer_2[9];
// GLOBAL: RANSACK 0x10018d2c
char g_strLbChangeShip[14];
// GLOBAL: RANSACK 0x10018d3c
char g_strShipExchange_2[13];
// GLOBAL: RANSACK 0x10018d4c
char g_strTitle0[7];
// GLOBAL: RANSACK 0x10018d54
char g_strShipExchange_3[13];
// GLOBAL: RANSACK 0x10018d64
char g_strVignetteMain[14];
// GLOBAL: RANSACK 0x10018d74
char g_strCommon_7[7];
// GLOBAL: RANSACK 0x10018d7c
char g_strVignette0[10];
// GLOBAL: RANSACK 0x10018d88
char g_strShipExchange_4[13];
// GLOBAL: RANSACK 0x10018d98
char g_strVignette1[10];
// GLOBAL: RANSACK 0x10018da4
char g_strShipExchange_5[13];
// GLOBAL: RANSACK 0x10018db4
char g_strVignetteDesc[14];
// GLOBAL: RANSACK 0x10018dc4
char g_strCommon_8[7];
// GLOBAL: RANSACK 0x10018dcc
char g_strTitleD[8];
// GLOBAL: RANSACK 0x10018dd4
char g_strShipExchange_6[13];
// GLOBAL: RANSACK 0x10018de4
char g_strLbCurrentShip[15];
// GLOBAL: RANSACK 0x10018df4
char g_strShipExchange_7[13];
// GLOBAL: RANSACK 0x10018e04
char g_strLbTargetShip[14];
// GLOBAL: RANSACK 0x10018e14
char g_strShipExchange_8[13];
// GLOBAL: RANSACK 0x10018e24
char g_strLbTakePrize[13];
// GLOBAL: RANSACK 0x10018e34
char g_strShipExchange_9[13];
// GLOBAL: RANSACK 0x10018e44
char g_strLbDescUp[10];
// GLOBAL: RANSACK 0x10018e50
char g_strShipExchange_10[13];
// GLOBAL: RANSACK 0x10018e60
char g_strLbDescDown[12];
// GLOBAL: RANSACK 0x10018e6c
char g_strShipExchange_11[13];
// GLOBAL: RANSACK 0x10018e7c
char g_strEditCenterSType[16];
// GLOBAL: RANSACK 0x10018e8c
char g_strShipExchange_12[13];
// GLOBAL: RANSACK 0x10018e9c
char g_strEditCenterSName[16];
// GLOBAL: RANSACK 0x10018eac
char g_strShipExchange_13[13];
// GLOBAL: RANSACK 0x10018ebc
char g_strRamka[6];
// GLOBAL: RANSACK 0x10018ec4
char g_strShipExchange_14[13];
// GLOBAL: RANSACK 0x10018ed4
char g_strEditChar[9];
// GLOBAL: RANSACK 0x10018ee0
char g_strShipExchange_15[13];
// GLOBAL: RANSACK 0x10018ef0
char g_strEditDesc[9];
// GLOBAL: RANSACK 0x10018efc
char g_strShipExchange_16[13];
// GLOBAL: RANSACK 0x10018f0c
char g_strSShipD[9];
// GLOBAL: RANSACK 0x10018f18
char g_strShipExchange_17[13];
// GLOBAL: RANSACK 0x10018f28
char g_strSRect[7];
// GLOBAL: RANSACK 0x10018f30
char g_strShipExchange_18[13];
// GLOBAL: RANSACK 0x10018f40
char g_strSType[7];
// GLOBAL: RANSACK 0x10018f48
char g_strShipExchange_19[13];
// GLOBAL: RANSACK 0x10018f58
char g_strSClass[8];
// GLOBAL: RANSACK 0x10018f60
char g_strShipExchange_20[13];
// GLOBAL: RANSACK 0x10018f70
char g_strSHitpoints[12];
// GLOBAL: RANSACK 0x10018f7c
char g_strShipExchange_21[13];
// GLOBAL: RANSACK 0x10018f8c
char g_strSSpeedrate[12];
// GLOBAL: RANSACK 0x10018f98
char g_strShipExchange_22[13];
// GLOBAL: RANSACK 0x10018fa8
char g_strSTurnrate[11];
// GLOBAL: RANSACK 0x10018fb4
char g_strShipExchange_23[13];
// GLOBAL: RANSACK 0x10018fc4
char g_strSMaxcrew[10];
// GLOBAL: RANSACK 0x10018fd0
char g_strShipExchange_24[13];
// GLOBAL: RANSACK 0x10018fe0
char g_strSMincrew[10];
// GLOBAL: RANSACK 0x10018fec
char g_strShipExchange_25[13];
// GLOBAL: RANSACK 0x10018ffc
char g_strSCapacity[11];
// GLOBAL: RANSACK 0x10019008
char g_strShipExchange_26[13];
// GLOBAL: RANSACK 0x10019018
char g_strSGunports[11];
// GLOBAL: RANSACK 0x10019024
char g_strShipExchange_27[13];
// GLOBAL: RANSACK 0x10019034
char g_strSWeight[9];
// GLOBAL: RANSACK 0x10019040
char g_strShipExchange_28[13];
// GLOBAL: RANSACK 0x10019050
char g_strSHull[7];
// GLOBAL: RANSACK 0x10019058
char g_strShipExchange_29[13];
// GLOBAL: RANSACK 0x10019068
char g_strSRig[6];
// GLOBAL: RANSACK 0x10019070
char g_strShipExchange_30[13];
// GLOBAL: RANSACK 0x10019080
char g_strSShipTypeName[15];
// GLOBAL: RANSACK 0x10019090
char g_strShipExchange_31[13];
// GLOBAL: RANSACK 0x100190a0
char g_strTGold[7];
// GLOBAL: RANSACK 0x100190a8
char g_strShipExchange_32[13];
// GLOBAL: RANSACK 0x100190b8
char g_strResourceTextsGoodsShipsNme[37];
// GLOBAL: RANSACK 0x100190e0
char g_strResourceTextsGoodsShipsTxt[37];
// GLOBAL: RANSACK 0x10019108
char g_strEditHullPercent[16];
// GLOBAL: RANSACK 0x10019118
char g_strShipExchange_33[13];
// GLOBAL: RANSACK 0x10019128
char g_strEditRigPercent[15];
// GLOBAL: RANSACK 0x10019138
char g_strShipExchange_34[13];
// GLOBAL: RANSACK 0x10019148
char g_strEditHullHP[11];
// GLOBAL: RANSACK 0x10019154
char g_strShipExchange_35[13];
// GLOBAL: RANSACK 0x10019164
char g_strEditRigHP[10];
// GLOBAL: RANSACK 0x10019170
char g_strShipExchange_36[13];
// GLOBAL: RANSACK 0x10019180
char g_strEditHullRepair[15];
// GLOBAL: RANSACK 0x10019190
char g_strShipExchange_37[13];
// GLOBAL: RANSACK 0x100191a0
char g_strEditRigRepair[14];
// GLOBAL: RANSACK 0x100191b0
char g_strShipExchange_38[13];
// GLOBAL: RANSACK 0x100191c0
char g_strEditHullUpgrade[16];
// GLOBAL: RANSACK 0x100191d0
char g_strShipExchange_39[13];
// GLOBAL: RANSACK 0x100191e0
char g_strEditHullPercent1[17];
// GLOBAL: RANSACK 0x100191f4
char g_strShipExchange_40[13];
// GLOBAL: RANSACK 0x10019204
char g_strEditRigPercent1[16];
// GLOBAL: RANSACK 0x10019214
char g_strShipExchange_41[13];
// GLOBAL: RANSACK 0x10019224
char g_strEditHullHP1[12];
// GLOBAL: RANSACK 0x10019230
char g_strShipExchange_42[13];
// GLOBAL: RANSACK 0x10019240
char g_strEditRigHP1[11];
// GLOBAL: RANSACK 0x1001924c
char g_strShipExchange_43[13];
// GLOBAL: RANSACK 0x1001925c
char g_strEditHullRepair1[16];
// GLOBAL: RANSACK 0x1001926c
char g_strShipExchange_44[13];
// GLOBAL: RANSACK 0x1001927c
char g_strEditRigRepair1[15];
// GLOBAL: RANSACK 0x1001928c
char g_strShipExchange_45[13];
// GLOBAL: RANSACK 0x1001929c
char g_strEditHullUpgrade1[17];
// GLOBAL: RANSACK 0x100192b0
char g_strShipExchange_46[13];
// GLOBAL: RANSACK 0x100192c0
char g_strRansackChangeButClass[24];
// GLOBAL: RANSACK 0x100192d8
char g_strRanShipBuyButClass[22];
// GLOBAL: RANSACK 0x100192f0
char g_strRanSackGetShipButSkills[25];
// GLOBAL: RANSACK 0x1001930c
char g_strRanShipPrizeButCrew[23];
// GLOBAL: RANSACK 0x10019324
char g_strShipspriteRect[16];
// GLOBAL: RANSACK 0x10019334
char g_strShipExchange_47[13];
// GLOBAL: RANSACK 0x10019344
char g_strGoodsShipsSLgTga[22];
// GLOBAL: RANSACK 0x1001935c
char g_strFormatStr_10[3];
// GLOBAL: RANSACK 0x10019360
char g_strFormatInt_56[3];
// GLOBAL: RANSACK 0x10019364
char g_strFormatInt_57[3];
// GLOBAL: RANSACK 0x10019368
char g_strFormatFloat1[5];
// GLOBAL: RANSACK 0x10019370
char g_strFormatFloat1_2[5];
// GLOBAL: RANSACK 0x10019378
char g_strFormatInt_58[3];
// GLOBAL: RANSACK 0x1001937c
char g_strFormatInt_59[3];
// GLOBAL: RANSACK 0x10019380
char g_strFormatInt_60[3];
// GLOBAL: RANSACK 0x10019384
char g_strFormatInt_61[3];
// GLOBAL: RANSACK 0x10019388
char g_strFormatStr_11[3];
// GLOBAL: RANSACK 0x1001938c
char g_strRanShipHp[12];
// GLOBAL: RANSACK 0x10019398
char g_strFormatFloat0Pct[7];
// GLOBAL: RANSACK 0x100193a0
char g_strFormatFloat0Pct_2[7];
// GLOBAL: RANSACK 0x100193a8
char g_strFormatParenIntIntStr[11];
// GLOBAL: RANSACK 0x100193b4
char g_strFormatParenIntIntStr_2[11];
// GLOBAL: RANSACK 0x100193c0
char g_strSHullRepair0[14];
// GLOBAL: RANSACK 0x100193d0
char g_strShipExchange_48[13];
// GLOBAL: RANSACK 0x100193e0
char g_strSHullRepair1[14];
// GLOBAL: RANSACK 0x100193f0
char g_strShipExchange_49[13];
// GLOBAL: RANSACK 0x10019400
char g_strSRigRepair0[13];
// GLOBAL: RANSACK 0x10019410
char g_strShipExchange_50[13];
// GLOBAL: RANSACK 0x10019420
char g_strSRigRepair1[13];
// GLOBAL: RANSACK 0x10019430
char g_strShipExchange_51[13];
// GLOBAL: RANSACK 0x10019440
char g_strL[2];
// GLOBAL: RANSACK 0x10019444
char g_strNavigator[10];
// GLOBAL: RANSACK 0x10019450
char g_strS[2];
// GLOBAL: RANSACK 0x10019454
char g_strLl_2[3];
// GLOBAL: RANSACK 0x10019458
char g_strCameraFollow[14];
// GLOBAL: RANSACK 0x10019468
char g_strLl_3[3];
// GLOBAL: RANSACK 0x1001946c
char g_strCameraFollow_2[14];
// GLOBAL: RANSACK 0x1001947c
char g_strSquadControl[14];
// GLOBAL: RANSACK 0x1001948c
char g_strSquadControl_2[14];
// GLOBAL: RANSACK 0x1001949c
char g_strABCD_2[5];
// GLOBAL: RANSACK 0x100194a4
char g_strFormatStr_12[3];
// GLOBAL: RANSACK 0x100194a8
char g_strBackground_3[11];
// GLOBAL: RANSACK 0x100194b4
char g_strTransfer_3[9];
// GLOBAL: RANSACK 0x100194c0
char g_strTitle0_2[7];
// GLOBAL: RANSACK 0x100194c8
char g_strTransfer_4[9];
// GLOBAL: RANSACK 0x100194d4
char g_strTitleD_2[8];
// GLOBAL: RANSACK 0x100194dc
char g_strTransfer_5[9];
// GLOBAL: RANSACK 0x100194e8
char g_strLbWOnboard[12];
// GLOBAL: RANSACK 0x100194f4
char g_strTransfer_6[9];
// GLOBAL: RANSACK 0x10019500
char g_strLbWAllowed[12];
// GLOBAL: RANSACK 0x1001950c
char g_strTransfer_7[9];
// GLOBAL: RANSACK 0x10019518
char g_strLbExit_2[8];
// GLOBAL: RANSACK 0x10019520
char g_strTransfer_8[9];
// GLOBAL: RANSACK 0x1001952c
char g_strLbLeft[8];
// GLOBAL: RANSACK 0x10019534
char g_strTransfer_9[9];
// GLOBAL: RANSACK 0x10019540
char g_strLbRight[9];
// GLOBAL: RANSACK 0x1001954c
char g_strTransfer_10[9];
// GLOBAL: RANSACK 0x10019558
char g_strLbShips[9];
// GLOBAL: RANSACK 0x10019564
char g_strTransfer_11[9];
// GLOBAL: RANSACK 0x10019570
char g_strLbLoadAll[11];
// GLOBAL: RANSACK 0x1001957c
char g_strTransfer_12[9];
// GLOBAL: RANSACK 0x10019588
char g_strLbTovarUp[11];
// GLOBAL: RANSACK 0x10019594
char g_strTransfer_13[9];
// GLOBAL: RANSACK 0x100195a0
char g_strLbTovarDown[13];
// GLOBAL: RANSACK 0x100195b0
char g_strTransfer_14[9];
// GLOBAL: RANSACK 0x100195bc
char g_strLbTovarUp1[12];
// GLOBAL: RANSACK 0x100195c8
char g_strTransfer_15[9];
// GLOBAL: RANSACK 0x100195d4
char g_strLbTovarDown1[14];
// GLOBAL: RANSACK 0x100195e4
char g_strTransfer_16[9];
// GLOBAL: RANSACK 0x100195f0
char g_strEditDesc_2[9];
// GLOBAL: RANSACK 0x100195fc
char g_strTransfer_17[9];
// GLOBAL: RANSACK 0x10019608
char g_strEditChars[10];
// GLOBAL: RANSACK 0x10019614
char g_strTransfer_18[9];
// GLOBAL: RANSACK 0x10019620
char g_strEditOurMoney[13];
// GLOBAL: RANSACK 0x10019630
char g_strTransfer_19[9];
// GLOBAL: RANSACK 0x1001963c
char g_strEditOurWeight[14];
// GLOBAL: RANSACK 0x1001964c
char g_strTransfer_20[9];
// GLOBAL: RANSACK 0x10019658
char g_strEditOurCapacity[16];
// GLOBAL: RANSACK 0x10019668
char g_strTransfer_21[9];
// GLOBAL: RANSACK 0x10019674
char g_strEditEnemyWeight[16];
// GLOBAL: RANSACK 0x10019684
char g_strTransfer_22[9];
// GLOBAL: RANSACK 0x10019690
char g_strEditEnemyCapacity[18];
// GLOBAL: RANSACK 0x100196a4
char g_strTransfer_23[9];
// GLOBAL: RANSACK 0x100196b0
char g_strRamka_2[6];
// GLOBAL: RANSACK 0x100196b8
char g_strTransfer_24[9];
// GLOBAL: RANSACK 0x100196c4
char g_strRamkaTavern[13];
// GLOBAL: RANSACK 0x100196d4
char g_strTransfer_25[9];
// GLOBAL: RANSACK 0x100196e0
char g_strRamkaShip[11];
// GLOBAL: RANSACK 0x100196ec
char g_strTransfer_26[9];
// GLOBAL: RANSACK 0x100196f8
char g_strRectTovar[11];
// GLOBAL: RANSACK 0x10019704
char g_strTransfer_27[9];
// GLOBAL: RANSACK 0x10019710
char g_strEditShipTovars[15];
// GLOBAL: RANSACK 0x10019720
char g_strTransfer_28[9];
// GLOBAL: RANSACK 0x1001972c
char g_strEditShopTovars[15];
// GLOBAL: RANSACK 0x1001973c
char g_strTransfer_29[9];
// GLOBAL: RANSACK 0x10019748
char g_strFormatInt_62[3];
// GLOBAL: RANSACK 0x1001974c
char g_strPShipTovarName[16];
// GLOBAL: RANSACK 0x1001975c
char g_strTransfer_30[9];
// GLOBAL: RANSACK 0x10019768
char g_strFormatInt_63[3];
// GLOBAL: RANSACK 0x1001976c
char g_strPShipTovarName1[17];
// GLOBAL: RANSACK 0x10019780
char g_strTransfer_31[9];
// GLOBAL: RANSACK 0x1001978c
char g_strFormatInt_64[3];
// GLOBAL: RANSACK 0x10019790
char g_strPShipPrice[12];
// GLOBAL: RANSACK 0x1001979c
char g_strTransfer_32[9];
// GLOBAL: RANSACK 0x100197a8
char g_strFormatInt_65[3];
// GLOBAL: RANSACK 0x100197ac
char g_strPShipOnBoard[14];
// GLOBAL: RANSACK 0x100197bc
char g_strTransfer_33[9];
// GLOBAL: RANSACK 0x100197c8
char g_strFormatInt_66[3];
// GLOBAL: RANSACK 0x100197cc
char g_strPShopStore[12];
// GLOBAL: RANSACK 0x100197d8
char g_strTransfer_34[9];
// GLOBAL: RANSACK 0x100197e4
char g_strFormatInt_67[3];
// GLOBAL: RANSACK 0x100197e8
char g_strPShopBuyPrice[15];
// GLOBAL: RANSACK 0x100197f8
char g_strTransfer_35[9];
// GLOBAL: RANSACK 0x10019804
char g_strFormatInt_68[3];
// GLOBAL: RANSACK 0x10019808
char g_strPShopBalance[14];
// GLOBAL: RANSACK 0x10019818
char g_strTransfer_36[9];
// GLOBAL: RANSACK 0x10019824
char g_strRansackMoneyFound[20];
// GLOBAL: RANSACK 0x10019838
char g_strRansackItemFound[19];
// GLOBAL: RANSACK 0x1001984c
char g_strRansackMoreItemFound[23];
// GLOBAL: RANSACK 0x10019864
char g_strResourceWorldsGoodsIdf[26];
// GLOBAL: RANSACK 0x10019880
char g_strResourceWorldsIslandsXIdf_2[30];
// GLOBAL: RANSACK 0x100198a0
char g_strName_8[5];
// GLOBAL: RANSACK 0x100198a8
char g_strType_5[5];
// GLOBAL: RANSACK 0x100198b0
char g_strName_9[5];
// GLOBAL: RANSACK 0x100198b8
char g_strFilename_9[9];
// GLOBAL: RANSACK 0x100198c4
char g_strResourceTextsGoodsGoodsTxt[37];
// GLOBAL: RANSACK 0x100198ec
char g_strGoodsGoodsS64Tga[21];
// GLOBAL: RANSACK 0x10019904
char g_strFormatInt_69[3];
// GLOBAL: RANSACK 0x10019908
char g_strClass_7[6];
// GLOBAL: RANSACK 0x10019910
char g_strResourceTextsGoodsGoodsNme[37];
// GLOBAL: RANSACK 0x10019938
char g_strFormatInt_70[3];
// GLOBAL: RANSACK 0x1001993c
char g_strPrice_2[6];
// GLOBAL: RANSACK 0x10019944
char g_strFormatInt_71[3];
// GLOBAL: RANSACK 0x10019948
char g_strType_6[5];
// GLOBAL: RANSACK 0x10019950
char g_strFormatInt5_3[15];
// GLOBAL: RANSACK 0x10019960
char g_strParams_2[7];
// GLOBAL: RANSACK 0x10019968
char g_strFormatInt_72[3];
// GLOBAL: RANSACK 0x1001996c
char g_strWeight_3[7];
// GLOBAL: RANSACK 0x10019974
char g_strScrollTovar[13];
// GLOBAL: RANSACK 0x10019984
char g_strTransfer_37[9];
// GLOBAL: RANSACK 0x10019990
char g_strEditShipName[13];
// GLOBAL: RANSACK 0x100199a0
char g_strTransfer_38[9];
// GLOBAL: RANSACK 0x100199ac
char g_strEditShopName[13];
// GLOBAL: RANSACK 0x100199bc
char g_strTransfer_39[9];
// GLOBAL: RANSACK 0x100199c8
char g_strEditShipSName[14];
// GLOBAL: RANSACK 0x100199d8
char g_strTransfer_40[9];
// GLOBAL: RANSACK 0x100199e4
char g_strEditShopSName[14];
// GLOBAL: RANSACK 0x100199f4
char g_strTransfer_41[9];
// GLOBAL: RANSACK 0x10019a00
char g_strRect0[7];
// GLOBAL: RANSACK 0x10019a08
char g_strTransfer_42[9];
// GLOBAL: RANSACK 0x10019a14
char g_strRect1[7];
// GLOBAL: RANSACK 0x10019a1c
char g_strTransfer_43[9];
// GLOBAL: RANSACK 0x10019a28
char g_strFormatTD[5];
// GLOBAL: RANSACK 0x10019a30
char g_strTransfer_44[9];
// GLOBAL: RANSACK 0x10019a3c
char g_strResourceTextsGoodsShipsNme_2[37];
// GLOBAL: RANSACK 0x10019a64
char g_strResourceTextsGoodsShipsNme_3[37];
// GLOBAL: RANSACK 0x10019a94
char g_strWICKED[7];
// GLOBAL: RANSACK 0x10019a9c
char g_strFormatInt_73[3];
// GLOBAL: RANSACK 0x10019aa0
char g_strFormatInt_74[3];
// GLOBAL: RANSACK 0x10019aa4
char g_strDigits[7];
// GLOBAL: RANSACK 0x10019aac
char g_strFormatInt_75[3];
// GLOBAL: RANSACK 0x10019ab0
char g_strFormatInt_76[3];
// GLOBAL: RANSACK 0x10019ab4
char g_strWICKED_2[7];
// GLOBAL: RANSACK 0x10019abc
char g_strFormatInt_77[3];
// GLOBAL: RANSACK 0x10019ac0
char g_strFormatInt_78[3];
// GLOBAL: RANSACK 0x10019ac4
char g_strABCD_3[5];
// GLOBAL: RANSACK 0x10019acc
char g_strFormatStr_13[3];
// GLOBAL: RANSACK 0x10019ad0
char g_strABCD_4[5];
// GLOBAL: RANSACK 0x10019ad8
char g_strFormatStr_14[3];
// GLOBAL: RANSACK 0x10019adc
char g_strABCD_5[5];
// GLOBAL: RANSACK 0x10019ae4
char g_strFormatStr_15[3];
// GLOBAL: RANSACK 0x10019ae8
char g_strClick[6];
// GLOBAL: RANSACK 0x10019af0
char g_strABCD_6[5];
// GLOBAL: RANSACK 0x10019af8
char g_strPunctuationChars[17];
// GLOBAL: RANSACK 0x10019b0c
char g_strFormatInt_79[3];
// GLOBAL: RANSACK 0x10019b14
char g_strResourceTextsIniInterfaceIni[36];
// GLOBAL: RANSACK 0x10019b38
char g_strHash[2];
// GLOBAL: RANSACK 0x10019b40
char g_strIniAppName[5];
// GLOBAL: RANSACK 0x10019b48
char g_strHash_2[2];
// GLOBAL: RANSACK 0x10019b4c
char g_strFormatHashStrHash[5];
// GLOBAL: RANSACK 0x10019b54
char g_strFormatHashStrHash_2[5];
// GLOBAL: RANSACK 0x10019b5c
char g_strAt[2];
// GLOBAL: RANSACK 0x10019b84
char g_strFormatInt4_3[12];
// GLOBAL: RANSACK 0x10019b90
char g_strFormatInt4Str[15];
// GLOBAL: RANSACK 0x10019ba0
char g_strFormatInt2_6[6];
// GLOBAL: RANSACK 0x10019ba8
char g_strFormatInt_80[3];
// GLOBAL: RANSACK 0x10019bac
char g_strErrorNewfontApiApi2dNull[39];
// GLOBAL: RANSACK 0x10019bd4
char g_strResourceIni[14];
// GLOBAL: RANSACK 0x10019be4
char g_strFontsIni[10];
// GLOBAL: RANSACK 0x10019bf0
char g_strFormatFontSpec[12];
// GLOBAL: RANSACK 0x10019bfc
char g_strBoldFontName[8];
// GLOBAL: RANSACK 0x10019c34
char g_strReadMode[2];
// GLOBAL: RANSACK 0x10019c3c
char g_strFormatStr2[5];
// GLOBAL: RANSACK 0x10019c44
char g_strFormatStr2_2[5];
// GLOBAL: RANSACK 0x10019c4c
char g_strReadBinaryMode[3];
// GLOBAL: RANSACK 0x10019c50
char g_strWriteBinaryMode[4];
// GLOBAL: RANSACK 0x1003FDD4
void * __pRawDllMain;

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
// ?Update@RansackControl@@UAEXXZ

// FUNCTION: RANSACK 0x10001690 SYMBOL
// ??1RansackWindow@@QAE@XZ

// FUNCTION: RANSACK 0x100016d0 SYMBOL
// ?Create@RansackWindow@@UAEHXZ

// FUNCTION: RANSACK 0x100018c0 SYMBOL
// ?Show@RansackWindow@@UAEXXZ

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
// ?OpenDialog@RansackWindow@@QAEXHPADHHH@Z

// FUNCTION: RANSACK 0x10001ef0 SYMBOL
// ?RansackWindowButtonNotify@@YIHPAVRansackButton@@PAVRansackWindow@@@Z

// FUNCTION: RANSACK 0x10002010 SYMBOL
// ?RansackWindowEditNotify@@YIHPAVRansackTextPanel@@PAVRansackWindow@@@Z

// FUNCTION: RANSACK 0x10002160 SYMBOL
// ?Init@Entity@@UAEKPAX@Z

// FUNCTION: RANSACK 0x10002170 SYMBOL
// ?ProcessMessage@Entity@@UAEKPAE@Z

// FUNCTION: RANSACK 0x10002180 SYMBOL
// ?CreateState@Entity@@UAEKKK@Z

// FUNCTION: RANSACK 0x10002190 SYMBOL
// ?ProcessMessage@Entity@@UAEKKKK@Z

// FUNCTION: RANSACK 0x100021a0 SYMBOL
// ??_GEntity@@UAEPAXI@Z

// FUNCTION: RANSACK 0x100021c0 SYMBOL
// ?AddShip@RANSACK_FLEET_OVERLAY@@QAEHPAX@Z

// FUNCTION: RANSACK 0x10002280 SYMBOL
// ?RemoveSlot@RANSACK_FLEET_OVERLAY@@QAEHPAX@Z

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
// ?RansackLoadLayoutRect@@YIXPBD0HHHHPAUtagRECT@@@Z

// FUNCTION: RANSACK 0x10002b70 SYMBOL
// ?RansackSwitchScreen@@YIHH@Z

// FUNCTION: RANSACK 0x10002ba0 SYMBOL
// ?Execute@RansackEntity@@UAEKK@Z

// FUNCTION: RANSACK 0x10002dd0 SYMBOL
// ?Realize@RansackEntity@@UAEJKJ@Z

// FUNCTION: RANSACK 0x10002e50 SYMBOL
// ?ProcessMessage@RansackEntity@@UAEKPAE@Z

// FUNCTION: RANSACK 0x10002f80 SYMBOL
// ?ProcessMessage@RansackEntity@@UAEKKKK@Z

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
// ?RansackFindShipIndex@@YIHPBX@Z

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
// ?Show@RansackShipExchange@@UAEXXZ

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
// ?RansackShipExchangeButtonNotify@@YIXPAVRansackButton@@PAVRansackShipExchange@@@Z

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
// ?Show@RansackTransfer@@UAEXXZ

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
// ?AdjustItem@RansackTransfer@@QAEXHH@Z

// FUNCTION: RANSACK 0x1000a170 SYMBOL
// ?RansackTransferButtonNotify@@YIXPAVRansackButton@@PAVRansackTransfer@@@Z

// FUNCTION: RANSACK 0x1000a3d0 SYMBOL
// ?RansackTransferEditNotify@@YIHPAVRansackTextPanel@@PAVRansackTransfer@@@Z

// FUNCTION: RANSACK 0x1000a520 SYMBOL
// ?RansackTransferShipDescNotify@@YIHPAVRansackTextPanel@@PAVRansackTransfer@@@Z

// FUNCTION: RANSACK 0x1000a660 SYMBOL
// ?RansackTransferShopDescNotify@@YIHPAVRansackTextPanel@@PAVRansackTransfer@@@Z

// FUNCTION: RANSACK 0x1000a7a0 SYMBOL
// ?Update@RansackEditBox@@UAEXXZ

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
// ?SetActive@RansackControl@@UAEXH@Z

// FUNCTION: RANSACK 0x1000a970 SYMBOL
// ?PointInRect@RansackControl@@UAEHPAUtagRECT@@0@Z

// FUNCTION: RANSACK 0x1000a9b0 SYMBOL
// ?SetSize@RansackControl@@UAEHH@Z

// FUNCTION: RANSACK 0x1000a9c0 SYMBOL
// ?OffsetPosition@RansackControl@@UAEHHH@Z

// FUNCTION: RANSACK 0x1000aa00 SYMBOL
// ??0RansackButton@@QAE@PAX@Z

// FUNCTION: RANSACK 0x1000aa70 SYMBOL
// ?Setup@RansackButton@@QAEHHPAUtagRECT@@HHHH@Z

// FUNCTION: RANSACK 0x1000aac0 SYMBOL
// ?Update@RansackButton@@UAEXXZ

// FUNCTION: RANSACK 0x1000ab00 SYMBOL
// ?SetState@RansackButton@@QAEXH@Z

// FUNCTION: RANSACK 0x1000ab20 SYMBOL
// ?SetEnabledState@RansackButton@@QAEXH@Z

// FUNCTION: RANSACK 0x1000ab70 SYMBOL
// ?SetActive@RansackButton@@UAEXH@Z

// FUNCTION: RANSACK 0x1000aba0 SYMBOL
// ?PointInRect@RansackButton@@UAEHPAUtagRECT@@0@Z

// FUNCTION: RANSACK 0x1000abb0 SYMBOL
// ?Process@RansackButton@@UAEHPAUtagPOINT@@HHH@Z

// FUNCTION: RANSACK 0x1000af00 SYMBOL
// ??0RansackTextPanel@@QAE@XZ

// FUNCTION: RANSACK 0x1000af30 SYMBOL
// ??1RansackControl@@QAE@XZ

// FUNCTION: RANSACK 0x1000af40 SYMBOL
// ?Setup@RansackTextPanel@@QAEHHPAUtagRECT@@PBDHHHH@Z

// FUNCTION: RANSACK 0x1000b090 SYMBOL
// ?Layout@RansackTextPanel@@QAEHHPBDH@Z

// FUNCTION: RANSACK 0x1000b280 SYMBOL
// ?SetText@RansackTextPanel@@QAEXPAD@Z

// FUNCTION: RANSACK 0x1000b300 SYMBOL
// ?SetText@RansackTextPanel@@QAEXH@Z

// FUNCTION: RANSACK 0x1000b3c0 SYMBOL
// ?SetInputEnabled@RansackTextPanel@@QAEHH@Z

// FUNCTION: RANSACK 0x1000b3d0 SYMBOL
// ?Update@RansackTextPanel@@UAEXXZ

// FUNCTION: RANSACK 0x1000b520 SYMBOL
// ?SetActive@RansackTextPanel@@UAEXH@Z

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
// ?ResolveKey@RansackPath@@QAEXPADPBD@Z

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
// ??0Ransack2D@@QAE@PAVVAPI@@PAX@Z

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
// ??0RansackFont@@QAE@PAVVAPI@@PAVAPI2D@@@Z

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
// ?SetActive@RansackEditBox@@UAEXH@Z

// FUNCTION: RANSACK 0x1000deb0 SYMBOL
// ?UpdateScrollBar@RansackEditBox@@QAEXXZ

// FUNCTION: RANSACK 0x1000dfd0 SYMBOL
// ?SetPageSize@RansackEditBox@@QAEXH@Z

// FUNCTION: RANSACK 0x1000dff0 SYMBOL
// ?SetScrollPos@RansackEditBox@@QAEXH@Z

// FUNCTION: RANSACK 0x1000e070 SYMBOL
// ?SetScrollRange@RansackEditBox@@QAEXHHH@Z

// FUNCTION: RANSACK 0x1000e0d0 SYMBOL
// ?Process@RansackEditBox@@UAEHPAUtagPOINT@@HHH@Z

// FUNCTION: RANSACK 0x1000e0e0 SYMBOL
// ?RansackRegisterApi2D@@YIHPAVAPI2D@@@Z

// FUNCTION: RANSACK 0x1000e100 SYMBOL
// ?RansackSetCurrentSurface@@YIXK@Z

// FUNCTION: RANSACK 0x1000e110 SYMBOL
// ?RansackSetScale@@YGXMM@Z

// FUNCTION: RANSACK 0x1000e130 SYMBOL
// ?RansackFileExists@@YIHPBD@Z

// FUNCTION: RANSACK 0x1000e160 SYMBOL
// ?RansackBlitBackground@@YAHXZ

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
// ?RansackReadFile@@YIXPBDPAXI@Z

// FUNCTION: RANSACK 0x1000e5d0 SYMBOL
// ?RansackSplitToken@@YIPBDPBDPAD0@Z

// FUNCTION: RANSACK 0x1000e630 SYMBOL
// ?RansackClipScreenRects@@YIXPAUtagRECT@@0@Z

// FUNCTION: RANSACK 0x1000e780 SYMBOL
// ?RansackClipRects@@YIXPAUtagRECT@@00@Z

// FUNCTION: RANSACK 0x1000e900 SYMBOL
// ?RansackBlit@@YIXHHHH@Z

// FUNCTION: RANSACK 0x1000e990 SYMBOL
// ?RansackBlitImage@@YIXHHHHH@Z

// FUNCTION: RANSACK 0x1000ea20 SYMBOL
// ?RansackBlitRect@@YIXHHPAUtagRECT@@H@Z

// FUNCTION: RANSACK 0x1000ea80 SYMBOL
// ?RansackBlitRectOffset@@YIXHHPAUtagRECT@@HHH@Z

// FUNCTION: RANSACK 0x1000eaf0 SYMBOL
// ?RansackBlitScaled@@YIXHHPAUtagRECT@@HHH@Z

// FUNCTION: RANSACK 0x1000eb90 SYMBOL
// ?RansackBlitRects@@YIXHHPAUtagRECT@@0H@Z

// FUNCTION: RANSACK 0x1000ebd0 SYMBOL
// ??0RANSACK_UI_MANAGER@@QAE@XZ

// FUNCTION: RANSACK 0x1000ebf0 SYMBOL
// ?UiAdd@RANSACK_UI_MANAGER@@QAEXPAX@Z

// FUNCTION: RANSACK 0x1000ec70 SYMBOL
// ?UiRemove@RANSACK_UI_MANAGER@@QAEHPAX@Z

// FUNCTION: RANSACK 0x1000ecf0 SYMBOL
// ?UiUpdate@RANSACK_UI_MANAGER@@QAEHXZ

// FUNCTION: RANSACK 0x1000edd0 SYMBOL
// ?UiMouseMove@RANSACK_UI_MANAGER@@QAEHH@Z

// FUNCTION: RANSACK 0x1000eea0 SYMBOL
// ?UiNotify@RANSACK_UI_MANAGER@@QAEHH@Z

// FUNCTION: RANSACK 0x1000eee0 SYMBOL
// ?UiBringToFront@RANSACK_UI_MANAGER@@QAEXH@Z

// FUNCTION: RANSACK 0x1000ef50 SYMBOL
// ?UiDispatch@RANSACK_UI_MANAGER@@QAEHHHH@Z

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
