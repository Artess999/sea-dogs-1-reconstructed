#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "FORT_CANNON.h"

extern char g_default[28];

static char g_coordinator1[12] = "coordinator";
static char g_coordinator2[12] = "coordinator";
static char g_cannoball[10] = "cannoball";
static char g_explosionX1[12] = "explosion_x";
static char g_explosionX2[12] = "explosion_x";
static char g_island[7] = "island";
static char g_ballistic[10] = "ballistic";
static char g_fmtL[4] = "l";
static char g_lFffFfFF[13] = "l_fff_ff_f_f";
static char g_canclouds[10] = "canclouds";
static char g_ffffff[7] = "ffffff";
static char g_fgun[5] = "fgun";
static char g_messageTerminal[17] = "message_terminal";
static char g_s1[2] = "s";
static char g_fffff1[6] = "fffff";
static char g_fboom[6] = "fboom";
static char g_fortcannonDestroyed[21] = "fortcannon_destroyed";
static char g_s2[2] = "s";
static char g_fortExp1000[14] = "fort_exp_1000";
static char g_s3[2] = "s";
static char g_s4[2] = "s";
static char g_fffff2[6] = "fffff";
static char g_killboom[9] = "killboom";
static char g_fortDestroyed[15] = "fort_destroyed";
static char g_s5[2] = "s";
static char g_fortExp20000[15] = "fort_exp_20000";
static char g_s6[2] = "s";

float g_aimCos = (float)cos(0.6f);

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new FORT_CANNON;
}

FORT_CANNON::FORT_CANNON()
{
    m_170 = 0;
    m_4A5C = 0;
    m_path = 0;
}

FORT_CANNON::~FORT_CANNON()
{
    delete m_path;
}

dword FORT_CANNON::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service2 = (SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_service2)
        return 0;

    m_service3 = (SERVICE *)m_api->v59(m_api->v50(), 3);
    if (!m_service3)
        return 0;

    for (int i = 0; i < 4; ++i)
        m_guns[i].m_service = m_service2;

    m_flags = 0x11;

    dword coordId = m_api->v42(g_coordinator2, g_coordinator1);
    FORT_CANNON_ENTITY * coord = 0;
    if ((int)coordId >= 0)
        coord = (FORT_CANNON_ENTITY *)m_api->v40(coordId);
    if (coord)
        m_158 = ((FORT_CANNON_COORDINATOR *)coord)->GetFloat(5) * 0.5f;
    else
        m_158 = 4.9f;

    m_228 = 0;
    m_shotCount = 0;
    strcpy(m_name, g_cannoball);
    m_api->v64(1, m_id, 1, 15, 4);
    m_api->v64(1, m_id, 2, 15, 4);

    for (int j = 0; j < 256; ++j)
    {
        m_targets[j].id = (dword)-1;
        m_targets[j].entity = 0;
    }

    m_targetCount = 0;
    int count = m_api->v38();
    for (int k = 0; k < count; ++k)
    {
        FORT_CANNON_GUN_INFO * info = (FORT_CANNON_GUN_INFO *)m_api->v39(k);
        if (info && (info->flags & 4))
            AddTarget(info->id);
    }

    m_4A54 = 16000;
    if (m_50)
    {
        m_4A54 = (int)((1.0 - (double)m_50->GetValue(4) *
                        0.05555555555555555) * (double)m_4A54);
    }
    if (m_4A54 < 5000)
        m_4A54 = 5000;
    m_4A58 = (int)(m_4A54 * 0.2f);

    m_15C = 0;
    m_16C = (long)m_api->v42(g_explosionX1, 0);
    if (m_16C == -1)
        m_16C = (long)m_api->v35(g_explosionX2, 45, 0);

    FORT_CANNON_GAMEINFO * game = (FORT_CANNON_GAMEINFO *)m_api->v31();
    if (!game)
        return 0;

    m_path = new FORT_CANNON_PATH(&g_default[8], &g_default[4], game->name);
    return m_path != 0;
}

