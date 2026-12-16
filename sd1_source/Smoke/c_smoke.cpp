#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "smoke.h"

CSmoke::CSmoke()
{
    m_texture = -1;
    m_active = 1;
    m_spawnAccum = 0;
    m_fade = 0.0f;
    m_size = 0.3f;
    m_elapsed = 0.0f;
    for (int i = 0; i < 32; ++i)
        m_particles[i].life = 1.0f;
    m_active = 0;
}

CSmoke::~CSmoke()
{
}

void CSmoke::Init(float x, float y, float z, int duration, float * matrix,
                  long flags, dword countdown, float a, float b)
{
    float dx = x - matrix[12];
    float dy = y - matrix[13];
    float dz = z - matrix[14];

    m_active = 1;
    m_size = 0.3f;
    m_parity = (byte)(flags & 1);
    m_countdown = countdown;

    float lx = dy * matrix[1];
    lx += dz * matrix[2];
    lx += dx * matrix[0];
    m_localX = lx;

    float ly = dx * matrix[4];
    ly += dy * matrix[5];
    ly += dz * matrix[6];
    m_localY = ly;

    float lz = dx * matrix[8];
    lz += dy * matrix[9];
    lz += dz * matrix[10];
    m_localZ = lz;

    m_spawnAccum = 0;
    m_fade = 0.0f;
    m_elapsed = 0.0f;
    m_duration = (float)duration;
    m_invDuration = 1.0f / m_duration;

    for (int i = 0; i < 32; ++i)
        m_particles[i].life = 1.0f;

    if (flags & 0x100)
        m_fire.Init(a, b, m_duration * 0.3f, (flags >> 9) & 0x7F);
    else
        m_fire.Reset();
}

void CSmoke::Transform(float * matrix)
{
    m_worldX = m_localX * matrix[0] + m_localY * matrix[4] +
               m_localZ * matrix[8] + matrix[12];
    m_worldY = m_localX * matrix[1] + m_localY * matrix[5] +
               m_localZ * matrix[9] + matrix[13];
    m_worldZ = m_localX * matrix[2] + m_localY * matrix[6] +
               m_localZ * matrix[10] + matrix[14];
}

void CSmoke::Update(dword delta, float angle, float radius)
{
    m_fire.Update(m_worldX, m_worldY, m_worldZ, (int)delta);

    m_spawnAccum += delta;
    m_elapsed += (float)delta * 0.001f;
    if (m_elapsed > m_duration)
    {
        m_active = 0;
        return;
    }

    for (int i = 0; i < 32; ++i)
    {
        if (m_particles[i].life < 1.0f)
        {
            m_particles[i].life +=
                (float)delta * m_particles[i].lifeSpeed;
            if (m_particles[i].life > 1.0f)
                m_particles[i].life = 1.0f;

            float t2 = m_particles[i].life * m_particles[i].life;
            float one = 1.0f - m_particles[i].life;
            float mix = one * m_particles[i].life;
            float one2 = one * one;

            m_particles[i].x = one2 * m_worldX +
                               t2 * m_particles[i].targetX +
                               mix * m_particles[i].ctrlX;
            m_particles[i].y = one2 * m_worldY +
                               t2 * m_particles[i].targetY +
                               mix * m_particles[i].ctrlY;
            m_particles[i].z = one2 * m_worldZ +
                               t2 * m_particles[i].targetZ +
                               mix * m_particles[i].ctrlZ;

            m_particles[i].frame = mix * m_particles[i].alphaCtrl +
                                   one2 * m_particles[i].alphaStart + t2;
            if (m_particles[i].frame > 1.0f)
                m_particles[i].frame = 1.0f;
            if (m_particles[i].frame < 0.0f)
                m_particles[i].frame = 0.0f;

            m_particles[i].size +=
                (float)delta * m_particles[i].sizeSpeed;
        }
    }

    if (m_worldY > -0.01f)
    {
        unsigned int i = 0;
        while (m_spawnAccum > 500 && i < 32)
        {
            if (m_particles[i].life >= 1.0f)
            {
                float cosR = (float)cos(angle) * radius;
                float sinR = (float)sin(angle) * radius;
                SpawnParticle(i, sinR, cosR);
                m_spawnAccum -= 500;
            }
            ++i;
        }
    }

    float t = m_invDuration * m_elapsed;
    m_fade = t;
    float size = t * 1.5f + 0.3f;
    m_size = size;
    if (size > 0.8f)
        m_size = 0.8f;

    float other = (1.0f - t) * 0.5f;
    if (other > 0.8f)
        m_size = other;
}

