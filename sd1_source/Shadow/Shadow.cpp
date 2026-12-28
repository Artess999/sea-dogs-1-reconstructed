#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "camera.h"
#include "Shadow.h"
#include "message_cursor.h"

// The texture index the module keeps for its lifetime (0xFFFFFFFF until the
// first successful load).
static long g_texture = INVALID_TEXTURE;

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new SHADOW;
}

BOOL SHADOW::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)((VAPI *)m_api)->GetService(((VAPI *)api)->GetLayerId(), 2);
    if (!m_service)
        return 0;

    if (g_texture == INVALID_TEXTURE)
    {
        g_texture = m_service->LoadTextureResource((dword) "shadow.tf");
        if (g_texture == INVALID_TEXTURE)
            return 0;
    }

    long coordinatorId = ((VAPI *)m_api)->FindEntityByName("coordinator", "coordinator");
    if (coordinatorId >= 0)
        m_node = (GAME_ENTITY *)((VAPI *)m_api)->GetEntity(coordinatorId);

    m_flags = 1;
    m_offset = rand() * 1.831110552075188e-07f + 0.001f;
    return 1;
}

// The reference translation unit schedules ProcessMessage with /Ow: the
// GetEntity argument push comes before the target-id store.
#pragma optimize("w", on)

long SHADOW::ProcessMessage(LPBYTE pData)
{
    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == 0x0E)
    {
        VAPI *api = (VAPI *)m_api;

        m_target = ((MESSAGE_CURSOR *)pData)->payload.word.word0;
        if (!api->GetEntity(m_target))
            m_target = -1;
    }
    return 0;
}

#pragma optimize("", on)

long SHADOW::Realize(dword, long viewContext)
{
    SHADOW_FACE corners[4];

    m_palette = ((SHADOW_PALETTE *)m_service->GetLayerData())->m_table;

    GAME_ENTITY *node = (GAME_ENTITY *)((VAPI *)m_api)->GetEntity(m_target);
    if (!node)
        return 0;

    ENGINE_CAMERA_RECORD *view =
        (ENGINE_CAMERA_RECORD *)((VAPI *)m_api)->GetCamera(((VAPI *)m_api)->GetCameraSlotByIndex(viewContext));

    float dz = view->m_vecA.z - node->m_pos.z;
    float dx = view->m_vecA.x - node->m_pos.x;
    float dist = (float)sqrt(dx * dx + dz * dz);
    long shadeIndex = (long)(dist * 255.0f);

    if ((dword)shadeIndex > 0xFFFF)
        shadeIndex = 0xFFFF;

    dword shade = m_palette[shadeIndex];
    dword alpha = shade * shade;

    alpha >>= 8;

    dword color = alpha;
    dword pair = (color << 8) | color;

    color |= pair << 8;

    corners[0].color = color;
    corners[0].backColor = 0xFF000000;
    corners[0].u = 0.5f;
    corners[0].x = node->m_pos.x - 0.25f;
    corners[0].y = node->m_pos.y + m_offset;
    corners[0].z = node->m_pos.z - 0.25f;
    corners[0].texU = 0.0f;
    corners[0].texV = 0.0f;

    corners[1].color = color;
    corners[1].backColor = 0xFF000000;
    corners[1].u = 0.5f;
    corners[1].x = node->m_pos.x + 0.25f;
    corners[1].y = node->m_pos.y + m_offset;
    corners[1].z = node->m_pos.z - 0.25f;
    corners[1].texU = 1.0f;
    corners[1].texV = 0.0f;

    corners[2].color = color;
    corners[2].backColor = 0xFF000000;
    corners[2].u = 0.5f;
    corners[2].x = node->m_pos.x - 0.25f;
    corners[2].y = node->m_pos.y + m_offset;
    corners[2].z = node->m_pos.z + 0.25f;
    corners[2].texU = 0.0f;
    corners[2].texV = 1.0f;

    corners[3].color = color;
    corners[3].backColor = 0xFF000000;
    corners[3].u = 0.5f;
    corners[3].x = node->m_pos.x + 0.25f;
    corners[3].y = node->m_pos.y + m_offset;
    corners[3].z = node->m_pos.z + 0.25f;
    corners[3].texU = 1.0f;
    corners[3].texV = 1.0f;

    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_NONE);
    m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_TEXTUREMAPBLEND, RENDER_TBLEND_MODULATE);
    m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ZERO);
    m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_INVSRCCOLOR);
    m_service->DrawClippedPolygon((dword)g_texture, (dword)&corners[0], 0);
    m_service->DrawClippedPolygon((dword)g_texture, (dword)&corners[1], 0);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_CCW);
    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    return 1;
}

long SHADOW::Execute(dword delta)
{
    return 0;
}
