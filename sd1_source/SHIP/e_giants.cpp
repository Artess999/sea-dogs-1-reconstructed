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
                m_service3->s03((dword)m_47C4, 1);
                m_47C4 = -1;
            }
            if (m_state.m_pos.y < -2.0f)
                player->m_state &= ~1u;

            float sx = ftime * m_state.m_speed.x;
            float sy = ftime * m_state.m_speed.y;
            float sz = ftime * m_state.m_speed.z;
            m_state.m_pos.x += sx * m_matrix.m00 + sy * m_matrix.m10 +
                               sz * m_matrix.m20;
            m_state.m_pos.z += sx * m_matrix.m02 + sy * m_matrix.m12 +
                               sz * m_matrix.m22;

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

        dword coordId = m_api->s42(aCoordinator, 0);
        SHIP_COORD * coord = (SHIP_COORD *)(dword)m_api->s40(coordId);
        if (coord)
        {
            float windSpeed = (float)coord->s11(0);
            float windAngle = (float)coord->s11(1);
            wind.z = (float)(cos((double)windAngle) * (double)windSpeed);
            wind.x = (float)(sin((double)windAngle) * (double)windSpeed);
        }

        m_savedState = m_state;
        UpdateState(&m_state, &wind, ftime);

        if (m_state.m_flags & 1u)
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

        if (m_state.m_flags & 0x3Eu)
        {
            m_flags &= ~8u;

            CVECTOR backPoint;
            backPoint.x = m_matrix.m30 - m_boxZ * m_matrix.m20;
            backPoint.y = -m_boxZ * m_matrix.m21;
            backPoint.z = m_matrix.m32 - m_boxZ * m_matrix.m22;

            dword targetIds[3];
            targetIds[0] = m_api->s42(aIsland, 0);
            targetIds[1] = m_api->s42(aFort, 0);
            targetIds[2] = (dword)-1;

            float scanRange = (m_state.m_speed.z + m_boxZ) * 10.0f;
            // The reference computes the base yaw trig before the fan loops.
            float yawCos = (float)cos((double)m_value[4]);
            float yawSin = (float)sin((double)m_value[4]);

            m_26DF4 = 0.0f;
            m_26DF8 = 0.0f;
            for (int sampleIndex = 0; sampleIndex < 20; ++sampleIndex)
            {
                float angle;
                if (sampleIndex < 10)
                    angle = m_value[4] - ((float)sampleIndex + 1.0f) * 0.06f;
                else
                    angle = ((float)(sampleIndex - 10) + 1.0f) * 0.06f +
                            m_value[4];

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
                float frac = m_service2->s32(&startPoint, &endPoint,
                                             &rayHit, &rayFlag, &rayParam,
                                             &rayNormal, 1, targetIds);
                if (frac > 1.0f)
                    frac = 1.0f;
                m_waveSamples[sampleIndex] = frac;
                float span = 1.0f - frac;
                if (sampleIndex < 10)
                    m_26DF4 += span * (float)sampleIndex * 0.1f;
                else
                    m_26DF8 += span * (float)(19 - sampleIndex) * 0.1f;
            }
            m_26DF4 *= 0.22222222f;
            m_26DF8 *= 0.22222222f;
            m_26DFC = 0.0f;

            for (int j = -2; j < 3; ++j)
            {
                CVECTOR startPoint;
                startPoint.x = (float)j * m_matrix.m00 * m_boxX +
                               m_state.m_pos.x - m_boxZ * m_matrix.m20;
                startPoint.y = 0.1f;
                startPoint.z = (float)j * m_matrix.m02 * m_boxX +
                               m_state.m_pos.z - m_boxZ * m_matrix.m22;

                CVECTOR endPoint;
                endPoint.x = startPoint.x + scanRange * m_matrix.m20;
                endPoint.y = 0.1f;
                endPoint.z = startPoint.z + scanRange * m_matrix.m22;

                CVECTOR rayHit;
                dword rayFlag;
                dword rayParam;
                CVECTOR rayNormal;
                float frac = m_service2->s32(&startPoint, &endPoint,
                                             &rayHit, &rayFlag, &rayParam,
                                             &rayNormal, 1, targetIds);
                if (frac > 1.0f)
                    frac = 1.0f;
                m_26DFC += frac * 0.2f;
            }

            m_flags |= 8u;
            m_state.m_1B0 = 0.0f;
            if ((m_state.m_flags & 8u) == 0)
                m_state.m_sailState = 1.0f;

            SHIP * enemy = (SHIP *)(dword)m_api->s40(m_state.m_enemyId);
            CVECTOR enemyTarget;
            if (enemy && (m_state.m_flags & 0x10u) == 0)
            {
                int classOffset = 0;
                switch (player->m_ship.m_name[0])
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
                float avoidRange = flt_1001E844[4 * player->m_ship.m_554 +
                                                classOffset];

                if (enemy->m_08 == m_08)
                {
                    enemyTarget.x = enemy->m_state.m_pos.x;
                    enemyTarget.y = enemy->m_state.m_pos.y;
                    enemyTarget.z = enemy->m_state.m_pos.z;

                    CVECTOR toEnemy;
                    toEnemy.x = enemy->m_state.m_pos.x - m_state.m_pos.x;
                    toEnemy.y = enemy->m_state.m_pos.y - m_state.m_pos.y;
                    toEnemy.z = enemy->m_state.m_pos.z - m_state.m_pos.z;
                    float enemyDist = (float)sqrt(toEnemy.LengthSq());
                    CVECTOR dir(toEnemy.x / enemyDist,
                                toEnemy.y / enemyDist,
                                toEnemy.z / enemyDist);

                    if (m_state.m_flags & 8u)
                    {
                        float dx = enemy->m_state.m_pos.x - m_state.m_pos.x;
                        float dy = enemy->m_state.m_pos.y - m_state.m_pos.y;
                        float dz = enemy->m_state.m_pos.z - m_state.m_pos.z;
                        float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
                        if (dist - enemy->m_134 - m_134 > 2.0f)
                        {
                            m_4754 = 1;
                            m_state.m_sailState = 1.0f;
                        }

                        dx = enemy->m_state.m_pos.x - m_state.m_pos.x;
                        dy = enemy->m_state.m_pos.y - m_state.m_pos.y;
                        dz = enemy->m_state.m_pos.z - m_state.m_pos.z;
                        dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
                        if (dist - enemy->m_134 - m_134 < 1.0f)
                        {
                            m_4754 = 0;
                            m_state.m_sailState = 0.0f;
                        }
                    }
                    else if (m_state.m_flags & 0x20u)
                    {
                        float dx = enemy->m_state.m_pos.x - m_state.m_pos.x;
                        float dy = enemy->m_state.m_pos.y - m_state.m_pos.y;
                        float dz = enemy->m_state.m_pos.z - m_state.m_pos.z;
                        float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
                        if (dist - enemy->m_134 - m_134 > 4.0f)
                            m_4754 = 1;

                        dx = enemy->m_state.m_pos.x - m_state.m_pos.x;
                        dy = enemy->m_state.m_pos.y - m_state.m_pos.y;
                        dz = enemy->m_state.m_pos.z - m_state.m_pos.z;
                        dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
                        if (dist - enemy->m_134 - m_134 < 2.0f)
                            m_4754 = 0;

                        CVECTOR rayHit;
                        CVECTOR rayNormal;
                        float frac = m_service2->s32(&m_state.m_pos,
                                                     &enemyTarget,
                                                     &rayHit, &rayHit, &rayHit,
                                                     &rayNormal, 1, targetIds);
                        if (frac <= 1.0f)
                            m_4754 = 1;

                        if (m_4754 == 1)
                        {
                            m_state.m_1B0 =
                                dir.x * m_matrix.m00 +
                                dir.y * m_matrix.m01 +
                                dir.z * m_matrix.m02;
                        }
                        else
                        {
                            float range = (enemy->m_boxX + m_boxX) * 1.7f;
                            float sepX = m_state.m_pos.x - enemy->m_state.m_pos.x;
                            float sepY = m_state.m_pos.y - enemy->m_state.m_pos.y;
                            float sepZ = m_state.m_pos.z - enemy->m_state.m_pos.z;
                            float sepDist = (float)sqrt(sepX * sepX +
                                                        sepY * sepY +
                                                        sepZ * sepZ);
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
                            pointA.x = enemy->m_state.m_pos.x +
                                       range * ownAxis.x;
                            pointA.y = enemy->m_state.m_pos.y +
                                       range * ownAxis.y;
                            pointA.z = enemy->m_state.m_pos.z +
                                       range * ownAxis.z;

                            CVECTOR aDelta;
                            aDelta.x = pointA.x - m_state.m_pos.x;
                            aDelta.y = pointA.y - m_state.m_pos.y;
                            aDelta.z = pointA.z - m_state.m_pos.z;
                            float aLen = (float)sqrt(aDelta.LengthSq());
                            CVECTOR dirA(aDelta.x / aLen, aDelta.y / aLen,
                                         aDelta.z / aLen);
                            float dotA = dirA.x * enemyFwd.x +
                                         dirA.y * enemyFwd.y +
                                         dirA.z * enemyFwd.z;
                            float absDotA = (float)fabs((double)dotA);
                            CVECTOR point1;
                            point1.x = pointA.x + absDotA * enemyFwd.x;
                            point1.y = pointA.y + absDotA * enemyFwd.y;
                            point1.z = pointA.z + absDotA * enemyFwd.z;

                            CVECTOR pointD;
                            pointD.x = enemy->m_state.m_pos.x -
                                       range * ownAxis.x;
                            pointD.y = enemy->m_state.m_pos.y -
                                       range * ownAxis.y;
                            pointD.z = enemy->m_state.m_pos.z -
                                       range * ownAxis.z;

                            CVECTOR dDelta;
                            dDelta.x = pointD.x - m_state.m_pos.x;
                            dDelta.y = pointD.y - m_state.m_pos.y;
                            dDelta.z = pointD.z - m_state.m_pos.z;
                            float dLen = (float)sqrt(dDelta.LengthSq());
                            CVECTOR dirD(dDelta.x / dLen, dDelta.y / dLen,
                                         dDelta.z / dLen);
                            float dotD = dirD.x * enemyFwd.x +
                                         dirD.y * enemyFwd.y +
                                         dirD.z * enemyFwd.z;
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
                                CVECTOR steerDir(steerDelta.x / sLen,
                                                 steerDelta.y / sLen,
                                                 steerDelta.z / sLen);
                                m_state.m_1B0 =
                                    steerDir.x * ownAxis.x +
                                    steerDir.y * ownAxis.y +
                                    steerDir.z * ownAxis.z;
                                m_state.m_sailState =
                                    (float)fabs((double)(
                                        steerDir.x * ownFwd.x +
                                        steerDir.y * ownFwd.y +
                                        steerDir.z * ownFwd.z));
                            }
                            else
                            {
                                CVECTOR steerDelta;
                                steerDelta.x = point2.x - m_state.m_pos.x;
                                steerDelta.y = point2.y - m_state.m_pos.y;
                                steerDelta.z = point2.z - m_state.m_pos.z;
                                float sLen = (float)sqrt(steerDelta.LengthSq());
                                CVECTOR steerDir(steerDelta.x / sLen,
                                                 steerDelta.y / sLen,
                                                 steerDelta.z / sLen);
                                m_state.m_1B0 =
                                    steerDir.x * ownAxis.x +
                                    steerDir.y * ownAxis.y +
                                    steerDir.z * ownAxis.z;
                                m_state.m_sailState =
                                    (float)fabs((double)(
                                        steerDir.x * ownFwd.x +
                                        steerDir.y * ownFwd.y +
                                        steerDir.z * ownFwd.z));
                            }
                        }
                    }
                    else
                    {
                        float dx = enemy->m_state.m_pos.x - m_state.m_pos.x;
                        float dy = enemy->m_state.m_pos.y - m_state.m_pos.y;
                        float dz = enemy->m_state.m_pos.z - m_state.m_pos.z;
                        float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
                        if (dist - enemy->m_134 - m_134 > avoidRange)
                            m_4754 = 1;

                        dx = enemy->m_state.m_pos.x - m_state.m_pos.x;
                        dy = enemy->m_state.m_pos.y - m_state.m_pos.y;
                        dz = enemy->m_state.m_pos.z - m_state.m_pos.z;
                        dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
                        if (dist - enemy->m_134 - m_134 < avoidRange - 2.0f)
                            m_4754 = 0;

                        CVECTOR rayHit;
                        CVECTOR rayNormal;
                        float frac = m_service2->s32(&m_state.m_pos,
                                                     &enemyTarget,
                                                     &rayHit, &rayHit, &rayHit,
                                                     &rayNormal, 1, targetIds);
                        if (frac <= 1.0f)
                            m_4754 = 1;

                        if (m_4754 == 1)
                        {
                            m_state.m_1B0 =
                                dir.x * m_matrix.m00 +
                                dir.y * m_matrix.m01 +
                                dir.z * m_matrix.m02;
                        }
                        else
                        {
                            m_state.m_1B0 =
                                dir.x * m_matrix.m20 +
                                dir.y * m_matrix.m21 +
                                dir.z * m_matrix.m22;
                            float lateral =
                                dir.x * m_matrix.m00 +
                                dir.y * m_matrix.m01 +
                                dir.z * m_matrix.m02;
                            if (lateral > 0.0)
                                m_state.m_1B0 = -m_state.m_1B0;

                            float ex = enemy->m_state.m_pos.x -
                                       m_state.m_pos.x;
                            float ey = enemy->m_state.m_pos.y -
                                       m_state.m_pos.y;
                            float ez = enemy->m_state.m_pos.z -
                                       m_state.m_pos.z;
                            float closeDist = (float)sqrt(ex * ex + ey * ey +
                                                          ez * ez);
                            if (closeDist < m_134 + 1.0f)
                            {
                                m_state.m_1B0 =
                                    -(m_matrix.m00 * dir.x +
                                      m_matrix.m01 * dir.y +
                                      m_matrix.m02 * dir.z);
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
                    CVECTOR dir(enemyDelta.x / enemyLen,
                                enemyDelta.y / enemyLen,
                                enemyDelta.z / enemyLen);

                    float dx2 = enemyTarget.x - m_state.m_pos.x;
                    float dy2 = enemyTarget.y - m_state.m_pos.y;
                    float dz2 = enemyTarget.z - m_state.m_pos.z;
                    float enemyWorldDist = (float)sqrt(dx2 * dx2 + dy2 * dy2 +
                                                       dz2 * dz2);
                    if (enemyWorldDist > avoidRange)
                        m_4754 = 1;
                    if (enemyWorldDist < avoidRange * 0.5f)
                        m_4754 = 0;

                    CVECTOR rayHit;
                    CVECTOR rayNormal;
                    float frac = m_service2->s32(&m_state.m_pos,
                                                 &enemyTarget,
                                                 &rayHit, &rayHit, &rayHit,
                                                 &rayNormal, 1, targetIds);
                    if (frac <= 1.0f)
                        m_4754 = 1;

                    if (m_4754 == 1)
                    {
                        m_state.m_1B0 =
                            dir.x * m_matrix.m00 +
                            dir.y * m_matrix.m01 +
                            dir.z * m_matrix.m02;
                        m_4754 = 0;
                    }
                    else
                    {
                        m_state.m_1B0 =
                            dir.x * m_matrix.m20 +
                            dir.y * m_matrix.m21 +
                            dir.z * m_matrix.m22;
                        float lateral =
                            dir.x * m_matrix.m00 +
                            dir.y * m_matrix.m01 +
                            dir.z * m_matrix.m02;
                        if (lateral > 0.0)
                            m_state.m_1B0 = -m_state.m_1B0;

                        float ex = enemyTarget.x - m_state.m_pos.x;
                        float ey = enemyTarget.y - m_state.m_pos.y;
                        float ez = enemyTarget.z - m_state.m_pos.z;
                        float closeDist = (float)sqrt(ex * ex + ey * ey +
                                                      ez * ez);
                        if (closeDist < 3.0f)
                        {
                            m_state.m_1B0 =
                                -(m_matrix.m00 * dir.x +
                                  m_matrix.m01 * dir.y +
                                  m_matrix.m02 * dir.z);
                            m_4754 = 0;
                        }
                    }
                }
            }

            try
            {
                if ((int)m_473C > 0)
                {
                    PointMove();
                }
                else
                {
                    if ((m_state.m_flags & 2u) ||
                        (((m_state.m_flags & 0x2Cu) != 0) &&
                         m_4754 == 1))
                    {
                        if (m_4748 == 1)
                        {
                            dword navigatorId = m_api->s42(aNavigator, 0);
                            srand(GetTickCount());

                            CVECTOR navTarget;
                            if (m_state.m_flags & 2u)
                            {
                                navTarget.x = m_state.m_1E0;
                                navTarget.y = m_state.m_1E4;
                                navTarget.z = m_state.m_1E8;
                            }
                            else
                            {
                                navTarget.x = enemyTarget.x;
                                navTarget.y = enemyTarget.y;
                                navTarget.z = enemyTarget.z;
                            }
                            navTarget.y = 0.0f;

                            m_api->s46(2020, navigatorId, m_id, aLss, m_id,
                                       12, &navTarget, 12, &m_state.m_pos);
                            m_4748 = 0;
                        }
                    }

                    if (((m_state.m_flags & 0x2Cu) != 0) && m_4754 == 1)
                    {
                        float tx = enemyTarget.x - m_state.m_pos.x;
                        float ty = enemyTarget.y - m_state.m_pos.y;
                        float tz = enemyTarget.z - m_state.m_pos.z;
                        float targetDist = (float)sqrt(tx * tx + ty * ty +
                                                       tz * tz);
                        if (targetDist < 3.0f)
                        {
                            if (m_api->s40(m_state.m_enemyId))
                            {
                                SHIP * enemyShip = (SHIP *)(dword)m_api->s40(
                                    m_state.m_enemyId);
                                float sx = enemyShip->m_state.m_pos.x -
                                           m_state.m_pos.x;
                                float sy = enemyShip->m_state.m_pos.y -
                                           m_state.m_pos.y;
                                float sz = enemyShip->m_state.m_pos.z -
                                           m_state.m_pos.z;
                                float sLen = (float)sqrt(sx * sx + sy * sy +
                                                         sz * sz);
                                CVECTOR steerDir(sx / sLen, sy / sLen,
                                                 sz / sLen);
                                float dotFwd =
                                    steerDir.x * m_matrix.m20 +
                                    steerDir.y * m_matrix.m21 +
                                    steerDir.z * m_matrix.m22;
                                float dotAxis =
                                    steerDir.x * m_matrix.m00 +
                                    steerDir.y * m_matrix.m01 +
                                    steerDir.z * m_matrix.m02;
                                if (dotFwd >= 0.0f)
                                {
                                    m_state.m_1B0 += dotAxis;
                                }
                                else
                                {
                                    if (dotAxis > 0.0)
                                        m_state.m_1B0 += 1.0;
                                    else
                                        m_state.m_1B0 -= 1.0;
                                }
                            }
                        }
                    }

                    float extra = 0.0f;
                    float factor = (m_26DFC - 0.4f) * 2.5f;
                    if (factor < 0.0)
                        factor = 0.0f;
                    if (factor > 1.0)
                        factor = 1.0f;
                    m_state.m_sailState *= factor;

                    if (m_state.m_1B0 >= 0.0)
                    {
                        factor = 1.0f - (m_26DF8 - 0.2f) * 1.6666666f;
                        if (factor < 0.0)
                            factor = 0.0f;
                        if (factor > 1.0)
                            factor = 1.0f;
                    }
                    else
                    {
                        factor = 1.0f - (m_26DF4 - 0.2f) * 1.6666666f;
                        if (factor < 0.0)
                            factor = 0.0f;
                        if (factor > 1.0)
                            factor = 1.0f;
                    }

                    float turn = factor * m_state.m_1B0;
                    m_state.m_1B0 = turn;
                    if (m_26DFC < 1.0f)
                    {
                        float sum = m_26DF4 + m_26DF8;
                        float absTurn = (float)fabs((double)turn);
                        extra = (absTurn + absTurn + 1.0f) *
                                ((m_26DF4 - m_26DF8) * 0.5f /
                                 (m_26DFC - 0.2f)) *
                                (sum * sum);
                    }
                    m_state.m_1B0 = extra + turn;
                }
            }
            catch (int e)
            {
                dword_1001E984->Log((void *)e);
                dword_1001E984->Log((void *)"SHIP::request_route");
                throw 0;
            }
            catch (...)
            {
                dword_1001E984->Log((void *)"SHIP::request_route");
                throw;
            }

            try
            {
                SHIP * other = (SHIP *)(dword)m_api->s40(m_api->s41(m_08));
                while (other)
                {
                    dword otherId = other->m_id;
                    if (otherId != m_id &&
                        (((m_state.m_flags & 0x28u) == 0) ||
                         otherId != m_state.m_enemyId))
                    {
                        float otherStep = other->m_state.m_speed.z +
                                          other->m_state.m_speed.z;
                        CVECTOR otherFuture;
                        otherFuture.x = other->m_state.m_pos.x +
                                        otherStep * other->m_matrix.m20;
                        otherFuture.y = other->m_state.m_pos.y +
                                        otherStep * other->m_matrix.m21;
                        otherFuture.z = other->m_state.m_pos.z +
                                        otherStep * other->m_matrix.m22;

                        float deltaX = otherFuture.x - m_state.m_pos.x;
                        float deltaY = otherFuture.y - m_state.m_pos.y;
                        float deltaZ = otherFuture.z - m_state.m_pos.z;
                        float distFuture = (float)sqrt(deltaX * deltaX +
                                                       deltaY * deltaY +
                                                       deltaZ * deltaZ);
                        float gap = distFuture - m_134 - other->m_134;

                        if (gap > 1.0f)
                        {
                            float dotDeltaFwd =
                                deltaZ * m_matrix.m22 +
                                deltaY * m_matrix.m21 +
                                deltaX * m_matrix.m20;
                            if (dotDeltaFwd >= 0.0f)
                            {
                                float n1x = otherFuture.x - m_state.m_pos.x;
                                float n1y = otherFuture.y - m_state.m_pos.y;
                                float n1z = otherFuture.z - m_state.m_pos.z;
                                float n1Len = (float)sqrt(n1x * n1x +
                                                         n1y * n1y +
                                                         n1z * n1z);
                                CVECTOR norm1(n1x / n1Len, n1y / n1Len,
                                              n1z / n1Len);
                                float row0Dot =
                                    norm1.x * m_matrix.m00 +
                                    norm1.y * m_matrix.m01 +
                                    norm1.z * m_matrix.m02;

                                float n2x = otherFuture.x - m_state.m_pos.x;
                                float n2y = otherFuture.y - m_state.m_pos.y;
                                float n2z = otherFuture.z - m_state.m_pos.z;
                                float n2Len = (float)sqrt(n2x * n2x +
                                                         n2y * n2y +
                                                         n2z * n2z);
                                CVECTOR norm2(n2x / n2Len, n2y / n2Len,
                                              n2z / n2Len);
                                float row2Dot =
                                    norm2.x * m_matrix.m20 +
                                    norm2.y * m_matrix.m21 +
                                    norm2.z * m_matrix.m22;

                                if (row0Dot >= 0.0f)
                                    m_state.m_1B0 -= row2Dot / gap;
                                else
                                    m_state.m_1B0 += row2Dot / gap;
                            }
                        }

                        float n3x = otherFuture.x - m_state.m_pos.x;
                        float n3y = otherFuture.y - m_state.m_pos.y;
                        float n3z = otherFuture.z - m_state.m_pos.z;
                        float n3Len = (float)sqrt(n3x * n3x + n3y * n3y +
                                                 n3z * n3z);
                        CVECTOR norm3(n3x / n3Len, n3y / n3Len, n3z / n3Len);
                        float steerFwdDot =
                            norm3.x * m_matrix.m20 +
                            norm3.y * m_matrix.m21 +
                            norm3.z * m_matrix.m22;
                        float steerAxisDot =
                            norm3.x * m_matrix.m00 +
                            norm3.y * m_matrix.m01 +
                            norm3.z * m_matrix.m02;

                        float ox = other->m_state.m_pos.x - m_state.m_pos.x;
                        float oy = other->m_state.m_pos.y - m_state.m_pos.y;
                        float oz = other->m_state.m_pos.z - m_state.m_pos.z;
                        float otherStateDist = (float)sqrt(ox * ox + oy * oy +
                                                          oz * oz);

                        if (steerFwdDot < 0.0f)
                        {
                            float amount = (steerFwdDot + 1.0f) /
                                           otherStateDist;
                            if (steerAxisDot > 0.0f)
                                m_state.m_1B0 -= amount;
                            else
                                m_state.m_1B0 += amount;
                        }
                        else
                        {
                            float amount = 1.0f / otherStateDist;
                            if (steerAxisDot > 0.0f)
                                m_state.m_1B0 -= amount;
                            else
                                m_state.m_1B0 += amount;
                        }

                        if (steerFwdDot > 0.0f)
                        {
                            float followRadius =
                                other->m_state.m_speed.z * 30.0f +
                                other->m_134;
                            CVECTOR otherLead;
                            otherLead.x = other->m_state.m_pos.x +
                                          followRadius * other->m_matrix.m20;
                            otherLead.y = other->m_state.m_pos.y +
                                          followRadius * other->m_matrix.m21;
                            otherLead.z = other->m_state.m_pos.z +
                                          followRadius * other->m_matrix.m22;

                            float other2Rx =
                                (other->m_matrix.m20 +
                                 other->m_matrix.m20) * other->m_134;
                            float other2Ry =
                                (other->m_matrix.m21 +
                                 other->m_matrix.m21) * other->m_134;
                            float other2Rz =
                                (other->m_matrix.m22 +
                                 other->m_matrix.m22) * other->m_134;
                            CVECTOR otherRear;
                            otherRear.x = other->m_state.m_pos.x - other2Rx;
                            otherRear.y = other->m_state.m_pos.y - other2Ry;
                            otherRear.z = other->m_state.m_pos.z - other2Rz;

                            float lx = otherLead.x - m_state.m_pos.x;
                            float ly = otherLead.y - m_state.m_pos.y;
                            float lz = otherLead.z - m_state.m_pos.z;
                            float cross1x =
                                lz * m_matrix.m21 - ly * m_matrix.m22;
                            float cross1y =
                                lx * m_matrix.m22 - lz * m_matrix.m20;
                            float cross1z =
                                ly * m_matrix.m20 - lx * m_matrix.m21;

                            float rx = otherRear.x - m_state.m_pos.x;
                            float ry = otherRear.y - m_state.m_pos.y;
                            float rz = otherRear.z - m_state.m_pos.z;
                            float cross2x =
                                rz * m_matrix.m21 - ry * m_matrix.m22;
                            float cross2y =
                                rx * m_matrix.m22 - rz * m_matrix.m20;
                            float cross2z =
                                ry * m_matrix.m20 - rx * m_matrix.m21;

                            if (cross1z * cross2z + cross1y * cross2y +
                                cross1x * cross2x < 0.0f)
                            {
                                float ownFollowRadius =
                                    m_state.m_speed.z * 30.0f + m_134;
                                CVECTOR ownLead;
                                ownLead.x = m_state.m_pos.x +
                                            ownFollowRadius * m_matrix.m20;
                                ownLead.y = m_state.m_pos.y +
                                            ownFollowRadius * m_matrix.m21;
                                ownLead.z = m_state.m_pos.z +
                                            ownFollowRadius * m_matrix.m22;

                                float own2Rx =
                                    (m_matrix.m20 + m_matrix.m20) * m_134;
                                float own2Ry =
                                    (m_matrix.m21 + m_matrix.m21) * m_134;
                                float own2Rz =
                                    (m_matrix.m22 + m_matrix.m22) * m_134;
                                CVECTOR ownRear;
                                ownRear.x = m_state.m_pos.x - own2Rx;
                                ownRear.y = m_state.m_pos.y - own2Ry;
                                ownRear.z = m_state.m_pos.z - own2Rz;

                                float cx = ownRear.x -
                                           other->m_state.m_pos.x;
                                float cy = ownRear.y -
                                           other->m_state.m_pos.y;
                                float cz = ownRear.z -
                                           other->m_state.m_pos.z;
                                float cross3x =
                                    cz * other->m_matrix.m21 -
                                    cy * other->m_matrix.m22;
                                float cross3y =
                                    cx * other->m_matrix.m22 -
                                    cz * other->m_matrix.m20;
                                float cross3z =
                                    cy * other->m_matrix.m20 -
                                    cx * other->m_matrix.m21;

                                float dx = ownLead.x -
                                           other->m_state.m_pos.x;
                                float dy = ownLead.y -
                                           other->m_state.m_pos.y;
                                float dz = ownLead.z -
                                           other->m_state.m_pos.z;
                                float cross4x =
                                    dz * other->m_matrix.m21 -
                                    dy * other->m_matrix.m22;
                                float cross4y =
                                    dx * other->m_matrix.m22 -
                                    dz * other->m_matrix.m20;
                                float cross4z =
                                    dy * other->m_matrix.m20 -
                                    dx * other->m_matrix.m21;

                                if (cross3z * cross4z + cross3y * cross4y +
                                    cross3x * cross4x < 0.0f)
                                {
                                    float sail =
                                        gap * m_state.m_sailState * 0.5f;
                                    m_state.m_sailState = sail;
                                    if (sail <= 0.0f)
                                        m_state.m_sailState = sail - 0.2f;
                                    else
                                        m_state.m_sailState = sail + 0.2f;
                                }
                            }
                        }
                    }

                    other = (SHIP *)(dword)m_api->s40(m_api->s43());
                }
            }
            catch (int e)
            {
                dword_1001E984->Log((void *)e);
                dword_1001E984->Log((void *)"SHIP::ship-ship_move");
                throw 0;
            }
            catch (...)
            {
                dword_1001E984->Log((void *)"SHIP::ship-ship_move");
                throw;
            }

            SHIP * entity = (SHIP *)(dword)m_api->s40(m_state.m_entityId);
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
                SHIP_ENTRY * entry = &m_entries[entryIndex];
                if (entry->m_type == 0xCA)
                {
                    bool active;
                    int level = m_state.m_sailLevel;
                    if (level == 0)
                        active = true;
                    else if (level == 1)
                        active = (entry->m_subtype == 1 ||
                                  entry->m_subtype == 4);
                    else
                        active = false;

                    m_api->s46(21, entry->m_entityId, 0, (char *)"l",
                               4098 - (active ? 1 : 0));
                }
            }
        }

        if (m_state.m_1B0 > 1.0f)
            m_state.m_1B0 = 1.0f;
        if (m_state.m_1B0 < -1.0f)
            m_state.m_1B0 = -1.0f;
        if (m_state.m_sailState > 1.0f)
            m_state.m_sailState = 1.0f;
        if (m_state.m_sailState < 0.0f)
            m_state.m_sailState = 0.0f;

        if (ftime > 0.1f)
            WaveMotion(0.1f);
        else
            WaveMotion(ftime);
    }
    catch (int e)
    {
        dword_1001E984->Log((void *)e);
        dword_1001E984->Log((void *)"SHIP::Move(float ftime)");
        throw 0;
    }
    catch (...)
    {
        dword_1001E984->Log((void *)"SHIP::Move(float ftime)");
        throw;
    }
}

