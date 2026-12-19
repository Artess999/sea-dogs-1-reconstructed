#include <windows.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

SQC_QUAD::SQC_QUAD()
{
    m_service = 0;
    m_texture = 0;
    memset(&m_rect, 0, sizeof(m_rect));
}

void SQC_QUAD::SetColor(dword color)
{
    for (int i = 0; i < 6; ++i)
        m_faces[i].color = color;
}

int SQC_QUAD::Setup(int texture, RECT rc, SERVICE * service)
{
    m_service = service;
    if (!service)
        return 0;

    m_texture = texture;
    if (texture < 0)
        return 0;

    m_rect = rc;

    memset(m_faces, 0, sizeof(m_faces));
    for (int i = 0; i < 6; ++i)
    {
        m_faces[i].color = 0x00FFFFFF;
        m_faces[i].back = 0xFF000000;
        m_faces[i].v = 0.5f;
        m_faces[i].u = 0.99999f;
    }

    int width = m_rect.right - m_rect.left;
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
    return 1;
}

int SQC_QUAD::SetupEx(int texture, RECT rc, SERVICE * service, RECT texRect,
                      RECT srcRect)
{
    if (!Setup(texture, rc, service))
        return 0;

    int width = m_rect.right - m_rect.left;
    float du = 0.4f / (float)width;

    m_D8 = texRect.left;
    m_DC = texRect.top;
    m_texW = texRect.right;
    m_texH = texRect.bottom;
    m_srcLeft = srcRect.left;
    m_srcTop = srcRect.top;
    m_srcRight = srcRect.right;
    m_srcBottom = srcRect.bottom;

    float u0 = (float)m_srcLeft / (float)m_texW;
    float u1 = (float)m_srcRight / (float)m_texW;
    float v0 = (float)m_srcTop / (float)m_texH;
    float v1 = (float)m_srcBottom / (float)m_texH;

    u0 += du;
    v0 += du;
    u1 += du;
    v1 += du;

    m_faces[0].a = u0;
    m_faces[0].b = v0;
    m_faces[1].a = u0;
    m_faces[1].b = v1;
    m_faces[4].b = v1;
    m_faces[5].b = v1;
    m_faces[2].a = u1;
    m_faces[2].b = v0;
    m_faces[5].a = u1;
    m_faces[3].a = u1;
    m_faces[3].b = v0;
    m_faces[4].a = u0;
    return 1;
}

void SQC_QUAD::SetRect(const RECT * rc)
{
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
    Draw();
}