dword FORT_CANNON::Realize(dword delta)
{
    if (m_4A5C)
        return 0;
    if (!m_228)
    {
        m_228 = 1;
        return 0;
    }

    for (int i = 0; i < 4; ++i)
        m_guns[i].Update(delta);

    if (!m_15C && m_50)
    {
        m_api->v46(7906, m_34, m_id, 0);
        m_15C = 1;
        m_50->m_520 = 1.0f;
    }

    for (int j = 0; j < m_shotCount; ++j)
    {
        m_shots[j].m_timer -= (int)delta;
        if (m_shots[j].m_timer <= 0)
        {
            m_shots[j].m_timer = 0;
            float pos[3];
            if (SelectTarget(j, pos))
                FireShot(j, pos);
        }
    }
    return 0;
}

dword FORT_CANNON::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;
    dword type = head.type;
    FORT_CANNON_PAYLOAD * payload =
        (FORT_CANNON_PAYLOAD *)&message->reserved;
    switch (type)
    {
    case 0x0E:
    {
        FORT_CANNON_PAYLOAD_0E * msg = &payload->m0E;
        FORT_CANNON_VEC3 pos = msg->pos;
        dword extra = msg->m_14;
        FORT_CANNON_VEC3 angles = msg->angles;
        if (!m_50)
            m_4A5C = 1;
        SpawnShot(pos, angles, extra);
        m_4A60 = 13.5f;
        if (m_50)
        {
            m_4A60 = 13.5f;
            return 1;
        }
        break;
    }
    case 0x15:
    {
        switch ((int)head.command)
        {
        case 1:
            AddTarget(payload->m0E.argument);
            return 1;
        case 2:
        {
            dword id = payload->m0E.argument;
            int count = m_targetCount;
            if (count > 0)
            {
                for (int i = 0; i < count; ++i)
                {
                    if (m_targets[i].id == id)
                    {
                        m_targets[i] = m_targets[count - 1];
                        if (i == count - 1)
                            m_targets[i].id = (dword)-1;
                        --m_targetCount;
                        break;
                    }
                }
            }
            return 1;
        }
        default:
            break;
        }
        break;
    }
    case 0x200:
    {
        FORT_CANNON_PAYLOAD_200 * msg = &payload->m200;
        float damage = msg->damage;
        FORT_CANNON_VEC3 pos = msg->pos;
        dword a6 = msg->m_18;
        dword a7 = msg->m_14;
        FORT_CANNON_GAMEINFO * game = (FORT_CANNON_GAMEINFO *)m_api->v31();
        if (game)
        {
            if (game->flags & 4)
                damage = damage + damage;
            else if (game->flags & 8)
                damage = damage * 1.5f;
        }
        ApplyDamage(damage, pos, a6, a7);
        return 1;
    }
    case 0x7D3:
        m_228 = 1;
        return 1;
    case 0x3000:
        DistributeShots();
        return 1;
    case 0x3001:
    {
        if (m_50)
            memset(m_50->m_14C, 0, sizeof(m_50->m_14C));
        for (int i = 0; i < 128; ++i)
            m_shots[i].m_health = 1.0f;
        return 1;
    }
    case 0xCA00:
    {
        *payload->mCA00.out = &m_shots[0];
        return m_shotCount;
    }
    case 0xCACC:
    {
        FORT_CANNON_ENTITY * e = (FORT_CANNON_ENTITY *)m_api->v40(head.command);
        if (e)
        {
            FORT_CANNON_DATA * logic = e->m_50;
            FORT_CANNON_DATA * self = m_50;
            if (!logic || !self)
                return 0;
            int own = self->m_1C8;
            if (own != -1 && logic->m_1C8 != own)
                return 0;
        }
        break;
    }
    case 0xECEC:
    {
        if (!m_api->v40(head.command))
            break;
        if (!m_50)
            break;
        int count = m_shotCount;
        for (int i = 0; i < count; ++i)
        {
            m_shots[i].m_timer = m_4A54;
            m_shots[i].m_health = 1.0f;
        }
        m_api->v46(7906, m_34, m_id, 0);
        break;
    }
    default:
        break;
    }
    return 1;
}

