#include <windows.h>
#include "cvector.h"
#include "cvector.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "camera.h"
#include "ZOMBI.h"
#include "land_sector/LAND_SECTOR.h"

dword ZOMBI::f2(dword delta)
{
    return 1;
}

int ZOMBI::CheckPathPoint()
{
    int turnLeft = 0;
    int turnRight = 0;
    int atPathPoint = 0;
    if (CalcDistance(m_filtered[m_pathPointIndex].x, m_filtered[m_pathPointIndex].z, m_model->m_pos.x, m_model->m_pos.z)
        < 2.0f)
    {
        atPathPoint = 1;
    }
    else
    {
        dword ringAction = m_actionRing[(signed char)m_actionRingIndex];
        if (ringAction > MAN_ACTION_STAND_CALM && ringAction < MAN_ACTION_STEP_BACK_CALM)
        {
            float targetX = m_filtered[m_pathPointIndex].x;
            float modelX = m_model->m_pos.x;
            float dx = targetX - modelX;
            float targetZ = m_filtered[m_pathPointIndex].z;
            float modelZ = m_model->m_pos.z;
            float dz = targetZ - modelZ;
            float forwardDistance = dx * sin(m_model->m_dir.y) + dz * cos(m_model->m_dir.y);
            float lateralRatio = (float)(dx * cos(m_model->m_dir.y) - dz * sin(m_model->m_dir.y))
                                 / CalcDistance(modelX, modelZ, targetX, targetZ);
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
    float dx, dz;
    for (int zombieId = (int)m_api->FindEntityByName("zombi", 0); zombieId >= 0;
         zombieId = (int)m_api->SelectNextEntity())
    {
        if (zombieId != (int)m_id)
        {
            GAME_ENTITY *zombie = (GAME_ENTITY *)m_api->GetEntity(zombieId);
            if (!zombie)
            {
                continue;
            }
            if (CalcDistance(m_value[0], m_value[2], zombie->m_pos.x, zombie->m_pos.z) < 1.05f)
                nearby = 1;
            if (CalcDistance(m_value[0], m_value[2], zombie->m_pos.x, zombie->m_pos.z) < 0.7f)
            {
                dx = zombie->m_pos.x - m_value[0];
                dz = zombie->m_pos.z - m_value[2];
                const float &forwardDistance = dx * sin(m_value[4]) + dz * cos(m_value[4]);
                float lateralOffset = dx * cos(m_value[4]) - dz * sin(m_value[4]);
                if (forwardDistance > 0.0f)
                {
                    if (fabs(lateralOffset) < 0.25)
                    {
                        blockedAhead = 1;
                        m_nearbyEntityId = zombieId;
                    }
                    else
                    {
                        if (lateralOffset < 0.0f)
                            turnRight = 1;
                        if (lateralOffset > 0.0f)
                            turnLeft = 1;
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
    float dx, dz;
    for (int manId = (int)m_api->FindEntityByName("man", 0); manId >= 0; manId = (int)m_api->SelectNextEntity())
    {
        if (manId != (int)m_id)
        {
            GAME_ENTITY *man = (GAME_ENTITY *)m_api->GetEntity(manId);
            if (!man)
            {
                continue;
            }
            if (CalcDistance(m_value[0], m_value[2], man->m_pos.x, man->m_pos.z) < 1.5f)
                nearby = 1;
            if (CalcDistance(m_value[0], m_value[2], man->m_pos.x, man->m_pos.z) < 0.7f)
            {
                dx = man->m_pos.x - m_value[0];
                dz = man->m_pos.z - m_value[2];
                const float &forwardDistance = dx * sin(m_value[4]) + dz * cos(m_value[4]);
                float lateralOffset = dx * cos(m_value[4]) - dz * sin(m_value[4]);
                if (forwardDistance > 0.0f)
                {
                    if (fabs(lateralOffset) < 0.25)
                    {
                        blockedAhead = 1;
                        m_nearbyEntityId = manId;
                    }
                    else
                    {
                        if (lateralOffset < 0.0f)
                            turnRight = 1;
                        if (lateralOffset > 0.0f)
                            turnLeft = 1;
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

    GAME_ENTITY *target = (GAME_ENTITY *)m_api->GetEntity((dword)id);
    if (!target)
    {
        return 0;
    }
    float targetTurns = target->m_dir.y * 0.15915494f;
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

    targetPair[1] = -1;
    targetPair[0] = m_collisionTargetId;
    centerPos[0] = m_model->m_pos.x;
    centerPos[1] = 0.3f;
    centerPos[2] = m_model->m_pos.z;

    m_moveDirX = 0.0f;
    m_moveDirZ = 0.0f;

    forwardProbe[0] = sin(m_model->m_dir.y) * 0.32499999925494194 + centerPos[0];
    forwardProbe[1] = 0.3f;
    forwardProbe[2] = cos(m_model->m_dir.y) * 0.32499999925494194 + centerPos[2];

    backProbe[0] = centerPos[0] - sin(m_model->m_dir.y) * 0.2749999985098839;
    backProbe[1] = 0.3f;
    backProbe[2] = centerPos[2] - cos(m_model->m_dir.y) * 0.2749999985098839;

    rightProbe[0] = sin(m_model->m_dir.y + 1.5707964f) * 0.375 + centerPos[0];
    rightProbe[1] = 0.3f;
    rightProbe[2] = cos(m_model->m_dir.y + 1.5707964f) * 0.375 + centerPos[2];

    frontRightProbe[0] = sin(m_model->m_dir.y + 0.78539819f) * 0.39499999955296516 + centerPos[0];
    frontRightProbe[1] = 0.3f;
    frontRightProbe[2] = cos(m_model->m_dir.y + 0.78539819f) * 0.39499999955296516 + centerPos[2];

    leftProbe[0] = sin(m_model->m_dir.y - 1.5707964f) * 0.375 + centerPos[0];
    leftProbe[1] = 0.3f;
    leftProbe[2] = cos(m_model->m_dir.y - 1.5707964f) * 0.375 + centerPos[2];

    frontLeftProbe[0] = sin(m_model->m_dir.y - 0.78539819f) * 0.39499999955296516 + centerPos[0];
    frontLeftProbe[1] = 0.3f;
    frontLeftProbe[2] = cos(m_model->m_dir.y - 0.78539819f) * 0.39499999955296516 + centerPos[2];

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
            steerRightAngle = m_model->m_dir.y + 0.78539819f;
            xVector = sin(steerRightAngle) * 0.5;
            steerRightZ = cos(steerRightAngle) * 0.5;
            steerRightLength = sqrt(steerRightZ * steerRightZ + xVector * xVector);
            xComponent = xVector / steerRightLength;
            m_moveDirX = xComponent * 0.6f;
            m_moveDirZ = steerRightZ / steerRightLength * 0.6f;
            if (m_moveSpeed > 0.0f)
                m_model->m_dir.y += 0.062831856f;
            steeringRight = 1;
        }
        if (frontRightHit <= 1.0f)
        {
            steerLeftAngle = m_model->m_dir.y - 0.78539819f;
            xVector = sin(steerLeftAngle) * 0.5;
            steerLeftZ = cos(steerLeftAngle) * 0.5;
            steerLeftLength = sqrt(steerLeftZ * steerLeftZ + xVector * xVector);
            xComponent = xVector / steerLeftLength;
            m_moveDirX = xComponent * 0.6f;
            m_moveDirZ = steerLeftZ / steerLeftLength * 0.6f;
            if (m_moveSpeed > 0.0f)
                m_model->m_dir.y -= 0.062831856f;
            steeringLeft = 1;
        }
    }

    if (rightHit <= 1.0f && frontRightHit <= 1.0f)
    {
        rightAngle = m_model->m_dir.y + 1.5707964f;
        rightDistance = rightHit * 0.375f;
        xComponent = sin(rightAngle) * rightDistance + centerPos[0];
        frontRightAngle = m_model->m_dir.y + 0.78539819f;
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
            m_model->m_dir.y -= 0.062831856f;
        steeringLeft = 1;
        rightSideBlocked = 1;
    }

    if (leftHit > 1.0f || frontLeftHit > 1.0f)
    {
        if (steeringRight == 0 && !steeringLeft)
        {
            m_moveDirX = (float)sin(m_model->m_dir.y);
            m_moveDirZ = (float)cos(m_model->m_dir.y);
        }
    }
    else
    {
        leftAngle = m_model->m_dir.y - 1.5707964f;
        leftDistance = leftHit * 0.375f;
        xComponent = sin(leftAngle) * leftDistance + centerPos[0];
        frontLeftAngle = m_model->m_dir.y - 0.78539819f;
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
            m_model->m_dir.y += 0.062831856f;
        leftSideBlocked = 1;
    }

    return frontBlocked + 2 * (leftSideBlocked + 2 * rightSideBlocked);
}

int ZOMBI::SelectPathPoint()
{
    dword targetPair[2];
    targetPair[0] = m_collisionTargetId;
    m_filteredCount = 0;
    targetPair[1] = -1;

    float startPoint[3];
    startPoint[0] = m_value[0];
    startPoint[1] = 0.3f;
    startPoint[2] = m_value[2];
    for (int pointIndex = 0; pointIndex < (int)m_pointCount; ++pointIndex)
    {
        CVECTOR *point = &m_points[pointIndex];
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

    if (m_filteredCount <= 0)
    {
        return 0;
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
        m_model->m_dir.y += 0.052359879f;
        m_needPathPoint = 1;
        m_stepTrigger = 0;
    }

    if (m_needPathPoint)
    {
        if (m_id)
        {
            srand((dword)rand() * GetTickCount() % m_id);
        }
        else
        {
            srand((dword)rand() * GetTickCount());
        }
        int selectedPoint = SelectPathPoint();
        m_pathPointIndex = (dword)selectedPoint;
        if (selectedPoint == m_lastPathPointIndex)
        {
            int pointCount = m_filteredCount;
            if (pointCount > 0)
            {
                m_pathPointIndex = (m_lastPathPointIndex + rand() % pointCount) % pointCount;
            }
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
            m_model->m_dir.y += 0.057119869f;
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
                m_model->m_dir.y += 0.057119869f;
            }
            else
            {
                float speechX = m_value[0];
                speechPosition[0] = speechX;
                float speechY = m_value[1];
                speechPosition[1] = speechY;
                float speechZ = m_value[2];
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
                        m_model->m_dir.y =
                            m_model->m_dir.y + (int)(((unsigned int)~steerFlags >> 1) & 1) * 0.057119869f;
                        m_avoidDirection = 1;
                    }
                }
                else
                {
                    if (avoidDirection == 2 || avoidDirection < 0)
                    {
                        m_model->m_dir.y =
                            m_model->m_dir.y - (int)(((unsigned int)~steerFlags >> 2) & 1) * 0.057119869f;
                        m_avoidDirection = 2;
                    }
                }
            }
            else
            {
                m_avoidDirection = -1;
            }
        }
    }
    else
    {
        if ((steerFlags & 2) > 0 && m_moveSpeed > 0.0f)
            m_model->m_dir.y += 0.0668424f;
        if ((steerFlags & 4) > 0 && m_moveSpeed > 0.0f)
            m_model->m_dir.y -= 0.0668424f;
    }

    m_model->m_pos.x += m_moveDirX * m_moveSpeed;
    m_model->m_pos.z += m_moveDirZ * m_moveSpeed;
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
    if (m_pointCount >= ZOMBI_POINT_CAPACITY)
    {
        return;
    }
    m_points[m_pointCount].x = x;
    m_points[m_pointCount].z = z;
    m_points[m_pointCount].y = 0.3f;
    ++m_pointCount;
}

long ZOMBI::Execute(dword delta)
{
    if (!m_modelReady)
        return 1;

    float soundPos[3];
    soundPos[0] = m_value[0];
    soundPos[1] = m_value[1];
    soundPos[2] = m_value[2];

    dword stepPeriod = m_stepPeriodOffset + 35;
    int stepCount = 0;
    m_elapsedTime += delta;
    m_accumulatedTime = m_stepRemainder + delta;
    m_stepRemainder = m_accumulatedTime % stepPeriod;

    if (m_accumulatedTime / stepPeriod > 0)
    {
        dword requiredSteps;
        do
        {
            if (m_frame == 54.0f)
                unk_22D71 = 0;

            m_moveSpeed = 0.0f;

            if (m_frame >= 0.0f && m_frame < 10.0f)
                m_moveSpeed =
                    (m_actions[(int)m_actionRing[(signed char)m_actionRingIndex]].speed * 0.00010000000474974513f)
                    * m_frame;
            if (m_frame > 30.0f && m_frame < 40.0f)
                m_moveSpeed =
                    (m_actions[(int)m_actionRing[(signed char)m_actionRingIndex]].speed * 0.00010000000474974513f)
                    * (40.0f - m_frame);
            if (m_frame >= 10.0f && m_frame <= 30.0f)
                m_moveSpeed = m_actions[(int)m_actionRing[(signed char)m_actionRingIndex]].speed * 0.001f;
            if (m_frame >= 40.0f && m_frame <= 55.0f)
                m_moveSpeed = -m_actions[(int)m_actionRing[(signed char)m_actionRingIndex]].speed * 0.0005f;

            if (m_actionRing[(signed char)m_actionRingIndex] == MAN_ACTION_STAND_ATTACK)
                m_moveSpeed = 0.0f;
            if (m_actionRing[(signed char)m_actionRingIndex] == MAN_ACTION_STEP_FORWARD_ATTACK)
                m_moveSpeed = m_actions[MAN_ACTION_STEP_FORWARD_ATTACK].speed * 0.0005f;
            if (m_actionRing[(signed char)m_actionRingIndex] == MAN_ACTION_STEP_BACK_ATTACK)
                m_moveSpeed = -m_actions[MAN_ACTION_STEP_BACK_ATTACK].speed * 0.0005f;
            if (m_actionRing[(signed char)m_actionRingIndex] == MAN_ACTION_STAND_ATTACK)
                m_moveSpeed = 0.0f;

            m_moveSpeed *= 0.5f;
            if (m_scriptMode != 0)
            {
                if (!m_talking)
                    UpdateAI(m_elapsedTime);
            }
            else
            {
                m_canMove = 0;
                m_moveSpeed = 0.0f;
                m_actionState = 2;
            }

            if (m_trackingEntity)
            {
                m_canMove = 0;
                int targetEntityId = (int)m_targetEntityId;
                if (targetEntityId >= 0)
                {
                    GAME_ENTITY *target = (GAME_ENTITY *)m_api->GetEntity((dword)targetEntityId);
                    if (!target)
                    {
                        m_trackingEntity = 0;
                    }
                    else
                    {
                        float dx = target->m_pos.x - m_model->m_pos.x;
                        float dz = target->m_pos.z - m_model->m_pos.z;
                        const float &fwd = dx * sin(m_model->m_dir.y) + dz * cos(m_model->m_dir.y);
                        float side = dx * cos(m_model->m_dir.y) - dz * sin(m_model->m_dir.y);
                        if (fwd < 0.0f && fabs(side) < 0.06283185482025147)
                        {
                            m_model->m_dir.y += 0.052359879f;
                        }
                        else
                        {
                            if (fabs(side) < 0.06283185482025147)
                            {
                                int actionStateValue = (int)m_actionState;
                                m_trackingEntity = 0;
                                if (actionStateValue == 0)
                                {
                                    m_attackPending = 1;
                                }
                            }
                            if (side > 0.062831856f)
                            {
                                m_model->m_dir.y += 0.052359879f;
                            }
                        }
                        if (side < -0.062831856f)
                        {
                            m_model->m_dir.y -= 0.052359879f;
                        }
                    }
                }
            }

            if (m_hasPointTarget)
            {
                m_canMove = 0;
                float dx = m_targetX - m_model->m_pos.x;
                float dz = m_targetZ - m_model->m_pos.z;
                const float &fwd = dx * sin(m_model->m_dir.y) + dz * cos(m_model->m_dir.y);
                float side = dx * cos(m_model->m_dir.y) - dz * sin(m_model->m_dir.y);
                if (fwd < 0.0f && fabs(side) < 0.06283185482025147)
                    m_model->m_dir.y += 0.052359879f;
                else
                {
                    if (fabs(side) < 0.06283185482025147)
                    {
                        m_hasPointTarget = 0;
                        m_actionState = 0;
                        m_remainingActions = 0;
                    }
                    if (side > 0.062831856f)
                        m_model->m_dir.y += 0.052359879f;
                }
                if (side < -0.062831856f)
                    m_model->m_dir.y -= 0.052359879f;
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
                if (m_actionRing[(signed char)m_actionRingIndex] != MAN_ACTION_STAND_CALM
                    && m_actionRing[(signed char)m_actionRingIndex] > MAN_ACTION_STAND_CALM
                    && m_actionRing[(signed char)m_actionRingIndex] <= MAN_ACTION_CIRCLE_WALK)
                    SetRingActions(MAN_ACTION_CIRCLE_WALK, -1, -1, -1);
                else
                    SetRingActions(MAN_ACTION_START_WALK, -1, -1, -1);
                if (m_turnRight)
                    m_model->m_dir.y += 0.052359879f;
                if (m_turnLeft)
                    m_model->m_dir.y -= 0.052359879f;
            }
            if (!m_canMove)
            {
                if (m_actionRing[(signed char)m_actionRingIndex] >= MAN_ACTION_START_WALK
                    && m_actionRing[(signed char)m_actionRingIndex] <= MAN_ACTION_CIRCLE_WALK)
                {
                    SetRingActions(MAN_ACTION_FINISH_WALK, -1, -1, -1);
                }
                else
                {
                    if (m_actionRequestPending)
                    {
                        m_actionState = 0;
                        int nextAction = rand() % 4 + MAN_ACTION_TALK_1;
                        SetRingActions(nextAction, MAN_ACTION_STAND_CALM, -1, -1);
                    }
                    if (m_actionState)
                    {
                        m_actionRequestPending = 0;
                        if (rand() % 5)
                            SetRingActions(MAN_ACTION_STAND_CALM, MAN_ACTION_STAND_CALM, -1, -1);
                        else
                        {
                            int nextAction = rand() % 3 + MAN_ACTION_DO_SOME_1;
                            SetRingActions(nextAction, MAN_ACTION_STAND_CALM, -1, -1);
                        }
                    }
                    if (m_attackPending)
                    {
                        m_actionRequestPending = 0;
                        m_actionState = 0;
                        int nextAction = rand() % 2 + MAN_ACTION_HI_1;
                        SetRingActions(nextAction, MAN_ACTION_STAND_CALM, -1, -1);
                    }
                    if (!m_attackPending && !m_actionState && !m_actionRequestPending)
                        SetRingActions(MAN_ACTION_STAND_CALM, -1, -1, -1);
                }
            }

            if ((float)(m_actions[(int)m_actionRing[(signed char)m_actionRingIndex]].end_action - 1) == m_frame
                && (m_actionRing[(signed char)m_actionRingIndex] == MAN_ACTION_HI_1
                    || m_actionRing[(signed char)m_actionRingIndex] == MAN_ACTION_HI_2))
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

            switch (m_voiceType)
            {
                case 1:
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
                    break;
                case 0:
                    if (m_frame == 10.0f || m_frame == 30.0f)
                        m_soundService->PlaySoundByName(m_sndNames[2], (dword)soundPos, 0);
                    if (m_frame == 21.0f || m_frame == 40.0f)
                        m_soundService->PlaySoundByName(m_sndNames[3], (dword)soundPos, 0);
                    break;
            }
            if (m_frame == 12.0f || m_frame == 32.0f)
                m_soundService->PlaySoundByName(m_sndNames[5], (dword)soundPos, 0);
            if (m_frame == 21.0f || m_frame == 38.0f)
                m_soundService->PlaySoundByName(m_sndNames[4], (dword)soundPos, 0);

            if ((float)m_actionEnd == m_frame)
            {
                m_actionRing[(signed char)m_actionRingIndex] = MAN_ACTION_STAND_CALM;
                m_actionRingIndex = (char)(m_actionRingIndex + 1) % 15;
                m_frame = (float)m_actions[(int)m_actionRing[(signed char)m_actionRingIndex]].start_action;
                m_actionEnd = (dword)m_actions[(int)m_actionRing[(signed char)m_actionRingIndex]].end_action;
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
                        m_api->Send_Message(MSG_ZOMBI_ALERT, m_id, 0, 0);
                    }
                    else
                    {
                        m_stepTrigger = 0;
                    }
                }
                dword actionTargetId = m_actionNotifyTargetId;
                unk_22D04 = 0;
                unk_22D10 = 0;
                unk_22D0C = 0;
                if ((int)actionTargetId > 0)
                    m_api->Send_Message(MSG_CHARACTER_ACTION_CHANGED, actionTargetId, 0, "l",
                                        m_actionRing[(signed char)m_actionRingIndex]);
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

            m_value[0] = m_model->m_pos.x;
            m_value[1] = m_model->m_pos.y;
            m_value[2] = m_model->m_pos.z;
            m_value[4] = m_model->m_dir.y;
            m_cachedX = m_model->m_pos.x;
            m_cachedZ = m_model->m_pos.z;
            m_cachedAngle = m_model->m_dir.y;
            ++stepCount;
            requiredSteps = m_accumulatedTime / stepPeriod;
            m_cachedPathPoint = m_pathPointIndex;
        } while ((dword)stepCount < requiredSteps);
    }

    if (m_accumulatedTime / stepPeriod)
        m_accumulatedTime = 0;
    return 1;
}

long ZOMBI::Realize(dword delta, long viewIndex)
{
    float hitScratch;
    float rightHit, leftHit, baseHighHit, baseLowHit, lowHit;
    dword targetPair[2];
    CVECTOR startPoint;
    CVECTOR basePoint;
    CVECTOR hitOut;
    CVECTOR baseLowPoint;
    CVECTOR lowStart;
    CVECTOR rightProbe;
    CVECTOR leftProbe;
    CVECTOR baseHighPoint;

    if (!m_modelReady)
        return 1;
    if (GetAsyncKeyState(VK_OEM_6) < 0)
    {
        m_meshService->RenderCoreItem(m_model->m_id);
        return 0;
    }

    ENGINE_CAMERA_RECORD *scene = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(m_api->GetCameraSlotByIndex(viewIndex));
    if (!scene)
        return 0;

    int landId = (int)m_api->FindEntityByName("land_sector", 0);
    LAND_SECTOR *landSector = (LAND_SECTOR *)m_api->GetEntity((dword)landId);
    if (!landSector)
    {
        return 0;
    }

    targetPair[0] = landSector->m_primaryModelId;
    targetPair[1] = -1;

    startPoint.x = sin(scene->m_vecB.y) * 0.06 + scene->m_vecA.x;
    startPoint.y = scene->m_vecA.y;
    startPoint.z = cos(scene->m_vecB.y) * 0.06 + scene->m_vecA.z;

    lowStart = startPoint;
    lowStart.y = 0.03f;

    basePoint = CVECTOR(m_model->m_matrix.m30, 1.75f, m_model->m_matrix.m32);
    baseHighPoint = basePoint;

    basePoint = CVECTOR(m_model->m_matrix.m30, 0.03f, m_model->m_matrix.m32);
    baseLowPoint = basePoint;

    rightProbe.x = sin(scene->m_vecB.y + 1.5707964f) * 0.25 + m_model->m_matrix.m30;
    rightProbe.y = 0.75f;
    rightProbe.z = cos(scene->m_vecB.y + 1.5707964f) * 0.25 + m_model->m_matrix.m32;

    leftProbe.x = sin(scene->m_vecB.y - 1.5707964f) * 0.25 + m_model->m_matrix.m30;
    leftProbe.y = 0.75f;
    leftProbe.z = cos(scene->m_vecB.y - 1.5707964f) * 0.25 + m_model->m_matrix.m32;

    rightHit = m_meshService->TraceModel((dword)&startPoint, (dword)&rightProbe, (dword)&hitScratch, (dword)&hitScratch,
                                         (dword)&hitScratch, (dword)&hitOut, 1, (dword)targetPair);
    leftHit = m_meshService->TraceModel((dword)&startPoint, (dword)&leftProbe, (dword)&hitScratch, (dword)&hitScratch,
                                        (dword)&hitScratch, (dword)&hitOut, 1, (dword)targetPair);
    baseHighHit =
        m_meshService->TraceModel((dword)&startPoint, (dword)&baseHighPoint, (dword)&hitScratch, (dword)&hitScratch,
                                  (dword)&hitScratch, (dword)&hitOut, 1, (dword)targetPair);
    baseLowHit =
        m_meshService->TraceModel((dword)&startPoint, (dword)&baseLowPoint, (dword)&hitScratch, (dword)&hitScratch,
                                  (dword)&hitScratch, (dword)&hitOut, 1, (dword)targetPair);
    lowHit = m_meshService->TraceModel((dword)&lowStart, (dword)&baseLowPoint, (dword)&hitScratch, (dword)&hitScratch,
                                       (dword)&hitScratch, (dword)&hitOut, 1, (dword)targetPair);

    if (rightHit > 1.0f || leftHit > 1.0f || baseHighHit > 1.0f || baseLowHit > 1.0f || lowHit > 1.0f)
    {
        m_meshService->RenderCoreItem(m_model->m_id);
        m_collisionTimer = 900;
    }
    else
    {
        m_collisionTimer -= delta;
        if ((int)m_collisionTimer <= 0)
            m_collisionTimer = 0;
    }
    if ((int)m_collisionTimer > 0)
        m_meshService->RenderCoreItem(m_model->m_id);
    return 1;
}

void ZOMBI::LoadActions(const char *filename)
{
    char actionNames[ZOMBI_ACTION_NAME_ROW_COUNT][ZOMBI_ACTION_NAME_TABLE_CAPACITY] = {"stand_atack",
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
    animFileName[0] = 0;
    animFilePath[0] = 0;
    memset(m_actions, 0, sizeof(m_actions));

    strncpy(modelFileName, filename, sizeof(modelFileName) - 1);
    modelFileName[sizeof(modelFileName) - 1] = 0;
    int pathLength = (int)strlen(modelFileName) + 1;
    int separatorIndex = pathLength - 1;
    if (modelFileName[separatorIndex] != '\\')
    {
        do
            --separatorIndex;
        while (separatorIndex >= 0 && modelFileName[separatorIndex] != '\\');
    }
    strncpy(animFilePath, &modelFileName[separatorIndex + 1], sizeof(animFilePath) - 1);
    animFilePath[sizeof(animFilePath) - 1] = 0;
    strcpy(modelFileName, animFilePath);

    if (m_idf.Open("RESOURCE\\WORLDS\\anim_types.idf"))
    {
        for (int recordIndex = 0; recordIndex < m_idf.m_recordCount; ++recordIndex)
        {
            const char *nameField = m_idf.FindField(recordIndex, "name");
            if (!nameField)
            {
                continue;
            }
            if (!_strcmpi(nameField, modelFileName))
            {
                const char *animFileField = m_idf.FindField(recordIndex, "anim_file");
                if (animFileField)
                {
                    _snprintf(animFilePath, sizeof(animFilePath), "RESOURCE\\WORLDS\\CHARACTERS\\%s", animFileField);
                    animFilePath[sizeof(animFilePath) - 1] = 0;
                    strncpy(animFileName, animFileField, sizeof(animFileName) - 1);
                    animFileName[sizeof(animFileName) - 1] = 0;
                }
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
        else if (animFilePath[0] && m_idf.Open(animFilePath))
        {
            int recordIndex = 0;
            while (recordIndex < m_idf.m_recordCount)
            {
                const char *nameField = m_idf.FindField(recordIndex, "name");
                if (!nameField)
                {
                    break;
                }
                if (strlen(nameField) == 1)
                {
                    break;
                }
                int actionIndex = 0;
                bool matched = false;
                while (actionIndex < ZOMBI_ACTION_NAME_ROW_COUNT)
                {
                    if (_strcmpi(nameField, actionNames[actionIndex]) == 0)
                    {
                        matched = true;
                        break;
                    }
                    if (_strcmpi(actionNames[actionIndex], "0") == 0)
                        break;
                    ++actionIndex;
                }
                if (!matched)
                {
                    ++recordIndex;
                    continue;
                }
                sscanf(nameField, "%23s", m_actions[actionIndex].name);
                const char *startField = m_idf.FindField(recordIndex, "start_action");
                if (startField)
                {
                    sscanf(startField, "%d", &m_actions[actionIndex].start_action);
                }
                const char *endField = m_idf.FindField(recordIndex, "end_action");
                if (endField)
                {
                    sscanf(endField, "%d", &m_actions[actionIndex].end_action);
                }
                const char *speedField = m_idf.FindField(recordIndex, "speed");
                if (speedField)
                {
                    sscanf(speedField, "%d", &m_actions[actionIndex].speed);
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
    _snprintf(fileName, sizeof(fileName), "RESOURCE\\WORLDS\\locations\\snd\\%s.snd", name);
    fileName[sizeof(fileName) - 1] = 0;
    FILE *soundFile = fopen(fileName, "r");
    if (!soundFile)
    {
        return;
    }
    char tokenFormat[16];
    _snprintf(tokenFormat, sizeof(tokenFormat), "%%%ds", ZOMBI_SOUND_NAME_CAPACITY - 1);
    tokenFormat[sizeof(tokenFormat) - 1] = 0;
    for (int slotIndex = 0; slotIndex < ZOMBI_SOUND_SLOT_COUNT; ++slotIndex)
    {
        if (fscanf(soundFile, tokenFormat, m_sndNames[slotIndex]) != 1)
        {
            m_sndNames[slotIndex][0] = 0;
        }
    }
    fclose(soundFile);
}