void CSmoke::Draw(SMOKE_SERVICE * service)
{
    if (m_texture == -1)
        m_texture = (long)service->v06("smoke_n.tf");

    service->v27(0x0F, 0);
    service->v27(0x1B, 1);
    service->v27(0x15, 2);
    service->v27(0x07, 1);
    service->v27(0x0E, 0);
    service->v27(0x03, 3);

    int last = -1;
    for (int i = 0; i < 32; ++i)
    {
        if (m_particles[i].life < 1.0f)
        {
            if (m_particles[i].flag != 0)
            {
                if (last != 1)
                {
                    last = 1;
                    service->v27(0x13, 1);
                    service->v27(0x14, 4);
                }
            }
            else
            {
                if (last != 2)
                {
                    last = 2;
                    service->v27(0x13, 0x0A);
                    service->v27(0x14, 2);
                }
            }
            service->v11(m_particles[i].x, m_particles[i].y,
                         m_particles[i].z, m_particles[i].size,
                         (dword)m_texture, 1.0f, 4, 4,
                         (dword)(int)(m_particles[i].frame * 15.0f));
        }
    }

    service->v27(0x03, 1);
    service->v27(0x13, 0x0A);
    service->v27(0x14, 2);
    m_fire.Draw(service);
    service->v27(0x1B, 0);
    service->v27(0x0E, 1);

    if (m_countdown != 0)
        --m_countdown;
}

byte CSmoke::SpawnParticle(int index, float sinR, float cosR)
{
    float r = (float)rand() / 32768.0f;
    float yoff = (r * 0.2f + 0.9f) * 0.5f;

    m_particles[index].x = m_worldX;
    m_particles[index].y = m_worldY;
    m_particles[index].z = m_worldZ;

    m_particles[index].targetX =
        ((float)rand() / 32768.0f - 0.5f) * 0.1f + m_worldX + cosR;
    m_particles[index].targetY = yoff + m_worldY;
    m_particles[index].targetZ =
        ((float)rand() / 32768.0f - 0.5f) * 0.1f + m_worldZ + sinR;

    float midX = ((float)rand() / 32768.0f - 0.5f) * 0.1f +
                 cosR * 0.5f + m_worldX;
    float midY = yoff * 0.5f + m_worldY;
    float midZ = ((float)rand() / 32768.0f - 0.5f) * 0.1f +
                 sinR * 0.5f + m_worldZ;

    m_particles[index].ctrlX =
        (midX - (m_worldX + m_particles[index].targetX) * 0.25f) * 4.0f;
    m_particles[index].ctrlY =
        (midY - (m_worldY + m_particles[index].targetY) * 0.25f) * 4.0f;
    m_particles[index].ctrlZ =
        (midZ - (m_worldZ + m_particles[index].targetZ) * 0.25f) * 4.0f;

    m_particles[index].frame = m_fade;
    m_particles[index].alphaStart = m_fade;
    m_particles[index].alphaCtrl =
        (m_size - (m_fade + 1.0f) * 0.25f) * 4.0f;
    r = (float)rand() / 32768.0f;
    m_particles[index].size = (r * 0.3f + 0.85f) * 0.1f;
    r = (float)rand() / 32768.0f;
    m_particles[index].sizeSpeed = (r * 0.1f + 0.95f) * 0.00002f;
    m_particles[index].life = 0.0f;
    r = (float)rand() / 32768.0f;
    m_particles[index].lifeSpeed = (r * 0.1f + 0.95f) * 0.0001f;
    m_particles[index].flag =
        (byte)((m_countdown != 0) ^ m_parity);
    return m_particles[index].flag;
}
