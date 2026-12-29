// reccmp catalogue for RANSACK (first pass, in progress).
// Nameref markers only: not compiled and in no project.
// Addresses are the reference image's.
//
// Audit documentation (non-marker evidence; see notes/ransack.md):
// UNCOVERED: 0x10001bb8 is the 40-byte switch case map for
// UI_DIALOG_WINDOW::Input (0x10001a10); table data, not a game body.
// The same switch table block starts at 0x10001ba1 (3-byte 0x90/0x8d4900
// alignment padding, 0x10001ba4 jump table of five 32-bit targets, 0x10001bb7
// is the last byte of the fifth pointer, 0x10001bb8 case map); the following
// 0x10001be0 is the real UI_DIALOG_WINDOW::OpenDialog body (marked below).
// UNCOVERED: 0x10002fa2 is the shared return-1 tail of RansackEntity::f5
// (0x10002F80, reference jz target); no separate source function.
// UNCOVERED: 0x10009d8b is the alignment gap before the RansackTransfer::Input
// switch table at 0x10009d8c; 0x10009da4 is the table case-map byte area.
// UNCOVERED: 0x1000adf0 is the CButton::Process switch jump table
// (0x1000abb0) and 0x1000ae04 is its switch case-map block; table data, not
// a game body.
// UNCOVERED: 0x1000b80d is the alignment gap before the CEdit
// HandleKey pointer table at 0x1000b810 and case map at 0x1000b82c;
// 0x1000b866 (sub_1000b866) is an interior split of CEdit::OnEvent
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
// STRING: RANSACK 0x10019a8c
// " "
// STRING: RANSACK 0x10019a90
// "."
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
int g_currentSurface;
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
UI_MANAGER g_uiManager;
// GLOBAL: RANSACK 0x1001a890
dword g_whiteImage;
// GLOBAL: RANSACK 0x1001a894
WORLD_DATA * g_worldData;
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
int g_mainSurface;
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
ENGINE_CONFIG * g_gameInfo;
// GLOBAL: RANSACK 0x1001be8c
void * g_screenWindows[32];
// GLOBAL: RANSACK 0x1001c034
RansackPath * g_ransackPath;
// GLOBAL: RANSACK 0x1001c038
VAPI * g_api;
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
FONT * g_ransackFont;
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
int * g_goldPtr;
// GLOBAL: RANSACK 0x1001c070
void * g_crewCurPtr;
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
// STRING: RANSACK 0x100187ac
// "%f"
// STRING: RANSACK 0x100187bc
// "%f"
// STRING: RANSACK 0x100188d0
// "%f"

// Strings.