void SHIP::PointMove()
{
    try
    {
        if ((m_26DF4 - m_26DF8) * m_4758 < 0.0 &&
            m_26DF8 + m_26DF4 > 0.3f &&
            (m_26DF4 / m_26DF8 > 4.0f ||
             m_26DF8 / m_26DF4 > 4.0f))
        {
            m_4758 = 0.0f;
        }

        if (m_4758 == 0.0f)
        {
            float dot2;
            {
                float m02 = m_matrix.m02;
                float m01 = m_matrix.m01;
                float m00 = m_matrix.m00;
                CVECTOR * cur = &((CVECTOR *)m_4744)[m_4740];
                float dx = cur->x - m_state.m_pos.x;
                float dy = cur->y - m_state.m_pos.y;
                float dz = cur->z - m_state.m_pos.z;
                float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
                CVECTOR dir(dx / dist, dy / dist, dz / dist);

                float dot = dir.x * m00 + dir.y * m01 + dir.z * m02;
                float heading = dot + dot;
                m_state.m_1B0 = heading;
                m_state.m_1B0 = heading * heading * heading;
            }
            {
                float m20 = m_matrix.m20;
                float m21 = m_matrix.m21;
                float m22 = m_matrix.m22;
                CVECTOR * cur = &((CVECTOR *)m_4744)[m_4740];
                float dx = cur->x - m_state.m_pos.x;
                float dy = cur->y - m_state.m_pos.y;
                float dz = cur->z - m_state.m_pos.z;
                float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
                CVECTOR dir(dx / dist, dy / dist, dz / dist);

                dot2 = dir.x * m20 + dir.y * m21 + dir.z * m22;
            }

            if (dot2 < 0.5f)
            {
                if (m_state.m_1B0 < 0.0)
                    m_state.m_1B0 = -9.0f;
                else
                    m_state.m_1B0 = 9.0f;
            }

            if (m_26DF8 + m_26DF4 != 0.0)
            {
                CVECTOR * cur = &((CVECTOR *)m_4744)[m_4740];
                float dx = cur->x - m_state.m_pos.x;
                float dy = cur->y - m_state.m_pos.y;
                float dz = cur->z - m_state.m_pos.z;
                float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);

                if (dist > 1.0f &&
                    dot2 < -0.3f &&
                    (m_26DF4 / m_26DF8 > 4.0f ||
                     m_26DF8 / m_26DF4 > 4.0f) &&
                    (m_26DF4 - m_26DF8) * m_state.m_1B0 < 0.0)
                {
                    if (m_26DF4 == 0.0)
                        m_4758 = -1.0f;
                    else
                        m_4758 = 1.0f;
                }
            }

            {
                CVECTOR * cur = &((CVECTOR *)m_4744)[m_4740];
                float dx = cur->x - m_state.m_pos.x;
                float dy = cur->y - m_state.m_pos.y;
                float dz = cur->z - m_state.m_pos.z;
                float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
                int nextIndex = (int)m_4740 + 1;

                if (nextIndex < (int)m_473C &&
                    dist < 1.7f &&
                    dist > 0.33f)
                {
                    CVECTOR * curPoint = &((CVECTOR *)m_4744)[m_4740];
                    float cdx = curPoint->x - m_state.m_pos.x;
                    float cdy = curPoint->y - m_state.m_pos.y;
                    float cdz = curPoint->z - m_state.m_pos.z;
                    float cdist = (float)sqrt(cdx * cdx + cdy * cdy + cdz * cdz);
                    CVECTOR curDir(cdx / cdist, cdy / cdist, cdz / cdist);

                    CVECTOR * points = (CVECTOR *)m_4744;
                    CVECTOR * segNext = &points[m_4740 + 1];
                    CVECTOR * segCur = &points[m_4740];
                    float ndx = segNext->x - segCur->x;
                    float ndy = segNext->y - segCur->y;
                    float ndz = segNext->z - segCur->z;
                    float ndist = (float)sqrt(ndx * ndx + ndy * ndy + ndz * ndz);
                    CVECTOR nextDir(ndx / ndist, ndy / ndist, ndz / ndist);

                    float cosAngle = curDir.x * nextDir.x +
                                     curDir.y * nextDir.y +
                                     curDir.z * nextDir.z;
                    float angle = (float)acos(cosAngle);

                    float m20 = m_matrix.m20;
                    float m21 = m_matrix.m21;
                    float m22 = m_matrix.m22;

                    CVECTOR * dirPoint = &((CVECTOR *)m_4744)[m_4740];
                    float ddx = dirPoint->x - m_state.m_pos.x;
                    float ddy = dirPoint->y - m_state.m_pos.y;
                    float ddz = dirPoint->z - m_state.m_pos.z;
                    float ddist = (float)sqrt(ddx * ddx + ddy * ddy + ddz * ddz);
                    CVECTOR dir(ddx / ddist, ddy / ddist, ddz / ddist);
                    float dotDir = dir.x * m20 + dir.y * m21 + dir.z * m22;

                    m_state.m_sailState =
                        (((0.2f / m_state.m_speed.z) * 0.636942625f) / angle) *
                        dotDir + 0.1f;
                }
            }
        }
        else
        {
            m_state.m_1B0 = m_4758;
            m_state.m_sailState = 0.1f;

            float m22 = m_matrix.m22;
            float m21 = m_matrix.m21;
            float m20 = m_matrix.m20;
            CVECTOR * cur = &((CVECTOR *)m_4744)[m_4740];
            float dx = cur->x - m_state.m_pos.x;
            float dy = cur->y - m_state.m_pos.y;
            float dz = cur->z - m_state.m_pos.z;
            float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
            float nx = dx / dist;
            float ny = dy / dist;
            float nz = dz / dist;
            float dot = nx * m20 + ny * m21 + nz * m22;

            if (dot > 0.5f)
                m_4758 = 0.0f;
        }

        {
            CVECTOR * cur = &((CVECTOR *)m_4744)[m_4740];
            float dx = cur->x - m_state.m_pos.x;
            float dy = cur->y - m_state.m_pos.y;
            float dz = cur->z - m_state.m_pos.z;
            float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
            float nx = dx / dist;
            float ny = dy / dist;
            float nz = dz / dist;
            int nextIndex = (int)m_4740 + 1;

            if (nextIndex < (int)m_473C)
            {
                CVECTOR * next = &((CVECTOR *)m_4744)[nextIndex];
                float ndx = next->x - m_state.m_pos.x;
                float ndy = next->y - m_state.m_pos.y;
                float ndz = next->z - m_state.m_pos.z;
                float ndist = (float)sqrt(ndx * ndx + ndy * ndy + ndz * ndz);
                float nnx = ndx / ndist;
                float nny = ndy / ndist;
                float nnz = ndz / ndist;
                float dot = nnx * nx + nny * ny + nnz * nz;

                if (dot < 0.5f)
                    m_4740 = nextIndex;
            }
            else
            {
                float fdx = cur->x - m_state.m_pos.x;
                float fdy = cur->y - m_state.m_pos.y;
                float fdz = cur->z - m_state.m_pos.z;
                float fdist = (float)sqrt(fdx * fdx + fdy * fdy + fdz * fdz);

                if (fdist < 1.7f)
                    m_4740 = nextIndex;
            }
        }

        dword flags = m_state.m_flags;
        if ((flags & 2) != 0 && m_474C > 15.0f)
        {
            if (m_4744)
            {
                operator delete(m_4744);
                m_4744 = 0;
            }
            m_473C = 0;
        }
        else if ((int)m_4740 >= (int)m_473C ||
                 (((flags & 0x2C) != 0) &&
                  (m_474C > 15.0f || m_4754 == 0)) ||
                 ((flags & 0x2E) == 0))
        {
            if (m_4744)
            {
                operator delete(m_4744);
                m_4744 = 0;
            }
            m_473C = 0;

            flags = m_state.m_flags;
            if ((flags & 0x0A) != 0)
            {
                m_state.m_flags = flags & ~2u;
                if ((flags & 8) == 0)
                    m_state.m_sailState = 0.0f;
            }
        }

        float extra = 0.0f;
        float factor = ((m_26DFC - 0.5f) * 1.6666666f) / m_state.m_speed.z;
        if (factor < 0.0)
            factor = 0.0f;
        if (factor > 1.0)
            factor = 1.0f;
        m_state.m_sailState = m_state.m_sailState * factor;

        if (m_state.m_1B0 < 0.0)
            factor = 1.0f - (m_26DF4 - 0.2f) * m_state.m_speed.z * 1.6666666f;
        else
            factor = 1.0f - (m_26DF8 - 0.2f) * m_state.m_speed.z * 1.6666666f;
        if (factor < 0.0)
            factor = 0.0f;
        if (factor > 1.0)
            factor = 1.0f;
        m_state.m_1B0 = m_state.m_1B0 * factor;

        if (m_26DFC < 1.0f)
        {
            float s = m_26DF8 + m_26DF4;
            float s2 = s * s;
            float ratio = ((m_26DF4 - m_26DF8) * 0.5f) / m_26DFC;
            extra = ratio * (s2 * s2);
        }
        m_state.m_1B0 = m_state.m_1B0 + extra;
    }
    catch (int e)
    {
        dword_1001E984->Log((void *)e);
        dword_1001E984->Log((void *)"SHIP::PointMove()");
        throw 0;
    }
    catch (...)
    {
        dword_1001E984->Log((void *)"SHIP::PointMove()");
        throw;
    }
}