dword FORT_CANNON::AddTarget(dword id)
{
    if (m_targetCount >= 256)
        return 0;
    if (id == m_id)
        return 0;

    FORT_CANNON_ENTITY * entity = (FORT_CANNON_ENTITY *)m_api->v40(id);
    if (!entity)
        return 0;

    int count = m_targetCount;
    for (int i = 0; i < count; ++i)
    {
        if (m_targets[i].id == id)
            return 1;
    }

    m_targets[count].id = id;
    m_targets[count].entity = entity;
    ++m_targetCount;
    return 1;
}

void FORT_CANNON::DistributeShots()
{
    FORT_CANNON_DATA * data = m_50;
    if (data)
    {
        int zeroTargets = 0;
        for (int i = 0; i < 16; ++i)
        {
            if (data->targets[i] == 0)
                ++zeroTargets;
        }

        int shots = (m_shotCount * zeroTargets) >> 4;
        while (shots)
        {
            char any = 0;
            int j = 0;
            if (m_shotCount <= 0)
                break;
            do
            {
                if (!shots)
                    break;
                char * cell = &data->m_14C[j >> 2];
                char shift = (char)(2 * (j & 3));
                any |= ((*cell >> shift) & 3) != 0;
                if (((*cell >> shift) & 3) != 0)
                {
                    if (rand() & 3)
                    {
                        m_shots[j].m_health = 1.0f;
                        --shots;
                        *cell &= (char)~(3 << shift);
                    }
                }
                ++j;
            }
            while (j < m_shotCount);
            if (!any)
                break;
        }
    }
}

dword FORT_CANNON::SpawnShot(FORT_CANNON_VEC3 pos, FORT_CANNON_VEC3 angles,
                             dword extra)
{
    (void)extra;
    if (m_shotCount >= 128)
        return 0;

    m_shots[m_shotCount].m_timer = 0;
    m_service2->v37(m_id);

    m_shots[m_shotCount].pos.x =
        m_matrix[0] * pos.x + m_matrix[4] * pos.y + m_matrix[8] * pos.z +
        m_matrix[12];
    m_shots[m_shotCount].pos.y =
        m_matrix[1] * pos.x + m_matrix[5] * pos.y + m_matrix[9] * pos.z +
        m_matrix[13];
    m_shots[m_shotCount].pos.z =
        m_matrix[2] * pos.x + m_matrix[6] * pos.y + m_matrix[10] * pos.z +
        m_matrix[14];
    m_shots[m_shotCount].m_0C = m_104[0] + angles.x;
    m_shots[m_shotCount].m_10 = m_104[1] + angles.y;
    m_shots[m_shotCount].m_14 = m_104[2] + angles.z;
    m_shots[m_shotCount].m_sin = (float)sin(m_shots[m_shotCount].m_10);
    m_shots[m_shotCount].m_cos = (float)cos(m_shots[m_shotCount].m_10);

    if (m_50)
    {
        int shift = 2 * (m_shotCount & 3);
        int value = (~(m_50->m_14C[m_shotCount >> 2] >> shift)) & 3;
        m_shots[m_shotCount].m_health = (float)value * 0.33333334f;
        m_50->m_7C4 = m_shotCount;
    }
    else
    {
        m_shots[m_shotCount].m_health = 0.0f;
    }

    FORT_CANNON_VEC3 pointA = m_shots[m_shotCount].pos;

    dword targetPair[2];
    targetPair[0] = (dword)m_api->v42(g_island, 0);
    targetPair[1] = (dword)-1;

    FORT_CANNON_VEC3 pointB;
    float normal[3];
    float angle = m_shots[m_shotCount].m_10 - 0.6f;
    for (int i = 0; i < 16; ++i)
    {
        pointB.y = 0.0f;
        pointB.x = (float)sin(angle) * 15.0f + pointA.x;
        pointB.z = (float)cos(angle) * 15.0f + pointA.z;
        float fraction = m_service2->v32(&pointA.x, &pointB.x,
                                         &angles.x, &angles.x, &angles.x,
                                         normal, 1, targetPair);
        if (fraction > 1.0f || fraction < 0.01f)
            fraction = 1.0f;
        m_shots[m_shotCount].m_heights[i] = fraction * 15.0f;
        angle += 0.080000006f;
    }

    ++m_shotCount;
    return 1;
}

