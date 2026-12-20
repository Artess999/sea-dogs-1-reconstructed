#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "MAN.h"

void MAN::Update(int delta)
{
    float v20 = 0.185f;
    if (m_22EE4)
        v20 = 0.32f;

    m_22EF4 = 100.0f;
    m_22EF8 = 100.0f;
    m_22E7C = 0;
    m_22E80 = 0;
    m_22E84 = 0;
    m_22E8C = 0;
    m_22E54 = 0.0f;
    m_22E58 = 0.0f;
    m_22E5C[0] = 0;
    m_22E5C[1] = 0;
    m_22E5C[2] = 0;
    m_22E5C[3] = 0;
    m_22E5C[4] = 0;
    m_22E5C[5] = 0;
    m_22E5C[6] = 0;
    m_22E5C[7] = 0;

    int id = (int)m_api->v42("zombi", 0);
    while (id >= 0)
    {
        MAN_ENTITY_OBJ *obj = (MAN_ENTITY_OBJ *)m_api->v40((dword)id);
        float dx = m_value[0] - obj->x;
        float dz = m_value[2] - obj->z;
        float dist = (float)sqrt(dz * dz + dx * dx);
        if (dist < 0.42f)
        {
            float v7 = obj->x - m_value[0];
            float v8 = obj->z - m_value[2];
            double v9 = cos(m_value[4]);
            double v10 = sin(m_value[4]);
            float v21 = (float)(v7 * v10 + v8 * v9);
            double v11 = v7 * v9 - v8 * v10;

            if (v21 < 0.0f && m_22C7C <= 0.0f)
            {
                m_22C7C = 0.0f;
                m_22CA1 = 0;
                m_22F00 = 0;
            }
            if (v21 > 0.0f)
            {
                if (fabs(v11) < 0.25)
                {
                    if (m_22C7C > 0.0f)
                    {
                        m_22E84 = 1;
                        m_22E58 = 1.0f;
                        m_22E54 = 1.0f;
                        m_22E8C = 1;
                        m_22C9F = 0;
                        m_22CB8 = 0;
                        m_22C7C = 0.0f;
                    }
                    srand((unsigned int)GetTickCount());
                    if (!m_22D84)
                        m_22D84 = rand() % 10 + 3;
                    if (m_22E4C)
                        m_api->v46(0x2398, (dword)id, 0, 0);
                }
                else
                {
                    if (v11 < 0.0f)
                    {
                        m_22E80 = 1;
                        m_22E8C = 1;
                    }
                    if (v11 > 0.0f)
                    {
                        m_22E7C = 1;
                        m_22E8C = 1;
                    }
                }
            }
        }
        id = (int)m_api->v43();
    }

    MAN_ENTITY_OBJ *model = m_model;
    double sn = sin(model->angle);
    float v25 = (float)(sn * 0.09099999815225601);
    double cs = cos(model->angle);
    float v22 = (float)(cs * 0.09099999815225601);

    float v26 = (float)(sin(model->angle + 2.0943952f) * v20) + model->x + v25;
    m_positions[0] = v26;
    float v23 = model->y + 0.3f;
    m_positions[1] = v23;
    m_positions[10] = v23;
    m_positions[4] = v23;
    m_positions[13] = v23;
    m_positions[16] = v23;
    float v27 = (float)(cos(model->angle + 2.0943952f) * v20) + v22 + model->z;
    m_positions[2] = v27;
    float v28 = (float)(sin(model->angle - 1.5707964f - 0.52359879f) * v20) + model->x + v25;
    m_positions[9] = v28;
    float v29 = (float)(cos(model->angle - 1.5707964f - 0.52359879f) * v20) + v22 + model->z;
    m_positions[11] = v29;

    float v17 = (float)(sn * v20);
    m_positions[3] = v26 + v17;
    float v31 = (float)(cs * v20);
    m_positions[5] = v27 + v31;
    m_positions[12] = v28 + v17;
    m_positions[14] = v29 + v31;
    m_positions[15] = m_value[0] + v25 + v17;
    m_positions[17] = m_value[2] + v22 + v31;

    m_positions[19] = v23;
    m_positions[18] = (float)(sin(model->angle + 3.1415927f) * (v20 + v20)) + m_value[0] + v25;
    m_positions[20] = (float)(cos(model->angle + 3.1415927f) * (v20 + v20)) + m_value[2] + v22;

    if (m_22C7C * 100.0f > 0.0f)
    {
        if (m_22E80)
            model->angle += 0.062831856f;
        if (m_22E7C)
            model->angle -= 0.062831856f;
    }
}

