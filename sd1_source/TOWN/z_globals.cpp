// Module globals (TOWN reference .data layout).
#include <windows.h>
#include "sound_api.h"
#include "api2d.h"
#include "TOWN.h"

TWN_PATH *g_townPath = 0;
TWN_FONT *g_townFont = 0;
VAPI *g_api = 0;
VAPI_DISPATCH_OBJECT *g_dispatch = 0;
API2D *g_api2d = 0;
SOUND_API *g_soundApi = 0;
API2D *g_renderer = 0;
TWN_DATA *g_worldData = 0;

dword g_requestedScreen = 0xFFFFFFFF;
dword g_faceImage = 0xFFFFFFFF;
dword g_shipIndex = 1;
dword g_priceModifier = 0;
dword g_whiteOverlayImage = 0;
dword g_tradeSkillBonus = 0;
dword g_fleetCount = 0;
dword g_activeScreen = 0;

dword g_frameImages[32][8];
dword g_decorImages[10][8];

dword g_mainSurface = 0;
dword g_sliderImages[3];
dword g_scrollUpNormal = 0;
dword g_scrollUpHot = 0;
dword g_scrollUpDown = 0;
dword g_scrollDownNormal = 0;
dword g_scrollDownHot = 0;
dword g_scrollDownDown = 0;
dword g_gameInfo = 0;
TWN_WINDOW_BASE *g_screenWindows[32];
dword g_screenSwitchPending = 0;
dword g_regionFlags = 0;
dword g_lastFrameDelta = 0;
dword g_regionEntry = 0;
void *g_tradeWindow = 0;
void *g_shipyardWindow = 0;
void *g_dialogWindow = 0;
void *g_playerShip = 0;
void *g_selectedShip = 0;
dword g_goldPtr = 0;
int *g_shipRankNumPtr = 0;
void *g_crewCurPtr = 0;
dword g_unk_1F550 = 0;
dword g_framesPerSecond = 0;
dword g_secondAccumulator = 0;
dword g_frameCounter = 0;
char g_emptyPathDir[4];
char g_emptyFramePrefix[4];
char g_emptyDecorPrefix[4];
char g_emptyCharsText[4];
char g_emptyGoodsPrefix[4];
char g_emptyTitleText[4];
char g_emptyShipNameText[4];
char g_emptyShopNameText[4];
dword g_twn2dDispatch = 0;
dword g_twn2dApi = 0;
dword g_twn2dApi2d = 0;
dword g_twn2dSound = 0;
dword g_blendPixel0 = 0;
dword g_srcPitch = 0;
dword g_blendGreenMask = 0;
dword g_dstPitch = 0;
dword g_blendWidth = 0;
dword g_blendPixel1 = 0;
dword g_blendHeight = 0;
dword g_blendCol = 0;
byte g_blendShift[4];
dword g_blendRow = 0;
dword g_blendFillColor = 0;
char g_fontLanguage[4];
char g_surfacePathCache[0x400][128];
dword g_trackedSurfaces[0x400];
dword g_trackedSurfaceCount = 0;
word g_pathPrefixWordA = 0;
word g_pathPrefixWordB = 0;

dword g_draggedSurface = 0xFFFFFFFF;
dword g_dragOffsetX = 3000;
dword g_dragOffsetY = 3000;
float g_scaleX = 1.0f;
float g_scaleY = 1.0f;
dword g_currentSurface = 0xFFFFFFFF;
float g_uiScaleX = 0.0f;
float g_uiScaleY = 0.0f;
char g_readKeyDefault[4];
char g_getKeyDefault[4];
char g_templateDefault[4];

dword g_screenLeft = 0;
dword g_screenTop = 0;
dword g_screenRight = 0;
dword g_screenBottom = 0;
dword g_transparentOverlay = 0;
TWN_UI_MANAGER g_uiManager;

char g_emptyWeaponPrefix[4];
char g_emptyShipName[4];
char g_emptyShipImagePrefix[4];
char g_emptyIslandTitle[4];
char g_emptyHullText[4];
char g_emptyRigText[4];
char g_emptyBuyText[4];
char g_emptyHullSumText[4];
char g_emptyRigSumText[4];
char g_minusSign[4];
void *g_fleetShips[8];

char g_pathPrefix[4096];
