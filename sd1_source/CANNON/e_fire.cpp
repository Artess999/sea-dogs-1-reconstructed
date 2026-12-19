#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "CANNON.h"
#include "CANNON_data.h"

static float NormalizeAngle(double angle)
{
    float a = (float)angle;
    if (a >= 6.283185307179586)
    {
        int k = (int)(a * 0.15915494309189535);
        a = (float)(a - (double)(2 * k) * 3.141592653589793);
    }
    if (a < 0.0f)
    {
        int k = (int)-(a * 0.15915494309189535);
        a = (float)((double)(2 * k) * 3.141592653589793 + a +
                    6.283185307179586);
    }
    return a;
}

static float BearingRaw(float ax, float az, float bx, float bz)
{
    float dx = bx - ax;
    if (dx == 0.0f)
        return 0.0f;
    float dz = bz - az;
    float slope = dz / dx;
    double a = atan2(slope, 1.0);
    if (bx <= ax)
        return (float)(4.71238898038469 - a);
    return (float)(1.570796326794897 - a);
}

void CANNON::FireSingleCannon(long idx)
{
    try
    {
        if (idx < 0 || idx >= 128)
            return;
        CANNON_GUN *gun = &m_guns[idx];
        if (!gun->m_active)
            return;

        CANNON_VEC3 p;
        p.x = gun->v1.z * m_matrix[8] + gun->v1.y * m_matrix[4] +
              gun->v1.x * m_matrix[0] + m_matrix[12];
        p.y = gun->v1.z * m_matrix[9] + gun->v1.y * m_matrix[5] +
              gun->v1.x * m_matrix[1] + m_matrix[13];
        p.z = gun->v1.z * m_matrix[10] + gun->v1.y * m_matrix[6] +
              gun->v1.x * m_matrix[2] + m_matrix[14];

        float angle1 = gun->v2.x + m_104[0];
        float angle2 = gun->v2.y + m_104[1];

        int bort = gun->m_bort;
        CANNON_BORT *bortPtr = &m_borts[bort];
        CANNON_VEC3 aim = bortPtr->aim;
        float range = m_fireRangeMod * bortPtr->m_2C;
        float dist = (float)sqrt((p.z - aim.z) * (p.z - aim.z) +
                                 (p.x - aim.x) * (p.x - aim.x));
        if (dist <= 0.0f)
            return;

        float pitch;
        if (m_354A0)
        {
            pitch = bortPtr->m_0C;
            if (!CheckAngleX(bort, pitch))
                return;
            pitch = -pitch;
        }
        else
        {
            float slope = (aim.y - p.y) / dist;
            float t = dist * 4.9050002f / (range * range);
            float d = 1.0f - (t + slope) * t * 4.0f;
            if (d < 0.0f)
                return;
            pitch = (float)atan2((1.0f - (float)sqrt(d)) / (t + t), 1.0);
        }

        float spread = bortPtr->m_10;
        float factor = m_3552C * 0.62f - 0.44f;
        float df;
        if (dist <= 0.8f)
        {
            df = dist * 0.12500003f + 1.0f;
        }
        else
        {
            df = 1.0f - (dist - 0.8f) * 0.099009901f;
            if (df < 0.0f)
                df = 0.0f;
        }
        factor *= df;
        switch (bort)
        {
        case 1:
            spread -= factor * gun->v1.z;
            break;
        case 2:
            spread += factor * gun->v1.x;
            break;
        case 3:
            spread += factor * gun->v1.z;
            break;
        }

        float scatter = (1.1f - m_3552C) * bortPtr->m_34;
        float f1 = (float)(rand() + rand() - 0x8000) * 1.5258789e-5f *
                   scatter + pitch;
        float f2 = (float)(rand() + rand() - 0x8000) * 1.5258789e-5f *
                   scatter + spread;

        int ballisticId = (int)m_api->v35(g_aBallistic, 33, 0);
        float rndR = ((float)(rand() + rand() - 0x8000) * 1.5258789e-5f *
                      0.05f + 1.0f) * range;
        m_api->v46(14, ballisticId, m_id, g_aLFffFfFf, m_34,
                   p.x, p.y, p.z, f1, f2, rndR, bortPtr->m_30);

        int cloudId = (int)m_api->v35(g_aCanclouds, 40, 0);
        m_api->v46(14, cloudId, 0, g_aFfffff, p.x, p.y, p.z,
                   angle1, f2, 0.0);

        float c1 = (float)cos(angle1);
        float s1 = (float)sin(angle1);
        float c2 = (float)cos(angle2);
        float s2 = (float)sin(angle2);
        AddLight(p.x, p.y, p.z, c1 * s2, s1, c1 * c2, gun->v2.y);

        m_service3->v01(g_aSfire, &p, 0);
        if (m_354A0)
            m_api->v46(0x666, m_ship->m_1BC, m_id, g_aFf, 0.3f, 0.02f);

        gun->m_active = 0;
        CANNON_BORT *bp = &m_borts[gun->m_bort];
        bp->m_18 = (int)(((float)bp->m_28 - m_35530) /
                         (float)bp->m_1C + (float)bp->m_18);
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::FireSingleCannon(long idx)");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::FireSingleCannon(long idx)");
        throw;
    }
}

