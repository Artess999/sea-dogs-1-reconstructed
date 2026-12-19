#include <windows.h>
#include "vec3.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "FOUNTAIN.h"

// FOUNTAIN.dll: entity implementation (one translation unit).

static FOUNTAIN_MESH g_mesh;

__declspec(dllexport) Entity * CreateEntity()
{
    return new FOUNTAIN;
}

dword FOUNTAIN::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_renderer = (SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_renderer)
        return 0;

    m_service3 = (SERVICE *)m_api->v59(m_api->v50(), 3);
    if (!m_service3)
        return 0;

    m_sea = (FOUNTAIN_SEA *)m_api->v40(m_api->v42((char *)"sea", 0));
    if (!m_sea)
        return 0;

    m_coord = (FOUNTAIN_COORD *)m_api->v40(
        m_api->v42((char *)"coordinator", 0));

    m_0C = 1;
    memset(m_matrix, 0, sizeof(m_matrix));
    m_matrix[15] = 1.0f;
    m_matrix[10] = 1.0f;
    m_matrix[5] = 1.0f;
    m_matrix[0] = 1.0f;

    g_mesh.LoadTextures(m_renderer);
    return 1;
}

dword FOUNTAIN::ProcessMessage(MESSAGE * message)
{
    FOUNTAIN_MESSAGE_CURSOR cursor = { &message->reserved };

    if (message->head.type == 0x0E)
    {
        VEC3_UNION vec;
        vec.x = *(float *)&cursor.words[0];
        vec.y = 0.0f;
        vec.z = *(float *)&cursor.words[1];

        m_service3->v01((char *)"fountain", vec.f, 0);
        Spawn(vec.x, vec.z);
    }
    return 0;
}

void FOUNTAIN::Spawn(float x, float y)
{
    int index;

    for (index = 0; index < m_count; index++)
    {
        if (!m_particles[index].active)
        {
            m_particles[index].Setup(x, y, g_mesh.RandType(), m_coord);
            return;
        }
    }

    m_count += 16;
    m_particles = (FOUNTAIN_PARTICLE *)realloc(m_particles,
        sizeof(FOUNTAIN_PARTICLE) * m_count);
    memset(&m_particles[index], 0, 16 * sizeof(FOUNTAIN_PARTICLE));
    m_particles[index].Setup(x, y, g_mesh.RandType(), m_coord);
}

dword FOUNTAIN::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword FOUNTAIN::f4(dword delta, dword viewIndex)
{
    m_renderer->v27(0x16, 1);
    m_renderer->v27(0x2D, 4);
    m_renderer->v27(0x07, 1);
    m_renderer->v27(0x0E, 0);
    m_renderer->v27(0x0F, 0);
    m_renderer->v27(0x1B, 1);
    m_renderer->v27(0x13, 2);
    m_renderer->v27(0x14, 2);
    m_renderer->v35(m_matrix);

    // The engine view descriptor: camera position at +0x18, look at +0x24.
    struct FOUNTAIN_VIEW
    {
        char pad0[0x18];
        float pos[3];
        float dir[3];
    };

    FOUNTAIN_VIEW * view = (FOUNTAIN_VIEW *)m_api->v75(m_api->v73(viewIndex));
    float dt = (float)delta * 0.001f;

    for (int i = 0; i < m_count; i++)
    {
        if (m_particles[i].active)
        {
            m_particles[i].Update(dt, view->pos[0], view->pos[2]);
            g_mesh.Render(&m_particles[i], m_sea);
            g_mesh.Submit(m_renderer);
        }
    }

    m_renderer->v27(0x1B, 0);
    m_renderer->v27(0x0E, 1);
    m_renderer->v27(0x2D, 1);
    m_renderer->v27(0x16, 3);
    return 0;
}
