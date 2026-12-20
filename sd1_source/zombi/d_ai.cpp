#include <windows.h>
#include "vec3.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "ZOMBI.h"

dword ZOMBI::f2(dword delta)
{
    return 1;
}

// ---------------------------------------------------------------------------
// Direction / collision helpers.
// ---------------------------------------------------------------------------

int ZOMBI::CheckPathPoint()
{
    int turnLeft = 0;
    int turnRight = 0;
    int atPathPoint = 0;
    if (CalcDistance(m_filtered[m_pathPointIndex].x, m_filtered[m_pathPointIndex].z, m_model->x, m_model->z) < 2.0f)
    {
        atPathPoint = 1;
    }
    else
    {
        dword ringAction = m_actionRing[(signed char)m_actionRingIndex];
        if (ringAction > 1 && ringAction < 5)
        {
            float targetX = m_filtered[m_pathPointIndex].x;
            float modelX = m_model->x;
            float dx = targetX - modelX;
            float modelZ = m_model->z;
            float targetZ = m_filtered[m_pathPointIndex].z;
            float dz = targetZ - modelZ;
            float forwardDistance = dx * sin(m_model->angle) + dz * cos(m_model->angle);
            float lateralDistance = dx * cos(m_model->angle) - dz * sin(m_model->angle);
            float lateralRatio = lateralDistance / CalcDistance(modelX, modelZ, targetX, targetZ);
            if (forwardDistance < 0.0f && fabs(lateralRatio) < 0.06283185482025147)
            {
                turnRight = 1;
                if (lateralRatio < -0.062831856f)
                    turnLeft = 1;
            }
            else if (fabs(lateralRatio) >= 0.06283185482025147)
            {
                if (lateralRatio > 0.062831856f)
                    turnRight = 1;
                if (lateralRatio < -0.062831856f)
                    turnLeft = 1;
            }
        }
    }
    return atPathPoint + 2 * (turnRight + 2 * turnLeft);
}

int ZOMBI::ScanZombies()
{
    int blockedAhead = 0;
    int turnLeft = 0;
    int turnRight = 0;
    int nearby = 0;
    float dx, dz, forwardDistance;
    for (int zombieId = (int)m_api->FindEntityByName("zombi", 0); zombieId >= 0;
         zombieId = (int)m_api->SelectNextEntity())
    {
        if (zombieId != (int)m_id)
        {
            ZOMBI_ENTITY_OBJ *zombie = (ZOMBI_ENTITY_OBJ *)m_api->GetEntity(zombieId);
            if (CalcDistance(m_value[0], m_value[2], zombie->x, zombie->z) < 1.05f)
                nearby = 1;
            if (CalcDistance(m_value[0], m_value[2], zombie->x, zombie->z) < 0.7f)
            {
                dx = zombie->x - m_value[0];
                dz = zombie->z - m_value[2];
                forwardDistance = dx * sin(m_value[4]) + dz * cos(m_value[4]);
                if (forwardDistance > 0.0f)
                {
                    if (fabs(dx * cos(m_value[4]) - dz * sin(m_value[4])) >= 0.25)
                    {
                        if (dx * cos(m_value[4]) - dz * sin(m_value[4]) < 0.0f)
                            turnRight = 1;
                        if (dx * cos(m_value[4]) - dz * sin(m_value[4]) > 0.0f)
                            turnLeft = 1;
                    }
                    else
                    {
                        blockedAhead = 1;
                        m_nearbyEntityId = zombieId;
                    }
                }
            }
        }
    }
    return blockedAhead + 2 * (turnRight + 2 * (turnLeft + 2 * nearby));
}

int ZOMBI::ScanMen()
{
    int blockedAhead = 0;
    int turnLeft = 0;
    int turnRight = 0;
    int nearby = 0;
    float dx, dz, forwardDistance;
    for (int manId = (int)m_api->FindEntityByName("man", 0); manId >= 0; manId = (int)m_api->SelectNextEntity())
    {
        if (manId != (int)m_id)
        {
            ZOMBI_ENTITY_OBJ *man = (ZOMBI_ENTITY_OBJ *)m_api->GetEntity(manId);
            if (CalcDistance(m_value[0], m_value[2], man->x, man->z) < 1.5f)
                nearby = 1;
            if (CalcDistance(m_value[0], m_value[2], man->x, man->z) < 0.7f)
            {
                dx = man->x - m_value[0];
                dz = man->z - m_value[2];
                forwardDistance = dx * sin(m_value[4]) + dz * cos(m_value[4]);
                if (forwardDistance > 0.0f)
                {
                    if (fabs(dx * cos(m_value[4]) - dz * sin(m_value[4])) >= 0.25)
                    {
                        if (dx * cos(m_value[4]) - dz * sin(m_value[4]) < 0.0f)
                            turnRight = 1;
                        if (dx * cos(m_value[4]) - dz * sin(m_value[4]) > 0.0f)
                            turnLeft = 1;
                    }
                    else
                    {
                        blockedAhead = 1;
                        m_nearbyEntityId = manId;
                    }
                }
            }
        }
    }
    return blockedAhead + 2 * (turnRight + 2 * (turnLeft + 2 * nearby));
}

