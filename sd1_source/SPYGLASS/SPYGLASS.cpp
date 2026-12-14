#include <windows.h>
#include <math.h>
#include <string.h>
#include "SPYGLASS.h"

// vapi slot 0xB8 takes the interface pointer as its first stack argument and a
// printf-style format ("f"); it is reached through the interface's own table.
typedef dword (__cdecl * API_EVENT)(void * api, dword cmd, dword target,
                                    dword id, char * fmt, ...);

#define API_EVENT_OF(iface) (((API_EVENT *)*(void **)(iface))[0xB8 / 4])

// The four one-letter event format strings ("f"), one per call site. They are
// separate 4-byte blocks in the reference .data; a four-row array keeps the
// compiler from folding identical literals into a single address.
static char g_fmt[4][4] = { "f", "f", "f", "f" };

dword SPYGLASS::Init(void * api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(2));

    if (!m_service)
        return 0;

    m_0C = 1;
    m_value[2] = 0.005f;

    m_camera = m_api->v42("camera_follow", 0);
    m_20 = m_camera;

    m_view = -1;
    m_active = 0;
    m_api->v62(1, m_04, 2);

    SPYGLASS_CAMERA * camera = (SPYGLASS_CAMERA *)m_api->v75(0);
    RECT rc;
    long size[2];
    SPYGLASS_DESC view;

    if (camera)
    {
        memset(&rc, 0, sizeof(rc));
        rc.right = 30 * camera->size / 100;
        rc.bottom = rc.right;
        OffsetRect(&rc, camera->x - rc.right / 2, camera->y - rc.right / 2);
    }
    else
    {
        m_api->v29(size);
        memset(&rc, 0, sizeof(rc));
        rc.right = 30 * size[0] / 100;
        rc.bottom = rc.right;
        OffsetRect(&rc, (size[0] - rc.right) / 2,
                   (size[1] - rc.right) / 2);
    }

    view.mode = 0x2D;
    view.handle = m_camera;
    view.flag = 0xFFFFFFFF;
    view.scale = 0.2f;
    view.left = rc.left;
    view.top = rc.top;
    view.right = rc.right;
    view.bottom = rc.bottom;
    view.flag5C = 0;

    m_max = 0.2f;
    m_zoom = 0.2f;
    m_min = 0.01f;

    memset(m_face, 0, sizeof(m_face));

    for (int i = 0; i < 6; i++)
    {
        m_face[i].color = 0;
        m_face[i].back = 0;
        m_face[i].u = 0.99999f;
        m_face[i].tw = 0.0f;
        m_face[i].th = 0.0f;
    }

    m_face[0].x = (float)rc.left;
    m_face[0].y = (float)rc.top;
    m_face[1].x = (float)rc.left;
    m_face[1].y = (float)rc.bottom;
    m_face[2].x = (float)rc.right;
    m_face[2].y = (float)rc.top;
    m_face[3].x = (float)rc.right;
    m_face[3].y = (float)rc.top;
    m_face[4].x = (float)rc.left;
    m_face[4].y = (float)rc.bottom;
    m_face[5].x = (float)rc.right;
    m_face[5].y = (float)rc.bottom;

    float halfW = (float)(rc.right - rc.left) * 0.5f;
    float halfH = (float)(rc.bottom - rc.top) * 0.5f;
    float radius = halfW < halfH ? halfW : halfH;
    float cx = (float)(rc.right + rc.left) * 0.5f;
    float cy = (float)(rc.bottom + rc.top) * 0.5f;

    BuildOcean(cx, cy, radius);

    m_texture = m_service->v06("opocean2.tf");

    m_view = m_api->v68(&view);
    m_api->v72(m_view, 0);
    return 1;
}

