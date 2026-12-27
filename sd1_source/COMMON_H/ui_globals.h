#ifndef _UI_GLOBALS_H_
#define _UI_GLOBALS_H_

#include <windows.h>
#include "d_types.h"
#include "ui_manager.h"

struct ENGINE_CONFIG;
struct VAPI_DISPATCH_OBJECT;
class API2D;
class KEY_TABLE;
class LOCALIZED_PATH;
class LOG;
class PLAYER;
class SOUND_API;
class VAPI;

// Shared module globals declared by multiple DLLs. Definitions stay in each
// module's own translation unit so every DLL keeps its reference address/size.

// Engine configuration, player and UI state.
extern ENGINE_CONFIG *g_gameInfo;
extern PLAYER *g_player;
extern UI_MANAGER g_uiManager;
extern LOCALIZED_PATH *g_path;
extern int g_currentScreen;
extern int g_mainSurface;
extern int g_currentSurface;
extern int g_surfaceCount;
extern int g_faceImage;
extern int *g_goldPtr;
extern void *g_crewCurPtr;
extern void *g_dialogWindow;

// Engine service pointers.
extern VAPI *g_api;
extern API2D *g_api2d;
extern API2D *g_api2dGlobal;
extern API2D *g_renderer;
extern VAPI_DISPATCH_OBJECT *g_dispatch;
extern VAPI *g_extraApi;
extern VAPI *g_uiApi;
extern API2D *g_uiApi2d;
extern VAPI *g_widgetApi;
extern SOUND_API *g_soundApi;
extern LOG *g_log;
extern LOG *g_logObject;
extern KEY_TABLE *g_keyTable;

// Screen/layout scale and timing state.
extern float g_scaleX;
extern float g_scaleY;
extern float g_uiScaleX;
extern float g_uiScaleY;
extern RECT g_screenRect;
extern float g_screenBaseWidth;
extern float g_screenBaseHeight;
extern float g_screenRoundBias;
extern float g_oneFloat;
extern float g_half;
extern dword g_requestedScreen;
extern dword g_activeScreen;
extern dword g_screenLeft;
extern dword g_screenRight;
extern dword g_screenTop;
extern dword g_screenBottom;
extern dword g_screenSwitchPending;
extern dword g_lastFrameDelta;
extern dword g_framesPerSecond;
extern dword g_frameCounter;
extern dword g_secondAccumulator;
extern dword g_whiteOverlayImage;
extern dword g_draggedSurface;
extern dword g_dragOffsetX;
extern dword g_dragOffsetY;
extern dword g_scrollUpNormal;
extern dword g_scrollUpHot;
extern dword g_scrollUpDown;
extern dword g_scrollDownNormal;
extern dword g_scrollDownHot;
extern dword g_scrollDownDown;
extern word g_pathPrefixWordA;
extern word g_pathPrefixWordB;
extern dword g_trackedSurfaceCount;
extern dword g_sliderImages[3];
extern dword g_surfaces[0x400];
extern dword g_trackedSurfaces[0x400];
extern dword g_surfaceDefault;
extern dword g_curSurface;

// Surface/delimiter and introduction wrapper state.
extern char g_assetDelimiter;
extern char g_readKeyDefault[4];
extern char g_getKeyDefault[4];
extern char g_fontLanguage[4];
extern dword g_dstPitch;
extern dword g_srcPitch;
extern dword g_serviceApi;
extern dword g_wrapperApi;
extern dword g_wrapperApi2d;
extern dword g_wrapperSound;
extern dword g_blendWidth;
extern dword g_blendHeight;
extern dword g_blendRow;
extern dword g_blendCol;
extern dword g_blendSrcPitch;
extern dword g_blendDstPitch;
extern dword g_blendFillColor;
extern dword g_blendPixel0;
extern dword g_blendPixel1;
extern dword g_blendGreenMask;
extern byte g_blendBlueShift;
extern dword g_blendTransparentColor;

#endif
