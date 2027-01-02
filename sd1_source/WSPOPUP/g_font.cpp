#include <windows.h>
#include "api2d.h"
#include <string.h>
#include "WSPOPUP.h"

#define WSPOPUP_LANGUAGE_CAPACITY 256

static char g_language[WSPOPUP_LANGUAGE_CAPACITY];

static int g_unk_b1e0 = -1;
static int g_unk_b1e4 = 3000;
static int g_unk_b1e8 = 3000;
static float g_scaleX = 1.0f;
static float g_scaleY = 1.0f;
static int g_fontFlag = -1;
static void *g_fontApi2d;

enum
{
    WSPOPUP_FONT_CAPACITY = 1024
};

static int g_fontTable[WSPOPUP_FONT_CAPACITY];

WSPOPUP_FONT::WSPOPUP_FONT(VAPI *api, void *api2d)
{
    RECT surfaceRect = {0, 0, 5, 5};

    m_api = api;
    m_api2d = 0;
    m_surface = 0;
    m_dc = 0;
    unk_10 = 0;
    m_scale = 1.0f;
    unk_18 = 0;
    unk_1C = 0;
    unk_20 = 0;
    m_avgR = 0;
    m_avgG = 0;
    m_avgB = 0;
    m_hasAvg = 0;
    m_path = 0;
    m_count = 0;

    if (m_api)
    {
        m_api2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);
    }
    if (m_api && m_api2d)
    {
        m_path = new LOCALIZED_PATH("fonts.ini", "RESOURCE\\INI\\", g_language);
        m_surface = m_api2d->CreateSprite(&surfaceRect);
        m_dc = (dword)m_api2d->GetSpriteDC(m_surface);
        SetMapMode((HDC)m_dc, MM_TEXT);
        unk_18 = 0x74;
        unk_1C = 0x45;
        unk_20 = 0x16;
        m_hasAvg = 0;
    }
    else
    {
        OutputDebugStringA("ERROR: Newfont - API || API2D == NULL\n");
    }
}

WSPOPUP_FONT::~WSPOPUP_FONT()
{
    int entryIndex = 0;
    while (entryIndex < m_count)
    {
        DeleteObject(m_entries[entryIndex].handle);
        ++entryIndex;
    }
    if (m_api2d)
    {
        m_api2d->ReleaseSpriteDC(m_surface, (HDC)m_dc);
        m_api2d->ReleaseSprite(m_surface);
    }
    delete m_path;
    m_count = 0;
}

int __fastcall WSPopupFontInit(void *api2d)
{
    g_fontApi2d = api2d;
    for (int glyphIndex = 0; glyphIndex < (int)(WSPOPUP_FONT_CAPACITY); ++glyphIndex)
        g_fontTable[glyphIndex] = -1234;
    return -1234;
}

void __fastcall WSPopupFontSetMode(int mode)
{
    g_fontFlag = mode;
}

void __stdcall WSPopupFontSetScale(float scaleX, float scaleY)
{
    g_scaleX = scaleX;
    g_scaleY = scaleY;
}
