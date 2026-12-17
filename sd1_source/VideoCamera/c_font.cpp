#include <windows.h>
#include "VideoCamera.h"

static char g_arial[] = "Arial";
static char g_frames[] = "Frames: %d";
static char g_size[] = "Size: %.1f Mb";
static char g_record[] = "Record";

VIDEO_HUD::VIDEO_HUD()
{
    m_time = 0;
    m_buf1[0] = 0;
    m_buf2[0] = 0;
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
    int cWidth = (int)(width * 0.02f);
    int cHeight = (int)(height * 0.05f);

    m_font = CreateFontA(cHeight, cWidth, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1,
                         g_arial);
    m_0C = 5;
    m_10 = 5;
    m_18 = 5;
    m_1C = 5;
    m_24 = 5;
    m_14 = cWidth + 10;
    m_20 = cHeight + 8;
    m_28 = cHeight * 2 + 11;
}
