#include <windows.h>
#include "TOWN/TOWN.h"
#include "path.h"

dword g_srcPitch = 0;
dword g_dstPitch = 0;
dword g_blendWidth = 0;
dword g_blendHeight = 0;
dword g_blendRow = 0;
dword g_blendCol = 0;
dword g_blendFillColor = 0;
dword g_blendPixel0 = 0;
dword g_blendPixel1 = 0;
dword g_blendGreenMask = 0;
byte g_blendShift[TOWN_BLEND_SHIFT_CAPACITY];
char g_fontLanguage[UI_FONT_LANGUAGE_CAPACITY];

LOCALIZED_PATH::~LOCALIZED_PATH()
{
}

LOCALIZED_PATH::LOCALIZED_PATH(const char *, const char *, const char *)
{
}

char *LOCALIZED_PATH::GetKey(const char *, const char *)
{
    return m_key;
}
