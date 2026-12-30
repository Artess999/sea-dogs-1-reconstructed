#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "smoke.h"

CSmoke::CSmoke()
{
    m_texture = INVALID_TEXTURE;
    m_active = 1;
    m_spawnAccum = 0;
    m_fade = 0.0f;
    m_size = 0.3f;
    m_elapsed = 0.0f;
    for (int particleIndex = 0; particleIndex < (int)(sizeof(m_particles) / sizeof(m_particles[0])); ++particleIndex)
        m_particles[particleIndex].life = 1.0f;
    m_active = 0;
}

CSmoke::~CSmoke()
{
}

void CSmoke::Init(float x, float y, float z, int duration, float *matrix, long flags, dword countdown,
                  float fireExtentX, float fireExtentZ)
{
    float offsetX = x - matrix[12];
    float offsetY = y - matrix[13];
    float offsetZ = z - matrix[14];

    float localX = offsetY * matrix[1];
    localX += offsetZ * matrix[2];
    m_active = 1;
    m_size = 0.3f;
    localX += offsetX * matrix[0];
    m_parity = (byte)(flags & 1);
    m_localX = localX;

    float localY = offsetX * matrix[4];
    localY += offsetY * matrix[5];
    localY += offsetZ * matrix[6];
    m_localY = localY;

    float localZ = offsetX * matrix[8];
    localZ += offsetY * matrix[9];
    localZ += offsetZ * matrix[10];
    m_spawnAccum = 0;
    m_fade = 0.0f;
    m_countdown = countdown;
    m_elapsed = 0.0f;
    m_localZ = localZ;

    m_duration = (float)duration;
    m_invDuration = 1.0f / m_duration;

    for (int particleIndex = 0; particleIndex < (int)(sizeof(m_particles) / sizeof(m_particles[0])); ++particleIndex)
        m_particles[particleIndex].life = 1.0f;

    if (flags & 0x100)
        m_fire.Init(fireExtentX, fireExtentZ, m_duration * 0.3f, (flags >> 9) & 0x7F);
    else
        m_fire.Reset();
}

void CSmoke::Transform(float *matrix)
{
    m_worldX = m_localX * matrix[0] + m_localY * matrix[4] + m_localZ * matrix[8] + matrix[12];
    m_worldY = m_localX * matrix[1] + m_localY * matrix[5] + m_localZ * matrix[9] + matrix[13];
    m_worldZ = m_localX * matrix[2] + m_localY * matrix[6] + m_localZ * matrix[10] + matrix[14];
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

    for (int particleIndex = 0; particleIndex < (int)(sizeof(m_particles) / sizeof(m_particles[0])); ++particleIndex)
    {
        if (m_particles[particleIndex].life < 1.0f)
        {
            m_particles[particleIndex].life += (float)delta * m_particles[particleIndex].lifeSpeed;
            if (m_particles[particleIndex].life > 1.0f)
                m_particles[particleIndex].life = 1.0f;

            float lifeSq = m_particles[particleIndex].life * m_particles[particleIndex].life;
            float lifeInv = 1.0f - m_particles[particleIndex].life;
            float blend = lifeInv * m_particles[particleIndex].life;
            float lifeInvSq = lifeInv * lifeInv;

            m_particles[particleIndex].x = lifeInvSq * m_worldX + lifeSq * m_particles[particleIndex].targetX
                                           + blend * m_particles[particleIndex].ctrlX;
            m_particles[particleIndex].y = lifeInvSq * m_worldY + lifeSq * m_particles[particleIndex].targetY
                                           + blend * m_particles[particleIndex].ctrlY;
            m_particles[particleIndex].z = lifeInvSq * m_worldZ + lifeSq * m_particles[particleIndex].targetZ
                                           + blend * m_particles[particleIndex].ctrlZ;

            m_particles[particleIndex].frame = blend * m_particles[particleIndex].alphaCtrl
                                               + lifeInvSq * m_particles[particleIndex].alphaStart + lifeSq;
            if (m_particles[particleIndex].frame > 1.0f)
                m_particles[particleIndex].frame = 1.0f;
            if (m_particles[particleIndex].frame < 0.0f)
                m_particles[particleIndex].frame = 0.0f;

            m_particles[particleIndex].size += (float)delta * m_particles[particleIndex].sizeSpeed;
        }
    }

    if (m_worldY > -0.01f)
    {
        unsigned int particleIndex = 0;
        while (m_spawnAccum > 500 && particleIndex < (int)(sizeof(m_particles) / sizeof(m_particles[0])))
        {
            if (m_particles[particleIndex].life >= 1.0f)
            {
                const float &sinR = (float)sin(angle) * radius;
                const float &cosR = (float)cos(angle) * radius;
                SpawnParticle(particleIndex, sinR, cosR);
                m_spawnAccum -= 500;
            }
            ++particleIndex;
        }
    }

    float elapsedFraction = m_invDuration * m_elapsed;
    m_fade = elapsedFraction;
    float expandedSize = elapsedFraction * 1.5f + 0.3f;
    m_size = expandedSize;
    if (expandedSize > 0.8f)
        m_size = 0.8f;

    float fadeOutSize = (1.0f - elapsedFraction) * 0.5f;
    if (fadeOutSize > 0.8f)
        m_size = fadeOutSize;
}

