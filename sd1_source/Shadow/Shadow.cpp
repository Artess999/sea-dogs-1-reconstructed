#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "Shadow.h"

// The texture index the module keeps for its lifetime (0xFFFFFFFF until the
// first successful load).
static long g_texture = -1;

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new SHADOW;
}

dword SHADOW::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)((VAPI *)m_api)->v59(((VAPI *)api)->v50(), 2);
    if (!m_service)
        return 0;

    if (g_texture == -1)
    {
        g_texture = m_service->v06("shadow.tf");
        if (g_texture == -1)
            return 0;
    }

    long id = ((VAPI *)m_api)->v42("coordinator", "coordinator");
    if (id >= 0)
        m_node = (SHADOW_NODE *)((VAPI *)m_api)->v40(id);

    m_flags = 1;
    m_offset = rand() * 1.831110552075188e-07f + 0.001f;
    return 1;
}

dword SHADOW::ProcessMessage(MESSAGE * message)
{
    MESSAGE_HEAD head = message->head;

    if (head.type == 0x0E)
    {
        VAPI * api = (VAPI *)m_api;

        m_target = message->reserved;
        if (!api->v40(m_target))
            m_target = -1;
    }
    return 0;
}

dword SHADOW::f4(dword a, dword b)
{
    (void)a;

    m_palette = ((SHADOW_PALETTE *)m_service->v29())->m_table;

    SHADOW_NODE * node = (SHADOW_NODE *)((VAPI *)m_api)->v40(m_target);
    if (!node)
        return 0;

    SHADOW_VIEW * view = (SHADOW_VIEW *)((VAPI *)m_api)->v75(((VAPI *)m_api)->v73(b));

    float dz = view->z - node->z;
    float dx = view->x - node->x;
    float dist = (float)sqrt(dx * dx + dz * dz);
    long index = (long)(dist * 255.0f);

    if ((dword)index > 0xFFFF)
        index = 0xFFFF;

    dword shade = m_palette[index];
    dword alpha = shade * shade;

    alpha >>= 8;

    dword color = (alpha << 16) | (alpha << 8) | alpha;

    SHADOW_FACE face[4];

    face[0].u = 0.5f;
    face[0].color = color;
    face[0].back = 0xFF000000;
    face[0].x = node->x - 0.25f;
    face[0].y = node->y + m_offset;
    face[0].z = node->z - 0.25f;
    face[0].tw = 0.0f;
    face[0].th = 0.0f;

    face[1].u = 0.5f;
    face[1].color = color;
    face[1].back = 0xFF000000;
    face[1].x = node->x + 0.25f;
    face[1].y = node->y + m_offset;
    face[1].z = node->z - 0.25f;
    face[1].tw = 1.0f;
    face[1].th = 0.0f;

    face[2].u = 0.5f;
    face[2].color = color;
    face[2].back = 0xFF000000;
    face[2].x = node->x - 0.25f;
    face[2].y = node->y + m_offset;
    face[2].z = node->z + 0.25f;
    face[2].tw = 0.0f;
    face[2].th = 1.0f;

    face[3].u = 0.5f;
    face[3].color = color;
    face[3].back = 0xFF000000;
    face[3].x = node->x + 0.25f;
    face[3].y = node->y + m_offset;
    face[3].z = node->z + 0.25f;
    face[3].tw = 1.0f;
    face[3].th = 1.0f;

    m_service->v27(0x0E, 0);
    m_service->v27(0x16, 1);
    m_service->v27(0x0F, 0);
    m_service->v27(0x1B, 1);
    m_service->v27(0x15, 2);
    m_service->v27(0x13, 1);
    m_service->v27(0x14, 4);
    m_service->v10((dword)g_texture, &face[0], 0);
    m_service->v10((dword)g_texture, &face[1], 0);
    m_service->v27(0x1B, 0);
    m_service->v27(0x16, 3);
    m_service->v27(0x0E, 1);
    return 1;
}

dword SHADOW::Realize(dword delta)
{
    (void)delta;
    return 0;
}
