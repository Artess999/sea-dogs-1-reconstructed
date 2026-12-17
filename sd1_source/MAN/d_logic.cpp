#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "MAN.h"

void MAN::Update(int delta)
{
    (void)delta;
    float v20 = 0.185f;
    if (m_22EE4)
        v20 = 0.32f;

    m_22EF4 = g_f_100;
    m_22EF8 = g_f_100;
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
        MAN_ENTITY_OBJ * obj = (MAN_ENTITY_OBJ *)m_api->v40((dword)id);
        float dx = m_value[0] - obj->x;
        float dz = m_value[2] - obj->z;
        float dist = (float)sqrt(dz * dz + dx * dx);
        if (dist < g_f_042)
        {
            float v7 = obj->x - m_value[0];
            float v8 = obj->z - m_value[2];
            double v9 = cos(m_value[4]);
            double v10 = sin(m_value[4]);
            float v21 = (float)(v7 * v10 + v8 * v9);
            double v11 = v7 * v9 - v8 * v10;

            if (v21 < g_f_zero && m_22C7C <= g_f_zero)
            {
                m_22C7C = 0.0f;
                m_22CA1 = 0;
                m_22F00 = 0;
            }
            if (v21 > g_f_zero)
            {
                if (fabs(v11) >= g_d_025)
                {
                    if (v11 < g_f_zero)
                    {
                        m_22E80 = 1;
                        m_22E8C = 1;
                    }
                    if (v11 > g_f_zero)
                    {
                        m_22E7C = 1;
                        m_22E8C = 1;
                    }
                }
                else
                {
                    if (m_22C7C > g_f_zero)
                    {
                        m_22E84 = 1;
                        m_22E58 = g_f_1;
                        m_22E54 = g_f_1;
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
            }
        }
        id = (int)m_api->v43();
    }

    MAN_ENTITY_OBJ * model = m_model;
    double sn = sin(model->angle);
    float v25 = (float)(sn * g_d_0091);
    double cs = cos(model->angle);
    float v22 = (float)(cs * g_d_0091);

    float v26 = (float)(sin(model->angle + g_f_20944) * v20) + model->x + v25;
    m_positions[0] = v26;
    float v23 = model->y + g_f_03;
    m_positions[1] = v23;
    m_positions[9] = v23;
    m_positions[10] = v23;
    m_positions[13] = v23;
    m_positions[19] = v23;
    float v27 = (float)(cos(model->angle + g_f_20944) * v20) + v22 + model->z;
    m_positions[2] = v27;
    float v28 = (float)(sin(model->angle - g_f_pi2 - g_f_05236) * v20)
                + model->x + v25;
    m_positions[11] = v28;
    float v29 = (float)(cos(model->angle - g_f_pi2 - g_f_05236) * v20)
                + v22 + model->z;
    m_positions[12] = v29;

    float v17 = (float)(sn * v20);
    float v31 = (float)(cs * v20);
    m_positions[3] = v26 + v17;
    m_positions[4] = v23;
    m_positions[5] = v27 + v31;
    m_positions[15] = v28 + v17;
    m_positions[16] = v23;
    m_positions[17] = v29 + v31;
    m_positions[18] = m_value[0] + v25 + v17;
    m_positions[20] = m_value[2] + v22 + v31;

    float v18 = model->angle + g_pi;
    float v19 = v20 + v20;
    m_positions[7] = v23;
    m_positions[6] = (float)(sin(v18) * v19) + m_value[0] + v25;
    m_positions[8] = (float)(cos(v18) * v19) + m_value[2] + v22;

    if (m_22C7C * g_f_100 > g_f_zero)
    {
        if (m_22E80)
            model->angle += g_f_063;
        if (m_22E7C)
            model->angle -= g_f_063;
    }
}

void MAN::CheckCollision()
{
    float v51[3];
    float v67[3];
    float v65[3];
    float v68[3];
    float v62[3];
    float v63[3];
    float v64[3];
    dword v61[2];

    v61[0] = m_22C54;
    v61[1] = (dword)-1;

    MAN_ENTITY_OBJ * model = m_model;
    float v5 = model->x;
    float v52 = model->z;

    v51[1] = g_f_03;
    v51[0] = v5;
    v51[2] = v52;

    v67[1] = g_f_03;
    v67[0] = (float)(sin(model->angle) * g_d_0285) + v5;
    v67[2] = (float)(cos(model->angle) * g_d_0285) + v52;

    v65[1] = g_f_03;
    v65[0] = v5 - (float)(sin(model->angle) * g_d_0275);
    v65[2] = v52 - (float)(cos(model->angle) * g_d_0275);

    v68[1] = g_f_03;
    v68[0] = (float)(sin(model->angle + g_f_pi2) * g_d_0375) + v5;
    v68[2] = (float)(cos(model->angle + g_f_pi2) * g_d_0375) + v52;

    v62[1] = g_f_03;
    v62[0] = (float)(sin(model->angle + g_f_07854) * g_d_0395) + v5;
    v62[2] = (float)(cos(model->angle + g_f_07854) * g_d_0395) + v52;

    v63[1] = g_f_03;
    v63[0] = (float)(sin(model->angle - g_f_pi2) * g_d_0375) + v5;
    v63[2] = (float)(cos(model->angle - g_f_pi2) * g_d_0375) + v52;

    v64[1] = g_f_03;
    v64[0] = (float)(sin(model->angle - g_f_07854) * g_d_0395) + v5;
    v64[2] = (float)(cos(model->angle - g_f_07854) * g_d_0395) + v52;

    float v60 = m_service2->v32(v51, v68, &m_22D5C, &m_22D5C,
                                &m_22D5C, m_22D50, 1, v61);
    float v54 = m_service2->v32(v51, v62, &m_22D5C, &m_22D5C,
                                &m_22D5C, m_22D50, 1, v61);
    float v58 = m_service2->v32(v65, v67, &m_22D5C, &m_22D5C,
                                &m_22D5C, m_22D50, 1, v61);
    float v57 = m_service2->v32(v51, v63, &m_22D5C, &m_22D5C,
                                &m_22D5C, m_22D50, 1, v61);
    float v53 = m_service2->v32(v51, v64, &m_22D5C, &m_22D5C,
                                &m_22D5C, m_22D50, 1, v61);

    int v59 = 0;
    int v2 = 0;
    int v26 = 1;
    m_2332C = 0;

    if (v58 <= g_f_1)
    {
        if (v58 >= g_f_05 || m_22C7C >= g_f_zero)
            v26 = 1;
        else
        {
            v26 = 1;
            m_22C7C = 0.0f;
            m_2332C = 1;
        }
        if (v58 > g_f_05 && m_22C7C > g_f_zero)
        {
            m_22C7C = 0.0f;
            m_2332C = 1;
        }
    }
    else
        v26 = 1;

    if (v54 <= g_f_1 && v53 <= g_f_1)
    {
        m_22C7C = 0.0f;
        m_2332C = 1;
        v59 = 1;
        v2 = 1;
    }
    if (v57 > g_f_1)
        v26 = 0;

    int v27 = (v60 <= g_f_1) + (v54 <= g_f_1) + v26 + (v53 <= g_f_1);
    if (v27 > 2)
        m_22C7C = 0.0f;

    if (v27 == 1)
    {
        if (v53 <= g_f_1)
        {
            float a = model->angle + g_f_07854;
            float v55 = (float)sin(a) * g_f_05;
            double v30 = cos(a) * g_f_05;
            double v31 = sqrt(v30 * v30 + v55 * v55);
            float v56 = (float)(v55 / v31);
            model->x = v56 * m_22C7C * g_f_06 + model->x;
            model->z = (float)(v30 / v31) * m_22C7C * g_f_06 + model->z;
            if (m_22C7C > g_f_zero)
                model->angle += g_f_063;
            v59 = 1;
        }
        if (v54 <= g_f_1)
        {
            float a = model->angle - g_f_07854;
            float v55 = (float)sin(a) * g_f_05;
            double v30 = cos(a) * g_f_05;
            double v31 = sqrt(v30 * v30 + v55 * v55);
            float v56 = (float)(v55 / v31);
            model->x = v56 * m_22C7C * g_f_06 + model->x;
            model->z = (float)(v30 / v31) * m_22C7C * g_f_06 + model->z;
            if (m_22C7C > g_f_zero)
                model->angle -= g_f_063;
            v2 = 1;
        }
    }

    if (v60 <= g_f_1 && v54 <= g_f_1)
    {
        float v37 = model->angle + g_f_pi2;
        float v38 = v60 * g_f_0375;
        float v56 = (float)sin(v37) * v38 + v5;
        float v39 = model->angle + g_f_07854;
        double v40 = v54 * g_d_0395;
        float v66 = (float)(sin(v39) * v40) + v5;
        float v55 = v66 - v56;
        double v41 = cos(v39) * v40 + v52 - (cos(v37) * v38 + v52);
        double v42 = sqrt(v41 * v41 + v55 * v55);
        v55 = v55 / v42;
        model->x = v55 * m_22C7C + model->x;
        model->z = (float)(v41 / v42) * m_22C7C + model->z;
        if (m_22C7C > g_f_zero)
            model->angle -= g_f_005236;
        v2 = 1;
    }

    if (v57 > g_f_1 || v53 > g_f_1)
    {
        if (!v59 && !v2)
        {
            model->x = (float)sin(model->angle) * m_22C7C + model->x;
            model->z = (float)cos(model->angle) * m_22C7C + model->z;
        }
    }
    else
    {
        float v44 = model->angle - g_f_pi2;
        float v45 = v57 * g_f_0375;
        float v56 = (float)sin(v44) * v45 + v5;
        float v46 = model->angle - g_f_07854;
        double v47 = v53 * g_d_0395;
        float v66 = (float)(sin(v46) * v47) + v5;
        v56 = v66 - v56;
        double v48 = cos(v46) * v47 + v52 - (cos(v44) * v45 + v52);
        double v49 = sqrt(v48 * v48 + v56 * v56);
        v56 = (float)(v56 / v49);
        model->x = v56 * m_22C7C + model->x;
        model->z = (float)(v48 / v49) * m_22C7C + model->z;
        if (m_22C7C > g_f_zero)
            model->angle += g_f_005236;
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
        m_22C9F = m_22E4C ? 1 : 0;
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
                int idx = (int)m_currentIndex;
                int act = (int)m_ring[idx];
                if (state < 10)
                    m_22C7C = (float)m_actions[act].speed * g_f_00001
                              * (float)(int)state;
                if (state > 0x41 && state < 0x4B)
                    m_22C7C = (float)m_actions[act].speed * g_f_00001
                              * (float)(75 - (int)state);
                if (state >= 10 && state <= 30)
                    m_22C7C = (float)m_actions[act].speed * g_f_0001;
                act = (int)m_ring[(int)m_currentIndex];
                if (act == 0)
                    m_22C7C = 0.0f;
                if (act == 10)
                    m_22C7C = (float)m_actions[10].speed * g_f_00005;
                if (act == 11)
                    m_22C7C = -(float)m_actions[11].speed * g_f_00005;
                if (act == 0)
                    m_22C7C = 0.0f;
                if (act == 5)
                    m_22C7C = -(float)m_actions[5].speed * g_f_00005;
                act = (int)m_ring[(int)m_currentIndex];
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
                    m_22C7C = (float)m_actions[act].speed * g_f_00012;
                }

                Update((int)m_22D8C);
                if (m_22F00)
                    m_22CA1 = 1;
                if (m_2332C)
                    m_22C9F = 0;

                if (m_22C9F)
                {
                    idx = (int)m_currentIndex;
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
                        int s2 = (int)m_ring[(int)m_currentIndex];
                        if (s2 == 2 || s2 == 3)
                        {
                            m_ring[(idx + 1) % 15] = 36;
                            m_ring[(idx + 2) % 15] = 37;
                        }
                        else if (s2 == 36 || s2 == 37)
                        {
                            m_ring[(idx + 1) % 15] = 37;
                        }
                    }
                    else
                    {
                        int s3 = (int)m_ring[(int)m_currentIndex];
                        if (s3 >= 0x24)
                        {
                            if (s3 <= 0x25)
                                m_ring[(idx + 1) % 15] = 38;
                            else if (s3 == 38)
                                m_ring[(idx + 1) % 15] = 3;
                        }
                    }

                    if (m_22C20)
                        m_model->angle += g_f_007854;
                    if (m_22C24)
                        m_model->angle -= g_f_007854;
                }

                if (!m_22C9F)
                {
                    int s = (int)m_ring[(int)m_currentIndex];
                    idx = (int)m_currentIndex;
                    switch (s)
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
                            m_ring[(idx + 1) % 15] = 31;
                        else
                            m_ring[(idx + 1) % 15] = 25;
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
                        m_ring[(idx + 2) % 15] = 4;
                        break;
                    default:
                        break;
                    }

                    if (m_22CA1)
                    {
                        int sc = (int)m_ring[(int)m_currentIndex];
                        switch (sc)
                        {
                        case 1:
                        case 0x19:
                        case 0x1A:
                        case 0x1B:
                        case 0x1D:
                        case 0x1E:
                        case 0x1F:
                        case 0x20:
                            m_ring[(idx + 1) % 15] = 5;
                            break;
                        default:
                            break;
                        }
                    }
                }

                idx = (int)m_currentIndex;
                int st = (int)m_ring[idx];
                if (st == 1 || st == 27 || st == 7 || st == 6)
                {
                    if (m_22C20)
                    {
                        m_ring[(idx + 1) % 15] = 6;
                        m_ring[(idx + 2) % 15] = 27;
                    }
                    if (m_22C24)
                    {
                        m_ring[(idx + 1) % 15] = 7;
                        m_ring[(idx + 2) % 15] = 27;
                    }
                }

                idx = (int)m_currentIndex;
                st = (int)m_ring[idx];
                if (st == 6)
                    m_model->angle += g_f_005236;
                if (st == 7)
                    m_model->angle -= g_f_005236;
                if (m_22E98)
                {
                    if (st != 35)
                        m_actionId = m_actionEnd;
                    m_ring[(idx + 1) % 15] = 35;
                }
                if (m_22EE0)
                {
                    m_22C7C = 0.0f;
                    if (m_ring[(int)m_currentIndex] != 33)
                    {
                        m_actionId = m_actionEnd;
                        m_ring[(idx + 1) % 15] = 33;
                    }
                }
                else if (m_22C7C * g_f_100 == g_f_zero)
                {
                    if (m_22ED0)
                    {
                        idx = (int)m_currentIndex;
                        if (m_ring[idx] != 33)
                        {
                            m_actionId = m_actionEnd;
                            m_ring[(idx + 1) % 15] = 33;
                        }
                    }
                    if (m_22ED4)
                    {
                        idx = (int)m_currentIndex;
                        if (m_ring[idx] != 34)
                        {
                            m_actionId = m_actionEnd;
                            m_ring[(idx + 1) % 15] = 34;
                        }
                    }
                }

                if (m_actionId == m_actionEnd)
                {
                    idx = (int)m_currentIndex;
                    m_22C24 = 0;
                    m_22C20 = 0;
                    m_ring[idx] = 27;
                    char next = (char)((idx + 1) % 15);
                    m_currentIndex = next;
                    dword act = m_ring[(int)next];
                    m_actionId = (dword)m_actions[act].start_action;
                    m_actionEnd = (dword)m_actions[act].end_action;
                    if ((int)m_22D88 > 0)
                        --m_22D88;
                    if ((int)m_22C5C > 0)
                        m_api->v46(0x2382, m_22C5C, 0, "l", act);
                }

                if (m_22C7C * g_f_100 > g_f_2)
                    m_api->v46(0x153B, m_api->v42("cam_city", 0), 0, "ff",
                               m_value[0], m_value[2]);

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
                    m_model->angle += *(float *)&m_22EF0;

                if (m_actionId == m_actions[35].end_action - 2)
                    m_api->v46(0x23FB, m_api->v42("land_sector", 0), 0, "l",
                               0);

                int actIdx = (int)m_ring[(int)m_currentIndex];
                if (m_actions[actIdx].start_action ==
                    m_actions[actIdx].end_action)
                    m_service2->v23(m_22C70, (float)m_actionId);

                dword curAction = m_actionId;
                if ((curAction == 220 || curAction == 235 ||
                     curAction == 250 || curAction == 265) &&
                    m_ring[(int)m_currentIndex] ==
                        m_ring[((int)m_currentIndex + 1) % 15] &&
                    GetAsyncKeyState(16) != 0)
                {
                    m_service2->v23(m_22C70, (float)m_actionId);
                }
                else
                {
                    actIdx = (int)m_ring[(int)m_currentIndex];
                    if (m_actions[actIdx].start_action <
                        m_actions[actIdx].end_action)
                    {
                        dword a = m_actionId;
                        if (a == 334)
                        {
                            m_service2->v23(m_22C70, 334.0f);
                            m_api->v46(0x1539, m_22C5C, 0, "lb", m_22C88,
                                       (int)m_22C9D);
                        }
                        else
                        {
                            m_actionId = a + 1;
                            m_service2->v23(m_22C70, (float)a);
                        }
                    }
                    actIdx = (int)m_ring[(int)m_currentIndex];
                    if (m_actions[actIdx].start_action >
                        m_actions[actIdx].end_action)
                    {
                        dword old = m_actionId;
                        m_actionId = old - 1;
                        m_service2->v23(m_22C70, (float)old);
                    }
                }

                if (fabs(m_22C7C * g_f_100) > g_d_zero)
                    m_E4 = g_f_100;

                CheckCollision();

                float v62v = m_22EF4;
                m_22EE0 = 0;
                if (v62v > g_f_06 && m_22EF4 <= g_f_1 && m_22EF8 <= g_f_1 &&
                    m_22C7C > g_f_zero)
                    m_22EE0 = 1;

                MAN_ENTITY_OBJ * m = m_model;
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

