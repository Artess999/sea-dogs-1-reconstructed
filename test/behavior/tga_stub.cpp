#include <windows.h>
#include "MENU/MENU_helpers.h"

dword g_trackedSurfaces[UI_TRACKED_SURFACE_CAPACITY];
API2D *g_helperApi2d = 0;
dword g_helperTargetSurface = 0;
float g_helperScaleY = 1.0f;
float g_helperScaleX = 1.0f;
dword g_dragOffsetY = 0;
dword g_dragOffsetX = 0;
int g_draggedSurface = -1;
char g_assetDelimiter = 0;
dword g_trackedSurfaceCount = 0;
word g_pathPrefixWordA = 0;
word g_pathPrefixWordB = 0;
char g_surfacePathCache[UI_TRACKED_SURFACE_CAPACITY][UI_SURFACE_PATH_CAPACITY];
float g_virtualScreenHeight = 0.0f;
float g_virtualScreenWidth = 0.0f;
float g_screenRoundBias = 0.0f;
float g_oneFloat = 1.0f;
float g_zeroFloat = 0.0f;
word g_tgaRowBuffer[MENU_TGA_ROW_BUFFER_CAPACITY];
MENU_TGA_HEADER g_tgaHeader = {0, 0, 2, {0, 0, 0, 0, 0}, 0, 0, 0, 0, 0x10, 0};

const char *__fastcall FindLayoutToken(const char *text, const char *)
{
    return text;
}