// STRING: RANSACK 0x10018040
// "background"
// STRING: RANSACK 0x1001804c
// "MessageBox"
// STRING: RANSACK 0x10018058
// "fon_rect"
// STRING: RANSACK 0x10018064
// "MessageBox"
// STRING: RANSACK 0x10018070
// "EditText"
// STRING: RANSACK 0x1001807c
// "MessageBox"
// STRING: RANSACK 0x10018088
// "lb_Yes"
// STRING: RANSACK 0x10018090
// "MessageBox"
// STRING: RANSACK 0x1001809c
// "lb_Ok"
// STRING: RANSACK 0x100180a4
// "MessageBox"
// STRING: RANSACK 0x100180b0
// "lb_No"
// STRING: RANSACK 0x100180b8
// "MessageBox"
// STRING: RANSACK 0x100180c4
// "lb_Cancel"
// STRING: RANSACK 0x100180d0
// "MessageBox"
// STRING: RANSACK 0x100180dc
// "lb_Retry"
// STRING: RANSACK 0x100180e8
// "MessageBox"
// STRING: RANSACK 0x100180f4
// "ABCD"
// STRING: RANSACK 0x100180fc
// "%s"
// GLOBAL: RANSACK 0x10018100
char *g_months[12];
// STRING: RANSACK 0x10018130
// "January"
// STRING: RANSACK 0x10018138
// "February"
// STRING: RANSACK 0x10018144
// "March"
// STRING: RANSACK 0x1001814c
// "April"
// STRING: RANSACK 0x10018154
// "May"
// STRING: RANSACK 0x10018158
// "June"
// STRING: RANSACK 0x10018160
// "July"
// STRING: RANSACK 0x10018168
// "August"
// STRING: RANSACK 0x10018170
// "September"
// STRING: RANSACK 0x1001817c
// "October"
// STRING: RANSACK 0x10018184
// "November"
// STRING: RANSACK 0x10018190
// "December"
// STRING: RANSACK 0x1001819c
// "%s %d, %d, %d.%d"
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
// STRING: RANSACK 0x10018344
// "RESOURCE\\INI\\ransack.ini"
// STRING: RANSACK 0x10018360
// "ERROR: Not found INI\\ransack.ini\n"
// STRING: RANSACK 0x10018384
// "PATH"
// STRING: RANSACK 0x1001838c
// "Common"
// STRING: RANSACK 0x10018394
// "cursor"
// STRING: RANSACK 0x1001839c
// "Common"
// STRING: RANSACK 0x100183a4
// "trans_137.tga"
// STRING: RANSACK 0x100183b4
// "white_137.tga"
// STRING: RANSACK 0x100183c4
// "scroll_up"
// STRING: RANSACK 0x100183d0
// "Common"
// STRING: RANSACK 0x100183d8
// "-nor.tga"
// STRING: RANSACK 0x100183e4
// "-hi.tga"
// STRING: RANSACK 0x100183ec
// "-down.tga"
// STRING: RANSACK 0x100183f8
// "scroll_down"
// STRING: RANSACK 0x10018404
// "Common"
// STRING: RANSACK 0x1001840c
// "-nor.tga"
// STRING: RANSACK 0x10018418
// "-hi.tga"
// STRING: RANSACK 0x10018420
// "-down.tga"
// STRING: RANSACK 0x1001842c
// "scroll_polzun%d"
// STRING: RANSACK 0x1001843c
// "Common"
// STRING: RANSACK 0x10018444
// "frames\\%s%d.tga"
// STRING: RANSACK 0x10018454
// "frames\\decor\\%s%d.tga"
// STRING: RANSACK 0x1001846c
// "%d,%d,%d,%d"
// STRING: RANSACK 0x10018478
// "%d,%d,%d,%d,%d"
// STRING: RANSACK 0x10018488
// "ll"
// STRING: RANSACK 0x1001848c
// "xo:"
// STRING: RANSACK 0x10018490
// ","
// STRING: RANSACK 0x10018494
// "%d"
// STRING: RANSACK 0x10018498
// "yo:"
// STRING: RANSACK 0x1001849c
// ","
// STRING: RANSACK 0x100184a0
// "%d"
// STRING: RANSACK 0x100184a4
// "xl:"
// STRING: RANSACK 0x100184a8
// ","
// STRING: RANSACK 0x100184ac
// "%d"
// STRING: RANSACK 0x100184b0
// "yl:"
// STRING: RANSACK 0x100184b4
// ","
// STRING: RANSACK 0x100184b8
// "%d"
// STRING: RANSACK 0x100184bc
// "xr:"
// STRING: RANSACK 0x100184c0
// ","
// STRING: RANSACK 0x100184c4
// "%d"
// STRING: RANSACK 0x100184c8
// "yr:"
// STRING: RANSACK 0x100184cc
// ","
// STRING: RANSACK 0x100184d0
// "%d"
// STRING: RANSACK 0x100184d4
// "font:\""
// STRING: RANSACK 0x100184dc
// ","
// STRING: RANSACK 0x100184e0
// "%d,%d"
// STRING: RANSACK 0x100184e8
// "file:\""
// STRING: RANSACK 0x100184f0
// "\""
// STRING: RANSACK 0x100184f4
// "rgb:\""
// STRING: RANSACK 0x100184fc
// "%d,%d,%d"
// STRING: RANSACK 0x10018508
// "txt:\""
// STRING: RANSACK 0x10018510
// "\""
// STRING: RANSACK 0x10018514
// "run:\""
// STRING: RANSACK 0x1001851c
// "\""
// STRING: RANSACK 0x10018520
// "rgbfont:\""
// STRING: RANSACK 0x1001852c
// "%d,%d,%d"
// STRING: RANSACK 0x10018538
// "font:\""
// STRING: RANSACK 0x10018540
// ","
// STRING: RANSACK 0x10018544
// "%d,%d"
// STRING: RANSACK 0x1001854c
// "type:"
// STRING: RANSACK 0x10018554
// ","
// STRING: RANSACK 0x10018558
// "%d"
// STRING: RANSACK 0x1001855c
// "shadow:"
// STRING: RANSACK 0x10018564
// ","
// STRING: RANSACK 0x10018568
// "%d"
// STRING: RANSACK 0x1001856c
// "dx:"
// STRING: RANSACK 0x10018570
// "\""
// STRING: RANSACK 0x10018574
// "%d"
// STRING: RANSACK 0x10018578
// "dy:"
// STRING: RANSACK 0x1001857c
// "\""
// STRING: RANSACK 0x10018580
// "%d"
// STRING: RANSACK 0x10018584
// "rgb:\""
// STRING: RANSACK 0x1001858c
// "%d,%d,%d"
// STRING: RANSACK 0x10018598
// "rgb1:\""
// STRING: RANSACK 0x100185a0
// "%d,%d,%d"
// STRING: RANSACK 0x100185ac
// "font:\""
// STRING: RANSACK 0x100185b4
// ","
// STRING: RANSACK 0x100185b8
// "%d,%d"
// STRING: RANSACK 0x100185c0
// "txt:\""
// STRING: RANSACK 0x100185c8
// "\""
// STRING: RANSACK 0x100185cc
// "dx:"
// STRING: RANSACK 0x100185d0
// "\""
// STRING: RANSACK 0x100185d4
// "%d"
// STRING: RANSACK 0x100185d8
// "dy:"
// STRING: RANSACK 0x100185dc
// "\""
// STRING: RANSACK 0x100185e0
// "%d"
// STRING: RANSACK 0x100185e4
// "xo:"
// STRING: RANSACK 0x100185e8
// "yo:"
// STRING: RANSACK 0x100185ec
// "xl:"
// STRING: RANSACK 0x100185f0
// "yl:"
// STRING: RANSACK 0x100185f4
// "xr:"
// STRING: RANSACK 0x100185f8
// "yr:"
// STRING: RANSACK 0x100185fc
// "rgb:\""
// STRING: RANSACK 0x10018604
// "%d,%d,%d"
// STRING: RANSACK 0x10018610
// "rgbfont:\""
// STRING: RANSACK 0x1001861c
// "%d,%d,%d"
// STRING: RANSACK 0x10018628
// "%d"
// STRING: RANSACK 0x1001862c
// "%d"
// STRING: RANSACK 0x10018630
// "font:\""
// STRING: RANSACK 0x10018638
// ","
// STRING: RANSACK 0x1001863c
// "%d,%d"
// STRING: RANSACK 0x10018644
// "file:\""
// STRING: RANSACK 0x1001864c
// "\""
// STRING: RANSACK 0x10018650
// "%s%s.tga"
// STRING: RANSACK 0x1001865c
// "type:"
// STRING: RANSACK 0x10018664
// ","
// STRING: RANSACK 0x10018668
// "%d"
// STRING: RANSACK 0x1001866c
// "txt1:\""
// STRING: RANSACK 0x10018674
// "\""
// STRING: RANSACK 0x10018678
// "txt:\""
// STRING: RANSACK 0x10018680
// "\""
// STRING: RANSACK 0x10018684
// "A%sA"
// STRING: RANSACK 0x1001868c
// "%s"
// STRING: RANSACK 0x10018690
// "dx:"
// STRING: RANSACK 0x10018694
// "%d"
// STRING: RANSACK 0x10018698
// "dy:"
// STRING: RANSACK 0x1001869c
// "%d"
// STRING: RANSACK 0x100186a0
// "run:\""
// STRING: RANSACK 0x100186a8
// "\""
// STRING: RANSACK 0x100186ac
// "rgbn:\""
// STRING: RANSACK 0x100186b4
// "%d,%d,%d"
// STRING: RANSACK 0x100186c0
// "rgba:\""
// STRING: RANSACK 0x100186c8
// "%d,%d,%d"
// STRING: RANSACK 0x100186d4
// "rgbd:\""
// STRING: RANSACK 0x100186dc
// "%d,%d,%d"
// STRING: RANSACK 0x100186e8
// "rgbi:\""
// STRING: RANSACK 0x100186f0
// "%d,%d,%d"
// STRING: RANSACK 0x100186fc
// "rgbfont:\""
// STRING: RANSACK 0x10018708
// "%d,%d,%d"
// STRING: RANSACK 0x10018714
// "%s"
// STRING: RANSACK 0x10018718
// "%s"
// STRING: RANSACK 0x1001871c
// "%d,%d,%d,%d"
// STRING: RANSACK 0x10018728
// "%d,%d,%d"
// STRING: RANSACK 0x10018734
// "RESOURCE\\WORLDS\\ships.idf"
// STRING: RANSACK 0x10018750
// "class"
// STRING: RANSACK 0x10018758
// "%d"
// STRING: RANSACK 0x1001875c
// "class"
// STRING: RANSACK 0x10018764
// "%d"
// STRING: RANSACK 0x10018768
// "name"
// STRING: RANSACK 0x10018770
// "type"
// STRING: RANSACK 0x10018778
// "%d"
// STRING: RANSACK 0x1001877c
// "capacity"
// STRING: RANSACK 0x10018788
// "%d"
// STRING: RANSACK 0x1001878c
// "maxcrew"
// STRING: RANSACK 0x10018794
// "%d"
// STRING: RANSACK 0x10018798
// "mincrew"
// STRING: RANSACK 0x100187a0
// "%d"
// STRING: RANSACK 0x100187a4
// "length"
// STRING: RANSACK 0x100187b0
// "speedrate"
// STRING: RANSACK 0x100187c0
// "turnrate"
// STRING: RANSACK 0x100187cc
// "%d"
// STRING: RANSACK 0x100187d0
// "hitpoint"
// STRING: RANSACK 0x100187dc
// "%d,%d"
// STRING: RANSACK 0x100187e4
// "draft"
// STRING: RANSACK 0x100187ec
// "%d"
// STRING: RANSACK 0x100187f0
// "damagemin"
// STRING: RANSACK 0x100187fc
// "%d,%d,%d"
// STRING: RANSACK 0x10018808
// "cannonback"
// STRING: RANSACK 0x10018814
// "%d"
// STRING: RANSACK 0x10018818
// "cannonforward"
// STRING: RANSACK 0x10018828
// "%d"
// STRING: RANSACK 0x1001882c
// "cannonstotal"
// STRING: RANSACK 0x1001883c
// "%d"
// STRING: RANSACK 0x10018840
// "buyprice"
// STRING: RANSACK 0x1001884c
// "%d"
// STRING: RANSACK 0x10018850
// "sellprice"
// STRING: RANSACK 0x1001885c
// "%d"
// STRING: RANSACK 0x10018860
// "weapon_type"
// STRING: RANSACK 0x1001886c
// "%d,%d,%d"
// STRING: RANSACK 0x10018878
// "deckcannons"
// STRING: RANSACK 0x10018884
// "filename"
// STRING: RANSACK 0x10018890
// "RESOURCE\\WORLDS\\cannons.idf"
// STRING: RANSACK 0x100188ac
// "name"
// STRING: RANSACK 0x100188b4
// "filename"
// STRING: RANSACK 0x100188c0
// "%d"
// STRING: RANSACK 0x100188c4
// "firerange"
// STRING: RANSACK 0x100188d4
// "damage"
// STRING: RANSACK 0x100188dc
// "%d"
// STRING: RANSACK 0x100188e0
// "reloadtime"
// STRING: RANSACK 0x100188ec
// "%d"
// STRING: RANSACK 0x100188f0
// "weight"
// STRING: RANSACK 0x100188f8
// "%d"
// STRING: RANSACK 0x100188fc
// "price"
// STRING: RANSACK 0x10018904
// "%d,%d,%d,%d,%d"
// STRING: RANSACK 0x10018914
// "params"
// STRING: RANSACK 0x1001891c
// "filename"
// STRING: RANSACK 0x10018928
// "RESOURCE\\WORLDS\\shells.idf"
// STRING: RANSACK 0x10018944
// "shelltypes"
// STRING: RANSACK 0x10018950
// "%d"
// STRING: RANSACK 0x10018954
// "class"
// STRING: RANSACK 0x1001895c
// "shell%d"
// STRING: RANSACK 0x10018964
// "%d"
// STRING: RANSACK 0x10018968
// "hull"
// STRING: RANSACK 0x10018970
// "%d"
// STRING: RANSACK 0x10018974
// "rigging"
// STRING: RANSACK 0x1001897c
// "%d"
// STRING: RANSACK 0x10018980
// "crew"
// STRING: RANSACK 0x10018988
// "%d"
// STRING: RANSACK 0x1001898c
// "weight"
// STRING: RANSACK 0x10018994
// "%d"
// STRING: RANSACK 0x10018998
// "buy"
// STRING: RANSACK 0x1001899c
// "%d"
// STRING: RANSACK 0x100189a0
// "sell"
// STRING: RANSACK 0x100189a8
// "%d"
// STRING: RANSACK 0x100189ac
// "rangeadjust"
// STRING: RANSACK 0x100189b8
// "filename"
// STRING: RANSACK 0x100189c4
// "RESOURCE\\WORLDS\\nations.idf"
// STRING: RANSACK 0x100189e0
// "name"
// STRING: RANSACK 0x100189e8
// "filename"
// STRING: RANSACK 0x100189f4
// "text"
// STRING: RANSACK 0x100189fc
// "music"
// STRING: RANSACK 0x10018a04
// "RESOURCE\\WORLDS\\crew.idf"
// STRING: RANSACK 0x10018a20
// "crewtypes"
// STRING: RANSACK 0x10018a2c
// "%d"
// STRING: RANSACK 0x10018a30
// "class"
// STRING: RANSACK 0x10018a38
// "crew%d"
// STRING: RANSACK 0x10018a40
// "%d"
// STRING: RANSACK 0x10018a44
// "buy"
// STRING: RANSACK 0x10018a48
// "RESOURCE\\WORLDS\\officer.idf"
// STRING: RANSACK 0x10018a64
// "name"
// STRING: RANSACK 0x10018a6c
// "%d"
// STRING: RANSACK 0x10018a70
// "class"
// STRING: RANSACK 0x10018a78
// "%d"
// STRING: RANSACK 0x10018a7c
// "shipclass"
// STRING: RANSACK 0x10018a88
// "%d"
// STRING: RANSACK 0x10018a8c
// "gradation"
// STRING: RANSACK 0x10018a98
// "%d"
// STRING: RANSACK 0x10018a9c
// "min"
// STRING: RANSACK 0x10018aa0
// "%d"
// STRING: RANSACK 0x10018aa4
// "max"
// STRING: RANSACK 0x10018aa8
// "%d"
// STRING: RANSACK 0x10018aac
// "Salary"
// STRING: RANSACK 0x10018ab4
// "text"
// STRING: RANSACK 0x10018abc
// "no_exits_text"
// STRING: RANSACK 0x10018acc
// "%s"
// STRING: RANSACK 0x10018ad0
// "filename"
// GLOBAL: RANSACK 0x10018adc
char g_strZero[2];
// STRING: RANSACK 0x10018ae0
// "RESOURCE\\WORLDS\\items.idf"
// STRING: RANSACK 0x10018afc
// "name"
// STRING: RANSACK 0x10018b04
// "filename"
// STRING: RANSACK 0x10018b10
// "%s"
// STRING: RANSACK 0x10018b14
// "description"
// STRING: RANSACK 0x10018b20
// "%s"
// STRING: RANSACK 0x10018b24
// "RESOURCE\\WORLDS\\skills.idf"
// STRING: RANSACK 0x10018b40
// "name"
// STRING: RANSACK 0x10018b48
// "%s"
// STRING: RANSACK 0x10018b4c
// "filename"
// STRING: RANSACK 0x10018b58
// "%d"
// STRING: RANSACK 0x10018b5c
// "upgrade_per_point"
// STRING: RANSACK 0x10018b70
// "%d"
// STRING: RANSACK 0x10018b74
// "min_value"
// STRING: RANSACK 0x10018b80
// "%d"
// STRING: RANSACK 0x10018b84
// "max_value"
// STRING: RANSACK 0x10018b90
// "%s"
// STRING: RANSACK 0x10018b94
// "text"
// STRING: RANSACK 0x10018b9c
// "RESOURCE\\WORLDS\\islands_x.idf"
// STRING: RANSACK 0x10018bbc
// "name"
// STRING: RANSACK 0x10018bc4
// "class"
// STRING: RANSACK 0x10018bcc
// "%d"
// STRING: RANSACK 0x10018bd0
// "map_cell"
// STRING: RANSACK 0x10018bdc
// "%d,%d,%d"
// STRING: RANSACK 0x10018be8
// "type"
// STRING: RANSACK 0x10018bf0
// "trade_name"
// STRING: RANSACK 0x10018bfc
// "town"
// STRING: RANSACK 0x10018c04
// "%d"
// STRING: RANSACK 0x10018c08
// "nation"
// STRING: RANSACK 0x10018c10
// "ERROR: Check ships.idf\n"
// STRING: RANSACK 0x10018c28
// "ERROR: Check cannons.idf\n"
// STRING: RANSACK 0x10018c44
// "ERROR: Check Nations.idf\n"
// STRING: RANSACK 0x10018c60
// "ERROR: Check officers.idf\n"
// STRING: RANSACK 0x10018c7c
// "ERROR: Check items.idf\n"
// STRING: RANSACK 0x10018c94
// "ERROR: Check skills.idf\n"
// STRING: RANSACK 0x10018cb0
// "ERROR: Check islands_x.idf\n"
// STRING: RANSACK 0x10018cd0
// "background"
// STRING: RANSACK 0x10018cdc
// "ShipExchange"
// STRING: RANSACK 0x10018cec
// "EditHelp"
// STRING: RANSACK 0x10018cf8
// "Common"
// STRING: RANSACK 0x10018d00
// "lb_Exit"
// STRING: RANSACK 0x10018d08
// "Transfer"
// STRING: RANSACK 0x10018d14
// "lb_Goods"
// STRING: RANSACK 0x10018d20
// "Transfer"
// STRING: RANSACK 0x10018d2c
// "lb_ChangeShip"
// STRING: RANSACK 0x10018d3c
// "ShipExchange"
// STRING: RANSACK 0x10018d4c
// "title0"
// STRING: RANSACK 0x10018d54
// "ShipExchange"
// STRING: RANSACK 0x10018d64
// "vignette_main"
// STRING: RANSACK 0x10018d74
// "Common"
// STRING: RANSACK 0x10018d7c
// "vignette0"
// STRING: RANSACK 0x10018d88
// "ShipExchange"
// STRING: RANSACK 0x10018d98
// "vignette1"
// STRING: RANSACK 0x10018da4
// "ShipExchange"
// STRING: RANSACK 0x10018db4
// "vignette_desc"
// STRING: RANSACK 0x10018dc4
// "Common"
// STRING: RANSACK 0x10018dcc
// "title%d"
// STRING: RANSACK 0x10018dd4
// "ShipExchange"
// STRING: RANSACK 0x10018de4
// "lb_CurrentShip"
// STRING: RANSACK 0x10018df4
// "ShipExchange"
// STRING: RANSACK 0x10018e04
// "lb_TargetShip"
// STRING: RANSACK 0x10018e14
// "ShipExchange"
// STRING: RANSACK 0x10018e24
// "lb_TakePrize"
// STRING: RANSACK 0x10018e34
// "ShipExchange"
// STRING: RANSACK 0x10018e44
// "lb_DescUp"
// STRING: RANSACK 0x10018e50
// "ShipExchange"
// STRING: RANSACK 0x10018e60
// "lb_DescDown"
// STRING: RANSACK 0x10018e6c
// "ShipExchange"
// STRING: RANSACK 0x10018e7c
// "EditCenterSType"
// STRING: RANSACK 0x10018e8c
// "ShipExchange"
// STRING: RANSACK 0x10018e9c
// "EditCenterSName"
// STRING: RANSACK 0x10018eac
// "ShipExchange"
// STRING: RANSACK 0x10018ebc
// "ramka"
// STRING: RANSACK 0x10018ec4
// "ShipExchange"
// STRING: RANSACK 0x10018ed4
// "EditChar"
// STRING: RANSACK 0x10018ee0
// "ShipExchange"
// STRING: RANSACK 0x10018ef0
// "EditDesc"
// STRING: RANSACK 0x10018efc
// "ShipExchange"
// STRING: RANSACK 0x10018f0c
// "s_ship%d"
// STRING: RANSACK 0x10018f18
// "ShipExchange"
// STRING: RANSACK 0x10018f28
// "s_rect"
// STRING: RANSACK 0x10018f30
// "ShipExchange"
// STRING: RANSACK 0x10018f40
// "s_type"
// STRING: RANSACK 0x10018f48
// "ShipExchange"
// STRING: RANSACK 0x10018f58
// "s_class"
// STRING: RANSACK 0x10018f60
// "ShipExchange"
// STRING: RANSACK 0x10018f70
// "s_hitpoints"
// STRING: RANSACK 0x10018f7c
// "ShipExchange"
// STRING: RANSACK 0x10018f8c
// "s_speedrate"
// STRING: RANSACK 0x10018f98
// "ShipExchange"
// STRING: RANSACK 0x10018fa8
// "s_turnrate"
// STRING: RANSACK 0x10018fb4
// "ShipExchange"
// STRING: RANSACK 0x10018fc4
// "s_maxcrew"
// STRING: RANSACK 0x10018fd0
// "ShipExchange"
// STRING: RANSACK 0x10018fe0
// "s_mincrew"
// STRING: RANSACK 0x10018fec
// "ShipExchange"
// STRING: RANSACK 0x10018ffc
// "s_capacity"
// STRING: RANSACK 0x10019008
// "ShipExchange"
// STRING: RANSACK 0x10019018
// "s_gunports"
// STRING: RANSACK 0x10019024
// "ShipExchange"
// STRING: RANSACK 0x10019034
// "s_weight"
// STRING: RANSACK 0x10019040
// "ShipExchange"
// STRING: RANSACK 0x10019050
// "s_Hull"
// STRING: RANSACK 0x10019058
// "ShipExchange"
// STRING: RANSACK 0x10019068
// "s_Rig"
// STRING: RANSACK 0x10019070
// "ShipExchange"
// STRING: RANSACK 0x10019080
// "s_ShipTypeName"
// STRING: RANSACK 0x10019090
// "ShipExchange"
// STRING: RANSACK 0x100190a0
// "t_gold"
// STRING: RANSACK 0x100190a8
// "ShipExchange"
// STRING: RANSACK 0x100190b8
// "resource\\TEXTS\\%s\\GOODS\\SHIPS\\%s.nme"
// STRING: RANSACK 0x100190e0
// "resource\\TEXTS\\%s\\GOODS\\SHIPS\\%s.txt"
// STRING: RANSACK 0x10019108
// "EditHullPercent"
// STRING: RANSACK 0x10019118
// "ShipExchange"
// STRING: RANSACK 0x10019128
// "EditRigPercent"
// STRING: RANSACK 0x10019138
// "ShipExchange"
// STRING: RANSACK 0x10019148
// "EditHullHP"
// STRING: RANSACK 0x10019154
// "ShipExchange"
// STRING: RANSACK 0x10019164
// "EditRigHP"
// STRING: RANSACK 0x10019170
// "ShipExchange"
// STRING: RANSACK 0x10019180
// "EditHullRepair"
// STRING: RANSACK 0x10019190
// "ShipExchange"
// STRING: RANSACK 0x100191a0
// "EditRigRepair"
// STRING: RANSACK 0x100191b0
// "ShipExchange"
// STRING: RANSACK 0x100191c0
// "EditHullUpgrade"
// STRING: RANSACK 0x100191d0
// "ShipExchange"
// STRING: RANSACK 0x100191e0
// "EditHullPercent1"
// STRING: RANSACK 0x100191f4
// "ShipExchange"
// STRING: RANSACK 0x10019204
// "EditRigPercent1"
// STRING: RANSACK 0x10019214
// "ShipExchange"
// STRING: RANSACK 0x10019224
// "EditHullHP1"
// STRING: RANSACK 0x10019230
// "ShipExchange"
// STRING: RANSACK 0x10019240
// "EditRigHP1"
// STRING: RANSACK 0x1001924c
// "ShipExchange"
// STRING: RANSACK 0x1001925c
// "EditHullRepair1"
// STRING: RANSACK 0x1001926c
// "ShipExchange"
// STRING: RANSACK 0x1001927c
// "EditRigRepair1"
// STRING: RANSACK 0x1001928c
// "ShipExchange"
// STRING: RANSACK 0x1001929c
// "EditHullUpgrade1"
// STRING: RANSACK 0x100192b0
// "ShipExchange"
// STRING: RANSACK 0x100192c0
// "#RansackChangeButClass#"
// STRING: RANSACK 0x100192d8
// "#RanShip_BuyButClass#"
// STRING: RANSACK 0x100192f0
// "RanSack_GetShipButSkills"
// STRING: RANSACK 0x1001930c
// "#RanShip_PrizeButCrew#"
// STRING: RANSACK 0x10019324
// "shipsprite_rect"
// STRING: RANSACK 0x10019334
// "ShipExchange"
// STRING: RANSACK 0x10019344
// "GOODS\\SHIPS\\%s_lg.tga"
// STRING: RANSACK 0x1001935c
// "%s"
// STRING: RANSACK 0x10019360
// "%d"
// STRING: RANSACK 0x10019364
// "%d"
// STRING: RANSACK 0x10019368
// "%.1f"
// STRING: RANSACK 0x10019370
// "%.1f"
// STRING: RANSACK 0x10019378
// "%d"
// STRING: RANSACK 0x1001937c
// "%d"
// STRING: RANSACK 0x10019380
// "%d"
// STRING: RANSACK 0x10019384
// "%d"
// STRING: RANSACK 0x10019388
// "%s"
// STRING: RANSACK 0x1001938c
// "#RanShipHP#"
// STRING: RANSACK 0x10019398
// "%.0f%%"
// STRING: RANSACK 0x100193a0
// "%.0f%%"
// STRING: RANSACK 0x100193a8
// "(%d/%d %s)"
// STRING: RANSACK 0x100193b4
// "(%d/%d %s)"
// STRING: RANSACK 0x100193c0
// "s_HullRepair0"
// STRING: RANSACK 0x100193d0
// "ShipExchange"
// STRING: RANSACK 0x100193e0
// "s_HullRepair1"
// STRING: RANSACK 0x100193f0
// "ShipExchange"
// STRING: RANSACK 0x10019400
// "s_RigRepair0"
// STRING: RANSACK 0x10019410
// "ShipExchange"
// STRING: RANSACK 0x10019420
// "s_RigRepair1"
// STRING: RANSACK 0x10019430
// "ShipExchange"
// STRING: RANSACK 0x10019440
// "l"
// STRING: RANSACK 0x10019444
// "navigator"
// STRING: RANSACK 0x10019450
// "s"
// STRING: RANSACK 0x10019454
// "ll"
// STRING: RANSACK 0x10019458
// "camera_follow"
// STRING: RANSACK 0x10019468
// "ll"
// STRING: RANSACK 0x1001946c
// "camera_follow"
// STRING: RANSACK 0x1001947c
// "squad_control"
// STRING: RANSACK 0x1001948c
// "squad_control"
// STRING: RANSACK 0x1001949c
// "ABCD"
// STRING: RANSACK 0x100194a4
// "%s"
// STRING: RANSACK 0x100194a8
// "background"
// STRING: RANSACK 0x100194b4
// "Transfer"
// STRING: RANSACK 0x100194c0
// "title0"
// STRING: RANSACK 0x100194c8
// "Transfer"
// STRING: RANSACK 0x100194d4
// "title%d"
// STRING: RANSACK 0x100194dc
// "Transfer"
// STRING: RANSACK 0x100194e8
// "lb_WOnboard"
// STRING: RANSACK 0x100194f4
// "Transfer"
// STRING: RANSACK 0x10019500
// "lb_WAllowed"
// STRING: RANSACK 0x1001950c
// "Transfer"
// STRING: RANSACK 0x10019518
// "lb_Exit"
// STRING: RANSACK 0x10019520
// "Transfer"
// STRING: RANSACK 0x1001952c
// "lb_Left"
// STRING: RANSACK 0x10019534
// "Transfer"
// STRING: RANSACK 0x10019540
// "lb_Right"
// STRING: RANSACK 0x1001954c
// "Transfer"
// STRING: RANSACK 0x10019558
// "lb_Ships"
// STRING: RANSACK 0x10019564
// "Transfer"
// STRING: RANSACK 0x10019570
// "lb_LoadAll"
// STRING: RANSACK 0x1001957c
// "Transfer"
// STRING: RANSACK 0x10019588
// "lb_TovarUp"
// STRING: RANSACK 0x10019594
// "Transfer"
// STRING: RANSACK 0x100195a0
// "lb_TovarDown"
// STRING: RANSACK 0x100195b0
// "Transfer"
// STRING: RANSACK 0x100195bc
// "lb_TovarUp1"
// STRING: RANSACK 0x100195c8
// "Transfer"
// STRING: RANSACK 0x100195d4
// "lb_TovarDown1"
// STRING: RANSACK 0x100195e4
// "Transfer"
// STRING: RANSACK 0x100195f0
// "EditDesc"
// STRING: RANSACK 0x100195fc
// "Transfer"
// STRING: RANSACK 0x10019608
// "EditChars"
// STRING: RANSACK 0x10019614
// "Transfer"
// STRING: RANSACK 0x10019620
// "EditOurMoney"
// STRING: RANSACK 0x10019630
// "Transfer"
// STRING: RANSACK 0x1001963c
// "EditOurWeight"
// STRING: RANSACK 0x1001964c
// "Transfer"
// STRING: RANSACK 0x10019658
// "EditOurCapacity"
// STRING: RANSACK 0x10019668
// "Transfer"
// STRING: RANSACK 0x10019674
// "EditEnemyWeight"
// STRING: RANSACK 0x10019684
// "Transfer"
// STRING: RANSACK 0x10019690
// "EditEnemyCapacity"
// STRING: RANSACK 0x100196a4
// "Transfer"
// STRING: RANSACK 0x100196b0
// "ramka"
// STRING: RANSACK 0x100196b8
// "Transfer"
// STRING: RANSACK 0x100196c4
// "ramka_tavern"
// STRING: RANSACK 0x100196d4
// "Transfer"
// STRING: RANSACK 0x100196e0
// "ramka_ship"
// STRING: RANSACK 0x100196ec
// "Transfer"
// STRING: RANSACK 0x100196f8
// "rect_tovar"
// STRING: RANSACK 0x10019704
// "Transfer"
// STRING: RANSACK 0x10019710
// "EditShipTovars"
// STRING: RANSACK 0x10019720
// "Transfer"
// STRING: RANSACK 0x1001972c
// "EditShopTovars"
// STRING: RANSACK 0x1001973c
// "Transfer"
// STRING: RANSACK 0x10019748
// "%d"
// STRING: RANSACK 0x1001974c
// "p_ShipTovarName"
// STRING: RANSACK 0x1001975c
// "Transfer"
// STRING: RANSACK 0x10019768
// "%d"
// STRING: RANSACK 0x1001976c
// "p_ShipTovarName1"
// STRING: RANSACK 0x10019780
// "Transfer"
// STRING: RANSACK 0x1001978c
// "%d"
// STRING: RANSACK 0x10019790
// "p_ShipPrice"
// STRING: RANSACK 0x1001979c
// "Transfer"
// STRING: RANSACK 0x100197a8
// "%d"
// STRING: RANSACK 0x100197ac
// "p_ShipOnBoard"
// STRING: RANSACK 0x100197bc
// "Transfer"
// STRING: RANSACK 0x100197c8
// "%d"
// STRING: RANSACK 0x100197cc
// "p_ShopStore"
// STRING: RANSACK 0x100197d8
// "Transfer"
// STRING: RANSACK 0x100197e4
// "%d"
// STRING: RANSACK 0x100197e8
// "p_ShopBuyPrice"
// STRING: RANSACK 0x100197f8
// "Transfer"
// STRING: RANSACK 0x10019804
// "%d"
// STRING: RANSACK 0x10019808
// "p_ShopBalance"
// STRING: RANSACK 0x10019818
// "Transfer"
// STRING: RANSACK 0x10019824
// "#RansackMoneyFound#"
// STRING: RANSACK 0x10019838
// "#RansackItemFound#"
// STRING: RANSACK 0x1001984c
// "#RansackMoreItemFound#"
// STRING: RANSACK 0x10019864
// "RESOURCE\\WORLDS\\goods.idf"
// STRING: RANSACK 0x10019880
// "RESOURCE\\WORLDS\\islands_x.idf"
// STRING: RANSACK 0x100198a0
// "name"
// STRING: RANSACK 0x100198a8
// "type"
// STRING: RANSACK 0x100198b0
// "name"
// STRING: RANSACK 0x100198b8
// "filename"
// STRING: RANSACK 0x100198c4
// "RESOURCE\\TEXTS\\%s\\GOODS\\GOODS\\%s.txt"
// STRING: RANSACK 0x100198ec
// "GOODS\\GOODS\\%s64.tga"
// STRING: RANSACK 0x10019904
// "%d"
// STRING: RANSACK 0x10019908
// "class"
// STRING: RANSACK 0x10019910
// "RESOURCE\\TEXTS\\%s\\GOODS\\GOODS\\%s.nme"
// STRING: RANSACK 0x10019938
// "%d"
// STRING: RANSACK 0x1001993c
// "price"
// STRING: RANSACK 0x10019944
// "%d"
// STRING: RANSACK 0x10019948
// "type"
// STRING: RANSACK 0x10019950
// "%d,%d,%d,%d,%d"
// STRING: RANSACK 0x10019960
// "params"
// STRING: RANSACK 0x10019968
// "%d"
// STRING: RANSACK 0x1001996c
// "weight"
// STRING: RANSACK 0x10019974
// "scroll_tovar"
// STRING: RANSACK 0x10019984
// "Transfer"
// STRING: RANSACK 0x10019990
// "EditShipName"
// STRING: RANSACK 0x100199a0
// "Transfer"
// STRING: RANSACK 0x100199ac
// "EditShopName"
// STRING: RANSACK 0x100199bc
// "Transfer"
// STRING: RANSACK 0x100199c8
// "EditShipSName"
// STRING: RANSACK 0x100199d8
// "Transfer"
// STRING: RANSACK 0x100199e4
// "EditShopSName"
// STRING: RANSACK 0x100199f4
// "Transfer"
// STRING: RANSACK 0x10019a00
// "rect_0"
// STRING: RANSACK 0x10019a08
// "Transfer"
// STRING: RANSACK 0x10019a14
// "rect_1"
// STRING: RANSACK 0x10019a1c
// "Transfer"
// STRING: RANSACK 0x10019a28
// "t_%d"
// STRING: RANSACK 0x10019a30
// "Transfer"
// STRING: RANSACK 0x10019a3c
// "RESOURCE\\TEXTS\\%s\\GOODS\\SHIPS\\%s.nme"
// STRING: RANSACK 0x10019a64
// "RESOURCE\\TEXTS\\%s\\GOODS\\SHIPS\\%s.nme"
// STRING: RANSACK 0x10019a94
// "WICKED"
// STRING: RANSACK 0x10019a9c
// "%d"
// STRING: RANSACK 0x10019aa0
// "%d"
// STRING: RANSACK 0x10019aa4
// "012345"
// STRING: RANSACK 0x10019aac
// "%d"
// STRING: RANSACK 0x10019ab0
// "%d"
// STRING: RANSACK 0x10019ab4
// "WICKED"
// STRING: RANSACK 0x10019abc
// "%d"
// STRING: RANSACK 0x10019ac0
// "%d"
// STRING: RANSACK 0x10019ac4
// "ABCD"
// STRING: RANSACK 0x10019acc
// "%s"
// STRING: RANSACK 0x10019ad0
// "ABCD"
// STRING: RANSACK 0x10019ad8
// "%s"
// STRING: RANSACK 0x10019adc
// "ABCD"
// STRING: RANSACK 0x10019ae4
// "%s"
// STRING: RANSACK 0x10019ae8
// "click"
// STRING: RANSACK 0x10019af0
// "ABCD"
// STRING: RANSACK 0x10019af8
// ".,;:\"'()^%$!?<>&"
// STRING: RANSACK 0x10019b0c
// "%d"
// STRING: RANSACK 0x10019b14
// "RESOURCE\\TEXTS\\%s\\INI\\interface.ini"
// STRING: RANSACK 0x10019b38
// "#"
// STRING: RANSACK 0x10019b40
// "main"
// STRING: RANSACK 0x10019b48
// "#"
// STRING: RANSACK 0x10019b4c
// "#%s#"
// STRING: RANSACK 0x10019b54
// "#%s#"
// STRING: RANSACK 0x10019b5c
// "@"
// STRING: RANSACK 0x10019b64
// "@"
// STRING: RANSACK 0x10019b84
// "%d,%d,%d,%d"
// STRING: RANSACK 0x10019b90
// "%d,%d,%d,%d,%s"
// STRING: RANSACK 0x10019ba0
// "%d,%d"
// STRING: RANSACK 0x10019ba8
// "%d"
// STRING: RANSACK 0x10019bac
// "ERROR: Newfont - API || API2D == NULL\n"
// STRING: RANSACK 0x10019bd4
// "RESOURCE\\INI\\"
// STRING: RANSACK 0x10019be4
// "fonts.ini"
// STRING: RANSACK 0x10019bf0
// "%f,%d,%d,%s"
// STRING: RANSACK 0x10019bfc
// "seadogs"
// STRING: RANSACK 0x10019c34
// "r"
// STRING: RANSACK 0x10019c3c
// "%s%s"
// STRING: RANSACK 0x10019c44
// "%s%s"
// STRING: RANSACK 0x10019c4c
// "rb"
// STRING: RANSACK 0x10019c50
// "w+b"
// GLOBAL: RANSACK 0x1003FDD4
void * __pRawDllMain;

