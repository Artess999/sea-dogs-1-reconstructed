#include <windows.h>
#include "sound_api.h"
#include "api2d.h"
#include "TOWN.h"

LOCALIZED_PATH *g_townPath = 0;
FONT *g_townFont = 0;
VAPI *g_api = 0;
VAPI_DISPATCH_OBJECT *g_dispatch = 0;
API2D *g_api2d = 0;
SOUND_API *g_soundApi = 0;
API2D *g_renderer = 0;
WORLD_DATA *g_worldData = 0;

dword g_priceModifier = 0;
dword g_whiteOverlayImage = 0;
dword g_tradeSkillBonus = 0;
dword g_fleetCount = 0;
int g_activeScreen = 0;

dword g_frameImages[TOWN_FRAME_IMAGE_COUNT][TOWN_FRAME_IMAGE_COLUMN_COUNT] = {0};
float g_uiScaleX = 0.0f;
float g_uiScaleY = 0.0f;
dword g_decorImages[TOWN_DECOR_IMAGE_COUNT][TOWN_DECOR_IMAGE_COLUMN_COUNT] = {0};
int g_mainSurface = 0;
dword g_sliderImages[UI_SLIDER_IMAGE_COUNT] = {0};
dword g_unk_1F32C[2] = {0};
dword g_scrollUpNormal = 0;
dword g_scrollUpHot = 0;
dword g_scrollUpDown = 0;
dword g_scrollDownNormal = 0;
dword g_scrollDownHot = 0;
dword g_scrollDownDown = 0;
ENGINE_CONFIG *g_gameInfo = 0;
UI_WINDOW_BASE *g_screenWindows[TOWN_SCREEN_WINDOW_COUNT];
dword g_screenSwitchPending = 0;
dword g_regionFlags = 0;
dword g_lastFrameDelta = 0;
TWN_REGION_ENTRY *g_regionEntry = 0;
TWN_TRADE *g_tradeWindow = 0;
TWN_SHIPYARD *g_shipyardWindow = 0;
UI_DIALOG_WINDOW *g_dialogWindow = 0;
PLAYER *g_playerShip = 0;
PLAYER *g_selectedShip = 0;
int *g_goldPtr = 0;
int *g_shipRankNumPtr = 0;
void *g_crewCurPtr = 0;
dword g_unk_1F550 = 0;
dword g_framesPerSecond = 0;
dword g_secondAccumulator = 0;
dword g_frameCounter = 0;
char g_emptyPathDir[TOWN_EMPTY_TEXT_CAPACITY];
char g_emptyFramePrefix[TOWN_EMPTY_TEXT_CAPACITY];
char g_emptyDecorPrefix[TOWN_EMPTY_TEXT_CAPACITY];
char g_emptyCharsText[TOWN_EMPTY_TEXT_CAPACITY];
char g_emptyGoodsPrefix[TOWN_EMPTY_TEXT_CAPACITY];
char g_emptyTitleText[TOWN_EMPTY_TEXT_CAPACITY];
char g_emptyShipNameText[TOWN_EMPTY_TEXT_CAPACITY];
char g_emptyShopNameText[TOWN_EMPTY_TEXT_CAPACITY];
VAPI_DISPATCH_OBJECT *g_twn2dDispatch = 0;
VAPI *g_twn2dApi = 0;
API2D *g_twn2dApi2d = 0;
SOUND_API *g_twn2dSound = 0;
dword g_blendPixel0 = 0;
dword g_srcPitch = 0;
dword g_blendGreenMask = 0;
dword g_dstPitch = 0;
dword g_blendWidth = 0;
dword g_blendPixel1 = 0;
dword g_blendHeight = 0;
dword g_blendCol = 0;
byte g_blendShift[TOWN_BLEND_SHIFT_CAPACITY];
dword g_blendRow = 0;
dword g_blendFillColor = 0;
char g_fontLanguage[UI_FONT_LANGUAGE_CAPACITY];
char g_surfacePathCache[UI_TRACKED_SURFACE_CAPACITY][UI_SURFACE_PATH_CAPACITY];
dword g_trackedSurfaces[UI_TRACKED_SURFACE_CAPACITY];
dword g_trackedSurfaceCount = 0;
word g_pathPrefixWordA = 0;
word g_pathPrefixWordB = 0;

int g_draggedSurface = -1;
dword g_dragOffsetX = 3000;
dword g_dragOffsetY = 3000;
float g_scaleX = 1.0f;
float g_scaleY = 1.0f;
int g_currentSurface = -1;
char g_readKeyDefault[UI_DEFAULT_KEY_CAPACITY];
char g_getKeyDefault[UI_DEFAULT_KEY_CAPACITY];
char g_templateDefault[TOWN_INI_DEFAULT_VALUE_CAPACITY];

RECT g_screenRect = {0, 0, 0, 0};
dword g_transparentOverlay = 0;
UI_MANAGER g_uiManager;

char g_emptyWeaponPrefix[TOWN_EMPTY_TEXT_CAPACITY];
char g_emptyShipName[TOWN_EMPTY_TEXT_CAPACITY];
char g_emptyShipImagePrefix[TOWN_EMPTY_TEXT_CAPACITY];
char g_emptyIslandTitle[TOWN_EMPTY_TEXT_CAPACITY];
char g_emptyHullText[TOWN_EMPTY_TEXT_CAPACITY];
char g_emptyRigText[TOWN_EMPTY_TEXT_CAPACITY];
char g_emptyBuyText[TOWN_EMPTY_TEXT_CAPACITY];
char g_emptyHullSumText[TOWN_EMPTY_TEXT_CAPACITY];
char g_emptyRigSumText[TOWN_EMPTY_TEXT_CAPACITY];
char g_minusSign[TOWN_MINUS_SIGN_CAPACITY];
PLAYER *g_fleetShips[PLAYER_CHILD_CAPACITY];

char g_pathPrefix[TOWN_PATH_PREFIX_CAPACITY];
