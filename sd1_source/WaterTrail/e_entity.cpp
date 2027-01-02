#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "WATER_TRAIL.h"
#include "message_cursor.h"

struct TRAIL_ADJUST_MESSAGE
{
    MESSAGE_HEAD head;
    dword selector;
    float value;
};

struct TRAIL_CONFIGURE_MESSAGE
{
    MESSAGE_HEAD head;
    float trailOffset;
    float pointAY;
    float pointAZ;
    float baseSize;
    float pointBY;
    float pointBZ;
};

BOOL WATER_TRAIL::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!m_api)
        return 0;

    m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_renderService)
        return 0;

    dword coordId = m_api->FindEntityByName("coordinator", "coordinator");
    m_coordinator = 0;
    if ((int)coordId >= 0)
        m_coordinator = (COORDINATOR *)m_api->GetEntity(coordId);

    m_flags = 1;
    g_sea = g_seaObject = (SEA *)m_api->GetEntity(m_api->FindEntityByName("sea", 0));
    m_radius = 1.0f;

    float particleHeight = (float)rand() * 6.1037021e-8f + 0.001f;
    for (int i = 0; i < (int)(WATERTRAIL_PARTICLE_COUNT); ++i)
        m_particles[i].heightOffset = particleHeight;
    return 1;
}

long WATER_TRAIL::ProcessMessage(LPBYTE pData)
{
    if (!pData)
    {
        return 0;
    }

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    switch (head.type)
    {
        case MSG_ENGINE_SET_PARAMETER:
        {
            if (!enabled || head.id - sizeof(MESSAGE_HEAD) != sizeof(TRAIL_ADJUST_MESSAGE) - sizeof(MESSAGE_HEAD))
                break;
            TRAIL_ADJUST_MESSAGE *msg = (TRAIL_ADJUST_MESSAGE *)pData;
            if (msg->selector == 0)
            {
                configuredTrailOffset = msg->value;
                m_core.SetTrailOffset(msg->value);
                return 0;
            }
            configuredBaseSize = msg->value;
            m_core.SetBaseSize(msg->value);
            break;
        }
        case MSG_ENGINE_SET_DATA:
        {
            if (enabled || head.id - sizeof(MESSAGE_HEAD) != sizeof(TRAIL_CONFIGURE_MESSAGE) - sizeof(MESSAGE_HEAD))
                break;
            TRAIL_CONFIGURE_MESSAGE *msg = (TRAIL_CONFIGURE_MESSAGE *)pData;
            enabled = 1;
            localAx = 0.0f;
            localAy = msg->pointAY;
            localAz = msg->pointAZ;
            localBx = 0.0f;
            localBy = msg->pointBY;
            localBz = msg->pointBZ;
            if (msg->trailOffset > 0.0f && msg->baseSize > 0.0f && msg->trailOffset < 1.5f && msg->baseSize < 100.0f)
            {
                m_core.SetTrailOffset(msg->trailOffset);
                m_core.SetBaseSize(msg->baseSize);
                configuredTrailOffset = msg->trailOffset;
                configuredBaseSize = msg->baseSize;
            }
            break;
        }
        case MSG_WATER_TRAIL_RESET:
            ResetTrail();
            break;
    }
    return 0;
}

long WATER_TRAIL::Realize(dword delta, long viewIndex)
{
    if (!m_api || !m_renderService)
    {
        return 0;
    }
    if (!shipEntity || !emitterEntity)
    {
        return 0;
    }
    if (emitterEntity->m_flags & 0x1000)
        return 0;

    dword viewId = m_api->GetCameraSlotByIndex(viewIndex);
    ENGINE_CAMERA_RECORD *view = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(viewId);
    if (!view)
    {
        return 0;
    }

    float dz = view->m_vecA.z - m_pos.z;
    float dx = view->m_vecA.x - m_pos.x;
    float distanceFactor = (dx * dx + dz * dz) * view->m_width / view->m_tan;
    if (!(distanceFactor < 80000.0f))
        return 0;

    CVECTOR color;
    color.x = 255.0f;
    color.y = 255.0f;
    color.z = 255.0f;
    if (m_coordinator)
    {
        m_coordinator->GetFloat(3);
        m_coordinator->GetInt(0);
        m_coordinator->GetVec3(2, &color);
        float colorScale = m_coordinator->GetFloat(2) * 255.0f;
        color.x = colorScale * color.x;
        color.y = colorScale * color.y;
        color.z = colorScale * color.z;
        color.x += 10.0f;
        color.y += 10.0f;
        color.z += 10.0f;
        if (color.x > 255.0f)
            color.x = 255.0f;
        if (color.y > 255.0f)
            color.y = 255.0f;
        if (color.z > 255.0f)
            color.z = 255.0f;
    }

    float fade = distanceFactor * 0.0000125f;
    float alpha = 1.0f - fade;
    m_renderService->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_NONE);
    m_renderService->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
    m_renderService->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_renderService->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);
    float scale = shipEntity->m_state.m_speed.z * 10.0f;
    if (scale > 1.0f)
        scale = 1.0f;
    m_particles[0].Render(m_renderService, alpha, color.v);
    if (enabled)
        m_core.Render(m_renderService, scale * alpha, color.v);
    m_renderService->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    m_renderService->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_CCW);
    return 0;
}

