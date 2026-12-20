#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "smoke.h"

static long g_fireFortTexture = -1;
static const float s_firePhaseSpeed[4] = {1.0f, 1.4f, 0.8f, 0.9f};

SMOKE_SERVICE *g_service3 = 0;

CFireFort::CFireFort()
{
    memset(m_phase, 0, sizeof(m_phase));
    m_elapsed.f = 0.0f;
    m_duration.f = 0.0f;
    m_handle = -1;
    m_started = 0;
}

CFireFort::~CFireFort()
{
    if (m_handle >= 0)
    {
        g_service3->v08((dword)m_handle);
        m_handle = -1;
    }
}

void CFireFort::Init(float a1, float a2, float duration, long flags)
{
    m_flags = flags;
    for (int i = 0; i < 16; ++i)
    {
        m_faces[i].color = 0x00FFFFFF;
        m_faces[i].back = 0xFF000000;
        m_faces[i].u = 1.0f;
        m_faces[i].tw = 0.0f;
        m_faces[i].th = 0.0f;
    }

    m_duration.f = duration;
    m_220 = a1;
    m_224 = a2;
    m_elapsed.f = 0.0f;
    if (duration != 0.0f)
        m_invDuration = 1.0f / duration;

    if (m_handle >= 0)
    {
        g_service3->v08((dword)m_handle);
        m_handle = -1;
        m_started = 0;
    }
}

void CFireFort::Reset()
{
    m_duration.f = 0.0f;
    m_elapsed.f = 0.0f;
    if (m_handle >= 0)
    {
        g_service3->v08((dword)m_handle);
        m_handle = -1;
        m_started = 0;
    }
}

void CFireFort::Update(float x, float y, float z, int delta)
{
    if (m_elapsed.u >= m_duration.u)
    {
        if (m_handle >= 0)
        {
            g_service3->v08((dword)m_handle);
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
        m_handle = (long)g_service3->v01("fortfire", pos, 1);
        m_started = 1;
    }

    if (m_handle >= 0)
    {
        int value = (int)(m_invDuration * m_elapsed.f * -5100.0f);
        g_service3->v02((dword)m_handle, 0, (dword)pos);
        g_service3->v02((dword)m_handle, 2, (dword)value);
    }

    float dt = (float)delta;
    for (int i = 0; i < 4; ++i)
    {
        m_phase[i] += dt * s_firePhaseSpeed[i] * 0.05f;
        if (m_phase[i] > 16.0f)
            m_phase[i] -= 16.0f;
        SetUV(i, (int)m_phase[i]);
    }
    m_elapsed.f += dt * 0.001f;
}

void CFireFort::SetUV(int index, int value)
{
    int base = index * 4;
    m_faces[base + 0].tw = (float)(value & 3) * 0.25f;
    m_faces[base + 0].th = ((float)((value >> 2) & 3) + 1.0f) * 0.25f;
    m_faces[base + 1].tw = m_faces[base + 0].tw + 0.25f;
    m_faces[base + 1].th = m_faces[base + 0].th;
    m_faces[base + 2].tw = m_faces[base + 0].tw;
    m_faces[base + 2].th = m_faces[base + 0].th - 0.25f;
    m_faces[base + 3].tw = m_faces[base + 0].tw + 0.25f;
    m_faces[base + 3].th = m_faces[base + 0].th - 0.25f;
}

void CFireFort::Prepare(float x, float y, float z)
{
    float t = (m_duration.f - m_elapsed.f) * m_invDuration;
    int alpha = (int)(t * 255.0f);
    float size = t * 0.08f;

    if (m_flags & 1)
        y -= size * 0.25f;

    float a;
    float b;
    float c;
    float d;
    if (m_flags & 2)
    {
        a = m_220 * 0.04f;
        b = m_224 * 0.04f;
        c = b;
        d = a;
    }
    else
    {
        a = (m_224 + m_220) * 0.02828427f;
        b = (m_224 - m_220) * 0.02828427f;
        d = m_220 * 0.02828427f;
        c = m_224 * 0.02828427f;
    }

    switch ((m_flags >> 3) & 7)
    {
        case 1:
            x -= d;
            z -= c;
            break;
        case 2:
            x += d;
            z += c;
            break;
        case 3:
            x += c;
            z -= d;
            break;
        case 4:
            x -= c;
            z += d;
            break;
    }

    float y2 = y + size;
    SetQuad(0, x + a, y, z + b, x + b, y2, z - a);
    SetQuad(1, x + b, y, z - a, x - a, y2, z - b);
    SetQuad(2, x - a, y, z - b, x - b, y2, z + a);
    SetQuad(3, x - b, y, z + a, x + a, y2, z + b);

    if (alpha > 255)
        alpha = 255;
    else if (alpha < 0)
        alpha = 0;

    dword color = (dword)alpha;
    color = (color << 8) | (dword)alpha;
    color = (color << 8) | (dword)alpha;
    for (int i = 0; i < 16; ++i)
        m_faces[i].color = color;
}

void CFireFort::SetQuad(int index, float x0, float y0, float z0, float x1, float y1, float z1)
{
    int base = index * 4;
    m_faces[base + 0].x = x0;
    m_faces[base + 0].y = y0;
    m_faces[base + 0].z = z0;
    m_faces[base + 1].x = x1;
    m_faces[base + 1].y = y0;
    m_faces[base + 1].z = z1;
    m_faces[base + 2].x = x0;
    m_faces[base + 2].y = y1;
    m_faces[base + 2].z = z0;
    m_faces[base + 3].x = x1;
    m_faces[base + 3].y = y1;
    m_faces[base + 3].z = z1;
}

void CFireFort::Draw(SMOKE_SERVICE *service)
{
    if (m_elapsed.f < m_duration.f)
    {
        if (g_fireFortTexture < 0)
            g_fireFortTexture = (long)service->v06("fire_fort.tf");

        service->v10((dword)g_fireFortTexture, &m_faces[0], 0);
        service->v10((dword)g_fireFortTexture, &m_faces[1], 0);
        service->v10((dword)g_fireFortTexture, &m_faces[4], 0);
        service->v10((dword)g_fireFortTexture, &m_faces[5], 0);
        service->v10((dword)g_fireFortTexture, &m_faces[8], 0);
        service->v10((dword)g_fireFortTexture, &m_faces[9], 0);
        service->v10((dword)g_fireFortTexture, &m_faces[12], 0);
        service->v10((dword)g_fireFortTexture, &m_faces[13], 0);
    }
}
