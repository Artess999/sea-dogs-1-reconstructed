#include <windows.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

SQC_QUAD::SQC_QUAD()
{
    m_service = 0;
    m_texture = 0;
    memset(&m_rect, 0, sizeof(m_rect));
    memset(&m_texRect, 0, sizeof(m_texRect));
    memset(&m_srcRect, 0, sizeof(m_srcRect));
    memset(m_faces, 0, sizeof(m_faces));
}

void SQC_QUAD::SetColor(dword color)
{
    for (int i = 0; i < (int)(TEXTURED_QUAD_FACE_COUNT); ++i)
        m_faces[i].color = color;
}

int SQC_QUAD::Setup(int texture, RECT rect, SERVICE *service)
{
    m_service = service;
    if (!service)
        return 0;

    m_texture = texture;
    if (texture < 0)
    {
        memset(m_faces, 0, sizeof(m_faces));
        return 0;
    }

    m_rect = rect;

    memset(m_faces, 0, sizeof(m_faces));
    for (int i = 0; i < (int)(TEXTURED_QUAD_FACE_COUNT); ++i)
    {
        m_faces[i].color = 0x00FFFFFF;
        m_faces[i].back = 0xFF000000;
        m_faces[i].v = 0.5f;
        m_faces[i].u = 0.99999f;
    }

    int width = m_rect.right - m_rect.left;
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

    float du = 0.4f / (float)width;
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
    return 1;
}

int SQC_QUAD::SetupEx(int texture, RECT rect, SERVICE *service, RECT texRect, RECT srcRect)
{
    if (!Setup(texture, rect, service))
        return 0;

    int width = m_rect.right - m_rect.left;
    float du = 0.4f / (float)width;

    m_texRect = texRect;
    m_srcRect = srcRect;

    float uStart = (float)m_srcRect.left / (float)m_texRect.right;
    float uEnd = (float)m_srcRect.right / (float)m_texRect.right;
    float vStart = (float)m_srcRect.top / (float)m_texRect.bottom;
    float vEnd = (float)m_srcRect.bottom / (float)m_texRect.bottom;

    m_faces[0].a = uStart + du;
    m_faces[0].b = vStart + du;
    m_faces[1].a = uStart + du;
    m_faces[1].b = vEnd + du;
    m_faces[2].a = uEnd + du;
    m_faces[2].b = vStart + du;
    m_faces[3].a = uEnd + du;
    m_faces[3].b = vStart + du;
    m_faces[4].a = uStart + du;
    m_faces[4].b = vEnd + du;
    m_faces[5].a = uEnd + du;
    m_faces[5].b = vEnd + du;
    return 1;
}

void SQC_QUAD::SetRect(const RECT *rect)
{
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
    Draw();
}