BOOL ZOMBI::IsFacing(int id)
{
    if (id <= 0)
        return 1;

    ZOMBI_ENTITY_OBJ *target = (ZOMBI_ENTITY_OBJ *)m_api->GetEntity((dword)id);
    float targetTurns = target->angle * 0.15915494f;
    float selfTurns = m_value[4] * 0.15915494f;
    return (BOOL)(fabs((targetTurns - (int)targetTurns) - (selfTurns - (int)selfTurns)) < 0.4f);
}

int ZOMBI::AvoidCollisions()
{
    dword targetPair[2];
    float centerPos[3];
    float forwardProbe[3];
    float backProbe[3];
    float rightProbe[3];
    float frontRightProbe[3];
    float leftProbe[3];
    float frontLeftProbe[3];

    float rightHit;
    float frontLeftHit;
    float frontRightHit;
    float xComponent;
    float leftZDirection;
    float xVector;
    float rightZDirection;
    float leftHit;
    float centerHit;
    float frontProbeX;
    int steeringLeft = 0;
    int rightSideBlocked = 0;
    int steeringRight = 0;
    int frontBlocked = 0;
    int leftSideBlocked = 0;
    int blockedSideCount;
    float steerRightAngle;
    float steerRightZ;
    float steerRightLength;
    float steerLeftAngle;
    float steerLeftZ;
    float steerLeftLength;
    float rightAngle;
    float rightDistance;
    float frontRightAngle;
    float frontRightDistance;
    float rightZVector;
    float leftAngle;
    float leftDistance;
    float frontLeftAngle;
    float frontLeftDistance;
    float leftZVector;

    targetPair[1] = (dword)-1;
    targetPair[0] = m_collisionTargetId;
    centerPos[0] = m_model->x;
    centerPos[1] = 0.3f;
    centerPos[2] = m_model->z;

    m_moveDirX = 0.0f;
    m_moveDirZ = 0.0f;

    forwardProbe[0] = sin(m_model->angle) * 0.32499999925494194 + centerPos[0];
    forwardProbe[1] = 0.3f;
    forwardProbe[2] = cos(m_model->angle) * 0.32499999925494194 + centerPos[2];

    backProbe[0] = centerPos[0] - sin(m_model->angle) * 0.2749999985098839;
    backProbe[1] = 0.3f;
    backProbe[2] = centerPos[2] - cos(m_model->angle) * 0.2749999985098839;

    rightProbe[0] = sin(m_model->angle + 1.5707964f) * 0.375 + centerPos[0];
    rightProbe[1] = 0.3f;
    rightProbe[2] = cos(m_model->angle + 1.5707964f) * 0.375 + centerPos[2];

    frontRightProbe[0] = sin(m_model->angle + 0.78539819f) * 0.39499999955296516 + centerPos[0];
    frontRightProbe[1] = 0.3f;
    frontRightProbe[2] = cos(m_model->angle + 0.78539819f) * 0.39499999955296516 + centerPos[2];

    leftProbe[0] = sin(m_model->angle - 1.5707964f) * 0.375 + centerPos[0];
    leftProbe[1] = 0.3f;
    leftProbe[2] = cos(m_model->angle - 1.5707964f) * 0.375 + centerPos[2];

    frontLeftProbe[0] = sin(m_model->angle - 0.78539819f) * 0.39499999955296516 + centerPos[0];
    frontLeftProbe[1] = 0.3f;
    frontLeftProbe[2] = cos(m_model->angle - 0.78539819f) * 0.39499999955296516 + centerPos[2];

    rightHit =
        m_meshService->TraceModel((dword)centerPos, (dword)rightProbe, (dword)&m_hitScratch, (dword)&m_hitScratch,
                                  (dword)&m_hitScratch, (dword)&m_hitOut.x, 1, (dword)targetPair);
    frontRightHit =
        m_meshService->TraceModel((dword)centerPos, (dword)frontRightProbe, (dword)&m_hitScratch, (dword)&m_hitScratch,
                                  (dword)&m_hitScratch, (dword)&m_hitOut.x, 1, (dword)targetPair);
    centerHit =
        m_meshService->TraceModel((dword)backProbe, (dword)forwardProbe, (dword)&m_hitScratch, (dword)&m_hitScratch,
                                  (dword)&m_hitScratch, (dword)&m_hitOut.x, 1, (dword)targetPair);
    leftHit = m_meshService->TraceModel((dword)centerPos, (dword)leftProbe, (dword)&m_hitScratch, (dword)&m_hitScratch,
                                        (dword)&m_hitScratch, (dword)&m_hitOut.x, 1, (dword)targetPair);
    frontLeftHit =
        m_meshService->TraceModel((dword)centerPos, (dword)frontLeftProbe, (dword)&m_hitScratch, (dword)&m_hitScratch,
                                  (dword)&m_hitScratch, (dword)&m_hitOut.x, 1, (dword)targetPair);

    if (centerHit <= 1.0f)
    {
        if (centerHit < 0.5f && m_moveSpeed < 0.0f)
            m_moveSpeed = 0.0f;
        if (centerHit > 0.5f && m_moveSpeed >= 0.0f)
        {
            m_moveSpeed = 0.0f;
            frontBlocked = 1;
        }
    }

    if (frontRightHit <= 1.0f && frontLeftHit <= 1.0f)
    {
        steeringLeft = 1;
        m_moveSpeed = 0.0f;
        frontBlocked = 1;
        steeringRight = 1;
    }

    blockedSideCount =
        (int)(rightHit <= 1.0f) + (int)(frontRightHit <= 1.0f) + (int)(leftHit <= 1.0f) + (int)(frontLeftHit <= 1.0f);
    if (blockedSideCount > 2)
        m_moveSpeed = 0.0f;

    if (blockedSideCount == 1)
    {
        if (frontLeftHit <= 1.0f)
        {
            steerRightAngle = m_model->angle + 0.78539819f;
            xVector = sin(steerRightAngle) * 0.5;
            steerRightZ = cos(steerRightAngle) * 0.5;
            steerRightLength = sqrt(steerRightZ * steerRightZ + xVector * xVector);
            xComponent = xVector / steerRightLength;
            m_moveDirX = xComponent * 0.6f;
            m_moveDirZ = steerRightZ / steerRightLength * 0.6f;
            if (m_moveSpeed > 0.0f)
                m_model->angle += 0.062831856f;
            steeringRight = 1;
        }
        if (frontRightHit <= 1.0f)
        {
            steerLeftAngle = m_model->angle - 0.78539819f;
            xVector = sin(steerLeftAngle) * 0.5;
            steerLeftZ = cos(steerLeftAngle) * 0.5;
            steerLeftLength = sqrt(steerLeftZ * steerLeftZ + xVector * xVector);
            xComponent = xVector / steerLeftLength;
            m_moveDirX = xComponent * 0.6f;
            m_moveDirZ = steerLeftZ / steerLeftLength * 0.6f;
            if (m_moveSpeed > 0.0f)
                m_model->angle -= 0.062831856f;
            steeringLeft = 1;
        }
    }

    if (rightHit > 1.0f || frontRightHit > 1.0f)
    {
        rightSideBlocked = 0;
    }
    else
    {
        rightAngle = m_model->angle + 1.5707964f;
        rightDistance = rightHit * 0.375f;
        xComponent = sin(rightAngle) * rightDistance + centerPos[0];
        frontRightAngle = m_model->angle + 0.78539819f;
        frontRightDistance = frontRightHit * 0.395f;
        frontProbeX = sin(frontRightAngle) * frontRightDistance + centerPos[0];
        xVector = frontProbeX - xComponent;
        rightZVector =
            cos(frontRightAngle) * frontRightDistance + centerPos[2] - (cos(rightAngle) * rightDistance + centerPos[2]);
        float slideLength = sqrt(rightZVector * rightZVector + xVector * xVector);
        rightHit = slideLength;
        rightZDirection = rightZVector / slideLength;
        m_moveDirX = xVector / slideLength;
        m_moveDirZ = rightZDirection;
        if (m_moveSpeed > 0.0f)
            m_model->angle -= 0.062831856f;
        steeringLeft = 1;
        rightSideBlocked = 1;
    }

    if (leftHit > 1.0f || frontLeftHit > 1.0f)
    {
        if (steeringRight == 0 && !steeringLeft)
        {
            m_moveDirX = (float)sin(m_model->angle);
            m_moveDirZ = (float)cos(m_model->angle);
        }
    }
    else
    {
        leftAngle = m_model->angle - 1.5707964f;
        leftDistance = leftHit * 0.375f;
        xComponent = sin(leftAngle) * leftDistance + centerPos[0];
        frontLeftAngle = m_model->angle - 0.78539819f;
        frontLeftDistance = frontLeftHit * 0.395f;
        frontProbeX = sin(frontLeftAngle) * frontLeftDistance + centerPos[0];
        xComponent = frontProbeX - xComponent;
        leftZVector =
            cos(frontLeftAngle) * frontLeftDistance + centerPos[2] - (cos(leftAngle) * leftDistance + centerPos[2]);
        float slideLength = sqrt(leftZVector * leftZVector + xComponent * xComponent);
        leftZDirection = leftZVector / slideLength;
        m_moveDirX = xComponent / slideLength;
        m_moveDirZ = leftZDirection;
        if (m_moveSpeed > 0.0f)
            m_model->angle += 0.062831856f;
        leftSideBlocked = 1;
    }

    return frontBlocked + 2 * (leftSideBlocked + 2 * rightSideBlocked);
}

