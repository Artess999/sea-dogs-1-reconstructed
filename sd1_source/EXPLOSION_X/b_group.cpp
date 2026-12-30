#include <windows.h>
#include "cvector.h"
#include <stdlib.h>
#include <math.h>
#include "EXPLOSION_X.h"

EXPLOSION_X_GROUP::EXPLOSION_X_GROUP()
{
    m_active = 0;
}

void EXPLOSION_X_GROUP::Activate(VAPI *api, EXPLOSION_X_REGISTRY *registry, CVECTOR *origin)
{
    m_active = 1;
    dword effectHandle = api->FindEntityByName((char *)"fountain", (char *)0);
    for (int i = 0; i < (int)(sizeof(m_particles) / sizeof(m_particles[0])); ++i)
    {
        long texture = registry->m_textures[rand() % 5];
        m_particles[i].Init(api, -1, texture, origin, effectHandle);
    }
}

void EXPLOSION_X_GROUP::Update(float dt)
{
    if (!m_active)
        return;
    m_active = 0;
    for (int i = 0; i < (int)(sizeof(m_particles) / sizeof(m_particles[0])); ++i)
    {
        m_particles[i].Update(dt);
        m_active |= m_particles[i].m_active;
    }
}

void EXPLOSION_X_GROUP::Draw()
{
    if (!m_active)
        return;
    for (int i = 0; i < (int)(sizeof(m_particles) / sizeof(m_particles[0])); ++i)
        m_particles[i].Draw();
}
