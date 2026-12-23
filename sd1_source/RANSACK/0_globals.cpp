// Module globals for RANSACK (ref .data layout).
#include "RANSACK.h"
#include "sound_api.h"
#include "api2d.h"

RansackPath *g_ransackPath = 0;
RansackFont *g_ransackFont = 0;
VAPI *g_api = 0;
VAPI_DISPATCH_OBJECT *g_dispatch = 0;
API2D *g_api2d = 0;
SOUND_API *g_soundApi = 0;
API2D *g_renderer = 0;

// Suffix rows used by 0x10003E40; reference layout is four 20-byte records
// ending at g_requestedScreen (0x10018210).
char RansackButtonSuffixes[4][20] = {"-nor", "-hi", "-down", "-dis"};
dword g_requestedScreen = 0xFFFFFFFF;
dword g_ownShipIndex = 0xFFFFFFFF;
dword g_targetShipIndex = 0xFFFFFFFF;
dword g_playerRankNum = 2;
dword g_clearTargetHullOnExit = 1;
dword g_backgroundImage = 0xFFFFFFFF;
dword g_backgroundOffsetX = 3000;
float g_scaleX = 1.0f;
float g_scaleY = 1.0f;
dword g_currentSurface = 0xFFFFFFFF;

dword g_screenLeft = 0;
dword g_screenTop = 0;
dword g_screenRight = 0;
dword g_screenBottom = 0;
dword g_shadowImage = 0;
dword g_whiteImage = 0;
RansackWorld *g_worldData = 0;

dword g_activeScreen = 0;
dword g_frameImages[32][8] = {0};
float g_uiScaleX = 0.0f;
float g_uiScaleY = 0.0f;
dword g_decorImages[10][8] = {0};
dword g_mainSurface = 0;
dword g_sliderImages[3] = {0};
dword g_unk_1BE44 = 0;
dword g_typeImages[0x800];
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
dword g_gameInfo = 0;
void *g_screenWindows[32];

dword g_screenSwitchPending = 0;
dword g_lastFrameDelta = 0;
void *g_transferWindow = 0;
void *g_shipExchangeWindow = 0;
void *g_dialogWindow = 0;
void *g_ownShip = 0;
void *g_targetShip = 0;
dword g_goldPtr = 0;
dword g_crewCurPtr = 0;
dword g_framesPerSecond = 0;
dword g_secondAccumulator = 0;
dword g_frameCounter = 0;
dword g_ransack2dDispatch = 0;
dword g_ransack2dApi = 0;
dword g_ransack2dApi2d = 0;
dword g_ransack2dSound = 0;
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
dword g_trackedSurfaces[0x400];
dword g_trackedSurfaceCount = 0;

char g_pathPrefix[4112];
word g_itemSeparator = 0x0020;
word g_itemTerminator = 0x002E;
char g_templateDelimiter = '#';
char g_appDelimiter = '@';
char g_assetDelimiter = ',';
char g_emptyShipName[4];
char g_emptyShopName[4];
char g_readKeyDefault[4];
char g_getKeyDefault[4];
char g_blendShift[4];
char g_fontLanguage[4];
char g_emptyPathDir[4];
char g_emptyFramePrefix[4];
char g_emptyDecorPrefix[4];
char g_emptyShipImagePrefix[4];
char g_emptyShipTypeName[4];
char g_emptyGoodsPrefix[4];
char g_surfacePathCache[0x400][128];
word g_pathPrefixWordA = 0;
word g_pathPrefixWordB = 0;

RANSACK_UI_MANAGER g_uiManager;
