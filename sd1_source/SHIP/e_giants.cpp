#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "SHIP.h"

// Temporary placeholders while the four large routines are reconstructed.
void SHIP::Move(float ftime)
{
    m_state.m_timeAccum += ftime;
    m_474C += ftime;
    PLAYER * player = m_player;
    if (player && !player->m_ship.m_hullCur)
    {
        player->m_state &= ~2u;
        if (m_state.m_1D4 == 0.0f)
        {
            srand(GetTickCount());
            float tilt = (rand() & 1) ? 0.003f : -0.003f;
            m_state.m_1D4 = tilt / m_boxX;
            float tilt2 = (rand() & 1) ? 0.029999999f : -0.029999999f;
            m_state.m_1DC = tilt2 / m_boxZ;
        }
        float sinkStep;
        if (m_state.m_pos.y >= 1.0f)
            sinkStep = ftime;
        else
            sinkStep = (2.0f - m_state.m_pos.y) * ftime;
        m_state.m_pos.y -= sinkStep * 0.0099999998f;

        float ax = ftime * m_state.m_1D4;
        float ay = ftime * m_state.m_1D8;
        float az = ftime * m_state.m_1DC;
        m_state.m_ang.x += ax;
        m_state.m_ang.y += ay;
        m_state.m_ang.z += az;

        if (m_47C4 != -1 && m_state.m_pos.y < -0.30000001f)
        {
            m_service3->s03(m_47C4, 1);
            m_47C4 = 0x7FC00000;
        }
        if (m_state.m_pos.y < -2.0f)
            player->m_state &= ~1u;

        float sx = ftime * m_state.m_speed.x;
        float sy = ftime * m_state.m_speed.y;
        float sz = ftime * m_state.m_speed.z;
        m_state.m_pos.x += sx * m_matrix.m00 + sy * m_matrix.m10 +
                           sz * m_matrix.m20;
        m_state.m_pos.y += sx * m_matrix.m01 + sy * m_matrix.m11 +
                           sz * m_matrix.m21;
        m_state.m_pos.z += sx * m_matrix.m02 + sy * m_matrix.m12 +
                           sz * m_matrix.m22;
        float damp = (float)pow(0.5, (double)ftime);
        m_state.m_speed.x *= damp;
        m_state.m_speed.y *= damp;
        m_state.m_speed.z *= damp;
        return;
    }

    float wind[3];
    wind[0] = 0.0f;
    wind[1] = 0.0f;
    wind[2] = 0.0f;
    SHIP_COORD * coord = m_coordinator;
    if (!coord)
    {
        dword coordId = m_api->s42(aCoordinator, 0);
        coord = (SHIP_COORD *)(dword)m_api->s40(coordId);
    }
    if (coord)
    {
        double windSpeed = coord->s11(0);
        double windAngle = coord->s11(1);
        wind[0] = (float)(sin(windAngle) * windSpeed);
        wind[1] = 0.0f;
        wind[2] = (float)(cos(windAngle) * windSpeed);
    }

    m_savedState = m_state;
    CVECTOR windVec(wind[0], wind[1], wind[2]);
    UpdateState(&m_state, &windVec, ftime);

    if (m_state.m_flags & 1)
    {
        m_state.m_1B0 = 0.0f;
        if (m_48C8)
        {
            m_state.m_1B0 = 1.0f;
            m_state.m_flags &= ~0x2Eu;
        }
        if (m_48C9)
        {
            m_state.m_1B0 = -1.0f;
            m_state.m_flags &= ~0x2Eu;
        }
    }

    if (m_state.m_1B0 >= 0.0f)
    {
        float f = 1.0f - (m_26DF8 - 0.2f) * 1.6666666f;
        if (f < 0.0f) f = 0.0f;
        if (f > 1.0f) f = 1.0f;
        m_state.m_1B0 *= f;
    }
    else
    {
        float f = 1.0f - (m_26DF4 - 0.2f) * 1.6666666f;
        if (f < 0.0f) f = 0.0f;
        if (f > 1.0f) f = 1.0f;
        m_state.m_1B0 *= f;
    }
    float sailFactor = (m_26DFC - 0.40000001f) * 2.5f;
    if (sailFactor < 0.0f) sailFactor = 0.0f;
    if (sailFactor > 1.0f) sailFactor = 1.0f;
    m_state.m_sailState *= sailFactor;
    if (m_26DFC < 1.0f)
    {
        float s = m_26DF4 + m_26DF8;
        float turn = (float)fabs(m_state.m_1B0);
        m_state.m_1B0 += (turn + turn + 1.0f) *
            ((m_26DF4 - m_26DF8) * 0.5f / (m_26DFC - 0.2f)) *
            (s * s);
    }
    if (m_state.m_1B0 > 1.0f) m_state.m_1B0 = 1.0f;
    if (m_state.m_1B0 < -1.0f) m_state.m_1B0 = -1.0f;
    if (m_state.m_sailState > 1.0f) m_state.m_sailState = 1.0f;
    if (m_state.m_sailState < 0.0f) m_state.m_sailState = 0.0f;

    if (ftime > 0.1f)
        WaveMotion(0.1f);
    else
        WaveMotion(ftime);
}