// Helper view for the six-dword date record passed in message 0x668 payload[0].
// Only +0x04..+0x14 are read by the reference body.
struct SHIP_DATE_PAYLOAD
{
    dword m_00;      // +0x00
    dword m_minute;  // +0x04
    dword m_hour;    // +0x08
    dword m_day;     // +0x0C
    dword m_month;   // +0x10
    dword m_year;    // +0x14
};

dword SHIP::ProcessMessage(MESSAGE * message)
{
    try
    {

    if (!message)
        return 0;

    SHIP_MESSAGE_EXT * msg = (SHIP_MESSAGE_EXT *)message;
    dword msgType = msg->head.type;
    dword sender = msg->head.command;

    if (msgType > 0x669)
    {
        if (msgType > 0x7E0)
        {
            // 0x7E5: replace the ship's waypoint/path point array.
            if (msgType == 0x7E5)
            {
                dword byteSize = msg->payload[0].d;
                m_473C = byteSize / 12;
                if (m_4744)
                    operator delete(m_4744);
                m_4744 = 0;

                dword count = m_473C;
                m_4744 = operator new(12 * count);
                memcpy(m_4744, &msg->payload[1], byteSize);

                CVECTOR * points = (CVECTOR *)m_4744;
                for (dword j = 0; j < count; ++j)
                    points[j].y = 0.0f;

                m_4740 = 0;
                m_4748 = 1;
                m_474C = 0.0f;
                return 1;
            }

            // 0xBD2: request / refresh sail state from the coordinator.
            if (msgType == 0xBD2)
            {
                m_api->s46(0xBD2, (dword)m_4ADC, m_id, (char *)0, 0);

                if (m_state.m_sailState < 0.1)
                    m_state.m_sailLevel = 0;
                else if (m_state.m_sailState <= 0.9)
                    m_state.m_sailLevel = 1;
                else
                    m_state.m_sailLevel = 2;

                for (int i = 0; i < m_entryCount; ++i)
                {
                    SHIP_ENTRY * e = &m_entries[i];
                    if (e->m_type != 202)
                        continue;

                    int level = m_state.m_sailLevel;
                    bool active;
                    if (level == 0)
                        active = true;
                    else if (level == 1)
                        active = (e->m_subtype == 1 || e->m_subtype == 4);
                    else
                        active = false;

                    m_api->s46(0x15, e->m_entityId, 0, (char *)"l",
                               4098 - (active ? 1 : 0));
                    m_api->s46(0x15, e->m_entityId, 0, (char *)"l", 4103);
                }

                if (m_player)
                {
                    int id = (int)m_api->s42(aShip, 0);
                    while (id >= 0)
                    {
                        SHIP_PLAYER_HOLDER * holder =
                            (SHIP_PLAYER_HOLDER *)(dword)m_api->s40((dword)id);
                        if (!_strcmpi(m_state.m_nameA,
                                      holder->m_player->m_profile.m_name))
                            m_state.m_enemyId = (dword)id;
                        if (!_strcmpi(m_state.m_nameB,
                                      holder->m_player->m_profile.m_name))
                            m_state.m_entityId = (dword)id;
                        id = (int)m_api->s43();
                    }
                }

                m_state.m_timeAccum = 0.0f;
                return 1;
            }

            return 1;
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

            for (int i = 0; i < m_entryCount; ++i)
            {
                SHIP_ENTRY * e = &m_entries[i];
                if (e->m_type == 202)
                {
                    int level = m_state.m_sailLevel;
                    bool active;
                    if (level == 0)
                        active = true;
                    else if (level == 1)
                        active = (e->m_subtype == 1 || e->m_subtype == 4);
                    else
                        active = false;

                    m_api->s46(0x15, e->m_entityId, 0, (char *)"l",
                               4098 - (active ? 1 : 0));
                }
            }
            return 1;
        }

        // 0x7D0 and 0x7D7: sub-command switch.
        if (msgType == 0x7D0 || msgType == 0x7D7)
        {
            dword sub = msg->payload[0].d;
            switch (sub)
            {
            case 0:
            {
                dword islandId = m_api->s42(aIsland_0, 0);
                SHIP_ENTITY * island =
                    (SHIP_ENTITY *)(dword)m_api->s40(islandId);
                if (island)
                {
                    float ix = island->m_matrix.m30;
                    float iy = island->m_matrix.m31;
                    float iz = island->m_matrix.m32;
                    float dx = m_state.m_pos.x - ix;
                    float dy = m_state.m_pos.y - iy;
                    float dz = m_state.m_pos.z - iz;
                    float len = (float)sqrt(dx * dx + dy * dy + dz * dz);
                    float radius = island->m_134 + island->m_134;
                    m_state.m_1E0 = ix + (dx / len) * radius;
                    m_state.m_1E4 = iy + (dy / len) * radius;
                    m_state.m_1E8 = iz + (dz / len) * radius;
                }
                else
                {
                    float rz = (float)rand() * 0.000030518509f +
                               m_matrix.m32;
                    float ry = (float)rand() * 0.000030518509f +
                               m_matrix.m31;
                    float rx = (float)rand() * 0.000030518509f +
                               m_matrix.m30;
                    float dx = m_state.m_pos.x - rx;
                    float dy = m_state.m_pos.y - ry;
                    float dz = m_state.m_pos.z - rz;
                    float len = (float)sqrt(dx * dx + dy * dy + dz * dz);
                    m_state.m_1E0 = rx + (dx / len) * 80.0f;
                    m_state.m_1E4 = ry + (dy / len) * 80.0f;
                    m_state.m_1E8 = rz + (dz / len) * 80.0f;
                }

                if (m_473C > 0)
                {
                    if (m_4744)
                    {
                        operator delete(m_4744);
                        m_4744 = 0;
                    }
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
                m_api->s46(0x7D7, m_state.m_enemyId, m_id,
                           (char *)"l", 9);
                return 1;
            case 4:
                m_state.m_1E0 = msg->payload[2].f;
                m_state.m_1E4 = msg->payload[3].f;
                m_state.m_1E8 = msg->payload[4].f;
                if (m_473C > 0)
                {
                    if (m_4744)
                    {
                        operator delete(m_4744);
                        m_4744 = 0;
                    }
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
        return 1;
    }

    // 0x669: refresh sails.
    if (msgType == 0x669)
    {
        UpdateSails();
        return 1;
    }

    if (msgType > 0x666)
    {
        // 0x667: stop ship sound event.
        if (msgType == 0x667)
        {
            m_api->s46(31, (dword)m_476C, 0, (char *)0);
            return 1;
        }

        // 0x668: current date forwarded to all 202 entries.
        if (msgType == 0x668)
        {
            if (m_mainPlayer)
            {
                SHIP_DATE_PAYLOAD * date =
                    (SHIP_DATE_PAYLOAD *)(dword)msg->payload[0].d;
                if (date)
                {
                    m_lastDate =
                        ((((double)date->m_minute *
                           0.016666666666666666 +
                           (double)date->m_hour) *
                          0.041666666666666664 +
                          (double)date->m_day) *
                         0.032258064516129031 +
                         (double)date->m_month) *
                        0.083333333333333329 +
                        (double)date->m_year;

                    for (int n = 0; n < m_entryCount; ++n)
                    {
                        SHIP_ENTRY * e = &m_entries[n];
                        if (e->m_type == 202)
                            m_api->s46(0x15, e->m_entityId, 0, aLs_0,
                                       4101, 8, &m_lastDate);
                    }
                }
            }
            return 1;
        }
        return 1;
    }

    // 0x666: store two float parameters.
    if (msgType == 0x666)
    {
        m_4738 = msg->payload[0].f;
        m_4734 = msg->payload[1].f;
        return 1;
    }

    // 0x0E: ship definition / speed / handling load.
    if (msgType == 0x0E)
    {
        if (byte_1001D330 == 1)
        {
            SHIP_IDF idf;
            idf.Open(aResourceWorlds_1);

            float ranges[3];
            float mods[4];
            ranges[0] = strtod(idf.GetField(0, aFirerange), 0);
            ranges[1] = strtod(idf.GetField(1, aFirerange_0), 0);
            ranges[2] = strtod(idf.GetField(2, aFirerange_1), 0);
            mods[0] = strtod(idf.GetField(3, aFirerangeModif), 0);
            mods[1] = strtod(idf.GetField(4, aFirerangeModif_0), 0);
            mods[2] = strtod(idf.GetField(5, aFirerangeModif_1), 0);
            mods[3] = strtod(idf.GetField(6, aFirerangeModif_2), 0);

            idf.Close();
            byte_1001D330 = 0;

            for (int i2 = 0; i2 < 4; ++i2)
            {
                for (int i3 = 0; i3 < 4; ++i3)
                {
                    float range = mods[i3] * ranges[i2];
                    float cs = (float)cos(-5.8f);
                    float sn = (float)sin(-5.8f);
                    flt_1001E844[4 * i2 + i3] =
                        (sqrt(cs * cs * 0.98f / (range * range) +
                              sn * cs * (sn * cs)) +
                         sn * cs) /
                        (9.8f / (range * range));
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

        float volume = m_boxZ * m_boxY * m_boxX;
        m_state.m_14 = (float)pow(volume, 0.5);
        if (m_state.m_14 < 0.12f)
            m_state.m_14 = 0.12f;

        SHIP_DEF_VALUE rawValue;
        rawValue.d = (dword)dword_1001E834;
        m_47D0 = rawValue.f;

        if (!m_player)
            return 1;

        SHIP_IDF ships;
        ships.Open(aResourceWorlds_2);
        int record = ships.FindRecord(String1, m_player->m_ship.m_model);
        if (record == -1)
            return 1;

        const char * field = ships.GetField(record, aSpeedrate);
        m_state.m_08 = 0.0028f / strtod(field, 0) * 33.0f;
        m_state.m_0C = m_state.m_08 * 4.0f;

        field = ships.GetField(record, aTurnrate);
        m_state.m_10 = 9.0f / strtod(field, 0);

        field = ships.GetField(record, aCapacity);
        m_state.m_1CC = (int)strtol(field, 0, 0);

        float crewStat = (float)m_player->GetStat(2);
        if ((m_player->m_unk_4B0[1] & 3) != 0)
            crewStat += 4.0f;

        float crewFactor =
            (float)m_player->m_profile.m_monthCount * 0.3f +
            crewStat * 0.7f;
        float divisor = (crewFactor - 1.0f) * 0.02173913f + 0.8f;
        m_48B0 = m_state.m_08 / divisor;
        m_48B4 = m_state.m_0C / divisor;
        m_48B8 = m_state.m_10 / divisor;

        ships.Close();
        return 1;
    }

    // 0x19: combat damage / hit event.
    if (msgType == 0x19)
    {
        PLAYER * player = m_player;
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

        if (m_4768 != -1)
        {
            m_api->s46(0x19, (dword)m_4768, sender, aLlFff,
                       hitParam0, hitParam4,
                       hitPos.x, hitPos.y, hitPos.z);
        }

        dword explosionId = m_api->s47(0x0E, 0, 0, aSs,
                                       12, &hitPos, 12, &dirVec);
        m_api->s35(aExplosion, 40, explosionId);

        SHIP_PLAYER_HOLDER * ownerHolder =
            (SHIP_PLAYER_HOLDER *)(dword)m_api->s40(ownerEntityId);
        PLAYER * ownerPlayer = ownerHolder->m_player;

        HitEffect(hitPos.x, hitPos.y, hitPos.z, 0);

        if (m_state.m_flags & 1)
        {
            float limit = 40000.0f;
            if (m_player)
                limit = m_player->m_ship.m_hullRatio * 28000.0f + 12000.0f;
            if ((double)(int)m_48BC >= (double)limit)
            {
                m_48BC = 0;
                if (rand() % 40 == 20)
                    m_service3->s01(aShdmg, 0, 0);
            }
        }

        if (sender == (dword)m_modelId ||
            sender == (dword)m_entries[1].m_entityId)
        {
            if ((hitKind == 0 || hitKind == 3) &&
                CriticalHit(player, ownerPlayer, hitPos))
            {
                damageScale = 9999.9004f;
                sender = (dword)-1;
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
            case 0: factor = 1; break;
            case 1: factor = 12; break;
            case 2: factor = 3; break;
            case 3: factor = 6; break;
            default: break;
            }

            if ((float)player->m_ship.m_crewMax * 0.1f <
                (float)player->m_ship.m_crewCur)
            {
                if (ownerPlayer)
                    ownerPlayer->AdvanceTimeFor(
                        (int)((float)factor * damageScale * 0.5f),
                        player, 2);
                player->ApplyDamage(
                    (int)((float)factor * statFactor * damageScale * 0.25f),
                    2);
            }
            return 0;
        }

        int baseDamage = 0;
        switch (hitKind)
        {
        case 0:
            baseDamage = 10;
            if ((float)player->m_ship.m_crewMax * 0.1f <
                (float)player->m_ship.m_crewCur)
                player->ApplyDamage(
                    (int)(statFactor * damageScale * 0.1f), 2);
            break;
        case 1:
            baseDamage = 3;
            if ((float)player->m_ship.m_crewMax * 0.1f <
                (float)player->m_ship.m_crewCur)
                player->ApplyDamage(
                    (int)(statFactor * damageScale * 0.60000002f), 2);
            break;
        case 2:
            baseDamage = 5;
            if ((float)player->m_ship.m_crewMax * 0.1f <
                (float)player->m_ship.m_crewCur)
                player->ApplyDamage(
                    (int)(statFactor * damageScale * 0.1f), 2);
            break;
        case 3:
            baseDamage = 20;
            if ((float)player->m_ship.m_crewMax * 0.1f <
                (float)player->m_ship.m_crewCur)
                player->ApplyDamage(
                    (int)(statFactor * damageScale * 0.30000001f), 2);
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
                    ownerPlayer->AdvanceTimeFor((int)(damage * 0.5f),
                                                player, 2);
                }
                else
                {
                    int msgId = (int)m_api->s42(aMessageTermina_1, 0);
                    if (msgId >= 0)
                    {
                        m_api->s46(0x0E, (dword)msgId, 0, aS_2,
                                   strlen(m_textDestroy) + 1,
                                   m_textDestroy);
                        if (ownerPlayer->m_profile.m_isPlayer == 1)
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
            SHIP_ENTITY * enemy =
                (SHIP_ENTITY *)(dword)m_api->s40(m_state.m_enemyId);
            if (enemy)
            {
                float ex = enemy->m_matrix.m30;
                float ey = enemy->m_matrix.m31;
                float ez = enemy->m_matrix.m32;
                float dx = m_state.m_pos.x - ex;
                float dy = m_state.m_pos.y - ey;
                float dz = m_state.m_pos.z - ez;
                float len = (float)sqrt(dx * dx + dy * dy + dz * dz);
                m_state.m_1E0 = m_state.m_pos.x + (dx / len) * 99.99f;
                m_state.m_1E4 = m_state.m_pos.y + (dy / len) * 99.99f;
                m_state.m_1E8 = m_state.m_pos.z + (dz / len) * 99.99f;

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
        if ((float)player->m_ship.m_crewCur < minCrew)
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
            if ((int)hitEntry->m_field_14 <
                player->m_ship.m_hullMax / 20)
                return 0;

            SHIP_ENTITY * target =
                (SHIP_ENTITY *)(dword)m_api->s40(sender);
            dword fallId = m_api->s35(aFall, 2, 0);
            SHIP_ENTITY * fall =
                (SHIP_ENTITY *)(dword)m_api->s40(fallId);
            if (!fall)
                return 0;

            fall->m_destX = target->m_matrix.m30;
            fall->m_destY = target->m_matrix.m31;
            fall->m_destZ = target->m_matrix.m32;
            fall->m_destA = target->m_ax;
            fall->m_destB = target->m_ay;
            fall->m_destC = target->m_az;

            m_service3->s01(aMastFall, &m_state.m_pos, 0);
            HitEffect(fall->m_destX, fall->m_destY, fall->m_destZ, 1);

            float dx = fall->m_destX - hitPos.x;
            float dz = fall->m_destZ - hitPos.z;
            float len = (float)sqrt(dx * dx + dz * dz + 1.0f);
            float nx = dx / len;
            float ny = -1.0f / len;
            float nz = dz / len;
            float cx = dirVec.z * ny - dirVec.y * nz;
            float cy = dirVec.x * nz - dirVec.z * nx;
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

            m_api->s46(0x0E, fall->m_field_04, 0, aLfffffff, 260,
                       (double)velX, (double)0.2f, (double)velZ,
                       0.0, 0.0, (double)spin, 0.5);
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
                        m_api->s46(0x10005, (dword)m_4774, 0,
                                   (char *)"l", ent->m_field_10);
                    m_api->s82(e->m_entityId);
                    m_api->s37(e->m_entityId);
                    e->m_entityId = -1;
                }
            }

            dword groupCount = 0;
            dword * groupIds = m_api->s85(sender, &groupCount);
            for (dword mm = 0; mm < groupCount; ++mm)
            {
                SHIP_PLAYER_HOLDER * ent =
                    (SHIP_PLAYER_HOLDER *)(dword)m_api->s40(groupIds[mm]);
                if (ent)
                {
                    for (int nn = 0; nn < m_entryCount; ++nn)
                    {
                        SHIP_ENTRY * e = &m_entries[nn];
                        if (e->m_entityId == (int)groupIds[mm])
                        {
                            if (e->m_type == 202)
                                m_api->s46(0x15, e->m_entityId, 0,
                                           (char *)"l", 4099);
                            e->m_entityId = -1;
                        }
                    }
                }
            }

            int subtype = (int)hitEntry->m_subtype;
            if (subtype == 222 || subtype == 221)
            {
                for (int i1 = 0; i1 < m_entryCount; ++i1)
                {
                    SHIP_ENTRY * e = &m_entries[i1];
                    if (e->m_type == 202 && e->m_subtype == 5)
                        m_api->s46(0x15, e->m_entityId, 0,
                                   (char *)"l", 4099);
                }
            }
            if (subtype == 225 || subtype == 221)
            {
                for (int i2 = 0; i2 < m_entryCount; ++i2)
                {
                    SHIP_ENTRY * e = &m_entries[i2];
                    if (e->m_type == 202 && e->m_subtype == 7)
                        m_api->s46(0x15, e->m_entityId, 0,
                                   (char *)"l", 4099);
                }
            }
        }
        return 0;
    }

    // 0x100: apply damage forwarded by a 202 entry.
    if (msgType == 0x100)
    {
        float value = msg->payload[0].f;
        for (int ii = 0; ii < m_entryCount; ++ii)
        {
            SHIP_ENTRY * e = &m_entries[ii];
            if (e->m_type == 202)
                m_api->s46(0x15, e->m_entityId, m_id, aLf, 4102, value);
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

    return 1;
    }
    catch (int e)
    {
        dword_1001E984->Log((void *)e);
        dword_1001E984->Log((void *)"SHIP::ProcessMessage(BYTE* pData)");
        throw 0;
    }
    catch (...)
    {
        dword_1001E984->Log((void *)"SHIP::ProcessMessage(BYTE* pData)");
        throw;
    }
}

// Full reconstruction of SHIP::OnWave(float value) (reference 0x1000D990).
//
// Assumed existing context: SHIP.h and the module includes are already present.
//
// Required SHIP.h additions/signature fixes for this translation:
//   SHIP_API::s05(char * name, dword a) -> dword                 (vtable +0x14)
//   SHIP_API::s41(dword a) -> dword                              (vtable +0xA4)
//   SHIP_API::s43() already returns dword                         (vtable +0xAC)
//   SHIP_SERVICE2::s31(CVECTOR * pos, CVECTOR * ang, float * box,
//                       int * count, dword flags, dword * types) -> void *
//                                                                 (vtable +0x7C)
//   SHIP_MESH_RESULT needs: dword m_vertexCount;                 (+0x08)
//     (the existing dword m_count stays at +0x0C)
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
    dword          m_entityId;   // +0x00
    unsigned short m_triangle;   // +0x04 low 16 bits
    unsigned short m_group;      // +0x06 high 16 bits
};

struct SHIP_ROT_AXES
{
    float m114;   //  sinZ*sinX*sinY + cosZ*cosY
    float m112;   //  cosZ*sinX*sinY - sinZ*cosY
    float m111;   //  cosX*sinY
    float m110;   //  sinZ*cosX
    float m109;   //  cosZ*cosX
    float m105;   // -sinX
    float m103;   //  sinZ*sinX*cosY - cosZ*sinY
    float m130;   //  cosZ*sinX*cosY + sinZ*sinY
    float m126;   //  cosX*cosY
};

static SHIP_ROT_AXES SHIP_MakeRotAxes(const CVECTOR & ang)
{
    double cosY = cos((double)ang.y);
    double sinY = sin((double)ang.y);
    float  cosX = (float)cos((double)ang.x);
    double sinX = sin((double)ang.x);
    float  cosZ = (float)cos((double)ang.z);
    double sinZ = sin((double)ang.z);

    SHIP_ROT_AXES r;
    r.m114 = (float)(sinZ * sinX * sinY + cosZ * cosY);
    r.m112 = (float)(cosZ * sinX * sinY - sinZ * cosY);
    r.m111 = (float)(cosX * sinY);
    r.m110 = (float)(sinZ * cosX);
    r.m109 = (float)(cosZ * cosX);
    r.m105 = (float)(-sinX);
    r.m103 = (float)(sinZ * sinX * cosY - cosZ * sinY);
    r.m130 = (float)(cosZ * sinX * cosY + sinZ * sinY);
    r.m126 = (float)(cosX * cosY);
    return r;
}

static CVECTOR SHIP_SubVec(const CVECTOR & a, const CVECTOR & b)
{
    return CVECTOR(a.x - b.x, a.y - b.y, a.z - b.z);
}

static CVECTOR SHIP_CrossVec(const CVECTOR & a, const CVECTOR & b)
{
    return CVECTOR(a.y * b.z - a.z * b.y,
                   a.z * b.x - a.x * b.z,
                   a.x * b.y - a.y * b.x);
}

static float SHIP_LenSqVec(const CVECTOR & v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

static CVECTOR SHIP_NormalizeVec(const CVECTOR & v)
{
    float len = (float)sqrt(SHIP_LenSqVec(v));
    return CVECTOR(v.x / len, v.y / len, v.z / len);
}

static CVECTOR SHIP_TransformMeshVertex(const SHIP_MESH_VERTEX & v,
                                        const SHIP_MATRIX & m)
{
    CVECTOR p;
    p.x = v.x * m.m00 + v.y * m.m10 + v.z * m.m20 + m.m30;
    p.y = v.z * m.m21 + v.x * m.m01 + v.y * m.m11 + m.m31;
    p.z = v.z * m.m22 + v.x * m.m02 + v.y * m.m12 + m.m32;
    return p;
}

static void SHIP_BuildBoundsXZ(const CVECTOR & pos,
                               const SHIP_MATRIX & mat,
                               float boxX,
                               float boxZ,
                               CVECTOR out[4])
{
    float x00 = boxX * mat.m00;
    float z20 = boxZ * mat.m20;
    float x02 = boxX * mat.m02;
    float z22 = boxZ * mat.m22;

    out[0] = CVECTOR(x00 + z20 + pos.x, pos.y, x02 + z22 + pos.z);
    out[1] = CVECTOR(x00 - z20 + pos.x, pos.y, x02 - z22 + pos.z);
    out[2] = CVECTOR(-x00 - z20 + pos.x, pos.y, -x02 - z22 + pos.z);
    out[3] = CVECTOR(z20 - x00 + pos.x, pos.y, z22 - x02 + pos.z);
}

void SHIP::OnWave(float value)
{
    // -----------------------------------------------------------------------
    // Current-state rotation axes (same entries as SHIP::UpdateState).
    // -----------------------------------------------------------------------
    SHIP_ROT_AXES curAxes = SHIP_MakeRotAxes(m_state.m_ang);

    // -----------------------------------------------------------------------
    // Ship-vs-ship OBB collision loop.
    // -----------------------------------------------------------------------
    CVECTOR shipCorners[4];
    SHIP_BuildBoundsXZ(m_state.m_pos, m_matrix, m_boxX, m_boxZ, shipCorners);
    float savedPosY = m_state.m_pos.y;

    for (int id = (int)m_api->s41(m_08); id != -1; id = (int)m_api->s43())
    {
        if ((dword)id == m_id)
            continue;

        SHIP * other = (SHIP *)(dword)m_api->s40((dword)id);

        if (other->m_player->m_ship.m_hullCur <= 0)
            continue;
        if (!(other->m_boxX * -0.5f < other->m_state.m_pos.y))
            continue;

        float dx = other->m_state.m_pos.x - m_state.m_pos.x;
        float dy = other->m_state.m_pos.y - m_state.m_pos.y;
        float dz = other->m_state.m_pos.z - m_state.m_pos.z;
        float dist = (float)sqrt(dy * dy + dx * dx + dz * dz);

        if (!(other->m_134 + m_134 > dist && m_player->m_ship.m_hullCur > 0))
            continue;

        // Collision response mass ratio: other's box norm over both boxes.
        float ratio =
            (other->m_boxX * other->m_boxX +
             other->m_boxY * other->m_boxY +
             other->m_boxZ * other->m_boxZ) /
            (m_boxX * m_boxX +
             other->m_boxX * other->m_boxX +
             m_boxY * m_boxY +
             m_boxZ * m_boxZ +
             other->m_boxY * other->m_boxY +
             other->m_boxZ * other->m_boxZ);

        CVECTOR otherCorners[4];
        SHIP_BuildBoundsXZ(other->m_state.m_pos, other->m_matrix,
                           other->m_boxX, other->m_boxZ, otherCorners);

        // ---- First SAT: a ship corner inside the other ship polygon. ------
        int ownCornerIdx = -1;
        for (int ci = 0; ci < 4; ++ci)
        {
            const CVECTOR & s = shipCorners[ci];
            bool inside = true;
            for (int e = 0; e < 4; ++e)
            {
                int en = (e + 1) & 3;
                float cross =
                    (s.x - otherCorners[e].x) *
                    (otherCorners[en].z - otherCorners[e].z) -
                    (s.z - otherCorners[e].z) *
                    (otherCorners[en].x - otherCorners[e].x);
                if (cross < 0.0)
                {
                    inside = false;
                    break;
                }
            }
            if (inside)
            {
                ownCornerIdx = ci;
                break;
            }
        }

        bool applied = false;
        CVECTOR ownPenetration(0.0f, 0.0f, 0.0f);
        float ownTorque = 0.0f;

        if (ownCornerIdx >= 0)
        {
            const CVECTOR & ownCorner = shipCorners[ownCornerIdx];
            float bestDistSq = 1.0e20f;

            for (int e = 0; e < 4; ++e)
            {
                int en = (e + 1) & 3;
                const CVECTOR & start = otherCorners[e];
                const CVECTOR & end = otherCorners[en];
                float cross =
                    (ownCorner.x - start.x) * (end.z - start.z) -
                    (ownCorner.z - start.z) * (end.x - start.x);
                if (cross >= 0.0)
                {
                    CVECTOR edge = SHIP_SubVec(end, start);
                    CVECTOR diff = SHIP_SubVec(ownCorner, start);
                    float edgeLen = (float)sqrt(SHIP_LenSqVec(edge));
                    CVECTOR unit(edge.x / edgeLen, edge.y / edgeLen,
                                 edge.z / edgeLen);
                    float t = (unit.x * diff.x + unit.y * diff.y +
                               unit.z * diff.z) / edgeLen;
                    CVECTOR closest;
                    closest.x = edge.x * t + start.x;
                    closest.y = edge.y * t + start.y;
                    closest.z = edge.z * t + start.z;

                    CVECTOR pen = SHIP_SubVec(closest, ownCorner);
                    float distSq = SHIP_LenSqVec(pen);
                    if (distSq < bestDistSq)
                    {
                        bestDistSq = distSq;
                        ownPenetration = pen;

                        float rx = closest.x - m_state.m_pos.x;
                        float ry = closest.y - m_state.m_pos.y;
                        float rz = closest.z - m_state.m_pos.z;
                        ownTorque = rx * m_matrix.m20 +
                                    ry * m_matrix.m21 +
                                    rz * m_matrix.m22;
                        float localXdot = rx * m_matrix.m00 +
                                          ry * m_matrix.m01 +
                                          rz * m_matrix.m02;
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
                (ownPenetration.x * m_matrix.m00 +
                 ownPenetration.z * m_matrix.m20) *
                ratio * value * 0.0099999998f;
            m_state.m_speed.z +=
                (ownPenetration.z * m_matrix.m22 +
                 ownPenetration.x * m_matrix.m02) *
                ratio * value * 0.0099999998f;

            float angStep = ratio * value * 0.1f;
            if (ownTorque < 0.0)
                m_state.m_angSpeed.y -= angStep;
            else
                m_state.m_angSpeed.y += angStep;

            applied = true;
        }

        // ---- Second SAT: another ship corner inside our ship polygon. -----
        int otherCornerIdx = -1;
        for (int oi = 0; oi < 4; ++oi)
        {
            const CVECTOR & o = otherCorners[oi];
            bool inside = true;
            for (int e = 0; e < 4; ++e)
            {
                int en = (e + 1) & 3;
                float cross =
                    (o.x - shipCorners[e].x) *
                    (shipCorners[en].z - shipCorners[e].z) -
                    (o.z - shipCorners[e].z) *
                    (shipCorners[en].x - shipCorners[e].x);
                if (cross < 0.0)
                {
                    inside = false;
                    break;
                }
            }
            if (inside)
            {
                otherCornerIdx = oi;
                break;
            }
        }

        if (otherCornerIdx >= 0)
        {
            const CVECTOR & otherCorner = otherCorners[otherCornerIdx];
            float bestDistSq = 1.0e20f;
            CVECTOR secondPenetration(0.0f, 0.0f, 0.0f);
            float secondTorque = 0.0f;

            for (int e = 0; e < 4; ++e)
            {
                int en = (e + 1) & 3;
                const CVECTOR & start = shipCorners[e];
                const CVECTOR & end = shipCorners[en];
                float cross =
                    (otherCorner.x - start.x) * (end.z - start.z) -
                    (otherCorner.z - start.z) * (end.x - start.x);
                if (cross >= 0.0)
                {
                    CVECTOR edge = SHIP_SubVec(end, start);
                    CVECTOR diff = SHIP_SubVec(otherCorner, start);
                    float edgeLen = (float)sqrt(SHIP_LenSqVec(edge));
                    CVECTOR unit(edge.x / edgeLen, edge.y / edgeLen,
                                 edge.z / edgeLen);
                    float t = (unit.x * diff.x + unit.y * diff.y +
                               unit.z * diff.z) / edgeLen;
                    CVECTOR closest;
                    closest.x = edge.x * t + start.x;
                    closest.y = edge.y * t + start.y;
                    closest.z = edge.z * t + start.z;

                    CVECTOR pen = SHIP_SubVec(closest, otherCorner);
                    float distSq = SHIP_LenSqVec(pen);
                    if (distSq < bestDistSq)
                    {
                        bestDistSq = distSq;
                        secondPenetration = pen;

                        float rx = closest.x - m_state.m_pos.x;
                        float ry = closest.y - m_state.m_pos.y;
                        float rz = closest.z - m_state.m_pos.z;
                        secondTorque = rx * m_matrix.m20 +
                                       ry * m_matrix.m21 +
                                       rz * m_matrix.m22;
                        float localXdot = rx * m_matrix.m00 +
                                          ry * m_matrix.m01 +
                                          rz * m_matrix.m02;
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
                    (ownPenetration.x * m_matrix.m00 +
                     ownPenetration.z * m_matrix.m20) *
                    ratio * value * 0.0099999998f;
                m_state.m_speed.z -=
                    (ownPenetration.z * m_matrix.m22 +
                     ownPenetration.x * m_matrix.m02) *
                    ratio * value * 0.0099999998f;

                int prev = otherCornerIdx - 1;
                if (prev < 0)
                    prev = 3;
                int next = otherCornerIdx + 1;
                if (next == 4)
                    next = 0;

                CVECTOR A = SHIP_SubVec(otherCorners[prev], otherCorner);
                CVECTOR B = SHIP_SubVec(otherCorners[next], otherCorner);
                CVECTOR C = SHIP_SubVec(shipCorners[ownCornerIdx], otherCorner);

                float invALen =
                    1.0f / (float)sqrt(A.x * A.x + A.y * A.y + A.z * A.z);
                float invBLen =
                    1.0f / (float)sqrt(B.x * B.x + B.y * B.y + B.z * B.z);

                float tB =
                    (invBLen * B.z * C.z +
                     invBLen * B.y * C.y +
                     B.x * invBLen * C.x) * invBLen;
                CVECTOR pB;
                pB.x = B.x * tB + otherCorner.x;
                pB.y = tB * B.y + otherCorner.y;
                pB.z = tB * B.z + otherCorner.z;
                CVECTOR penB = SHIP_SubVec(shipCorners[ownCornerIdx], pB);

                float tA =
                    (invALen * A.z * C.z +
                     invALen * A.y * C.y +
                     A.x * invALen * C.x) * invALen;
                CVECTOR pA;
                pA.x = A.x * tA + otherCorner.x;
                pA.y = tA * A.y + otherCorner.y;
                pA.z = tA * A.z + otherCorner.z;
                CVECTOR penA = SHIP_SubVec(shipCorners[ownCornerIdx], pA);

                CVECTOR nB = SHIP_NormalizeVec(penB);
                CVECTOR nA = SHIP_NormalizeVec(penA);
                float dotB = nB.x * m_matrix.m20 +
                             nB.y * m_matrix.m21 +
                             nB.z * m_matrix.m22;
                float dotA = nA.x * m_matrix.m20 +
                             nA.y * m_matrix.m21 +
                             nA.z * m_matrix.m22;
                if (fabs((double)dotA) > fabs((double)dotB))
                    secondPenetration = penB;
                else
                    secondPenetration = penA;

                // Reference recomputes the torque from pA here.
                float pdx = pA.x - m_state.m_pos.x;
                float pdy = pA.y - m_state.m_pos.y;
                float pdz = pA.z - m_state.m_pos.z;
                secondTorque = pdx * m_matrix.m20 +
                               pdy * m_matrix.m21 +
                               pdz * m_matrix.m22;
                float pLocalX = pdx * m_matrix.m00 +
                                pdy * m_matrix.m01 +
                                pdz * m_matrix.m02;
                if (pLocalX > 0.0)
                    secondTorque = -secondTorque;
            }

            // Apply second response.
            m_state.m_pos.x -= secondPenetration.x * 0.5f * ratio;
            m_state.m_pos.y -= secondPenetration.y * 0.5f * ratio;
            m_state.m_pos.z -= secondPenetration.z * 0.5f * ratio;

            m_state.m_speed.x +=
                (secondPenetration.z * m_matrix.m20 +
                 secondPenetration.x * m_matrix.m00) *
                ratio * value * 0.0099999998f;
            m_state.m_speed.z +=
                (secondPenetration.z * m_matrix.m22 +
                 secondPenetration.x * m_matrix.m02) *
                ratio * value * 0.0099999998f;

            float angStep2 = ratio * value * 0.1f;
            if (secondTorque < 0.0)
                m_state.m_angSpeed.y -= angStep2;
            else
                m_state.m_angSpeed.y += angStep2;

            if (m_state.m_speed.x > 0.039999999f)
                m_state.m_speed.x = 0.039999999f;
            if (m_state.m_speed.x < -0.039999999f)
                m_state.m_speed.x = -0.039999999f;

            PLAYER * player = m_player;
            if (player && m_state.m_speed.z > 0.029999999f)
            {
                m_service3->s01(aShip2ship, &m_state.m_pos, 0);

                int hullMax = player->m_ship.m_hullMax;
                int hullCur = player->m_ship.m_hullCur;
                int base = hullCur + hullMax / 4;
                int damage =
                    (int)((double)base * m_state.m_speed.z * ratio * 1.25f);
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

            float oldAngSpeedY = m_state.m_angSpeed.y;
            m_state.m_speed.z = 0.02f;
            m_47BC = -1.0f;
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
    typeIds[0] = m_api->s05(aIsland_1, 0);
    typeIds[1] = m_api->s05(aFort_0, 0);
    typeIds[2] = 0xFFFFFFFF;

    if (m_player && m_player->m_ship.m_hullCur)
    {
        int hitCount = 0;
        SHIP_COLLISION_RECORD * hits = (SHIP_COLLISION_RECORD *)
            m_service2->s31(&m_state.m_pos, &m_state.m_ang, &m_boxX,
                            &hitCount, 0, typeIds);

        if (hits)
        {
            int n = hitCount;

            CVECTOR * triP0 = new CVECTOR[n];
            CVECTOR * triP1 = new CVECTOR[n];
            CVECTOR * triEdge01 = new CVECTOR[n];      // V1 - V0
            CVECTOR * triEdge02 = new CVECTOR[n];      // V2 - V0
            CVECTOR * triEdge12 = new CVECTOR[n];      // V2 - V1
            CVECTOR * unusedScratch = new CVECTOR[n];  // allocation 6 (unused)
            CVECTOR * triNormals = new CVECTOR[n];
            float   * triPlaneD = new float[n];
            CVECTOR * scratchVec = new CVECTOR[n];
            float   * scratchScalar = new float[n];

            if (n > 0)
            {
                for (int i = 0; i < n; ++i)
                {
                    SHIP_ENTITY * ent = (SHIP_ENTITY *)(dword)
                        m_api->s40(hits[i].m_entityId);

                    void * verts = 0;
                    void * tris = 0;
                    m_service2->s21(&verts, &tris, ent->m_field_10,
                                    hits[i].m_group);

                    unsigned short * indices = (unsigned short *)tris;
                    int tri = (int)hits[i].m_triangle;
                    int i0 = (int)indices[3 * tri];
                    int i1 = (int)indices[3 * tri + 1];
                    int i2 = (int)indices[3 * tri + 2];

                    SHIP_MESH_VERTEX * mv = (SHIP_MESH_VERTEX *)verts;
                    CVECTOR p0 = SHIP_TransformMeshVertex(mv[i0], ent->m_matrix);
                    CVECTOR p1 = SHIP_TransformMeshVertex(mv[i1], ent->m_matrix);
                    CVECTOR p2 = SHIP_TransformMeshVertex(mv[i2], ent->m_matrix);

                    triP0[i] = p0;
                    triP1[i] = p1;
                    triEdge01[i] = SHIP_SubVec(p1, p0);
                    triEdge02[i] = SHIP_SubVec(p2, p0);
                    triEdge12[i] = SHIP_SubVec(p2, p1);

                    CVECTOR crossN = SHIP_CrossVec(triEdge01[i],
                                                   triEdge02[i]);
                    float nrmLen = (float)sqrt(crossN.x * crossN.x +
                                               crossN.z * crossN.z +
                                               crossN.y * crossN.y);
                    CVECTOR nrm;
                    VecDivide(&nrm, &crossN, nrmLen);
                    triNormals[i] = nrm;
                    triPlaneD[i] = nrm.y * p0.y +
                                   nrm.z * p0.z +
                                   nrm.x * p0.x;

                    scratchScalar[i] = 0.0f;
                    scratchVec[i] = CVECTOR(0.0f, 0.0f, 0.0f);
                }
            }

            int groupCount = m_service2->s20(m_4794);
            float bestDepth = 0.0f;
            CVECTOR newPos = m_state.m_pos;
            CVECTOR savedAngSpeed = m_state.m_angSpeed;
            SHIP_ROT_AXES savedAxes = SHIP_MakeRotAxes(m_savedState.m_ang);

            for (int group = 0; group < groupCount; ++group)
            {
                void * verts = 0;
                void * tris = 0;
                SHIP_MESH_RESULT * mesh = (SHIP_MESH_RESULT *)
                    m_service2->s21(&verts, &tris, m_4794, group);
                int vertexCount = mesh->m_vertexCount;
                if (vertexCount <= 0)
                    continue;

                SHIP_MESH_VERTEX * mv = (SHIP_MESH_VERTEX *)verts;

                for (int vi = 0; vi < vertexCount; ++vi)
                {
                    float lx = mv[vi].x + m_110;
                    float ly = mv[vi].y + m_114;
                    float lz = mv[vi].z + m_118;

                    if (n <= 0)
                        continue;

                    CVECTOR savedWorld;
                    savedWorld.x = lz * savedAxes.m111 +
                                   ly * savedAxes.m112 +
                                   lx * savedAxes.m114 +
                                   m_savedState.m_pos.x;
                    savedWorld.y = lz * savedAxes.m105 +
                                   ly * savedAxes.m109 +
                                   lx * savedAxes.m110 +
                                   m_savedState.m_pos.y;
                    savedWorld.z = lz * savedAxes.m126 +
                                   ly * savedAxes.m130 +
                                   lx * savedAxes.m103 +
                                   m_savedState.m_pos.z;

                    CVECTOR curWorld;
                    curWorld.x = lz * curAxes.m111 +
                                 ly * curAxes.m112 +
                                 lx * curAxes.m114 +
                                 m_state.m_pos.x;
                    curWorld.y = lz * curAxes.m105 +
                                 ly * curAxes.m109 +
                                 lx * curAxes.m110 +
                                 m_state.m_pos.y;
                    curWorld.z = lz * curAxes.m126 +
                                 ly * curAxes.m130 +
                                 lx * curAxes.m103 +
                                 m_state.m_pos.z;

                    for (int j = 0; j < n; ++j)
                    {
                        const CVECTOR & normal = triNormals[j];
                        float d0 = normal.x * savedWorld.x +
                                   normal.y * savedWorld.y +
                                   normal.z * savedWorld.z -
                                   triPlaneD[j];
                        float d1 = normal.x * curWorld.x +
                                   normal.y * curWorld.y +
                                   normal.z * curWorld.z -
                                   triPlaneD[j];

                        if (d1 * d0 < 0.0f)
                        {
                            float t = d0 / (d0 - d1);

                            CVECTOR delta;
                            delta.x = curWorld.x - savedWorld.x;
                            delta.y = curWorld.y - savedWorld.y;
                            delta.z = curWorld.z - savedWorld.z;

                            CVECTOR hit;
                            hit.x = delta.x * t + savedWorld.x;
                            hit.y = delta.y * t + savedWorld.y;
                            hit.z = delta.z * t + savedWorld.z;

                            CVECTOR rel = SHIP_SubVec(hit, triP0[j]);
                            const CVECTOR & C = triEdge01[j];
                            const CVECTOR & D = triEdge02[j];
                            const CVECTOR & E = triEdge12[j];

                            float v314 = rel.z * C.y - rel.y * C.z;
                            float v315 = rel.x * C.z - rel.z * C.x;
                            float v316 = rel.y * C.x - rel.x * C.y;
                            float v379 = rel.y * D.z - rel.z * D.y;
                            float v380 = rel.z * D.x - rel.x * D.z;
                            float v381 = rel.x * D.y - rel.y * D.x;

                            if (v381 * v316 + v380 * v315 +
                                v379 * v314 >= 0.0)
                            {
                                CVECTOR rel2 = SHIP_SubVec(hit, triP1[j]);
                                float v374 = rel2.y * E.z - rel2.z * E.y;
                                float v375 = rel2.z * E.x - rel2.x * E.z;
                                float v376 = rel2.x * E.y - rel2.y * E.x;

                                if (v376 * v316 + v375 * v315 +
                                    v374 * v314 < 0.0)
                                {
                                    float sx = savedWorld.x - curWorld.x;
                                    float sy = savedWorld.y - curWorld.y;
                                    float sz = savedWorld.z - curWorld.z;
                                    float segLen = (float)sqrt(sx * sx +
                                                               sz * sz +
                                                               sy * sy);
                                    float depth = segLen * (1.0f - t);

                                    if (depth > bestDepth)
                                    {
                                        float dotDelta =
                                            delta.z * normal.z +
                                            delta.y * normal.y +
                                            delta.x * normal.x;
                                        if (dotDelta < 0.0)
                                        {
                                            bestDepth = depth;

                                            CVECTOR toHit =
                                                SHIP_SubVec(hit, curWorld);
                                            float toHitLen = (float)sqrt(
                                                toHit.x * toHit.x +
                                                toHit.z * toHit.z +
                                                toHit.y * toHit.y);
                                            CVECTOR nrm;
                                            nrm.x = toHit.x / toHitLen;
                                            nrm.y = toHit.y / toHitLen;
                                            nrm.z = toHit.z / toHitLen;

                                            float tmpX = hit.x +
                                                         m_state.m_pos.x;
                                            float tmpY = hit.y +
                                                         m_state.m_pos.y;
                                            float tmpZ = hit.z +
                                                         m_state.m_pos.z;
                                            float ax = (tmpX - curWorld.x) +
                                                       nrm.x * 0.001f;
                                            float ay = (tmpY - curWorld.y) +
                                                       nrm.y * 0.001f;
                                            float az = (tmpZ - curWorld.z) +
                                                       nrm.z * 0.001f;

                                            float dotHit =
                                                toHit.z * normal.z +
                                                toHit.y * normal.y +
                                                toHit.x * normal.x;
                                            float nx2 = normal.x + normal.x;
                                            float ny2 = normal.y + normal.y;
                                            float nz2 = normal.z + normal.z;
                                            float px = ((curWorld.x - hit.x) +
                                                        nx2 * dotHit) * 0.5f;
                                            float py = ((curWorld.y - hit.y) +
                                                        ny2 * dotHit) * 0.5f;
                                            float pz = (dotHit * nz2 +
                                                        (curWorld.z - hit.z)) *
                                                       0.5f;

                                            newPos.x = px + ax;
                                            newPos.y = py + ay;
                                            newPos.z = pz + az;

                                            if (m_player &&
                                                m_state.m_speed.z >
                                                    0.029999999f)
                                            {
                                                m_service3->s01(
                                                    aShip2island,
                                                    &m_state.m_pos, 0);

                                                PLAYER * player = m_player;
                                                int hullMax =
                                                    player->m_ship.m_hullMax;
                                                int hullCur =
                                                    player->m_ship.m_hullCur;
                                                int base = hullCur +
                                                           hullMax / 4;
                                                int damage = (int)(
                                                    (double)base *
                                                    m_state.m_speed.z *
                                                    1.25f);
                                                hullCur -= damage;
                                                player->m_ship.m_hullCur =
                                                    hullCur;
                                                if (hullCur < 0)
                                                    player->m_ship.m_hullCur =
                                                        0;

                                                if (hullMax != 0)
                                                    player->m_ship.m_hullRatio =
                                                        (float)player->m_ship.m_hullCur /
                                                        (float)hullMax;

                                                if (!player->m_ship.m_hullCur)
                                                {
                                                    if (player->m_state & 2)
                                                        player->m_unk_08C =
                                                            0xFFFFFFFF;
                                                    Sink(player);
                                                }
                                            }

                                            m_state.m_speed.z = 0.02f;
                                            m_47BC = 0.0f;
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
            delete[] unusedScratch;
            delete[] triNormals;
            delete[] triPlaneD;
            delete[] scratchVec;
            delete[] scratchScalar;
        }
    }

    if (m_state.m_1B0 > 1.0f)
        m_state.m_1B0 = 1.0f;
    if (m_state.m_1B0 < -1.0f)
        m_state.m_1B0 = -1.0f;
}
