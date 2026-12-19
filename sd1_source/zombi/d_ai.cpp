#include <windows.h>
#include "vec3.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "ZOMBI.h"

dword ZOMBI::Execute(dword delta)
{
    (void)delta;
    return 1;
}

// ---------------------------------------------------------------------------
// Direction / collision helpers.
// ---------------------------------------------------------------------------

int ZOMBI::CheckPathPoint()
{
    int v4 = 0;
    int v3 = 0;
    int v2 = 0;
    if (CalcDistance(m_filtered[m_23808].x, m_filtered[m_23808].z,
                     m_model->x, m_model->z) < 2.0f)
    {
        v2 = 1;
    }
    else
    {
        dword val = m_ring[(signed char)m_currentIndex];
        if (val > 1 && val < 5)
        {
            float v12 = m_filtered[m_23808].x;
            float v14 = m_model->x;
            float v7 = v12 - v14;
            float v13 = m_model->z;
            float v12z = m_filtered[m_23808].z;
            float v8 = v12z - v13;
            float v16 = v7 * sin(m_model->angle) + v8 * cos(m_model->angle);
            float v15 = v7 * cos(m_model->angle) - v8 * sin(m_model->angle);
            float v11 = v15 / CalcDistance(v14, v13, v12, v12z);
            if (v16 < 0.0f && fabs(v11) < 0.06283185482025147)
            {
                v3 = 1;
                if (v11 < -0.062831856f)
                    v4 = 1;
            }
            else if (fabs(v11) >= 0.06283185482025147)
            {
                if (v11 > 0.062831856f)
                    v3 = 1;
                if (v11 < -0.062831856f)
                    v4 = 1;
            }
        }
    }
    return v2 + 2 * (v3 + 2 * v4);
}

int ZOMBI::ScanZombies()
{
    int v2 = 0;
    int v11 = 0;
    int v13 = 0;
    int v12 = 0;
    float dx, dz, v14;
    for (int i = (int)m_api->v42("zombi", 0); i >= 0;
         i = (int)m_api->v43())
    {
        if (i != (int)m_id)
        {
            ZOMBI_ENTITY_OBJ * obj = (ZOMBI_ENTITY_OBJ *)m_api->v40(i);
            if (CalcDistance(m_value[0], m_value[2], obj->x, obj->z) < 1.05f)
                v12 = 1;
            if (CalcDistance(m_value[0], m_value[2], obj->x, obj->z) < 0.7f)
            {
                dx = obj->x - m_value[0];
                dz = obj->z - m_value[2];
                v14 = dx * sin(m_value[4]) + dz * cos(m_value[4]);
                if (v14 > 0.0f)
                {
                    if (fabs(dx * cos(m_value[4]) - dz * sin(m_value[4])) >= 0.25)
                    {
                        if (dx * cos(m_value[4]) - dz * sin(m_value[4]) < 0.0f)
                            v13 = 1;
                        if (dx * cos(m_value[4]) - dz * sin(m_value[4]) > 0.0f)
                            v11 = 1;
                    }
                    else
                    {
                        v2 = 1;
                        m_2387C = i;
                    }
                }
            }
        }
    }
    return v2 + 2 * (v13 + 2 * (v11 + 2 * v12));
}

int ZOMBI::ScanMen()
{
    int v2 = 0;
    int v11 = 0;
    int v13 = 0;
    int v12 = 0;
    float dx, dz, v14;
    for (int i = (int)m_api->v42("man", 0); i >= 0; i = (int)m_api->v43())
    {
        if (i != (int)m_id)
        {
            ZOMBI_ENTITY_OBJ * obj = (ZOMBI_ENTITY_OBJ *)m_api->v40(i);
            if (CalcDistance(m_value[0], m_value[2], obj->x, obj->z) < 1.5f)
                v12 = 1;
            if (CalcDistance(m_value[0], m_value[2], obj->x, obj->z) < 0.7f)
            {
                dx = obj->x - m_value[0];
                dz = obj->z - m_value[2];
                v14 = dx * sin(m_value[4]) + dz * cos(m_value[4]);
                if (v14 > 0.0f)
                {
                    if (fabs(dx * cos(m_value[4]) - dz * sin(m_value[4])) >= 0.25)
                    {
                        if (dx * cos(m_value[4]) - dz * sin(m_value[4]) < 0.0f)
                            v13 = 1;
                        if (dx * cos(m_value[4]) - dz * sin(m_value[4]) > 0.0f)
                            v11 = 1;
                    }
                    else
                    {
                        v2 = 1;
                        m_2387C = i;
                    }
                }
            }
        }
    }
    return v2 + 2 * (v13 + 2 * (v11 + 2 * v12));
}

