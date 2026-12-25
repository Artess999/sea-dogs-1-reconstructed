#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "SHIP.h"

void SHIP::Move(float ftime)
{
    try
    {
        m_state.m_timeAccum += ftime;
        m_waypointElapsed += ftime;

        PLAYER *player = m_player;
        if (player && !player->m_ship.m_hullCur)
        {
            player->m_state &= ~2u;
            if (m_state.m_sinkAngVelX == 0.0f)
            {
                srand(GetTickCount());
                float tilt = (rand() & 1) ? 0.003f : -0.003f;
                m_state.m_sinkAngVelX = tilt / m_box.x;
                float tilt2 = (rand() & 1) ? 0.029999999f : -0.029999999f;
                m_state.m_sinkAngVelZ = tilt2 / m_box.z;
            }

            float sinkStep;
            if (m_state.m_pos.y >= 1.0f)
                sinkStep = ftime;
            else
                sinkStep = (2.0f - m_state.m_pos.y) * ftime;
            m_state.m_pos.y -= sinkStep * 0.0099999998f;

            float angStepX = ftime * m_state.m_sinkAngVelX;
            float angStepY = ftime * m_state.m_sinkAngVelY;
            float angStepZ = ftime * m_state.m_sinkAngVelZ;
            m_state.m_ang.x += angStepX;
            m_state.m_ang.y += angStepY;
            m_state.m_ang.z += angStepZ;

            if (m_sinkSoundHandle != -1 && m_state.m_pos.y < -0.30000001f)
            {
                m_soundService->ControlSound((dword)m_sinkSoundHandle, (void *)1);
                m_sinkSoundHandle = -1;
            }
            if (m_state.m_pos.y < -2.0f)
                player->m_state &= ~1u;

            float sx = ftime * m_state.m_speed.x;
            float sy = ftime * m_state.m_speed.y;
            float sz = ftime * m_state.m_speed.z;
            m_state.m_pos.x += sx * m_matrix.m00 + sy * m_matrix.m10 + sz * m_matrix.m20;
            m_state.m_pos.z += sx * m_matrix.m02 + sy * m_matrix.m12 + sz * m_matrix.m22;

            float damp = (float)pow(0.5, (double)ftime);
            m_state.m_speed.x *= damp;
            m_state.m_speed.y *= damp;
            m_state.m_speed.z *= damp;
            return;
        }

        CVECTOR wind;
        wind.x = 0.0f;
        wind.y = 0.0f;
        wind.z = 0.7f;

        dword coordId = m_api->FindEntityByName(g_strEntityNameCoordinator, 0);
        COORDINATOR_API *coord = (COORDINATOR_API *)m_api->GetEntity(coordId);
        if (coord)
        {
            float windSpeed = coord->GetFloat(0);
            float windAngle = coord->GetFloat(1);
            wind.z = (float)(cos((double)windAngle) * (double)windSpeed);
            wind.x = (float)(sin((double)windAngle) * (double)windSpeed);
        }

        m_savedState = m_state;
        Update(&m_state, &wind, ftime);

        if (m_state.m_flags & 1u)
        {
            m_state.m_steer = 0.0f;
            if (m_steerRight)
            {
                m_state.m_steer = 1.0f;
                m_state.m_flags &= ~0x2Eu;
            }
            if (m_steerLeft)
            {
                m_state.m_steer = -1.0f;
                m_state.m_flags &= ~0x2Eu;
            }
        }

        if (m_state.m_flags & 0x3Eu)
        {
            m_flags &= ~8u;

            CVECTOR backPoint;
            backPoint.x = m_matrix.m30 - m_box.z * m_matrix.m20;
            backPoint.y = -m_box.z * m_matrix.m21;
            backPoint.z = m_matrix.m32 - m_box.z * m_matrix.m22;

            dword targetIds[3];
            targetIds[0] = m_api->FindEntityByName(g_strEntityNameIsland, 0);
            targetIds[1] = m_api->FindEntityByName(g_strEntityNameFort, 0);
            targetIds[2] = 0xFFFFFFFF;

            float scanRange = (m_state.m_speed.z + m_box.z) * 10.0f;

            m_wakeLeftScore = 0.0f;
            m_wakeRightScore = 0.0f;
            for (int sampleIndex = 0; sampleIndex < 20; ++sampleIndex)
            {
                float angle;
                if (sampleIndex < 10)
                    angle = m_value[4] - ((float)sampleIndex + 1.0f) * 0.06f;
                else
                    angle = ((float)(sampleIndex - 10) + 1.0f) * 0.06f + m_value[4];

                float cosA = (float)cos((double)angle);
                float sinA = (float)sin((double)angle);

                CVECTOR startPoint;
                startPoint.x = backPoint.x;
                startPoint.y = backPoint.y;
                startPoint.z = backPoint.z;

                CVECTOR endPoint;
                endPoint.x = backPoint.x + sinA * scanRange;
                endPoint.y = backPoint.y;
                endPoint.z = backPoint.z + cosA * scanRange;

                CVECTOR rayHit;
                dword rayFlag;
                dword rayParam;
                CVECTOR rayNormal;
                float frac =
                    m_renderService->TraceModel((dword)&startPoint, (dword)&endPoint, (dword)&rayHit, (dword)&rayFlag,
                                                (dword)&rayParam, (dword)&rayNormal, 1, (dword)targetIds);
                if (frac > 1.0f)
                    frac = 1.0f;
                m_waveSamples[sampleIndex] = frac;
                float span = 1.0f - frac;
                if (sampleIndex < 10)
                    m_wakeLeftScore += span * (float)sampleIndex * 0.1f;
                else
                    m_wakeRightScore += span * (float)(19 - sampleIndex) * 0.1f;
            }
            m_wakeLeftScore *= 0.22222222f;
            m_wakeRightScore *= 0.22222222f;
            m_forwardRayScore = 0.0f;

            for (int lateralOffset = -2; lateralOffset < 3; ++lateralOffset)
            {
                CVECTOR startPoint;
                startPoint.x = (float)lateralOffset * m_matrix.m00 * m_box.x + m_state.m_pos.x - m_box.z * m_matrix.m20;
                startPoint.y = 0.1f;
                startPoint.z = (float)lateralOffset * m_matrix.m02 * m_box.x + m_state.m_pos.z - m_box.z * m_matrix.m22;

                CVECTOR endPoint;
                endPoint.x = startPoint.x + scanRange * m_matrix.m20;
                endPoint.y = 0.1f;
                endPoint.z = startPoint.z + scanRange * m_matrix.m22;

                CVECTOR rayHit;
                dword rayFlag;
                dword rayParam;
                CVECTOR rayNormal;
                float frac =
                    m_renderService->TraceModel((dword)&startPoint, (dword)&endPoint, (dword)&rayHit, (dword)&rayFlag,
                                                (dword)&rayParam, (dword)&rayNormal, 1, (dword)targetIds);
                if (frac > 1.0f)
                    frac = 1.0f;
                m_forwardRayScore += frac * 0.2f;
            }

            m_flags |= 8u;
            m_state.m_steer = 0.0f;
            if ((m_state.m_flags & 8u) == 0)
                m_state.m_sailState = 1.0f;

            SHIP *enemy = (SHIP *)(dword)m_api->GetEntity(m_state.m_enemyId);
            CVECTOR enemyTarget;
            if (enemy && (m_state.m_flags & 0x10u) == 0)
            {
                int classOffset = 0;
                switch (player->m_ship.m_ammoName[0])
                {
                    case 'G':
                    case 'g':
                        classOffset = 1;
                        break;
                    case 'B':
                    case 'b':
                        classOffset = 2;
                        break;
                    case 'C':
                    case 'c':
                        classOffset = 3;
                        break;
                    default:
                        classOffset = 0;
                        break;
                }
                float avoidRange = g_avoidRangeTable[4 * player->m_ship.m_weaponIndex + classOffset];

                if (enemy->m_serviceId == m_serviceId)
                {
                    enemyTarget.x = enemy->m_state.m_pos.x;
                    enemyTarget.y = enemy->m_state.m_pos.y;
                    enemyTarget.z = enemy->m_state.m_pos.z;

                    CVECTOR toEnemy;
                    toEnemy.x = enemy->m_state.m_pos.x - m_state.m_pos.x;
                    toEnemy.y = enemy->m_state.m_pos.y - m_state.m_pos.y;
                    toEnemy.z = enemy->m_state.m_pos.z - m_state.m_pos.z;
                    float enemyDist = (float)sqrt(toEnemy.LengthSq());
                    CVECTOR dir(toEnemy.x / enemyDist, toEnemy.y / enemyDist, toEnemy.z / enemyDist);

                    if (m_state.m_flags & 8u)
                    {
                        float dx = enemy->m_state.m_pos.x - m_state.m_pos.x;
                        float dy = enemy->m_state.m_pos.y - m_state.m_pos.y;
                        float dz = enemy->m_state.m_pos.z - m_state.m_pos.z;
                        float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
                        if (dist - enemy->m_radius - m_radius > 2.0f)
                        {
                            m_avoidingEnemy = 1;
                            m_state.m_sailState = 1.0f;
                        }

                        dx = enemy->m_state.m_pos.x - m_state.m_pos.x;
                        dy = enemy->m_state.m_pos.y - m_state.m_pos.y;
                        dz = enemy->m_state.m_pos.z - m_state.m_pos.z;
                        dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
                        if (dist - enemy->m_radius - m_radius < 1.0f)
                        {
                            m_avoidingEnemy = 0;
                            m_state.m_sailState = 0.0f;
                        }
                    }
                    else if (m_state.m_flags & 0x20u)
                    {
                        float dx = enemy->m_state.m_pos.x - m_state.m_pos.x;
                        float dy = enemy->m_state.m_pos.y - m_state.m_pos.y;
                        float dz = enemy->m_state.m_pos.z - m_state.m_pos.z;
                        float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
                        if (dist - enemy->m_radius - m_radius > 4.0f)
                            m_avoidingEnemy = 1;

                        dx = enemy->m_state.m_pos.x - m_state.m_pos.x;
                        dy = enemy->m_state.m_pos.y - m_state.m_pos.y;
                        dz = enemy->m_state.m_pos.z - m_state.m_pos.z;
                        dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
                        if (dist - enemy->m_radius - m_radius < 2.0f)
                            m_avoidingEnemy = 0;

                        CVECTOR rayHit;
                        CVECTOR rayNormal;
                        float frac = m_renderService->TraceModel((dword)&m_state.m_pos, (dword)&enemyTarget,
                                                                 (dword)&rayHit, (dword)&rayHit, (dword)&rayHit,
                                                                 (dword)&rayNormal, 1, (dword)targetIds);
                        if (frac <= 1.0f)
                            m_avoidingEnemy = 1;

                        if (m_avoidingEnemy == 1)
                        {
                            m_state.m_steer = dir.x * m_matrix.m00 + dir.y * m_matrix.m01 + dir.z * m_matrix.m02;
                        }
                        else
                        {
                            float range = (enemy->m_box.x + m_box.x) * 1.7f;
                            float sepX = m_state.m_pos.x - enemy->m_state.m_pos.x;
                            float sepY = m_state.m_pos.y - enemy->m_state.m_pos.y;
                            float sepZ = m_state.m_pos.z - enemy->m_state.m_pos.z;
                            float sepDist = (float)sqrt(sepX * sepX + sepY * sepY + sepZ * sepZ);
                            float scale = (sepDist - 1.0f) * 0.7f + 1.0f;
                            if (scale > 1.0f)
                                range *= scale;

                            CVECTOR ownAxis;
                            ownAxis.x = m_matrix.m00;
                            ownAxis.y = m_matrix.m01;
                            ownAxis.z = m_matrix.m02;
                            CVECTOR ownFwd;
                            ownFwd.x = m_matrix.m20;
                            ownFwd.y = m_matrix.m21;
                            ownFwd.z = m_matrix.m22;
                            CVECTOR enemyFwd;
                            enemyFwd.x = enemy->m_matrix.m20;
                            enemyFwd.y = enemy->m_matrix.m21;
                            enemyFwd.z = enemy->m_matrix.m22;

                            CVECTOR pointA;
                            pointA.x = enemy->m_state.m_pos.x + range * ownAxis.x;
                            pointA.y = enemy->m_state.m_pos.y + range * ownAxis.y;
                            pointA.z = enemy->m_state.m_pos.z + range * ownAxis.z;

                            CVECTOR pointADelta;
                            pointADelta.x = pointA.x - m_state.m_pos.x;
                            pointADelta.y = pointA.y - m_state.m_pos.y;
                            pointADelta.z = pointA.z - m_state.m_pos.z;
                            float pointALength = (float)sqrt(pointADelta.LengthSq());
                            CVECTOR pointADir(pointADelta.x / pointALength, pointADelta.y / pointALength,
                                              pointADelta.z / pointALength);
                            float dotA = pointADir.x * enemyFwd.x + pointADir.y * enemyFwd.y + pointADir.z * enemyFwd.z;
                            float absDotA = (float)fabs((double)dotA);
                            CVECTOR point1;
                            point1.x = pointA.x + absDotA * enemyFwd.x;
                            point1.y = pointA.y + absDotA * enemyFwd.y;
                            point1.z = pointA.z + absDotA * enemyFwd.z;

                            CVECTOR pointD;
                            pointD.x = enemy->m_state.m_pos.x - range * ownAxis.x;
                            pointD.y = enemy->m_state.m_pos.y - range * ownAxis.y;
                            pointD.z = enemy->m_state.m_pos.z - range * ownAxis.z;

                            CVECTOR pointDDelta;
                            pointDDelta.x = pointD.x - m_state.m_pos.x;
                            pointDDelta.y = pointD.y - m_state.m_pos.y;
                            pointDDelta.z = pointD.z - m_state.m_pos.z;
                            float pointDLength = (float)sqrt(pointDDelta.LengthSq());
                            CVECTOR pointDDir(pointDDelta.x / pointDLength, pointDDelta.y / pointDLength,
                                              pointDDelta.z / pointDLength);
                            float dotD = pointDDir.x * enemyFwd.x + pointDDir.y * enemyFwd.y + pointDDir.z * enemyFwd.z;
                            float absDotD = (float)fabs((double)dotD);
                            CVECTOR point2;
                            point2.x = pointD.x + absDotD * enemyFwd.x;
                            point2.y = pointD.y + absDotD * enemyFwd.y;
                            point2.z = pointD.z + absDotD * enemyFwd.z;

                            float p1x = m_state.m_pos.x - point1.x;
                            float p1y = m_state.m_pos.y - point1.y;
                            float p1z = m_state.m_pos.z - point1.z;
                            float p1Sq = p1x * p1x + p1y * p1y + p1z * p1z;
                            float p2x = m_state.m_pos.x - point2.x;
                            float p2y = m_state.m_pos.y - point2.y;
                            float p2z = m_state.m_pos.z - point2.z;
                            float p2Sq = p2x * p2x + p2y * p2y + p2z * p2z;

                            if (p2Sq < p1Sq)
                            {
                                CVECTOR steerDelta;
                                steerDelta.x = point1.x - m_state.m_pos.x;
                                steerDelta.y = point1.y - m_state.m_pos.y;
                                steerDelta.z = point1.z - m_state.m_pos.z;
                                float sLen = (float)sqrt(steerDelta.LengthSq());
                                CVECTOR steerDir(steerDelta.x / sLen, steerDelta.y / sLen, steerDelta.z / sLen);
                                m_state.m_steer =
                                    steerDir.x * ownAxis.x + steerDir.y * ownAxis.y + steerDir.z * ownAxis.z;
                                m_state.m_sailState = (float)fabs(
                                    (double)(steerDir.x * ownFwd.x + steerDir.y * ownFwd.y + steerDir.z * ownFwd.z));
                            }
                            else
                            {
                                CVECTOR steerDelta;
                                steerDelta.x = point2.x - m_state.m_pos.x;
                                steerDelta.y = point2.y - m_state.m_pos.y;
                                steerDelta.z = point2.z - m_state.m_pos.z;
                                float sLen = (float)sqrt(steerDelta.LengthSq());
                                CVECTOR steerDir(steerDelta.x / sLen, steerDelta.y / sLen, steerDelta.z / sLen);
                                m_state.m_steer =
                                    steerDir.x * ownAxis.x + steerDir.y * ownAxis.y + steerDir.z * ownAxis.z;
                                m_state.m_sailState = (float)fabs(
                                    (double)(steerDir.x * ownFwd.x + steerDir.y * ownFwd.y + steerDir.z * ownFwd.z));
                            }
                        }
                    }
                    else
                    {
                        float dx = enemy->m_state.m_pos.x - m_state.m_pos.x;
                        float dy = enemy->m_state.m_pos.y - m_state.m_pos.y;
                        float dz = enemy->m_state.m_pos.z - m_state.m_pos.z;
                        float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
                        if (dist - enemy->m_radius - m_radius > avoidRange)
                            m_avoidingEnemy = 1;

                        dx = enemy->m_state.m_pos.x - m_state.m_pos.x;
                        dy = enemy->m_state.m_pos.y - m_state.m_pos.y;
                        dz = enemy->m_state.m_pos.z - m_state.m_pos.z;
                        dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
                        if (dist - enemy->m_radius - m_radius < avoidRange - 2.0f)
                            m_avoidingEnemy = 0;

                        CVECTOR rayHit;
                        CVECTOR rayNormal;
                        float frac = m_renderService->TraceModel((dword)&m_state.m_pos, (dword)&enemyTarget,
                                                                 (dword)&rayHit, (dword)&rayHit, (dword)&rayHit,
                                                                 (dword)&rayNormal, 1, (dword)targetIds);
                        if (frac <= 1.0f)
                            m_avoidingEnemy = 1;

                        if (m_avoidingEnemy == 1)
                        {
                            m_state.m_steer = dir.x * m_matrix.m00 + dir.y * m_matrix.m01 + dir.z * m_matrix.m02;
                        }
                        else
                        {
                            m_state.m_steer = dir.x * m_matrix.m20 + dir.y * m_matrix.m21 + dir.z * m_matrix.m22;
                            float lateral = dir.x * m_matrix.m00 + dir.y * m_matrix.m01 + dir.z * m_matrix.m02;
                            if (lateral > 0.0)
                                m_state.m_steer = -m_state.m_steer;

                            float ex = enemy->m_state.m_pos.x - m_state.m_pos.x;
                            float ey = enemy->m_state.m_pos.y - m_state.m_pos.y;
                            float ez = enemy->m_state.m_pos.z - m_state.m_pos.z;
                            float closeDist = (float)sqrt(ex * ex + ey * ey + ez * ez);
                            if (closeDist < m_radius + 1.0f)
                            {
                                m_state.m_steer = -(m_matrix.m00 * dir.x + m_matrix.m01 * dir.y + m_matrix.m02 * dir.z);
                            }
                        }
                    }
                }
                else
                {
                    enemyTarget.x = enemy->m_matrix.m30;
                    enemyTarget.y = enemy->m_matrix.m31;
                    enemyTarget.z = enemy->m_matrix.m32;

                    CVECTOR enemyDelta;
                    enemyDelta.x = enemyTarget.x - m_state.m_pos.x;
                    enemyDelta.y = enemyTarget.y - m_state.m_pos.y;
                    enemyDelta.z = enemyTarget.z - m_state.m_pos.z;
                    float enemyLen = (float)sqrt(enemyDelta.LengthSq());
                    CVECTOR dir(enemyDelta.x / enemyLen, enemyDelta.y / enemyLen, enemyDelta.z / enemyLen);

                    float dx2 = enemyTarget.x - m_state.m_pos.x;
                    float dy2 = enemyTarget.y - m_state.m_pos.y;
                    float dz2 = enemyTarget.z - m_state.m_pos.z;
                    float enemyWorldDist = (float)sqrt(dx2 * dx2 + dy2 * dy2 + dz2 * dz2);
                    if (enemyWorldDist > avoidRange)
                        m_avoidingEnemy = 1;
                    if (enemyWorldDist < avoidRange * 0.5f)
                        m_avoidingEnemy = 0;

                    CVECTOR rayHit;
                    CVECTOR rayNormal;
                    float frac = m_renderService->TraceModel((dword)&m_state.m_pos, (dword)&enemyTarget, (dword)&rayHit,
                                                             (dword)&rayHit, (dword)&rayHit, (dword)&rayNormal, 1,
                                                             (dword)targetIds);
                    if (frac <= 1.0f)
                        m_avoidingEnemy = 1;

                    if (m_avoidingEnemy == 1)
                    {
                        m_state.m_steer = dir.x * m_matrix.m00 + dir.y * m_matrix.m01 + dir.z * m_matrix.m02;
                        m_avoidingEnemy = 0;
                    }
                    else
                    {
                        m_state.m_steer = dir.x * m_matrix.m20 + dir.y * m_matrix.m21 + dir.z * m_matrix.m22;
                        float lateral = dir.x * m_matrix.m00 + dir.y * m_matrix.m01 + dir.z * m_matrix.m02;
                        if (lateral > 0.0)
                            m_state.m_steer = -m_state.m_steer;

                        float ex = enemyTarget.x - m_state.m_pos.x;
                        float ey = enemyTarget.y - m_state.m_pos.y;
                        float ez = enemyTarget.z - m_state.m_pos.z;
                        float closeDist = (float)sqrt(ex * ex + ey * ey + ez * ez);
                        if (closeDist < 3.0f)
                        {
                            m_state.m_steer = -(m_matrix.m00 * dir.x + m_matrix.m01 * dir.y + m_matrix.m02 * dir.z);
                            m_avoidingEnemy = 0;
                        }
                    }
                }
            }

            try
            {
                if ((int)m_waypointCount > 0)
                {
                    PointMove();
                }
                else
                {
                    if ((m_state.m_flags & 2u) || (((m_state.m_flags & 0x2Cu) != 0) && m_avoidingEnemy == 1))
                    {
                        if (m_requestNavigator == 1)
                        {
                            dword navigatorId = m_api->FindEntityByName(g_strEntityNameNavigator, 0);
                            srand(GetTickCount());

                            CVECTOR navTarget;
                            if (m_state.m_flags & 2u)
                            {
                                navTarget.x = m_state.m_navTargetX;
                                navTarget.y = m_state.m_navTargetY;
                                navTarget.z = m_state.m_navTargetZ;
                            }
                            else
                            {
                                navTarget.x = enemyTarget.x;
                                navTarget.y = enemyTarget.y;
                                navTarget.z = enemyTarget.z;
                            }
                            navTarget.y = 0.0f;

                            m_api->Send_Message(2020, navigatorId, m_id, g_strFormatLongSlice2, m_id, 12, &navTarget,
                                                12, &m_state.m_pos);
                            m_requestNavigator = 0;
                        }
                    }

                    if (((m_state.m_flags & 0x2Cu) != 0) && m_avoidingEnemy == 1)
                    {
                        float tx = enemyTarget.x - m_state.m_pos.x;
                        float ty = enemyTarget.y - m_state.m_pos.y;
                        float tz = enemyTarget.z - m_state.m_pos.z;
                        float targetDist = (float)sqrt(tx * tx + ty * ty + tz * tz);
                        if (targetDist < 3.0f)
                        {
                            if (m_api->GetEntity(m_state.m_enemyId))
                            {
                                SHIP *enemyShip = (SHIP *)(dword)m_api->GetEntity(m_state.m_enemyId);
                                float sx = enemyShip->m_state.m_pos.x - m_state.m_pos.x;
                                float sy = enemyShip->m_state.m_pos.y - m_state.m_pos.y;
                                float sz = enemyShip->m_state.m_pos.z - m_state.m_pos.z;
                                float sLen = (float)sqrt(sx * sx + sy * sy + sz * sz);
                                CVECTOR steerDir(sx / sLen, sy / sLen, sz / sLen);
                                float dotFwd =
                                    steerDir.x * m_matrix.m20 + steerDir.y * m_matrix.m21 + steerDir.z * m_matrix.m22;
                                float dotAxis =
                                    steerDir.x * m_matrix.m00 + steerDir.y * m_matrix.m01 + steerDir.z * m_matrix.m02;
                                if (dotFwd >= 0.0f)
                                {
                                    m_state.m_steer += dotAxis;
                                }
                                else
                                {
                                    if (dotAxis > 0.0)
                                        m_state.m_steer += 1.0;
                                    else
                                        m_state.m_steer -= 1.0;
                                }
                            }
                        }
                    }

                    float extra = 0.0f;
                    float factor = (m_forwardRayScore - 0.4f) * 2.5f;
                    if (factor < 0.0)
                        factor = 0.0f;
                    if (factor > 1.0)
                        factor = 1.0f;
                    m_state.m_sailState *= factor;

                    if (m_state.m_steer >= 0.0)
                    {
                        factor = 1.0f - (m_wakeRightScore - 0.2f) * 1.6666666f;
                        if (factor < 0.0)
                            factor = 0.0f;
                        if (factor > 1.0)
                            factor = 1.0f;
                    }
                    else
                    {
                        factor = 1.0f - (m_wakeLeftScore - 0.2f) * 1.6666666f;
                        if (factor < 0.0)
                            factor = 0.0f;
                        if (factor > 1.0)
                            factor = 1.0f;
                    }

                    float turn = factor * m_state.m_steer;
                    m_state.m_steer = turn;
                    if (m_forwardRayScore < 1.0f)
                    {
                        float sum = m_wakeLeftScore + m_wakeRightScore;
                        float absTurn = (float)fabs((double)turn);
                        extra = (absTurn + absTurn + 1.0f)
                                * ((m_wakeLeftScore - m_wakeRightScore) * 0.5f / (m_forwardRayScore - 0.2f))
                                * (sum * sum);
                    }
                    m_state.m_steer = extra + turn;
                }
            }
            catch (int exceptionCode)
            {
                g_log->AppendTrace((void *)exceptionCode);
                g_log->AppendTrace((void *)"SHIP::request_route");
                throw 0;
            }
            catch (...)
            {
                g_log->AppendTrace((void *)"SHIP::request_route");
                throw;
            }

            try
            {
                SHIP *other = (SHIP *)(dword)m_api->GetEntity(m_api->FindEntityByServiceId(m_serviceId));
                while (other)
                {
                    dword otherId = other->m_id;
                    if (otherId != m_id && (((m_state.m_flags & 0x28u) == 0) || otherId != m_state.m_enemyId))
                    {
                        float otherStep = other->m_state.m_speed.z + other->m_state.m_speed.z;
                        CVECTOR otherFuture;
                        otherFuture.x = other->m_state.m_pos.x + otherStep * other->m_matrix.m20;
                        otherFuture.y = other->m_state.m_pos.y + otherStep * other->m_matrix.m21;
                        otherFuture.z = other->m_state.m_pos.z + otherStep * other->m_matrix.m22;

                        float deltaX = otherFuture.x - m_state.m_pos.x;
                        float deltaY = otherFuture.y - m_state.m_pos.y;
                        float deltaZ = otherFuture.z - m_state.m_pos.z;
                        float distFuture = (float)sqrt(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
                        float gap = distFuture - m_radius - other->m_radius;

                        if (gap > 1.0f)
                        {
                            float dotDeltaFwd = deltaZ * m_matrix.m22 + deltaY * m_matrix.m21 + deltaX * m_matrix.m20;
                            if (dotDeltaFwd >= 0.0f)
                            {
                                float n1x = otherFuture.x - m_state.m_pos.x;
                                float n1y = otherFuture.y - m_state.m_pos.y;
                                float n1z = otherFuture.z - m_state.m_pos.z;
                                float n1Len = (float)sqrt(n1x * n1x + n1y * n1y + n1z * n1z);
                                CVECTOR norm1(n1x / n1Len, n1y / n1Len, n1z / n1Len);
                                float row0Dot =
                                    norm1.x * m_matrix.m00 + norm1.y * m_matrix.m01 + norm1.z * m_matrix.m02;

                                float n2x = otherFuture.x - m_state.m_pos.x;
                                float n2y = otherFuture.y - m_state.m_pos.y;
                                float n2z = otherFuture.z - m_state.m_pos.z;
                                float n2Len = (float)sqrt(n2x * n2x + n2y * n2y + n2z * n2z);
                                CVECTOR norm2(n2x / n2Len, n2y / n2Len, n2z / n2Len);
                                float row2Dot =
                                    norm2.x * m_matrix.m20 + norm2.y * m_matrix.m21 + norm2.z * m_matrix.m22;

                                if (row0Dot >= 0.0f)
                                    m_state.m_steer -= row2Dot / gap;
                                else
                                    m_state.m_steer += row2Dot / gap;
                            }
                        }

                        float n3x = otherFuture.x - m_state.m_pos.x;
                        float n3y = otherFuture.y - m_state.m_pos.y;
                        float n3z = otherFuture.z - m_state.m_pos.z;
                        float n3Len = (float)sqrt(n3x * n3x + n3y * n3y + n3z * n3z);
                        CVECTOR norm3(n3x / n3Len, n3y / n3Len, n3z / n3Len);
                        float steerFwdDot = norm3.x * m_matrix.m20 + norm3.y * m_matrix.m21 + norm3.z * m_matrix.m22;
                        float steerAxisDot = norm3.x * m_matrix.m00 + norm3.y * m_matrix.m01 + norm3.z * m_matrix.m02;

                        float ox = other->m_state.m_pos.x - m_state.m_pos.x;
                        float oy = other->m_state.m_pos.y - m_state.m_pos.y;
                        float oz = other->m_state.m_pos.z - m_state.m_pos.z;
                        float otherStateDist = (float)sqrt(ox * ox + oy * oy + oz * oz);

                        if (steerFwdDot < 0.0f)
                        {
                            float amount = (steerFwdDot + 1.0f) / otherStateDist;
                            if (steerAxisDot > 0.0f)
                                m_state.m_steer -= amount;
                            else
                                m_state.m_steer += amount;
                        }
                        else
                        {
                            float amount = 1.0f / otherStateDist;
                            if (steerAxisDot > 0.0f)
                                m_state.m_steer -= amount;
                            else
                                m_state.m_steer += amount;
                        }

                        if (steerFwdDot > 0.0f)
                        {
                            float followRadius = other->m_state.m_speed.z * 30.0f + other->m_radius;
                            CVECTOR otherLead;
                            otherLead.x = other->m_state.m_pos.x + followRadius * other->m_matrix.m20;
                            otherLead.y = other->m_state.m_pos.y + followRadius * other->m_matrix.m21;
                            otherLead.z = other->m_state.m_pos.z + followRadius * other->m_matrix.m22;

                            float other2Rx = (other->m_matrix.m20 + other->m_matrix.m20) * other->m_radius;
                            float other2Ry = (other->m_matrix.m21 + other->m_matrix.m21) * other->m_radius;
                            float other2Rz = (other->m_matrix.m22 + other->m_matrix.m22) * other->m_radius;
                            CVECTOR otherRear;
                            otherRear.x = other->m_state.m_pos.x - other2Rx;
                            otherRear.y = other->m_state.m_pos.y - other2Ry;
                            otherRear.z = other->m_state.m_pos.z - other2Rz;

                            float lx = otherLead.x - m_state.m_pos.x;
                            float ly = otherLead.y - m_state.m_pos.y;
                            float lz = otherLead.z - m_state.m_pos.z;
                            float cross1x = lz * m_matrix.m21 - ly * m_matrix.m22;
                            float cross1y = lx * m_matrix.m22 - lz * m_matrix.m20;
                            float cross1z = ly * m_matrix.m20 - lx * m_matrix.m21;

                            float rx = otherRear.x - m_state.m_pos.x;
                            float ry = otherRear.y - m_state.m_pos.y;
                            float rz = otherRear.z - m_state.m_pos.z;
                            float cross2x = rz * m_matrix.m21 - ry * m_matrix.m22;
                            float cross2y = rx * m_matrix.m22 - rz * m_matrix.m20;
                            float cross2z = ry * m_matrix.m20 - rx * m_matrix.m21;

                            if (cross1z * cross2z + cross1y * cross2y + cross1x * cross2x < 0.0f)
                            {
                                float ownFollowRadius = m_state.m_speed.z * 30.0f + m_radius;
                                CVECTOR ownLead;
                                ownLead.x = m_state.m_pos.x + ownFollowRadius * m_matrix.m20;
                                ownLead.y = m_state.m_pos.y + ownFollowRadius * m_matrix.m21;
                                ownLead.z = m_state.m_pos.z + ownFollowRadius * m_matrix.m22;

                                float own2Rx = (m_matrix.m20 + m_matrix.m20) * m_radius;
                                float own2Ry = (m_matrix.m21 + m_matrix.m21) * m_radius;
                                float own2Rz = (m_matrix.m22 + m_matrix.m22) * m_radius;
                                CVECTOR ownRear;
                                ownRear.x = m_state.m_pos.x - own2Rx;
                                ownRear.y = m_state.m_pos.y - own2Ry;
                                ownRear.z = m_state.m_pos.z - own2Rz;

                                float cx = ownRear.x - other->m_state.m_pos.x;
                                float cy = ownRear.y - other->m_state.m_pos.y;
                                float cz = ownRear.z - other->m_state.m_pos.z;
                                float cross3x = cz * other->m_matrix.m21 - cy * other->m_matrix.m22;
                                float cross3y = cx * other->m_matrix.m22 - cz * other->m_matrix.m20;
                                float cross3z = cy * other->m_matrix.m20 - cx * other->m_matrix.m21;

                                float dx = ownLead.x - other->m_state.m_pos.x;
                                float dy = ownLead.y - other->m_state.m_pos.y;
                                float dz = ownLead.z - other->m_state.m_pos.z;
                                float cross4x = dz * other->m_matrix.m21 - dy * other->m_matrix.m22;
                                float cross4y = dx * other->m_matrix.m22 - dz * other->m_matrix.m20;
                                float cross4z = dy * other->m_matrix.m20 - dx * other->m_matrix.m21;

                                if (cross3z * cross4z + cross3y * cross4y + cross3x * cross4x < 0.0f)
                                {
                                    float sail = gap * m_state.m_sailState * 0.5f;
                                    m_state.m_sailState = sail;
                                    if (sail <= 0.0f)
                                        m_state.m_sailState = sail - 0.2f;
                                    else
                                        m_state.m_sailState = sail + 0.2f;
                                }
                            }
                        }
                    }

                    other = (SHIP *)(dword)m_api->GetEntity(m_api->SelectNextEntity());
                }
            }
            catch (int exceptionCode)
            {
                g_log->AppendTrace((void *)exceptionCode);
                g_log->AppendTrace((void *)"SHIP::ship-ship_move");
                throw 0;
            }
            catch (...)
            {
                g_log->AppendTrace((void *)"SHIP::ship-ship_move");
                throw;
            }

            SHIP *entity = (SHIP *)(dword)m_api->GetEntity(m_state.m_entityId);
            if (entity)
            {
                float ex = m_state.m_pos.x - entity->m_state.m_pos.x;
                float ey = m_state.m_pos.y - entity->m_state.m_pos.y;
                float ez = m_state.m_pos.z - entity->m_state.m_pos.z;
                float dist = (float)sqrt(ex * ex + ey * ey + ez * ez);
                float factor = 1.0f - (dist - 2.0f) * 0.11111111f;
                m_state.m_sailState *= factor;
            }

            if (m_state.m_sailState > 1.0f)
                m_state.m_sailState = 1.0f;
            if (m_state.m_sailState < 0.0f)
                m_state.m_sailState = 0.0f;

            if (m_state.m_sailState >= 0.1)
            {
                if (m_state.m_sailState <= 0.9)
                    m_state.m_sailLevel = 1;
                else
                    m_state.m_sailLevel = 2;
            }
            else
            {
                m_state.m_sailLevel = 0;
            }

            for (int entryIndex = 0; entryIndex < m_entryCount; ++entryIndex)
            {
                SHIP_ENTRY *entry = &m_entries[entryIndex];
                if (entry->m_type == 0xCA)
                {
                    bool active;
                    int level = m_state.m_sailLevel;
                    if (level == 0)
                        active = true;
                    else if (level == 1)
                        active = (entry->m_subtype == 1 || entry->m_subtype == 4);
                    else
                        active = false;

                    m_api->Send_Message(21, entry->m_entityId, 0, (char *)"l", 4098 - (active ? 1 : 0));
                }
            }
        }

        if (m_state.m_steer > 1.0f)
            m_state.m_steer = 1.0f;
        if (m_state.m_steer < -1.0f)
            m_state.m_steer = -1.0f;
        if (m_state.m_sailState > 1.0f)
            m_state.m_sailState = 1.0f;
        if (m_state.m_sailState < 0.0f)
            m_state.m_sailState = 0.0f;

        if (ftime > 0.1f)
            WaveMotion(0.1f);
        else
            WaveMotion(ftime);
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)"SHIP::Move(float ftime)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"SHIP::Move(float ftime)");
        throw;
    }
}