void MAN::LoadActions(const char * filename)
{
    char names[40][40] =
    {
        "stand_atack",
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
        "0"
    };

    if (m_idf.Open(filename))
    {
        int record = 0;
        memset(m_actions, 0, 0x578);
        while (1)
        {
            if (strlen(m_idf.FindField(record, "name")) == 1)
                break;
            int index = 0;
            char * p = names[0];
            while (1)
            {
                if (strcmp(m_idf.FindField(record, "name"), p) == 0)
                    break;
                if (strcmp(p, "0") == 0)
                    goto next_record;
                ++index;
                p += 40;
            }
            sscanf(m_idf.FindField(record, "name"), "%s",
                   m_actions[index].name);
            sscanf(m_idf.FindField(record, "start_action"), "%d",
                   &m_actions[index].start_action);
            sscanf(m_idf.FindField(record, "end_action"), "%d",
                   &m_actions[index].end_action);
            sscanf(m_idf.FindField(record, "speed"), "%d",
                   &m_actions[index].speed);
        next_record:
            ++record;
        }
        m_idf.Close();
    }
}

void MAN::LoadSnd(const char * name)
{
    char FileName[80];
    strcpy(FileName, "RESOURCE\\WORLDS\\locations\\snd\\");
    strcat(FileName, name);
    strcat(FileName, ".snd");
    FILE * f = fopen(FileName, "r");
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