// Module functions and vtables.

// FUNCTION: RANSACK 0x10001000 SYMBOL
// ??0IDF@@QAE@XZ

// FUNCTION: RANSACK 0x10001050 SYMBOL
// ??_GIDF@@UAEPAXI@Z

// FUNCTION: RANSACK 0x100010d0 SYMBOL
// ??1IDF@@UAE@XZ

// FUNCTION: RANSACK 0x10001140 SYMBOL
// ?Open@IDF@@UAEHPBD@Z

// FUNCTION: RANSACK 0x10001210 SYMBOL
// ?Close@IDF@@QAEXXZ

// FUNCTION: RANSACK 0x10001270 SYMBOL
// ?LoadIndex@IDF@@QAEHXZ

// FUNCTION: RANSACK 0x10001340 SYMBOL
// ?LoadRecord@IDF@@QAEHH@Z

// FUNCTION: RANSACK 0x10001520 SYMBOL
// ?FindRecord@IDF@@QAEHPBD0@Z

// FUNCTION: RANSACK 0x100015a0 SYMBOL
// ?FindField@IDF@@QAEPBDHPBD@Z

// FUNCTION: RANSACK 0x10001610 SYMBOL
// ??0UI_DIALOG_WINDOW@@QAE@XZ

// FUNCTION: RANSACK 0x10001660 SYMBOL
// ?AlwaysOne@UI_WINDOW_BASE@@UAEHXZ

