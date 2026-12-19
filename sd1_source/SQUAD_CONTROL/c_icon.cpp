#include <windows.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

ICON_HP::ICON_HP()
{
    m_service = 0;
    m_texNormal = 0;
    memset(&m_rect, 0, sizeof(m_rect));
    m_state = 0;
    m_owner = 0;
    m_healthChecks = 0;
}

int ICON_HP::Setup(int a2, RECT rcA, RECT rcB, SERVICE * service)
{
    (void)a2;
    m_service = service;
    if (!service)
        return 0;

    m_texNormal = service->v06(aIconsShipStatu_0);
    m_texDisabled = service->v06(aIconsShipStatu_1);
    m_rect = rcA;

    memset(&m_faces[0], 0, 0xC0);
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

    int width = m_rect.right - m_rect.left;
    m_bars[0].m_00 = 3;
    m_bars[0].m_04 = 7;
    m_bars[1].m_00 = 8;
    m_faces[0].x = (float)m_rect.left;
    m_faces[0].y = (float)m_rect.top;
    m_bars[1].m_04 = 12;
    m_faces[1].x = (float)m_rect.left;
    m_faces[1].y = (float)m_rect.bottom;
    m_faces[4].y = (float)m_rect.bottom;
    m_faces[2].x = (float)m_rect.right;
    m_faces[2].y = (float)m_rect.top;
    m_faces[5].x = (float)m_rect.right;
    m_faces[3].x = (float)m_rect.right;
    m_faces[5].y = (float)m_rect.bottom;
    m_faces[3].y = (float)m_rect.top;
    m_faces[4].x = (float)m_rect.left;
    m_bars[2].m_00 = 13;
    m_bars[2].m_04 = 17;

    float du = 0.4f / (float)width;
    m_faces[0].a = du;
    m_faces[0].b = du;
    m_faces[1].a = du;
    float du2 = du + 1.0f;
    m_faces[1].b = du2;
    m_faces[2].a = du2;
    m_faces[4].b = du2;
    m_faces[2].b = du;
    m_faces[5].b = du2;
    m_faces[5].a = du2;
    m_faces[3].a = du2;
    m_faces[3].b = du;
    m_faces[4].a = du;

    float barDu = 3.0f / (float)width;
    m_faces[8].a = 1.0f;
    m_faces[9].a = 1.0f;
    m_faces[11].a = 1.0f;
    m_faces[6].a = barDu;
    m_faces[7].a = barDu;
    m_faces[10].a = barDu;

    float atlas = (float)rcB.bottom;
    m_bars[0].m_08 = 23.0f / atlas;
    m_bars[0].m_0C = 27.0f / atlas;
    m_bars[1].m_08 = 28.0f / atlas;
    m_bars[1].m_0C = 32.0f / atlas;
    m_bars[2].m_08 = 33.0f / atlas;
    m_bars[2].m_0C = 37.0f / atlas;

    SetState(0);
    return 1;
}

int ICON_HP::SetupEx(SQC_SHIP_OBJECT * ship, int texture, RECT rcA,
                     SERVICE * service, RECT rcB, RECT rcC)
{
    if (!Setup(texture, rcA, rcB, service))
        return 0;

    int width = m_rect.right - m_rect.left;
    m_rcB = rcB;
    m_rcC = rcC;
    m_owner = ship;

    float w = 1.0f / (float)width;
    float u0 = (float)m_rcC.left / (float)m_rcB.right;
    float u1 = (float)m_rcC.right / (float)m_rcB.right;
    float v0 = (float)m_rcC.top / (float)m_rcB.bottom;
    float v1 = (float)m_rcC.bottom / (float)m_rcB.bottom;

    m_faces[0].a = u0 + w;
    m_faces[0].b = v0 + w;
    m_faces[1].a = u0 + w;
    m_faces[1].b = v1 + w;
    m_faces[4].b = v1 + w;
    m_faces[5].b = v1 + w;
    m_faces[2].a = u1 + w;
    m_faces[2].b = v0 + w;
    m_faces[5].a = u1 + w;
    m_faces[3].a = u1 + w;
    m_faces[3].b = v0 + w;
    m_faces[4].a = u0 + w;
    return 1;
}

void ICON_HP::SetRect(const RECT * rc)
{
    if (!m_owner)
        return;

    m_rect = *rc;
    float left = (float)m_rect.left;
    m_faces[0].x = left;
    float top = (float)m_rect.top;
    m_faces[0].y = top;
    m_faces[1].x = left;
    float bottom = (float)m_rect.bottom;
    m_faces[1].y = bottom;
    m_faces[4].y = bottom;
    float right = (float)m_rect.right;
    m_faces[2].x = right;
    m_faces[2].y = top;
    m_faces[5].x = right;
    m_faces[3].x = right;
    m_faces[5].y = bottom;
    m_faces[3].y = top;
    m_faces[4].x = left;
    Realize();
    Update();
}