void FORT_CANNON::FireShot(int index, float * target)
{
    if (m_shots[index].m_health != 0.0f)
    {
        float sx = m_shots[index].pos.x;
        float sy = m_shots[index].pos.y;
        float sz = m_shots[index].pos.z;
        float dist = (float)sqrt(
            (sz - target[2]) * (sz - target[2]) +
            (sx - target[0]) * (sx - target[0]));
        if (dist > 0.0f)
        {
            int kind = 2;
            float spread = 0.1f;
            float speed = (float)(rand() + rand() - 0x8000) * 1.5258789e-5f;
            speed = (speed * spread + 1.0f) * 15.0f;
            if (m_50)
            {
                float k = (float)m_50->GetValue(3) * 0.11111111f;
                k = k * 0.2f + 0.8f;
                speed = k * speed;
                spread = k * 0.1f;
            }

            if (dist < 12.0f)
                kind = 0;
            if (dist < 6.0f)
                kind = 3;
            if (dist < 2.0f)
                kind = 1;

            float v9 = dist * m_158 / (speed * speed);
            float disc =
                1.0f - ((target[1] - sy) / dist + v9) * v9 * 4.0f;
            if (disc >= 0.0f)
            {
                float yawOffset = (float)atan2(
                    (1.0f - (float)sqrt(disc)) / (v9 + v9), 1.0f);
                float pitch = (float)asin(
                    ((sx - target[0]) * m_shots[index].m_cos -
                     (sz - target[2]) * m_shots[index].m_sin) / dist);
                if (pitch > 0.45f)
                    pitch = 0.45f;
                else if (pitch < -0.45f)
                    pitch = -0.45f;
                float aim = m_shots[index].m_10 - pitch;

                if (yawOffset < -0.2f)
                {
                    yawOffset = -0.2f;
                    kind = (rand() & 1) == 0 ? 3 : 1;
                }

                float v47 =
                    ((float)(rand() + rand() - 0x8000) * 1.5258789e-5f *
                     spread + 1.0f) * yawOffset;
                float v48 =
                    ((float)(rand() + rand() - 0x8000) * 1.5258789e-5f *
                     spread + 1.0f) * aim;

                dword ballisticId = m_api->v35(g_ballistic, (dword)-1, 0);
                m_api->v46(0xBABA, ballisticId, m_id, g_fmtL, kind);
                m_api->v46(0x0E, ballisticId, m_id, g_lFffFfFF,
                           m_34, sx, sy, sz, v47, v48, speed, m_4A60);
                m_shots[index].m_timer =
                    m_4A54 - (int)((float)(m_4A58 * rand()) * 3.0518509e-5f +
                                   (float)m_4A58 * -0.5f);

                dword cloudId = m_api->v35(g_canclouds, 40, 0);
                m_api->v46(0x0E, cloudId, 0, g_ffffff,
                           sx, sy, sz, m_shots[index].m_0C,
                           m_shots[index].m_10, m_shots[index].m_14);

                float s0 = (float)sin(m_shots[index].m_0C);
                float s1 = (float)sin(m_shots[index].m_10);
                float c0 = (float)cos(m_shots[index].m_0C);
                float c1 = (float)cos(m_shots[index].m_10);
                int best = -1;
                int minTimer = 0x7FFFFFFF;
                for (int i = 0; i < 4; ++i)
                {
                    if (m_guns[i].m_timer < minTimer)
                    {
                        minTimer = m_guns[i].m_timer;
                        best = i;
                    }
                }
                if (best >= 0)
                {
                    m_guns[best].Launch(sx, sy, sz, c0 * s1, s0, c1 * c0);
                }
                float pos[3];
                pos[0] = m_shots[index].pos.x;
                pos[1] = m_shots[index].pos.y;
                pos[2] = m_shots[index].pos.z;
                m_service3->v01(g_fgun, pos, 0);
            }
        }
    }
}