// FUNCTION: RANSACK 0x10001670 SYMBOL
// ?NoopArg@UI_WINDOW_BASE@@UAEXH@Z

// FUNCTION: RANSACK 0x10001680 SYMBOL
// ?Update@CControl@@UAEXXZ

// FUNCTION: RANSACK 0x10001690 SYMBOL
// ??1UI_DIALOG_WINDOW@@QAE@XZ

// FUNCTION: RANSACK 0x100016d0 SYMBOL
// ?Create@UI_DIALOG_WINDOW@@UAEXXZ

// FUNCTION: RANSACK 0x100018c0 SYMBOL
// ?Show@UI_DIALOG_WINDOW@@UAEXXZ

// FUNCTION: RANSACK 0x10001920 SYMBOL
// ?Activate@UI_DIALOG_WINDOW@@UAEHXZ

// FUNCTION: RANSACK 0x10001930 SYMBOL
// ?Update@UI_DIALOG_WINDOW@@UAEHXZ

// FUNCTION: RANSACK 0x100019c0 SYMBOL
// ?MouseMove@UI_DIALOG_WINDOW@@UAEHH@Z

// FUNCTION: RANSACK 0x10001a00 SYMBOL
// ?OnNotify@UI_DIALOG_WINDOW@@UAEHPAX@Z