int ZOMBI::SelectPathPoint()
{
    dword targetPair[2];
    targetPair[0] = m_collisionTargetId;
    m_filteredCount = 0;
    targetPair[1] = (dword)-1;

    float startPoint[3];
    startPoint[0] = m_value[0];
    startPoint[1] = 0.3f;
    startPoint[2] = m_value[2];
    for (int pointIndex = 0; pointIndex < (int)m_pointCount; ++pointIndex)
    {
        VEC3 *point = &m_points[pointIndex];
        if (m_meshService->TraceModel((dword)startPoint, (dword)&point->x, (dword)&m_hitScratch, (dword)&m_hitScratch,
                                      (dword)&m_hitScratch, (dword)&m_hitOut.x, 1, (dword)targetPair)
            > 1.0f)
        {
            m_filtered[m_filteredCount] = m_points[pointIndex];
            ++m_filteredCount;
        }
    }

    if (m_filteredCount == 0)
    {
        m_filteredCount = (int)m_pointCount;
        for (int pointIndex = 0; pointIndex < (int)m_pointCount; ++pointIndex)
            m_filtered[pointIndex] = m_points[pointIndex];
    }

    srand((dword)(GetTickCount() + 1) * m_id);
    int result = rand() % m_filteredCount;
    m_pathPointIndex = (dword)result;
    return result;
}