BOOL ZOMBI::IsFacing(int id)
{
    if (id <= 0)
        return 1;

    ZOMBI_ENTITY_OBJ * obj = (ZOMBI_ENTITY_OBJ *)m_api->v40((dword)id);
    float v4 = obj->angle * 0.15915494f;
    float v5 = m_value[4] * 0.15915494f;
    return (BOOL)(fabs((v4 - (int)v4) - (v5 - (int)v5)) < 0.4f);
}

int ZOMBI::AvoidCollisions()
{
    dword trace[2];
    float start[3];
    float p1[3];
    float p2[3];
    float p3[3];
    float p4[3];
    float p5[3];
    float p6[3];

    float v54;
    float v56;
    float v57;
    float v58;
    float v59;
    float v60;
    float v61;
    float v62;
    float v64;
    float v72;
    int v2 = 0;
    int v41 = 0;
    int v55 = 0;
    int v63 = 0;
    int v66 = 0;
    int v24;
    float v26;
    float v27;
    float v28;
    float v30;
    float v31;
    float v32;
    float v34;
    float v35;
    float v36;
    float v37;
    float v38;
    float v43;
    float v44;
    float v45;
    float v46;
    float v47;

    trace[1] = (dword)-1;
    trace[0] = m_22D24;
    start[0] = m_model->x;
    start[1] = 0.3f;
    start[2] = m_model->z;

    m_23D0C = 0.0f;
    m_23D10 = 0.0f;

    p1[0] = sin(m_model->angle) * 0.32499999925494194 + start[0];
    p1[1] = 0.3f;
    p1[2] = cos(m_model->angle) * 0.32499999925494194 + start[2];

    p2[0] = start[0] - sin(m_model->angle) * 0.2749999985098839;
    p2[1] = 0.3f;
    p2[2] = start[2] - cos(m_model->angle) * 0.2749999985098839;

    p3[0] = sin(m_model->angle + 1.5707964f) * 0.375 + start[0];
    p3[1] = 0.3f;
    p3[2] = cos(m_model->angle + 1.5707964f) * 0.375 + start[2];

    p4[0] = sin(m_model->angle + 0.78539819f) * 0.39499999955296516 + start[0];
    p4[1] = 0.3f;
    p4[2] = cos(m_model->angle + 0.78539819f) * 0.39499999955296516 + start[2];

    p5[0] = sin(m_model->angle - 1.5707964f) * 0.375 + start[0];
    p5[1] = 0.3f;
    p5[2] = cos(m_model->angle - 1.5707964f) * 0.375 + start[2];

    p6[0] = sin(m_model->angle - 0.78539819f) * 0.39499999955296516 + start[0];
    p6[1] = 0.3f;
    p6[2] = cos(m_model->angle - 0.78539819f) * 0.39499999955296516 + start[2];

    v54 = m_service2->v32(start, p3, &m_22E18, &m_22E18,
                          &m_22E18, &m_22E0C.x, 1, trace);
    v57 = m_service2->v32(start, p4, &m_22E18, &m_22E18,
                          &m_22E18, &m_22E0C.x, 1, trace);
    v64 = m_service2->v32(p2, p1, &m_22E18, &m_22E18,
                          &m_22E18, &m_22E0C.x, 1, trace);
    v62 = m_service2->v32(start, p5, &m_22E18, &m_22E18,
                          &m_22E18, &m_22E0C.x, 1, trace);
    v56 = m_service2->v32(start, p6, &m_22E18, &m_22E18,
                          &m_22E18, &m_22E0C.x, 1, trace);

    if (v64 <= 1.0f)
    {
        if (v64 < 0.5f && m_22D4C < 0.0f)
            m_22D4C = 0.0f;
        if (v64 > 0.5f && m_22D4C >= 0.0f)
        {
            m_22D4C = 0.0f;
            v63 = 1;
        }
    }

    if (v57 <= 1.0f && v56 <= 1.0f)
    {
        v2 = 1;
        m_22D4C = 0.0f;
        v63 = 1;
        v55 = 1;
    }

    v24 = (int)(v54 <= 1.0f) + (int)(v57 <= 1.0f) +
          (int)(v62 <= 1.0f) + (int)(v56 <= 1.0f);
    if (v24 > 2)
        m_22D4C = 0.0f;

    if (v24 == 1)
    {
        if (v56 <= 1.0f)
        {
            v26 = m_model->angle + 0.78539819f;
            v60 = sin(v26) * 0.5;
            v27 = cos(v26) * 0.5;
            v28 = sqrt(v27 * v27 + v60 * v60);
            v58 = v60 / v28;
            m_23D0C = v58 * 0.6f;
            m_23D10 = v27 / v28 * 0.6f;
            if (m_22D4C > 0.0f)
                m_model->angle += 0.062831856f;
            v55 = 1;
        }
        if (v57 <= 1.0f)
        {
            v30 = m_model->angle - 0.78539819f;
            v60 = sin(v30) * 0.5;
            v31 = cos(v30) * 0.5;
            v32 = sqrt(v31 * v31 + v60 * v60);
            v58 = v60 / v32;
            m_23D0C = v58 * 0.6f;
            m_23D10 = v31 / v32 * 0.6f;
            if (m_22D4C > 0.0f)
                m_model->angle -= 0.062831856f;
            v2 = 1;
        }
    }

    if (v54 > 1.0f || v57 > 1.0f)
    {
        v41 = 0;
    }
    else
    {
        v34 = m_model->angle + 1.5707964f;
        v35 = v54 * 0.375f;
        v58 = sin(v34) * v35 + start[0];
        v36 = m_model->angle + 0.78539819f;
        v37 = v57 * 0.395f;
        v72 = sin(v36) * v37 + start[0];
        v60 = v72 - v58;
        v38 = cos(v36) * v37 + start[2] -
             (cos(v34) * v35 + start[2]);
        float len = sqrt(v38 * v38 + v60 * v60);
        v54 = len;
        v61 = v38 / len;
        m_23D0C = v60 / len;
        m_23D10 = v61;
        if (m_22D4C > 0.0f)
            m_model->angle -= 0.062831856f;
        v2 = 1;
        v41 = 1;
    }

    if (v62 > 1.0f || v56 > 1.0f)
    {
        if (v55 == 0 && !v2)
        {
            m_23D0C = (float)sin(m_model->angle);
            m_23D10 = (float)cos(m_model->angle);
        }
    }
    else
    {
        v43 = m_model->angle - 1.5707964f;
        v44 = v62 * 0.375f;
        v58 = sin(v43) * v44 + start[0];
        v45 = m_model->angle - 0.78539819f;
        v46 = v56 * 0.395f;
        v72 = sin(v45) * v46 + start[0];
        v58 = v72 - v58;
        v47 = cos(v45) * v46 + start[2] -
             (cos(v43) * v44 + start[2]);
        float len = sqrt(v47 * v47 + v58 * v58);
        v59 = v47 / len;
        m_23D0C = v58 / len;
        m_23D10 = v59;
        if (m_22D4C > 0.0f)
            m_model->angle += 0.062831856f;
        v66 = 1;
    }

    return v63 + 2 * (v66 + 2 * v41);
}

