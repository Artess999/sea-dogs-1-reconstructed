// Module initialized data and strings, reference address order.
// Generated from the reference .data block (module code-referenced entries).
#include "INTRODUCTION_NEW.h"
#include "api2d.h"

char g_strDefaultValue[2] = "0";
char g_iniKeyDelim[4] = "#";
char g_atKeyDelim[4] = "@";

// Module BSS globals and state.
dword g_surfaceDefault = -1;
float g_scaleX = 1.0f;
float g_scaleY = 1.0f;
dword g_curSurface = -1;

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

dword g_surfaces[1024];
int g_surfaceCount = 0;
API2D *g_api2dGlobal = 0;
dword g_timeBase = 0;