void SHIP::PointMove()
{
    if (((m_26DF4 - m_26DF8) * m_4758 < 0.0f) &&
        (0.3f < m_26DF8 + m_26DF4) &&
        (4.0f < m_26DF4 / m_26DF8 || 4.0f < m_26DF8 / m_26DF4))
    {
        m_4758 = 0.0f;
    }

    CVECTOR * points = (CVECTOR *)m_4744;
    if (m_4758 == 0.0f)
    {
        CVECTOR * cur = &points[m_4740];
        float dx = cur->x - m_state.m_pos.x;
        float dy = cur->y - m_state.m_pos.y;
        float dz = cur->z - m_state.m_pos.z;
        float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
        CVECTOR dir(dx / dist, dy / dist, dz / dist);

        float dot = dir.x * m_matrix.m00 + dir.y * m_matrix.m01 +
                    dir.z * m_matrix.m02;
        float f = dot + dot;
        m_state.m_1B0 = f;
        m_state.m_1B0 = f * f * f;

        float ax = m_matrix.m20;
        float ay = m_matrix.m21;
        float az = m_matrix.m22;
        dx = cur->x - m_state.m_pos.x;
        dy = cur->y - m_state.m_pos.y;
        dz = cur->z - m_state.m_pos.z;
        dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
        CVECTOR dir2(dx / dist, dy / dist, dz / dist);
        float dot2 = dir2.x * ax + dir2.y * ay + dir2.z * az;
        if (dot2 < 0.5f)
        {
            if (m_state.m_1B0 >= 0.0f)
                m_state.m_1B0 = 9.0f;
            else
                m_state.m_1B0 = -9.0f;
        }

        if (m_26DF8 + m_26DF4 != 0.0f)
        {
            dx = cur->x - m_state.m_pos.x;
            dy = cur->y - m_state.m_pos.y;
            dz = cur->z - m_state.m_pos.z;
            dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
            if ((1.0f < dist) && (dot2 < -0.3f) &&
                (4.0f < m_26DF4 / m_26DF8 ||
                 4.0f < m_26DF8 / m_26DF4) &&
                ((m_26DF4 - m_26DF8) * m_state.m_1B0 < 0.0f))
            {
                if (m_26DF4 == 0.0f)
                    m_4758 = -1.0f;
                else
                    m_4758 = 1.0f;
            }
        }

        dx = cur->x - m_state.m_pos.x;
        dy = cur->y - m_state.m_pos.y;
        dz = cur->z - m_state.m_pos.z;
        float segDist = (float)sqrt(dx * dx + dy * dy + dz * dz);
        if ((m_4740 + 1 < (int)m_473C) &&
            (segDist < 1.7f) && (0.33f < segDist))
        {
            float inv = 1.0f / segDist;
            CVECTOR curDir(dx * inv, dy * inv, dz * inv);
            CVECTOR * next = &points[m_4740 + 1];
            float ndx = next->x - cur->x;
            float ndy = next->y - cur->y;
            float ndz = next->z - cur->z;
            float ndist = (float)sqrt(ndx * ndx + ndy * ndy + ndz * ndz);
            CVECTOR nextDir(ndx / ndist, ndy / ndist, ndz / ndist);
            float ang = (float)acos(curDir.x * nextDir.x +
                                    curDir.y * nextDir.y +
                                    curDir.z * nextDir.z);
            dx = cur->x - m_state.m_pos.x;
            dy = cur->y - m_state.m_pos.y;
            dz = cur->z - m_state.m_pos.z;
            float d = (float)sqrt(dx * dx + dy * dy + dz * dz);
            float ddot = (dz / d) * az + (dy / d) * ay + (dx / d) * ax;
            m_state.m_sailState =
                (((0.2f / m_state.m_speed.z) * 0.636942625f) / ang) *
                ddot + 0.1f;
        }
    }
    else
    {
        m_state.m_1B0 = m_4758;
        m_state.m_sailState = 0.1f;
        CVECTOR * cur = &points[m_4740];
        float dx = cur->x - m_state.m_pos.x;
        float dy = cur->y - m_state.m_pos.y;
        float dz = cur->z - m_state.m_pos.z;
        float d = (float)sqrt(dx * dx + dy * dy + dz * dz);
        float dot = (dz / d) * m_matrix.m22 + (dy / d) * m_matrix.m21 +
                    (dx / d) * m_matrix.m20;
        if (0.5f < dot)
            m_4758 = 0.0f;
    }

    CVECTOR * cur = &points[m_4740];
    float dx = cur->x - m_state.m_pos.x;
    float dy = cur->y - m_state.m_pos.y;
    float dz = cur->z - m_state.m_pos.z;
    float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
    float nx = dx / dist;
    float ny = dy / dist;
    float nz = dz / dist;
    int nextIndex = m_4740 + 1;
    if (nextIndex < (int)m_473C)
    {
        CVECTOR * next = &points[nextIndex];
        float sx = next->x - m_state.m_pos.x;
        float sy = next->y - m_state.m_pos.y;
        float sz = next->z - m_state.m_pos.z;
        float sd = (float)sqrt(sx * sx + sy * sy + sz * sz);
        sx /= sd; sy /= sd; sz /= sd;
        if (sx * nx + sy * ny + sz * nz < 0.5f)
            m_4740 = nextIndex;
    }
    else
    {
        if (dist < 1.7f)
            m_4740 = nextIndex;
    }

    dword flags = m_state.m_flags;
    if (((flags & 2) == 0) || (m_474C <= 15.0f))
    {
        if ((m_473C <= m_4740) ||
            (((flags & 0x2C) != 0) &&
             (15.0f < m_474C || m_4754 == 0)) ||
            ((flags & 0x2E) == 0))
        {
            if (m_4744)
            {
                operator delete(m_4744);
                m_4744 = 0;
            }
            m_473C = 0;
            flags = m_state.m_flags;
            if ((flags & 10) != 0)
            {
                m_state.m_flags = flags & ~2u;
                if ((flags & 8) == 0)
                    m_state.m_sailState = 0.0f;
            }
        }
    }
    else
    {
        if (m_4744)
        {
            operator delete(m_4744);
            m_4744 = 0;
        }
        m_473C = 0;
    }

    float factor = ((m_26DFC - 0.5f) * 1.6666666f) / m_state.m_speed.z;
    if (factor < 0.0f)
        factor = 0.0f;
    if (factor > 1.0f)
        factor = 1.0f;
    m_state.m_sailState = factor * m_state.m_sailState;

    if (m_state.m_1B0 >= 0.0f)
    {
        factor = 1.0f -
            (m_26DF8 - 0.2f) * m_state.m_speed.z * 1.6666666f;
        if (factor < 0.0f)
            factor = 0.0f;
        if (factor > 1.0f)
            factor = 1.0f;
    }
    else
    {
        factor = 1.0f -
            (m_26DF4 - 0.2f) * m_state.m_speed.z * 1.6666666f;
        if (factor < 0.0f)
            factor = 0.0f;
        if (factor > 1.0f)
            factor = 1.0f;
    }
    float turn = factor * m_state.m_1B0;
    float extra = 0.0f;
    if (m_26DFC < 1.0f)
    {
        float s = m_26DF8 + m_26DF4;
        float s2 = s * s;
        extra = s2 * s2 *
            (((m_26DF4 - m_26DF8) * 0.5f) / m_26DFC);
    }
    m_state.m_1B0 = turn + extra;
}

