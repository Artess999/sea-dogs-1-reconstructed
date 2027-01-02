#include <windows.h>
#include <math.h>
#include <string.h>
#include "SPYGLASS.h"
#include "message_cursor.h"

SPYGLASS::SPYGLASS()
{
    m_api = 0;
    m_service = 0;
    m_viewId = -1;
    m_cameraId = -1;
    m_oceanTexture = -1;
    m_active = 0;
    m_skipFrame = 0;
    m_zoom = 0.0f;
    m_minZoom = 0.0f;
    m_maxZoom = 0.0f;
}

BOOL SPYGLASS::Init(void *api)
{
    m_api = (VAPI *)api;
    m_viewId = -1;

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);

    if (!m_service)
        return 0;

    m_flags = 1;
    m_value[2] = 0.005f;

    m_cameraId = m_api->FindEntityByName("camera_follow", 0);
    m_refId = m_cameraId;

    m_viewId = -1;
    m_active = 0;
    m_api->SetWatcher(1, m_id, 2);

    ENGINE_CAMERA_RECORD *camera = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(0);
    RECT rect;
    long screenSize[2];
    ENGINE_CAMERA_RECORD desc;

    if (camera)
    {
        memset(&rect, 0, sizeof(rect));
        rect.right = 30 * camera->m_width / 100;
        rect.bottom = rect.right;
        OffsetRect(&rect, camera->m_centerX - rect.right / 2, camera->m_centerY - rect.right / 2);
    }
    else
    {
        m_api->GetScreenSize(screenSize);
        memset(&rect, 0, sizeof(rect));
        rect.right = 30 * screenSize[0] / 100;
        rect.bottom = rect.right;
        OffsetRect(&rect, (screenSize[0] - rect.right) / 2, (screenSize[1] - rect.right) / 2);
    }

    desc.m_flags = 0x2D;
    m_maxZoom = 0.2f;
    m_zoom = 0.2f;
    m_minZoom = 0.01f;

    desc.m_rect.left = rect.left;
    desc.m_rect.top = rect.top;
    desc.m_rect.right = rect.right;
    desc.m_rect.bottom = rect.bottom;
    desc.m_entityA = m_cameraId;
    desc.m_fov = 0.2f;
    desc.m_enabled = 0;
    desc.m_entityB = -1;

    memset(m_screenFaces, 0, sizeof(m_screenFaces));

    for (int i = 0; i < (int)(SPYGLASS_SCREEN_FACE_COUNT); i++)
    {
        m_screenFaces[i].color = 0;
        m_screenFaces[i].back = 0;
        m_screenFaces[i].u = 0.99999f;
        m_screenFaces[i].tw = 0.0f;
        m_screenFaces[i].th = 0.0f;
    }

    m_screenFaces[0].x = (float)rect.left;
    m_screenFaces[0].y = (float)rect.top;
    m_screenFaces[1].x = (float)rect.left;
    m_screenFaces[1].y = (float)rect.bottom;
    m_screenFaces[2].x = (float)rect.right;
    m_screenFaces[2].y = (float)rect.top;
    m_screenFaces[3].x = (float)rect.right;
    m_screenFaces[3].y = (float)rect.top;
    m_screenFaces[4].x = (float)rect.left;
    m_screenFaces[4].y = (float)rect.bottom;
    m_screenFaces[5].x = (float)rect.right;
    m_screenFaces[5].y = (float)rect.bottom;

    float halfWidth = (float)(rect.right - rect.left) * 0.5f;
    float halfHeight = (float)(rect.bottom - rect.top) * 0.5f;
    float radius = halfWidth < halfHeight ? halfWidth : halfHeight;
    float centerX = (float)(rect.right + rect.left) * 0.5f;
    float centerY = (float)(rect.bottom + rect.top) * 0.5f;

    BuildOcean(centerX, centerY, radius);

    m_oceanTexture = m_service->LoadTextureResource((dword) "opocean2.tf");

    m_viewId = m_api->AddCamera(&desc);
    m_api->MoveCamera(m_viewId, 0);
    return 1;
}

