#include <windows.h>
#include "cvector.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "camera.h"
#include "FOUNTAIN.h"
#include "message_cursor.h"

static FOUNTAIN_MESH g_mesh;

__declspec(dllexport) Entity *CreateEntity()
{
    return new FOUNTAIN;
}

BOOL FOUNTAIN::Init(void *api)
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

    m_sea = (SEA *)m_api->GetEntity(m_api->FindEntityByName((char *)"sea", 0));
    if (!m_sea)
        return 0;

    m_coordinator = (COORDINATOR *)m_api->GetEntity(m_api->FindEntityByName((char *)"coordinator", 0));

    m_flags = 1;
    memset(m_matrix, 0, sizeof(m_matrix));
    m_matrix[15] = 1.0f;
    m_matrix[10] = 1.0f;
    m_matrix[5] = 1.0f;
    m_matrix[0] = 1.0f;

    g_mesh.LoadTextures(m_renderer);
    return 1;
}

long FOUNTAIN::ProcessMessage(LPBYTE pData)
{
    if (!pData || !m_soundService)
    {
        return 0;
    }

    MESSAGE_CURSOR *message = (MESSAGE_CURSOR *)pData;
    pData = (LPBYTE)&message->payload;

    if (message->head.type == MSG_ENGINE_SET_DATA)
    {
        CVECTOR position;
        position.x = *(float *)&((MESSAGE_PAYLOAD_WORD *)pData)->firstWord;
        position.y = 0.0f;
        position.z = *(float *)&((MESSAGE_PAYLOAD_WORD *)pData)->secondWord;

        m_soundService->PlaySoundByName("fountain", (dword)position.v, 0);
        Spawn(position.x, position.z);
    }
    return 0;
}

void FOUNTAIN::Spawn(float x, float z)
{
    int particleIndex;

    for (particleIndex = 0; particleIndex < m_count; particleIndex++)
    {
        if (!m_particles[particleIndex].active)
        {
            m_particles[particleIndex].Setup(x, z, g_mesh.RandType(), m_coordinator);
            return;
        }
    }

    int newCount = m_count + FOUNTAIN_SPAWN_CHUNK;
    FOUNTAIN_PARTICLE *grownParticles = (FOUNTAIN_PARTICLE *)realloc(m_particles, sizeof(FOUNTAIN_PARTICLE) * newCount);
    if (!grownParticles)
    {
        return;
    }

    m_particles = grownParticles;
    m_count = newCount;
    memset(&m_particles[particleIndex], 0, sizeof(m_particles[0]) * FOUNTAIN_SPAWN_CHUNK);
    m_particles[particleIndex].Setup(x, z, g_mesh.RandType(), m_coordinator);
}

long FOUNTAIN::Execute(dword delta)
{
    return 0;
}

long FOUNTAIN::Realize(dword delta, long viewIndex)
{
    if (!m_api || !m_renderer)
    {
        return 0;
    }

    ENGINE_CAMERA_RECORD *view = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(m_api->GetCameraSlotByIndex(viewIndex));
    if (!view)
    {
        return 0;
    }

    m_renderer->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_NONE);
    m_renderer->SetRenderState(RENDER_STATE_TEXTUREADDRESSV, RENDER_TADDRESS_BORDER);
    m_renderer->SetRenderState(RENDER_STATE_ZENABLE, 1);
    m_renderer->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);
    m_renderer->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_renderer->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
    m_renderer->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    m_renderer->ApplyTransform((dword)m_matrix);

    float deltaSeconds = (float)delta * 0.001f;

    for (int particleIndex = 0; particleIndex < m_count; particleIndex++)
    {
        if (m_particles[particleIndex].active)
        {
            m_particles[particleIndex].Update(deltaSeconds, view->m_vecA.x, view->m_vecA.z);
            g_mesh.Render(&m_particles[particleIndex], m_sea);
            g_mesh.Submit(m_renderer);
        }
    }

    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    m_renderer->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_renderer->SetRenderState(RENDER_STATE_TEXTUREADDRESSV, RENDER_TADDRESS_WRAP);
    m_renderer->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_CCW);
    m_renderer->SetTextureStageState(0, TEXTURE_STAGE_ALPHAARG1, RENDER_TA_TEXTURE);
    return 0;
}