long WATER_TRAIL::Execute(dword delta)
{
    if (!m_api)
    {
        return 0;
    }

    if (!shipEntity || !emitterEntity)
    {
        if (m_refId != -1)
        {
            emitterEntity = (TRAIL_WORLD_ENTITY *)m_api->GetEntity(m_refId);
            shipEntity = (TRAIL_WORLD_ENTITY *)m_api->GetEntity(m_api->FindRoot(m_refId));
        }
        if (!shipEntity || !emitterEntity)
        {
            return 0;
        }

        spawnDistanceFactor = shipEntity->m_boundsB.z * 0.4f;
        anchorX = shipEntity->m_pos.x;
        anchorZ = shipEntity->m_pos.z;
        spawnElapsed = 0;
        sternOffset = shipEntity->m_boundsB.z * 0.2f + shipEntity->m_boundsA.z;
        float width = (shipEntity->m_boundsB.y * 0.1f + shipEntity->m_boundsB.x) * 2.0f;
        m_particles[0].widthScale = width;
        if (m_particles[0].widthScale > 1.1f)
            m_particles[0].widthScale = 1.1f;
        float lengthScale = shipEntity->m_boundsB.z * 0.8f;
        m_particles[0].timeScale = lengthScale;
        if (m_particles[0].timeScale > 1.0f)
            m_particles[0].timeScale = 1.0f;
        m_particles[0].timeScale = (float)pow((double)m_particles[0].timeScale, 0.3f);
        float pointSize = emitterEntity->m_boundsB.x;
        m_core.pointSize = pointSize;
        ResetTrail();
    }
    else
    {
        UpdateTrail(delta);
    }
    return 0;
}

void WATER_TRAIL::ResetTrail()
{
    if (!shipEntity)
    {
        return;
    }

    float backDistance = 30000.0f;
    TRAIL_WORLD_ENTITY *ship = shipEntity;
    float shipX = ship->m_pos.x;
    float shipZ = ship->m_pos.z;
    float sinHeading = (float)sin(ship->m_dir.y);
    float cosHeading = (float)cos(ship->m_dir.y);
    float initialOffset = ship->m_state.m_speed.z * backDistance;
    anchorX = shipX - initialOffset * sinHeading * 0.001f;
    anchorZ = shipZ - initialOffset * cosHeading * 0.001f;
    int remainingSteps = 301;
    do
    {
        shipEntity->m_pos.x = shipX - (backDistance * shipEntity->m_state.m_speed.z) * sinHeading * 0.001f;
        shipEntity->m_pos.z = shipZ - (backDistance * shipEntity->m_state.m_speed.z) * cosHeading * 0.001f;
        UpdateTrail(100);
        backDistance -= 100.0f;
        --remainingSteps;
    } while (remainingSteps);
    ship = shipEntity;
    ship->m_pos.x = shipX;
    ship->m_pos.z = shipZ;
}

