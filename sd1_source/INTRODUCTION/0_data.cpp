// Module initialized data and strings, reference address order.
// Generated from the reference .data block (module entries).
#include "INTRODUCTION.h"
#include "api2d.h"

char g_strDefaultValue[2] = "0";
char g_iniKeyDelim[4] = "#";
char g_atKeyDelim[4] = "@";

// Module initialized state.
dword g_surfaceDefault = -1;
int g_unkE834 = 3000;
int g_unkE838 = 3000;
float g_scaleX = 1.0f;
float g_scaleY = 1.0f;
dword g_curSurface = -1;

// Image cache/state and API2D globals.
char g_imageCachePrefix[4];
dword g_serviceApi = 0;
dword g_wrapperApi = 0;
dword g_wrapperApi2d = 0;
dword g_wrapperSound = 0;
char g_defaultStrings[12];
dword g_blendPixel0 = 0;
dword g_blendSrcPitch = 0;
dword g_blendGreenMask = 0;
dword g_blendDstPitch = 0;
dword g_blendWidth = 0;
dword g_blendPixel1 = 0;
dword g_blendHeight = 0;
dword g_blendCol = 0;
byte g_blendBlueShift = 0;
dword g_blendRow = 0;
dword g_blendTransparentColor = 0;
char g_emptyLang[4];
char g_cacheNames[1024][128];
dword g_surfaces[1024];
int g_surfaceCount = 0;
API2D *g_api2dGlobal = 0;
short g_cacheTag = 0;
