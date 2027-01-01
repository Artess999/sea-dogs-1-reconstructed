#include <windows.h>
#include "log.h"
#include <string.h>
#include "SQUAD_CONTROL.h"

static const char g_traceIconHpRealize[] = "ICON_HP::Realize()";
static const char g_traceIconHpSetState[] = "ICON_HP::SetState(BOOL _state)";
static const char g_traceIconHpFlash[] = "ICON_HP::Flash(BOOL set_new)";

ICON_HP::ICON_HP()
{
    m_service = 0;
    m_texNormal = 0;
    memset(&m_rect, 0, sizeof(m_rect));
    m_state = 0;
    m_owner = 0;
    m_healthChecks = 0;
}

int ICON_HP::Setup(int texture, RECT rect, RECT texRect, SERVICE *service)
{
    m_service = service;
    if (!service)
        return 0;

    m_texNormal = service->LoadTextureResource((dword) "icons\\ship_status.tf");
    m_texDisabled = m_service->LoadTextureResource((dword) "icons\\ship_status_l.tf");
    m_rect = rect;

    memset(&m_faces[0], 0, sizeof(m_faces[0]) * 6);
    for (int i = 0; i < 6; ++i)
    {
        m_faces[i].color = 0x00FFFFFF;
        m_faces[i].back = 0xFF000000;
        m_faces[i].v = 0.5f;
        m_faces[i].u = 0.99999f;
        m_faces[i + 6].color = 0x00FFFFFF;
        m_faces[i + 6].back = 0xFF000000;
        m_faces[i + 6].v = 0.5f;
        m_faces[i + 6].u = 0.99999f;
    }

    m_bars[0].m_topOffset = 3;
    m_bars[0].m_bottomOffset = 7;
    m_bars[1].m_topOffset = 8;
    m_bars[1].m_bottomOffset = 12;
    m_bars[2].m_topOffset = 13;
    m_bars[2].m_bottomOffset = 17;
    m_faces[0].x = (float)m_rect.left;
    m_faces[0].y = (float)m_rect.top;
    m_faces[1].x = (float)m_rect.left;
    m_faces[1].y = (float)m_rect.bottom;
    m_faces[2].x = (float)m_rect.right;
    m_faces[2].y = (float)m_rect.top;
    m_faces[3].x = (float)m_rect.right;
    m_faces[3].y = (float)m_rect.top;
    m_faces[4].x = (float)m_rect.left;
    m_faces[4].y = (float)m_rect.bottom;
    m_faces[5].x = (float)m_rect.right;
    m_faces[5].y = (float)m_rect.bottom;

    float du = 0.4f / (float)(m_rect.right - m_rect.left);
    m_faces[0].a = du;
    m_faces[0].b = du;
    m_faces[1].a = du;
    float duFinal = du + 1.0f;
    m_faces[1].b = duFinal;
    m_faces[2].a = duFinal;
    m_faces[2].b = du;
    m_faces[3].a = duFinal;
    m_faces[3].b = du;
    m_faces[4].a = du;
    m_faces[4].b = duFinal;
    m_faces[5].a = duFinal;
    m_faces[5].b = duFinal;

    float barDu = 3.0f / (float)(m_rect.right - m_rect.left);
    m_faces[8].a = 1.0f;
    m_faces[9].a = 1.0f;
    m_faces[11].a = 1.0f;
    m_faces[6].a = barDu;
    m_faces[7].a = barDu;
    m_faces[10].a = barDu;

    float atlasHeight = (float)texRect.bottom;
    m_bars[0].m_uvTop = 23.0f / atlasHeight;
    m_bars[0].m_uvBottom = 27.0f / atlasHeight;
    m_bars[1].m_uvTop = 28.0f / atlasHeight;
    m_bars[1].m_uvBottom = 32.0f / atlasHeight;
    m_bars[2].m_uvTop = 33.0f / atlasHeight;
    m_bars[2].m_uvBottom = 37.0f / atlasHeight;

    SetState(0);
    return 1;
}

