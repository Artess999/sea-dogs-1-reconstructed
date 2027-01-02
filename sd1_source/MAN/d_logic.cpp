#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "MAN.h"

void MAN::Update(int delta)
{
    float projectedOffset;
    float probeRadius = 0.185f;
    if (m_isFakel2)
        probeRadius = 0.32f;

    unk_22EF4 = 100.0f;
    unk_22EF8 = 100.0f;
    m_avoidTurnLeft = 0;
    m_avoidTurnRight = 0;
    m_blockedByZombie = 0;
    m_zombieInFront = 0;
    unk_22E54 = 0.0f;
    unk_22E58 = 0.0f;
    unk_22E5C[0] = 0;
    unk_22E5C[1] = 0;
    unk_22E5C[2] = 0;
    unk_22E5C[3] = 0;
    unk_22E5C[4] = 0;
    unk_22E5C[5] = 0;
    unk_22E5C[6] = 0;
    unk_22E5C[7] = 0;

    int zombieId = (int)m_api->FindEntityByName("zombi", 0);
    while (zombieId >= 0)
    {
        GAME_ENTITY *zombie = (GAME_ENTITY *)m_api->GetEntity((dword)zombieId);
        if (zombie)
        {
            float valueZ;
            memcpy(&valueZ, &m_value[2], sizeof(float));
            const double &zombieZ = zombie->m_pos.z;
            const double &zombieX = zombie->m_pos.x;
            float dx = m_value[0] - zombieX;
            float dz = valueZ - zombieZ;
            float dist = sqrt(dz * dz + dx * dx);
            if (dist < 0.42f)
            {
                float offsetX = zombie->m_pos.x - m_value[0];
                float offsetZ = zombie->m_pos.z - m_value[2];
                double cosYaw = cos(m_value[4]);
                double sinYaw = sin(m_value[4]);
                projectedOffset = (float)(offsetX * sinYaw + offsetZ * cosYaw);
                float lateralOffset = offsetX * cosYaw - offsetZ * sinYaw;

                if (projectedOffset < 0.0f && m_moveSpeed <= 0.0f)
                {
                    m_moveSpeed = 0.0f;
                    m_walkBack = 0;
                    m_walkBackLatched = 0;
                }
                if (projectedOffset > 0.0f)
                {
                    if (fabs(lateralOffset) < 0.25)
                    {
                        if (m_moveSpeed > 0.0f)
                        {
                            m_blockedByZombie = 1;
                            unk_22E58 = 1.0f;
                            unk_22E54 = 1.0f;
                            m_zombieInFront = 1;
                            m_walkForward = 0;
                            m_runEnabled = 0;
                            m_moveSpeed = 0.0f;
                        }
                        srand((unsigned int)GetTickCount());
                        if (!unk_22D84)
                        {
                            unk_22D84 = rand() % 10 + 3;
                        }
                        if (m_forwardKeyDown)
                        {
                            m_api->Send_Message(MSG_ZOMBI_ALERT, (dword)zombieId, 0, 0);
                        }
                    }
                    else
                    {
                        if (lateralOffset < 0.0f)
                        {
                            m_avoidTurnRight = 1;
                            m_zombieInFront = 1;
                        }
                        if (lateralOffset > 0.0f)
                        {
                            m_avoidTurnLeft = 1;
                            m_zombieInFront = 1;
                        }
                    }
                }
            }
        }
        zombieId = (int)m_api->SelectNextEntity();
    }

    GAME_ENTITY *model = m_model;
    if (!model)
    {
        return;
    }
    double sinAngle = sin(model->m_dir.y);
    float originOffsetX = sinAngle * 0.091f;
    double cosAngle = cos(model->m_dir.y);
    projectedOffset = cosAngle * 0.091f;

    float probeAX = sin(model->m_dir.y + 2.0943952f) * probeRadius + model->m_pos.x + originOffsetX;
    m_probePositions[0] = probeAX;
    float probeY = model->m_pos.y + 0.3f;
    m_probePositions[1] = probeY;
    float probeAZ = (cos(model->m_dir.y + 2.0943952f) * probeRadius + projectedOffset) + model->m_pos.z;
    m_probePositions[2] = probeAZ;
    m_probePositions[10] = probeY;
    m_probePositions[4] = probeY;
    m_probePositions[13] = probeY;
    m_probePositions[16] = probeY;
    float probeBX = sin(model->m_dir.y - 1.5707964f - 0.52359879f) * probeRadius + model->m_pos.x + originOffsetX;
    m_probePositions[9] = probeBX;
    float probeBZ = (cos(model->m_dir.y - 1.5707964f - 0.52359879f) * probeRadius + projectedOffset) + model->m_pos.z;
    m_probePositions[11] = probeBZ;

    double probeForwardX = sinAngle * probeRadius;
    m_probePositions[3] = probeAX + probeForwardX;
    double probeForwardZ = cosAngle * probeRadius;
    m_probePositions[5] = probeAZ + probeForwardZ;
    m_probePositions[12] = probeBX + probeForwardX;
    m_probePositions[14] = probeBZ + probeForwardZ;
    m_probePositions[15] = m_value[0] + probeForwardX + originOffsetX;
    float baseZ = m_value[2];
    m_probePositions[17] = baseZ + projectedOffset + probeForwardZ;

    m_probePositions[18] = sin(model->m_dir.y + 3.1415927f) * (probeRadius + probeRadius) + m_value[0] + originOffsetX;
    float probeBackZ = cos(model->m_dir.y + 3.1415927f) * (probeRadius + probeRadius) + m_value[2];
    m_probePositions[20] = probeBackZ + projectedOffset;
    m_probePositions[19] = probeY;

    if (m_moveSpeed * 100.0f > 0.0f)
    {
        if (m_avoidTurnRight)
            model->m_dir.y += 0.062831856f;
        if (m_avoidTurnLeft)
            model->m_dir.y -= 0.062831856f;
    }
}

