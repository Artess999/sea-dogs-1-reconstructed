#include <windows.h>
#include "face.h"
#include <string.h>
#include "BINOKULAR.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new BINOKULAR;
}

BOOL BINOKULAR::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!m_api)
    {
        return 0;
    }

    SERVICE *service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!service)
    {
        return 0;
    }
    m_service = service;

    m_flags |= 1;
    m_ready = 0;
    m_texture = m_service->LoadTextureResource((dword) "Binokular2.tf");
    if (m_texture == INVALID_TEXTURE)
    {
        return 0;
    }
    return 1;
}

long BINOKULAR::Realize(dword deltaTime, long viewportCode)
{

    if (!m_ready)
    {
        long size[2];
        m_api->GetScreenSize(size);

        ENGINE_CAMERA_RECORD *cam = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(0);

        if (!cam)
            return 0;

        float top = (float)cam->m_rect.top - 0.1f;
        float bottom = (float)cam->m_rect.bottom;
        float left = (float)cam->m_rect.left - 0.1f;
        float right = (float)cam->m_rect.right;

        SetQuad(&m_face[0], left, top, 0.0f, 0.5f, 0.0f, top / (float)size[1], 0xFFFFFF, 0xFF000000);
        SetQuad(&m_face[1], right, top, 0.0f, 0.5f, 1.0f, top / (float)size[1], 0xFFFFFF, 0xFF000000);
        SetQuad(&m_face[2], right, bottom, 0.0f, 0.5f, 1.0f, bottom / (float)size[1], 0xFFFFFF, 0xFF000000);
        SetQuad(&m_face[3], left, bottom, 0.0f, 0.5f, 0.0f, bottom / (float)size[1], 0xFFFFFF, 0xFF000000);

        memcpy(&m_copy, &m_face[0], sizeof(m_copy));
        m_ready = 1;
    }

    m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ZERO);
    m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_SRCCOLOR);
    m_service->SetRenderState(RENDER_STATE_TEXTUREADDRESS, RENDER_TADDRESS_CLAMP);
    m_service->DrawProjectedTriangles((dword)&m_face[0], m_texture);
    m_service->DrawProjectedTriangles((dword)&m_face[2], m_texture);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_TEXTUREADDRESS, RENDER_TADDRESS_WRAP);
    m_service->SetRenderState(RENDER_STATE_ZENABLE, 1);
    return 1;
}

void BINOKULAR::SetQuad(TEXTURED_SPRITE_FACE *quad, float x, float y, float texU, float texV, float texWidth,
                        float texHeight, dword color, dword back)
{
    quad->x = x;
    quad->y = y;
    quad->u = texU;
    quad->tw = texWidth;
    quad->th = texHeight;
    quad->v = texV;
    quad->color = color;
    quad->back = back;
}
