#include <windows.h>
#include "game_data.h"
#include "log.h"
#include "sound_api.h"
#include "api2d.h"
#include "STATUS.h"

float g_editHelpExtraWidth = 20.0f;
extern const float g_zeroFloat = 0.0f;
float g_rankThresholdScale = 1.91999996f;
float g_scaleYBaseFactor = 0.00166666671f;
float g_scaleXBaseFactor = 0.00124999997f;
float g_fontScaleBias = 0.100000001f;
float g_oneFloat = 1.0f;
float g_half = 0.5f;
double g_typeIconScale = 1.2;
float g_cargoWeightScale = 0.0500000007f;
float g_wheelDeltaScale = 0.00833333377f;
float g_riggingBitScale = 0.03125f;
float g_percentScale = 100.0f;
float g_cursorOffsetScale = 3.0f;
float g_scrollThumbPadding = 40.0f;
float g_screenBaseHeight = 600.0f;
float g_screenRoundingBias = 0.300000012f;
float g_screenBaseWidth = 800.0f;

VAPI *g_api = 0;
VAPI_DISPATCH_OBJECT *g_dispatch = 0;
API2D *g_api2d = 0;
LOG *g_log = 0;
FONT *g_uiFont = 0;
LOCALIZED_PATH *g_path = 0;
WORLD_DATA *g_data = 0;
PLAYER *g_player = 0;
STATUS_UI_MANAGER g_ui;
API2D *g_api2dGlobal = 0;
dword g_surfaces[UI_SURFACE_CAPACITY];
int g_surfaceCount = 0;
char g_cacheNames[UI_SURFACE_CAPACITY][UI_SURFACE_PATH_CAPACITY];
dword g_surfaceDefault = -1;
int g_defaultValueB = 3000;
int g_defaultValueC = 3000;
float g_scaleX = 1.0f;
float g_scaleY = 1.0f;
int g_currentSurface = -1;
char g_texturePath[STATUS_TEXTURE_PATH_CAPACITY];

CLogBook *g_logBook = 0;
CSChest *g_chest = 0;
CSGoods *g_goods = 0;
CSShip *g_ship = 0;
CSStuff *g_stuff = 0;

RECT g_screenRect = {0, 0, 0, 0};
int g_textureTrans = 0;
int g_textureWhite = 0;
ENGINE_CONFIG *g_localeInfo = 0;
char g_languageName[STATUS_LANGUAGE_NAME_CAPACITY];
byte g_unk_25D68[0x154];
float g_scaleXBase = 0.0f;
float g_scaleYBase = 0.0f;
int g_fontScale = 0;
int *g_playerCrewPtr = 0;
int *g_playerRankNumPtr = 0;
int g_typeImages[STATUS_TYPE_IMAGE_ROW_COUNT][STATUS_TYPE_IMAGE_COLUMN_COUNT];
int g_mainSurface = 0;
int g_scrollThumbTopImage = 0;
int g_scrollThumbMiddleImage = 0;
int g_scrollThumbBottomImage = 0;
int g_scrollButtonImages[STATUS_SCROLL_BUTTON_COUNT][STATUS_SCROLL_BUTTON_IMAGE_COUNT];
char g_logbookEmptyText[STATUS_EMPTY_TEXT_CAPACITY];
char g_logbookNoPageText[STATUS_EMPTY_TEXT_CAPACITY];
int *g_playerGoldPtr = 0;
STATUS_TAVERN_INFO *g_tavernInfo = 0;
PLAYER *g_partyPlayer = 0;
int g_partyShipIndex = 0;
int g_partyIndex = 0;
int g_partyCount = 0;
PLAYER *g_party[STATUS_PARTY_CAPACITY];

char g_stateSuffixes[UI_BUTTON_SUFFIX_COUNT][UI_BUTTON_SUFFIX_CAPACITY] = {"-nor", "-hi", "-down", "-dis"};
int g_currentScreen = -1;
int g_faceImage = -1;
UI_PANEL *g_screens[STATUS_SCREEN_COUNT];
int g_prevScreen = 0;
int g_screenChanged = 0;
int g_screenFlag = 0;
char g_emptyPathDir[STATUS_EMPTY_PATH_CAPACITY];
int g_goodsSelectCounter = 0;
int g_goodsTexturePrefix = 0;
char g_officerNormalPrefix[STATUS_EMPTY_TEXT_CAPACITY];
char g_officerSelectedPrefix[STATUS_EMPTY_TEXT_CAPACITY];
char g_skillSelectedPrefix[STATUS_EMPTY_TEXT_CAPACITY];
char g_skillNormalPrefix[STATUS_EMPTY_TEXT_CAPACITY];
char g_officerSkillEmptySign[STATUS_EMPTY_TEXT_CAPACITY];
char g_officerEmptyText[STATUS_EMPTY_TEXT_CAPACITY];
char g_crewAvailableEmptyText[STATUS_EMPTY_TEXT_CAPACITY];
char g_crewModeEmptyText[STATUS_EMPTY_TEXT_CAPACITY];
char g_crewPriceEmptyText[STATUS_EMPTY_TEXT_CAPACITY];
char g_crewAmountEmptyText[STATUS_EMPTY_TEXT_CAPACITY];
VAPI_DISPATCH_OBJECT *g_dispatchUi = 0;
VAPI *g_uiApi = 0;
API2D *g_uiApi2d = 0;
SOUND_API *g_sound = 0;
char g_defaultStrings[STATUS_DEFAULT_STRING_CAPACITY];
char g_emptyLanguage[STATUS_EMPTY_LANGUAGE_CAPACITY];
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
