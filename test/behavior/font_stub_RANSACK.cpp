#include <windows.h>
#include "RANSACK/RANSACK.h"
#include "RANSACK/RANSACK_path.h"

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
char g_blendShift[RANSACK_BLEND_SHIFT_CAPACITY];
char g_fontLanguage[UI_FONT_LANGUAGE_CAPACITY];

RansackPath::~RansackPath()
{
}

RansackPath::RansackPath(const char *, const char *, const char *)
{
}

char *RansackPath::GetKey(const char *, const char *)
{
    return m_value;
}