int ZOMBI::SelectPathPoint()
{
    dword v16[2];
    v16[0] = m_22D24;
    m_237FC = 0;
    v16[1] = (dword)-1;

    float start[3];
    start[0] = m_value[0];
    start[1] = 0.3f;
    start[2] = m_value[2];
    for (int i = 0; i < (int)m_23800; ++i)
    {
        VEC3 * p = &m_points[i];
        if (m_service2->v32(start, &p->x, &m_22E18, &m_22E18,
                            &m_22E18, &m_22E0C.x, 1, v16) > 1.0f)
        {
            m_filtered[m_237FC] = m_points[i];
            ++m_237FC;
        }
    }

    if (m_237FC == 0)
    {
        m_237FC = (int)m_23800;
        for (int i = 0; i < (int)m_23800; ++i)
            m_filtered[i] = m_points[i];
    }

    srand((dword)(GetTickCount() + 1) * m_id);
    int result = rand() % m_237FC;
    m_23808 = (dword)result;
    return result;
}

void ZOMBI::UpdateAI(dword delta)
{
    int v21, v22, v10, v11, v12;
    float v23[3];

    if (m_22E44)
    {
        m_23804 = 1;
        m_22E44 = 0;
        m_model->angle += 0.052359879f;
    }

    if (m_23804)
    {
        dword r = (dword)rand();
        dword tick = GetTickCount();
        srand(r * tick % m_id);
        int v6 = SelectPathPoint();
        m_23808 = (dword)v6;
        if (v6 == m_23884)
        {
            int v8 = m_237FC;
            m_23808 = (m_23884 + rand() % v8) % v8;
        }
        int v9 = (int)m_23808;
        m_23804 = 0;
        m_23884 = v9;
    }

    v12 = CheckPathPoint();
    v22 = ScanZombies();
    v21 = ScanMen();
    v10 = AvoidCollisions();
    v11 = v22 | v21 | v10;
    m_22D6F = 1;
    m_22E40 = 0;
    if (v11 == 0)
    {
        v11 = v12;
    }
    else
    {
        v12 = 0;
    }
    if (v10)
        m_23804 = 1;

    if ((v11 & 1) > 0)
    {
        if (v12 == 0)
        {
            m_22D6F = 0;
            m_22D4C = 0.0f;
        }
        if (v10)
        {
            m_22E40 = 1;
            m_22D6F = 0;
            m_model->angle += 0.057119869f;
        }
        if ((v12 & 1) > 0 && !m_22E40)
        {
            m_22E40 = 1;
            m_22D6F = 0;
        }
        if ((v22 & 1) > 0)
        {
            if (IsFacing((int)m_2387C))
            {
                m_2386C = 1;
                m_model->angle += 0.057119869f;
            }
            else
            {
                float t0 = m_value[0];
                v23[0] = t0;
                float t1 = m_value[0];
                v23[1] = t1;
                float t2 = m_value[0];
                v23[2] = t2;
                m_23894 = m_service3->v01("nSpeech", v23, 0);
                m_22E40 = 1;
            }
        }
        if ((v21 & 1) > 0)
        {
            if (m_2381C == 0)
            {
                int v16 = (int)m_23D08;
                if ((v11 & 2) == 0)
                {
                    if (v16 == 1 || v16 < 0)
                    {
                        m_23D08 = 1;
                        m_model->angle = m_model->angle +
                            (int)(((unsigned int)~v11 >> 1) & 1) *
                            0.057119869f;
                    }
                }
                else
                {
                    if (v16 == 2 || v16 < 0)
                    {
                        m_23D08 = 2;
                        m_model->angle = m_model->angle -
                            (int)(((unsigned int)~v11 >> 2) & 1) *
                            0.057119869f;
                    }
                }
            }
            else
            {
                m_23D08 = (dword)-1;
            }
        }
    }
    else
    {
        if ((v11 & 2) > 0 && m_22D4C > 0.0f)
            m_model->angle += 0.0668424f;
        if ((v11 & 4) > 0 && m_22D4C > 0.0f)
            m_model->angle -= 0.0668424f;
    }

    m_model->x += m_23D0C * m_22D4C;
    m_model->z += m_23D10 * m_22D4C;
}

