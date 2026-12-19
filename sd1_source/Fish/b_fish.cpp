#include <windows.h>
#include "engine_views.h"
#include <stdlib.h>
#include <math.h>
#include "FISH.h"

inline FISH::FISH()
{
    m_94 = 20;
    m_98 = 0;
    m_6A0 = 0;
    srand(GetTickCount() ^ (unsigned int)this);
    m_handle = -1;
    m_sea = 0;
}

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new FISH;
}

FISH::~FISH()
{
    if (m_handle != -1)
        m_api->v08(m_handle);
}

dword FISH::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_renderer = (SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_renderer)
        return 0;

    m_0C |= 1;
    m_handle = (long)m_api->v06(1, "shark.cff");
    return m_handle >= 0;
}

bool FISH::Spawn()
{
    float r = (float)rand() * (1.0f / 32767.0f);
    m_69C = (int)(r * r * 16.0f);
    if ((int)m_69C < 1)
        m_69C = 1;

    FISH_VIEW * view = (FISH_VIEW *)m_api->v75(0);
    if (!view)
        return false;

    for (int i = 0; i < (int)m_69C; ++i)
    {
        m_groups[i].Add(&m_units[m_6A0]);
        m_6A0++;
        m_groups[i].Init(view->x, view->z);
    }
    return true;
}

dword FISH::Realize(dword delta)
{
    if (m_94 != 0)
    {
        m_94--;
        if (m_94 == 0 && (rand() & 7) == 0 &&
            (long)m_api->v42("island", 0) < 0)
        {
            COORDINATOR_VIEW * coord = (COORDINATOR_VIEW *)m_api->v40(
                m_api->v42("coordinator", 0));
            if (coord)
            {
                if (coord->GetFloat(7) <= 0.00006f &&
                    coord->GetFloat(8) <= 800.0f)
                {
                    m_sea = (SEA_HEIGHT_API *)m_api->v40(m_api->v42("sea", 0));
                    if (m_sea)
                        m_98 = Spawn();
                }
            }
        }
        return 0;
    }

    if (!m_98)
        return 0;

    float dt = (float)delta * 0.001f;
    FISH_VIEW * view = (FISH_VIEW *)m_api->v75(0);
    if (view)
    {
        int i, j;
        for (i = 0; i < (int)m_69C; ++i)
            m_groups[i].Clear();
        for (i = 0; i < (int)m_69C; ++i)
        {
            for (j = 0; j < (int)m_69C; ++j)
                m_groups[i].AddForce(&m_groups[j]);
        }
        for (i = 0; i < (int)m_69C; ++i)
            m_groups[i].Update(view->x, view->z, dt);
    }

    int k;
    for (k = 0; k < (int)m_6A0; ++k)
        m_units[k].Update(dt);

    return 0;
}

dword FISH::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    if (!m_98 || m_handle == -1)
        return 0;

    float matrix[16];
    for (int i = 0; i < (int)m_6A0; ++i)
    {
        m_units[i].MakeMatrix(matrix);
        matrix[13] += m_sea->GetHeight(matrix[12], matrix[14]);
        m_renderer->v35(matrix);
        m_renderer->v14(m_handle);
    }
    return 0;
}
