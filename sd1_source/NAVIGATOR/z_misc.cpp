#include <windows.h>
#include "NAVIGATOR.h"

NAVIGATOR::NAVIGATOR()
{
    m_api = 0;
    m_dispatch = 0;
    m_renderService = 0;
    m_soundService = 0;
    m_api2d = 0;
}

NAVIGATOR::~NAVIGATOR()
{
    if (m_api)
    {
        m_api->SetWatcher(0, m_id, 0);
    }
    if (m_renderService && m_map.m_mapTextureId >= 0)
    {
        m_renderService->FreeTexture((dword)m_map.m_mapTextureId);
    }
    if (m_api && m_map.m_font >= 0)
    {
        m_api->ReleaseFontPage(m_map.m_font);
    }
}

NAVIGATOR_UI::NAVIGATOR_UI()
{
    m_lastSelectedIndex = -1;
    m_lastSelectedSub = 0;
}
