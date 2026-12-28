#include <windows.h>
#include "api2d.h"
#include <string.h>
#include "WSPOPUP.h"

static char g_newfontError[] = "ERROR: Newfont - API || API2D == NULL\n";
static char g_resourceIni[] = "RESOURCE\\INI\\";
static char g_fontsIni[] = "fonts.ini";
static char g_fontsFormat[] = "%f,%d,%d,%s";
static char g_languageName[] = "seadogs";
static char g_language[0x100];

static int g_unk_b1e0 = -1;
static int g_unk_b1e4 = 3000;
static int g_unk_b1e8 = 3000;
static float g_scaleX = 1.0f;
static float g_scaleY = 1.0f;
static int g_fontFlag = -1;
static void *g_fontApi2d;
static int g_fontTable[0x400];

WSPOPUP_FONT::WSPOPUP_FONT(VAPI *api, void *api2d)
{
    RECT surfaceRect = {0, 0, 5, 5};

    m_api = api;
    m_api2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);
    if (m_api && m_api2d)
    {
        m_path = new LOCALIZED_PATH(g_fontsIni, g_resourceIni, g_language);
        m_count = 0;
        m_scale = 1.0f;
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
        OutputDebugStringA(g_newfontError);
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
    m_api2d->ReleaseSpriteDC(m_surface, (HDC)m_dc);
    m_api2d->ReleaseSprite(m_surface);
    delete m_path;
    m_count = 0;
}

int __fastcall WSPopupFontInit(void *api2d)
{
    g_fontApi2d = api2d;
    for (int glyphIndex = 0; glyphIndex < 0x400; ++glyphIndex)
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
