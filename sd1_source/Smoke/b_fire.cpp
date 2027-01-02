#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "smoke.h"

static long g_fireFortTexture = INVALID_TEXTURE;
static const float s_firePhaseSpeed[SMOKE_FIRE_PHASE_COUNT] = {1.0f, 1.4f, 0.8f, 0.9f};

SOUND_API *g_soundService = 0;

CFireFort::CFireFort()
{
    memset(m_phase, 0, sizeof(m_phase));
    m_elapsed.floatValue = 0.0f;
    m_duration.floatValue = 0.0f;
    m_handle = -1;
    m_started = 0;
    m_invDuration = 0.0f;
}

CFireFort::~CFireFort()
{
    if (m_handle >= 0)
    {
        if (g_soundService)
        {
            g_soundService->ReleaseSound((dword)m_handle);
        }
        m_handle = -1;
    }
}

void CFireFort::Init(float extentX, float extentZ, float duration, long flags)
{
    m_flags = flags;
    for (int faceIndex = 0; faceIndex < (int)(SMOKE_FACE_COUNT); ++faceIndex)
    {
        m_faces[faceIndex].color = 0x00FFFFFF;
        m_faces[faceIndex].back = 0xFF000000;
        m_faces[faceIndex].u = 1.0f;
        m_faces[faceIndex].tw = 0.0f;
        m_faces[faceIndex].th = 0.0f;
    }

    m_extentX = extentX;
    m_extentZ = extentZ;
    m_duration.floatValue = duration;
    m_elapsed.floatValue = 0.0f;
    if (duration != 0.0f)
        m_invDuration = 1.0f / duration;
    else
    {
        m_invDuration = 0.0f;
    }

    if (m_handle >= 0)
    {
        if (g_soundService)
        {
            g_soundService->ReleaseSound((dword)m_handle);
        }
        m_handle = -1;
        m_started = 0;
    }
}

void CFireFort::Reset()
{
    m_duration.floatValue = 0.0f;
    m_elapsed.floatValue = 0.0f;
    if (m_handle >= 0)
    {
        if (g_soundService)
        {
            g_soundService->ReleaseSound((dword)m_handle);
        }
        m_handle = -1;
        m_started = 0;
    }
}

void CFireFort::Update(float x, float y, float z, int delta)
{
    if (m_elapsed.dwordValue >= m_duration.dwordValue)
    {
        if (m_handle >= 0)
        {
            if (g_soundService)
            {
                g_soundService->ReleaseSound((dword)m_handle);
            }
            m_handle = -1;
        }
        return;
    }

    Prepare(x, y, z);

    float pos[3];
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;

    if (m_handle < 0 && !m_started)
    {
        m_started = 1;
        if (g_soundService)
        {
            m_handle = (long)g_soundService->PlaySoundByName("fortfire", (dword)pos, 1);
        }
    }

    if (m_handle >= 0 && g_soundService)
    {
        int animationValue = (int)(m_invDuration * m_elapsed.floatValue * -5100.0f);
        g_soundService->SetSoundParam((dword)m_handle, 0, (dword)pos);
        g_soundService->SetSoundParam((dword)m_handle, 2, (dword)animationValue);
    }

    float dt = (float)delta;
    for (int phaseIndex = 0; phaseIndex < (int)(SMOKE_FIRE_PHASE_COUNT); ++phaseIndex)
    {
        m_phase[phaseIndex] += dt * s_firePhaseSpeed[phaseIndex] * 0.05f;
        if (m_phase[phaseIndex] > 16.0f)
            m_phase[phaseIndex] -= 16.0f;
        SetUV(phaseIndex, (int)m_phase[phaseIndex]);
    }
    m_elapsed.floatValue += dt * 0.001f;
}

void CFireFort::SetUV(int quadIndex, int frameIndex)
{
    int faceBase = quadIndex * 4;
    m_faces[faceBase + 0].tw = (float)(frameIndex & 3) * 0.25f;
    m_faces[faceBase + 0].th = ((float)((frameIndex >> 2) & 3) + 1.0f) * 0.25f;
    m_faces[faceBase + 1].tw = m_faces[faceBase + 0].tw + 0.25f;
    m_faces[faceBase + 1].th = m_faces[faceBase + 0].th;
    m_faces[faceBase + 2].tw = m_faces[faceBase + 0].tw;
    m_faces[faceBase + 2].th = m_faces[faceBase + 0].th - 0.25f;
    m_faces[faceBase + 3].tw = m_faces[faceBase + 0].tw + 0.25f;
    m_faces[faceBase + 3].th = m_faces[faceBase + 0].th - 0.25f;
}

