#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "FLAG.h"

// Text helper: out = a + b with w = 1.
FLAG_VEC4 &__fastcall FLAG_AddVectors(FLAG_VEC4 &out, const FLAG_VEC4 &a,
                                      const FLAG_VEC4 &b)
{
    FLAG_VEC4 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    r.w = 1.0;
    out.x = r.x;
    out.y = r.y;
    out.z = r.z;
    out.w = r.w;
    return out;
}

FLAG_VEC4::FLAG_VEC4(double dx, double dy, double dz, double dw)
    : x(dx), y(dy), z(dz), w(dw)
{
}

FLAG_VEC4::FLAG_VEC4(const FLAG_VEC4 &other)
{
    x = other.x;
    y = other.y;
    z = other.z;
    w = other.w;
}

FLAG_VEC4 &FLAG_VEC4::operator=(const FLAG_VEC4 &other)
{
    x = other.x;
    y = other.y;
    z = other.z;
    w = other.w;
    return *this;
}

FLAG_POINT::FLAG_POINT(double dx, double dy, double dz)
{
    x = dx;
    y = dy;
    z = dz;
    w = 1.0;
}

FLAG_DIRECTION::FLAG_DIRECTION(double dx, double dy, double dz)
{
    x = dx;
    y = dy;
    z = dz;
    w = 0.0;
}

// Wave state update (0x10003410).
void FLAG::UpdateWave(dword delta)
{
    m_188 += delta;
    dword v = m_188;
    if (!m_190)
    {
        if (rand() < 0x2FF)
        {
            m_190 = 1;
            m_188 = 0;
            int r = rand();
            m_194 = m_19C;
            float target = (float)((double)r * 0.00042735042735042735 - 7.0 +
                                   g_waveBase);
            m_198 = target;
            if (target > 20.0f)
                m_198 = 20.0f;
            if (m_198 < 1.0f)
                m_198 = 1.0f;
        }
    }
    else
    {
        if (v >= 0xBB8)
        {
            m_190 = 0;
        }
        else
        {
            float wave = (float)sin((double)v * 0.0010471975511965976 -
                                    1.5708);
            float weight = (wave + 1.0f) * 0.5f;
            m_19C = weight * (m_198 - m_194) + m_194;
        }
    }
}

// Message processing (0x10003530): types 13 and single-character commands.
dword FLAG::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;
    if (head.type != 13)
        return 0;

    byte command = ((FLAG_PACKED_MESSAGE *)message)->command;
    dword result = 0;
    switch (command)
    {
    case 'Z':
        {
            FLAG_SHIP * ship = (FLAG_SHIP *)m_api->v40(unk_20);
            if (ship)
            {
                float factor = (float)pow(ship->m_120 * 4.0f, 1.0);
                m_17C = factor * m_17C;
                m_180 = factor * m_180 * 0.8f;
                m_134 = factor * m_134 * 0.8f;
            }
            result = 1;
        }
        break;
    case 'K':
        {
            FLAG_PACKED_WORD * payload = (FLAG_PACKED_WORD *)message;
            FLAG_MESH * mesh = m_mesh;
            word value = payload->value;
            FLAG_FACE * face = mesh->faces;
            int count = mesh->faceCount;
            if (count > 0)
            {
                do
                {
                    face->color = value;
                    face++;
                }
                while (--count);
            }
            result = 1;
        }
        break;
    case 'L':
        {
            FLAG_PACKED_DWORD * payload = (FLAG_PACKED_DWORD *)message;
            m_angleOffset = payload->value;
            result = 1;
        }
        break;
    case 'O':
        m_180 = 0.1f;
        m_11C[0] = 0.1f;
        m_11C[2] = 0.1f;
        m_17C = 0.06f;
        m_11C[1] = 0.06f;
        m_134 = 0.3f;
        m_mode = 1;
        result = 1;
        break;
    case 'Q':
        m_mode = 2;
        RebuildMesh();
        result = 1;
        break;
    default:
        break;
    }
    return result;
}
