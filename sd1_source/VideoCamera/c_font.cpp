#include <windows.h>
#include "VideoCamera.h"

VIDEO_HUD::VIDEO_HUD()
{
    m_font = 0;
    m_time = 0;
    unk_0C = 0;
    unk_10 = 0;
    unk_14 = 0;
    unk_18 = 0;
    unk_1C = 0;
    unk_20 = 0;
    unk_24 = 0;
    unk_28 = 0;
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

    m_font = CreateFontA(charHeight, charWidth, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, "Arial");
    unk_0C = 5;
    unk_10 = 5;
    unk_18 = 5;
    unk_1C = 5;
    unk_24 = 5;
    unk_14 = charWidth + 10;
    unk_20 = charHeight + 8;
    unk_28 = charHeight * 2 + 11;
}