void CANNON::Fire()
{
    try
    {
        dword rayResult[2];
        if (m_planeId > 0 && m_ship->m_1C4 != 1)
        {
            rayResult[1] = (dword)m_api->v46(2300, m_planeId, m_id,
                                      g_s10013228, m_ship->m_1BC);
            if (!rayResult[1] ||
                (((CANNON_HIT_RECORD *)rayResult[1])->m_flags & 6))
                return;
        }

        int fired = 0;
        int ammo = (int)m_ship->GetItemCount(m_ship->m_name);
        CANNON_ENTITY *camera = (CANNON_ENTITY *)m_api->v40(m_cameraId);
        if (!camera)
            return;

        if (!m_354A0)
        {
            GetMaximumDistance();
            CANNON_ENTITY *shooter = (CANNON_ENTITY *)m_api->v40((dword)m_ship->m_1BC);
            if (!shooter)
                return;
            for (int ti = 0; ti < m_targetCount; ++ti)
            {
                CANNON_TARGET_RECORD *rec = &m_targets[ti];
                if ((dword)m_ship->m_1BC == rec->id)
                    continue;
                CANNON_ENTITY *target = (CANNON_ENTITY *)m_api->v40(rec->id);
                if (!target)
                    continue;
                if (target->m_40 & 8)
                    continue;
                if (!isEnemy((long)rec->id))
                    continue;

                float dx = target->m_140 - shooter->m_140;
                float dz = target->m_148 - shooter->m_148;
                float dist2 = dz * dz + dx * dx;

                float raw = BearingRaw(target->m_140, target->m_148,
                                       shooter->m_140, shooter->m_148);
                float bearing = raw - 3.141592653589793;
                float rel = NormalizeAngle(shooter->m_150 - bearing);
                int bort = GetBortFromAngle(rel);
                if (bort < 0)
                    continue;
                if (GetMaximumDistance(bort) < dist2)
                    continue;

                if (m_gunReadyTimer <= 0 && !fired &&
                    m_ship->m_1C4 == 1 && m_borts[bort].m_18 > 0 &&
                    !m_service3->v13(g_aGnr))
                {
                    m_gunReadyTimer = 4000;
                    m_service3->v01(g_aGnr_0, 0, 0);
                }

                CANNON_BORT *bp = &m_borts[bort];
                if (bp->m_18 > 0 && ammo != 0)
                    continue;

                CANNON_VEC3 src, dst;
                src.x = shooter->m_140;
                src.y = shooter->m_144;
                src.z = shooter->m_148;
                dst.x = target->m_140;
                dst.y = target->m_144;
                dst.z = target->m_148;

                dword filterList[8];
                int n = 0;
                dword modelId = m_api->v05(g_aModel, 0);
                filterList[n] = modelId;
                if (modelId != (dword)-1)
                    ++n;
                dword fortId = m_api->v05(g_aFort_0, 0);
                filterList[n] = fortId;
                if (fortId != (dword)-1)
                    ++n;
                dword islandId = m_api->v05(g_aIsland, 0);
                filterList[n] = islandId;
                if (islandId != (dword)-1)
                    ++n;
                filterList[n++] = (dword)-1;
                filterList[n++] = (dword)m_ship->m_1BC;
                filterList[n++] = (dword)-1;

                byte bufA[16];
                char bufB[12];
                float fraction = m_service2->v32(&src.x, &dst.x, rayResult,
                                                 bufA, bufA,
                                                 (float *)bufB, 24,
                                                 filterList);
                if (fraction <= 1.0f)
                {
                    CANNON_SHIP *sd = ((CANNON_ENTITY *)m_api->v40(rayResult[0]))->m_50;
                    if (sd && isEnemy((long)sd->m_1BC))
                    {
                        if (dist2 <= bp->m_24)
                        {
                            bp->m_24 = dist2;
                            bp->aim.x = target->m_140;
                            float h = target->m_120 * 0.2f;
                            if (m_354F8)
                                h += 0.2f;
                            bp->aim.y = target->m_144 + h;
                            bp->aim.z = target->m_148;
                            while (bp->aim.y > 0.0f &&
                                   !isCanFire(bort, &src, &bp->aim))
                                bp->aim.y -= 0.02f;
                            if (bp->aim.y < 0.0f)
                                bp->aim.y = 0.0f;

                            float raw2 = BearingRaw(target->m_140,
                                                    target->m_148,
                                                    shooter->m_140,
                                                    shooter->m_148);
                            bp->m_10 = NormalizeAngle(
                                raw2 - 3.141592653589793);
                            for (int gi = 0; gi < m_cannonCount; ++gi)
                            {
                                CANNON_GUN *g = &m_guns[gi];
                                if (g->m_bort == bort)
                                {
                                    fired = 1;
                                    g->m_firing = 1;
                                    g->m_timer = rand() % m_35528;
                                }
                            }
                            dword msg = m_api->v47(2007,
                                                   m_ship->m_1BC, 0,
                                                   g_aLl_0, 5, rec->id);
                            CANNON_ENTITY *plane =
                                (CANNON_ENTITY *)m_api->v40((dword)m_planeId);
                            if (plane)
                                plane->ProcessMessage((MESSAGE *)msg);
                        }
                    }
                }
            }

            if (m_fortShots)
            {
                CANNON_ENTITY *fortCannon =
                    (CANNON_ENTITY *)m_api->v40((dword)m_fortCannonId);
                if (fortCannon && isEnemy((long)m_fortId))
                {
                    for (int si = 0; si < m_fortShotCount; ++si)
                    {
                        CANNON_FORT_SHOT *shot = &m_fortShots[si];
                        if (shot->health <= 0.0f)
                            continue;
                        float dx = shot->x - shooter->m_140;
                        float dz = shot->z - shooter->m_148;
                        float dist2 = dz * dz + dx * dx;
                        float raw = BearingRaw(shot->x, shot->z,
                                               shooter->m_140,
                                               shooter->m_148);
                        float bearing = raw - 3.141592653589793;
                        float rel = NormalizeAngle(shooter->m_150 -
                                                   bearing);
                        int bort = GetBortFromAngle(rel);
                        if (bort < 0)
                            continue;
                        CANNON_BORT *bp = &m_borts[bort];
                        if (bp->m_24 < dist2 || bp->m_18 > 0)
                            continue;
                        if (GetMaximumDistance(bort) < dist2)
                            continue;
                        CANNON_VEC3 src;
                        src.x = shooter->m_140;
                        src.y = shooter->m_144;
                        src.z = shooter->m_148;
                        if (!isCanFire(bort, &src,
                                       (CANNON_VEC3 *)shot))
                            continue;
                        bp->m_24 = dist2;
                        bp->aim.x = shot->x;
                        bp->aim.y = shot->y + 0.05f;
                        bp->aim.z = shot->z;
                        float raw2 = BearingRaw(shot->x, shot->z,
                                                shooter->m_140,
                                                shooter->m_148);
                        bp->m_10 = NormalizeAngle(
                            raw2 - 3.141592653589793);
                        fired = 1;
                        for (int gi = 0; gi < m_cannonCount; ++gi)
                        {
                            CANNON_GUN *g = &m_guns[gi];
                            if (g->m_bort == bort)
                            {
                                g->m_firing = 1;
                                g->m_timer = rand() % m_35528;
                            }
                        }
                        dword msg = m_api->v47(2007, m_ship->m_1BC,
                                               0, g_aLl_1, 5,
                                               m_fortCannonId);
                        CANNON_ENTITY *plane =
                            (CANNON_ENTITY *)m_api->v40((dword)m_planeId);
                        if (plane)
                            plane->ProcessMessage((MESSAGE *)msg);
                    }
                }
            }
        }

        if (m_ship->m_1C4 == 1 && !fired && m_354A0)
        {
            float raw = BearingRaw(m_matrix[12], m_matrix[14],
                                   m_354A4, m_354A8);
            float bearing = raw - 3.141592653589793;
            float yaw = NormalizeAngle(camera->m_108 - m_104[1]);
            int bort = GetBortFromAngle(yaw);
            if (m_gunReadyTimer <= 0 && bort >= 0 &&
                m_borts[bort].m_18 > 0 &&
                !m_service3->v13(g_aGnr_1))
            {
                m_gunReadyTimer = 4000;
                m_service3->v01(g_aGnr_2, 0, 0);
            }
            if (bort < 0)
            {
                CalculateAllSkills();
                return;
            }
            CANNON_BORT *bp = &m_borts[bort];
            if (bp->m_18 > 0 && ammo != 0)
            {
                CalculateAllSkills();
                return;
            }
            float radius = (float)(sqrt(GetMaximumDistance()) * 0.5);
            double a = 1.570796326794897 - camera->m_108;
            bp->aim.x = (float)(cos(a) * radius + m_matrix[12]);
            bp->aim.y = 0.1f;
            bp->aim.z = (float)(sin(a) * radius + m_matrix[14]);
            bp->m_0C = NormalizeAngle(camera->m_104);
            if (m_354A0)
                bp->m_10 = NormalizeAngle(raw);
            else
                bp->m_10 = NormalizeAngle(camera->m_108);
            bp->m_14 = NormalizeAngle(camera->m_10C);
            for (int gi = 0; gi < m_cannonCount; ++gi)
            {
                CANNON_GUN *g = &m_guns[gi];
                if (g->m_bort == bort)
                {
                    fired = 1;
                    g->m_firing = 1;
                    g->m_timer = rand() % m_35528;
                }
            }
            if (m_35524 >= 0)
            {
                CANNON_ENTITY *target = (CANNON_ENTITY *)m_api->v40((dword)m_35524);
                if (target)
                {
                    CANNON_SHIP *td = target->m_50;
                    if (m_teamFlags && td)
                        m_teamFlags[td->m_1C8] = 2;
                    int myNation = m_ship->m_1C8;
                    if (myNation != 1)
                    {
                        int tn = td->m_1C8;
                        if (tn == myNation)
                        {
                            int tid = td->m_1BC;
                            if (!isFriend((long)tid))
                            {
                                char buffer[256];
                                sprintf(buffer, g_Format,
                                        m_world.m_nations[tn].name);
                                VAPI_EVENT_OF(m_dispatch)(
                                    m_dispatch, 0x323, 5, 0, g_aS_1,
                                    strlen(buffer) + 1, buffer);
                                m_ship->m_1C8 = 1;
                                int shipId = m_ship->m_1BC;
                                if (shipId >= 0)
                                    VAPI_EVENT_OF(m_dispatch2)(
                                        m_dispatch2, 0x669, shipId, 0, 0);
                                for (int m = 1; m < 8; ++m)
                                {
                                    CANNON_SHIP *fr = m_ship->m_friends[m];
                                    if (fr)
                                    {
                                        fr->m_1C8 = 1;
                                        int fid = fr->m_1BC;
                                        if (fid >= 0)
                                            VAPI_EVENT_OF(m_dispatch2)(
                                                m_dispatch2, 0x669, fid,
                                                0, 0);
                                    }
                                }
                                int squadId = (int)m_api->v42(
                                    g_aSquadControl, 0);
                                m_api->v46(14, squadId, 0, 0);
                            }
                        }
                    }
                }
                dword msg = m_api->v47(2007, m_ship->m_1BC, 0,
                                       g_aLl_2, 5, m_35524);
                CANNON_ENTITY *plane = (CANNON_ENTITY *)m_api->v40((dword)m_planeId);
                if (plane)
                    plane->ProcessMessage((MESSAGE *)msg);
            }
        }

        CalculateAllSkills();
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::Fire()");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::Fire()");
        throw;
    }
}