void ZOMBI::SetRingActions(int a, int b, int c, int d)
{
    if (a >= 0)
        m_ring[((signed char)m_currentIndex + 1) % 15] = a;
    if (b >= 0)
        m_ring[((signed char)m_currentIndex + 2) % 15] = b;
    if (c >= 0)
        m_ring[((signed char)m_currentIndex + 3) % 15] = c;
    if (d >= 0)
        m_ring[((signed char)m_currentIndex + 4) % 15] = d;
}

void ZOMBI::AddTrajectoryPoint(float x, float z)
{
    m_points[m_23800].x = x;
    m_points[m_23800].z = z;
    m_points[m_23800].y = 0.3f;
    ++m_23800;
}

// ---------------------------------------------------------------------------
// Main per-frame update (slot 3) and keyboard/collision hook (slot 4).
// ---------------------------------------------------------------------------

dword ZOMBI::Realize(dword delta)
{
    if (!m_22E20)
        return 1;

    float pos[3];
    pos[0] = m_value[0];
    pos[1] = m_value[1];
    pos[2] = m_value[2];

    dword period = m_23D04 + 35;
    dword newTime = m_23D00 + delta;
    dword newElapsed = m_22E48 + delta;
    m_22458 = newTime;
    m_22E48 = newElapsed;
    m_23D00 = newTime % period;

    int actionUpdates = 0;
    if (m_22458 / period)
    {
        do
        {
            if (m_frame == 54.0f)
                m_22D71 = 0;

            m_22D4C = 0.0f;

            if (m_frame >= 0.0f && m_frame < 10.0f)
                m_22D4C = m_actions[(int)m_ring[(signed char)m_currentIndex]].speed *
                          0.00010000000474974513f * m_frame;
            if (m_frame > 30.0f && m_frame < 40.0f)
                m_22D4C = m_actions[(int)m_ring[(signed char)m_currentIndex]].speed *
                          0.00010000000474974513f * (40.0f - m_frame);
            if (m_frame >= 10.0f && m_frame <= 30.0f)
                m_22D4C = m_actions[(int)m_ring[(signed char)m_currentIndex]].speed *
                          0.001f;
            if (m_frame >= 40.0f && m_frame <= 55.0f)
                m_22D4C = -m_actions[(int)m_ring[(signed char)m_currentIndex]].speed *
                          0.0005f;

            if (m_ring[(signed char)m_currentIndex] == 0)
                m_22D4C = 0.0f;
            if (m_ring[(signed char)m_currentIndex] == 10)
                m_22D4C = m_actions[10].speed * 0.0005f;
            if (m_ring[(signed char)m_currentIndex] == 11)
                m_22D4C = -m_actions[11].speed * 0.0005f;
            if (m_ring[(signed char)m_currentIndex] == 0)
                m_22D4C = 0.0f;

            m_22D4C *= 0.5f;
            if (m_22D84 == 0)
            {
                m_22D6F = 0;
                m_22D4C = 0.0f;
                m_23868 = 2;
            }
            else if (!m_2381C)
            {
                UpdateAI(m_22E48);
            }

            if (m_23814)
            {
                m_22D6F = 0;
                int id = (int)m_23820;
                if (id >= 0)
                {
                    ZOMBI_ENTITY_OBJ * obj =
                        (ZOMBI_ENTITY_OBJ *)m_api->v40((dword)id);
                    float dx = obj->x - m_model->x;
                    float dz = obj->z - m_model->z;
                    double c = cos(m_model->angle);
                    double s = sin(m_model->angle);
                    float fwd = dx * s + dz * c;
                    float side = dx * c - dz * s;
                    if (fwd < 0.0f && fabs(side) < 0.06283185482025147)
                        m_model->angle += 0.052359879f;
                    if (fabs(side) < 0.06283185482025147)
                    {
                        int v24 = (int)m_23868;
                        m_23814 = 0;
                        if (v24 == 0)
                            m_2386C = 1;
                    }
                    if (side > 0.062831856f)
                        m_model->angle += 0.052359879f;
                    if (side < -0.062831856f)
                        m_model->angle -= 0.052359879f;
                }
            }

            if (m_23818)
            {
                m_22D6F = 0;
                float dx = m_2380C - m_model->x;
                float dz = m_23810 - m_model->z;
                double c = cos(m_model->angle);
                double s = sin(m_model->angle);
                float fwd = dx * s + dz * c;
                float side = dx * c - dz * s;
                if (fwd < 0.0f && fabs(side) < 0.06283185482025147)
                    m_model->angle += 0.052359879f;
                if (fabs(side) < 0.06283185482025147)
                {
                    m_23818 = 0;
                    m_23868 = 0;
                    m_22E40 = 0;
                }
                if (side > 0.062831856f)
                    m_model->angle += 0.052359879f;
                if (side < -0.062831856f)
                    m_model->angle -= 0.052359879f;
            }

            if (m_2381C)
            {
                m_22D6F = 0;
                m_22D4C = 0.0f;
                srand(GetTickCount());
                m_22E40 = rand() % 10 + 3;
            }

            if (m_22D6F)
            {
                if (m_ring[(signed char)m_currentIndex] > 1 &&
                    m_ring[(signed char)m_currentIndex] <= 3)
                    SetRingActions(3, -1, -1, -1);
                else
                    SetRingActions(2, -1, -1, -1);
                if (m_22CF0)
                    m_model->angle += 0.052359879f;
                if (m_22CF4)
                    m_model->angle -= 0.052359879f;
            }
            else
            {
                if (m_ring[(signed char)m_currentIndex] >= 2 &&
                    m_ring[(signed char)m_currentIndex] <= 3)
                {
                    SetRingActions(4, -1, -1, -1);
                }
                else
                {
                    if (m_23864)
                    {
                        m_23868 = 0;
                        SetRingActions(rand() % 4 + 29, 1, -1, -1);
                    }
                    if (m_23868)
                    {
                        m_23864 = 0;
                        if (rand() % 5)
                            SetRingActions(1, 1, -1, -1);
                        else
                            SetRingActions(rand() % 3 + 24, 1, -1, -1);
                    }
                    if (m_2386C)
                    {
                        m_23864 = 0;
                        m_23868 = 0;
                        SetRingActions(rand() % 2 + 27, 1, -1, -1);
                    }
                    if (!m_2386C && !m_23868 && !m_23864)
                        SetRingActions(1, -1, -1, -1);
                }
            }

            if ((float)(m_actions[(int)m_ring[(signed char)m_currentIndex]].end_action - 1) == m_frame &&
                (m_ring[(signed char)m_currentIndex] == 27 ||
                 m_ring[(signed char)m_currentIndex] == 28))
            {
                m_23868 = 1;
                m_2386C = 0;
            }

            if (m_22D84 == 0 && m_23CF8 != 1 && (int)m_22E48 > 19000)
            {
                int r = rand() % 10;
                m_22E48 = (dword)(r * 300);
                if (m_22D84 == 0)
                {
                    if (m_service3->v13("svist") == 0)
                        m_service3->v01("svist", pos, 0);
                }
            }

            if (m_23878)
            {
                if (m_23878 == 1)
                {
                    switch ((int)m_frame)
                    {
                    case 16:
                    case 36:
                    case 56:
                    case 76:
                    case 96:
                        m_service3->v01(m_sndNames[4], pos, 0);
                        break;
                    case 26:
                    case 46:
                    case 66:
                    case 86:
                    case 106:
                        m_service3->v01(m_sndNames[5], pos, 0);
                        break;
                    }
                }
            }
            else
            {
                if (m_frame == 10.0f || m_frame == 30.0f)
                    m_service3->v01(m_sndNames[2], pos, 0);
                if (m_frame == 21.0f || m_frame == 40.0f)
                    m_service3->v01(m_sndNames[3], pos, 0);
            }
            if (m_frame == 12.0f || m_frame == 32.0f)
                m_service3->v01(m_sndNames[5], pos, 0);
            if (m_frame == 21.0f || m_frame == 38.0f)
                m_service3->v01(m_sndNames[4], pos, 0);

            if ((float)m_actionEnd == m_frame)
            {
                m_ring[(signed char)m_currentIndex] = 1;
                m_currentIndex =
                    (char)(m_currentIndex + 1) % 15;
                int act = (int)m_ring[(signed char)m_currentIndex];
                m_frame = (float)m_actions[act].start_action;
                m_actionEnd = (dword)m_actions[act].end_action;
                int v45 = (int)m_22E40;
                if (v45 > 0)
                {
                    int v46 = v45 - 1;
                    m_22E40 = (dword)v46;
                    if (v46 == 0)
                    {
                        m_22E44 = 1;
                        m_2381C = 0;
                        m_23880 = 1;
                        m_api->v46(0x2398, m_id, 0, 0);
                    }
                    else
                    {
                        m_22E44 = 0;
                    }
                }
                dword v48 = m_22D2C;
                m_22D04 = 0;
                m_22D10 = 0;
                m_22D0C = 0;
                if ((int)v48 > 0)
                    m_api->v46(0x2382, v48, 0, "l",
                               m_ring[(signed char)m_currentIndex]);
            }

            if (m_frame < 241.0f)
            {
                int j;
                for (j = 0; j < (int)m_sab2Count; ++j)
                    m_sab2[j]->m_flags |= 2;
                for (j = 0; j < (int)m_sab1Count; ++j)
                    m_sab1[j]->m_flags &= ~2u;
            }
            else
            {
                int j;
                for (j = 0; j < (int)m_sab1Count; ++j)
                    m_sab1[j]->m_flags |= 2;
                for (j = 0; j < (int)m_sab2Count; ++j)
                    m_sab2[j]->m_flags &= ~2u;
            }

            m_22D40 = m_22460;
            if (m_actions[(int)m_ring[(signed char)m_currentIndex]].start_action ==
                m_actions[(int)m_ring[(signed char)m_currentIndex]].end_action)
                m_service2->v23(m_22D40, m_frame);
            if (m_actions[(int)m_ring[(signed char)m_currentIndex]].start_action <
                m_actions[(int)m_ring[(signed char)m_currentIndex]].end_action)
            {
                m_frame += 0.5f;
                m_service2->v23(m_22D40, m_frame);
            }
            if (m_actions[(int)m_ring[(signed char)m_currentIndex]].start_action >
                m_actions[(int)m_ring[(signed char)m_currentIndex]].end_action)
            {
                m_frame -= 0.5f;
                m_service2->v23(m_22D40, m_frame);
            }

            m_value[1] = m_model->y;
            m_value[4] = m_model->angle;
            m_value[0] = m_model->x;
            m_15C = m_model->z;
            m_value[2] = m_model->z;
            m_160 = m_model->angle;
            m_158 = m_model->x;
            ++actionUpdates;
            dword quotient = m_22458 / period;
            m_164 = m_23808;
            if ((dword)actionUpdates < quotient)
                continue;
            break;
        } while (true);
    }

    if (m_22458 / period)
        m_22458 = 0;
    return 1;
}

