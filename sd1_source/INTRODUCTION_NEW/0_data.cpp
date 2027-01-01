#include "INTRODUCTION_NEW.h"
#include "api2d.h"

char g_strDefaultValue[] = "0";
char g_iniKeyDelim[] = "#";
char g_atKeyDelim[] = "@";

dword g_surfaceDefault = -1;
float g_scaleX = 1.0f;
float g_scaleY = 1.0f;
dword g_curSurface = -1;

dword g_serviceApi = 0;
dword g_wrapperApi = 0;
dword g_wrapperApi2d = 0;
dword g_wrapperSound = 0;
char g_defaultStrings[INTRODUCTION_NEW_DEFAULT_STRING_CAPACITY];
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
char g_emptyLang[INTRODUCTION_NEW_EMPTY_LANGUAGE_CAPACITY];

dword g_surfaces[UI_SURFACE_CAPACITY];
int g_surfaceCount = 0;
API2D *g_api2dGlobal = 0;
dword g_timeBase = 0;