void ZOMBI::UpdateAI(dword delta)
{
    int manFlags, zombieFlags, collisionFlags, steerFlags, pathFlags;
    float speechPosition[3];

    if (m_stepTrigger)
    {
        m_needPathPoint = 1;
        m_stepTrigger = 0;
        m_model->angle += 0.052359879f;
    }

    if (m_needPathPoint)
    {
        dword randomValue = (dword)rand();
        dword tickCount = GetTickCount();
        srand(randomValue * tickCount % m_id);
        int selectedPoint = SelectPathPoint();
        m_pathPointIndex = (dword)selectedPoint;
        if (selectedPoint == m_lastPathPointIndex)
        {
            int pointCount = m_filteredCount;
            m_pathPointIndex = (m_lastPathPointIndex + rand() % pointCount) % pointCount;
        }
        int newPointIndex = (int)m_pathPointIndex;
        m_needPathPoint = 0;
        m_lastPathPointIndex = newPointIndex;
    }

    pathFlags = CheckPathPoint();
    zombieFlags = ScanZombies();
    manFlags = ScanMen();
    collisionFlags = AvoidCollisions();
    steerFlags = zombieFlags | manFlags | collisionFlags;
    m_canMove = 1;
    m_remainingActions = 0;
    if (steerFlags == 0)
    {
        steerFlags = pathFlags;
    }
    else
    {
        pathFlags = 0;
    }
    if (collisionFlags)
        m_needPathPoint = 1;

    if ((steerFlags & 1) > 0)
    {
        if (pathFlags == 0)
        {
            m_canMove = 0;
            m_moveSpeed = 0.0f;
        }
        if (collisionFlags)
        {
            m_remainingActions = 1;
            m_canMove = 0;
            m_model->angle += 0.057119869f;
        }
        if ((pathFlags & 1) > 0 && !m_remainingActions)
        {
            m_remainingActions = 1;
            m_canMove = 0;
        }
        if ((zombieFlags & 1) > 0)
        {
            if (IsFacing((int)m_nearbyEntityId))
            {
                m_attackPending = 1;
                m_model->angle += 0.057119869f;
            }
            else
            {
                float speechX = m_value[0];
                speechPosition[0] = speechX;
                float speechY = m_value[0];
                speechPosition[1] = speechY;
                float speechZ = m_value[0];
                speechPosition[2] = speechZ;
                m_speechHandle = m_soundService->PlaySoundByName("nSpeech", (dword)speechPosition, 0);
                m_remainingActions = 1;
            }
        }
        if ((manFlags & 1) > 0)
        {
            if (m_talking == 0)
            {
                int avoidDirection = (int)m_avoidDirection;
                if ((steerFlags & 2) == 0)
                {
                    if (avoidDirection == 1 || avoidDirection < 0)
                    {
                        m_avoidDirection = 1;
                        m_model->angle = m_model->angle + (int)(((unsigned int)~steerFlags >> 1) & 1) * 0.057119869f;
                    }
                }
                else
                {
                    if (avoidDirection == 2 || avoidDirection < 0)
                    {
                        m_avoidDirection = 2;
                        m_model->angle = m_model->angle - (int)(((unsigned int)~steerFlags >> 2) & 1) * 0.057119869f;
                    }
                }
            }
            else
            {
                m_avoidDirection = (dword)-1;
            }
        }
    }
    else
    {
        if ((steerFlags & 2) > 0 && m_moveSpeed > 0.0f)
            m_model->angle += 0.0668424f;
        if ((steerFlags & 4) > 0 && m_moveSpeed > 0.0f)
            m_model->angle -= 0.0668424f;
    }

    m_model->x += m_moveDirX * m_moveSpeed;
    m_model->z += m_moveDirZ * m_moveSpeed;
}

void ZOMBI::SetRingActions(int action1, int action2, int action3, int action4)
{
    if (action1 >= 0)
        m_actionRing[((signed char)m_actionRingIndex + 1) % 15] = action1;
    if (action2 >= 0)
        m_actionRing[((signed char)m_actionRingIndex + 2) % 15] = action2;
    if (action3 >= 0)
        m_actionRing[((signed char)m_actionRingIndex + 3) % 15] = action3;
    if (action4 >= 0)
        m_actionRing[((signed char)m_actionRingIndex + 4) % 15] = action4;
}