int ICON_HP::SetupEx(PLAYER *ship, int texture, RECT rect, SERVICE *service, RECT texRect, RECT srcRect)
{
    if (!Setup(texture, rect, texRect, service))
        return 0;

    m_owner = ship;
    int width = m_rect.right - m_rect.left;
    float uvIncrement = 1.0f / (float)width;
    m_texRect = texRect;
    m_srcRect = srcRect;

    float uStart = (float)m_srcRect.left / (float)m_texRect.right;
    float uEnd = (float)m_srcRect.right / (float)m_texRect.right;
    float vStart = (float)m_srcRect.top / (float)m_texRect.bottom;
    float vEnd = (float)m_srcRect.bottom / (float)m_texRect.bottom;

    m_faces[0].a = uStart + uvIncrement;
    m_faces[0].b = vStart + uvIncrement;
    m_faces[1].a = uStart + uvIncrement;
    m_faces[1].b = vEnd + uvIncrement;
    m_faces[2].a = uEnd + uvIncrement;
    m_faces[2].b = vStart + uvIncrement;
    m_faces[3].a = uEnd + uvIncrement;
    m_faces[3].b = vStart + uvIncrement;
    m_faces[4].a = uStart + uvIncrement;
    m_faces[4].b = vEnd + uvIncrement;
    m_faces[5].a = uEnd + uvIncrement;
    m_faces[5].b = vEnd + uvIncrement;
    return 1;
}

void ICON_HP::SetRect(const RECT *rect)
{
    if (!m_owner)
        return;

    m_rect = *rect;

    m_faces[0].x = (float)m_rect.left;
    m_faces[0].y = (float)m_rect.top;
    m_faces[1].x = (float)m_rect.left;
    m_faces[1].y = (float)m_rect.bottom;
    m_faces[2].x = (float)m_rect.right;
    m_faces[2].y = (float)m_rect.top;
    m_faces[3].x = (float)m_rect.right;
    m_faces[3].y = (float)m_rect.top;
    m_faces[4].x = (float)m_rect.left;
    m_faces[4].y = (float)m_rect.bottom;
    m_faces[5].x = (float)m_rect.right;
    m_faces[5].y = (float)m_rect.bottom;
    Realize();
    Update();
}

void ICON_HP::Realize()
{
    try
    {
        if (!m_owner || !m_service)
            return;
        Flash(0);
        dword flags = m_owner->m_state & 2;
        if (!flags)
        {
            for (int i = 0; i < 6; ++i)
            {
                m_faces[i].color = 0xFF;
                m_faces[i + 6].color = 0xFF;
            }
        }
        if (m_state)
        {
            m_service->DrawProjectedTriangles((dword)&m_faces[0], m_texNormal);
            m_service->DrawProjectedTriangles((dword)&m_faces[3], m_texNormal);
        }
        else
        {
            m_service->DrawProjectedTriangles((dword)&m_faces[0], m_texDisabled);
            m_service->DrawProjectedTriangles((dword)&m_faces[3], m_texDisabled);
        }
    }
    catch (int errorCode)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)errorCode);
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceIconHpRealize);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceIconHpRealize);
        throw;
    }
}

