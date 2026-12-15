#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "EXPLOSION_X.h"

dword EXPLOSION_X_SPARK::Init(VAPI * api, long a1, long tex,
                              EXPLOSION_X_VEC3 * origin, dword handle)
{
    m_40 = handle;
    m_api = api;
    if (!api)
        return 0;

    m_service = (SERVICE *)api->v59(api->v50(2));
    if (!m_service)
        return 0;

    m_48 = (dword)a1;
    m_vz = 0.0f;
    m_vy = 0.0f;
    m_vx = 0.0f;
    m_44 = (dword)tex;
    if (tex == -1)
        return 0;

    x = (float)(rand() - 0x4000) * 0.0000030518511f + origin->x;
    y = (float)(rand() - 0x4000) * 0.0000030518511f + origin->y;
    z = (float)(rand() - 0x4000) * 0.0000030518511f + origin->z;

    m_58 = (float)rand() * -0.000061037019f;
    m_5C = (float)rand() * 0.00019174779299646616f;
    m_60 = (float)rand() * 0.000030518509f;

    float radius = (float)rand() * 0.000030518509f;
    float cb = (float)cos(m_5C);
    float sb = (float)sin(m_5C);
    float ca = (float)cos(m_58);
    float sa = (float)sin(m_58);

    rand();
    m_vx = ca * sb * radius;
    rand();
    m_vy = -sa * radius;
    rand();
    m_vz = ca * cb * radius;

    if (rand() & 1)
        g_manager.Add(m_api, &x);

    m_38 = -1;
    m_3C = (float)rand() * 0.00024414808f;
    m_active = 1;
    return 1;
}

void EXPLOSION_X_SPARK::Update(float dt)
{
    if (!m_active)
        return;

    m_3C -= dt;
    if (y < 0.0f || m_3C <= 0.0f)
    {
        m_active = 0;
        if (m_3C <= 0.0f)
            g_manager.RemoveByParent(&x);
        (EXPLOSION_X_EVENT_OF(m_api, 0xB8))(m_api, 0x0E, m_40, 0,
            (char *)"ff", (double)x, (double)z);
        return;
    }

    if (dt > 0.05f)
    {
        do
        {
            m_vy -= 0.025f;
            x += m_vx * 0.05f;
            y += m_vy * 0.05f;
            z += m_vz * 0.05f;
            dt -= 0.05f;
        } while (dt > 0.05f);
    }

    if (dt > 0.0f)
    {
        m_vy -= dt * 0.5f;
        x += dt * m_vx;
        y += dt * m_vy;
        z += dt * m_vz;
    }
}

void EXPLOSION_X_SPARK::Draw()
{
    if (!m_active)
        return;
    m_service->v36(&x, (dword *)&m_58);
    m_service->v14(m_44);
}