dword SHIP::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;
    SHIP_MESSAGE_EXT * msg = (SHIP_MESSAGE_EXT *)message;
    dword msgType = msg->head.type;
    dword sender = msg->head.command;

    if (msgType > 2016)
    {
        if (msgType == 2021)
        {
            dword byteSize = msg->payload[0].d;
            m_473C = byteSize / 12;
            if (m_4744)
            {
                operator delete(m_4744);
                m_4744 = 0;
            }
            dword count = m_473C;
            m_4744 = operator new(12 * count);
            if (m_4744)
                memcpy(m_4744, &msg->payload[1], byteSize);
            CVECTOR * pts = (CVECTOR *)m_4744;
            for (dword j = 0; j < count; ++j)
                pts[j].y = 0.0f;
            m_4740 = 0;
            m_4748 = 1;
            m_474C = 0.0f;
            return 1;
        }
        if (msgType == 3026)
        {
            m_api->s46(3026, (dword)m_4ADC, m_id, (char *)0);
            float val = m_state.m_sailState;
            if (val >= 0.1f)
            {
                if (val <= 0.9f)
                    m_state.m_sailLevel = 1;
                else
                    m_state.m_sailLevel = 2;
            }
            else
            {
                m_state.m_sailLevel = 0;
            }
            for (int k = 0; k < m_entryCount; ++k)
            {
                SHIP_ENTRY * e = &m_entries[k];
                if (e->m_type == 202)
                {
                    bool active;
                    int lvl = m_state.m_sailLevel;
                    if (!lvl)
                        active = true;
                    else if (lvl == 1)
                        active = (e->m_subtype == 1 || e->m_subtype == 4);
                    else
                        active = false;
                    m_api->s46(21, e->m_entityId, 0, (char *)"l",
                               4098 - (active ? 1 : 0));
                    m_api->s46(21, e->m_entityId, 0, (char *)"l", 4103);
                }
            }
            if (m_player)
            {
                dword id = m_api->s42(aShip, 0);
                while (id != (dword)-1)
                {
                    SHIP_PLAYER_HOLDER * holder = (SHIP_PLAYER_HOLDER *)(dword)
                        m_api->s40(id);
                    if (holder && holder->m_player)
                    {
                        if (!_strcmpi(m_state.m_nameA,
                                     holder->m_player->m_profile.m_name))
                            m_state.m_enemyId = id;
                        if (!_strcmpi(m_state.m_nameB,
                                     holder->m_player->m_profile.m_name))
                            m_state.m_entityId = id;
                    }
                    id = m_api->s43();
                }
            }
            m_state.m_timeAccum = 0.0f;
            return 1;
        }
        return 1;
    }
    if (msgType == 2016)
    {
        m_state.m_sailState = msg->payload[0].f;
        if (m_state.m_sailState >= 0.1f)
        {
            if (m_state.m_sailState <= 0.9f)
                m_state.m_sailLevel = 1;
            else
                m_state.m_sailLevel = 2;
        }
        else
        {
            m_state.m_sailLevel = 0;
        }
        for (int m = 0; m < m_entryCount; ++m)
        {
            SHIP_ENTRY * e = &m_entries[m];
            if (e->m_type == 202)
            {
                bool active;
                int lvl = m_state.m_sailLevel;
                if (!lvl)
                    active = true;
                else if (lvl == 1)
                    active = (e->m_subtype == 1 || e->m_subtype == 4);
                else
                    active = false;
                m_api->s46(21, e->m_entityId, 0, (char *)"l",
                           4098 - (active ? 1 : 0));
            }
        }
        return 1;
    }
    if (msgType == 2000 || msgType == 2007)
    {
        dword sub = msg->payload[0].d;
        switch (sub)
        {
        case 0:
        {
            dword islandId = m_api->s42(aIsland_0, 0);
            SHIP_ENTITY * island = (SHIP_ENTITY *)(dword)m_api->s40(islandId);
            if (island)
            {
                float ix = island->m_matrix.m30;
                float iy = island->m_matrix.m31;
                float iz = island->m_matrix.m32;
                float dx = m_state.m_pos.x - ix;
                float dy = m_state.m_pos.y - iy;
                float dz = m_state.m_pos.z - iz;
                float len = (float)sqrt(dx * dx + dy * dy + dz * dz);
                float sx = dx / len;
                float sy = dy / len;
                float sz = dz / len;
                float radius = island->m_134 + island->m_134;
                m_state.m_1E0 = ix + sx * radius;
                m_state.m_1E4 = iy + sy * radius;
                m_state.m_1E8 = iz + sz * radius;
            }
            else
            {
                float rx = (float)rand() * 0.000030518509f + m_matrix.m30;
                float ry = (float)rand() * 0.000030518509f + m_matrix.m31;
                float rz = (float)rand() * 0.000030518509f + m_matrix.m32;
                float dx = m_state.m_pos.x - rx;
                float dy = m_state.m_pos.y - ry;
                float dz = m_state.m_pos.z - rz;
                float len = (float)sqrt(dx * dx + dy * dy + dz * dz);
                m_state.m_1E0 = rx + (dx / len) * 80.0f;
                m_state.m_1E4 = ry + (dy / len) * 80.0f;
                m_state.m_1E8 = rz + (dz / len) * 80.0f;
            }
            if (m_473C > 0 && m_4744)
            {
                operator delete(m_4744);
                m_4744 = 0;
            }
            m_473C = 0;
            m_state.m_flags |= 2;
            m_state.m_enemyId = (dword)-1;
            return 1;
        }
        case 1:
        case 2:
            m_state.m_enemyId = msg->payload[1].d;
            m_state.m_flags |= 8;
            m_api->s46(2007, m_state.m_enemyId, m_id, (char *)"l", 9);
            return 1;
        case 4:
            m_state.m_1E0 = msg->payload[2].f;
            m_state.m_1E4 = msg->payload[3].f;
            m_state.m_1E8 = msg->payload[4].f;
            if (m_473C > 0 && m_4744)
            {
                operator delete(m_4744);
                m_4744 = 0;
            }
            m_473C = 0;
            m_state.m_flags |= 2;
            m_state.m_enemyId = (dword)-1;
            return 1;
        case 5:
            if (m_state.m_flags & 0x10)
                return 1;
            m_state.m_enemyId = msg->payload[1].d;
            m_state.m_flags |= 4;
            m_state.m_flags &= ~8u;
            m_state.m_entityId = (dword)-1;
            return 1;
        case 9:
            m_state.m_entityId = sender;
            return 1;
        case 10:
            if (m_state.m_flags & 0x10)
                return 1;
            m_state.m_enemyId = msg->payload[1].d;
            m_state.m_flags |= 0x20;
            m_state.m_flags &= ~8u;
            m_state.m_entityId = (dword)-1;
            return 1;
        default:
            return 1;
        }
    }

    if (msgType == 1641)
    {
        UpdateSails();
        return 1;
    }
    if (msgType > 1638)
    {
        if (msgType == 1639)
        {
            m_api->s46(31, (dword)m_476C, 0, (char *)0);
            return 1;
        }
        if (msgType == 1640)
        {
            if (m_mainPlayer)
            {
                dword p = msg->payload[0].d;
                if (p)
                {
                    unsigned int * date = (unsigned int *)p;
                    m_lastDate = (double)date[5] +
                        ((double)date[4] +
                         ((double)date[3] +
                          ((double)date[2] +
                           (double)date[1] * 0.016666666) *
                          0.041666666) * 0.032258064) * 0.083333333;
                    for (int n = 0; n < m_entryCount; ++n)
                    {
                        SHIP_ENTRY * e = &m_entries[n];
                        if (e->m_type == 202)
                        {
                            m_api->s46(21, e->m_entityId, 0, aLs_0,
                                       4101, 8, &m_lastDate);
                        }
                    }
                }
            }
            return 1;
        }
        return 1;
    }
    if (msgType == 1638)
    {
        m_4738 = msg->payload[0].f;
        m_4734 = msg->payload[1].f;
        return 1;
    }
    if (msgType == 256)
    {
        float val = msg->payload[0].f;
        for (int ii = 0; ii < m_entryCount; ++ii)
        {
            SHIP_ENTRY * e = &m_entries[ii];
            if (e->m_type == 202)
                m_api->s46(21, e->m_entityId, m_id, aLf, 4102, val);
        }
        if (m_player && val >= 0.999f)
        {
            m_player->ApplyDamage((int)(val * 5.0), 2);
            m_player->ApplyDamage((int)(val * 80.0), 0);
        }
        return 1;
    }
    if (msgType == 25)
    {
        PLAYER * player = m_player;
        if (!player || !player->m_ship.m_hullCur)
            return 1;
        dword v391 = msg->payload[0].d;
        float v381 = msg->payload[1].f;
        float v382 = msg->payload[2].f;
        float v383 = msg->payload[3].f;
        dword v11 = msg->payload[4].d;
        float v372 = msg->payload[7].f;
        float v373 = msg->payload[8].f;
        float v374 = msg->payload[9].f;
        int v390 = msg->payload[10].d;
        dword v387 = msg->payload[11].d;
        float v384 = msg->payload[12].f;

        if (m_4768 != -1)
        {
            m_api->s46(25, (dword)m_4768, sender, aLlFff,
                       v391, v11, v381, v382, v383);
        }
        dword explosionId = m_api->s47(14, 0, 0, aSs, 12, &v381,
                                       12, &v372);
        m_api->s35(aExplosion, 40, explosionId);
        SHIP_PLAYER_HOLDER * ownerEnt =
            (SHIP_PLAYER_HOLDER *)(dword)m_api->s40(v387);
        PLAYER * ownerPlayer = ownerEnt ? ownerEnt->m_player : 0;

        HitEffect(v381, v382, v383, 0);
        if (m_state.m_flags & 1)
        {
            float limit = 40000.0f;
            if (m_player)
                limit = m_player->m_ship.m_hullRatio * 28000.0f + 12000.0f;
            if ((double)m_48BC >= (double)limit)
            {
                m_48BC = 0;
                if (rand() % 40 == 20)
                    m_service3->s01(aShdmg, 0, 0);
            }
        }

        if (sender == (dword)m_modelId ||
            sender == (dword)m_entries[1].m_entityId)
        {
            if ((!v390 || v390 == 3) &&
                CriticalHit(player, ownerPlayer, CVECTOR(v381, v382, v383)))
            {
                v384 = 9999.9004f;
                sender = (dword)-1;
            }
        }
        float statFactor = 1.0f - (float)player->GetStat(7) * 0.055555556f;
        if (statFactor < 0.34999999f)
            statFactor = 0.34999999f;

        if (sender == (dword)m_modelId)
        {
            int v343 = 0;
            switch (v390)
            {
            case 0: v343 = 1; break;
            case 1: v343 = 12; break;
            case 2: v343 = 3; break;
            case 3: v343 = 6; break;
            default: break;
            }
            if ((double)player->m_ship.m_crewMax * 0.1 <
                (double)player->m_ship.m_crewCur)
            {
                if (ownerPlayer)
                    ownerPlayer->AdvanceTimeFor(
                        (int)((double)v343 * v384 * 0.5), player, 2);
                player->ApplyDamage(
                    (int)((double)v343 * statFactor * v384 * 0.25), 2);
            }
            return 0;
        }

        int v338 = 0;
        switch (v390)
        {
        case 0:
            v338 = 10;
            if ((double)player->m_ship.m_crewMax * 0.1 <
                (double)player->m_ship.m_crewCur)
                player->ApplyDamage(
                    (int)((double)statFactor * v384 * 0.1), 2);
            break;
        case 1:
            v338 = 3;
            if ((double)player->m_ship.m_crewMax * 0.1 <
                (double)player->m_ship.m_crewCur)
                player->ApplyDamage(
                    (int)((double)statFactor * v384 * 0.60000002), 2);
            break;
        case 2:
            v338 = 5;
            if ((double)player->m_ship.m_crewMax * 0.1 <
                (double)player->m_ship.m_crewCur)
                player->ApplyDamage(
                    (int)((double)statFactor * v384 * 0.30000001), 2);
            break;
        case 3:
            v338 = 20;
            if ((double)player->m_ship.m_crewMax * 0.1 <
                (double)player->m_ship.m_crewCur)
                player->ApplyDamage(
                    (int)((double)statFactor * v384 * 0.30000001), 2);
            break;
        default:
            break;
        }

        int oldHull = player->m_ship.m_hullCur;
        if (sender == (dword)m_entries[1].m_entityId)
        {
            float damage = (float)v338 * v384;
            player->ApplyDamage((int)damage, 0);
            if (ownerPlayer)
            {
                if (oldHull <= 0 || player->m_ship.m_hullCur != 0)
                {
                    ownerPlayer->AdvanceTimeFor(
                        (int)(damage * 0.5f), player, 2);
                }
                else
                {
                    dword msgId = m_api->s42(aMessageTermina_1, 0);
                    bool isPlayer = ownerPlayer->m_profile.m_isPlayer == 1;
                    if (msgId != (dword)-1)
                    {
                        m_api->s46(0x0E, msgId, 0, aS_2,
                                   strlen(m_textDestroy) + 1,
                                   m_textDestroy);
                        if (isPlayer)
                        {
                            sprintf(m_formatBuffer, m_textExp,
                                    player->m_ship.m_hullMax);
                            m_api->s46(0x0E, (dword)msgId, 0, aS_3,
                                       strlen(m_formatBuffer) + 1,
                                       m_formatBuffer);
                        }
                    }
                    ownerPlayer->AdvanceTimeFor(
                        2 * player->m_ship.m_hullMax, player, 2);
                }
            }
        }
        m_service3->s01(aShipDamage, &m_state.m_pos, 0);
        if (player->m_ship.m_hullRatio < 0.1f &&
            (m_state.m_flags & 0x11) == 0)
        {
            m_state.m_flags = 18;
            SHIP_PLAYER_HOLDER * enemyEnt =
                (SHIP_PLAYER_HOLDER *)(dword)m_api->s40(m_state.m_enemyId);
            if (enemyEnt)
            {
                SHIP_ENTITY * enemy = (SHIP_ENTITY *)enemyEnt;
                float ex = enemy->m_matrix.m30;
                float ey = enemy->m_matrix.m31;
                float ez = enemy->m_matrix.m32;
                float dx = m_state.m_pos.x - ex;
                float dy = m_state.m_pos.y - ey;
                float dz = m_state.m_pos.z - ez;
                float len = (float)sqrt(dx * dx + dy * dy + dz * dz);
                m_state.m_1E0 = m_state.m_pos.x + (dx / len) * 99.989998f;
                m_state.m_1E4 = m_state.m_pos.y + (dy / len) * 99.989998f;
                m_state.m_1E8 = m_state.m_pos.z + (dz / len) * 99.989998f;
                if (m_473C > 0)
                {
                    if (m_4744)
                    {
                        operator delete(m_4744);
                        m_4744 = 0;
                    }
                }
                m_473C = 0;
                m_state.m_enemyId = (dword)-1;
            }
        }
        if (!player->m_ship.m_hullCur)
        {
            if ((byte)player->m_state & 2)
                player->m_unk_08C = (dword)ownerPlayer;
            Sink(player);
        }
        float minCrew = (float)player->m_ship.m_crewMax * 0.1f;
        if ((double)player->m_ship.m_crewCur < (double)minCrew)
            player->m_ship.m_crewCur = (int)minCrew;
        if (player->m_ship.m_crewCur < 1)
            player->m_ship.m_crewCur = 1;

        int hitIndex = 0;
        while (hitIndex < m_entryCount)
        {
            SHIP_ENTRY * e = &m_entries[hitIndex];
            if (hitIndex != 1 && e->m_entityId == (int)sender &&
                e->m_type == 200)
                break;
            ++hitIndex;
        }
        if (hitIndex < m_entryCount)
        {
            SHIP_ENTRY * hitEntry = &m_entries[hitIndex];
            hitEntry->m_field_14++;
            if ((int)hitEntry->m_field_14 >= player->m_ship.m_hullMax / 20)
            {
                SHIP_ENTITY * target = (SHIP_ENTITY *)(dword)m_api->s40(
                    sender);
                dword fallId = m_api->s35(aFall, 2, 0);
                SHIP_ENTITY * fall = (SHIP_ENTITY *)(dword)m_api->s40(
                    fallId);
                if (fall)
                {
                    fall->m_destX = target->m_matrix.m30;
                    fall->m_destY = target->m_matrix.m31;
                    fall->m_destZ = target->m_matrix.m32;
                    fall->m_destA = target->m_ax;
                    fall->m_destB = target->m_ay;
                    fall->m_destC = target->m_az;
                    m_service3->s01(aMastFall, &m_state.m_pos, 0);
                    HitEffect(fall->m_destX, fall->m_destY, fall->m_destZ, 1);

                    float dx = fall->m_destX - v381;
                    float dz = fall->m_destZ - v383;
                    float len = (float)sqrt(dx * dx + dz * dz + 1.0f);
                    float nx = dx / len;
                    float ny = -1.0f / len;
                    float nz = dz / len;
                    float cx = v374 * ny - v373 * nz;
                    float cy = v372 * nz - v374 * nx;
                    float cz = v373 * nx - v372 * ny;
                    float v335 = m_matrix.m20 * m_state.m_speed.z;
                    float off = m_matrix.m00 * 0.03f;
                    if (v372 <= 0.0f)
                        v335 += off;
                    else
                        v335 -= off;
                    float v337 = m_matrix.m22 * m_state.m_speed.z;
                    off = m_matrix.m02 * 0.03f;
                    if (v374 <= 0.0f)
                        v337 += off;
                    else
                        v337 -= off;
                    float v39 = (cz <= 0.0f) ? -0.001f : 0.001f;
                    m_api->s46(14, fall->m_field_04, 0, aLfffffff_0, 260,
                               (double)v335, 0.18500824, (double)v337,
                               0.0, 0.0, (double)v39, 0.5);
                    m_api->s82(target->m_field_04);
                    m_api->s81(target->m_field_04, fall->m_field_04);
                    target->m_field_0C = 0x812;
                    target->m_destX = 0.0f;
                    target->m_destY = 0.0f;
                    target->m_destZ = 0.0f;
                    target->m_destA = 0.0f;
                    target->m_destB = 0.0f;
                    target->m_destC = 0.0f;
                    fall->m_f110 = 0.0f;
                    fall->m_f114 = 0.0f;
                    fall->m_f118 = 0.0f;
                    fall->m_f11C = target->m_f11C;
                    fall->m_f120 = target->m_f120;
                    fall->m_f124 = target->m_f124;
                    hitEntry->m_entityId = -1;
                }
            }

            for (int kk = 0; kk < m_entryCount; ++kk)
            {
                if (kk == 1)
                    continue;
                SHIP_ENTRY * e = &m_entries[kk];
                if (e->m_type == 200 && e->m_subtype == 220)
                {
                    SHIP_ENTITY * ent =
                        (SHIP_ENTITY *)(dword)m_api->s40(e->m_entityId);
                    if (ent)
                    {
                        m_api->s46(65541, (dword)m_4774, 0, (char *)"l",
                                   ent->m_field_10);
                    }
                    m_api->s82(e->m_entityId);
                    m_api->s37(e->m_entityId);
                    e->m_entityId = -1;
                }
            }

            dword groupCount = 0;
            dword * ids = m_api->s85(sender, &groupCount);
            for (dword mm = 0; mm < groupCount; ++mm)
            {
                SHIP_PLAYER_HOLDER * ent =
                    (SHIP_PLAYER_HOLDER *)(dword)m_api->s40(ids[mm]);
                if (ent)
                {
                    for (int nn = 0; nn < m_entryCount; ++nn)
                    {
                        SHIP_ENTRY * e = &m_entries[nn];
                        if (e->m_entityId == (int)ids[mm])
                        {
                            if (e->m_type == 202)
                                m_api->s46(21, e->m_entityId, 0,
                                           (char *)"l", 4099);
                            e->m_entityId = -1;
                        }
                    }
                }
            }

            int subtype = hitEntry->m_subtype;
            if (subtype == 222 || subtype == 221)
            {
                for (int i1 = 0; i1 < m_entryCount; ++i1)
                {
                    SHIP_ENTRY * e = &m_entries[i1];
                    if (e->m_type == 202 && e->m_subtype == 5)
                        m_api->s46(21, e->m_entityId, 0, (char *)"l", 4099);
                }
            }
            if (subtype == 225 || subtype == 221)
            {
                for (int i2 = 0; i2 < m_entryCount; ++i2)
                {
                    SHIP_ENTRY * e = &m_entries[i2];
                    if (e->m_type == 202 && e->m_subtype == 7)
                        m_api->s46(21, e->m_entityId, 0, (char *)"l", 4099);
                }
            }
        }
        return 0;
    }
    if (msgType != 14)
        return 1;

    if (byte_1001D330 == 1)
    {
        SHIP_IDF idf;
        idf.Open(aResourceWorlds_1);
        double ranges[3];
        double mods[4];
        const char * s;
        for (int i = 0; i < 3; ++i)
        {
            s = idf.GetField(i, aFirerange);
            if (i == 1) s = idf.GetField(i, aFirerange_0);
            if (i == 2) s = idf.GetField(i, aFirerange_1);
            ranges[i] = strtod(s, 0);
        }
        s = idf.GetField(3, aFirerangeModif); mods[0] = strtod(s, 0);
        s = idf.GetField(4, aFirerangeModif_0); mods[1] = strtod(s, 0);
        s = idf.GetField(5, aFirerangeModif_1); mods[2] = strtod(s, 0);
        s = idf.GetField(6, aFirerangeModif_2); mods[3] = strtod(s, 0);
        idf.Close();
        byte_1001D330 = 0;
        for (int i2 = 0; i2 < 4; ++i2)
        {
            for (int i3 = 0; i3 < 4; ++i3)
            {
                double v365 = mods[i3] * ranges[i2];
                double cs = cos(-5.8f);
                double sn = sin(-5.8f);
                double denom = 9.8000002 / (v365 * v365);
                double num = sqrt(sn * sn + (cs * cs * 0.98000002) /
                                  (v365 * v365) + sn * cs * (sn * cs));
                flt_1001E844[4 * i2 + i3] = (float)((num) / denom);
            }
        }
    }

    m_state.m_speed.z = msg->payload[0].f;
    if (m_state.m_speed.z == 0.0f)
        m_state.m_sailLevel = 0;
    else if (m_state.m_speed.z >= 0.1f)
        m_state.m_sailLevel = 2;
    else
        m_state.m_sailLevel = 1;
    m_state.m_sailState = (float)m_state.m_sailLevel * 0.5f;
    LoadDef();
    float vol = m_boxX * m_boxY * m_boxZ;
    float r = (float)sqrt((double)vol);
    m_state.m_14 = r;
    if (r < 0.12f)
        m_state.m_14 = 0.12f;
    {
        SHIP_DEF_VALUE v;
        v.d = (dword)dword_1001E834;
        m_47D0 = v.f;
    }
    if (!m_player)
        return 1;
    SHIP_IDF ships;
    ships.Open(aResourceWorlds_2);
    int rec = ships.FindRecord(String1, m_player->m_ship.m_model);
    if (rec == -1)
    {
        ships.Close();
        return 1;
    }
    const char * s = ships.GetField(rec, aSpeedrate);
    double v72 = 0.0027999999 / strtod(s, 0) * 33.0;
    m_state.m_08 = (float)v72;
    m_state.m_0C = (float)(v72 * 4.0);
    s = ships.GetField(rec, aTurnrate);
    m_state.m_10 = (float)(9.0 / strtod(s, 0));
    s = ships.GetField(rec, aCapacity);
    m_state.m_1CC = strtol(s, 0, 0);
    int stat = m_player->GetStat(2);
    float crewStat = (float)stat;
    if (((byte)m_player->m_unk_4B0[1] & 3) != 0)
        crewStat += 4.0f;
    double v73 = (double)m_player->m_profile.m_monthCount * 0.30000001 +
                 (double)crewStat * 0.69999999;
    float v358 = (float)((v73 - 1.0) * 0.021739131 + 0.80000001);
    m_48B0 = m_state.m_08 / v358;
    m_48B4 = m_state.m_0C / v358;
    m_48B8 = m_state.m_10 / v358;
    ships.Close();
    return 1;
}