void ICON_HP::Update()
{
    if (!m_owner)
        return;
    if (!m_service)
        return;

    m_faces[6].x = (float)m_rect.left + 3.0f;
    m_faces[7].x = (float)m_rect.left + 3.0f;
    m_faces[8].x = (float)m_rect.right;
    m_faces[9].x = (float)m_rect.right;
    m_faces[10].x = (float)m_rect.left + 3.0f;
    m_faces[11].x = (float)m_rect.right;

    int width = m_rect.right - m_rect.left;
    float du = 1.0f / (float)(m_rect.right - m_rect.left);
    if (m_healthChecks)
    {
        if (m_owner->m_rig.m_rigRatio < m_bars[0].m_value)
            Flash(1);
        if (m_owner->m_ship.m_crewRatio < m_bars[1].m_value)
            Flash(1);
        if (m_owner->m_ship.m_hullRatio < m_bars[2].m_value)
            Flash(1);
    }

    m_bars[0].m_value = m_owner->m_rig.m_rigRatio;
    if (m_owner->m_ship.m_crewMax)
    {
        float crewCur = (float)m_owner->m_ship.m_crewCur;
        float crewMax = (float)m_owner->m_ship.m_crewMax;
        m_owner->m_ship.m_crewRatio = crewCur / crewMax;
    }
    m_bars[1].m_value = m_owner->m_ship.m_crewRatio;
    m_bars[2].m_value = m_owner->m_ship.m_hullRatio;

    if ((m_owner->m_state & 2) == 0)
    {
        for (int i = 0; i < 6; ++i)
        {
            m_faces[i].color = 255;
            m_faces[i + 6].color = 255;
        }
    }

    for (int i = 0; i < (int)(SQC_ICON_BAR_COUNT); ++i)
    {
        m_faces[8].x = (float)width * m_bars[i].m_value + (float)m_rect.left;
        m_faces[9].x = (float)width * m_bars[i].m_value + (float)m_rect.left;
        m_faces[11].x = (float)width * m_bars[i].m_value + (float)m_rect.left;
        m_faces[6].y = (float)m_bars[i].m_topOffset + (float)m_rect.top;
        m_faces[7].y = (float)m_bars[i].m_bottomOffset + (float)m_rect.top;
        m_faces[8].y = (float)m_bars[i].m_topOffset + (float)m_rect.top;
        m_faces[9].y = (float)m_bars[i].m_topOffset + (float)m_rect.top;
        m_faces[10].y = (float)m_bars[i].m_bottomOffset + (float)m_rect.top;
        m_faces[11].y = (float)m_bars[i].m_bottomOffset + (float)m_rect.top;
        m_faces[6].b = du + m_bars[i].m_uvTop;
        m_faces[7].b = du + m_bars[i].m_uvBottom;
        m_faces[8].b = du + m_bars[i].m_uvTop;
        m_faces[9].b = du + m_bars[i].m_uvTop;
        m_faces[10].b = du + m_bars[i].m_uvBottom;
        m_faces[11].b = du + m_bars[i].m_uvBottom;
        m_faces[8].a = du + m_bars[i].m_value;
        m_faces[9].a = du + m_bars[i].m_value;
        m_faces[11].a = du + m_bars[i].m_value;
        m_service->DrawProjectedTriangles((dword)&m_faces[6], m_texNormal);
        m_service->DrawProjectedTriangles((dword)&m_faces[9], m_texNormal);
    }
}

void ICON_HP::SetState(BOOL _state)
{
    try
    {
        m_state = _state;
        int i;
        if (_state)
        {
            for (i = 0; i < 6; ++i)
            {
                m_faces[i].color = 0x00FFFFFF;
                m_faces[i + 6].color = 0x00FFFFFF;
            }
        }
        else
        {
            for (i = 0; i < 6; ++i)
            {
                m_faces[i].color = 0x008F8F8F;
                m_faces[i + 6].color = 0x008F8F8F;
            }
        }
    }
    catch (int errorCode)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)errorCode);
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceIconHpSetState);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceIconHpSetState);
        throw;
    }
}

void ICON_HP::Flash(BOOL set_new)
{
    try
    {
        dword color;
        if (set_new)
        {
            color = 0x00FF1F1F;
            m_flashOn = 1;
            m_flashTimer = 10;
        }
        else
        {
            if (m_flashOn)
                color = 0x00FF1F1F;
            else if (m_state)
                color = 0x00FFFFFF;
            else
                color = 0x008F8F8F;
        }
        for (int i = 0; i < 6; ++i)
        {
            m_faces[i].color = color;
            m_faces[i + 6].color = color;
        }
        if (m_flashOn)
        {
            m_flashTimer--;
            if ((int)m_flashTimer <= 0)
                m_flashOn = 0;
        }
    }
    catch (int errorCode)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)errorCode);
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceIconHpFlash);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceIconHpFlash);
        throw;
    }
}
