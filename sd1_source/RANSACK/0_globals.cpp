#include "RANSACK.h"
#include "sound_api.h"
#include "api2d.h"

RansackPath *g_ransackPath = 0;
FONT *g_ransackFont = 0;
VAPI *g_api = 0;
VAPI_DISPATCH_OBJECT *g_dispatch = 0;
API2D *g_api2d = 0;
SOUND_API *g_soundApi = 0;
API2D *g_renderer = 0;

char RansackButtonSuffixes[UI_BUTTON_SUFFIX_COUNT][UI_BUTTON_SUFFIX_CAPACITY] = {"-nor", "-hi", "-down", "-dis"};
int g_requestedScreen = -1;
int g_ownShipIndex = -1;
int g_targetShipIndex = -1;
dword g_playerRankNum = 2;
dword g_clearTargetHullOnExit = 1;
dword g_backgroundImage = -1;
dword g_backgroundOffsetX = 3000;
float g_scaleX = 1.0f;
float g_scaleY = 1.0f;
int g_currentSurface = -1;

RECT g_screenRect = {0, 0, 0, 0};
dword g_shadowImage = 0;
dword g_whiteImage = 0;
WORLD_DATA *g_worldData = 0;

int g_activeScreen = 0;
dword g_frameImages[RANSACK_FRAME_IMAGE_COUNT][RANSACK_FRAME_IMAGE_COLUMN_COUNT] = {0};
float g_uiScaleX = 0.0f;
float g_uiScaleY = 0.0f;
dword g_decorImages[RANSACK_DECOR_IMAGE_COUNT][RANSACK_DECOR_IMAGE_COLUMN_COUNT] = {0};
int g_mainSurface = 0;
dword g_sliderImages[UI_SLIDER_IMAGE_COUNT] = {0};
dword g_unk_1BE44 = 0;
dword g_typeImages[RANSACK_TYPE_IMAGE_COUNT][RANSACK_FRAME_IMAGE_COLUMN_COUNT];
dword g_decorImageUp = 0;
dword g_decorImageDown = 0;
dword g_decorImageVLine = 0;
dword g_decorImageUp2 = 0;
dword g_decorImageDown2 = 0;
dword g_decorImageVLine2 = 0;
dword g_scrollUpNormal = 0;
dword g_scrollUpHot = 0;
dword g_scrollUpDown = 0;
dword g_scrollDownNormal = 0;
dword g_scrollDownHot = 0;
dword g_scrollDownDown = 0;
ENGINE_CONFIG *g_gameInfo = 0;
UI_WINDOW_BASE *g_screenWindows[RANSACK_SCREEN_WINDOW_COUNT];

dword g_screenSwitchPending = 0;
dword g_lastFrameDelta = 0;
RansackTransfer *g_transferWindow = 0;
RansackShipExchange *g_shipExchangeWindow = 0;
UI_DIALOG_WINDOW *g_dialogWindow = 0;
PLAYER *g_ownShip = 0;
PLAYER *g_targetShip = 0;
int *g_goldPtr = 0;
void *g_crewCurPtr = 0;
dword g_framesPerSecond = 0;
dword g_secondAccumulator = 0;
dword g_frameCounter = 0;
VAPI_DISPATCH_OBJECT *g_ransack2dDispatch = 0;
VAPI *g_ransack2dApi = 0;
API2D *g_ransack2dApi2d = 0;
SOUND_API *g_ransack2dSound = 0;
dword g_blendPixel0 = 0;
dword g_srcPitch = 0;
dword g_blendGreenMask = 0;
dword g_dstPitch = 0;
dword g_blendWidth = 0;
dword g_blendPixel1 = 0;
dword g_blendHeight = 0;
dword g_blendCol = 0;
dword g_blendRow = 0;
dword g_blendFillColor = 0;
dword g_trackedSurfaces[UI_TRACKED_SURFACE_CAPACITY];
dword g_trackedSurfaceCount = 0;

char g_pathPrefix[RANSACK_PATH_PREFIX_CAPACITY];
char g_templateDelimiter = '#';
char g_appDelimiter = '@';
char g_assetDelimiter = ',';
char g_emptyShipName[RANSACK_EMPTY_TEXT_CAPACITY];
char g_emptyShopName[RANSACK_EMPTY_TEXT_CAPACITY];
char g_readKeyDefault[UI_DEFAULT_KEY_CAPACITY];
char g_getKeyDefault[UI_DEFAULT_KEY_CAPACITY];
char g_blendShift[RANSACK_BLEND_SHIFT_CAPACITY];
char g_fontLanguage[UI_FONT_LANGUAGE_CAPACITY];
char g_emptyPathDir[RANSACK_EMPTY_TEXT_CAPACITY];
char g_emptyFramePrefix[RANSACK_EMPTY_TEXT_CAPACITY];
char g_emptyDecorPrefix[RANSACK_EMPTY_TEXT_CAPACITY];
char g_emptyShipImagePrefix[RANSACK_EMPTY_TEXT_CAPACITY];
char g_emptyShipTypeName[RANSACK_EMPTY_TEXT_CAPACITY];
char g_emptyGoodsPrefix[RANSACK_EMPTY_TEXT_CAPACITY];
char g_surfacePathCache[UI_TRACKED_SURFACE_CAPACITY][UI_SURFACE_PATH_CAPACITY];
word g_pathPrefixWordA = 0;
word g_pathPrefixWordB = 0;

UI_MANAGER g_uiManager;