void ZOMBI::AddTrajectoryPoint(float x, float z)
{
    m_points[m_pointCount].x = x;
    m_points[m_pointCount].z = z;
    m_points[m_pointCount].y = 0.3f;
    ++m_pointCount;
}

// ---------------------------------------------------------------------------
// Main per-frame update (slot 3) and keyboard/collision hook (slot 4).
// ---------------------------------------------------------------------------

dword ZOMBI::Execute(dword delta)
{
    if (!m_modelReady)
        return 1;

    float soundPos[3];
    soundPos[0] = m_value[0];
    soundPos[1] = m_value[1];
    soundPos[2] = m_value[2];

    dword stepPeriod = m_stepPeriodOffset + 35;
    dword stepTime = m_stepRemainder + delta;
    dword nextElapsed = m_elapsedTime + delta;
    m_accumulatedTime = stepTime;
    m_elapsedTime = nextElapsed;
    m_stepRemainder = stepTime % stepPeriod;

    int stepCount = 0;
    if (m_accumulatedTime / stepPeriod)
    {
        do
        {
            if (m_frame == 54.0f)
                unk_22D71 = 0;

            m_moveSpeed = 0.0f;

            if (m_frame >= 0.0f && m_frame < 10.0f)
                m_moveSpeed = m_actions[(int)m_actionRing[(signed char)m_actionRingIndex]].speed
                              * 0.00010000000474974513f * m_frame;
            if (m_frame > 30.0f && m_frame < 40.0f)
                m_moveSpeed = m_actions[(int)m_actionRing[(signed char)m_actionRingIndex]].speed
                              * 0.00010000000474974513f * (40.0f - m_frame);
            if (m_frame >= 10.0f && m_frame <= 30.0f)
                m_moveSpeed = m_actions[(int)m_actionRing[(signed char)m_actionRingIndex]].speed * 0.001f;
            if (m_frame >= 40.0f && m_frame <= 55.0f)
                m_moveSpeed = -m_actions[(int)m_actionRing[(signed char)m_actionRingIndex]].speed * 0.0005f;

            if (m_actionRing[(signed char)m_actionRingIndex] == 0)
                m_moveSpeed = 0.0f;
            if (m_actionRing[(signed char)m_actionRingIndex] == 10)
                m_moveSpeed = m_actions[10].speed * 0.0005f;
            if (m_actionRing[(signed char)m_actionRingIndex] == 11)
                m_moveSpeed = -m_actions[11].speed * 0.0005f;
            if (m_actionRing[(signed char)m_actionRingIndex] == 0)
                m_moveSpeed = 0.0f;

            m_moveSpeed *= 0.5f;
            if (m_scriptMode == 0)
            {
                m_canMove = 0;
                m_moveSpeed = 0.0f;
                m_actionState = 2;
            }
            else if (!m_talking)
            {
                UpdateAI(m_elapsedTime);
            }

            if (m_trackingEntity)
            {
                m_canMove = 0;
                int targetEntityId = (int)m_targetEntityId;
                if (targetEntityId >= 0)
                {
                    ZOMBI_ENTITY_OBJ *target = (ZOMBI_ENTITY_OBJ *)m_api->GetEntity((dword)targetEntityId);
                    float dx = target->x - m_model->x;
                    float dz = target->z - m_model->z;
                    double cosYaw = cos(m_model->angle);
                    double sinYaw = sin(m_model->angle);
                    float fwd = dx * sinYaw + dz * cosYaw;
                    float side = dx * cosYaw - dz * sinYaw;
                    if (fwd < 0.0f && fabs(side) < 0.06283185482025147)
                        m_model->angle += 0.052359879f;
                    if (fabs(side) < 0.06283185482025147)
                    {
                        int actionStateValue = (int)m_actionState;
                        m_trackingEntity = 0;
                        if (actionStateValue == 0)
                            m_attackPending = 1;
                    }
                    if (side > 0.062831856f)
                        m_model->angle += 0.052359879f;
                    if (side < -0.062831856f)
                        m_model->angle -= 0.052359879f;
                }
            }

            if (m_hasPointTarget)
            {
                m_canMove = 0;
                float dx = m_targetX - m_model->x;
                float dz = m_targetZ - m_model->z;
                double cosYaw = cos(m_model->angle);
                double sinYaw = sin(m_model->angle);
                float fwd = dx * sinYaw + dz * cosYaw;
                float side = dx * cosYaw - dz * sinYaw;
                if (fwd < 0.0f && fabs(side) < 0.06283185482025147)
                    m_model->angle += 0.052359879f;
                if (fabs(side) < 0.06283185482025147)
                {
                    m_hasPointTarget = 0;
                    m_actionState = 0;
                    m_remainingActions = 0;
                }
                if (side > 0.062831856f)
                    m_model->angle += 0.052359879f;
                if (side < -0.062831856f)
                    m_model->angle -= 0.052359879f;
            }

            if (m_talking)
            {
                m_canMove = 0;
                m_moveSpeed = 0.0f;
                srand(GetTickCount());
                m_remainingActions = rand() % 10 + 3;
            }

            if (m_canMove)
            {
                if (m_actionRing[(signed char)m_actionRingIndex] > 1
                    && m_actionRing[(signed char)m_actionRingIndex] <= 3)
                    SetRingActions(3, -1, -1, -1);
                else
                    SetRingActions(2, -1, -1, -1);
                if (m_turnRight)
                    m_model->angle += 0.052359879f;
                if (m_turnLeft)
                    m_model->angle -= 0.052359879f;
            }
            else
            {
                if (m_actionRing[(signed char)m_actionRingIndex] >= 2
                    && m_actionRing[(signed char)m_actionRingIndex] <= 3)
                {
                    SetRingActions(4, -1, -1, -1);
                }
                else
                {
                    if (unk_23864)
                    {
                        m_actionState = 0;
                        SetRingActions(rand() % 4 + 29, 1, -1, -1);
                    }
                    if (m_actionState)
                    {
                        unk_23864 = 0;
                        if (rand() % 5)
                            SetRingActions(1, 1, -1, -1);
                        else
                            SetRingActions(rand() % 3 + 24, 1, -1, -1);
                    }
                    if (m_attackPending)
                    {
                        unk_23864 = 0;
                        m_actionState = 0;
                        SetRingActions(rand() % 2 + 27, 1, -1, -1);
                    }
                    if (!m_attackPending && !m_actionState && !unk_23864)
                        SetRingActions(1, -1, -1, -1);
                }
            }

            if ((float)(m_actions[(int)m_actionRing[(signed char)m_actionRingIndex]].end_action - 1) == m_frame
                && (m_actionRing[(signed char)m_actionRingIndex] == 27
                    || m_actionRing[(signed char)m_actionRingIndex] == 28))
            {
                m_actionState = 1;
                m_attackPending = 0;
            }

            if (m_scriptMode == 0 && m_noIdleSound != 1 && (int)m_elapsedTime > 19000)
            {
                int idleSoundStep = rand() % 10;
                m_elapsedTime = (dword)(idleSoundStep * 300);
                if (m_scriptMode == 0)
                {
                    if (m_soundService->IsSoundPlaying("svist") == 0)
                        m_soundService->PlaySoundByName("svist", (dword)soundPos, 0);
                }
            }

            if (m_voiceType)
            {
                if (m_voiceType == 1)
                {
                    switch ((int)m_frame)
                    {
                        case 16:
                        case 36:
                        case 56:
                        case 76:
                        case 96:
                            m_soundService->PlaySoundByName(m_sndNames[4], (dword)soundPos, 0);
                            break;
                        case 26:
                        case 46:
                        case 66:
                        case 86:
                        case 106:
                            m_soundService->PlaySoundByName(m_sndNames[5], (dword)soundPos, 0);
                            break;
                    }
                }
            }
            else
            {
                if (m_frame == 10.0f || m_frame == 30.0f)
                    m_soundService->PlaySoundByName(m_sndNames[2], (dword)soundPos, 0);
                if (m_frame == 21.0f || m_frame == 40.0f)
                    m_soundService->PlaySoundByName(m_sndNames[3], (dword)soundPos, 0);
            }
            if (m_frame == 12.0f || m_frame == 32.0f)
                m_soundService->PlaySoundByName(m_sndNames[5], (dword)soundPos, 0);
            if (m_frame == 21.0f || m_frame == 38.0f)
                m_soundService->PlaySoundByName(m_sndNames[4], (dword)soundPos, 0);

            if ((float)m_actionEnd == m_frame)
            {
                m_actionRing[(signed char)m_actionRingIndex] = 1;
                m_actionRingIndex = (char)(m_actionRingIndex + 1) % 15;
                int nextAction = (int)m_actionRing[(signed char)m_actionRingIndex];
                m_frame = (float)m_actions[nextAction].start_action;
                m_actionEnd = (dword)m_actions[nextAction].end_action;
                int remainingActions = (int)m_remainingActions;
                if (remainingActions > 0)
                {
                    int nextRemainingActions = remainingActions - 1;
                    m_remainingActions = (dword)nextRemainingActions;
                    if (nextRemainingActions == 0)
                    {
                        m_stepTrigger = 1;
                        m_talking = 0;
                        unk_23880 = 1;
                        m_api->Send_Message(0x2398, m_id, 0, 0);
                    }
                    else
                    {
                        m_stepTrigger = 0;
                    }
                }
                dword actionTargetId = unk_22D2C;
                unk_22D04 = 0;
                unk_22D10 = 0;
                unk_22D0C = 0;
                if ((int)actionTargetId > 0)
                    m_api->Send_Message(0x2382, actionTargetId, 0, "l", m_actionRing[(signed char)m_actionRingIndex]);
            }

            if (m_frame < 241.0f)
            {
                int segmentIndex;
                for (segmentIndex = 0; segmentIndex < (int)m_sab2Count; ++segmentIndex)
                    m_sab2[segmentIndex]->m_flags |= 2;
                for (segmentIndex = 0; segmentIndex < (int)m_sab1Count; ++segmentIndex)
                    m_sab1[segmentIndex]->m_flags &= ~2u;
            }
            else
            {
                int segmentIndex;
                for (segmentIndex = 0; segmentIndex < (int)m_sab1Count; ++segmentIndex)
                    m_sab1[segmentIndex]->m_flags |= 2;
                for (segmentIndex = 0; segmentIndex < (int)m_sab2Count; ++segmentIndex)
                    m_sab2[segmentIndex]->m_flags &= ~2u;
            }

            m_animationHandle = m_modelHandle;
            if (m_actions[(int)m_actionRing[(signed char)m_actionRingIndex]].start_action
                == m_actions[(int)m_actionRing[(signed char)m_actionRingIndex]].end_action)
                m_meshService->ComputeAnimation(m_animationHandle, m_frame);
            if (m_actions[(int)m_actionRing[(signed char)m_actionRingIndex]].start_action
                < m_actions[(int)m_actionRing[(signed char)m_actionRingIndex]].end_action)
            {
                m_frame += 0.5f;
                m_meshService->ComputeAnimation(m_animationHandle, m_frame);
            }
            if (m_actions[(int)m_actionRing[(signed char)m_actionRingIndex]].start_action
                > m_actions[(int)m_actionRing[(signed char)m_actionRingIndex]].end_action)
            {
                m_frame -= 0.5f;
                m_meshService->ComputeAnimation(m_animationHandle, m_frame);
            }

            m_value[1] = m_model->y;
            m_value[4] = m_model->angle;
            m_value[0] = m_model->x;
            m_cachedZ = m_model->z;
            m_value[2] = m_model->z;
            m_cachedAngle = m_model->angle;
            m_cachedX = m_model->x;
            ++stepCount;
            dword requiredSteps = m_accumulatedTime / stepPeriod;
            m_cachedPathPoint = m_pathPointIndex;
            if ((dword)stepCount < requiredSteps)
                continue;
            break;
        } while (true);
    }

    if (m_accumulatedTime / stepPeriod)
        m_accumulatedTime = 0;
    return 1;
}