void SHIP::PointMove()
{
    try
    {
        if ((m_wakeLeftScore - m_wakeRightScore) * m_waypointTurnDir < 0.0 && m_wakeRightScore + m_wakeLeftScore > 0.3f
            && (m_wakeLeftScore / m_wakeRightScore > 4.0f || m_wakeRightScore / m_wakeLeftScore > 4.0f))
        {
            m_waypointTurnDir = 0.0f;
        }

        if (m_waypointTurnDir == 0.0f)
        {
            float frontCosine;
            {
                float localSideZ = m_matrix.m02;
                float sideDirY = m_matrix.m01;
                float localSideX = m_matrix.m00;
                CVECTOR *waypointIterator = &((CVECTOR *)m_waypoints)[m_waypointIndex];
                float dx = waypointIterator->x - m_state.m_pos.x;
                float dy = waypointIterator->y - m_state.m_pos.y;
                float dz = waypointIterator->z - m_state.m_pos.z;
                float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
                CVECTOR dir(dx / dist, dy / dist, dz / dist);

                float dot = dir.x * localSideX + dir.y * sideDirY + dir.z * localSideZ;
                float heading = dot + dot;
                m_state.m_steer = heading;
                m_state.m_steer = heading * heading * heading;
            }
            {
                float forwardVecX = m_matrix.m20;
                float forwardVecY = m_matrix.m21;
                float forwardVecZ = m_matrix.m22;
                CVECTOR *waypointIterator = &((CVECTOR *)m_waypoints)[m_waypointIndex];
                float dx = waypointIterator->x - m_state.m_pos.x;
                float dy = waypointIterator->y - m_state.m_pos.y;
                float dz = waypointIterator->z - m_state.m_pos.z;
                float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
                CVECTOR dir(dx / dist, dy / dist, dz / dist);

                frontCosine = dir.x * forwardVecX + dir.y * forwardVecY + dir.z * forwardVecZ;
            }

            if (frontCosine < 0.5f)
            {
                if (m_state.m_steer < 0.0)
                    m_state.m_steer = -9.0f;
                else
                    m_state.m_steer = 9.0f;
            }

            if (m_wakeRightScore + m_wakeLeftScore != 0.0)
            {
                CVECTOR *waypointIterator = &((CVECTOR *)m_waypoints)[m_waypointIndex];
                float dx = waypointIterator->x - m_state.m_pos.x;
                float dy = waypointIterator->y - m_state.m_pos.y;
                float dz = waypointIterator->z - m_state.m_pos.z;
                float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);

                if (dist > 1.0f && frontCosine < -0.3f
                    && (m_wakeLeftScore / m_wakeRightScore > 4.0f || m_wakeRightScore / m_wakeLeftScore > 4.0f)
                    && (m_wakeLeftScore - m_wakeRightScore) * m_state.m_steer < 0.0)
                {
                    if (m_wakeLeftScore == 0.0)
                        m_waypointTurnDir = -1.0f;
                    else
                        m_waypointTurnDir = 1.0f;
                }
            }

            {
                CVECTOR *waypointIterator = &((CVECTOR *)m_waypoints)[m_waypointIndex];
                float dx = waypointIterator->x - m_state.m_pos.x;
                float dy = waypointIterator->y - m_state.m_pos.y;
                float dz = waypointIterator->z - m_state.m_pos.z;
                float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
                int nextIndex = (int)m_waypointIndex + 1;

                if (nextIndex < (int)m_waypointCount && dist < 1.7f && dist > 0.33f)
                {
                    CVECTOR *selectedPoint = &((CVECTOR *)m_waypoints)[m_waypointIndex];
                    float cdx = selectedPoint->x - m_state.m_pos.x;
                    float cdy = selectedPoint->y - m_state.m_pos.y;
                    float cdz = selectedPoint->z - m_state.m_pos.z;
                    float cdist = (float)sqrt(cdx * cdx + cdy * cdy + cdz * cdz);
                    CVECTOR curDir(cdx / cdist, cdy / cdist, cdz / cdist);

                    CVECTOR *points = (CVECTOR *)m_waypoints;
                    CVECTOR *segNext = &points[m_waypointIndex + 1];
                    CVECTOR *segCur = &points[m_waypointIndex];
                    float ndx = segNext->x - segCur->x;
                    float ndy = segNext->y - segCur->y;
                    float ndz = segNext->z - segCur->z;
                    float ndist = (float)sqrt(ndx * ndx + ndy * ndy + ndz * ndz);
                    CVECTOR nextDir(ndx / ndist, ndy / ndist, ndz / ndist);

                    float cosAngle = curDir.x * nextDir.x + curDir.y * nextDir.y + curDir.z * nextDir.z;
                    float angle = (float)acos(cosAngle);

                    float forwardVecX = m_matrix.m20;
                    float forwardVecY = m_matrix.m21;
                    float forwardVecZ = m_matrix.m22;

                    CVECTOR *targetPoint = &((CVECTOR *)m_waypoints)[m_waypointIndex];
                    float ddx = targetPoint->x - m_state.m_pos.x;
                    float ddy = targetPoint->y - m_state.m_pos.y;
                    float ddz = targetPoint->z - m_state.m_pos.z;
                    float ddist = (float)sqrt(ddx * ddx + ddy * ddy + ddz * ddz);
                    CVECTOR dir(ddx / ddist, ddy / ddist, ddz / ddist);
                    float dotDir = dir.x * forwardVecX + dir.y * forwardVecY + dir.z * forwardVecZ;

                    m_state.m_sailState = (((0.2f / m_state.m_speed.z) * 0.636942625f) / angle) * dotDir + 0.1f;
                }
            }
        }
        else
        {
            m_state.m_steer = m_waypointTurnDir;
            m_state.m_sailState = 0.1f;

            float forwardVecZ = m_matrix.m22;
            float forwardVecY = m_matrix.m21;
            float forwardVecX = m_matrix.m20;
            CVECTOR *waypointIterator = &((CVECTOR *)m_waypoints)[m_waypointIndex];
            float dx = waypointIterator->x - m_state.m_pos.x;
            float dy = waypointIterator->y - m_state.m_pos.y;
            float dz = waypointIterator->z - m_state.m_pos.z;
            float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
            float nx = dx / dist;
            float ny = dy / dist;
            float nz = dz / dist;
            float dot = nx * forwardVecX + ny * forwardVecY + nz * forwardVecZ;

            if (dot > 0.5f)
                m_waypointTurnDir = 0.0f;
        }

        {
            CVECTOR *waypointIterator = &((CVECTOR *)m_waypoints)[m_waypointIndex];
            float dx = waypointIterator->x - m_state.m_pos.x;
            float dy = waypointIterator->y - m_state.m_pos.y;
            float dz = waypointIterator->z - m_state.m_pos.z;
            float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
            float nx = dx / dist;
            float ny = dy / dist;
            float nz = dz / dist;
            int nextIndex = (int)m_waypointIndex + 1;

            if (nextIndex < (int)m_waypointCount)
            {
                CVECTOR *upcomingWaypoint = &((CVECTOR *)m_waypoints)[nextIndex];
                float ndx = upcomingWaypoint->x - m_state.m_pos.x;
                float ndy = upcomingWaypoint->y - m_state.m_pos.y;
                float ndz = upcomingWaypoint->z - m_state.m_pos.z;
                float ndist = (float)sqrt(ndx * ndx + ndy * ndy + ndz * ndz);
                float nnx = ndx / ndist;
                float nny = ndy / ndist;
                float nnz = ndz / ndist;
                float dot = nnx * nx + nny * ny + nnz * nz;

                if (dot < 0.5f)
                    m_waypointIndex = nextIndex;
            }
            else
            {
                float fdx = waypointIterator->x - m_state.m_pos.x;
                float fdy = waypointIterator->y - m_state.m_pos.y;
                float fdz = waypointIterator->z - m_state.m_pos.z;
                float fdist = (float)sqrt(fdx * fdx + fdy * fdy + fdz * fdz);

                if (fdist < 1.7f)
                    m_waypointIndex = nextIndex;
            }
        }

        dword flags = m_state.m_flags;
        if ((flags & 2) != 0 && m_waypointElapsed > 15.0f)
        {
            if (m_waypoints)
            {
                operator delete(m_waypoints);
                m_waypoints = 0;
            }
            m_waypointCount = 0;
        }
        else if ((int)m_waypointIndex >= (int)m_waypointCount
                 || (((flags & 0x2C) != 0) && (m_waypointElapsed > 15.0f || m_avoidingEnemy == 0))
                 || ((flags & 0x2E) == 0))
        {
            if (m_waypoints)
            {
                operator delete(m_waypoints);
                m_waypoints = 0;
            }
            m_waypointCount = 0;

            flags = m_state.m_flags;
            if ((flags & 0x0A) != 0)
            {
                m_state.m_flags = flags & ~2u;
                if ((flags & 8) == 0)
                    m_state.m_sailState = 0.0f;
            }
        }

        float extraTurn = 0.0f;
        float factor = ((m_forwardRayScore - 0.5f) * 1.6666666f) / m_state.m_speed.z;
        if (factor < 0.0)
            factor = 0.0f;
        if (factor > 1.0)
            factor = 1.0f;
        m_state.m_sailState = m_state.m_sailState * factor;

        if (m_state.m_steer < 0.0)
            factor = 1.0f - (m_wakeLeftScore - 0.2f) * m_state.m_speed.z * 1.6666666f;
        else
            factor = 1.0f - (m_wakeRightScore - 0.2f) * m_state.m_speed.z * 1.6666666f;
        if (factor < 0.0)
            factor = 0.0f;
        if (factor > 1.0)
            factor = 1.0f;
        m_state.m_steer = m_state.m_steer * factor;

        if (m_forwardRayScore < 1.0f)
        {
            float sampleTotal = m_wakeRightScore + m_wakeLeftScore;
            float squaredSum = sampleTotal * sampleTotal;
            float ratio = ((m_wakeLeftScore - m_wakeRightScore) * 0.5f) / m_forwardRayScore;
            extraTurn = ratio * (squaredSum * squaredSum);
        }
        m_state.m_steer = m_state.m_steer + extraTurn;
    }
    catch (int errorValue)
    {
        g_log->AppendTrace((void *)errorValue);
        g_log->AppendTrace((void *)"SHIP::PointMove()");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"SHIP::PointMove()");
        throw;
    }
}

