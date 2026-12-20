#include <windows.h>
#include "VideoCamera.h"

static char g_arial[] = "Arial";
static char g_frames[] = "Frames: %d";
static char g_size[] = "Size: %.1f Mb";
static char g_record[] = "Record";

VIDEO_HUD::VIDEO_HUD()
{
    m_time = 0;
    m_framesText[0] = 0;
    m_sizeText[0] = 0;
}

VIDEO_HUD::~VIDEO_HUD()
{
    DeleteObject(m_font);
}

void VIDEO_HUD::Tick(int delta)
{
    m_time = (m_time + delta) & 0xFFFFFF;
}

void VIDEO_HUD::InitFont(unsigned int width, unsigned int height)
{
    int charWidth = (int)(width * 0.02f);
    int charHeight = (int)(height * 0.05f);

    m_font = CreateFontA(charHeight, charWidth, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, g_arial);
    unk_0C = 5;
    unk_10 = 5;
    unk_18 = 5;
    unk_1C = 5;
    unk_24 = 5;
    unk_14 = charWidth + 10;
    unk_20 = charHeight + 8;
    unk_28 = charHeight * 2 + 11;
}
