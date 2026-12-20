#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "FLAG.h"
#include "message_cursor.h"

// Vector helper: out = left + right with w = 1.
FLAG_VEC4 &__fastcall FLAG_AddVectors(FLAG_VEC4 &out, const FLAG_VEC4 &left, const FLAG_VEC4 &right)
{
    FLAG_VEC4 result;
    result.x = left.x + right.x;
    result.y = left.y + right.y;
    result.z = left.z + right.z;
    result.w = 1.0;
    out.x = result.x;
    out.y = result.y;
    out.z = result.z;
    out.w = result.w;
    return out;
}

FLAG_VEC4::FLAG_VEC4(double xValue, double yValue, double zValue, double wValue)
    : x(xValue), y(yValue), z(zValue), w(wValue)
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

FLAG_POINT::FLAG_POINT(double xValue, double yValue, double zValue)
{
    x = xValue;
    y = yValue;
    z = zValue;
    w = 1.0;
}

FLAG_DIRECTION::FLAG_DIRECTION(double xValue, double yValue, double zValue)
{
    x = xValue;
    y = yValue;
    z = zValue;
    w = 0.0;
}

// Wave state update (0x10003410).
void FLAG::UpdateWave(dword delta)
{
    m_waveTimer += delta;
    dword waveTime = m_waveTimer;
    if (!m_waveActive)
    {
        if (rand() < 0x2FF)
        {
            m_waveActive = 1;
            m_waveTimer = 0;
            int randomValue = rand();
            m_waveStart = m_waveValue;
            float target = (float)((double)randomValue * 0.00042735042735042735 - 7.0 + g_waveBase);
            m_waveTarget = target;
            if (target > 20.0f)
                m_waveTarget = 20.0f;
            if (m_waveTarget < 1.0f)
                m_waveTarget = 1.0f;
        }
    }
    else
    {
        if (waveTime >= 0xBB8)
        {
            m_waveActive = 0;
        }
        else
        {
            float wave = (float)sin((double)waveTime * 0.0010471975511965976 - 1.5708);
            float weight = (wave + 1.0f) * 0.5f;
            m_waveValue = weight * (m_waveTarget - m_waveStart) + m_waveStart;
        }
    }
}

// Message processing (0x10003530): types 13 and single-character commands.
dword FLAG::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD messageHead = ((MESSAGE_CURSOR *)pData)->head;
    if (messageHead.type != 13)
        return 0;

    byte command = ((FLAG_PACKED_MESSAGE *)pData)->command;
    dword result = 0;
    switch (command)
    {
        case 'Z':
        {
            FLAG_SHIP *ship = (FLAG_SHIP *)m_api->GetEntity(unk_20);
            if (ship)
            {
                float factor = (float)pow(ship->unk_120 * 4.0f, 1.0);
                m_width = factor * m_width;
                m_length = factor * m_length * 0.8f;
                unk_134 = factor * unk_134 * 0.8f;
            }
            result = 1;
        }
        break;
        case 'K':
        {
            FLAG_PACKED_WORD *payload = (FLAG_PACKED_WORD *)pData;
            FLAG_MESH *mesh = m_mesh;
            word colorValue = payload->value;
            FLAG_FACE *face = mesh->faces;
            int remainingFaces = mesh->faceCount;
            if (remainingFaces > 0)
            {
                do
                {
                    face->color = colorValue;
                    face++;
                } while (--remainingFaces);
            }
            result = 1;
        }
        break;
        case 'L':
        {
            FLAG_PACKED_DWORD *payload = (FLAG_PACKED_DWORD *)pData;
            m_angleOffset = payload->value;
            result = 1;
        }
        break;
        case 'O':
            m_length = 0.1f;
            m_size[0] = 0.1f;
            m_size[2] = 0.1f;
            m_width = 0.06f;
            m_size[1] = 0.06f;
            unk_134 = 0.3f;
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
