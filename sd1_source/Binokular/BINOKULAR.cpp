#include <windows.h>
#include <string.h>
#include "BINOKULAR.h"

void __stdcall SetQuad(BINOKULAR_FACE * q, float x, float y, float u, float v,
                       float w, float h, dword color, dword back);

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new BINOKULAR;
}

dword BINOKULAR::Init(void * api)
{
    m_api = (VAPI *)api;
    m_service = (SERVICE *)m_api->v59(((VAPI *)api)->v50(2));

    m_flags |= 1;
    m_ready = 0;
    m_texture = m_service->v06("Binokular2.tf");
    return 1;
}

dword BINOKULAR::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    if (!m_ready)
    {
        long size[2];
        m_api->v29(size);

        Entity * cam = (Entity *)m_api->v75(0);

        if (!cam)
            return 0;

        float top = (float)*(long *)((char *)cam + 0x34) - 0.1f;
        float bottom = (float)*(long *)((char *)cam + 0x3C);
        float left = (float)*(long *)((char *)cam + 0x30) - 0.1f;
        float right = (float)*(long *)((char *)cam + 0x38);

        SetQuad(&m_face[0], left, top, 0.0f, 0.5f, 0.0f, top / (float)size[1],
                0xFFFFFF, 0xFF000000);
        SetQuad(&m_face[1], right, top, 0.0f, 0.5f, 1.0f, top / (float)size[1],
                0xFFFFFF, 0xFF000000);
        SetQuad(&m_face[2], right, bottom, 0.0f, 0.5f, 1.0f, bottom / (float)size[1],
                0xFFFFFF, 0xFF000000);
        SetQuad(&m_face[3], left, bottom, 0.0f, 0.5f, 0.0f, bottom / (float)size[1],
                0xFFFFFF, 0xFF000000);

        memcpy(&m_copy, &m_face[0], 0x20);
        m_ready = 1;
    }

    m_service->v27(0x0F, 0);
    m_service->v27(0x1B, 1);
    m_service->v27(0x13, 1);
    m_service->v27(0x14, 3);
    m_service->v27(3, 3);
    m_service->v12(&m_face[0], m_texture);
    m_service->v12(&m_face[2], m_texture);
    m_service->v27(0x1B, 0);
    m_service->v27(3, 1);
    m_service->v27(7, 1);
    return 1;
}

void __stdcall SetQuad(BINOKULAR_FACE * q, float x, float y, float u, float v,
                       float w, float h, dword color, dword back)
{
    q->x = x;
    q->y = y;
    q->u = u;
    q->tw = w;
    q->th = h;
    q->v = v;
    q->color = color;
    q->back = back;
}
