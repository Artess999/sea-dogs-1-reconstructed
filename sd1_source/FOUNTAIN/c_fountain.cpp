#include <windows.h>
#include "cvector.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "FOUNTAIN.h"
#include "message_cursor.h"

// FOUNTAIN.dll: entity implementation (one translation unit).

static FOUNTAIN_MESH g_mesh;

__declspec(dllexport) Entity *CreateEntity()
{
    return new FOUNTAIN;
}

dword FOUNTAIN::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_renderer = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_renderer)
        return 0;

    m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_soundService)
        return 0;

    m_sea = (SEA_API *)m_api->GetEntity(m_api->FindEntityByName((char *)"sea", 0));
    if (!m_sea)
        return 0;

    m_coordinator = (COORDINATOR_API *)m_api->GetEntity(m_api->FindEntityByName((char *)"coordinator", 0));

    m_flags = 1;
    memset(m_matrix, 0, sizeof(m_matrix));
    m_matrix[15] = 1.0f;
    m_matrix[10] = 1.0f;
    m_matrix[5] = 1.0f;
    m_matrix[0] = 1.0f;

    g_mesh.LoadTextures(m_renderer);
    return 1;
}

dword FOUNTAIN::ProcessMessage(LPBYTE pData)
{
    MESSAGE_CURSOR *message = (MESSAGE_CURSOR *)pData;
    pData = (LPBYTE)&message->payload;

    if (message->head.type == 0x0E)
    {
        CVECTOR position;
        position.x = *(float *)&((MESSAGE_PAYLOAD_WORD *)pData)->word0;
        position.y = 0.0f;
        position.z = *(float *)&((MESSAGE_PAYLOAD_WORD *)pData)->word1;

        m_soundService->PlaySoundByName("fountain", (dword)position.v, 0);
        Spawn(position.x, position.z);
    }
    return 0;
}

void FOUNTAIN::Spawn(float x, float y)
{
    int particleIndex;

    for (particleIndex = 0; particleIndex < m_count; particleIndex++)
    {
        if (!m_particles[particleIndex].active)
        {
            m_particles[particleIndex].Setup(x, y, g_mesh.RandType(), m_coordinator);
            return;
        }
    }

    m_count += 16;
    m_particles = (FOUNTAIN_PARTICLE *)realloc(m_particles, sizeof(FOUNTAIN_PARTICLE) * m_count);
    memset(&m_particles[particleIndex], 0, 16 * sizeof(FOUNTAIN_PARTICLE));
    m_particles[particleIndex].Setup(x, y, g_mesh.RandType(), m_coordinator);
}

dword FOUNTAIN::Execute(dword delta)
{
    return 0;
}

long FOUNTAIN::Realize(dword delta, long viewIndex)
{
    m_renderer->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_NONE);
    m_renderer->SetRenderState(RENDER_STATE_TEXTUREADDRESSV, RENDER_TADDRESS_BORDER);
    m_renderer->SetRenderState(RENDER_STATE_ZENABLE, 1);
    m_renderer->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);
    m_renderer->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_renderer->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
    m_renderer->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    m_renderer->ApplyTransform((dword)m_matrix);

    // The engine view descriptor: camera position at +0x18, look at +0x24.
    struct FOUNTAIN_VIEW
    {
        char pad_00[0x18];
        float pos[3];
        float dir[3];
    };

    FOUNTAIN_VIEW *view = (FOUNTAIN_VIEW *)m_api->GetCamera(m_api->GetCameraSlotByIndex(viewIndex));
    float deltaSeconds = (float)delta * 0.001f;

    for (int particleIndex = 0; particleIndex < m_count; particleIndex++)
    {
        if (m_particles[particleIndex].active)
        {
            m_particles[particleIndex].Update(deltaSeconds, view->pos[0], view->pos[2]);
            g_mesh.Render(&m_particles[particleIndex], m_sea);
            g_mesh.Submit(m_renderer);
        }
    }

    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    m_renderer->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_renderer->SetRenderState(RENDER_STATE_TEXTUREADDRESSV, RENDER_TADDRESS_WRAP);
    m_renderer->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_CCW);
    return 0;
}