// Helper view for the six-dword date record passed in message 0x668 payload[0].
// Only +0x04..+0x14 are read by the reference body.
struct SHIP_DATE_PAYLOAD
{
    dword unk_00;    // +0x00
    dword m_minute;  // +0x04
    dword m_hour;    // +0x08
    dword m_day;     // +0x0C
    dword m_month;   // +0x10
    dword m_year;    // +0x14
};

dword SHIP::ProcessMessage(BYTE *pData)
{
    try
    {

        if (!pData)
            return 0;

        SHIP_MESSAGE_EXT *msg = (SHIP_MESSAGE_EXT *)pData;
        dword msgType = msg->head.type;
        dword sender = msg->head.command;

        // 0x100: apply damage forwarded by a 202 entry.
        if (msgType == 0x100)
        {
            float value = msg->payload[0].f;
            for (int damageEntryIndex = 0; damageEntryIndex < m_entryCount; ++damageEntryIndex)
            {
                SHIP_ENTRY *entry = &m_entries[damageEntryIndex];
                if (entry->m_type == 202)
                    m_api->Send_Message(0x15, entry->m_entityId, m_id, g_strFormatLongFloat, 4102, value);
            }

            if (m_player)
            {
                if (value >= 0.999f)
                {
                    m_player->ApplyDamage((int)(value * 5.0f), 2);
                    m_player->ApplyDamage((int)(value * 80.0f), 0);
                }
            }
            return 1;
        }

        // 0x19: combat damage / hit event.
        if (msgType == 0x19)
        {
            PLAYER *player = m_player;
            if (!player)
                return 1;
            if (!player->m_ship.m_hullCur)
                return 0;

            dword hitParam0 = msg->payload[0].d;
            CVECTOR hitPos;
            hitPos.x = msg->payload[1].f;
            hitPos.y = msg->payload[2].f;
            hitPos.z = msg->payload[3].f;
            dword hitParam4 = msg->payload[4].d;
            CVECTOR dirVec;
            dirVec.x = msg->payload[7].f;
            dirVec.y = msg->payload[8].f;
            dirVec.z = msg->payload[9].f;
            dword hitKind = msg->payload[10].d;
            dword ownerEntityId = msg->payload[11].d;
            float damageScale = msg->payload[12].f;

            if (m_damageHandle != -1)
            {
                m_api->Send_Message(0x19, (dword)m_damageHandle, sender, g_strDamageHitEventFormat, hitParam0,
                                    hitParam4, hitPos.x, hitPos.y, hitPos.z);
            }

            dword explosionId =
                (dword)m_api->Send_Event_For_Reply(0x0E, 0, 0, g_strFormatSlice2, 12, &hitPos, 12, &dirVec);
            m_api->CreateEntityDefault(g_strEntityTypeExplosion, 40, explosionId);

            SHIP_PLAYER_HOLDER *ownerHolder = (SHIP_PLAYER_HOLDER *)(dword)m_api->GetEntity(ownerEntityId);
            PLAYER *ownerPlayer = ownerHolder->m_player;

            HitEffect(hitPos.x, hitPos.y, hitPos.z, 0);

            if (m_state.m_flags & 1)
            {
                float limit = 40000.0f;
                if (m_player)
                    limit = m_player->m_ship.m_hullRatio * 28000.0f + 12000.0f;
                if (TruncToDouble(m_damageTimer) >= (double)limit)
                {
                    m_damageTimer = 0;
                    if (rand() % 40 == 20)
                        m_soundService->PlaySoundByName(g_strSoundShipDamageShort, 0, 0);
                }
            }

            if (sender == (dword)m_modelId || sender == (dword)m_entries[1].m_entityId)
            {
                if ((hitKind == 0 || hitKind == 3) && CriticalHit(player, ownerPlayer, hitPos))
                {
                    damageScale = 9999.9004f;
                    sender = 0xFFFFFFFF;
                }
            }

            int stat = player->GetStat(7);
            float statFactor = 1.0f - (float)stat * 0.055555556f;
            if (statFactor < 0.34999999f)
                statFactor = 0.34999999f;

            if (sender == (dword)m_modelId)
            {
                int factor = 0;
                switch (hitKind)
                {
                    case 0:
                        factor = 1;
                        break;
                    case 1:
                        factor = 12;
                        break;
                    case 2:
                        factor = 3;
                        break;
                    case 3:
                        factor = 6;
                        break;
                    default:
                        break;
                }

                if ((float)player->m_ship.m_crewMax * 0.1f < (float)player->m_ship.m_crewCur)
                {
                    if (ownerPlayer)
                        ownerPlayer->UpdateExperienceFor((int)((float)factor * damageScale * 0.5f), player, 2);
                    player->ApplyDamage((int)((float)factor * statFactor * damageScale * 0.25f), 2);
                }
                return 0;
            }

            int baseDamage = 0;
            switch (hitKind)
            {
                case 0:
                    baseDamage = 10;
                    if ((float)player->m_ship.m_crewMax * 0.1f < (float)player->m_ship.m_crewCur)
                        player->ApplyDamage((int)(statFactor * damageScale * 0.1f), 2);
                    break;
                case 1:
                    baseDamage = 3;
                    if ((float)player->m_ship.m_crewMax * 0.1f < (float)player->m_ship.m_crewCur)
                        player->ApplyDamage((int)(statFactor * damageScale * 0.60000002f), 2);
                    break;
                case 2:
                    baseDamage = 5;
                    if ((float)player->m_ship.m_crewMax * 0.1f < (float)player->m_ship.m_crewCur)
                        player->ApplyDamage((int)(statFactor * damageScale * 0.1f), 2);
                    break;
                case 3:
                    baseDamage = 20;
                    if ((float)player->m_ship.m_crewMax * 0.1f < (float)player->m_ship.m_crewCur)
                        player->ApplyDamage((int)(statFactor * damageScale * 0.30000001f), 2);
                    break;
                default:
                    break;
            }

            int oldHull = player->m_ship.m_hullCur;
            if (sender == (dword)m_entries[1].m_entityId)
            {
                float damage = (float)baseDamage * damageScale;
                player->ApplyDamage((int)damage, 0);
                if (ownerPlayer)
                {
                    if (oldHull <= 0 || player->m_ship.m_hullCur != 0)
                    {
                        ownerPlayer->UpdateExperienceFor((int)(damage * 0.5f), player, 2);
                    }
                    else
                    {
                        int msgId = (int)m_api->FindEntityByName(g_strEntityNameMessageTerminal_1, 0);
                        if (msgId >= 0)
                        {
                            m_api->Send_Message(0x0E, (dword)msgId, 0, g_strFormatSlice_2, strlen(m_textDestroy) + 1,
                                                m_textDestroy);
                            if (ownerPlayer->m_profile.m_isPlayer == 1)
                            {
                                sprintf(m_formatBuffer, m_textExp, player->m_ship.m_hullMax);
                                m_api->Send_Message(0x0E, (dword)msgId, 0, g_strFormatSlice_3,
                                                    strlen(m_formatBuffer) + 1, m_formatBuffer);
                            }
                        }
                        ownerPlayer->UpdateExperienceFor(2 * player->m_ship.m_hullMax, player, 2);
                    }
                }
            }

            m_soundService->PlaySoundByName(g_strSoundShipDamage, (dword)&m_state.m_pos, 0);

            if (player->m_ship.m_hullRatio < 0.1f && (m_state.m_flags & 0x11) == 0)
            {
                m_state.m_flags = 18;
                SHIP_ENTITY *enemy = (SHIP_ENTITY *)(dword)m_api->GetEntity(m_state.m_enemyId);
                if (enemy)
                {
                    float ex = enemy->m_matrix.m30;
                    float ey = enemy->m_matrix.m31;
                    float ez = enemy->m_matrix.m32;
                    float dx = m_state.m_pos.x - ex;
                    float dy = m_state.m_pos.y - ey;
                    float dz = m_state.m_pos.z - ez;
                    float len = (float)sqrt(dx * dx + dy * dy + dz * dz);
                    m_state.m_navTargetX = m_state.m_pos.x + (dx / len) * 99.99f;
                    m_state.m_navTargetY = m_state.m_pos.y + (dy / len) * 99.99f;
                    m_state.m_navTargetZ = m_state.m_pos.z + (dz / len) * 99.99f;

                    if (m_waypointCount > 0)
                    {
                        if (m_waypoints)
                        {
                            operator delete(m_waypoints);
                            m_waypoints = 0;
                        }
                    }
                    m_waypointCount = 0;
                    m_state.m_enemyId = 0xFFFFFFFF;
                }
            }

            if (!player->m_ship.m_hullCur)
            {
                if ((byte)player->m_state & 2)
                    player->m_unk_08C = (dword)ownerPlayer;
                Sink(player);
            }

            float minCrew = (float)player->m_ship.m_crewMax * 0.1f;
            if ((float)player->m_ship.m_crewCur < minCrew)
                player->m_ship.m_crewCur = (int)minCrew;
            if (player->m_ship.m_crewCur < 1)
                player->m_ship.m_crewCur = 1;

            int hitIndex = 0;
            while (hitIndex < m_entryCount)
            {
                SHIP_ENTRY *entry = &m_entries[hitIndex];
                if (hitIndex != 1 && entry->m_entityId == (int)sender && entry->m_type == 200)
                    break;
                ++hitIndex;
            }

            if (hitIndex < m_entryCount)
            {
                SHIP_ENTRY *hitEntry = &m_entries[hitIndex];
                hitEntry->m_hitCount++;
                if ((int)hitEntry->m_hitCount < player->m_ship.m_hullMax / 20)
                    return 0;

                SHIP_ENTITY *target = (SHIP_ENTITY *)(dword)m_api->GetEntity(sender);
                dword fallId = m_api->CreateEntityDefault(g_strEntityTypeFall, 2, 0);
                SHIP_ENTITY *fall = (SHIP_ENTITY *)(dword)m_api->GetEntity(fallId);
                if (!fall)
                    return 0;

                fall->m_destX = target->m_matrix.m30;
                fall->m_destY = target->m_matrix.m31;
                fall->m_destZ = target->m_matrix.m32;
                fall->m_destAxisX = target->m_axisX;
                fall->m_destAxisY = target->m_axisY;
                fall->m_destAxisZ = target->m_axisZ;

                m_soundService->PlaySoundByName(g_strSoundMastFall, (dword)&m_state.m_pos, 0);
                HitEffect(fall->m_destX, fall->m_destY, fall->m_destZ, 1);

                float dx = fall->m_destX - hitPos.x;
                float dz = fall->m_destZ - hitPos.z;
                float len = (float)sqrt(dx * dx + dz * dz + 1.0f);
                float nx = dx / len;
                float ny = -1.0f / len;
                float nz = dz / len;
                float cz = dirVec.y * nx - dirVec.x * ny;

                float velX = m_matrix.m20 * m_state.m_speed.z;
                float offX = m_matrix.m00 * 0.03f;
                if (dirVec.x <= 0.0f)
                    velX += offX;
                else
                    velX -= offX;

                float velZ = m_matrix.m22 * m_state.m_speed.z;
                float offZ = m_matrix.m02 * 0.03f;
                if (dirVec.z <= 0.0f)
                    velZ += offZ;
                else
                    velZ -= offZ;

                float spin = (cz <= 0.0f) ? -0.001f : 0.001f;

                m_api->Send_Message(0x0E, fall->m_entityId, 0, g_strFallEventFormat, 260, (double)velX, (double)0.2f,
                                    (double)velZ, 0.0, 0.0, (double)spin, 0.5);
                m_api->UnlinkEntity(target->m_entityId);
                m_api->LinkEntity(target->m_entityId, fall->m_entityId);

                target->m_flags = 0x812;
                target->m_destX = 0.0f;
                target->m_destY = 0.0f;
                target->m_destZ = 0.0f;
                target->m_destAxisX = 0.0f;
                target->m_destAxisY = 0.0f;
                target->m_destAxisZ = 0.0f;

                fall->m_min.x = 0.0f;
                fall->m_min.y = 0.0f;
                fall->m_min.z = 0.0f;
                fall->m_max.x = target->m_max.x;
                fall->m_max.y = target->m_max.y;
                fall->m_max.z = target->m_max.z;

                hitEntry->m_entityId = -1;

                for (int cleanupEntryIndex = 0; cleanupEntryIndex < m_entryCount; ++cleanupEntryIndex)
                {
                    if (cleanupEntryIndex == 1)
                        continue;
                    SHIP_ENTRY *entry = &m_entries[cleanupEntryIndex];
                    if (entry->m_type == 200 && entry->m_subtype == 220)
                    {
                        SHIP_ENTITY *meshEntity = (SHIP_ENTITY *)(dword)m_api->GetEntity(entry->m_entityId);
                        if (meshEntity)
                            m_api->Send_Message(0x10005, (dword)m_alphablenderHandle, 0, (char *)"l",
                                                meshEntity->m_meshHandle);
                        m_api->UnlinkEntity(entry->m_entityId);
                        m_api->DeleteEntity(entry->m_entityId);
                        entry->m_entityId = -1;
                    }
                }

                dword groupCount = 0;
                dword *groupIds = (dword *)m_api->BuildChainList(sender, &groupCount);
                for (dword groupIndex = 0; groupIndex < groupCount; ++groupIndex)
                {
                    SHIP_PLAYER_HOLDER *groupHolder =
                        (SHIP_PLAYER_HOLDER *)(dword)m_api->GetEntity(groupIds[groupIndex]);
                    if (groupHolder)
                    {
                        for (int groupEntryIndex = 0; groupEntryIndex < m_entryCount; ++groupEntryIndex)
                        {
                            SHIP_ENTRY *entry = &m_entries[groupEntryIndex];
                            if (entry->m_entityId == (int)groupIds[groupIndex])
                            {
                                if (entry->m_type == 202)
                                    m_api->Send_Message(0x15, entry->m_entityId, 0, (char *)"l", 4099);
                                entry->m_entityId = -1;
                            }
                        }
                    }
                }

                int subtype = (int)hitEntry->m_subtype;
                if (subtype == 222 || subtype == 221)
                {
                    for (int subtypeEntryIndex = 0; subtypeEntryIndex < m_entryCount; ++subtypeEntryIndex)
                    {
                        SHIP_ENTRY *entry = &m_entries[subtypeEntryIndex];
                        if (entry->m_type == 202 && entry->m_subtype == 5)
                            m_api->Send_Message(0x15, entry->m_entityId, 0, (char *)"l", 4099);
                    }
                }
                if (subtype == 225 || subtype == 221)
                {
                    for (int subtypeSecondEntryIndex = 0; subtypeSecondEntryIndex < m_entryCount;
                         ++subtypeSecondEntryIndex)
                    {
                        SHIP_ENTRY *entry = &m_entries[subtypeSecondEntryIndex];
                        if (entry->m_type == 202 && entry->m_subtype == 7)
                            m_api->Send_Message(0x15, entry->m_entityId, 0, (char *)"l", 4099);
                    }
                }
            }
            return 0;
        }

        // 0x0E: ship definition / speed / handling load.
        if (msgType == 0x0E)
        {
            if (g_avoidRangeNeedsInit == 1)
            {
                SHIP_IDF idf;
                idf.Open(g_strWorldsGoodsIdf_1);

                float ranges[3];
                float mods[4];
                ranges[0] = strtod(idf.GetField(0, g_strFieldFirerange), 0);
                ranges[1] = strtod(idf.GetField(1, g_strFieldFirerange_0), 0);
                ranges[2] = strtod(idf.GetField(2, g_strFieldFirerange_1), 0);
                mods[0] = strtod(idf.GetField(3, g_strFieldFirerangeModifier), 0);
                mods[1] = strtod(idf.GetField(4, g_strFieldFirerangeModifier_0), 0);
                mods[2] = strtod(idf.GetField(5, g_strFieldFirerangeModifier_1), 0);
                mods[3] = strtod(idf.GetField(6, g_strFieldFirerangeModifier_2), 0);

                idf.Close();
                g_avoidRangeNeedsInit = 0;

                for (int rangeIndex = 0; rangeIndex < 4; ++rangeIndex)
                {
                    for (int modifierIndex = 0; modifierIndex < 4; ++modifierIndex)
                    {
                        float range = mods[modifierIndex] * ranges[rangeIndex];
                        float cosAngle = (float)cos(-5.8f);
                        float sinAngle = (float)sin(-5.8f);
                        g_avoidRangeTable[4 * rangeIndex + modifierIndex] =
                            (sqrt(cosAngle * cosAngle * 0.98f / (range * range)
                                  + sinAngle * cosAngle * (sinAngle * cosAngle))
                             + sinAngle * cosAngle)
                            / (9.8f / (range * range));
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

            float volume = m_box.z * m_box.y * m_box.x;
            m_state.m_mass = (float)pow(volume, 0.5);
            if (m_state.m_mass < 0.12f)
                m_state.m_mass = 0.12f;

            SHIP_DEF_VALUE rawValue;
            rawValue.d = (dword)g_waveOffsetRaw;
            m_waveOffset = rawValue.f;

            if (!m_player)
                return 1;

            SHIP_IDF ships;
            ships.Open(g_strWorldsShipsIdf);
            int record = ships.FindRecord(g_strFieldFilename, m_player->m_ship.m_model);
            if (record == -1)
                return 1;

            const char *field = ships.GetField(record, g_strFieldSpeedrate);
            m_state.m_forwardDrag = 0.0028f / strtod(field, 0) * 33.0f;
            m_state.m_secondaryDrag = m_state.m_forwardDrag * 4.0f;

            field = ships.GetField(record, g_strFieldTurnrate);
            m_state.m_turnDrag = 9.0f / strtod(field, 0);

            field = ships.GetField(record, g_strFieldCapacity);
            m_state.m_cargoCapacity = (int)strtol(field, 0, 0);

            float crewStat = (float)m_player->GetStat(2);
            if ((m_player->m_unk_4B0[1] & 3) != 0)
                crewStat += 4.0f;

            float crewFactor = (float)m_player->m_profile.m_rankNum * 0.3f + crewStat * 0.7f;
            float divisor = (crewFactor - 1.0f) * 0.02173913f + 0.8f;
            m_baseSpeedDrag = m_state.m_forwardDrag / divisor;
            m_baseSecondaryDrag = m_state.m_secondaryDrag / divisor;
            m_baseTurnDrag = m_state.m_turnDrag / divisor;

            ships.Close();
            return 1;
        }

        // 0x666: store two float parameters.
        if (msgType == 0x666)
        {
            m_stormRemaining = msg->payload[0].f;
            m_stormStrength = msg->payload[1].f;
            return 1;
        }

        if (msgType > 0x666)
        {
            // 0x667: stop ship sound event.
            if (msgType == 0x667)
            {
                m_api->Send_Message(31, (dword)m_watertrailHandle, 0, (char *)0);
                return 1;
            }

            // 0x668: current date forwarded to all 202 entries.
            if (msgType == 0x668)
            {
                if (m_mainPlayer)
                {
                    SHIP_DATE_PAYLOAD *date = (SHIP_DATE_PAYLOAD *)(dword)msg->payload[0].d;
                    if (date)
                    {
                        m_lastDate = ((((double)date->m_minute * 0.016666666666666666 + (double)date->m_hour)
                                           * 0.041666666666666664
                                       + (double)date->m_day)
                                          * 0.032258064516129031
                                      + (double)date->m_month)
                                         * 0.083333333333333329
                                     + (double)date->m_year;

                        for (int dateEntryIndex = 0; dateEntryIndex < m_entryCount; ++dateEntryIndex)
                        {
                            SHIP_ENTRY *entry = &m_entries[dateEntryIndex];
                            if (entry->m_type == 202)
                                m_api->Send_Message(0x15, entry->m_entityId, 0, g_strFormatLongSlice_0, 4101, 8,
                                                    &m_lastDate);
                        }
                    }
                }
                return 1;
            }
        }

        // 0x669: refresh sails.
        if (msgType == 0x669)
        {
            UpdateSails();
            return 1;
        }

        if (msgType > 0x669)
        {
            // 0x7D0 and 0x7D7: sub-command switch.
            if (msgType == 0x7D0 || msgType == 0x7D7)
            {
                dword sub = msg->payload[0].d;
                switch (sub)
                {
                    case 10:
                        if (m_state.m_flags & 0x10)
                            return 1;
                        m_state.m_enemyId = msg->payload[1].d;
                        m_state.m_flags |= 0x20;
                        m_state.m_flags &= ~8u;
                        m_state.m_entityId = 0xFFFFFFFF;
                        return 1;
                    case 4:
                        m_state.m_navTargetX = msg->payload[2].f;
                        m_state.m_navTargetY = msg->payload[3].f;
                        m_state.m_navTargetZ = msg->payload[4].f;
                        if (m_waypointCount > 0)
                        {
                            if (m_waypoints)
                            {
                                operator delete(m_waypoints);
                                m_waypoints = 0;
                            }
                        }
                        m_waypointCount = 0;
                        m_state.m_flags |= 2;
                        m_state.m_enemyId = 0xFFFFFFFF;
                        return 1;
                    case 0:
                    {
                        dword islandId = m_api->FindEntityByName(g_strEntityNameIsland_0, 0);
                        SHIP_ENTITY *island = (SHIP_ENTITY *)(dword)m_api->GetEntity(islandId);
                        if (island)
                        {
                            float ix = island->m_matrix.m30;
                            float iy = island->m_matrix.m31;
                            float iz = island->m_matrix.m32;
                            float dx = m_state.m_pos.x - ix;
                            float dy = m_state.m_pos.y - iy;
                            float dz = m_state.m_pos.z - iz;
                            float len = (float)sqrt(dx * dx + dy * dy + dz * dz);
                            float radius = island->m_radius + island->m_radius;
                            m_state.m_navTargetX = ix + (dx / len) * radius;
                            m_state.m_navTargetY = iy + (dy / len) * radius;
                            m_state.m_navTargetZ = iz + (dz / len) * radius;
                        }
                        else
                        {
                            float rz = (float)rand() * 0.000030518509f + m_matrix.m32;
                            float ry = (float)rand() * 0.000030518509f + m_matrix.m31;
                            float rx = (float)rand() * 0.000030518509f + m_matrix.m30;
                            float dx = m_state.m_pos.x - rx;
                            float dy = m_state.m_pos.y - ry;
                            float dz = m_state.m_pos.z - rz;
                            float len = (float)sqrt(dx * dx + dy * dy + dz * dz);
                            m_state.m_navTargetX = rx + (dx / len) * 80.0f;
                            m_state.m_navTargetY = ry + (dy / len) * 80.0f;
                            m_state.m_navTargetZ = rz + (dz / len) * 80.0f;
                        }

                        if (m_waypointCount > 0)
                        {
                            if (m_waypoints)
                            {
                                operator delete(m_waypoints);
                                m_waypoints = 0;
                            }
                        }
                        m_waypointCount = 0;
                        m_state.m_flags |= 2;
                        m_state.m_enemyId = 0xFFFFFFFF;
                        return 1;
                    }
                    case 5:
                        if (m_state.m_flags & 0x10)
                            return 1;
                        m_state.m_enemyId = msg->payload[1].d;
                        m_state.m_flags |= 4;
                        m_state.m_flags &= ~8u;
                        m_state.m_entityId = 0xFFFFFFFF;
                        return 1;
                    case 1:
                    case 9:
                        m_state.m_entityId = sender;
                        return 1;
                    default:
                        return 1;
                }
            }
            // 0x7E0: set the sail state directly.
            if (msgType == 0x7E0)
            {
                m_state.m_sailState = msg->payload[0].f;

                if (m_state.m_sailState < 0.1)
                    m_state.m_sailLevel = 0;
                else if (m_state.m_sailState <= 0.9)
                    m_state.m_sailLevel = 1;
                else
                    m_state.m_sailLevel = 2;

                for (int sailStateEntryIndex = 0; sailStateEntryIndex < m_entryCount; ++sailStateEntryIndex)
                {
                    SHIP_ENTRY *entry = &m_entries[sailStateEntryIndex];
                    if (entry->m_type == 202)
                    {
                        int level = m_state.m_sailLevel;
                        bool active;
                        if (level == 0)
                            active = true;
                        else if (level == 1)
                            active = (entry->m_subtype == 1 || entry->m_subtype == 4);
                        else
                            active = false;

                        m_api->Send_Message(0x15, entry->m_entityId, 0, (char *)"l", 4098 - (active ? 1 : 0));
                    }
                }
                return 1;
            }

            if (msgType > 0x7E0)
            {
                // 0x7E5: replace the ship's waypoint/path point array.
                if (msgType == 0x7E5)
                {
                    dword byteSize = msg->payload[0].d;
                    m_waypointCount = byteSize / 12;
                    if (m_waypoints)
                        operator delete(m_waypoints);
                    m_waypoints = 0;

                    dword waypointCount = m_waypointCount;
                    m_waypoints = operator new(12 * waypointCount);
                    memcpy(m_waypoints, &msg->payload[1], byteSize);

                    CVECTOR *waypointPoints = (CVECTOR *)m_waypoints;
                    for (dword waypointIndex = 0; waypointIndex < waypointCount; ++waypointIndex)
                        waypointPoints[waypointIndex].y = 0.0f;

                    m_waypointIndex = 0;
                    m_requestNavigator = 1;
                    m_waypointElapsed = 0.0f;
                    return 1;
                }

                // 0xBD2: request / refresh sail state from the coordinator.
                if (msgType == 0xBD2)
                {
                    m_api->Send_Message(0xBD2, (dword)m_cannonId, m_id, (char *)0, 0);

                    if (m_state.m_sailState < 0.1)
                        m_state.m_sailLevel = 0;
                    else if (m_state.m_sailState <= 0.9)
                        m_state.m_sailLevel = 1;
                    else
                        m_state.m_sailLevel = 2;

                    for (int coordinatorEntryIndex = 0; coordinatorEntryIndex < m_entryCount; ++coordinatorEntryIndex)
                    {
                        SHIP_ENTRY *entry = &m_entries[coordinatorEntryIndex];
                        if (entry->m_type != 202)
                            continue;

                        int level = m_state.m_sailLevel;
                        bool active;
                        if (level == 0)
                            active = true;
                        else if (level == 1)
                            active = (entry->m_subtype == 1 || entry->m_subtype == 4);
                        else
                            active = false;

                        m_api->Send_Message(0x15, entry->m_entityId, 0, (char *)"l", 4098 - (active ? 1 : 0));
                        m_api->Send_Message(0x15, entry->m_entityId, 0, (char *)"l", 4103);
                    }

                    if (m_player)
                    {
                        int shipId = (int)m_api->FindEntityByName(g_strEntityNameShip, 0);
                        while (shipId >= 0)
                        {
                            SHIP_PLAYER_HOLDER *holder = (SHIP_PLAYER_HOLDER *)(dword)m_api->GetEntity((dword)shipId);
                            if (!_strcmpi(m_state.m_enemyName, holder->m_player->m_profile.m_name))
                                m_state.m_enemyId = (dword)shipId;
                            if (!_strcmpi(m_state.m_entityName, holder->m_player->m_profile.m_name))
                                m_state.m_entityId = (dword)shipId;
                            shipId = (int)m_api->SelectNextEntity();
                        }
                    }

                    m_state.m_timeAccum = 0.0f;
                    return 1;
                }

                return 1;
            }

            return 1;
        }

        return 1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)"SHIP::ProcessMessage(BYTE* pData)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"SHIP::ProcessMessage(BYTE* pData)");
        throw;
    }
}

// Full reconstruction of SHIP::OnWave(float value) (reference 0x1000D990).
//
// Assumed existing context: SHIP.h and the module includes are already present.
//
// Required SHIP.h additions/signature fixes for this translation:
//   VAPI::v05(char * name, dword a) -> dword                 (vtable +0x14)
//   VAPI::v41(dword a) -> dword                              (vtable +0xA4)
//   VAPI::v43() already returns dword                         (vtable +0xAC)
//   SERVICE::QueryCollision(CVECTOR * pos, CVECTOR * ang, float * box,
//                       int * count, dword flags, dword * types) -> void *
//                                                                 (vtable +0x7C)
//   SHIP_MESH_RESULT needs: dword m_vertexCount;                 (+0x08)
//     (the existing dword m_triangleCount stays at +0x0C)
//
// The reference returns a pointer from SERVICE2 slot 0x7C to an array of
// 8-byte collision records:
//   +0x00 dword entity id
//   +0x04 low 16 bits: triangle index, high 16 bits: mesh group index
//
// Note on the local array allocations in the island/fort block:
// reference allocates ten arrays and frees all ten.  The sixth allocation
// (a CVECTOR[n] kept in stack slot [ebp-22Ch]) is allocated and deleted
// without any read or write in the reference; unusedScratch preserves that
// allocation/free sequence.  scratchVec/scratchScalar are zeroed per record
// in the reference and are not read afterwards; they are preserved as well.

struct SHIP_COLLISION_RECORD
{
    dword m_entityId;           // +0x00
    unsigned short m_triangle;  // +0x04 low 16 bits
    unsigned short m_group;     // +0x06 high 16 bits
};

struct SHIP_ROT_AXES
{
    float worldXX;  //  sinZ*sinX*sinY + cosZ*cosY
    float worldXY;  //  cosZ*sinX*sinY - sinZ*cosY
    float worldXZ;  //  cosX*sinY
    float worldYX;  //  sinZ*cosX
    float worldYY;  //  cosZ*cosX
    float worldYZ;  // -sinX
    float worldZX;  //  sinZ*sinX*cosY - cosZ*sinY
    float worldZY;  //  cosZ*sinX*cosY + sinZ*sinY
    float worldZZ;  //  cosX*cosY
};

static SHIP_ROT_AXES SHIP_MakeRotAxes(const CVECTOR &ang)
{
    double cosY = cos((double)ang.y);
    double sinY = sin((double)ang.y);
    float cosX = (float)cos((double)ang.x);
    double sinX = sin((double)ang.x);
    float cosZ = (float)cos((double)ang.z);
    double sinZ = sin((double)ang.z);

    SHIP_ROT_AXES axes;
    axes.worldXX = (float)(sinZ * sinX * sinY + cosZ * cosY);
    axes.worldXY = (float)(cosZ * sinX * sinY - sinZ * cosY);
    axes.worldXZ = (float)(cosX * sinY);
    axes.worldYX = (float)(sinZ * cosX);
    axes.worldYY = (float)(cosZ * cosX);
    axes.worldYZ = (float)(-sinX);
    axes.worldZX = (float)(sinZ * sinX * cosY - cosZ * sinY);
    axes.worldZY = (float)(cosZ * sinX * cosY + sinZ * sinY);
    axes.worldZZ = (float)(cosX * cosY);
    return axes;
}

static CVECTOR SHIP_SubVec(const CVECTOR &lhs, const CVECTOR &rhs)
{
    return CVECTOR(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z);
}

static CVECTOR SHIP_CrossVec(const CVECTOR &lhs, const CVECTOR &rhs)
{
    return CVECTOR(lhs.y * rhs.z - lhs.z * rhs.y, lhs.z * rhs.x - lhs.x * rhs.z, lhs.x * rhs.y - lhs.y * rhs.x);
}

static float SHIP_LenSqVec(const CVECTOR &vec)
{
    return vec.x * vec.x + vec.y * vec.y + vec.z * vec.z;
}

static CVECTOR SHIP_NormalizeVec(const CVECTOR &vec)
{
    float length = (float)sqrt(SHIP_LenSqVec(vec));
    return CVECTOR(vec.x / length, vec.y / length, vec.z / length);
}

static CVECTOR SHIP_TransformMeshVertex(const SHIP_MESH_VERTEX &vertex, const SHIP_MATRIX &matrix)
{
    CVECTOR point;
    point.x = vertex.x * matrix.m00 + vertex.y * matrix.m10 + vertex.z * matrix.m20 + matrix.m30;
    point.y = vertex.z * matrix.m21 + vertex.x * matrix.m01 + vertex.y * matrix.m11 + matrix.m31;
    point.z = vertex.z * matrix.m22 + vertex.x * matrix.m02 + vertex.y * matrix.m12 + matrix.m32;
    return point;
}

static void SHIP_BuildBoundsXZ(const CVECTOR &pos, const SHIP_MATRIX &matrix, float boxX, float boxZ,
                               CVECTOR corners[4])
{
    float sideOffsetX = boxX * matrix.m00;
    float forwardOffsetX = boxZ * matrix.m20;
    float sideOffsetZ = boxX * matrix.m02;
    float forwardOffsetZ = boxZ * matrix.m22;

    corners[0] = CVECTOR(sideOffsetX + forwardOffsetX + pos.x, pos.y, sideOffsetZ + forwardOffsetZ + pos.z);
    corners[1] = CVECTOR(sideOffsetX - forwardOffsetX + pos.x, pos.y, sideOffsetZ - forwardOffsetZ + pos.z);
    corners[2] = CVECTOR(-sideOffsetX - forwardOffsetX + pos.x, pos.y, -sideOffsetZ - forwardOffsetZ + pos.z);
    corners[3] = CVECTOR(forwardOffsetX - sideOffsetX + pos.x, pos.y, forwardOffsetZ - sideOffsetZ + pos.z);
}

void SHIP::OnWave(float value)
{
    // -----------------------------------------------------------------------
    // Current-state rotation axes (same entries as SHIP::Update).
    // -----------------------------------------------------------------------
    SHIP_ROT_AXES curAxes = SHIP_MakeRotAxes(m_state.m_ang);

    // -----------------------------------------------------------------------
    // Ship-vs-ship OBB collision loop.
    // -----------------------------------------------------------------------
    CVECTOR shipCorners[4];
    SHIP_BuildBoundsXZ(m_state.m_pos, m_matrix, m_box.x, m_box.z, shipCorners);
    float savedPosY = m_state.m_pos.y;

    for (int shipId = (int)m_api->FindEntityByServiceId(m_serviceId); shipId != -1;
         shipId = (int)m_api->SelectNextEntity())
    {
        if ((dword)shipId == m_id)
            continue;

        SHIP *other = (SHIP *)(dword)m_api->GetEntity((dword)shipId);

        if (other->m_player->m_ship.m_hullCur <= 0)
            continue;
        if (!(other->m_box.x * -0.5f < other->m_state.m_pos.y))
            continue;

        float dx = other->m_state.m_pos.x - m_state.m_pos.x;
        float dy = other->m_state.m_pos.y - m_state.m_pos.y;
        float dz = other->m_state.m_pos.z - m_state.m_pos.z;
        float dist = (float)sqrt(dy * dy + dx * dx + dz * dz);

        if (!(other->m_radius + m_radius > dist && m_player->m_ship.m_hullCur > 0))
            continue;

        // Collision response mass ratio: other's box norm over both boxes.
        float ratio =
            (other->m_box.x * other->m_box.x + other->m_box.y * other->m_box.y + other->m_box.z * other->m_box.z)
            / (m_box.x * m_box.x + other->m_box.x * other->m_box.x + m_box.y * m_box.y + m_box.z * m_box.z
               + other->m_box.y * other->m_box.y + other->m_box.z * other->m_box.z);

        CVECTOR otherCorners[4];
        SHIP_BuildBoundsXZ(other->m_state.m_pos, other->m_matrix, other->m_box.x, other->m_box.z, otherCorners);

        // ---- First SAT: a ship corner inside the other ship polygon. ------
        int ownCornerIdx = -1;
        for (int cornerIndex = 0; cornerIndex < 4; ++cornerIndex)
        {
            const CVECTOR &shipCorner = shipCorners[cornerIndex];
            bool inside = true;
            for (int edgeIndex = 0; edgeIndex < 4; ++edgeIndex)
            {
                int nextEdgeIndex = (edgeIndex + 1) & 3;
                float cross = (shipCorner.x - otherCorners[edgeIndex].x)
                                  * (otherCorners[nextEdgeIndex].z - otherCorners[edgeIndex].z)
                              - (shipCorner.z - otherCorners[edgeIndex].z)
                                    * (otherCorners[nextEdgeIndex].x - otherCorners[edgeIndex].x);
                if (cross < 0.0)
                {
                    inside = false;
                    break;
                }
            }
            if (inside)
            {
                ownCornerIdx = cornerIndex;
                break;
            }
        }

        bool applied = false;
        CVECTOR ownPenetration(0.0f, 0.0f, 0.0f);
        float ownTorque = 0.0f;

        if (ownCornerIdx >= 0)
        {
            const CVECTOR &ownCorner = shipCorners[ownCornerIdx];
            float bestDistSq = 1.0e20f;

            for (int edgeIndex = 0; edgeIndex < 4; ++edgeIndex)
            {
                int nextEdgeIndex = (edgeIndex + 1) & 3;
                const CVECTOR &start = otherCorners[edgeIndex];
                const CVECTOR &end = otherCorners[nextEdgeIndex];
                float cross = (ownCorner.x - start.x) * (end.z - start.z) - (ownCorner.z - start.z) * (end.x - start.x);
                if (cross >= 0.0)
                {
                    CVECTOR edge = SHIP_SubVec(end, start);
                    CVECTOR diff = SHIP_SubVec(ownCorner, start);
                    float edgeLen = (float)sqrt(edge.LengthSq());
                    CVECTOR unit(edge.x / edgeLen, edge.y / edgeLen, edge.z / edgeLen);
                    float interpolation = (unit.x * diff.x + unit.y * diff.y + unit.z * diff.z) / edgeLen;
                    CVECTOR closest;
                    closest.x = edge.x * interpolation + start.x;
                    closest.y = edge.y * interpolation + start.y;
                    closest.z = edge.z * interpolation + start.z;

                    CVECTOR pen = SHIP_SubVec(closest, ownCorner);
                    float distSq = pen.x * pen.x + pen.y * pen.y + pen.z * pen.z;
                    if (distSq < bestDistSq)
                    {
                        bestDistSq = distSq;
                        ownPenetration = pen;

                        float relativeX = closest.x - m_state.m_pos.x;
                        float relativeY = closest.y - m_state.m_pos.y;
                        float relativeZ = closest.z - m_state.m_pos.z;
                        ownTorque = relativeX * m_matrix.m20 + relativeY * m_matrix.m21 + relativeZ * m_matrix.m22;
                        float localXdot =
                            relativeX * m_matrix.m00 + relativeY * m_matrix.m01 + relativeZ * m_matrix.m02;
                        if (localXdot > 0.0)
                            ownTorque = -ownTorque;
                    }
                }
            }

            // Apply first response.
            m_state.m_pos.x += ownPenetration.x * 0.5f * ratio;
            m_state.m_pos.y += ownPenetration.y * 0.5f * ratio;
            m_state.m_pos.z += ownPenetration.z * 0.5f * ratio;

            m_state.m_speed.x +=
                (ownPenetration.x * m_matrix.m00 + ownPenetration.z * m_matrix.m20) * ratio * value * 0.0099999998f;
            m_state.m_speed.z +=
                (ownPenetration.z * m_matrix.m22 + ownPenetration.x * m_matrix.m02) * ratio * value * 0.0099999998f;

            float angStep = ratio * value * 0.1f;
            if (ownTorque < 0.0)
                m_state.m_angSpeed.y -= angStep;
            else
                m_state.m_angSpeed.y += angStep;

            applied = true;
        }

        // ---- Second SAT: another ship corner inside our ship polygon. -----
        int otherCornerIdx = -1;
        for (int otherCornerCandidate = 0; otherCornerCandidate < 4; ++otherCornerCandidate)
        {
            const CVECTOR &otherCornerPoint = otherCorners[otherCornerCandidate];
            bool inside = true;
            for (int edgeIndex = 0; edgeIndex < 4; ++edgeIndex)
            {
                int nextEdgeIndex = (edgeIndex + 1) & 3;
                float cross = (otherCornerPoint.x - shipCorners[edgeIndex].x)
                                  * (shipCorners[nextEdgeIndex].z - shipCorners[edgeIndex].z)
                              - (otherCornerPoint.z - shipCorners[edgeIndex].z)
                                    * (shipCorners[nextEdgeIndex].x - shipCorners[edgeIndex].x);
                if (cross < 0.0)
                {
                    inside = false;
                    break;
                }
            }
            if (inside)
            {
                otherCornerIdx = otherCornerCandidate;
                break;
            }
        }

        if (otherCornerIdx >= 0)
        {
            const CVECTOR &otherCorner = otherCorners[otherCornerIdx];
            float bestDistSq = 1.0e20f;
            CVECTOR secondPenetration(0.0f, 0.0f, 0.0f);
            float secondTorque = 0.0f;

            for (int edgeIndex = 0; edgeIndex < 4; ++edgeIndex)
            {
                int nextEdgeIndex = (edgeIndex + 1) & 3;
                const CVECTOR &start = shipCorners[edgeIndex];
                const CVECTOR &end = shipCorners[nextEdgeIndex];
                float cross =
                    (otherCorner.x - start.x) * (end.z - start.z) - (otherCorner.z - start.z) * (end.x - start.x);
                if (cross >= 0.0)
                {
                    CVECTOR edge = SHIP_SubVec(end, start);
                    CVECTOR diff = SHIP_SubVec(otherCorner, start);
                    float edgeLen = (float)sqrt(edge.LengthSq());
                    CVECTOR unit(edge.x / edgeLen, edge.y / edgeLen, edge.z / edgeLen);
                    float interpolation = (unit.x * diff.x + unit.y * diff.y + unit.z * diff.z) / edgeLen;
                    CVECTOR closest;
                    closest.x = edge.x * interpolation + start.x;
                    closest.y = edge.y * interpolation + start.y;
                    closest.z = edge.z * interpolation + start.z;

                    CVECTOR pen = SHIP_SubVec(closest, otherCorner);
                    float distSq = pen.x * pen.x + pen.y * pen.y + pen.z * pen.z;
                    if (distSq < bestDistSq)
                    {
                        bestDistSq = distSq;
                        secondPenetration = pen;

                        float relativeX = closest.x - m_state.m_pos.x;
                        float relativeY = closest.y - m_state.m_pos.y;
                        float relativeZ = closest.z - m_state.m_pos.z;
                        secondTorque = relativeX * m_matrix.m20 + relativeY * m_matrix.m21 + relativeZ * m_matrix.m22;
                        float localXdot =
                            relativeX * m_matrix.m00 + relativeY * m_matrix.m01 + relativeZ * m_matrix.m02;
                        if (localXdot > 0.0)
                            secondTorque = -secondTorque;
                    }
                }
            }

            if (applied)
            {
                // Undo the first response (position and speed only; angular
                // speed is not undone by the reference).
                m_state.m_pos.x -= ownPenetration.x * 0.5f * ratio;
                m_state.m_pos.y -= ownPenetration.y * 0.5f * ratio;
                m_state.m_pos.z -= ownPenetration.z * 0.5f * ratio;

                m_state.m_speed.x -=
                    (ownPenetration.x * m_matrix.m00 + ownPenetration.z * m_matrix.m20) * ratio * value * 0.0099999998f;
                m_state.m_speed.z -=
                    (ownPenetration.z * m_matrix.m22 + ownPenetration.x * m_matrix.m02) * ratio * value * 0.0099999998f;

                int previousCornerIndex = otherCornerIdx - 1;
                if (previousCornerIndex < 0)
                    previousCornerIndex = 3;
                int nextCornerIndex = otherCornerIdx + 1;
                if (nextCornerIndex == 4)
                    nextCornerIndex = 0;

                CVECTOR edgeA = SHIP_SubVec(otherCorners[previousCornerIndex], otherCorner);
                CVECTOR edgeB = SHIP_SubVec(otherCorners[nextCornerIndex], otherCorner);
                CVECTOR cornerDelta = SHIP_SubVec(shipCorners[ownCornerIdx], otherCorner);

                float invEdgeALength = 1.0f / (float)sqrt(edgeA.x * edgeA.x + edgeA.y * edgeA.y + edgeA.z * edgeA.z);
                float invEdgeBLength = 1.0f / (float)sqrt(edgeB.x * edgeB.x + edgeB.y * edgeB.y + edgeB.z * edgeB.z);

                float paramB = (invEdgeBLength * edgeB.z * cornerDelta.z + invEdgeBLength * edgeB.y * cornerDelta.y
                                + edgeB.x * invEdgeBLength * cornerDelta.x)
                               * invEdgeBLength;
                CVECTOR closestB;
                closestB.x = edgeB.x * paramB + otherCorner.x;
                closestB.y = paramB * edgeB.y + otherCorner.y;
                closestB.z = paramB * edgeB.z + otherCorner.z;
                CVECTOR penetrationB = SHIP_SubVec(shipCorners[ownCornerIdx], closestB);

                float paramA = (invEdgeALength * edgeA.z * cornerDelta.z + invEdgeALength * edgeA.y * cornerDelta.y
                                + edgeA.x * invEdgeALength * cornerDelta.x)
                               * invEdgeALength;
                CVECTOR closestA;
                closestA.x = edgeA.x * paramA + otherCorner.x;
                closestA.y = paramA * edgeA.y + otherCorner.y;
                closestA.z = paramA * edgeA.z + otherCorner.z;
                CVECTOR penetrationA = SHIP_SubVec(shipCorners[ownCornerIdx], closestA);

                float lengthB = (float)sqrt(penetrationB.LengthSq());
                CVECTOR normalB(penetrationB.x / lengthB, penetrationB.y / lengthB, penetrationB.z / lengthB);
                float lengthA = (float)sqrt(penetrationA.LengthSq());
                CVECTOR normalA(penetrationA.x / lengthA, penetrationA.y / lengthA, penetrationA.z / lengthA);
                float forwardDotB = normalB.x * m_matrix.m20 + normalB.y * m_matrix.m21 + normalB.z * m_matrix.m22;
                float forwardDotA = normalA.x * m_matrix.m20 + normalA.y * m_matrix.m21 + normalA.z * m_matrix.m22;
                if (fabs((double)forwardDotA) > fabs((double)forwardDotB))
                    secondPenetration = penetrationB;
                else
                    secondPenetration = penetrationA;

                // Reference recomputes the torque from closestA here.
                float torqueOffsetX = closestA.x - m_state.m_pos.x;
                float torqueOffsetY = closestA.y - m_state.m_pos.y;
                float torqueOffsetZ = closestA.z - m_state.m_pos.z;
                secondTorque =
                    torqueOffsetX * m_matrix.m20 + torqueOffsetY * m_matrix.m21 + torqueOffsetZ * m_matrix.m22;
                float localTorqueDot =
                    torqueOffsetX * m_matrix.m00 + torqueOffsetY * m_matrix.m01 + torqueOffsetZ * m_matrix.m02;
                if (localTorqueDot > 0.0)
                    secondTorque = -secondTorque;
            }

            // Apply second response.
            m_state.m_pos.x -= secondPenetration.x * 0.5f * ratio;
            m_state.m_pos.y -= secondPenetration.y * 0.5f * ratio;
            m_state.m_pos.z -= secondPenetration.z * 0.5f * ratio;

            m_state.m_speed.x += (secondPenetration.z * m_matrix.m20 + secondPenetration.x * m_matrix.m00) * ratio
                                 * value * 0.0099999998f;
            m_state.m_speed.z += (secondPenetration.z * m_matrix.m22 + secondPenetration.x * m_matrix.m02) * ratio
                                 * value * 0.0099999998f;

            float angStep2 = ratio * value * 0.1f;
            if (secondTorque < 0.0)
                m_state.m_angSpeed.y -= angStep2;
            else
                m_state.m_angSpeed.y += angStep2;

            if (m_state.m_speed.x > 0.039999999f)
                m_state.m_speed.x = 0.039999999f;
            if (m_state.m_speed.x < -0.039999999f)
                m_state.m_speed.x = -0.039999999f;

            PLAYER *player = m_player;
            if (player && m_state.m_speed.z > 0.029999999f)
            {
                m_soundService->PlaySoundByName(g_strSoundShip2Ship, (dword)&m_state.m_pos, 0);

                int hullMax = player->m_ship.m_hullMax;
                int hullCur = player->m_ship.m_hullCur;
                int damageBase = hullCur + hullMax / 4;
                int damage = (int)((double)damageBase * m_state.m_speed.z * ratio * 1.25f);
                hullCur -= damage;
                player->m_ship.m_hullCur = hullCur;
                if (hullCur < 0)
                    player->m_ship.m_hullCur = 0;

                if (hullMax != 0)
                    player->m_ship.m_hullRatio = (float)player->m_ship.m_hullCur / (float)hullMax;

                if (!player->m_ship.m_hullCur)
                {
                    if (player->m_state & 2)
                        player->m_unk_08C = 0xFFFFFFFF;
                    Sink(player);
                }
            }

            float oldAngSpeedY = m_state.m_angSpeed.y;
            m_state.m_speed.z = 0.02f;
            unk_47BC = -1.0f;
            if (oldAngSpeedY > 0.1f)
                m_state.m_angSpeed.y = 0.1f;
            if (m_state.m_angSpeed.y < -0.1f)
                m_state.m_angSpeed.y = -0.1f;
        }
    }

    m_state.m_pos.y = savedPosY;

    // -----------------------------------------------------------------------
    // Island / fort triangle collision block.
    // -----------------------------------------------------------------------
    dword typeIds[3];
    typeIds[0] = m_api->FindResourceHandle(g_strEntityTypeIsland, 0);
    typeIds[1] = m_api->FindResourceHandle(g_strEntityTypeFort, 0);
    typeIds[2] = 0xFFFFFFFF;

    if (m_player && m_player->m_ship.m_hullCur)
    {
        int hitCount = 0;
        SHIP_COLLISION_RECORD *hits = (SHIP_COLLISION_RECORD *)m_renderService->QueryCollision(
            (dword)&m_state.m_pos, (dword)&m_state.m_ang, (dword)&m_box.x, (dword)&hitCount, 0, (dword)typeIds);

        if (hits)
        {
            int hitRecordCount = hitCount;

            CVECTOR *triP0 = new CVECTOR[hitRecordCount];
            CVECTOR *triP1 = new CVECTOR[hitRecordCount];
            CVECTOR *triEdge01 = new CVECTOR[hitRecordCount];          // V1 - V0
            CVECTOR *triEdge02 = new CVECTOR[hitRecordCount];          // V2 - V0
            CVECTOR *triEdge12 = new CVECTOR[hitRecordCount];          // V2 - V1
            CVECTOR *scratchAllocation = new CVECTOR[hitRecordCount];  // allocation 6 (unused)
            CVECTOR *triNormals = new CVECTOR[hitRecordCount];
            float *triPlaneD = new float[hitRecordCount];
            CVECTOR *scratchVec = new CVECTOR[hitRecordCount];
            float *scratchScalar = new float[hitRecordCount];

            if (hitRecordCount > 0)
            {
                for (int hitIndex = 0; hitIndex < hitRecordCount; ++hitIndex)
                {
                    SHIP_ENTITY *hitEntity = (SHIP_ENTITY *)(dword)m_api->GetEntity(hits[hitIndex].m_entityId);

                    void *verts = 0;
                    void *tris = 0;
                    m_renderService->GetTrack((dword)&verts, (dword)&tris, hitEntity->m_meshHandle,
                                              hits[hitIndex].m_group);

                    unsigned short *indices = (unsigned short *)tris;
                    int triangleIndex = (int)hits[hitIndex].m_triangle;
                    int vertexIndex0 = (int)indices[3 * triangleIndex];
                    int vertexIndex1 = (int)indices[3 * triangleIndex + 1];
                    int vertexIndex2 = (int)indices[3 * triangleIndex + 2];

                    SHIP_MESH_VERTEX *meshVertices = (SHIP_MESH_VERTEX *)verts;
                    CVECTOR trianglePoint0 = SHIP_TransformMeshVertex(meshVertices[vertexIndex0], hitEntity->m_matrix);
                    CVECTOR trianglePoint1 = SHIP_TransformMeshVertex(meshVertices[vertexIndex1], hitEntity->m_matrix);
                    CVECTOR trianglePoint2 = SHIP_TransformMeshVertex(meshVertices[vertexIndex2], hitEntity->m_matrix);

                    triP0[hitIndex] = trianglePoint0;
                    triP1[hitIndex] = trianglePoint1;
                    triEdge01[hitIndex] = SHIP_SubVec(trianglePoint1, trianglePoint0);
                    triEdge02[hitIndex] = SHIP_SubVec(trianglePoint2, trianglePoint0);
                    triEdge12[hitIndex] = SHIP_SubVec(trianglePoint2, trianglePoint1);

                    CVECTOR crossN = SHIP_CrossVec(triEdge01[hitIndex], triEdge02[hitIndex]);
                    float normalLength = (float)sqrt(crossN.x * crossN.x + crossN.z * crossN.z + crossN.y * crossN.y);
                    CVECTOR faceNormal;
                    VecDivide(&faceNormal, &crossN, normalLength);
                    triNormals[hitIndex] = faceNormal;
                    triPlaneD[hitIndex] = faceNormal.y * trianglePoint0.y + faceNormal.z * trianglePoint0.z
                                          + faceNormal.x * trianglePoint0.x;

                    scratchScalar[hitIndex] = 0.0f;
                    scratchVec[hitIndex] = CVECTOR(0.0f, 0.0f, 0.0f);
                }
            }

            int groupCount = m_renderService->GetFrameCount(m_shipMeshHandle);
            float bestDepth = 0.0f;
            CVECTOR newPos = m_state.m_pos;
            CVECTOR savedAngSpeed = m_state.m_angSpeed;
            SHIP_ROT_AXES savedAxes = SHIP_MakeRotAxes(m_savedState.m_ang);

            for (int group = 0; group < groupCount; ++group)
            {
                void *verts = 0;
                void *tris = 0;
                SHIP_MESH_RESULT *mesh =
                    (SHIP_MESH_RESULT *)m_renderService->GetTrack((dword)&verts, (dword)&tris, m_shipMeshHandle, group);
                int vertexCount = mesh->m_vertexCount;
                if (vertexCount <= 0)
                    continue;

                SHIP_MESH_VERTEX *meshVertices = (SHIP_MESH_VERTEX *)verts;

                for (int vertexIndex = 0; vertexIndex < vertexCount; ++vertexIndex)
                {
                    float lx = meshVertices[vertexIndex].x + m_meshOffset.x;
                    float ly = meshVertices[vertexIndex].y + m_meshOffset.y;
                    float lz = meshVertices[vertexIndex].z + m_meshOffset.z;

                    if (hitRecordCount <= 0)
                        continue;

                    CVECTOR savedWorld;
                    savedWorld.x =
                        lz * savedAxes.worldXZ + ly * savedAxes.worldXY + lx * savedAxes.worldXX + m_savedState.m_pos.x;
                    savedWorld.y =
                        lz * savedAxes.worldYZ + ly * savedAxes.worldYY + lx * savedAxes.worldYX + m_savedState.m_pos.y;
                    savedWorld.z =
                        lz * savedAxes.worldZZ + ly * savedAxes.worldZY + lx * savedAxes.worldZX + m_savedState.m_pos.z;

                    CVECTOR curWorld;
                    curWorld.x = lz * curAxes.worldXZ + ly * curAxes.worldXY + lx * curAxes.worldXX + m_state.m_pos.x;
                    curWorld.y = lz * curAxes.worldYZ + ly * curAxes.worldYY + lx * curAxes.worldYX + m_state.m_pos.y;
                    curWorld.z = lz * curAxes.worldZZ + ly * curAxes.worldZY + lx * curAxes.worldZX + m_state.m_pos.z;

                    for (int triangleIndex = 0; triangleIndex < hitRecordCount; ++triangleIndex)
                    {
                        const CVECTOR &normal = triNormals[triangleIndex];
                        float savedPlaneDistance = normal.x * savedWorld.x + normal.y * savedWorld.y
                                                   + normal.z * savedWorld.z - triPlaneD[triangleIndex];
                        float currentPlaneDistance = normal.x * curWorld.x + normal.y * curWorld.y
                                                     + normal.z * curWorld.z - triPlaneD[triangleIndex];

                        if (currentPlaneDistance * savedPlaneDistance < 0.0f)
                        {
                            float planeT = savedPlaneDistance / (savedPlaneDistance - currentPlaneDistance);

                            CVECTOR segmentDelta;
                            segmentDelta.x = curWorld.x - savedWorld.x;
                            segmentDelta.y = curWorld.y - savedWorld.y;
                            segmentDelta.z = curWorld.z - savedWorld.z;

                            CVECTOR hitPoint;
                            hitPoint.x = segmentDelta.x * planeT + savedWorld.x;
                            hitPoint.y = segmentDelta.y * planeT + savedWorld.y;
                            hitPoint.z = segmentDelta.z * planeT + savedWorld.z;

                            CVECTOR hitRelative = SHIP_SubVec(hitPoint, triP0[triangleIndex]);
                            const CVECTOR &edge01 = triEdge01[triangleIndex];
                            const CVECTOR &edge02 = triEdge02[triangleIndex];
                            const CVECTOR &edge12 = triEdge12[triangleIndex];

                            float cross01X = hitRelative.z * edge01.y - hitRelative.y * edge01.z;
                            float cross01Y = hitRelative.x * edge01.z - hitRelative.z * edge01.x;
                            float cross01Z = hitRelative.y * edge01.x - hitRelative.x * edge01.y;
                            float cross02X = hitRelative.y * edge02.z - hitRelative.z * edge02.y;
                            float cross02Y = hitRelative.z * edge02.x - hitRelative.x * edge02.z;
                            float cross02Z = hitRelative.x * edge02.y - hitRelative.y * edge02.x;

                            if (cross02Z * cross01Z + cross02Y * cross01Y + cross02X * cross01X >= 0.0)
                            {
                                CVECTOR hitRelativeToP1 = SHIP_SubVec(hitPoint, triP1[triangleIndex]);
                                float cross12X = hitRelativeToP1.y * edge12.z - hitRelativeToP1.z * edge12.y;
                                float cross12Y = hitRelativeToP1.z * edge12.x - hitRelativeToP1.x * edge12.z;
                                float cross12Z = hitRelativeToP1.x * edge12.y - hitRelativeToP1.y * edge12.x;

                                if (cross12Z * cross01Z + cross12Y * cross01Y + cross12X * cross01X < 0.0)
                                {
                                    float reverseX = savedWorld.x - curWorld.x;
                                    float reverseY = savedWorld.y - curWorld.y;
                                    float reverseZ = savedWorld.z - curWorld.z;
                                    float segmentLength =
                                        (float)sqrt(reverseX * reverseX + reverseZ * reverseZ + reverseY * reverseY);
                                    float depth = segmentLength * (1.0f - planeT);

                                    if (depth > bestDepth)
                                    {
                                        float dotDelta = segmentDelta.z * normal.z + segmentDelta.y * normal.y
                                                         + segmentDelta.x * normal.x;
                                        if (dotDelta < 0.0)
                                        {
                                            bestDepth = depth;

                                            CVECTOR toHitPoint = SHIP_SubVec(hitPoint, curWorld);
                                            float toHitLength =
                                                (float)sqrt(toHitPoint.x * toHitPoint.x + toHitPoint.z * toHitPoint.z
                                                            + toHitPoint.y * toHitPoint.y);
                                            CVECTOR hitNormal;
                                            hitNormal.x = toHitPoint.x / toHitLength;
                                            hitNormal.y = toHitPoint.y / toHitLength;
                                            hitNormal.z = toHitPoint.z / toHitLength;

                                            float projectedX = hitPoint.x + m_state.m_pos.x;
                                            float projectedY = hitPoint.y + m_state.m_pos.y;
                                            float projectedZ = hitPoint.z + m_state.m_pos.z;
                                            float correctedX = (projectedX - curWorld.x) + hitNormal.x * 0.001f;
                                            float correctedY = (projectedY - curWorld.y) + hitNormal.y * 0.001f;
                                            float correctedZ = (projectedZ - curWorld.z) + hitNormal.z * 0.001f;

                                            float dotHit = toHitPoint.z * normal.z + toHitPoint.y * normal.y
                                                           + toHitPoint.x * normal.x;
                                            float doubleNormalX = normal.x + normal.x;
                                            float doubleNormalY = normal.y + normal.y;
                                            float doubleNormalZ = normal.z + normal.z;
                                            float reflectedX =
                                                ((curWorld.x - hitPoint.x) + doubleNormalX * dotHit) * 0.5f;
                                            float reflectedY =
                                                ((curWorld.y - hitPoint.y) + doubleNormalY * dotHit) * 0.5f;
                                            float reflectedZ =
                                                (dotHit * doubleNormalZ + (curWorld.z - hitPoint.z)) * 0.5f;

                                            newPos.x = reflectedX + correctedX;
                                            newPos.y = reflectedY + correctedY;
                                            newPos.z = reflectedZ + correctedZ;

                                            if (m_player && m_state.m_speed.z > 0.029999999f)
                                            {
                                                m_soundService->PlaySoundByName(g_strSoundShip2Island,
                                                                                (dword)&m_state.m_pos, 0);

                                                PLAYER *player = m_player;
                                                int hullMax = player->m_ship.m_hullMax;
                                                int hullCur = player->m_ship.m_hullCur;
                                                int damageBase = hullCur + hullMax / 4;
                                                int damage = (int)((double)damageBase * m_state.m_speed.z * 1.25f);
                                                hullCur -= damage;
                                                player->m_ship.m_hullCur = hullCur;
                                                if (hullCur < 0)
                                                    player->m_ship.m_hullCur = 0;

                                                if (hullMax != 0)
                                                    player->m_ship.m_hullRatio =
                                                        (float)player->m_ship.m_hullCur / (float)hullMax;

                                                if (!player->m_ship.m_hullCur)
                                                {
                                                    if (player->m_state & 2)
                                                        player->m_unk_08C = 0xFFFFFFFF;
                                                    Sink(player);
                                                }
                                            }

                                            m_state.m_speed.z = 0.02f;
                                            unk_47BC = 0.0f;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }

            m_state.m_angSpeed = savedAngSpeed;
            m_state.m_pos = newPos;

            delete[] triP0;
            delete[] triP1;
            delete[] triEdge01;
            delete[] triEdge02;
            delete[] triEdge12;
            delete[] scratchAllocation;
            delete[] triNormals;
            delete[] triPlaneD;
            delete[] scratchVec;
            delete[] scratchScalar;
        }
    }

    if (m_state.m_steer > 1.0f)
        m_state.m_steer = 1.0f;
    if (m_state.m_steer < -1.0f)
        m_state.m_steer = -1.0f;
}