dword ZOMBI::Realize(dword delta, dword viewIndex)
{
    float hitScratch;
    float rightHit, leftHit, baseHighHit, baseLowHit, lowHit;
    dword targetPair[2];
    float startPoint[3];
    float basePoint[3];
    float hitOut[3];
    float baseLowPoint[3];
    float lowStart[3];
    float rightProbe[3];
    float leftProbe[3];
    float baseHighPoint[3];

    if (!m_modelReady)
        return 1;
    if (GetAsyncKeyState(0xDD) < 0)
    {
        m_meshService->RenderCoreItem(m_model->m_id);
        return 0;
    }

    dword sceneId = m_api->GetCameraSlotByIndex(viewIndex);
    ZOMBI_SCENE_OBJ *scene = (ZOMBI_SCENE_OBJ *)m_api->GetCamera(sceneId);
    if (!scene)
        return 0;

    int landId = (int)m_api->FindEntityByName("land_sector", 0);
    ZOMBI_LAND_SECTOR *landSector = (ZOMBI_LAND_SECTOR *)m_api->GetEntity((dword)landId);

    targetPair[0] = landSector->m_collisionId;
    targetPair[1] = (dword)-1;
    basePoint[1] = 1.75f;

    startPoint[0] = sin(scene->angle) * 0.06 + scene->x;
    startPoint[1] = scene->y;
    startPoint[2] = cos(scene->angle) * 0.06 + scene->z;

    lowStart[0] = startPoint[0];
    lowStart[1] = startPoint[1];
    lowStart[2] = startPoint[2];
    lowStart[1] = 0.03f;

    rightProbe[0] = sin(scene->angle + 1.5707964f) * 0.25 + m_model->m_origin[0];
    rightProbe[1] = 0.75f;
    rightProbe[2] = cos(scene->angle + 1.5707964f) * 0.25 + m_model->m_origin[2];

    leftProbe[0] = sin(scene->angle - 1.5707964f) * 0.25 + m_model->m_origin[0];
    leftProbe[1] = 0.75f;
    leftProbe[2] = cos(scene->angle - 1.5707964f) * 0.25 + m_model->m_origin[2];

    basePoint[0] = m_model->m_origin[0];
    basePoint[2] = m_model->m_origin[2];
    baseHighPoint[0] = basePoint[0];
    baseHighPoint[1] = basePoint[1];
    baseHighPoint[2] = basePoint[2];

    basePoint[1] = 0.03f;
    basePoint[0] = m_model->m_origin[0];
    basePoint[2] = m_model->m_origin[2];
    baseLowPoint[0] = basePoint[0];
    baseLowPoint[1] = basePoint[1];
    baseLowPoint[2] = basePoint[2];

    rightHit = m_meshService->TraceModel((dword)startPoint, (dword)rightProbe, (dword)&hitScratch, (dword)&hitScratch,
                                         (dword)&hitScratch, (dword)hitOut, 1, (dword)targetPair);
    leftHit = m_meshService->TraceModel((dword)startPoint, (dword)leftProbe, (dword)&hitScratch, (dword)&hitScratch,
                                        (dword)&hitScratch, (dword)hitOut, 1, (dword)targetPair);
    baseHighHit =
        m_meshService->TraceModel((dword)startPoint, (dword)baseHighPoint, (dword)&hitScratch, (dword)&hitScratch,
                                  (dword)&hitScratch, (dword)hitOut, 1, (dword)targetPair);
    baseLowHit = m_meshService->TraceModel((dword)startPoint, (dword)baseLowPoint, (dword)&hitScratch,
                                           (dword)&hitScratch, (dword)&hitScratch, (dword)hitOut, 1, (dword)targetPair);
    lowHit = m_meshService->TraceModel((dword)lowStart, (dword)baseLowPoint, (dword)&hitScratch, (dword)&hitScratch,
                                       (dword)&hitScratch, (dword)hitOut, 1, (dword)targetPair);

    if (rightHit > 1.0f || leftHit > 1.0f || baseHighHit > 1.0f || baseLowHit > 1.0f || lowHit > 1.0f)
    {
        m_meshService->RenderCoreItem(m_model->m_id);
        m_collisionTimer = 900;
    }
    else
    {
        dword remainingTime = m_collisionTimer - delta;
        m_collisionTimer = remainingTime;
        if ((int)remainingTime <= 0)
            m_collisionTimer = 0;
    }
    if ((int)m_collisionTimer > 0)
        m_meshService->RenderCoreItem(m_model->m_id);
    return 1;
}

