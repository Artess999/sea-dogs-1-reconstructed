#ifndef _RANSACK_H_
#define _RANSACK_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdarg.h>
#include "d_types.h"
#include "game_data.h"
#include "engine_config.h"
#include "game_views.h"
#include "player_types.h"
#include "sound_api.h"
#include "api2d.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// ---------------------------------------------------------------------------
// Engine interfaces used by RANSACK.
// ---------------------------------------------------------------------------

// The command/event dispatcher interface (main API v60(-1)): its table has
// the cdecl event entry at +0xB8.

// RANSACK game/player/ship objects accessed by the screens.  Only fields the
// module touches are named; the rest is typed padding.
struct RANSACK_VECTOR
{
    int x;  // +0x00
    int y;  // +0x04
    int z;  // +0x08
};

// ---------------------------------------------------------------------------
// Forward declarations of module classes.
// ---------------------------------------------------------------------------
class RansackPath;
class RansackWorld;
class Ransack2D;
class RansackFont;
class RansackControl;
class RansackButton;
class RansackTextPanel;
class RansackWindow;
class RansackEntity;
class RansackShipExchange;
class RansackTransfer;

struct RANSACK_UI_MANAGER
{
    RANSACK_UI_MANAGER();
    ~RANSACK_UI_MANAGER();
    void UiAdd(void *widget);                   // 0x1000EBF0
    int UiRemove(void *widget);                 // 0x1000EC70
    int UiUpdate();                             // 0x1000ECF0
    int UiMouseMove(int delta);                 // 0x1000EDD0
    int UiNotify(int message);                  // 0x1000EEA0
    void UiBringToFront(int index);             // 0x1000EEE0
    int UiDispatch(int event, int wParam, int lParam);  // 0x1000EF50

    void *widgets[16];  // +0x00 .. +0x3F
    dword redrawAll;    // +0x40
    int count;          // +0x44
    int active;         // +0x48
    int pressed;        // +0x4C
};

extern RANSACK_UI_MANAGER g_uiManager;

// ---------------------------------------------------------------------------
// Module globals (definitions in 0_globals.cpp).
// ---------------------------------------------------------------------------
extern RansackPath *g_ransackPath;
extern RansackFont *g_ransackFont;
extern VAPI *g_api;
extern VAPI_DISPATCH_OBJECT *g_dispatch;
extern API2D *g_api2d;
extern SOUND_API *g_soundApi;
extern API2D *g_renderer;

extern dword g_requestedScreen;
extern dword g_ownShipIndex;
extern dword g_targetShipIndex;
extern dword g_playerRankNum;
extern dword g_clearTargetHullOnExit;
extern dword g_backgroundImage;
extern dword g_backgroundOffsetX;
extern float g_scaleX;
extern float g_scaleY;
extern dword g_currentSurface;

extern dword g_screenLeft;
extern dword g_screenTop;
extern dword g_screenRight;
extern dword g_screenBottom;
extern dword g_shadowImage;
extern dword g_whiteImage;
extern RansackWorld *g_worldData;

extern dword g_activeScreen;
extern dword g_typeImages[0x800];
extern dword g_decorImageUp;
extern dword g_decorImageDown;
extern dword g_decorImageVLine;
extern dword g_decorImageUp2;
extern dword g_decorImageDown2;
extern dword g_decorImageVLine2;
extern dword g_mainSurface;
extern dword g_unk_1BE44;
extern dword g_scrollUpNormal;
extern dword g_scrollUpHot;
extern dword g_scrollUpDown;
extern dword g_scrollDownNormal;
extern dword g_scrollDownHot;
extern dword g_scrollDownDown;
extern dword g_gameInfo;
extern void *g_screenWindows[32];
extern float g_uiScaleX;
extern float g_uiScaleY;

extern dword g_screenSwitchPending;
extern dword g_lastFrameDelta;
extern void *g_transferWindow;
extern void *g_shipExchangeWindow;
extern void *g_dialogWindow;
extern void *g_ownShip;
extern void *g_targetShip;
extern dword g_goldPtr;
extern dword g_crewCurPtr;
extern dword g_framesPerSecond;
extern dword g_secondAccumulator;
extern dword g_frameCounter;
extern dword g_ransack2dDispatch;
extern dword g_ransack2dApi;
extern dword g_ransack2dApi2d;
extern dword g_ransack2dSound;
extern dword g_blendPixel0;
extern dword g_srcPitch;
extern dword g_blendGreenMask;
extern dword g_dstPitch;
extern dword g_blendWidth;
extern dword g_blendPixel1;
extern dword g_blendHeight;
extern dword g_blendCol;
extern dword g_blendRow;
extern dword g_blendFillColor;
extern dword g_trackedSurfaces[0x400];
extern dword g_trackedSurfaceCount;

extern char g_pathPrefix[4112];
extern word g_itemSeparator;
extern word g_itemTerminator;
extern char g_templateDelimiter;
extern char g_appDelimiter;
extern char g_assetDelimiter;
extern char g_emptyShipName[4];
extern char g_emptyShopName[4];
extern char g_readKeyDefault[4];
extern char g_getKeyDefault[4];
extern char g_blendShift[4];
extern char g_fontLanguage[4];
extern char g_emptyPathDir[4];
extern char g_emptyFramePrefix[4];
extern char g_emptyDecorPrefix[4];
extern char g_emptyShipImagePrefix[4];
extern char g_emptyShipTypeName[4];
extern char g_emptyGoodsPrefix[4];

extern dword g_frameImages[32][8];
extern dword g_decorImages[10][8];
extern dword g_sliderImages[3];
extern char g_surfacePathCache[0x400][128];
extern word g_pathPrefixWordA;
extern word g_pathPrefixWordB;

#include "RANSACK_strings.h"

#endif
