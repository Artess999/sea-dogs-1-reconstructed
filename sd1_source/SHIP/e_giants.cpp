#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define CVECTOR_CONST_REF_DOT
#include "SHIP.h"

static const char g_traceShipMove[] = "SHIP::Move(float ftime)";
static const char g_traceShipRequestRoute[] = "SHIP::request_route";
static const char g_traceShipShipMove[] = "SHIP::ship-ship_move";

void SHIP::Move(float ftime)
{
    try
    {
        m_state.m_timeAccum += ftime;
        m_waypointElapsed += ftime;

        if (m_owner && !m_owner->m_ship.m_hullCur)
        {
            m_owner->m_state &= ~2u;
            if (m_state.m_sinkAngVel.x == 0.0f)
            {
                srand(GetTickCount());
                m_state.m_sinkAngVel.x = ((rand() & 1) ? 0.003f : -0.003f) / m_boundsB.x;
                m_state.m_sinkAngVel.z = ((rand() & 1) ? 0.03f : -0.03f) / m_boundsB.z;
            }

            m_state.m_pos.y -= (m_state.m_pos.y < 1.0f ? (2.0f - m_state.m_pos.y) * ftime : ftime) * 0.01f;

            m_state.m_ang += m_state.m_sinkAngVel * ftime;

            if (m_sinkSoundHandle != -1 && m_state.m_pos.y < -0.3f)
            {
                m_soundService->ControlSound((dword)m_sinkSoundHandle, (void *)1);
                m_sinkSoundHandle = -1;
            }
            if (m_state.m_pos.y < -2.0f)
                m_owner->m_state &= ~1u;

            CVECTOR speedStep = m_state.m_speed * ftime;
            m_state.m_pos.x += speedStep.x * m_matrix.m00 + speedStep.y * m_matrix.m10 + speedStep.z * m_matrix.m20;
            m_state.m_pos.z += speedStep.x * m_matrix.m02 + speedStep.y * m_matrix.m12 + speedStep.z * m_matrix.m22;

            m_state.m_speed *= (float)pow(0.5, (double)ftime);
        }
        else
        {
            CVECTOR wind(0.0f, 0.0f, 0.7f);

            COORDINATOR *coord = (COORDINATOR *)m_api->GetEntity(m_api->FindEntityByName("coordinator", 0));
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

                CVECTOR backPoint = CVECTOR(m_matrix.m30, 0.0f, m_matrix.m32)
                                    - CVECTOR(m_matrix.m20, m_matrix.m21, m_matrix.m22) * m_boundsB.z;

                dword targetIds[3];
                targetIds[0] = m_api->FindEntityByName("island", 0);
                targetIds[1] = m_api->FindEntityByName("fort", 0);
                targetIds[2] = -1;

                float scanRange = (m_state.m_speed.z + m_boundsB.z) * 10.0f;
                float headingCos = (float)cos((double)m_value[4]);
                float headingSin = (float)sin((double)m_value[4]);

                m_wakeLeftScore = 0.0f;
                m_wakeRightScore = 0.0f;
                for (int sampleIndex = 0; sampleIndex < SHIP_WAVE_SAMPLE_COUNT; ++sampleIndex)
                {
                    float angle;
                    if (sampleIndex < SHIP_WAVE_SAMPLE_COUNT / 2)
                        angle = m_value[4] - ((float)sampleIndex + 1.0f) * 0.06f;
                    else
                        angle = ((float)(sampleIndex - SHIP_WAVE_SAMPLE_COUNT / 2) + 1.0f) * 0.06f + m_value[4];

                    float cosA = (float)cos((double)angle);
                    float sinA = (float)sin((double)angle);

                    CVECTOR endPoint = backPoint + CVECTOR(sinA * scanRange, 0.0f, cosA * scanRange);

                    CVECTOR rayHit;
                    dword rayFlag;
                    dword rayParam;
                    CVECTOR rayNormal;
                    float frac = m_renderService->TraceModel((dword)&backPoint, (dword)&endPoint, (dword)&rayHit,
                                                             (dword)&rayFlag, (dword)&rayParam, (dword)&rayNormal, 1,
                                                             (dword)targetIds);
                    if (frac > 1.0f)
                        frac = 1.0f;
                    m_waveSamples[sampleIndex] = frac;
                    float span = 1.0f - frac;
                    if (sampleIndex < SHIP_WAVE_SAMPLE_COUNT / 2)
                        m_wakeLeftScore += span * (float)sampleIndex * 0.1f;
                    else
                        m_wakeRightScore += span * (float)(SHIP_WAVE_SAMPLE_COUNT - 1 - sampleIndex) * 0.1f;
                }
                m_wakeLeftScore *= 0.22222222f;
                m_wakeRightScore *= 0.22222222f;
                m_forwardRayScore = 0.0f;

                for (int lateralOffset = -2; lateralOffset < 3; ++lateralOffset)
                {
                    CVECTOR startPoint;
                    startPoint.x = (float)lateralOffset * m_matrix.m00 * m_boundsB.x + m_state.m_pos.x
                                   - m_boundsB.z * m_matrix.m20;
                    startPoint.y = 0.1f;
                    startPoint.z = (float)lateralOffset * m_matrix.m02 * m_boundsB.x + m_state.m_pos.z
                                   - m_boundsB.z * m_matrix.m22;

                    CVECTOR endPoint = startPoint + CVECTOR(scanRange * m_matrix.m20, 0.0f, scanRange * m_matrix.m22);

                    CVECTOR rayHit;
                    dword rayFlag;
                    dword rayParam;
                    CVECTOR rayNormal;
                    float frac = m_renderService->TraceModel((dword)&startPoint, (dword)&endPoint, (dword)&rayHit,
                                                             (dword)&rayFlag, (dword)&rayParam, (dword)&rayNormal, 1,
                                                             (dword)targetIds);
                    if (frac > 1.0f)
                        frac = 1.0f;
                    m_forwardRayScore += frac * 0.2f;
                }

                m_flags |= 8u;
                m_state.m_steer = 0.0f;
                if ((m_state.m_flags & 8u) == 0)
                    m_state.m_sailState = 1.0f;

                SHIP *enemy = (SHIP *)m_api->GetEntity(m_state.m_enemyId);
                CVECTOR enemyTarget;
                if (enemy && (m_state.m_flags & 0x10u) == 0)
                {
                    int weaponIndex = m_owner->m_ship.m_weaponIndex;
                    char ammoType = m_owner->m_ship.m_ammoName[0];
                    int classOffset = 0;
                    switch (ammoType)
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
                    float avoidRange = g_avoidRangeTable[weaponIndex][classOffset];

                    if (enemy->m_serviceId == m_serviceId)
                    {
                        CVECTOR toEnemy = enemy->m_state.m_pos - m_state.m_pos;
                        float enemyDist = (float)sqrt(toEnemy.LengthSq());
                        CVECTOR dir =
                            CVECTOR().Set(toEnemy.x / enemyDist, toEnemy.y / enemyDist, toEnemy.z / enemyDist);
                        enemyTarget = enemy->m_state.m_pos;

                        if (m_state.m_flags & 8u)
                        {
                            float dist = (float)sqrt(~(enemy->m_state.m_pos - m_state.m_pos));
                            if (dist - enemy->m_radius - m_radius > 2.0f)
                            {
                                m_avoidingEnemy = 1;
                                m_state.m_sailState = 1.0f;
                            }

                            dist = (float)sqrt(~(enemy->m_state.m_pos - m_state.m_pos));
                            if (dist - enemy->m_radius - m_radius < 1.0f)
                            {
                                m_avoidingEnemy = 0;
                                m_state.m_sailState = 0.0f;
                            }
                        }
                        else if (m_state.m_flags & 0x20u)
                        {
                            float dist = (float)sqrt(~(enemy->m_state.m_pos - m_state.m_pos));
                            if (dist - enemy->m_radius - m_radius > 4.0f)
                                m_avoidingEnemy = 1;

                            dist = (float)sqrt(~(enemy->m_state.m_pos - m_state.m_pos));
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
                                CVECTOR ownAxis = CVECTOR(m_matrix.m00, m_matrix.m01, m_matrix.m02);
                                m_state.m_steer = dir | ownAxis;
                            }
                            else
                            {
                                float range = (enemy->m_boundsB.x + m_boundsB.x) * 1.7f;
                                float sepDist = (float)sqrt(~(m_state.m_pos - enemy->m_state.m_pos));
                                float scale = (sepDist - 1.0f) * 0.7f + 1.0f;
                                if (scale > 1.0f)
                                    range *= scale;

                                CVECTOR ownAxis = CVECTOR(m_matrix.m00, m_matrix.m01, m_matrix.m02);
                                CVECTOR enemyFwd =
                                    CVECTOR(enemy->m_matrix.m20, enemy->m_matrix.m21, enemy->m_matrix.m22);

                                CVECTOR pointA = enemy->m_state.m_pos + ownAxis * range;
                                CVECTOR pointADelta = pointA - m_state.m_pos;
                                float pointALength = (float)sqrt(pointADelta.LengthSq());
                                CVECTOR pointADir =
                                    CVECTOR().Set(pointADelta.x / pointALength, pointADelta.y / pointALength,
                                                  pointADelta.z / pointALength);
                                float dotA = pointADir | enemyFwd;
                                float absDotA = (float)fabs((double)dotA);
                                CVECTOR point1 = enemy->m_state.m_pos + ownAxis * range + enemyFwd * absDotA;

                                CVECTOR pointD = enemy->m_state.m_pos - ownAxis * range;
                                CVECTOR pointDDelta = pointD - m_state.m_pos;
                                float pointDLength = (float)sqrt(pointDDelta.LengthSq());
                                CVECTOR pointDDir =
                                    CVECTOR().Set(pointDDelta.x / pointDLength, pointDDelta.y / pointDLength,
                                                  pointDDelta.z / pointDLength);
                                float dotD = pointDDir | enemyFwd;
                                float absDotD = (float)fabs((double)dotD);
                                CVECTOR point2 = enemy->m_state.m_pos - ownAxis * range + enemyFwd * absDotD;

                                float p1Sq = ~(m_state.m_pos - point1);
                                float p2Sq = ~(m_state.m_pos - point2);

                                if (p2Sq < p1Sq)
                                {
                                    CVECTOR steerDelta = point1 - m_state.m_pos;
                                    float sLen = (float)sqrt(steerDelta.LengthSq());
                                    CVECTOR steerDir =
                                        CVECTOR().Set(steerDelta.x / sLen, steerDelta.y / sLen, steerDelta.z / sLen);
                                    m_state.m_steer = steerDir | ownAxis;
                                    m_state.m_sailState = (float)fabs(
                                        (double)(steerDir | CVECTOR(m_matrix.m20, m_matrix.m21, m_matrix.m22)));
                                }
                                else
                                {
                                    CVECTOR steerDelta = point2 - m_state.m_pos;
                                    float sLen = (float)sqrt(steerDelta.LengthSq());
                                    CVECTOR steerDir =
                                        CVECTOR().Set(steerDelta.x / sLen, steerDelta.y / sLen, steerDelta.z / sLen);
                                    m_state.m_steer = steerDir | ownAxis;
                                    m_state.m_sailState = (float)fabs(
                                        (double)(steerDir | CVECTOR(m_matrix.m20, m_matrix.m21, m_matrix.m22)));
                                }
                            }
                        }
                        else
                        {
                            float dist = (float)sqrt(~(enemy->m_state.m_pos - m_state.m_pos));
                            if (dist - enemy->m_radius - m_radius > avoidRange)
                                m_avoidingEnemy = 1;

                            dist = (float)sqrt(~(enemy->m_state.m_pos - m_state.m_pos));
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
                                CVECTOR ownAxis = CVECTOR(m_matrix.m00, m_matrix.m01, m_matrix.m02);
                                m_state.m_steer = ownAxis | dir;
                            }
                            else
                            {
                                CVECTOR ownFwd = CVECTOR(m_matrix.m20, m_matrix.m21, m_matrix.m22);
                                m_state.m_steer = ownFwd | dir;
                                CVECTOR ownAxis = CVECTOR(m_matrix.m00, m_matrix.m01, m_matrix.m02);
                                float lateral = ownAxis | dir;
                                if (lateral > 0.0)
                                    m_state.m_steer = -m_state.m_steer;

                                float closeDist = (float)sqrt(~(enemy->m_state.m_pos - m_state.m_pos));
                                if (closeDist < m_radius + 1.0f)
                                {
                                    CVECTOR ownAxis2 = CVECTOR(m_matrix.m00, m_matrix.m01, m_matrix.m02);
                                    m_state.m_steer = -(ownAxis2 | dir);
                                }
                            }
                        }
                    }
                    else
                    {
                        enemyTarget = CVECTOR(enemy->m_matrix.m30, enemy->m_matrix.m31, enemy->m_matrix.m32);

                        CVECTOR enemyDelta = enemyTarget - m_state.m_pos;
                        float enemyLen = (float)sqrt(enemyDelta.LengthSq());
                        CVECTOR dir =
                            CVECTOR().Set(enemyDelta.x / enemyLen, enemyDelta.y / enemyLen, enemyDelta.z / enemyLen);

                        float enemyWorldDist = (float)sqrt(~(enemyTarget - m_state.m_pos));
                        if (enemyWorldDist > avoidRange)
                            m_avoidingEnemy = 1;
                        if (enemyWorldDist < avoidRange * 0.5f)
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
                            CVECTOR ownAxis = CVECTOR(m_matrix.m00, m_matrix.m01, m_matrix.m02);
                            m_state.m_steer = dir | ownAxis;
                            m_avoidingEnemy = 0;
                        }
                        else
                        {
                            CVECTOR ownFwd = CVECTOR(m_matrix.m20, m_matrix.m21, m_matrix.m22);
                            m_state.m_steer = dir | ownFwd;
                            CVECTOR ownAxis = CVECTOR(m_matrix.m00, m_matrix.m01, m_matrix.m02);
                            float lateral = dir | ownAxis;
                            if (lateral > 0.0)
                                m_state.m_steer = -m_state.m_steer;

                            float closeDist = (float)sqrt(~(enemyTarget - m_state.m_pos));
                            if (closeDist < 3.0f)
                            {
                                CVECTOR ownAxis2 = CVECTOR(m_matrix.m00, m_matrix.m01, m_matrix.m02);
                                m_state.m_steer = -(dir | ownAxis2);
                                m_avoidingEnemy = 0;
                            }
                        }
                    }
                }

                try
                {
                    if (m_waypointCount > 0)
                    {
                        PointMove();
                    }
                    else
                    {
                        if ((m_state.m_flags & 2u) || (((m_state.m_flags & 0x2Cu) != 0) && m_avoidingEnemy == 1))
                        {
                            if (m_requestNavigator == 1)
                            {
                                dword navigatorId = m_api->FindEntityByName("navigator", 0);
                                srand(GetTickCount());

                                CVECTOR navTarget;
                                if (m_state.m_flags & 2u)
                                    navTarget = m_state.m_navTarget;
                                else
                                    navTarget = enemyTarget;
                                navTarget.y = 0.0f;

                                m_api->Send_Message(MSG_NAVIGATOR_ADD_WAYPOINT, navigatorId, m_id, "lss", m_id,
                                                    sizeof(navTarget), &navTarget, sizeof(m_state.m_pos),
                                                    &m_state.m_pos);
                                m_requestNavigator = 0;
                            }
                        }

                        if (((m_state.m_flags & 0x2Cu) != 0) && m_avoidingEnemy == 1)
                        {
                            float targetDist = (float)sqrt(~(enemyTarget - m_state.m_pos));
                            if (targetDist < 3.0f)
                            {
                                if (m_api->GetEntity(m_state.m_enemyId))
                                {
                                    SHIP *enemyShip = (SHIP *)m_api->GetEntity(m_state.m_enemyId);
                                    CVECTOR steerDir = !(enemyShip->m_state.m_pos - m_state.m_pos);
                                    CVECTOR ownFwd = CVECTOR(m_matrix.m20, m_matrix.m21, m_matrix.m22);
                                    CVECTOR ownAxis = CVECTOR(m_matrix.m00, m_matrix.m01, m_matrix.m02);
                                    float dotFwd = steerDir | ownFwd;
                                    float dotAxis = steerDir | ownAxis;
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
                    g_log->AppendTrace((void *)g_traceShipRequestRoute);
                    throw 0;
                }
                catch (...)
                {
                    g_log->AppendTrace((void *)g_traceShipRequestRoute);
                    throw;
                }

                try
                {
                    SHIP *other = (SHIP *)m_api->GetEntity(m_api->FindEntityByServiceId(m_serviceId));
                    CVECTOR ownFwd = CVECTOR(m_matrix.m20, m_matrix.m21, m_matrix.m22);
                    while (other)
                    {
                        dword otherId = other->m_id;
                        if (otherId != m_id && (((m_state.m_flags & 0x28u) == 0) || otherId != m_state.m_enemyId))
                        {
                            CVECTOR otherFwd = CVECTOR(other->m_matrix.m20, other->m_matrix.m21, other->m_matrix.m22);
                            float otherStep = other->m_state.m_speed.z + other->m_state.m_speed.z;
                            CVECTOR otherFuture = other->m_state.m_pos + otherFwd * otherStep;

                            float distFuture = (float)sqrt(~(otherFuture - m_state.m_pos));
                            float gap = distFuture - m_radius - other->m_radius;

                            if (gap > 1.0f)
                            {
                                if (((otherFuture - m_state.m_pos) | ownFwd) >= 0.0f)
                                {
                                    CVECTOR ownAxis = CVECTOR(m_matrix.m00, m_matrix.m01, m_matrix.m02);
                                    CVECTOR toOtherNormal = !(otherFuture - m_state.m_pos);
                                    float row0Dot = toOtherNormal | ownAxis;

                                    CVECTOR headingDirection = !(otherFuture - m_state.m_pos);
                                    float row2Dot = headingDirection | ownFwd;

                                    if (row0Dot < 0.0f)
                                        m_state.m_steer += row2Dot / gap;
                                    else
                                        m_state.m_steer -= row2Dot / gap;
                                }
                            }

                            CVECTOR interceptNormal = !(otherFuture - m_state.m_pos);
                            float otherStateDist = (float)sqrt(~(other->m_state.m_pos - m_state.m_pos));
                            float steerFwdDot = interceptNormal | ownFwd;
                            float steerAxisDot = interceptNormal | CVECTOR(m_matrix.m00, m_matrix.m01, m_matrix.m02);

                            if (steerFwdDot >= 0.0f)
                            {
                                if (steerAxisDot > 0.0f)
                                    m_state.m_steer -= 1.0f / otherStateDist;
                                else
                                    m_state.m_steer += 1.0f / otherStateDist;
                            }
                            else
                            {
                                if (steerAxisDot > 0.0f)
                                    m_state.m_steer -= (steerFwdDot + 1.0f) / otherStateDist;
                                else
                                    m_state.m_steer += (steerFwdDot + 1.0f) / otherStateDist;
                            }

                            float followRadius = other->m_state.m_speed.z * 30.0f + other->m_radius;
                            CVECTOR otherLead = other->m_state.m_pos + otherFwd * followRadius;
                            CVECTOR otherRear = other->m_state.m_pos - (otherFwd + otherFwd) * other->m_radius;

                            if (steerFwdDot > 0.0f)
                            {
                                if (((ownFwd ^ (otherLead - m_state.m_pos)) | (ownFwd ^ (otherRear - m_state.m_pos)))
                                    < 0.0f)
                                {
                                    float ownFollowRadius = m_state.m_speed.z * 30.0f + m_radius;
                                    CVECTOR ownLead = m_state.m_pos + ownFwd * ownFollowRadius;
                                    CVECTOR ownRear = m_state.m_pos - (ownFwd + ownFwd) * m_radius;

                                    if (((otherFwd ^ (ownRear - other->m_state.m_pos))
                                         | (otherFwd ^ (ownLead - other->m_state.m_pos)))
                                        < 0.0f)
                                    {
                                        m_state.m_sailState = gap * m_state.m_sailState * 0.5f;
                                        if (m_state.m_sailState <= 0.0f)
                                            m_state.m_sailState -= 0.2f;
                                        else
                                            m_state.m_sailState += 0.2f;
                                    }
                                }
                            }
                        }

                        other = (SHIP *)m_api->GetEntity(m_api->SelectNextEntity());
                    }
                }
                catch (int exceptionCode)
                {
                    g_log->AppendTrace((void *)exceptionCode);
                    g_log->AppendTrace((void *)g_traceShipShipMove);
                    throw 0;
                }
                catch (...)
                {
                    g_log->AppendTrace((void *)g_traceShipShipMove);
                    throw;
                }

                SHIP *entity = (SHIP *)m_api->GetEntity(m_state.m_entityId);
                if (entity)
                {
                    float dist = (float)sqrt(~(m_state.m_pos - entity->m_state.m_pos));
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
                        m_state.m_sailLevel = SHIP_SAIL_LEVEL_HALF;
                    else
                        m_state.m_sailLevel = SHIP_SAIL_LEVEL_FULL;
                }
                else
                {
                    m_state.m_sailLevel = SHIP_SAIL_LEVEL_FURLED;
                }

                for (int entryIndex = 0; entryIndex < m_entryCount; ++entryIndex)
                {
                    SHIP_ENTRY *entry = &m_entries[entryIndex];
                    if (entry->m_type == SHIP_DEF_TYPE_SAIL)
                    {
                        bool active;
                        int subtype = entry->m_subtype;
                        switch (m_state.m_sailLevel)
                        {
                            case SHIP_SAIL_LEVEL_FURLED:
                                active = true;
                                break;
                            case SHIP_SAIL_LEVEL_HALF:
                                active = (subtype == SHIP_SAIL_SUBTYPE_LOWER_SAIL
                                          || subtype == SHIP_SAIL_SUBTYPE_LOWER_SAIL_ALT);
                                break;
                            default:
                                active = false;
                                break;
                        }

                        m_api->Send_Message(MSG_ENGINE_EVENT, entry->m_entityId, 0, g_strFormatLong,
                                            SAIL_EVENT_TRANSITION_BACKWARD - (active ? 1 : 0));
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
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceShipMove);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceShipMove);
        throw;
    }
}