void WATER_TRAIL::UpdateTrail(dword delta)
{
    if (!shipEntity || !emitterEntity)
    {
        return;
    }

    TRAIL_PARTICLE *head = &m_particles[0];
    m_pos.y = 0.0f;
    byte systemActive = 1;
    head->life = 1000000.0f;
    head->age = 0;
    head->radius = 0.0f;
    float sinHeading = (float)sin(shipEntity->m_dir.y);
    float cosHeading = (float)cos(shipEntity->m_dir.y);
    float newX = sinHeading * sternOffset + shipEntity->m_pos.x;
    float newZ = cosHeading * sternOffset + shipEntity->m_pos.z;
    m_pos.x = newX;
    m_pos.z = newZ;
    head->x = newX;
    head->z = newZ;
    head->dirSin = sinHeading;
    head->dirCos = cosHeading;
    float dz = newZ - anchorZ;
    float dx = newX - anchorX;
    float distSqMinus = dx * dx + dz * dz - 0.01f;

    spawnElapsed += delta;
    dword elapsed = spawnElapsed;
    if (emitterEntity && emitterEntity->m_owner && emitterEntity->m_owner->m_ship.m_hullCur == 0)
    {
        systemActive = 0;
    }
    else
    {
        bool spawn = false;
        if ((int)elapsed > (int)spawnInterval && distSqMinus > 0.01f)
        {
            spawn = true;
        }
        else
        {
            float distanceThreshold = spawnDistanceFactor * shipEntity->m_state.m_speed.z * 5.0f;
            if (distSqMinus > distanceThreshold * distanceThreshold)
                spawn = true;
        }
        if (spawn)
        {
            float speedFactor = shipEntity->m_state.m_speed.z * 4.0f;
            if (speedFactor < 0.0f)
                speedFactor = 0.0f;
            else if (speedFactor > 1.0f)
                speedFactor = 1.0f;
            head = &m_particles[0];
            float spawnThreshold = (float)pow((double)speedFactor, 0.2f) * head->timeScale * 20000.0f + 100.0f;
            dword spawnThresholdMs = TruncToDword(spawnThreshold);
            spawnInterval = spawnThresholdMs;
            float fadeRange = spawnThreshold * 1.2f;
            float maxFadeInterval = fadeRange;
            if (fadeRange > 1000.0f)
                maxFadeInterval = 1000.0f;
            TRAIL_PARTICLE *chosen = 0;
            for (int i = 1; i < (int)(WATERTRAIL_PARTICLE_COUNT); ++i)
            {
                TRAIL_PARTICLE *previous = m_particles[i].prev;
                if (!m_particles[i].prev
                    || ((float)m_particles[i].age >= m_particles[i].life && (float)previous->age >= previous->life))
                {
                    chosen = &m_particles[i];
                    break;
                }
            }
            if (!chosen)
            {
                chosen = head->next;
                while (chosen->next)
                    chosen = chosen->next;
                if (chosen)
                {
                    for (TRAIL_PARTICLE *particle = chosen; particle; particle = particle->next)
                    {
                        if (chosen->prev)
                            chosen->prev->next = 0;
                        particle->prev = 0;
                    }
                }
            }
            float particleLife = (float)pow((double)speedFactor, 0.005f) * head->timeScale * 15000.0f;
            chosen->life = particleLife;
            if (particleLife > 0.0f)
            {
                TRAIL_PARTICLE *oldHead = head->next;
                if (oldHead)
                    oldHead->prev = chosen;
                chosen->dirSin = head->dirSin;
                chosen->x = head->x;
                chosen->z = head->z;
                chosen->dirCos = head->dirCos;
                chosen->next = oldHead;
                chosen->prev = head;
                head->next = chosen;
                chosen->age = 0;
                chosen->fadeIn = 0.0f;
                chosen->radius = (speedFactor * 0.6f + 0.4f) * head->widthScale * 0.8f;
                chosen->fadeRate = 1.0f / (maxFadeInterval * head->timeScale);
            }
            anchorX = newX;
            anchorZ = newZ;
            spawnElapsed = 0;
        }
    }

    head->Update((int)delta);
    if (!enabled)
        return;

    float worldA[3];
    float worldB[3];
    TRAIL_WORLD_ENTITY *matrixEntity = emitterEntity;
    float A0q = matrixEntity->m_matrix.m[8] * localAz;
    A0q += matrixEntity->m_matrix.m[4] * localAy;
    A0q += matrixEntity->m_matrix.m[0] * localAx;
    A0q += matrixEntity->m_matrix.m[12];
    worldA[0] = A0q;
    float A1q = matrixEntity->m_matrix.m[1] * localAx;
    A1q += matrixEntity->m_matrix.m[9] * localAz;
    A1q += matrixEntity->m_matrix.m[5] * localAy;
    worldA[1] = A1q + matrixEntity->m_matrix.m[13];
    float A2q = matrixEntity->m_matrix.m[6] * localAy;
    A2q += matrixEntity->m_matrix.m[2] * localAx;
    A2q += matrixEntity->m_matrix.m[10] * localAz;
    A2q += matrixEntity->m_matrix.m[14];
    worldA[2] = A2q;
    float B0p = matrixEntity->m_matrix.m[4] * localBy;
    float B0q = matrixEntity->m_matrix.m[8] * localBz;
    worldB[0] = B0p + B0q + matrixEntity->m_matrix.m[0] * localBx + matrixEntity->m_matrix.m[12];
    worldB[1] = matrixEntity->m_matrix.m[9] * localBz + matrixEntity->m_matrix.m[5] * localBy
                + matrixEntity->m_matrix.m[1] * localBx + matrixEntity->m_matrix.m[13];
    float B2q = matrixEntity->m_matrix.m[2] * localBx;
    B2q += matrixEntity->m_matrix.m[10] * localBz;
    B2q += matrixEntity->m_matrix.m[6] * localBy;
    B2q += matrixEntity->m_matrix.m[14];
    worldB[2] = B2q;
    float power;
    if (systemActive)
        power = shipEntity->m_state.m_speed.z;
    else
        power = 0.0f;
    m_core.Update(delta, worldA, worldB, sinHeading, cosHeading, power);
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new WATER_TRAIL;
}