void MAN::CheckCollision()
{
    if (!m_model)
    {
        return;
    }
    float centerPos[3];
    float frontLeftHit, frontRightHit, xComponent;
    float slideX;
    float leftHit, centerHit;
    int steeredRight = 0;
    float rightHit;
    dword targetPair[2];
    float frontRightProbe[3];
    float leftProbe[3];
    float frontLeftProbe[3];
    float backProbe[3];
    float secondHitX;
    float forwardProbe[3];
    float rightProbe[3];
    int steeredLeft = 0;

    targetPair[1] = -1;
    targetPair[0] = m_collisionTargetId;

    centerPos[0] = m_model->m_pos.x;
    centerPos[1] = 0.3f;
    centerPos[2] = m_model->m_pos.z;

    forwardProbe[0] = sin(m_model->m_dir.y) * 0.2849999964237213 + centerPos[0];
    forwardProbe[1] = 0.3f;
    forwardProbe[2] = cos(m_model->m_dir.y) * 0.2849999964237213 + centerPos[2];

    backProbe[0] = centerPos[0] - sin(m_model->m_dir.y) * 0.2749999985098839;
    backProbe[1] = 0.3f;
    backProbe[2] = centerPos[2] - cos(m_model->m_dir.y) * 0.2749999985098839;

    rightProbe[0] = sin(1.5707964f + m_model->m_dir.y) * 0.375 + centerPos[0];
    rightProbe[1] = 0.3f;
    rightProbe[2] = cos(1.5707964f + m_model->m_dir.y) * 0.375 + centerPos[2];

    frontRightProbe[0] = sin(0.78539819f + m_model->m_dir.y) * 0.39499999955296516 + centerPos[0];
    frontRightProbe[1] = 0.3f;
    frontRightProbe[2] = cos(0.78539819f + m_model->m_dir.y) * 0.39499999955296516 + centerPos[2];

    leftProbe[0] = sin(m_model->m_dir.y - 1.5707964f) * 0.375 + centerPos[0];
    leftProbe[1] = 0.3f;
    leftProbe[2] = cos(m_model->m_dir.y - 1.5707964f) * 0.375 + centerPos[2];

    frontLeftProbe[0] = sin(m_model->m_dir.y - 0.78539819f) * 0.39499999955296516 + centerPos[0];
    frontLeftProbe[1] = 0.3f;
    frontLeftProbe[2] = cos(m_model->m_dir.y - 0.78539819f) * 0.39499999955296516 + centerPos[2];

    rightHit =
        m_meshService->TraceModel((dword)centerPos, (dword)rightProbe, (dword)&m_hitScratch, (dword)&m_hitScratch,
                                  (dword)&m_hitScratch, (dword)m_hitOut, 1, (dword)targetPair);
    frontRightHit =
        m_meshService->TraceModel((dword)centerPos, (dword)frontRightProbe, (dword)&m_hitScratch, (dword)&m_hitScratch,
                                  (dword)&m_hitScratch, (dword)m_hitOut, 1, (dword)targetPair);
    centerHit =
        m_meshService->TraceModel((dword)backProbe, (dword)forwardProbe, (dword)&m_hitScratch, (dword)&m_hitScratch,
                                  (dword)&m_hitScratch, (dword)m_hitOut, 1, (dword)targetPair);
    leftHit = m_meshService->TraceModel((dword)centerPos, (dword)leftProbe, (dword)&m_hitScratch, (dword)&m_hitScratch,
                                        (dword)&m_hitScratch, (dword)m_hitOut, 1, (dword)targetPair);
    frontLeftHit =
        m_meshService->TraceModel((dword)centerPos, (dword)frontLeftProbe, (dword)&m_hitScratch, (dword)&m_hitScratch,
                                  (dword)&m_hitScratch, (dword)m_hitOut, 1, (dword)targetPair);

    m_collisionBlocked = 0;

    if (centerHit <= 1.0f)
    {
        if (centerHit < 0.5f && m_moveSpeed < 0.0f)
        {
            m_moveSpeed = 0.0f;
            m_collisionBlocked = 1;
        }
        if (centerHit > 0.5f && m_moveSpeed > 0.0f)
        {
            m_moveSpeed = 0.0f;
            m_collisionBlocked = 1;
        }
    }

    if (frontRightHit <= 1.0f && frontLeftHit <= 1.0f)
    {
        m_moveSpeed = 0.0f;
        m_collisionBlocked = 1;
        steeredRight = 1;
        steeredLeft = 1;
    }
    int blockedSides = (rightHit <= 1.0f) + (frontRightHit <= 1.0f) + (leftHit <= 1.0f) + (frontLeftHit <= 1.0f);
    if (blockedSides > 2)
        m_moveSpeed = 0.0f;

    if (blockedSides == 1)
    {
        if (frontLeftHit <= 1.0f)
        {
            float slideAngle = 0.78539819f + m_model->m_dir.y;
            xComponent = sin(slideAngle) * 0.5;
            float zComponent = cos(slideAngle) * 0.5;
            float slideLength = sqrt(zComponent * zComponent + xComponent * xComponent);
            slideX = xComponent / slideLength;
            m_model->m_pos.x = slideX * m_moveSpeed * 0.6f + m_model->m_pos.x;
            m_model->m_pos.z = (float)(zComponent / slideLength) * m_moveSpeed * 0.6f + m_model->m_pos.z;
            if (m_moveSpeed > 0.0f)
                m_model->m_dir.y += 0.062831856f;
            steeredRight = 1;
        }
        if (frontRightHit <= 1.0f)
        {
            float slideAngle = m_model->m_dir.y - 0.78539819f;
            xComponent = sin(slideAngle) * 0.5;
            float zComponent = cos(slideAngle) * 0.5;
            float slideLength = sqrt(zComponent * zComponent + xComponent * xComponent);
            slideX = xComponent / slideLength;
            m_model->m_pos.x = slideX * m_moveSpeed * 0.6f + m_model->m_pos.x;
            m_model->m_pos.z = (float)(zComponent / slideLength) * m_moveSpeed * 0.6f + m_model->m_pos.z;
            if (m_moveSpeed > 0.0f)
                m_model->m_dir.y -= 0.062831856f;
            steeredLeft = 1;
        }
    }

    if (rightHit <= 1.0f && frontRightHit <= 1.0f)
    {
        float rightAngle = 1.5707964f + m_model->m_dir.y;
        float rightDist = rightHit * 0.375f;
        slideX = sin(rightAngle) * rightDist + centerPos[0];
        float frontRightAngle = 0.78539819f + m_model->m_dir.y;
        float frontRightDist = frontRightHit * 0.395f;
        secondHitX = sin(frontRightAngle) * frontRightDist + centerPos[0];
        xComponent = secondHitX - slideX;
        float zDelta =
            cos(frontRightAngle) * frontRightDist + centerPos[2] - (cos(rightAngle) * rightDist + centerPos[2]);
        float slideLength = sqrt(zDelta * zDelta + xComponent * xComponent);
        xComponent = xComponent / slideLength;
        m_model->m_pos.x = xComponent * m_moveSpeed + m_model->m_pos.x;
        m_model->m_pos.z = zDelta / slideLength * m_moveSpeed + m_model->m_pos.z;
        if (m_moveSpeed > 0.0f)
            m_model->m_dir.y -= 0.052359879f;
        steeredLeft = 1;
    }

    if (leftHit > 1.0f || frontLeftHit > 1.0f)
    {
        if (!steeredRight && !steeredLeft)
        {
            m_model->m_pos.x = sin(m_model->m_dir.y) * m_moveSpeed + m_model->m_pos.x;
            m_model->m_pos.z = cos(m_model->m_dir.y) * m_moveSpeed + m_model->m_pos.z;
        }
    }
    else
    {
        float leftAngle = m_model->m_dir.y - 1.5707964f;
        float leftDist = leftHit * 0.375f;
        slideX = sin(leftAngle) * leftDist + centerPos[0];
        float frontLeftAngle = m_model->m_dir.y - 0.78539819f;
        float frontLeftDist = frontLeftHit * 0.395f;
        secondHitX = sin(frontLeftAngle) * frontLeftDist + centerPos[0];
        slideX = secondHitX - slideX;
        float zDelta = cos(frontLeftAngle) * frontLeftDist + centerPos[2] - (cos(leftAngle) * leftDist + centerPos[2]);
        float slideLength = sqrt(zDelta * zDelta + slideX * slideX);
        slideX = slideX / slideLength;
        m_model->m_pos.x = slideX * m_moveSpeed + m_model->m_pos.x;
        m_model->m_pos.z = zDelta / slideLength * m_moveSpeed + m_model->m_pos.z;
        if (m_moveSpeed > 0.0f)
            m_model->m_dir.y += 0.052359879f;
    }
}