void MAN::CheckCollision()
{
    float v51[3];
    float v53, v54, v55;
    float v56;
    float v57, v58;
    int v59 = 0;
    float v60;
    dword v61[2];
    float v62[3];
    float v63[3];
    float v64[3];
    float v65[3];
    float v66;
    float v67[3];
    float v68[3];
    int v2 = 0;
    int v26 = 1;

    v61[1] = (dword)-1;
    v61[0] = m_22C54;

    v51[0] = m_model->x;
    v51[1] = 0.3f;
    v51[2] = m_model->z;

    v67[0] = sin(m_model->angle) * 0.2849999964237213 + v51[0];
    v67[1] = 0.3f;
    v67[2] = cos(m_model->angle) * 0.2849999964237213 + v51[2];

    v65[0] = v51[0] - sin(m_model->angle) * 0.2749999985098839;
    v65[1] = 0.3f;
    v65[2] = v51[2] - cos(m_model->angle) * 0.2749999985098839;

    v68[0] = sin(1.5707964f + m_model->angle) * 0.375 + v51[0];
    v68[1] = 0.3f;
    v68[2] = cos(1.5707964f + m_model->angle) * 0.375 + v51[2];

    v62[0] = sin(0.78539819f + m_model->angle) * 0.39499999955296516 + v51[0];
    v62[1] = 0.3f;
    v62[2] = cos(0.78539819f + m_model->angle) * 0.39499999955296516 + v51[2];

    v63[0] = sin(m_model->angle - 1.5707964f) * 0.375 + v51[0];
    v63[1] = 0.3f;
    v63[2] = cos(m_model->angle - 1.5707964f) * 0.375 + v51[2];

    v64[0] = sin(m_model->angle - 0.78539819f) * 0.39499999955296516 + v51[0];
    v64[1] = 0.3f;
    v64[2] = cos(m_model->angle - 0.78539819f) * 0.39499999955296516 + v51[2];

    v60 = m_service2->v32(v51, v68, &m_22D5C, &m_22D5C, &m_22D5C, m_22D50, 1, v61);
    v54 = m_service2->v32(v51, v62, &m_22D5C, &m_22D5C, &m_22D5C, m_22D50, 1, v61);
    v58 = m_service2->v32(v65, v67, &m_22D5C, &m_22D5C, &m_22D5C, m_22D50, 1, v61);
    v57 = m_service2->v32(v51, v63, &m_22D5C, &m_22D5C, &m_22D5C, m_22D50, 1, v61);
    v53 = m_service2->v32(v51, v64, &m_22D5C, &m_22D5C, &m_22D5C, m_22D50, 1, v61);

    m_2332C = 0;

    if (v58 <= 1.0f)
    {
        if (v58 >= 0.5f || m_22C7C >= 0.0f)
            v26 = 1;
        else
        {
            v26 = 1;
            m_22C7C = 0.0f;
            m_2332C = 1;
        }
        if (v58 > 0.5f && m_22C7C > 0.0f)
        {
            m_22C7C = 0.0f;
            m_2332C = 1;
        }
    }
    else
        v26 = 1;

    if (v54 <= 1.0f && v53 <= 1.0f)
    {
        m_22C7C = 0.0f;
        m_2332C = 1;
        v59 = 1;
        v2 = 1;
    }
    if (v57 > 1.0f)
        v26 = 0;

    int v27 = (v60 <= 1.0f) + (v54 <= 1.0f) + v26 + (v53 <= 1.0f);
    if (v27 > 2)
        m_22C7C = 0.0f;

    if (v27 == 1)
    {
        if (v53 <= 1.0f)
        {
            float a = 0.78539819f + m_model->angle;
            v55 = sin(a) * 0.5;
            double v30 = cos(a) * 0.5;
            double v31 = sqrt(v30 * v30 + v55 * v55);
            v56 = v55 / v31;
            m_model->x = v56 * m_22C7C * 0.6f + m_model->x;
            m_model->z = (float)(v30 / v31) * m_22C7C * 0.6f + m_model->z;
            if (m_22C7C > 0.0f)
                m_model->angle += 0.062831856f;
            v59 = 1;
        }
        if (v54 <= 1.0f)
        {
            float a = m_model->angle - 0.78539819f;
            v55 = sin(a) * 0.5;
            double v30 = cos(a) * 0.5;
            double v31 = sqrt(v30 * v30 + v55 * v55);
            v56 = v55 / v31;
            m_model->x = v56 * m_22C7C * 0.6f + m_model->x;
            m_model->z = (float)(v30 / v31) * m_22C7C * 0.6f + m_model->z;
            if (m_22C7C > 0.0f)
                m_model->angle -= 0.062831856f;
            v2 = 1;
        }
    }

    if (v60 <= 1.0f && v54 <= 1.0f)
    {
        float v37 = 1.5707964f + m_model->angle;
        float v38 = v60 * 0.375f;
        v56 = sin(v37) * v38 + v51[0];
        float v39 = 0.78539819f + m_model->angle;
        double v40 = v54 * 0.395f;
        v66 = sin(v39) * v40 + v51[0];
        v55 = v66 - v56;
        double v41 = cos(v39) * v40 + v51[2] - (cos(v37) * v38 + v51[2]);
        double v42 = sqrt(v41 * v41 + v55 * v55);
        v55 = v55 / v42;
        m_model->x = v55 * m_22C7C + m_model->x;
        m_model->z = v41 / v42 * m_22C7C + m_model->z;
        if (m_22C7C > 0.0f)
            m_model->angle -= 0.052359879f;
        v2 = 1;
    }

    if (v57 > 1.0f || v53 > 1.0f)
    {
        if (!v59 && !v2)
        {
            m_model->x = sin(m_model->angle) * m_22C7C + m_model->x;
            m_model->z = cos(m_model->angle) * m_22C7C + m_model->z;
        }
    }
    else
    {
        float v44 = m_model->angle - 1.5707964f;
        float v45 = v57 * 0.375f;
        v56 = sin(v44) * v45 + v51[0];
        float v46 = m_model->angle - 0.78539819f;
        double v47 = v53 * 0.395f;
        v66 = sin(v46) * v47 + v51[0];
        v56 = v66 - v56;
        double v48 = cos(v46) * v47 + v51[2] - (cos(v44) * v45 + v51[2]);
        double v49 = sqrt(v48 * v48 + v56 * v56);
        v56 = v56 / v49;
        m_model->x = v56 * m_22C7C + m_model->x;
        m_model->z = v48 / v49 * m_22C7C + m_model->z;
        if (m_22C7C > 0.0f)
            m_model->angle += 0.052359879f;
    }
}