// FUNCTION: RANSACK 0x10001a10 SYMBOL
// ?Input@UI_DIALOG_WINDOW@@UAEHHHH@Z

// FUNCTION: RANSACK 0x10001be0 SYMBOL
// ?OpenDialog@UI_DIALOG_WINDOW@@QAEXHPADHHH@Z

// FUNCTION: RANSACK 0x10001ef0 SYMBOL
// ?RansackWindowButtonNotify@@YIHPAVCButton@@PAVUI_DIALOG_WINDOW@@@Z

// FUNCTION: RANSACK 0x10002010 SYMBOL
// ?RansackWindowEditNotify@@YIHPAVCEdit@@PAVUI_DIALOG_WINDOW@@@Z

// FUNCTION: RANSACK 0x10002160 SYMBOL
// ?Init@Entity@@UAEHPAX@Z

// FUNCTION: RANSACK 0x10002170 SYMBOL
// ?Execute@Entity@@UAEJK@Z

// FUNCTION: RANSACK 0x10002180 SYMBOL
// ?Realize@Entity@@UAEJKJ@Z

// FUNCTION: RANSACK 0x10002190 SYMBOL
// ?ProcessMessage@Entity@@UAEJKKK@Z

// FUNCTION: RANSACK 0x100021a0 SYMBOL
// ??_GEntity@@UAEPAXI@Z

