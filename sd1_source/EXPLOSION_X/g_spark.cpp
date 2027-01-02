#include <windows.h>
#include "cvector.h"
#include <stdlib.h>
#include <math.h>
#include "EXPLOSION_X.h"

dword EXPLOSION_X_SPARK::Init(VAPI *api, long ownerId, long texture, CVECTOR *origin, dword effectHandle)
{
    m_active = 0;
    m_effectHandle = effectHandle;
    m_api = api;
    m_service = 0;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_ownerId = (dword)ownerId;
    m_vz = 0.0f;
    m_vy = 0.0f;
    m_vx = 0.0f;
    m_texture = texture;
    if (texture == -1)
        return 0;

    x = (float)(rand() - 0x4000) * 0.0000030518511f + origin->x;
    y = (float)(rand() - 0x4000) * 0.0000030518511f + origin->y;
    z = (float)(rand() - 0x4000) * 0.0000030518511f + origin->z;

    angleX = (float)rand() * -0.000061037019f;
    angleY = (float)rand() * 0.00019174779299646616f;
    angleZ = (float)rand() * 0.000030518509f;

    float radius = (float)rand() * 0.000030518509f;
    float cosAzimuth = (float)cos(angleY);
    float sinAzimuth = (float)sin(angleY);
    float cosElevation = (float)cos(angleX);
    float sinElevation = (float)sin(angleX);

    rand();
    m_vx = cosElevation * sinAzimuth * radius;
    rand();
    m_vy = (-sinElevation) * radius;
    rand();
    m_vz = cosElevation * cosAzimuth * radius;

    if (rand() & 1)
        g_manager.Add(m_api, &x);

    unk_38 = -1;
    m_lifetime = (float)rand() * 0.00024414808f;
    m_active = 1;
    return 1;
}

void EXPLOSION_X_SPARK::Update(float dt)
{
    if (!m_active)
        return;

    m_lifetime -= dt;
    if (y < 0.0f || m_lifetime <= 0.0f)
    {
        m_active = 0;
        if (m_lifetime <= 0.0f)
            g_manager.RemoveByParent(&x);
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, m_effectHandle, 0, (char *)"ff", (double)x,
                                      (double)z);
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
    m_service->UpdateCamera((const ENGINE_FLOAT3 *)&x, (const ENGINE_FLOAT3 *)out);
    m_service->AnimateInstance(m_texture);
}
