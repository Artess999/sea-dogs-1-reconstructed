#ifndef _UI_GLOBALS_H_
#define _UI_GLOBALS_H_

#include <string.h>
#include <windows.h>
#include "d_types.h"

#define UI_SLIDER_IMAGE_COUNT 3

class UI_MANAGER;
struct ENGINE_CONFIG;
struct VAPI_DISPATCH_OBJECT;
class API2D;
class KEY_TABLE;
class LOCALIZED_PATH;
class LOG;
class PLAYER;
class SOUND_API;
class VAPI;
class UI_DIALOG_WINDOW;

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
extern UI_DIALOG_WINDOW *g_dialogWindow;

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
extern int g_requestedScreen;
extern int g_activeScreen;
extern dword g_screenSwitchPending;
extern dword g_lastFrameDelta;
extern dword g_framesPerSecond;
extern dword g_frameCounter;
extern dword g_secondAccumulator;
extern dword g_whiteOverlayImage;
extern int g_draggedSurface;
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
extern dword g_sliderImages[UI_SLIDER_IMAGE_COUNT];

#define UI_SURFACE_CAPACITY 1024
#define UI_TRACKED_SURFACE_CAPACITY 1024
#define UI_SURFACE_PATH_CAPACITY 128
#define UI_DEFAULT_KEY_CAPACITY 4

inline void CopySurfacePath(char *destination, const char *source)
{
    strncpy(destination, source, UI_SURFACE_PATH_CAPACITY - 1);
    destination[UI_SURFACE_PATH_CAPACITY - 1] = 0;
}
#define UI_FONT_LANGUAGE_CAPACITY 4

extern dword g_surfaces[UI_SURFACE_CAPACITY];
extern dword g_trackedSurfaces[UI_TRACKED_SURFACE_CAPACITY];
extern dword g_surfaceDefault;
extern dword g_curSurface;

extern char g_assetDelimiter;
extern char g_readKeyDefault[UI_DEFAULT_KEY_CAPACITY];
extern char g_getKeyDefault[UI_DEFAULT_KEY_CAPACITY];
extern char g_fontLanguage[UI_FONT_LANGUAGE_CAPACITY];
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