// FUNCTION: RANSACK 0x100021c0 SYMBOL
// ?AddShip@PLAYER@@QAEHPAX@Z

// FUNCTION: RANSACK 0x10002280 SYMBOL
// ?RemoveSlot@PLAYER@@QAEHPAX@Z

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
// ?Init@RansackEntity@@UAEHPAX@Z

// FUNCTION: RANSACK 0x10002980 SYMBOL
// ?RansackSyncLayoutRect@@YIHPBD0H@Z

// FUNCTION: RANSACK 0x10002a20 SYMBOL
// ?RansackFillRect@@YIXHHHHHHPAUtagRECT@@@Z

// FUNCTION: RANSACK 0x10002a80 SYMBOL
// ?RansackLoadLayoutRect@@YIXPBD0HHHHPAUtagRECT@@@Z

// FUNCTION: RANSACK 0x10002b70 SYMBOL
// ?RansackSwitchScreen@@YIHH@Z

// FUNCTION: RANSACK 0x10002ba0 SYMBOL
// ?Execute@RansackEntity@@UAEJK@Z

// FUNCTION: RANSACK 0x10002dd0 SYMBOL
// ?Realize@RansackEntity@@UAEJKJ@Z

// FUNCTION: RANSACK 0x10002e50 SYMBOL
// ?ProcessMessage@RansackEntity@@UAEJPAE@Z

// FUNCTION: RANSACK 0x10002f80 SYMBOL
// ?ProcessMessage@RansackEntity@@UAEJKKK@Z

// FUNCTION: RANSACK 0x10002fb0 SYMBOL
// ?RansackLayoutPositions@@YIHPBDPAUtagRECT@@PAH2@Z

// FUNCTION: RANSACK 0x100031e0 SYMBOL
// ?RansackParseFormat@@YIHPBD0HPAX@Z

// FUNCTION: RANSACK 0x100035f0 SYMBOL
// ?RansackCreateText@@YIHPBD0HHHHPAVUI_2D@@@Z

// FUNCTION: RANSACK 0x10003970 SYMBOL
// ?RansackParseFormatEx@@YIHPBD0HPAXHHHH@Z

// FUNCTION: RANSACK 0x10003e40 SYMBOL
// ?RansackCreateButton@@YIHPBD0HHHHHHPAXPAVUI_2D@@@Z

// FUNCTION: RANSACK 0x10004610 SYMBOL
// ?RansackDrawTextBlock@@YIHPAVCEdit@@PAVUI_DIALOG_WINDOW@@@Z

