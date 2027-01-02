#include <windows.h>
#include <stdlib.h>
#include "BLOOD_ITEM.h"

static long s_texture = INVALID_TEXTURE;

BLOOD_ITEM::BLOOD_ITEM()
{
    m_free = 1;
}

BLOOD_ITEM::~BLOOD_ITEM()
{
}

void BLOOD_ITEM::Spawn(float *matrix, float *scale, GeometryGroup *group)
{
    float *matrixPtr = matrix;
    float *scalePtr = scale;
    float position[BLOOD_TRAIL_AXIS_COUNT] = {
        matrixPtr[4] * scalePtr[1] + scalePtr[2] * matrixPtr[8] + matrixPtr[0] * scalePtr[0] + matrixPtr[12],
        matrixPtr[1] * scalePtr[0] + matrixPtr[5] * scalePtr[1] + scalePtr[2] * matrixPtr[9] + matrixPtr[13],
        matrixPtr[2] * scalePtr[0] + matrixPtr[6] * scalePtr[1] + scalePtr[2] * matrixPtr[10] + matrixPtr[14],
    };

    for (int vertexIndex = 0; vertexIndex < (int)(BLOOD_TRAIL_VERTEX_COUNT); ++vertexIndex)
    {
        m_vertex[vertexIndex].unk_00 = 0;
        float *vertexPos = &m_vertex[vertexIndex].x;
        for (int axis = 0; axis < BLOOD_TRAIL_AXIS_COUNT; ++axis)
            vertexPos[axis] = position[axis];
        m_vertex[vertexIndex].m_size = 0.005f;
        m_vertex[vertexIndex].m_rotation = 0;
        m_vertex[vertexIndex].color = 0xFFFFFF;
        m_vertex[vertexIndex].m_frameIndex = 0;

        float randomScale = (float)rand() * (1.5f / 32767.0f) + 0.5f;

        float horizontalVelocity = ((float)rand() * (1.4f / 32767.0f) + 0.3f) * randomScale;
        m_vel[vertexIndex][0] = horizontalVelocity * matrixPtr[8];
        m_vel[vertexIndex][1] = ((float)rand() * (0.6f / 32767.0f) + 0.7f) * matrixPtr[9] * randomScale;
        m_vel[vertexIndex][2] = ((float)rand() * (1.4f / 32767.0f) + 0.3f) * matrixPtr[10] * randomScale;
    }

    m_free = 0;
}

void BLOOD_ITEM::Update(SERVICE *service, dword delta)
{
    if (!m_free)
    {
        if (s_texture == INVALID_TEXTURE)
            s_texture = service->LoadTextureResource((dword) "blood.tf");

        float gravity = (float)delta * 0.009800001f;
        float step = (float)delta * 0.001f;
        byte allBelowGround = 1;

        for (int vertexIndex = 0; vertexIndex < (int)(BLOOD_TRAIL_VERTEX_COUNT); ++vertexIndex)
        {
            float *velocity = m_vel[vertexIndex];
            float dx = step * m_vel[vertexIndex][0];
            velocity[1] -= gravity;
            float dy = step * m_vel[vertexIndex][1];
            float dz = step * m_vel[vertexIndex][2];

            float *position = &m_vertex[vertexIndex].x;
            position[0] += dx;
            position[1] += dy;
            position[2] += dz;

            if (m_vertex[vertexIndex].y >= 0.0f)
            {
                allBelowGround = 0;
            }

            long shade = (long)(m_vertex[vertexIndex].y * 364.28571f);

            if (shade > 255)
                shade = 255;
            else if (shade < 0)
                shade = 0;

            m_vertex[vertexIndex].color = (dword)((shade << 16) | (shade << 8) | shade);
        }

        if (allBelowGround)
        {
            m_free = 1;
        }

        service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);
        service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
        service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
        service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
        service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
        service->DrawSpriteQuads(0, (dword)s_texture, 1, 1, (dword)(BLOOD_TRAIL_VERTEX_COUNT), (dword)&m_vertex[0]);
        service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
        service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    }
}
