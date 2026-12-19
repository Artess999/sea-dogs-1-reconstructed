#include <windows.h>
#include "STATUS.h"

// Mutable module state and read-only constants (reference .rdata/.data/.bss).

float g_flt20 = 20.0f;                 // 0x1001d320
float g_flt0 = 0.0f;                   // 0x1001d324
float g_flt192 = 1.91999996f;          // 0x1001d328
float g_flt001666 = 0.00166666671f;    // 0x1001d480
float g_flt00125 = 0.00124999997f;     // 0x1001d484
float g_flt01 = 0.100000001f;          // 0x1001d488
float g_flt10 = 1.0f;                  // 0x1001d48c
float g_flt05 = 0.5f;                  // 0x1001d490
double g_dbl12 = 1.2;                  // 0x1001d498
float g_flt005 = 0.0500000007f;        // 0x1001d4a0
float g_flt000833 = 0.00833333377f;    // 0x1001d7c0
float g_flt003125 = 0.03125f;          // 0x1001dc5c
float g_flt100 = 100.0f;               // 0x1001dc60
float g_flt30 = 3.0f;                  // 0x1001dc64
float g_flt40 = 40.0f;                 // 0x1001df68
float g_flt600 = 600.0f;               // 0x1001df6c
float g_flt03 = 0.300000012f;          // 0x1001df70
float g_flt800 = 800.0f;               // 0x1001df74

STATUS_API *g_api = 0;                 // 0x10025EC0
VAPI_DISPATCH_OBJECT *g_dispatch = 0;  // 0x10025EC4
STATUS_API2D *g_api2d = 0;             // 0x10025EC8
LOG *g_log = 0;                        // 0x10025638
STATUS_FONT *ArgList = 0;              // 0x10025EDC
STATUS_PATH *lpFileName = 0;           // 0x10025EBC
STATUS_DATA *g_data = 0;               // 0x1002451C
STATUS_PLAYER *g_player = 0;           // 0x10025EF4
STATUS_UI_MANAGER g_ui;                // 0x100242C8
STATUS_API2D *g_api2dGlobal = 0;       // 0x100486C4
dword g_surfaces[0x400];               // 0x10045FB8
int g_surfaceCount = 0;                // 0x10046FB8
char g_cacheNames[0x400][0x80];        // 0x10025FB8
dword g_field234F0 = 1;                // 0x100234F0
dword g_surfaceDefault = 0xFFFFFFFF;   // 0x10023460
int g_defaultValueB = 3000;            // 0x10023464
int g_defaultValueC = 3000;            // 0x10023468
float g_scaleX = 1.0f;                 // 0x1002346C
float g_scaleY = 1.0f;                 // 0x10023470
dword g_currentSurface = 0xFFFFFFFF;   // 0x10023474
char ReturnedString[0x1000];           // 0x10024528

CLogBook *g_logBook = 0;               // 0x10025EF0
CSChest *g_chest = 0;                  // 0x10025EEC
CSGoods *g_goods = 0;                  // 0x10025EE4
CSShip *g_ship = 0;                    // 0x10025EE8
CSStuff *g_stuff = 0;                  // 0x10025EE0

RECT g_screenRect = { 0, 0, 0, 0 };    // 0x100242B0
int g_textureTrans = 0;                // 0x100242C0
int g_textureWhite = 0;                // 0x10024318
STATUS_GAME_INFO *g_localeInfo = 0;     // 0x10025C14
char g_languageName[0x100];            // 0x10025C68
byte g_field25D68[0x154];              // 0x10025D68 .. 0x10025EBB
float g_scaleXBase = 0.0f;             // 0x10025A48
float g_scaleYBase = 0.0f;             // 0x10025A90
float g_fontScale = 0.0f;              // 0x10025A4C
int *g_field2563C = 0;                 // 0x1002563C
int *g_field25644 = 0;                 // 0x10025644
int g_field25658[64];                  // 0x10025658
int g_field25BD4 = 0;                  // 0x10025BD4
int g_field25BD8 = 0;                  // 0x10025BD8
int g_field25BDC = 0;                  // 0x10025BDC
int g_field25BE0 = 0;                  // 0x10025BE0
int g_field25BEC = 0;                  // 0x10025BEC
char g_field24080[4];                   // 0x10024080
char g_field24084[4];                   // 0x10024084
int *g_field24088 = 0;                 // 0x10024088
STATUS_TAVERN_INFO *g_stuff_tavern = 0; // 0x10025ED0
STATUS_PLAYER *g_field25EF8 = 0;       // 0x10025EF8
int g_field25EFC = 0;                  // 0x10025EFC
int g_field24520 = 0;                  // 0x10024520
int g_field25528 = 0;                  // 0x10025528
STATUS_PLAYER *g_party[8];             // 0x1002408C

int g_field21934 = -1;                 // 0x10021934
UI_PANEL *g_screens[5];
int g_currentScreen = -1;
int g_prevScreen = 0;
int g_screenChanged = 0;
int g_screenFlag = 0;
char g_field25F00[8];                 // 0x10025F00
int g_field25F10 = 0;                  // 0x10025F10
int g_field25F14 = 0;
char g_field25F28[4];
char g_field25F2C[4];
char g_field25F30[4];
char g_field25F34[4];
char g_field25F38[4];
char g_field25F3C[4];
char g_field25F40[4];
char g_field25F44[4];
char g_field25F48[4];
char g_field25F4C[4];
VAPI_DISPATCH_OBJECT *g_dispatchUi = 0;
STATUS_API *g_uiApi = 0;
STATUS_API2D *g_uiApi2d = 0;
STATUS_SOUND_API *g_sound = 0;
char g_stateSuffixes[4][20] = { "-nor", "-hi", "-down", "-dis" };
char g_defaultStrings[12];
char g_emptyLanguage[8];
char g_texturePrefixA[4];
char g_texturePrefixB[4];
dword g_blendSrcPitch = 0;
dword g_blendDstPitch = 0;
dword g_blendColorKey = 0;
dword g_blendAvg = 0;
byte g_blendShift = 0;
int g_blendWidth = 0;
int g_blendHeight = 0;
dword g_blendRow = 0;
dword g_blendCol = 0;
dword g_blendPixA = 0;
dword g_blendPixB = 0;
