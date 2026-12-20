#include <windows.h>
#include "NAVIGATOR.h"

NAVIGATOR::~NAVIGATOR()
{
    m_api->SetWatcher(0, m_id, 0);
    if (m_map.m_mapTextureId >= 0)
        m_renderService->FreeTexture((dword)m_map.m_mapTextureId);
    m_api->ReleaseFontPage((dword)m_map.m_font);
}

NAVIGATOR_UI::NAVIGATOR_UI()
{
    m_lastSelectedIndex = -1;
    m_lastSelectedSub = 0;
}
