#include <windows.h>
#include "STATUS/STATUS.h"
#include "path.h"

dword g_surfaces[UI_SURFACE_CAPACITY];
API2D *g_api2dGlobal = 0;
int g_currentSurface = 0;
float g_scaleY = 1.0f;
float g_scaleX = 1.0f;
dword g_surfaceDefault = 0;
int g_surfaceCount = 0;
word g_texturePrefixA = 0;
word g_texturePrefixB = 0;
char g_cacheNames[UI_SURFACE_CAPACITY][UI_SURFACE_PATH_CAPACITY];
float g_screenBaseHeight = 0.0f;
float g_screenBaseWidth = 0.0f;
float g_screenRoundingBias = 0.0f;
float g_oneFloat = 1.0f;
float g_half = 0.5f;
extern const float g_zeroFloat = 0.0f;
char g_emptyLanguage[STATUS_EMPTY_LANGUAGE_CAPACITY];
dword g_blendSrcPitch = 0;
dword g_blendDstPitch = 0;
dword g_blendColorKey = 0;
dword g_blendAvg = 0;
byte g_blendShift = 0;
dword g_blendWidth = 0;
dword g_blendHeight = 0;
dword g_blendRow = 0;
dword g_blendCol = 0;
dword g_blendPixA = 0;
dword g_blendPixB = 0;

const char *__fastcall FindMarker(const char *text, const char *marker)
{
    return text;
}

LOCALIZED_PATH::~LOCALIZED_PATH()
{
}

LOCALIZED_PATH::LOCALIZED_PATH(const char *, const char *, const char *)
{
}

char *LOCALIZED_PATH::GetString(const char *, const char *)
{
    return m_key;
}
