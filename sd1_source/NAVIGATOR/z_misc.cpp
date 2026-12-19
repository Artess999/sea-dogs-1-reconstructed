#include <windows.h>
#include "NAVIGATOR.h"


NAVIGATOR::~NAVIGATOR()
{
    m_api->a62(0, m_id, 0);
    if (m_map.m_mapTextureId >= 0)
        m_service2->s02((dword)m_map.m_mapTextureId);
    m_api->a89((dword)m_map.m_font);
}


NAVIGATOR_UI::NAVIGATOR_UI()
{
    m_lastSelectedIndex = -1;
    m_lastSelectedSub = 0;
}

NAVIGATOR_UI::~NAVIGATOR_UI()
{
}