dword ZOMBI::f4(dword a2, dword a3)
{
    float outA;
    float r1, r2, r3, r4, r5;
    dword trace[2];
    float start[3];
    float tmp[3];
    float outB[3];
    float base_low[3];
    float low[3];
    float probe1[3];
    float probe2[3];
    float base_high[3];

    if (!m_22E20)
        return 1;
    if (GetAsyncKeyState(0xDD) < 0)
    {
        m_service2->v26(m_model->m_04);
        return 0;
    }

    dword v7 = m_api->v73(a3);
    ZOMBI_SCENE_OBJ * obj = (ZOMBI_SCENE_OBJ *)m_api->v75(v7);
    if (!obj)
        return 0;

    int landId = (int)m_api->v42("land_sector", 0);
    ZOMBI_LAND_SECTOR * land =
        (ZOMBI_LAND_SECTOR *)m_api->v40((dword)landId);

    trace[0] = land->m_5228;
    trace[1] = (dword)-1;
    tmp[1] = 1.75f;

    start[0] = sin(obj->angle) * 0.06 + obj->x;
    start[1] = obj->y;
    start[2] = cos(obj->angle) * 0.06 + obj->z;

    low[0] = start[0];
    low[1] = start[1];
    low[2] = start[2];
    low[1] = 0.03f;

    probe1[0] = sin(obj->angle + 1.5707964f) * 0.25 + m_model->m_B4[0];
    probe1[1] = 0.75f;
    probe1[2] = cos(obj->angle + 1.5707964f) * 0.25 + m_model->m_B4[2];

    probe2[0] = sin(obj->angle - 1.5707964f) * 0.25 + m_model->m_B4[0];
    probe2[1] = 0.75f;
    probe2[2] = cos(obj->angle - 1.5707964f) * 0.25 + m_model->m_B4[2];

    tmp[0] = m_model->m_B4[0];
    tmp[2] = m_model->m_B4[2];
    base_high[0] = tmp[0];
    base_high[1] = tmp[1];
    base_high[2] = tmp[2];

    tmp[1] = 0.03f;
    tmp[0] = m_model->m_B4[0];
    tmp[2] = m_model->m_B4[2];
    base_low[0] = tmp[0];
    base_low[1] = tmp[1];
    base_low[2] = tmp[2];

    r1 = m_service2->v32(start, probe1, &outA, &outA, &outA, outB, 1, trace);
    r2 = m_service2->v32(start, probe2, &outA, &outA, &outA, outB, 1, trace);
    r3 = m_service2->v32(start, base_high, &outA, &outA, &outA, outB, 1, trace);
    r4 = m_service2->v32(start, base_low, &outA, &outA, &outA, outB, 1, trace);
    r5 = m_service2->v32(low, base_low, &outA, &outA, &outA, outB, 1, trace);

    if (r1 > 1.0f || r2 > 1.0f || r3 > 1.0f || r4 > 1.0f || r5 > 1.0f)
    {
        m_service2->v26(m_model->m_04);
        m_23CFC = 900;
    }
    else
    {
        dword v29 = m_23CFC - a2;
        m_23CFC = v29;
        if ((int)v29 <= 0)
            m_23CFC = 0;
    }
    if ((int)m_23CFC > 0)
        m_service2->v26(m_model->m_04);
    return 1;
}