// FUNCTION: RANSACK 0x100049e0 SYMBOL
// ?RansackCreateTextBox@@YIHPBD0PAXPAVUI_2D@@H1HH@Z

// FUNCTION: RANSACK 0x10004c80 SYMBOL
// ?RansackFindShipIndex@@YIHPBX@Z

// FUNCTION: RANSACK 0x10004ce0 SYMBOL
// ??0WORLD_DATA@@QAE@XZ

// FUNCTION: RANSACK 0x10004d20 SYMBOL
// ??1WORLD_DATA@@QAE@XZ

// FUNCTION: RANSACK 0x10004d30 SYMBOL
// ?LoadShips@WORLD_DATA@@QAEHXZ

// FUNCTION: RANSACK 0x10005490 SYMBOL
// ?LoadCannons@WORLD_DATA@@QAEHXZ

// FUNCTION: RANSACK 0x100057f0 SYMBOL
// ?LoadNations@WORLD_DATA@@QAEHXZ

// FUNCTION: RANSACK 0x10005970 SYMBOL
// ?LoadOfficers@WORLD_DATA@@QAEHXZ

// FUNCTION: RANSACK 0x10005cf0 SYMBOL
// ?LoadItems@WORLD_DATA@@QAEHXZ

// FUNCTION: RANSACK 0x10005e60 SYMBOL
// ?FindShip@WORLD_DATA@@QAEHPBD@Z

// FUNCTION: RANSACK 0x10005ec0 SYMBOL
// ?LoadSkills@WORLD_DATA@@QAEHXZ

// FUNCTION: RANSACK 0x10006100 SYMBOL
// ?LoadIslands@WORLD_DATA@@QAEHXZ

// FUNCTION: RANSACK 0x10006430 SYMBOL
// ?CheckAll@WORLD_DATA@@QAEXXZ

// FUNCTION: RANSACK 0x100064c0 SYMBOL
// ??0RansackShipExchange@@QAE@XZ

// FUNCTION: RANSACK 0x10006500 SYMBOL
// ??1RansackShipExchange@@QAE@XZ

// FUNCTION: RANSACK 0x10006530 SYMBOL
// ?Create@RansackShipExchange@@UAEXXZ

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
// ?RansackShipExchangeButtonNotify@@YIXPAVCButton@@PAVRansackShipExchange@@@Z

// FUNCTION: RANSACK 0x10007f60 SYMBOL
// ?RansackShipExchangeEditNotify@@YIHPAVCEdit@@PAVRansackShipExchange@@@Z

// FUNCTION: RANSACK 0x100080b0 SYMBOL
// ?RansackShipExchangeSwapCallback@@YIXKK@Z

// FUNCTION: RANSACK 0x100080c0 SYMBOL
// ??0RansackTransfer@@QAE@XZ

// FUNCTION: RANSACK 0x10008110 SYMBOL
// ?Activate@RansackTransfer@@UAEHXZ

// FUNCTION: RANSACK 0x10008120 SYMBOL
// ??1RansackTransfer@@QAE@XZ

// FUNCTION: RANSACK 0x10008160 SYMBOL
// ?Create@RansackTransfer@@UAEXXZ

// FUNCTION: RANSACK 0x10008df0 SYMBOL
// ?Show@RansackTransfer@@UAEXXZ

// FUNCTION: RANSACK 0x100090e0 SYMBOL
// ?Update@RansackTransfer@@UAEHXZ

// FUNCTION: RANSACK 0x100093e0 SYMBOL
// ?Render@RansackTransfer@@QAEPAVFONT@@XZ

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
// ?RansackTransferButtonNotify@@YIXPAVCButton@@PAVRansackTransfer@@@Z

// FUNCTION: RANSACK 0x1000a3d0 SYMBOL
// ?RansackTransferEditNotify@@YIHPAVCEdit@@PAVRansackTransfer@@@Z

// FUNCTION: RANSACK 0x1000a520 SYMBOL
// ?RansackTransferShipDescNotify@@YIHPAVCEdit@@PAVRansackTransfer@@@Z

// FUNCTION: RANSACK 0x1000a660 SYMBOL
// ?RansackTransferShopDescNotify@@YIHPAVCEdit@@PAVRansackTransfer@@@Z

// FUNCTION: RANSACK 0x1000a7a0 SYMBOL
// ??1RansackPath@@QAE@XZ

// FUNCTION: RANSACK 0x1000a7b0 SYMBOL
// ?SelectItem@RansackTransfer@@QAEHH@Z

// FUNCTION: RANSACK 0x1000a870 SYMBOL
// ?RansackTransferListNotify@@YIHPAVCEdit@@PAVRansackTransfer@@@Z

// FUNCTION: RANSACK 0x1000a8c0 SYMBOL
// ??0CControl@@QAE@XZ

// FUNCTION: RANSACK 0x1000a910 SYMBOL
// ?SetTitle@CControl@@UAEXPBD@Z

// FUNCTION: RANSACK 0x1000a950 SYMBOL
// ?ProcessMessage@CControl@@UAEKPAHKKK@Z

// FUNCTION: RANSACK 0x1000a960 SYMBOL
// ?SetEnabled@CControl@@UAEXK@Z

// FUNCTION: RANSACK 0x1000a970 SYMBOL
// ?PointInRect@CControl@@UAEKPAH0@Z

// FUNCTION: RANSACK 0x1000a9b0 SYMBOL
// ?SetWidth@CControl@@UAEKK@Z

// FUNCTION: RANSACK 0x1000a9c0 SYMBOL
// ?OffsetRect@CControl@@UAEKHH@Z

// FUNCTION: RANSACK 0x1000aa00 SYMBOL
// ??0CButton@@QAE@PAVAPI2D@@@Z

// FUNCTION: RANSACK 0x1000aa70 SYMBOL
// ?Setup@CButton@@QAEHKPAUtagRECT@@KKP6IXPAXK@ZK@Z

// FUNCTION: RANSACK 0x1000aac0 SYMBOL
// ?Update@CButton@@UAEXXZ

// FUNCTION: RANSACK 0x1000ab00 SYMBOL
// ?SetState@CButton@@QAEXH@Z

// FUNCTION: RANSACK 0x1000ab20 SYMBOL
// ?SetEnabledState@CButton@@QAEXH@Z

// FUNCTION: RANSACK 0x1000ab70 SYMBOL
// ?SetEnabled@CButton@@UAEXK@Z

// FUNCTION: RANSACK 0x1000aba0 SYMBOL
// ?PointInRect@CButton@@UAEKPAH0@Z

// FUNCTION: RANSACK 0x1000abb0 SYMBOL
// ?ProcessMessage@CButton@@UAEKPAHKKK@Z

// FUNCTION: RANSACK 0x1000af00 SYMBOL
// ??0CEdit@@QAE@XZ

// FUNCTION: RANSACK 0x1000af30 SYMBOL
// ??1CControl@@QAE@XZ

// FUNCTION: RANSACK 0x1000af40 SYMBOL
// ?Setup@CEdit@@QAEHKPAUtagRECT@@PBDHKP6IXPAXK@ZK@Z

// FUNCTION: RANSACK 0x1000b090 SYMBOL
// ?Layout@CEdit@@QAEHHPBDH@Z

// FUNCTION: RANSACK 0x1000b280 SYMBOL
// ?SetText@CEdit@@QAEXPBD@Z

// FUNCTION: RANSACK 0x1000b300 SYMBOL
// ?SetIntText@CEdit@@QAEXH@Z

// FUNCTION: RANSACK 0x1000b3c0 SYMBOL
// ?SetInputEnabled@CEdit@@QAEHH@Z

// FUNCTION: RANSACK 0x1000b3d0 SYMBOL
// ?Update@CEdit@@UAEXXZ

// FUNCTION: RANSACK 0x1000b520 SYMBOL
// ?SetEnabled@CEdit@@UAEXK@Z

// FUNCTION: RANSACK 0x1000b540 SYMBOL
// ?InputChar@CEdit@@QAEHI@Z

// FUNCTION: RANSACK 0x1000b640 SYMBOL
// ?HandleKey@CEdit@@QAEXH@Z

// FUNCTION: RANSACK 0x1000b860 SYMBOL
// ?OnNotify@CEdit@@UAEXXZ