void ZOMBI::LoadActions(const char *filename)
{
    char actionNames[40][40] = {"stand_atack",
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
                                "0"};
    char modelFileName[200];
    char animFileName[100];
    char animFilePath[200];

    strcpy(modelFileName, filename);
    int pathLength = (int)strlen(modelFileName) + 1;
    int separatorIndex = pathLength - 1;
    if (modelFileName[separatorIndex] != '\\')
    {
        do
            --separatorIndex;
        while (separatorIndex >= 0 && modelFileName[separatorIndex] != '\\');
    }
    strcpy(animFilePath, &modelFileName[separatorIndex + 1]);
    strcpy(modelFileName, animFilePath);

    if (m_idf.Open("RESOURCE\\WORLDS\\anim_types.idf"))
    {
        if (m_idf.m_recordCount >= 0)
        {
            int recordIndex = 0;
            for (;;)
            {
                const char *recordName = m_idf.FindField(recordIndex, "name");
                if (!_strcmpi(recordName, modelFileName))
                {
                    strcpy(animFilePath, "RESOURCE\\WORLDS\\CHARACTERS\\");
                    strcat(animFilePath, m_idf.FindField(recordIndex, "anim_file"));
                    strcpy(animFileName, m_idf.FindField(recordIndex, "anim_file"));
                    break;
                }
                if (++recordIndex > m_idf.m_recordCount)
                    break;
            }
        }
        m_idf.Close();
        if (!_strcmpi(animFileName, "traktir_man.idf"))
            m_noIdleSound = 1;
        if (!_strcmpi(animFileName, "null"))
        {
            m_noIdleSound = 1;
        }
        else if (m_idf.Open(animFilePath))
        {
            int recordIndex = 0;
            memset(m_actions, 0, 0x578);
            while (strlen(m_idf.FindField(recordIndex, "name")) != 1)
            {
                int actionIndex = 0;
                char *candidateName = actionNames[0];
                bool unmatched = false;
                for (;;)
                {
                    const char *recordName = m_idf.FindField(recordIndex, "name");
                    if (!_strcmpi(recordName, candidateName))
                        break;
                    if (!_strcmpi(candidateName, "0"))
                    {
                        unmatched = true;
                        break;
                    }
                    ++actionIndex;
                    candidateName += 40;
                }
                if (!unmatched)
                {
                    sscanf(m_idf.FindField(recordIndex, "name"), "%s", m_actions[actionIndex].name);
                    sscanf(m_idf.FindField(recordIndex, "start_action"), "%d", &m_actions[actionIndex].start_action);
                    sscanf(m_idf.FindField(recordIndex, "end_action"), "%d", &m_actions[actionIndex].end_action);
                    sscanf(m_idf.FindField(recordIndex, "speed"), "%d", &m_actions[actionIndex].speed);
                }
                ++recordIndex;
            }
            m_idf.Close();
        }
    }
}

void ZOMBI::LoadSounds(const char *name)
{
    char fileName[80];
    strcpy(fileName, "RESOURCE\\WORLDS\\locations\\snd\\");
    strcat(fileName, name);
    strcat(fileName, ".snd");
    FILE *soundFile = fopen(fileName, "r");
    fscanf(soundFile, "%s", m_sndNames[0]);
    fscanf(soundFile, "%s", m_sndNames[1]);
    fscanf(soundFile, "%s", m_sndNames[2]);
    fscanf(soundFile, "%s", m_sndNames[3]);
    fscanf(soundFile, "%s", m_sndNames[4]);
    fscanf(soundFile, "%s", m_sndNames[5]);
    fscanf(soundFile, "%s", m_sndNames[6]);
    fscanf(soundFile, "%s", m_sndNames[7]);
    fscanf(soundFile, "%s", m_sndNames[8]);
    fscanf(soundFile, "%s", m_sndNames[9]);
    fscanf(soundFile, "%s", m_sndNames[10]);
    fscanf(soundFile, "%s", m_sndNames[11]);
    fclose(soundFile);
}