void ICON_HP::Realize()
{
    try
    {
        if (m_owner && m_service)
        {
            Flash(0);
            SQC_SHIP_OBJECT * ship = (SQC_SHIP_OBJECT *)m_owner;
            dword flags = ship->m_AC;
            if ((flags & 2) == 0)
            {
                for (int i = 0; i < 6; ++i)
                {
                    m_faces[i].color = 0xFF;
                    m_faces[i + 6].color = 0xFF;
                }
            }
            int tex;
            if (m_state)
            {
                m_service->v12(&m_faces[0], m_texNormal);
                tex = m_texNormal;
            }
            else
            {
                m_service->v12(&m_faces[0], m_texDisabled);
                tex = m_texDisabled;
            }
            m_service->v12(&m_faces[3], tex);
        }
    }
    catch (int e)
    {
        ((SQC_LOG *)g_logObject)->v01(&e);
        ((SQC_LOG *)g_logObject)->v01((void *)"ICON_HP::Realize()");
        throw;
    }
    catch (...)
    {
        ((SQC_LOG *)g_logObject)->v01((void *)"ICON_HP::Realize()");
        throw;
    }
}

void ICON_HP::Update()
{
    if (!m_owner || !m_service)
        return;

    int width = m_rect.right - m_rect.left;
    m_faces[6].x = (float)m_rect.left + 3.0f;
    m_faces[7].x = (float)m_rect.left + 3.0f;
    m_faces[8].x = (float)m_rect.right;
    m_faces[9].x = (float)m_rect.right;
    m_faces[10].x = (float)m_rect.left + 3.0f;
    m_faces[11].x = (float)m_rect.right;

    float du = 1.0f / (float)width;
    if (m_healthChecks)
    {
        if (((SQC_SHIP_OBJECT *)m_owner)->m_7F8 < m_bars[0].m_10)
            Flash(1);
        if (((SQC_SHIP_OBJECT *)m_owner)->m_530 < m_bars[1].m_10)
            Flash(1);
        if (((SQC_SHIP_OBJECT *)m_owner)->m_520 < m_bars[2].m_10)
            Flash(1);
    }

    m_bars[0].m_10 = ((SQC_SHIP_OBJECT *)m_owner)->m_7F8;
    if (((SQC_SHIP_OBJECT *)m_owner)->m_524)
        ((SQC_SHIP_OBJECT *)m_owner)->m_530 =
            (float)((SQC_SHIP_OBJECT *)m_owner)->m_52C /
            (float)((SQC_SHIP_OBJECT *)m_owner)->m_524;
    m_bars[1].m_10 = ((SQC_SHIP_OBJECT *)m_owner)->m_530;
    m_bars[2].m_10 = ((SQC_SHIP_OBJECT *)m_owner)->m_520;

    if ((((SQC_SHIP_OBJECT *)m_owner)->m_AC & 2) == 0)
    {
        for (int i = 0; i < 6; ++i)
        {
            m_faces[i].color = 255;
            m_faces[i + 6].color = 255;
        }
    }

    for (SQC_ICON_BAR * bar = &m_bars[0]; bar < &m_bars[3]; ++bar)
    {
        m_faces[8].x = (float)width * bar->m_10 + (float)m_rect.left;
        m_faces[9].x = m_faces[8].x;
        m_faces[11].x = m_faces[8].x;
        m_faces[6].y = (float)bar->m_00 + (float)m_rect.top;
        m_faces[7].y = (float)bar->m_04 + (float)m_rect.top;
        m_faces[8].y = (float)bar->m_00 + (float)m_rect.top;
        m_faces[9].y = (float)bar->m_00 + (float)m_rect.top;
        m_faces[10].y = (float)bar->m_04 + (float)m_rect.top;
        m_faces[11].y = (float)bar->m_04 + (float)m_rect.top;
        m_faces[6].b = du + bar->m_08;
        m_faces[7].b = du + bar->m_0C;
        m_faces[8].b = du + bar->m_08;
        m_faces[9].b = du + bar->m_08;
        m_faces[10].b = du + bar->m_0C;
        m_faces[11].b = du + bar->m_0C;
        m_faces[8].a = du + bar->m_10;
        m_faces[9].a = du + bar->m_10;
        m_faces[11].a = du + bar->m_10;
        m_service->v12(&m_faces[6], m_texNormal);
        m_service->v12(&m_faces[9], m_texNormal);
    }
}

void ICON_HP::SetState(BOOL state)
{
    try
    {
        m_state = state;
        if (state)
            ApplyFaceColor(0x00FFFFFF);
        else
            ApplyFaceColor(0x008F8F8F);
    }
    catch (int e)
    {
        ((SQC_LOG *)g_logObject)->v01(&e);
        ((SQC_LOG *)g_logObject)->v01((void *)"ICON_HP::SetState(BOOL _state)");
        throw;
    }
    catch (...)
    {
        ((SQC_LOG *)g_logObject)->v01((void *)"ICON_HP::SetState(BOOL _state)");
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
        ApplyFaceColor(color);
        if (m_flashOn)
        {
            m_flashTimer--;
            if ((int)m_flashTimer <= 0)
                m_flashOn = 0;
        }
    }
    catch (int e)
    {
        ((SQC_LOG *)g_logObject)->v01(&e);
        ((SQC_LOG *)g_logObject)->v01((void *)"ICON_HP::Flash(BOOL set_new)");
        throw;
    }
    catch (...)
    {
        ((SQC_LOG *)g_logObject)->v01((void *)"ICON_HP::Flash(BOOL set_new)");
        throw;
    }
}
