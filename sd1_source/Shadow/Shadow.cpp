#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "camera.h"
#include "Shadow.h"
#include "layer_data.h"
#include "message_cursor.h"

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

    m_service = (SERVICE *)m_api->GetService(((VAPI *)api)->GetLayerId(), 2);
    if (!m_service)
        return 0;

    if (g_texture == INVALID_TEXTURE)
    {
        g_texture = m_service->LoadTextureResource((dword) "shadow.tf");
        if (g_texture == INVALID_TEXTURE)
            return 0;
    }

    long coordinatorId = m_api->FindEntityByName("coordinator", "coordinator");
    if (coordinatorId >= 0)
        m_node = (GAME_ENTITY *)m_api->GetEntity(coordinatorId);

    m_flags = 1;
    m_offset = rand() * 1.831110552075188e-07f + 0.001f;
    return 1;
}


long SHADOW::ProcessMessage(LPBYTE pData)
{
    if (!pData)
    {
        return 0;
    }

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == MSG_ENGINE_SET_DATA)
    {
        VAPI *api = m_api;
        if (!api)
        {
            return 0;
        }

        m_target = ((MESSAGE_CURSOR *)pData)->payload.word.firstWord;
        if (!api->GetEntity(m_target))
            m_target = -1;
    }
    return 0;
}


long SHADOW::Realize(dword, long viewContext)
{
    SHADOW_FACE corners[4];

    if (!m_api || !m_service)
    {
        return 0;
    }

    LAYER_DATA *layerData = (LAYER_DATA *)m_service->GetLayerData();
    if (!layerData || !layerData->m_alphaRamp)
    {
        return 0;
    }

    m_palette = layerData->m_alphaRamp;

    GAME_ENTITY *node = (GAME_ENTITY *)m_api->GetEntity(m_target);
    if (!node)
        return 0;

    ENGINE_CAMERA_RECORD *view = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(m_api->GetCameraSlotByIndex(viewContext));
    if (!view)
    {
        return 0;
    }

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