void ZOMBI::LoadActions(const char * filename)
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
        "0"
    };
    char String2[200];
    char String1[100];
    char v81[200];

    strcpy(String2, filename);
    int len = (int)strlen(String2) + 1;
    int pos = len - 1;
    if (String2[pos] != '\\')
    {
        do
            --pos;
        while (pos >= 0 && String2[pos] != '\\');
    }
    strcpy(v81, &String2[pos + 1]);
    strcpy(String2, v81);

    if (m_idf.Open("RESOURCE\\WORLDS\\anim_types.idf"))
    {
        if (m_idf.m_recordCount >= 0)
        {
            int rec = 0;
            for (;;)
            {
                const char * nm = m_idf.FindField(rec, "name");
                if (!_strcmpi(nm, String2))
                {
                    strcpy(v81, "RESOURCE\\WORLDS\\CHARACTERS\\");
                    strcat(v81, m_idf.FindField(rec, "anim_file"));
                    strcpy(String1, m_idf.FindField(rec, "anim_file"));
                    break;
                }
                if (++rec > m_idf.m_recordCount)
                    break;
            }
        }
        m_idf.Close();
        if (!_strcmpi(String1, "traktir_man.idf"))
            m_23CF8 = 1;
        if (!_strcmpi(String1, "null"))
        {
            m_23CF8 = 1;
        }
        else if (m_idf.Open(v81))
        {
            int record = 0;
            memset(m_actions, 0, 0x578);
            while (strlen(m_idf.FindField(record, "name")) != 1)
            {
                int index = 0;
                char * p = names[0];
                bool skip = false;
                for (;;)
                {
                    const char * nm = m_idf.FindField(record, "name");
                    if (!_strcmpi(nm, p))
                        break;
                    if (!_strcmpi(p, "0"))
                    {
                        skip = true;
                        break;
                    }
                    ++index;
                    p += 40;
                }
                if (!skip)
                {
                    sscanf(m_idf.FindField(record, "name"), "%s",
                           m_actions[index].name);
                    sscanf(m_idf.FindField(record, "start_action"), "%d",
                           &m_actions[index].start_action);
                    sscanf(m_idf.FindField(record, "end_action"), "%d",
                           &m_actions[index].end_action);
                    sscanf(m_idf.FindField(record, "speed"), "%d",
                           &m_actions[index].speed);
                }
                ++record;
            }
            m_idf.Close();
        }
    }
}

void ZOMBI::LoadSounds(const char * name)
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

