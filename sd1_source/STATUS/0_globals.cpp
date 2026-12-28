#include <windows.h>
#include "game_data.h"
#include "log.h"
#include "sound_api.h"
#include "api2d.h"
#include "STATUS.h"

// Mutable module state and read-only constants (reference .rdata/.data/.bss).

float g_editHelpExtraWidth = 20.0f;         // 0x1001d320
extern const float g_zeroFloat = 0.0f;      // 0x1001d324
float g_rankThresholdScale = 1.91999996f;   // 0x1001d328
float g_scaleYBaseFactor = 0.00166666671f;  // 0x1001d480
float g_scaleXBaseFactor = 0.00124999997f;  // 0x1001d484
float g_fontScaleBias = 0.100000001f;       // 0x1001d488
float g_oneFloat = 1.0f;                    // 0x1001d48c
float g_half = 0.5f;                        // 0x1001d490
double g_typeIconScale = 1.2;               // 0x1001d498
float g_cargoWeightScale = 0.0500000007f;   // 0x1001d4a0
float g_wheelDeltaScale = 0.00833333377f;   // 0x1001d7c0
float g_riggingBitScale = 0.03125f;         // 0x1001dc5c
float g_percentScale = 100.0f;              // 0x1001dc60
float g_cursorOffsetScale = 3.0f;           // 0x1001dc64
float g_scrollThumbPadding = 40.0f;         // 0x1001df68
float g_screenBaseHeight = 600.0f;          // 0x1001df6c
float g_screenRoundingBias = 0.300000012f;  // 0x1001df70
float g_screenBaseWidth = 800.0f;           // 0x1001df74

VAPI *g_api = 0;                       // 0x10025EC0
VAPI_DISPATCH_OBJECT *g_dispatch = 0;  // 0x10025EC4
API2D *g_api2d = 0;                    // 0x10025EC8
LOG *g_log = 0;                        // 0x10025638
FONT *g_uiFont = 0;                    // 0x10025EDC
LOCALIZED_PATH *g_path = 0;            // 0x10025EBC
WORLD_DATA *g_data = 0;                // 0x1002451C
PLAYER *g_player = 0;                  // 0x10025EF4
STATUS_UI_MANAGER g_ui;                // 0x100242C8
API2D *g_api2dGlobal = 0;              // 0x100486C4
dword g_surfaces[0x400];               // 0x10045FB8
int g_surfaceCount = 0;                // 0x10046FB8
char g_cacheNames[0x400][0x80];        // 0x10025FB8
dword g_surfaceDefault = -1;           // 0x10023460
int g_defaultValueB = 3000;            // 0x10023464
int g_defaultValueC = 3000;            // 0x10023468
float g_scaleX = 1.0f;                 // 0x1002346C
float g_scaleY = 1.0f;                 // 0x10023470
int g_currentSurface = -1;             // 0x10023474
char g_texturePath[0x1000];            // 0x10024528

CLogBook *g_logBook = 0;  // 0x10025EF0
CSChest *g_chest = 0;     // 0x10025EEC
CSGoods *g_goods = 0;     // 0x10025EE4
CSShip *g_ship = 0;       // 0x10025EE8
CSStuff *g_stuff = 0;     // 0x10025EE0

RECT g_screenRect = {0, 0, 0, 0};        // 0x100242B0
int g_textureTrans = 0;                  // 0x100242C0
int g_textureWhite = 0;                  // 0x10024318
ENGINE_CONFIG *g_localeInfo = 0;         // 0x10025C14
char g_languageName[0x100];              // 0x10025C68
byte g_unk_25D68[0x154];                 // 0x10025D68 .. 0x10025EBB
float g_scaleXBase = 0.0f;               // 0x10025A48
float g_scaleYBase = 0.0f;               // 0x10025A90
int g_fontScale = 0;                     // 0x10025A4C
int *g_playerCrewPtr = 0;                // 0x1002563C
int *g_playerRankNumPtr = 0;             // 0x10025644
int g_typeImages[64];                    // 0x10025658
int g_mainSurface = 0;                   // 0x10025BD4
int g_scrollThumbTopImage = 0;           // 0x10025BD8
int g_scrollThumbMiddleImage = 0;        // 0x10025BDC
int g_scrollThumbBottomImage = 0;        // 0x10025BE0
int g_scrollButtonImages = 0;            // 0x10025BEC
char g_logbookEmptyText[4];              // 0x10024080
char g_logbookNoPageText[4];             // 0x10024084
int *g_playerGoldPtr = 0;                // 0x10024088
STATUS_TAVERN_INFO *g_tavernInfo = 0;    // 0x10025ED0
PLAYER *g_partyPlayer = 0;               // 0x10025EF8
int g_partyShipIndex = 0;                // 0x10025EFC
int g_partyIndex = 0;                    // 0x10024520
int g_partyCount = 0;                    // 0x10025528
PLAYER *g_party[8];                      // 0x1002408C

char g_stateSuffixes[4][20] = {"-nor", "-hi", "-down", "-dis"};
int g_currentScreen = -1;
int g_faceImage = -1;  // 0x10021934
UI_PANEL *g_screens[5];
int g_prevScreen = 0;
int g_screenChanged = 0;
int g_screenFlag = 0;
char g_emptyPathDir[8];        // 0x10025F00
int g_goodsSelectCounter = 0;  // 0x10025F10
int g_goodsTexturePrefix = 0;
char g_officerNormalPrefix[4];
char g_officerSelectedPrefix[4];
char g_skillSelectedPrefix[4];
char g_skillNormalPrefix[4];
char g_officerSkillEmptySign[4];
char g_officerEmptyText[4];
char g_crewAvailableEmptyText[4];
char g_crewModeEmptyText[4];
char g_crewPriceEmptyText[4];
char g_crewAmountEmptyText[4];
VAPI_DISPATCH_OBJECT *g_dispatchUi = 0;
VAPI *g_uiApi = 0;
API2D *g_uiApi2d = 0;
SOUND_API *g_sound = 0;
char g_defaultStrings[12];
char g_emptyLanguage[8];
word g_texturePrefixA = 0;
word g_texturePrefixB = 0;
dword g_blendSrcPitch = 0;
dword g_blendDstPitch = 0;
dword g_blendColorKey = 0;
dword g_blendAvg = 0;
byte g_blendShift = 0;
dword g_blendWidth = 0;
dword g_blendHeight = 0;
dword g_blendRow = 0;
dword g_blendCol = 0;
dword g_blendPixA = 0;
dword g_blendPixB = 0;