long MAN::Execute(dword delta)
{
    if (m_controlsLocked)
    {
        m_rotateLeftKey = 0;
        m_rotateRightKey = 0;
    }
    if (m_modelReady)
    {
        if (!m_model)
        {
            return 1;
        }
        m_walkForward = 0;
        if (m_forwardKeyDown)
            m_walkForward = 1;
        m_idleTime += delta;
        float soundPos[3];
        soundPos[0] = m_value[0];
        soundPos[1] = m_value[1];
        soundPos[2] = m_value[2];
        if (m_visible)
            m_model->m_flags |= 0x1000;
        else
            m_model->m_flags &= ~0x1000;
        dword stepPeriod = m_stepDelay + 40;
        m_updateTime += delta;
        m_accumulatedTime = m_stepRemainder + delta;
        m_stepPeriod = stepPeriod;
        m_stepRemainder = m_accumulatedTime % stepPeriod;

        dword stepCount = 0;
        if (m_accumulatedTime / stepPeriod > 0)
        {
            do
            {
                dword actionState = m_actionId;
                if (actionState == 54)
                    m_walkBack = 0;
                m_moveSpeed = 0.0f;
                if (actionState < 10)
                {
                    float scaledSpeed =
                        (float)m_actions[m_actionRing[(int)m_actionRingIndex]].speed * 0.00010000000474974513f;
                    m_moveSpeed = scaledSpeed * actionState;
                }
                if (actionState > 0x41 && actionState < 0x4B)
                {
                    float scaledSpeed =
                        (float)m_actions[m_actionRing[(int)m_actionRingIndex]].speed * 0.00010000000474974513f;
                    m_moveSpeed = scaledSpeed * (75 - actionState);
                }
                if (actionState >= 10 && actionState <= 30)
                    m_moveSpeed = (float)m_actions[m_actionRing[(int)m_actionRingIndex]].speed * 0.001f;
                if (m_actionRing[(int)m_actionRingIndex] == MAN_ACTION_STAND_ATTACK)
                    m_moveSpeed = 0.0f;
                if (m_actionRing[(int)m_actionRingIndex] == MAN_ACTION_STEP_FORWARD_ATTACK)
                    m_moveSpeed = (float)m_actions[MAN_ACTION_STEP_FORWARD_ATTACK].speed * 0.0005f;
                if (m_actionRing[(int)m_actionRingIndex] == MAN_ACTION_STEP_BACK_ATTACK)
                    m_moveSpeed = (float)(-m_actions[MAN_ACTION_STEP_BACK_ATTACK].speed) * 0.0005f;
                if (m_actionRing[(int)m_actionRingIndex] == MAN_ACTION_STAND_ATTACK)
                    m_moveSpeed = 0.0f;
                if (m_actionRing[(int)m_actionRingIndex] == MAN_ACTION_STEP_BACK_CALM)
                    m_moveSpeed = (float)(-m_actions[MAN_ACTION_STEP_BACK_CALM].speed) * 0.0005f;
                dword ringAction = m_actionRing[(int)m_actionRingIndex];
                if (ringAction < MAN_ACTION_START_RUN || ringAction > MAN_ACTION_END_RUN)
                {
                    if (ringAction == MAN_ACTION_RIGHT_ROT || ringAction == MAN_ACTION_LEFT_ROT)
                        m_stepDelay = 20;
                    else
                        m_stepDelay = 0;
                }
                else
                {
                    m_moveSpeed = (float)m_actions[ringAction].speed * 0.0012f;
                    m_stepDelay = 8;
                }

                Update((int)m_updateTime);
                if (m_walkBackLatched)
                    m_walkBack = 1;
                if (m_collisionBlocked)
                    m_walkForward = 0;

                if (m_walkForward)
                {
                    int ringIndex = (int)m_actionRingIndex;
                    switch (m_actionRing[ringIndex])
                    {
                        case MAN_ACTION_STAND_CALM:
                        case MAN_ACTION_DO_SOME_2:
                        case MAN_ACTION_DO_SOME_3:
                        case MAN_ACTION_HI_1:
                            m_actionId = m_actionEnd;
                            m_actionRing[(ringIndex + 1) % 15] = MAN_ACTION_START_WALK;
                            break;
                        case MAN_ACTION_START_WALK:
                        case MAN_ACTION_CIRCLE_WALK:
                            m_actionRing[(ringIndex + 1) % 15] = MAN_ACTION_CIRCLE_WALK;
                            break;
                        default:
                            m_actionRing[(ringIndex + 1) % 15] = MAN_ACTION_START_WALK;
                            break;
                    }

                    if (m_runEnabled)
                    {
                        switch (m_actionRing[(int)m_actionRingIndex])
                        {
                            case MAN_ACTION_START_WALK:
                            case MAN_ACTION_CIRCLE_WALK:
                                m_actionRing[((int)m_actionRingIndex + 1) % 15] = MAN_ACTION_START_RUN;
                                m_actionRing[((int)m_actionRingIndex + 2) % 15] = MAN_ACTION_CIRCLE_RUN;
                                break;
                            case MAN_ACTION_START_RUN:
                            case MAN_ACTION_CIRCLE_RUN:
                                m_actionRing[((int)m_actionRingIndex + 1) % 15] = MAN_ACTION_CIRCLE_RUN;
                                break;
                            default:
                                break;
                        }
                    }
                    if (!m_runEnabled)
                    {
                        int endRunIndex = (int)m_actionRingIndex;
                        dword ringActionValue = m_actionRing[endRunIndex];
                        if (ringActionValue >= MAN_ACTION_START_RUN)
                        {
                            if (ringActionValue > MAN_ACTION_CIRCLE_RUN)
                            {
                                if (ringActionValue == MAN_ACTION_END_RUN)
                                    m_actionRing[(endRunIndex + 1) % 15] = MAN_ACTION_CIRCLE_WALK;
                            }
                            else
                            {
                                m_actionRing[(endRunIndex + 1) % 15] = MAN_ACTION_END_RUN;
                            }
                        }
                    }

                    if (m_turnRight)
                        m_model->m_dir.y += 0.078539819f;
                    if (m_turnLeft)
                        m_model->m_dir.y -= 0.078539819f;
                }

                if (!m_walkForward)
                {
                    int ringIndex = (int)m_actionRingIndex;
                    switch (m_actionRing[ringIndex])
                    {
                        case MAN_ACTION_START_RUN:
                        case MAN_ACTION_CIRCLE_RUN:
                            m_actionRing[(ringIndex + 1) % 15] = MAN_ACTION_END_RUN;
                            break;
                        case MAN_ACTION_END_RUN:
                            m_actionRing[(ringIndex + 1) % 15] = MAN_ACTION_CIRCLE_WALK;
                            m_actionRing[((int)m_actionRingIndex + 2) % 15] = MAN_ACTION_FINISH_WALK;
                            break;
                        case MAN_ACTION_START_WALK:
                        case MAN_ACTION_CIRCLE_WALK:
                            m_actionRing[(ringIndex + 1) % 15] = MAN_ACTION_FINISH_WALK;
                            break;
                        case MAN_ACTION_STAND_CALM:
                        case MAN_ACTION_FINISH_WALK:
                        case MAN_ACTION_DO_SOME_2:
                        case MAN_ACTION_DO_SOME_3:
                        case MAN_ACTION_HI_1:
                        case MAN_ACTION_TALK_1:
                        case MAN_ACTION_TALK_2:
                        case MAN_ACTION_TALK_3:
                        case MAN_ACTION_TALK_4:
                            if (rand() % 70)
                                m_actionRing[((int)m_actionRingIndex + 1) % 15] = MAN_ACTION_TALK_3;
                            else
                                m_actionRing[((int)m_actionRingIndex + 1) % 15] = MAN_ACTION_DO_SOME_2;
                            break;
                    }

                    if (m_walkBack)
                    {
                        int currentRingIndex = (int)m_actionRingIndex;
                        switch (m_actionRing[currentRingIndex])
                        {
                            case MAN_ACTION_STAND_CALM:
                            case MAN_ACTION_DO_SOME_2:
                            case MAN_ACTION_DO_SOME_3:
                            case MAN_ACTION_HI_1:
                            case MAN_ACTION_TALK_1:
                            case MAN_ACTION_TALK_2:
                            case MAN_ACTION_TALK_3:
                            case MAN_ACTION_TALK_4:
                                m_actionRing[(currentRingIndex + 1) % 15] = MAN_ACTION_STEP_BACK_CALM;
                                break;
                            default:
                                break;
                        }
                    }
                }

                int ringIndex = (int)m_actionRingIndex;
                dword ringState = m_actionRing[ringIndex];
                if (ringState == MAN_ACTION_STAND_CALM || ringState == MAN_ACTION_HI_1
                    || ringState == MAN_ACTION_TURN_LEFT_CALM || ringState == MAN_ACTION_TURN_RIGHT_CALM)
                {
                    if (m_turnRight)
                    {
                        m_actionRing[(ringIndex + 1) % 15] = MAN_ACTION_TURN_RIGHT_CALM;
                        m_actionRing[((int)m_actionRingIndex + 2) % 15] = MAN_ACTION_HI_1;
                    }
                    if (m_turnLeft)
                    {
                        m_actionRing[((int)m_actionRingIndex + 1) % 15] = MAN_ACTION_TURN_LEFT_CALM;
                        m_actionRing[((int)m_actionRingIndex + 2) % 15] = MAN_ACTION_HI_1;
                    }
                }

                int currentRingIndex = (int)m_actionRingIndex;
                dword currentRingState = m_actionRing[currentRingIndex];
                if (m_actionRing[currentRingIndex] == MAN_ACTION_TURN_RIGHT_CALM)
                    m_model->m_dir.y += 0.052359879f;
                if (m_actionRing[currentRingIndex] == MAN_ACTION_TURN_LEFT_CALM)
                    m_model->m_dir.y -= 0.052359879f;
                if (m_scriptedRotation)
                {
                    if (currentRingState != MAN_ACTION_OPEN_DOOR)
                        m_actionId = m_actionEnd;
                    m_actionRing[(currentRingIndex + 1) % 15] = MAN_ACTION_OPEN_DOOR;
                }
                if (m_autoTurnLeft)
                {
                    m_moveSpeed = 0.0f;
                    if (m_actionRing[(int)m_actionRingIndex] != MAN_ACTION_LEFT_ROT)
                    {
                        m_actionId = m_actionEnd;
                        m_actionRing[((int)m_actionRingIndex + 1) % 15] = MAN_ACTION_LEFT_ROT;
                    }
                }
                else if (m_moveSpeed * 100.0f == 0.0f)
                {
                    if (m_rotateLeftKey)
                    {
                        int turnIndex = (int)m_actionRingIndex;
                        if (m_actionRing[turnIndex] != MAN_ACTION_LEFT_ROT)
                        {
                            m_actionId = m_actionEnd;
                            m_actionRing[(turnIndex + 1) % 15] = MAN_ACTION_LEFT_ROT;
                        }
                    }
                    if (m_rotateRightKey)
                    {
                        int turnIndex = (int)m_actionRingIndex;
                        if (m_actionRing[turnIndex] != MAN_ACTION_RIGHT_ROT)
                        {
                            m_actionId = m_actionEnd;
                            m_actionRing[(turnIndex + 1) % 15] = MAN_ACTION_RIGHT_ROT;
                        }
                    }
                }

                if (m_actionId == m_actionEnd)
                {
                    int nextRingIndex = (int)m_actionRingIndex;
                    m_turnLeft = 0;
                    m_turnRight = 0;
                    m_actionRing[nextRingIndex] = MAN_ACTION_HI_1;
                    char nextIndex = (char)(m_actionRingIndex + 1) % 15;
                    m_actionRingIndex = nextIndex;
                    m_actionId = (dword)m_actions[m_actionRing[(int)nextIndex]].start_action;
                    m_actionEnd = (dword)m_actions[m_actionRing[(int)nextIndex]].end_action;
                    if ((int)m_remainingActions > 0)
                        --m_remainingActions;
                    if ((int)m_actionNotifyTargetId > 0)
                        m_api->Send_Message(MSG_CHARACTER_ACTION_CHANGED, m_actionNotifyTargetId, 0, "l",
                                            m_actionRing[(int)nextIndex]);
                }

                if (m_moveSpeed * 100.0f > 2.0f)
                    m_api->Send_Message(MSG_CAM_TWN_SET_MAN_POSITION, m_api->FindEntityByName("cam_city", 0), 0, "ff",
                                        m_value[0], m_value[2]);

                dword action = m_actionId;
                if (action < 0xF1 || action > 0x203)
                {
                    if ((int)m_sab2Count > 0)
                    {
                        for (int segmentIndex = 0; segmentIndex < (int)m_sab2Count; ++segmentIndex)
                            m_sab2[segmentIndex]->m_flags |= 2;
                    }
                    if ((int)m_sab1Count > 0)
                    {
                        for (int segmentIndex = 0; segmentIndex < (int)m_sab1Count; ++segmentIndex)
                            m_sab1[segmentIndex]->m_flags &= ~2;
                    }
                }
                else
                {
                    if ((int)m_sab1Count > 0)
                    {
                        for (int segmentIndex = 0; segmentIndex < (int)m_sab1Count; ++segmentIndex)
                            m_sab1[segmentIndex]->m_flags |= 2;
                    }
                    if ((int)m_sab2Count > 0)
                    {
                        for (int segmentIndex = 0; segmentIndex < (int)m_sab2Count; ++segmentIndex)
                            m_sab2[segmentIndex]->m_flags &= ~2;
                    }
                }

                m_animationHandle = m_modelHandle;
                switch (action)
                {
                    case 12:
                    case 32:
                    case 49:
                    case 66:
                    case 128:
                    case 134:
                        m_soundService->PlaySoundByName(m_sndNames[1], (dword)soundPos, 0);
                        break;
                    case 22:
                    case 41:
                    case 57:
                    case 73:
                    case 117:
                        m_soundService->PlaySoundByName(m_sndNames[0], (dword)soundPos, 0);
                        break;
                    default:
                        break;
                }

                if (m_scriptedRotation)
                    m_model->m_dir.y += m_rotationStep;

                if (m_actionId == m_actions[MAN_ACTION_OPEN_DOOR].end_action - 2)
                    m_api->Send_Message(MSG_LAND_SECTOR_ACTION_FINISHED, m_api->FindEntityByName("land_sector", 0), 0,
                                        "l", 0);

                if (m_actions[m_actionRing[(int)m_actionRingIndex]].start_action
                    == m_actions[m_actionRing[(int)m_actionRingIndex]].end_action)
                    m_meshService->ComputeAnimation(m_animationHandle, (float)m_actionId);

                dword currentAction = m_actionId;
                if ((currentAction == 220 || currentAction == 235 || currentAction == 250 || currentAction == 265)
                    && m_actionRing[(int)m_actionRingIndex] == m_actionRing[(int)m_actionRingIndex + 1]
                    && GetAsyncKeyState(VK_SHIFT) != 0)
                {
                    m_meshService->ComputeAnimation(m_animationHandle, (float)m_actionId);
                }
                else
                {
                    dword actionIndex = m_actionRing[(int)m_actionRingIndex];
                    if (m_actions[actionIndex].start_action < m_actions[actionIndex].end_action)
                    {
                        if (m_actionId == 334)
                        {
                            m_meshService->ComputeAnimation(m_animationHandle, 334.0f);
                            m_api->Send_Message(MSG_MAN_ACTION_EVENT, m_actionNotifyTargetId, 0, "lb",
                                                m_actionEventParam, (int)m_actionEventFlag);
                        }
                        else
                        {
                            float currentActionFrame = (float)m_actionId;
                            m_actionId = m_actionId + 1;
                            m_meshService->ComputeAnimation(m_animationHandle, currentActionFrame);
                        }
                    }
                    dword reverseActionIndex = m_actionRing[(int)m_actionRingIndex];
                    if (m_actions[reverseActionIndex].start_action > m_actions[reverseActionIndex].end_action)
                    {
                        float reverseActionFrame = (float)m_actionId;
                        m_actionId = m_actionId - 1;
                        m_meshService->ComputeAnimation(m_animationHandle, reverseActionFrame);
                    }
                }

                if (fabs(m_moveSpeed * 100.0f) > 0.0)
                    unk_E4 = 100.0f;

                CheckCollision();

                float previousValue = unk_22EF4;
                m_autoTurnLeft = 0;
                if (previousValue > 0.6f && unk_22EF4 <= 1.0f && unk_22EF8 <= 1.0f && m_moveSpeed > 0.0f)
                    m_autoTurnLeft = 1;

                GAME_ENTITY *model = m_model;
                m_value[0] = model->m_pos.x;
                m_value[1] = model->m_pos.y;
                m_value[2] = model->m_pos.z;
                m_value[4] = m_angleOffset + model->m_dir.y;
                m_cachedX = model->m_pos.x;
                m_cachedZ = model->m_pos.z;
                m_cachedAngle = model->m_dir.y;
                ++stepCount;
            } while (stepCount < m_accumulatedTime / m_stepPeriod);
        }
        if (m_accumulatedTime > m_stepPeriod)
            m_accumulatedTime = 0;
        m_accumulatedTime = 0;
    }
    return 1;
}

void MAN::LoadActions(const char *filename)
{
    char actionNames[MAN_ACTION_NAME_ROW_COUNT][MAN_ACTION_NAME_TABLE_CAPACITY] = {"stand_atack",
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

    memset(m_actions, 0, sizeof(m_actions));
    if (m_idf.Open(filename))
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
            while (actionIndex < MAN_ACTION_NAME_ROW_COUNT)
            {
                if (strcmp(nameField, actionNames[actionIndex]) == 0)
                {
                    matched = true;
                    break;
                }
                if (strcmp(actionNames[actionIndex], "0") == 0)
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

void MAN::LoadSnd(const char *name)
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
    _snprintf(tokenFormat, sizeof(tokenFormat), "%%%ds", MAN_SOUND_NAME_CAPACITY - 1);
    tokenFormat[sizeof(tokenFormat) - 1] = 0;
    for (int slotIndex = 0; slotIndex < MAN_SOUND_SLOT_COUNT; ++slotIndex)
    {
        if (fscanf(soundFile, tokenFormat, m_sndNames[slotIndex]) != 1)
        {
            m_sndNames[slotIndex][0] = 0;
        }
    }
    fclose(soundFile);
}
