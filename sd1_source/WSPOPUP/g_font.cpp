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
static void * g_fontApi2d;
static int g_fontTable[0x400];

WSPOPUP_FONT::WSPOPUP_FONT(VAPI * api, void * api2d)
{
    (void)api2d;
    RECT rc = { 0, 0, 5, 5 };

    m_api = api;
    m_api2d = (API2D *)m_api->v59(m_api->v50(), 1);
    if (m_api && m_api2d)
    {
        m_path = new WSPOPUP_PATH(g_fontsIni, g_resourceIni, g_language);
        m_count = 0;
        m_scale = 1.0f;
        m_08 = m_api2d->v02(&rc);
        m_0C = (dword)m_api2d->v13(m_08);
        SetMapMode((HDC)m_0C, MM_TEXT);
        unk_18 = 0x74;
        unk_1C = 0x45;
        unk_20 = 0x16;
        unk_30 = 0;
    }
    else
    {
        OutputDebugStringA(g_newfontError);
    }
}

WSPOPUP_FONT::~WSPOPUP_FONT()
{
    int i = 0;
    while (i < m_count)
    {
        DeleteObject(m_entries[i].handle);
        ++i;
    }
    m_api2d->v12(m_08, (HDC)m_0C);
    m_api2d->v08(m_08);
    delete m_path;
    m_count = 0;
}

int __fastcall WSPopupFontInit(void * api2d)
{
    g_fontApi2d = api2d;
    for (int i = 0; i < 0x400; ++i)
        g_fontTable[i] = -1234;
    return -1234;
}

void __fastcall WSPopupFontSetMode(int mode)
{
    g_fontFlag = mode;
}

void __stdcall WSPopupFontSetScale(float sx, float sy)
{
    g_scaleX = sx;
    g_scaleY = sy;
}