int FORT_CANNON::SelectTarget(int index, float * out)
{
    if (!m_4A5C)
    {
        if (m_shots[index].m_health != 0.0f)
        {
            if (m_50)
            {
                if (m_50->m_1C8 != -1)
                {
                    FORT_CANNON_VEC3 shotPos = m_shots[index].pos;
                    int candidateCount = 0;
                    if (m_targetCount > 0)
                    {
                        FORT_CANNON_TARGET ** candidateSlot = m_candidates;
                        int i = 0;
                        do
                        {
                            if (i >= 256)
                                break;
                            FORT_CANNON_TARGET * t = &m_targets[i];
                            t->entity = (FORT_CANNON_ENTITY *)m_api->v40(t->id);
                            if (t->entity)
                            {
                                FORT_CANNON_DATA * logic = t->entity->m_50;
                                if (logic)
                                {
                                    if (!m_170 && logic->m_1C4 == 1)
                                        m_170 = logic;
                                    if (logic->m_AC & 2)
                                    {
                                        float dx = t->entity->m_x - shotPos.x;
                                        float dz = t->entity->m_z - shotPos.z;
                                        float d2 = dz * dz + dx * dx;
                                        if (d2 <= 225.0f && d2 != 0.0f)
                                        {
                                            float dist = (float)sqrt(d2);
                                            float dot =
                                                (dz * m_shots[index].m_cos +
                                                 dx * m_shots[index].m_sin) /
                                                dist;
                                            if (fabs(dot) >= g_aimCos)
                                            {
                                                t->dist = dist;
                                                float angle =
                                                    (float)acos(dot);
                                                if (dz * m_shots[index].
                                                        m_sin -
                                                    dx * m_shots[index].
                                                        m_cos >= 0.0)
                                                    angle = -angle;
                                                float f = (angle + 0.6f) *
                                                          12.499999f;
                                                int idx = (int)f;
                                                float frac = f - idx;
                                                if (idx >= 0 && idx < 16)
                                                {
                                                    float h =
                                                        m_shots[index].
                                                            m_heights[idx];
                                                    if (++idx < 16)
                                                        h = h + (h -
                                                            m_shots[index].
                                                                m_heights[
                                                                    idx]) *
                                                            frac;
                                                    if (h >= t->dist)
                                                    {
                                                        float k = 1.0f /
                                                            (1.0f - g_aimCos);
                                                        *candidateSlot = t;
                                                        ++candidateSlot;
                                                        ++candidateCount;
                                                        t->score = k *
                                                            (dot - g_aimCos) +
                                                            0.5f;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            ++i;
                        }
                        while (i < m_targetCount);
                    }
                    if (candidateCount > 0)
                    {
                        int ownIndex = m_50->m_1C8;
                        int * fortTypes = m_170->m_90;
                        int kept = 0;
                        for (int k = 0; k < candidateCount; ++k)
                        {
                            FORT_CANNON_TARGET * t = m_candidates[k];
                            int targetIndex =
                                t->entity->m_50->m_1C8;
                            if (targetIndex == ownIndex ||
                                (fortTypes[ownIndex] != 2 &&
                                 targetIndex != 1))
                            {
                                FORT_CANNON_TARGET * tmp =
                                    m_candidates[kept];
                                m_candidates[kept] = t;
                                m_candidates[k] = tmp;
                                ++kept;
                            }
                        }
                        if (kept < candidateCount)
                        {
                            if (kept == candidateCount - 1)
                            {
                                FORT_CANNON_ENTITY * e =
                                    m_candidates[kept]->entity;
                                out[0] = e->m_x;
                                out[1] = e->m_y;
                                out[2] = e->m_z;
                                return 1;
                            }
                            if (kept != 0)
                            {
                                float minDist = 225.0f;
                                for (int m1 = 0; m1 < kept; ++m1)
                                {
                                    if (minDist > m_candidates[m1]->dist)
                                        minDist = m_candidates[m1]->dist;
                                }
                                for (int m2 = kept; m2 < candidateCount;
                                     ++m2)
                                {
                                    FORT_CANNON_TARGET * t =
                                        m_candidates[m2];
                                    if (minDist <= t->dist)
                                        t->score = t->score * 0.8f;
                                    else
                                        t->score = t->score * 1.3f;
                                    float closest = 225.0f;
                                    FORT_CANNON_ENTITY * e1 = t->entity;
                                    for (int j2 = 0; j2 < kept; ++j2)
                                    {
                                        FORT_CANNON_ENTITY * e2 =
                                            m_candidates[j2]->entity;
                                        float ddx = e2->m_x - e1->m_x;
                                        float ddz = e2->m_z - e1->m_z;
                                        float val = ddx * ddx + ddz * ddz -
                                            (e2->m_134 + e1->m_134);
                                        if (val < closest)
                                            closest = val;
                                    }
                                    t->score = closest * t->score;
                                    float dd = 4.0f - t->dist;
                                    t->score = 10.0f /
                                        (dd * dd + 0.01f) * t->score;
                                }
                                int best = kept;
                                for (int m3 = kept + 1; m3 < candidateCount;
                                     ++m3)
                                {
                                    if (m_candidates[best]->score <
                                        m_candidates[m3]->score)
                                        best = m3;
                                }
                                FORT_CANNON_ENTITY * e =
                                    m_candidates[best]->entity;
                                out[0] = e->m_x;
                                out[1] = e->m_120 * 0.1f + e->m_114 +
                                         e->m_y;
                                out[2] = e->m_z;
                                return 1;
                            }
                            float bestDiff = 225.0f;
                            int best = -1;
                            for (int m4 = 0; m4 < candidateCount; ++m4)
                            {
                                float diff = (float)fabs(
                                    4.0f - m_candidates[m4]->dist);
                                if (diff < bestDiff)
                                {
                                    bestDiff = diff;
                                    best = m4;
                                }
                            }
                            if (best >= 0)
                            {
                                FORT_CANNON_ENTITY * e =
                                    m_candidates[best]->entity;
                                out[0] = e->m_x;
                                out[1] = e->m_y;
                                out[2] = e->m_z;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

void FORT_CANNON::ApplyDamage(float damage, FORT_CANNON_VEC3 pos,
                              dword a6, dword a7)
{
    if (m_4A5C)
        return;

    dword messageTerminalId = m_api->v42(g_messageTerminal, 0);
    const char * msg = 0;
    FORT_CANNON_ENTITY * entity = (FORT_CANNON_ENTITY *)m_api->v40(a7);
    FORT_CANNON_DATA * targetLogic = 0;
    if (entity)
        targetLogic = entity->m_50;

    float damageTotal = 0.0f;
    float healthTotal = 0.0f;
    for (int i = 0; i < m_shotCount; ++i)
    {
        if (m_shots[i].m_health != 0.0f)
        {
            float dx = pos.x - m_shots[i].pos.x;
            float dz = pos.z - m_shots[i].pos.z;
            float d2 = dx * dx + dz * dz;
            float falloff;
            if (d2 < 0.25f)
                falloff = (0.25f - d2) * 4.0f;
            else
                falloff = 0.0f;
            float dmg = falloff * (falloff * falloff) * damage;
            float newHealth = m_shots[i].m_health - dmg;
            m_shots[i].m_health = newHealth;
            damageTotal += dmg;
            if (newHealth <= 0.0f)
            {
                m_shots[i].m_health = 0.0f;
                m_api->v46(14, (dword)m_16C, 0, g_s1, 12,
                           (dword)&m_shots[i].pos.x);
                float sv = (float)sin(m_shots[i].m_10);
                float cv = (float)cos(m_shots[i].m_10);
                m_api->v46(61610, a6, m_id, g_fffff1,
                           m_shots[i].pos.x, m_shots[i].pos.y,
                           m_shots[i].pos.z, sv, cv);
                m_service3->v01(g_fboom, &pos.x, 0);

                float s0 = (float)sin(m_shots[i].m_0C);
                float s1 = (float)sin(m_shots[i].m_10);
                float c0 = (float)cos(m_shots[i].m_0C);
                float c1 = (float)cos(m_shots[i].m_10);
                float v49 = c1 * c0 * 0.1f;
                int best = -1;
                int minTimer = 0x7FFFFFFF;
                for (int g = 0; g < 4; ++g)
                {
                    if (m_guns[g].m_timer < minTimer)
                    {
                        minTimer = m_guns[g].m_timer;
                        best = g;
                    }
                }
                if (best >= 0)
                {
                    float v34 = c0 * s1 * 0.1f;
                    float py = m_shots[i].pos.y + 0.1f;
                    m_guns[best].Launch(m_shots[i].pos.x, py,
                                        m_shots[i].pos.z,
                                        v34, s0, v49);
                }

                if (!msg)
                {
                    const char * key =
                        m_path->GetKey(g_fortcannonDestroyed);
                    m_api->v46(14, messageTerminalId, 0, g_s2,
                               (dword)strlen(key) + 1, (dword)key);
                }
                if (targetLogic)
                    targetLogic->AddValue(1000);
                msg = m_path->GetKey(g_fortExp1000);
                m_api->v46(14, messageTerminalId, 0, g_s3,
                           (dword)strlen(msg) + 1, (dword)msg);
            }
            healthTotal += m_shots[i].m_health;
        }
    }

    if (targetLogic)
        targetLogic->AddValue((int)(damageTotal * 1000.0f));

    if ((float)m_shotCount * 0.3f > healthTotal)
    {
        m_4A5C = 1;
        if (targetLogic)
            targetLogic->AddValue(20000);
        for (int j = 0; j < m_shotCount; ++j)
            m_shots[j].m_health = 0.0f;
        m_api->v46(513, m_34, m_id, 0);
        if (healthTotal > 0.0f)
        {
            if (m_shotCount > 0)
            {
                for (int k = 0; k < 8; ++k)
                {
                    int r = rand() % m_shotCount;
                    m_api->v46(14, (dword)m_16C, 0, g_s4, 12,
                               (dword)&m_shots[r].pos.x);
                    float sv = (float)sin(m_shots[k].m_10);
                    float cv = (float)cos(m_shots[k].m_10);
                    m_api->v46(61610, a6, m_id, g_fffff2,
                               m_shots[k].pos.x, m_shots[k].pos.y,
                               m_shots[k].pos.z, sv, cv);
                }
            }
            m_service3->v01(g_killboom, &pos.x, 0);
        }
        healthTotal = 0.0f;
        const char * key1 = m_path->GetKey(g_fortDestroyed);
        m_api->v46(14, messageTerminalId, 0, g_s5,
                   (dword)strlen(key1) + 1, (dword)key1);
        const char * key2 = m_path->GetKey(g_fortExp20000);
        m_api->v46(14, messageTerminalId, 0, g_s6,
                   (dword)strlen(key2) + 1, (dword)key2);
    }

    if (m_50)
    {
        int shots = m_shotCount;
        if (shots != 0 && healthTotal > 0.0f)
            m_50->m_520 = (healthTotal - (float)shots * 0.3f) /
                          ((float)shots * 0.7f);
        else
            m_50->m_520 = 0.0f;
        for (int i = 0; i < shots; ++i)
        {
            char * cell = &m_50->m_14C[i >> 2];
            int shift = 2 * (i & 3);
            int v = (int)(m_shots[i].m_health * 3.0f);
            *cell = (char)((*cell & ~(3 << shift)) |
                           (((v ^ 3) & 0xFF) << shift));
        }
    }
}