dword SPYGLASS::f4(dword a, dword b)
{
    (void)a;

    if (!m_active)
        return 0;

    if (m_skip)
    {
        m_skip = 0;
        return 0;
    }

    dword view = m_api->v73(b);

    if (view == (dword)m_view)
    {
        m_api->v75(view);
        m_0C |= 0x10;
        m_service->v37(m_04);
        return 0;
    }

    m_0C &= ~0x10;

    m_service->v27(0x1B, 1);
    m_service->v27(0x13, 1);
    m_service->v27(0x14, 2);
    m_service->v27(0x0E, 1);
    m_service->v27(0x17, 8);
    m_service->v12(&m_face[0], 1);
    m_service->v12(&m_face[3], 2);
    m_service->v27(0x17, 7);
    m_service->v27(0x1B, 1);
    m_service->v27(0x13, 2);
    m_service->v27(0x14, 2);

    for (int i = 0; i < 32; i++)
        m_service->v12(&m_ocean[i][0], m_texture);

    m_service->v27(0x1B, 0);
    return 0;
}

dword SPYGLASS::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;

    if (head.type == 0x0E)
        m_view = head.command;

    return 1;
}

dword SPYGLASS::f5(dword msg, dword wparam, dword lparam)
{
    (void)lparam;

    if (msg != 0x100)
        return 1;

    SPYGLASS_DESC desc;

    switch (wparam)
    {
    case 'A':
        if (m_active)
        {
            m_zoom += 0.005f;
            if (m_zoom >= m_max)
                m_zoom = m_max;

            desc.mode = 8;
            desc.scale = m_zoom;
            m_api->v71(m_view, &desc);
            (API_EVENT_OF(m_api))(m_api, 0x14, m_camera, m_04, g_fmt[3],
                                  m_zoom * 0.002f);
        }
        break;

    case 'D':
        if (m_active)
        {
            m_zoom -= 0.005;
            if (m_zoom <= m_min)
                m_zoom = m_min;

            desc.mode = 8;
            desc.scale = m_zoom;
            m_api->v71(m_view, &desc);
            (API_EVENT_OF(m_api))(m_api, 0x14, m_camera, m_04, g_fmt[2],
                                  m_zoom * 0.002f);
        }
        break;

    case 'G':
        m_active = !m_active;

        if (m_active)
        {
            m_service->v37(m_04);
            m_zoom = m_max;
            m_skip = 1;
            (API_EVENT_OF(m_api))(m_api, 0x14, m_camera, m_04, g_fmt[0],
                                  m_zoom * 0.002f);
            desc.mode = 0x28;
            desc.scale = m_zoom;
            desc.flag5C = 1;
            m_api->v71(m_view, &desc);
        }
        else
        {
            (API_EVENT_OF(m_api))(m_api, 0x14, m_camera, m_04, g_fmt[1], 0.002f);
            desc.mode = 0x20;
            desc.flag5C = 0;
            m_api->v71(m_view, &desc);
        }
        break;
    }

    return 1;
}

void SPYGLASS::BuildOcean(float cx, float cy, float radius)
{
    for (dword i = 0; i < 32; i++)
    {
        SPYGLASS_FACE * face = &m_ocean[i][0];

        face[0].color = 0xFFFFFF;
        face[0].back = 0xFF000000;
        face[0].v = 0.5f;
        face[0].u = 0.0f;
        face[0].tw = 1.0f;
        face[0].th = 0.0f;

        face[1].color = 0xFFFFFF;
        face[1].back = 0xFF000000;
        face[1].v = 0.5f;
        face[1].u = 0.0f;
        face[1].tw = 1.0f;
        face[1].th = 0.0f;

        face[2].color = 0xFFFFFF;
        face[2].back = 0xFF000000;
        face[2].v = 0.5f;
        face[2].u = 0.0f;
        face[2].tw = 1.0f;
        face[2].th = 0.0f;

        face[0].x = cx;
        face[0].y = cy;

        float a = (float)i * 0.1963495463f;
        float b = (float)(i + 1) * 0.1963495463f;

        face[1].x = cx + (float)cos(a) * radius;
        face[1].y = cy + (float)sin(a) * radius;
        face[2].x = cx + (float)cos(b) * radius;
        face[2].y = cy + (float)sin(b) * radius;
    }
}