void CFireFort::Prepare(float x, float y, float z)
{
    float remainingFraction = (m_duration.floatValue - m_elapsed.floatValue) * m_invDuration;
    int alpha = (int)(remainingFraction * 255.0f);
    float flameSize = remainingFraction * 0.08f;

    if (m_flags & 1)
        y -= flameSize * 0.25f;

    float quadOffsetX;
    float quadOffsetZ;
    float positionOffsetZ;
    float positionOffsetX;
    if (m_flags & 2)
    {
        quadOffsetX = m_extentX * 0.04f;
        positionOffsetX = quadOffsetX;
        quadOffsetZ = m_extentZ * 0.04f;
        positionOffsetZ = quadOffsetZ;
    }
    else
    {
        quadOffsetX = (m_extentZ + m_extentX) * 0.02828427f;
        quadOffsetZ = (m_extentZ - m_extentX) * 0.02828427f;
        positionOffsetX = m_extentX * 0.02828427f;
        positionOffsetZ = m_extentZ * 0.02828427f;
    }

    switch ((m_flags >> 3) & 7)
    {
        case 1:
            x -= positionOffsetX;
            z -= positionOffsetZ;
            break;
        case 2:
            x += positionOffsetX;
            z += positionOffsetZ;
            break;
        case 3:
            x += positionOffsetZ;
            z -= positionOffsetX;
            break;
        case 4:
            x -= positionOffsetZ;
            z += positionOffsetX;
            break;
    }

    SetQuad(0, x + quadOffsetX, y, z + quadOffsetZ, x + quadOffsetZ, y + flameSize, z - quadOffsetX);
    SetQuad(1, x + quadOffsetZ, y, z - quadOffsetX, x - quadOffsetX, y + flameSize, z - quadOffsetZ);
    SetQuad(2, x - quadOffsetX, y, z - quadOffsetZ, x - quadOffsetZ, y + flameSize, z + quadOffsetX);
    SetQuad(3, x - quadOffsetZ, y, z + quadOffsetX, x + quadOffsetX, y + flameSize, z + quadOffsetZ);

    if (alpha > 255)
        alpha = 255;
    else if (alpha < 0)
        alpha = 0;

    alpha = (alpha << 16) | (alpha << 8) | alpha;
    for (int faceIndex = 0; faceIndex < (int)(SMOKE_FACE_COUNT); ++faceIndex)
        m_faces[faceIndex].color = (dword)alpha;
}

void CFireFort::SetQuad(int quadIndex, float baseX, float baseY, float baseZ, float topX, float topY, float topZ)
{
    int faceBase = quadIndex * 4;
    m_faces[faceBase + 0].x = baseX;
    m_faces[faceBase + 0].y = baseY;
    m_faces[faceBase + 0].z = baseZ;
    m_faces[faceBase + 1].x = topX;
    m_faces[faceBase + 1].y = baseY;
    m_faces[faceBase + 1].z = topZ;
    m_faces[faceBase + 2].x = baseX;
    m_faces[faceBase + 2].y = topY;
    m_faces[faceBase + 2].z = baseZ;
    m_faces[faceBase + 3].x = topX;
    m_faces[faceBase + 3].y = topY;
    m_faces[faceBase + 3].z = topZ;
}

void CFireFort::Draw(SERVICE *service)
{
    if (m_elapsed.floatValue < m_duration.floatValue)
    {
        if (g_fireFortTexture < 0)
            g_fireFortTexture = (long)service->LoadTextureResource((dword) "fire_fort.tf");

        service->DrawClippedPolygon((dword)g_fireFortTexture, (dword)&m_faces[0], 0);
        service->DrawClippedPolygon((dword)g_fireFortTexture, (dword)&m_faces[1], 0);
        service->DrawClippedPolygon((dword)g_fireFortTexture, (dword)&m_faces[4], 0);
        service->DrawClippedPolygon((dword)g_fireFortTexture, (dword)&m_faces[5], 0);
        service->DrawClippedPolygon((dword)g_fireFortTexture, (dword)&m_faces[8], 0);
        service->DrawClippedPolygon((dword)g_fireFortTexture, (dword)&m_faces[9], 0);
        service->DrawClippedPolygon((dword)g_fireFortTexture, (dword)&m_faces[12], 0);
        service->DrawClippedPolygon((dword)g_fireFortTexture, (dword)&m_faces[13], 0);
    }
}