dword MAN::Realize(dword delta)
{
    if (m_22E94)
    {
        m_22ED0 = 0;
        m_22ED4 = 0;
    }
    if (m_22D64)
    {
        m_22C9F = 0;
        if (m_22E4C)
            m_22C9F = 1;
        float v76[3];
        v76[0] = m_value[0];
        v76[1] = m_value[1];
        v76[2] = m_value[2];
        m_22F04 += delta;
        dword flags = m_model->m_flags;
        if (m_22C74 == 0)
            flags &= ~0x1000;
        else
            flags |= 0x1000;
        m_model->m_flags = flags;
        m_22D8C += delta;
        m_22464 = delta + m_22CBC;
        dword period = m_22EFC + 40;
        m_22E50 = period;
        m_22CBC = m_22464 % period;

        dword v77 = 0;
        if (m_22464 / period)
        {
            do
            {
                dword state = m_actionId;
                if (state == 54)
                    m_22CA1 = 0;
                m_22C7C = 0.0f;
                if (state < 10)
                    m_22C7C = (float)m_actions[m_ring[(int)m_currentIndex]].speed * 0.00010000000474974513f * state;
                if (state > 0x41 && state < 0x4B)
                    m_22C7C =
                        (float)m_actions[m_ring[(int)m_currentIndex]].speed * 0.00010000000474974513f * (75 - state);
                if (state >= 10 && state <= 30)
                    m_22C7C = (float)m_actions[m_ring[(int)m_currentIndex]].speed * 0.001f;
                if (m_ring[(int)m_currentIndex] == 0)
                    m_22C7C = 0.0f;
                if (m_ring[(int)m_currentIndex] == 10)
                    m_22C7C = (float)m_actions[10].speed * 0.0005f;
                if (m_ring[(int)m_currentIndex] == 11)
                    m_22C7C = (float)(-m_actions[11].speed) * 0.0005f;
                if (m_ring[(int)m_currentIndex] == 0)
                    m_22C7C = 0.0f;
                if (m_ring[(int)m_currentIndex] == 5)
                    m_22C7C = (float)(-m_actions[5].speed) * 0.0005f;
                dword act = m_ring[(int)m_currentIndex];
                if (act < 0x24 || act > 0x26)
                {
                    if (act == 34 || act == 33)
                        m_22EFC = 20;
                    else
                        m_22EFC = 0;
                }
                else
                {
                    m_22EFC = 8;
                    m_22C7C = (float)m_actions[act].speed * 0.0012f;
                }

                Update((int)m_22D8C);
                if (m_22F00)
                    m_22CA1 = 1;
                if (m_2332C)
                    m_22C9F = 0;

                if (m_22C9F)
                {
                    int idx = (int)m_currentIndex;
                    switch (m_ring[idx])
                    {
                        case 1:
                        case 0x19:
                        case 0x1A:
                        case 0x1B:
                            m_actionId = m_actionEnd;
                            m_ring[(idx + 1) % 15] = 2;
                            break;
                        case 2:
                        case 3:
                            m_ring[(idx + 1) % 15] = 3;
                            break;
                        default:
                            m_ring[(idx + 1) % 15] = 2;
                            break;
                    }

                    if (m_22CB8)
                    {
                        int s2 = (int)m_currentIndex;
                        switch (m_ring[s2])
                        {
                            case 2:
                            case 3:
                                m_ring[(s2 + 1) % 15] = 36;
                                m_ring[(s2 + 2) % 15] = 37;
                                break;
                            case 0x24:
                            case 0x25:
                                m_ring[(s2 + 1) % 15] = 37;
                                break;
                            default:
                                break;
                        }
                    }
                    if (!m_22CB8)
                    {
                        int s3 = (int)m_currentIndex;
                        dword v21 = m_ring[s3];
                        if (v21 >= 0x24)
                        {
                            if (v21 <= 0x25)
                                m_ring[(s3 + 1) % 15] = 38;
                            else if (v21 == 38)
                                m_ring[(s3 + 1) % 15] = 3;
                        }
                    }

                    if (m_22C20)
                        m_model->angle += 0.078539819f;
                    if (m_22C24)
                        m_model->angle -= 0.078539819f;
                }

                if (!m_22C9F)
                {
                    int idx = (int)m_currentIndex;
                    switch (m_ring[idx])
                    {
                        case 1:
                        case 4:
                        case 0x19:
                        case 0x1A:
                        case 0x1B:
                        case 0x1D:
                        case 0x1E:
                        case 0x1F:
                        case 0x20:
                            if (rand() % 70)
                                m_ring[((int)m_currentIndex + 1) % 15] = 31;
                            else
                                m_ring[((int)m_currentIndex + 1) % 15] = 25;
                            break;
                        case 2:
                        case 3:
                            m_ring[(idx + 1) % 15] = 4;
                            break;
                        case 0x24:
                        case 0x25:
                            m_ring[(idx + 1) % 15] = 38;
                            break;
                        case 0x26:
                            m_ring[(idx + 1) % 15] = 3;
                            m_ring[((int)m_currentIndex + 2) % 15] = 4;
                            break;
                        default:
                            break;
                    }

                    if (m_22CA1)
                    {
                        int idx2 = (int)m_currentIndex;
                        switch (m_ring[idx2])
                        {
                            case 1:
                            case 0x19:
                            case 0x1A:
                            case 0x1B:
                            case 0x1D:
                            case 0x1E:
                            case 0x1F:
                            case 0x20:
                                m_ring[(idx2 + 1) % 15] = 5;
                                break;
                            default:
                                break;
                        }
                    }
                }

                int idx = (int)m_currentIndex;
                dword st = m_ring[idx];
                if (st == 1 || st == 27 || st == 7 || st == 6)
                {
                    if (m_22C20)
                    {
                        m_ring[(idx + 1) % 15] = 6;
                        m_ring[((int)m_currentIndex + 2) % 15] = 27;
                    }
                    if (m_22C24)
                    {
                        m_ring[((int)m_currentIndex + 1) % 15] = 7;
                        m_ring[((int)m_currentIndex + 2) % 15] = 27;
                    }
                }

                int idx2 = (int)m_currentIndex;
                dword st2 = m_ring[idx2];
                if (st2 == 6)
                    m_model->angle += 0.052359879f;
                if (st2 == 7)
                    m_model->angle -= 0.052359879f;
                if (m_22E98)
                {
                    if (st2 != 35)
                        m_actionId = m_actionEnd;
                    m_ring[(idx2 + 1) % 15] = 35;
                }
                if (m_22EE0)
                {
                    m_22C7C = 0.0f;
                    if (m_ring[(int)m_currentIndex] != 33)
                    {
                        m_actionId = m_actionEnd;
                        m_ring[((int)m_currentIndex + 1) % 15] = 33;
                    }
                }
                else if (m_22C7C * 100.0f == 0.0f)
                {
                    if (m_22ED0)
                    {
                        int idx3 = (int)m_currentIndex;
                        if (m_ring[idx3] != 33)
                        {
                            m_actionId = m_actionEnd;
                            m_ring[(idx3 + 1) % 15] = 33;
                        }
                    }
                    if (m_22ED4)
                    {
                        int idx4 = (int)m_currentIndex;
                        if (m_ring[idx4] != 34)
                        {
                            m_actionId = m_actionEnd;
                            m_ring[(idx4 + 1) % 15] = 34;
                        }
                    }
                }

                if (m_actionId == m_actionEnd)
                {
                    int idx5 = (int)m_currentIndex;
                    m_22C24 = 0;
                    m_22C20 = 0;
                    m_ring[idx5] = 27;
                    char next = (char)(((int)m_currentIndex + 1) % 15);
                    m_currentIndex = next;
                    dword act = m_ring[(int)next];
                    m_actionId = (dword)m_actions[act].start_action;
                    m_actionEnd = (dword)m_actions[act].end_action;
                    if ((int)m_22D88 > 0)
                        --m_22D88;
                    if ((int)m_22C5C > 0)
                        m_api->v46(0x2382, m_22C5C, 0, "l", act);
                }

                if (m_22C7C * 100.0f > 2.0f)
                    m_api->v46(0x153B, m_api->v42("cam_city", 0), 0, "ff", m_value[0], m_value[2]);

                dword action = m_actionId;
                if (action < 0xF1 || action > 0x203)
                {
                    if ((int)m_sab2Count > 0)
                    {
                        for (int i = 0; i < (int)m_sab2Count; ++i)
                            m_sab2[i]->m_flags |= 2;
                    }
                    if ((int)m_sab1Count > 0)
                    {
                        for (int i = 0; i < (int)m_sab1Count; ++i)
                            m_sab1[i]->m_flags &= ~2;
                    }
                }
                else
                {
                    if ((int)m_sab1Count > 0)
                    {
                        for (int i = 0; i < (int)m_sab1Count; ++i)
                            m_sab1[i]->m_flags |= 2;
                    }
                    if ((int)m_sab2Count > 0)
                    {
                        for (int i = 0; i < (int)m_sab2Count; ++i)
                            m_sab2[i]->m_flags &= ~2;
                    }
                }

                m_22C70 = m_2246C;
                switch (action)
                {
                    case 12:
                    case 32:
                    case 49:
                    case 66:
                    case 128:
                    case 134:
                        m_service3->v01(m_sndNames[1], v76, 0);
                        break;
                    case 22:
                    case 41:
                    case 57:
                    case 73:
                    case 117:
                        m_service3->v01(m_sndNames[0], v76, 0);
                        break;
                    default:
                        break;
                }

                if (m_22E98)
                    m_model->angle += m_22EF0;

                if (m_actionId == m_actions[35].end_action - 2)
                    m_api->v46(0x23FB, m_api->v42("land_sector", 0), 0, "l", 0);

                if (m_actions[m_ring[(int)m_currentIndex]].start_action
                    == m_actions[m_ring[(int)m_currentIndex]].end_action)
                    m_service2->v23(m_22C70, (float)m_actionId);

                dword curAction = m_actionId;
                if ((curAction == 220 || curAction == 235 || curAction == 250 || curAction == 265)
                    && m_ring[(int)m_currentIndex] == m_ring[(int)m_currentIndex + 1] && GetAsyncKeyState(16) != 0)
                {
                    m_service2->v23(m_22C70, (float)m_actionId);
                }
                else
                {
                    dword actIdx = m_ring[(int)m_currentIndex];
                    if (m_actions[actIdx].start_action < m_actions[actIdx].end_action)
                    {
                        dword a = m_actionId;
                        if (a == 334)
                        {
                            m_service2->v23(m_22C70, 334.0f);
                            m_api->v46(0x1539, m_22C5C, 0, "lb", m_22C88, (int)m_22C9D);
                        }
                        else
                        {
                            m_actionId = a + 1;
                            m_service2->v23(m_22C70, (float)a);
                        }
                    }
                    dword actIdx2 = m_ring[(int)m_currentIndex];
                    if (m_actions[actIdx2].start_action > m_actions[actIdx2].end_action)
                    {
                        dword old = m_actionId;
                        m_actionId = old - 1;
                        m_service2->v23(m_22C70, (float)old);
                    }
                }

                if (fabs(m_22C7C * 100.0f) > 0.0)
                    m_E4 = 100.0f;

                CheckCollision();

                float v62v = m_22EF4;
                m_22EE0 = 0;
                if (v62v > 0.6f && m_22EF4 <= 1.0f && m_22EF8 <= 1.0f && m_22C7C > 0.0f)
                    m_22EE0 = 1;

                MAN_ENTITY_OBJ *m = m_model;
                m_value[0] = m->x;
                m_value[1] = m->y;
                m_value[2] = m->z;
                m_value[4] = m_22E90 + m->angle;
                m_158 = m->x;
                m_15C = m->z;
                m_160 = m->angle;
                ++v77;
            } while (v77 < m_22464 / m_22E50);
        }
        if (m_22464 > m_22E50)
            m_22464 = 0;
        m_22464 = 0;
    }
    return 1;
}

