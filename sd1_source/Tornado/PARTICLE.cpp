#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "TORNADO.h"

TORNADO_PARTICLES::TORNADO_PARTICLES()
{
    for (int i = 0; i < (int)(sizeof(m_states) / sizeof(m_states[0])); i++)
        m_states[i].age = 3.0f;
    m_spawnTimer = 16.0f;
}

TORNADO_PARTICLES::~TORNADO_PARTICLES()
{
}

void TORNADO_PARTICLES::Update(float delta, float x, float z)
{
    m_spawnTimer += delta * 3.0f;
    m_vertexCount = 0;

    for (int i = 0; i < (int)(sizeof(m_states) / sizeof(m_states[0])); i++)
    {
        TORNADO_PARTICLE_STATE *state = &m_states[i];

        if (state->age < 3.0f)
        {
            state->radius += delta * state->radialVelocity;
            state->angle += delta * state->angularVelocity;
            state->height += delta * state->verticalVelocity;
            state->age += delta;
        }
        else if (m_spawnTimer >= 1.0f)
        {
            state->age = (float)rand() * 0.000045777764f;
            state->radius = (float)rand() * 0.000027466658f + 0.5f;
            state->radialVelocity = ((float)rand() * 0.000015259255f + 0.5f) * 0.8f;
            state->angle = (float)rand() * 0.00019175345f;
            state->angularVelocity = ((float)rand() * 0.000015259255f + 0.5f) * 1.5f;
            state->height = (float)rand() * 0.0000030518511f;
            float verticalFactor = (float)rand() * 0.000024414809f + 0.2f;
            state->verticalVelocity = verticalFactor * verticalFactor + verticalFactor * verticalFactor;
        }

        if (state->age < 3.0f)
        {
            float ageFraction = state->age * 0.33333334f;
            m_vertices[m_vertexCount].unk_00 = 0;
            m_vertices[m_vertexCount].x = (float)sin(state->angle) * state->radius + x;
            m_vertices[m_vertexCount].y = state->height;
            m_vertices[m_vertexCount].z = (float)cos(state->angle) * state->radius + z;
            m_vertices[m_vertexCount].unk_14 = 0;
            m_vertices[m_vertexCount].size = (float)sqrt(ageFraction) + (float)sqrt(ageFraction);
            m_vertices[m_vertexCount].frame = (int)(ageFraction * 15.0f);
            m_vertices[m_vertexCount].color = 0xFFFFFF;
            m_vertexCount++;
        }
    }
}