long SPYGLASS::Realize(dword, long viewIndex)
{

    if (!m_active)
        return 0;

    if (m_skipFrame)
    {
        m_skipFrame = 0;
        return 0;
    }

    dword viewId = m_api->GetCameraSlotByIndex(viewIndex);

    if (viewId == (dword)m_viewId)
    {
        m_api->GetCamera(viewId);
        m_flags |= 0x10;
        m_service->UpdateEntityTransform(m_id);
        return 0;
    }

    m_flags &= ~0x10;

    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ZERO);
    m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_ALWAYS);
    m_service->DrawProjectedTriangles((dword)&m_screenFaces[0], 1);
    m_service->DrawProjectedTriangles((dword)&m_screenFaces[3], 2);
    m_service->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_GREATEREQUAL);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
    m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);

    for (int i = 0; i < (int)(SPYGLASS_OCEAN_FACE_COUNT); i++)
        m_service->DrawProjectedTriangles((dword)&m_ocean[i][0], m_oceanTexture);

    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    return 0;
}

long SPYGLASS::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == MSG_ENGINE_SET_DATA)
        m_viewId = head.command;

    return 1;
}

long SPYGLASS::ProcessMessage(dword msg, dword wparam, dword lparam)
{

    if (msg != WM_KEYDOWN)
        return 1;

    ENGINE_CAMERA_RECORD desc;

    switch (wparam)
    {
        case 'A':
            if (m_active)
            {
                m_zoom += 0.005f;
                if (m_zoom >= m_maxZoom)
                    m_zoom = m_maxZoom;

                desc.m_flags = 8;
                desc.m_fov = m_zoom;
                m_api->UpdateCamera(m_viewId, &desc);
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_CAMERA_SET_SENSITIVITY, m_cameraId, m_id, "f",
                                              m_zoom * 0.002f);
            }
            break;

        case 'D':
            if (m_active)
            {
                m_zoom -= 0.005;
                if (m_zoom <= m_minZoom)
                    m_zoom = m_minZoom;

                desc.m_flags = 8;
                desc.m_fov = m_zoom;
                m_api->UpdateCamera(m_viewId, &desc);
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_CAMERA_SET_SENSITIVITY, m_cameraId, m_id, "f",
                                              m_zoom * 0.002f);
            }
            break;

        case 'G':
            m_active = !m_active;

            if (m_active)
            {
                m_service->UpdateEntityTransform(m_id);
                m_skipFrame = 1;
                m_zoom = m_maxZoom;
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_CAMERA_SET_SENSITIVITY, m_cameraId, m_id, "f",
                                              m_zoom * 0.002f);
                desc.m_flags = 0x28;
                desc.m_fov = m_zoom;
                desc.m_enabled = 1;
                m_api->UpdateCamera(m_viewId, &desc);
            }
            else
            {
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_CAMERA_SET_SENSITIVITY, m_cameraId, m_id, "f", 0.002f);
                desc.m_flags = 0x20;
                desc.m_enabled = 0;
                m_api->UpdateCamera(m_viewId, &desc);
            }
            break;
    }

    return 1;
}

void SPYGLASS::BuildOcean(float centerX, float centerY, float radius)
{
    for (dword i = 0; i < SPYGLASS_OCEAN_FACE_COUNT; i++)
    {
        m_ocean[i][0].color = 0xFFFFFF;
        m_ocean[i][0].back = 0xFF000000;
        m_ocean[i][0].v = 0.5f;
        m_ocean[i][0].u = 0.0f;
        m_ocean[i][0].tw = 1.0f;
        m_ocean[i][0].th = 0.0f;
        m_ocean[i][1].color = 0xFFFFFF;
        m_ocean[i][1].back = 0xFF000000;
        m_ocean[i][1].v = 0.5f;
        m_ocean[i][1].u = 0.0f;
        m_ocean[i][1].tw = 1.0f;
        m_ocean[i][1].th = 0.0f;
        m_ocean[i][2].color = 0xFFFFFF;
        m_ocean[i][2].back = 0xFF000000;
        m_ocean[i][2].v = 0.5f;
        m_ocean[i][2].u = 0.0f;
        m_ocean[i][2].tw = 1.0f;
        m_ocean[i][2].th = 0.0f;

        m_ocean[i][0].x = centerX;
        m_ocean[i][0].y = centerY;

        float startAngle = (float)i * 0.1963495463f;
        float endAngle = (float)(i + 1) * 0.1963495463f;

        m_ocean[i][1].x = centerX + (float)cos(startAngle) * radius;
        m_ocean[i][1].y = centerY + (float)sin(startAngle) * radius;
        m_ocean[i][2].x = centerX + (float)cos(endAngle) * radius;
        m_ocean[i][2].y = centerY + (float)sin(endAngle) * radius;
    }
}
