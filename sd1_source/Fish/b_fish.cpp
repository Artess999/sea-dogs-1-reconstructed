#include <windows.h>
#include "engine_views.h"
#include <stdlib.h>
#include <math.h>
#include "FISH.h"
#include "coordinator.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new FISH;
}

FISH::FISH()
{
    m_spawnTimer = 20;
    m_schoolActive = 0;
    m_unitCount = 0;
    m_flags = 0;
    srand(GetTickCount() ^ (unsigned int)this);
    m_handle = -1;
    m_sea = 0;
}

FISH::~FISH()
{
    if (m_handle != -1)
        m_api->ReleaseGeometryRecord(m_handle);
}

BOOL FISH::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_renderer = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_renderer)
        return 0;

    m_flags |= 1;
    m_handle = (long)m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, "shark.cff");
    return m_handle >= 0;
}

bool FISH::Spawn()
{
    float randomValue = (float)rand() * (1.0f / 32767.0f);
    m_groupCount = (int)(randomValue * randomValue * 16.0f);
    if ((int)m_groupCount < 1)
        m_groupCount = 1;

    ENGINE_CAMERA_RECORD *view = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(0);
    if (!view)
        return false;

    for (int i = 0; i < (int)m_groupCount; ++i)
    {
        m_groups[i].Add(&m_units[m_unitCount]);
        m_unitCount++;
        m_groups[i].Init(view->m_vecA.x, view->m_vecA.z);
    }
    return true;
}

long FISH::Execute(dword delta)
{
    if (m_spawnTimer != 0)
    {
        m_spawnTimer--;
        if (m_spawnTimer == 0)
        {
            if ((rand() & 7) == 0 && (long)m_api->FindEntityByName("island", 0) < 0)
            {
                COORDINATOR *coord = (COORDINATOR *)m_api->GetEntity(m_api->FindEntityByName("coordinator", 0));
                if (coord)
                {
                    if (coord->GetFloat(7) <= 0.00006f && coord->GetFloat(8) <= 800.0f)
                    {
                        m_sea = (SEA *)m_api->GetEntity(m_api->FindEntityByName("sea", 0));
                        if (m_sea)
                        {
                            m_schoolActive = Spawn();
                        }
                    }
                }
            }
            if (!m_schoolActive)
            {
                m_spawnTimer = 20;
            }
        }
        return 0;
    }

    if (!m_schoolActive)
        return 0;

    float dt = (float)delta * 0.001f;
    ENGINE_CAMERA_RECORD *view = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(0);
    if (view)
    {
        int i, j;
        for (i = 0; i < (int)m_groupCount; ++i)
            m_groups[i].Clear();
        for (i = 0; i < (int)m_groupCount; ++i)
        {
            for (j = 0; j < (int)m_groupCount; ++j)
                m_groups[i].AddForce(&m_groups[j]);
        }
        for (i = 0; i < (int)m_groupCount; ++i)
            m_groups[i].Update(view->m_vecA.x, view->m_vecA.z, dt);
    }

    int k;
    for (k = 0; k < (int)m_unitCount; ++k)
        m_units[k].Update(dt);

    return 0;
}

long FISH::Realize(dword, long)
{

    if (!m_schoolActive || m_handle == -1)
        return 0;

    float matrix[16];
    for (int i = 0; i < (int)m_unitCount; ++i)
    {
        if (!m_units[i].m_visible)
        {
            continue;
        }
        m_units[i].MakeMatrix(matrix);
        matrix[13] += m_sea->WaveHeight(matrix[12], matrix[14]);
        m_renderer->ApplyTransform((dword)matrix);
        m_renderer->AnimateInstance(m_handle);
    }
    return 0;
}