void MAN::LoadActions(const char *filename)
{
    char names[40][40] = {"stand_atack",
                          "stand_calm",
                          "start_walk",
                          "cyrcle_walk",
                          "finish_walk",
                          "stap_back_calm",
                          "turn_right_calm",
                          "turn_left_calm",
                          "to_atack_pos",
                          "to_stand_pos",
                          "stap_forward_atack",
                          "stap_back_atack",
                          "turn_right_atack",
                          "turn_left_atack",
                          "hit_1",
                          "hit_2",
                          "hit_3",
                          "hit_4",
                          "block_1",
                          "block_2",
                          "block_3",
                          "block_4",
                          "death_1",
                          "death_2",
                          "do_some1",
                          "do_some2",
                          "do_some3",
                          "hi_1",
                          "hi_2",
                          "talk_1",
                          "talk_2",
                          "talk_3",
                          "talk_4",
                          "left_rot",
                          "right_rot",
                          "open_door",
                          "start_run",
                          "circle_run",
                          "end_run",
                          "0"};

    if (m_idf.Open(filename))
    {
        int record = 0;
        memset(m_actions, 0, 0x578);
        while (1)
        {
            if (strlen(m_idf.FindField(record, "name")) == 1)
                break;
            int index = 0;
            char *p = names[0];
            bool matched = false;
            while (1)
            {
                if (strcmp(m_idf.FindField(record, "name"), p) == 0)
                {
                    matched = true;
                    break;
                }
                if (strcmp(p, "0") == 0)
                    break;
                ++index;
                p += 40;
            }
            if (matched)
            {
                sscanf(m_idf.FindField(record, "name"), "%s", m_actions[index].name);
                sscanf(m_idf.FindField(record, "start_action"), "%d", &m_actions[index].start_action);
                sscanf(m_idf.FindField(record, "end_action"), "%d", &m_actions[index].end_action);
                sscanf(m_idf.FindField(record, "speed"), "%d", &m_actions[index].speed);
            }
            ++record;
        }
        m_idf.Close();
    }
}

void MAN::LoadSnd(const char *name)
{
    char FileName[80];
    strcpy(FileName, "RESOURCE\\WORLDS\\locations\\snd\\");
    strcat(FileName, name);
    strcat(FileName, ".snd");
    FILE *f = fopen(FileName, "r");
    fscanf(f, "%s", m_sndNames[0]);
    fscanf(f, "%s", m_sndNames[1]);
    fscanf(f, "%s", m_sndNames[2]);
    fscanf(f, "%s", m_sndNames[3]);
    fscanf(f, "%s", m_sndNames[4]);
    fscanf(f, "%s", m_sndNames[5]);
    fscanf(f, "%s", m_sndNames[6]);
    fscanf(f, "%s", m_sndNames[7]);
    fscanf(f, "%s", m_sndNames[8]);
    fscanf(f, "%s", m_sndNames[9]);
    fscanf(f, "%s", m_sndNames[10]);
    fscanf(f, "%s", m_sndNames[11]);
    fclose(f);
}