// FUNCTION: RANSACK 0x1000b890 SYMBOL
// ?ProcessMessage@CEdit@@UAEKPAHKKK@Z

// FUNCTION: RANSACK 0x1000ba60 SYMBOL
// ?RansackFindToken@@YIPBDPBD0@Z

// FUNCTION: RANSACK 0x1000bb20 SYMBOL
// ??0RansackPath@@QAE@PBD00@Z

// FUNCTION: RANSACK 0x1000bc00 SYMBOL
// ?ResolveTemplate@RansackPath@@QAEXPAD@Z

// FUNCTION: RANSACK 0x1000bd80 SYMBOL
// ?ResolveKey@RansackPath@@QAEXPADPBD@Z

// FUNCTION: RANSACK 0x1000bdb0 SYMBOL
// ?ResolveApp@RansackPath@@QAEPBDPBDPAD@Z

// FUNCTION: RANSACK 0x1000c020 SYMBOL
// ?ReadKey@RansackPath@@QAEXPBD0PAD@Z

// FUNCTION: RANSACK 0x1000c130 SYMBOL
// ?GetKey@RansackPath@@QAEPADPBD0@Z

// FUNCTION: RANSACK 0x1000c250 SYMBOL
// ?GetKeyInto@RansackPath@@QAEXPBD0PAD@Z

// FUNCTION: RANSACK 0x1000c3b0 SYMBOL
// ?GetRectKey@RansackPath@@QAEXPBD0PAHMM@Z

// FUNCTION: RANSACK 0x1000c550 SYMBOL
// ?GetIntList@RansackPath@@QAEXPBD0PAHH@Z

// FUNCTION: RANSACK 0x1000c6b0 SYMBOL
// ??0UI_2D@@QAE@PAVVAPI@@PAX@Z

// FUNCTION: RANSACK 0x1000c750 SYMBOL
// ??1UI_2D@@QAE@XZ

// FUNCTION: RANSACK 0x1000c7b0 SYMBOL
// ?SetViewport@UI_2D@@QAEXHH@Z

// FUNCTION: RANSACK 0x1000c7d0 SYMBOL
// ?CreateButton@UI_2D@@QAEPAVCButton@@HPAUtagRECT@@HHP6IXPAXK@ZK@Z

// FUNCTION: RANSACK 0x1000c870 SYMBOL
// ?CreateTextPanel@UI_2D@@QAEPAVCEdit@@HPAUtagRECT@@PAVFONT@@PBDHHP6IXPAXK@ZK@Z

// FUNCTION: RANSACK 0x1000c910 SYMBOL
// ?CreateEditBox@UI_2D@@QAEPAVCScrollBar@@HPAUtagRECT@@HP6IXPAXK@ZK@Z

// FUNCTION: RANSACK 0x1000c9b0 SYMBOL
// ?AttachEditBoxButtons@UI_2D@@QAEXPAVCScrollBar@@PAUtagRECT@@1HH@Z

// FUNCTION: RANSACK 0x1000cb30 SYMBOL
// ?Reset@UI_2D@@QAEHXZ

// FUNCTION: RANSACK 0x1000cb90 SYMBOL
// ?SetModal@UI_2D@@QAEHH@Z

// FUNCTION: RANSACK 0x1000cc50 SYMBOL
// ?ProcessEvent@UI_2D@@QAEHPAUtagPOINT@@HHH@Z

// FUNCTION: RANSACK 0x1000d090 SYMBOL
// ?BlendSurfaces@FONT@@QAEXHH@Z

// FUNCTION: RANSACK 0x1000d330 SYMBOL
// ?ClipBlit@FONT@@QAEXHPAUtagRECT@@0@Z

// FUNCTION: RANSACK 0x1000d470 SYMBOL
// ??0FONT@@QAE@PAVVAPI@@PAVAPI2D@@@Z

// FUNCTION: RANSACK 0x1000d560 SYMBOL
// ??1FONT@@QAE@XZ

// FUNCTION: RANSACK 0x1000d5e0 SYMBOL
// ?GetFont@FONT@@QAEHPADH@Z

// FUNCTION: RANSACK 0x1000d840 SYMBOL
// ?RansackDrawText@@YAJPAVFONT@@PADHHHHHHKPBDZZ

// FUNCTION: RANSACK 0x1000dc40 SYMBOL
// ?MeasureText@FONT@@QAEPAHPADHHPBDPAH2@Z

// FUNCTION: RANSACK 0x1000dd00 SYMBOL
// ?GetFontId@FONT@@QAEHPBDH@Z

// FUNCTION: RANSACK 0x1000dd20 SYMBOL
// ?MeasureFont@FONT@@QAEPAHHPBDPAH1@Z

// FUNCTION: RANSACK 0x1000ddd0 SYMBOL
// ?Reset@CScrollBar@@QAEHXZ

// FUNCTION: RANSACK 0x1000ddf0 SYMBOL
// ??0CScrollBar@@QAE@XZ

// FUNCTION: RANSACK 0x1000de10 SYMBOL
// ?Setup@CScrollBar@@QAEHHPAUtagRECT@@HP6IXPAXK@ZK@Z

// FUNCTION: RANSACK 0x1000dea0 SYMBOL
// ?SetEnabled@CScrollBar@@UAEXK@Z

// FUNCTION: RANSACK 0x1000deb0 SYMBOL
// ?UpdateScrollBar@CScrollBar@@QAEXXZ

// FUNCTION: RANSACK 0x1000dfd0 SYMBOL
// ?SetPageSize@CScrollBar@@QAEXH@Z

// FUNCTION: RANSACK 0x1000dff0 SYMBOL
// ?SetScrollPos@CScrollBar@@QAEXH@Z

// FUNCTION: RANSACK 0x1000e070 SYMBOL
// ?SetScrollRange@CScrollBar@@QAEXHHH@Z

// FUNCTION: RANSACK 0x1000e0d0 SYMBOL
// ?ProcessMessage@CScrollBar@@UAEKPAHKKK@Z

// FUNCTION: RANSACK 0x1000e0e0 SYMBOL
// ?RansackRegisterApi2D@@YIHPAVAPI2D@@@Z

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
// ??0UI_MANAGER@@QAE@XZ

// FUNCTION: RANSACK 0x1000ebf0 SYMBOL
// ?Add@UI_MANAGER@@QAEXPAX@Z

// FUNCTION: RANSACK 0x1000ec70 SYMBOL
// ?Remove@UI_MANAGER@@QAEHPAX@Z

// FUNCTION: RANSACK 0x1000ecf0 SYMBOL
// ?Update@UI_MANAGER@@QAEHXZ

// FUNCTION: RANSACK 0x1000edd0 SYMBOL
// ?MouseMove@UI_MANAGER@@QAEHH@Z

// FUNCTION: RANSACK 0x1000eea0 SYMBOL
// ?Notify@UI_MANAGER@@QAEHPAX@Z

// FUNCTION: RANSACK 0x1000eee0 SYMBOL
// ?BringToFront@UI_MANAGER@@QAEXH@Z

// FUNCTION: RANSACK 0x1000ef50 SYMBOL
// ?Dispatch@UI_MANAGER@@QAEHHHH@Z

// VTABLE: RANSACK 0x10017100
class IDF {};
// VTABLE: RANSACK 0x10017108
class UI_DIALOG_WINDOW {};
// VTABLE: RANSACK 0x10017140
class Entity {};
// VTABLE: RANSACK 0x10017164
class RansackEntity {};
// VTABLE: RANSACK 0x100171a8
class RansackShipExchange {};
// VTABLE: RANSACK 0x100171d8
class RansackTransfer {};
// VTABLE: RANSACK 0x10017218
class CControl {};
// VTABLE: RANSACK 0x10017238
class CButton {};
// VTABLE: RANSACK 0x10017258
class CEdit {};
// VTABLE: RANSACK 0x10017278
class CScrollBar {};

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
// _srand
// LIBRARY: RANSACK 0x1000f476 SYMBOL
// _rand
// LIBRARY: RANSACK 0x1000f494 SYMBOL
// _sprintf
// LIBRARY: RANSACK 0x1000f4e6 SYMBOL
// _sscanf
// LIBRARY: RANSACK 0x1000f520 SYMBOL
// __chkstk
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