void SHIP::OnWave(float value)
{
    CVECTOR pos(m_state.m_pos.x, m_state.m_pos.y, m_state.m_pos.z);
    if (!m_player || !m_player->m_ship.m_hullCur)
        return;

    dword id = m_api->s42(aShip, 0);
    while (id != (dword)-1)
    {
        if (id != m_id)
        {
            SHIP_PLAYER_HOLDER * holder =
                (SHIP_PLAYER_HOLDER *)(dword)m_api->s40(id);
            if (holder && holder->m_player)
            {
                SHIP_ENTITY * other = (SHIP_ENTITY *)holder;
                CVECTOR delta(other->m_matrix.m30 - pos.x,
                              other->m_matrix.m31 - pos.y,
                              other->m_matrix.m32 - pos.z);
                float d2 = delta.LengthSq();
                float radius = m_134 + other->m_134;
                if (d2 < radius * radius && d2 > 0.0001f)
                {
                    float d = (float)sqrt(d2);
                    CVECTOR n;
                    VecDivide(&n, &delta, d);
                    float pen = radius - d;
                    m_state.m_pos.x -= n.x * pen * 0.5f;
                    m_state.m_pos.y -= n.y * pen * 0.5f;
                    m_state.m_pos.z -= n.z * pen * 0.5f;
                    m_state.m_speed.x -= n.x * value;
                    m_state.m_speed.z -= n.z * value;
                }
            }
        }
        id = m_api->s43();
    }
}