void CSmoke::Draw(SERVICE *service)
{
    if (m_texture == INVALID_TEXTURE)
        m_texture = (long)service->LoadTextureResource((dword) "smoke_n.tf");

    service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    service->SetRenderState(RENDER_STATE_TEXTUREMAPBLEND, RENDER_TBLEND_MODULATE);
    service->SetRenderState(RENDER_STATE_ZENABLE, 1);
    service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);
    service->SetRenderState(RENDER_STATE_TEXTUREADDRESS, RENDER_TADDRESS_CLAMP);

    int lastRenderState = -1;
    for (int particleIndex = 0; particleIndex < (int)(sizeof(m_particles) / sizeof(m_particles[0])); ++particleIndex)
    {
        if (m_particles[particleIndex].life < 1.0f)
        {
            if (m_particles[particleIndex].flag != 0)
            {
                if (lastRenderState != 1)
                {
                    lastRenderState = 1;
                    service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ZERO);
                    service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_INVSRCCOLOR);
                }
            }
            else
            {
                if (lastRenderState != 2)
                {
                    lastRenderState = 2;
                    service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_INVDESTCOLOR);
                    service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
                }
            }
            service->DrawGridSprite(m_particles[particleIndex].x, m_particles[particleIndex].y,
                                    m_particles[particleIndex].z, m_particles[particleIndex].size, (dword)m_texture,
                                    1.0f, 4, 4, TruncToDword(m_particles[particleIndex].frame * 15.0f));
        }
    }

    service->SetRenderState(RENDER_STATE_TEXTUREADDRESS, RENDER_TADDRESS_WRAP);
    service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_INVDESTCOLOR);
    service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    m_fire.Draw(service);
    service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);

    if (m_countdown != 0)
        --m_countdown;
}

byte CSmoke::SpawnParticle(int particleIndex, float sinOffset, float cosOffset)
{
    float randomValue = (float)rand() / 32768.0f;
    float yOffset = (randomValue * 0.2f + 0.9f) * 0.5f;

    m_particles[particleIndex].x = m_worldX;
    m_particles[particleIndex].y = m_worldY;
    m_particles[particleIndex].z = m_worldZ;

    m_particles[particleIndex].targetX = ((float)rand() / 32768.0f - 0.5f) * 0.1f + m_worldX + cosOffset;
    m_particles[particleIndex].targetY = yOffset + m_worldY;
    m_particles[particleIndex].targetZ = ((float)rand() / 32768.0f - 0.5f) * 0.1f + m_worldZ + sinOffset;

    float midX = ((float)rand() / 32768.0f - 0.5f) * 0.1f + cosOffset * 0.5f + m_worldX;
    float midY = yOffset * 0.5f + m_worldY;
    float midZ = ((float)rand() / 32768.0f - 0.5f) * 0.1f + sinOffset * 0.5f + m_worldZ;

    m_particles[particleIndex].ctrlX = (midX - (m_worldX + m_particles[particleIndex].targetX) * 0.25f) * 4.0f;
    m_particles[particleIndex].ctrlY = (midY - (m_worldY + m_particles[particleIndex].targetY) * 0.25f) * 4.0f;
    float targetZ = m_particles[particleIndex].targetZ;
    m_particles[particleIndex].ctrlZ = (midZ - (m_worldZ + targetZ) * 0.25f) * 4.0f;

    m_particles[particleIndex].frame = m_fade;
    m_particles[particleIndex].alphaStart = m_fade;
    m_particles[particleIndex].alphaCtrl = (m_size - (m_fade + 1.0f) * 0.25f) * 4.0f;
    randomValue = (float)rand() / 32768.0f;
    m_particles[particleIndex].size = (randomValue * 0.3f + 0.85f) * 0.1f;
    randomValue = (float)rand() / 32768.0f;
    m_particles[particleIndex].sizeSpeed = (randomValue * 0.1f + 0.95f) * 0.00002f;
    m_particles[particleIndex].life = 0.0f;
    randomValue = (float)rand() / 32768.0f;
    m_particles[particleIndex].lifeSpeed = (randomValue * 0.1f + 0.95f) * 0.0001f;
    m_particles[particleIndex].flag = (byte)((m_countdown != 0) ^ m_parity);
    return m_particles[particleIndex].flag;
}
