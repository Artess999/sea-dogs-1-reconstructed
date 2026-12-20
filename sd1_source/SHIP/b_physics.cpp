#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "SHIP.h"

// 0x10001160: SHIP::Update(SHIP_STATE *state, CVECTOR *wind, float dtime)
int SHIP::UpdateState(SHIP_STATE *state, CVECTOR *wind, float dtime)
{
    try
    {
        float windFactor = 1.0f;
        PLAYER *player = m_player;
        if (player)
        {
            windFactor = player->m_ship.m_crewRatio;
            if (windFactor < 0.0f)
                windFactor = 0.0f;
            else if (windFactor > 0.5f)
                windFactor = 0.5f;
            windFactor = windFactor * 1.2f + 0.40000001f;
            int stat = player->GetStat(0);
            windFactor = (float)stat * windFactor;
            windFactor = windFactor * 0.088888891f + 0.2f;
        }

        state->m_timeAccum = dtime + state->m_timeAccum;

        float cosY = (float)cos((double)state->m_ang.y);
        float sinY = (float)sin((double)state->m_ang.y);
        float cosX = (float)cos((double)state->m_ang.x);
        float sinX = (float)sin((double)state->m_ang.x);
        float cosZ = (float)cos((double)state->m_ang.z);
        float sinZ = (float)sin((double)state->m_ang.z);

        float worldXX = sinZ * sinX * sinY + cosZ * cosY;
        float worldXY = cosZ * sinX * sinY - sinZ * cosY;
        float worldXZ = cosX * sinY;
        float worldYX = sinZ * cosX;
        float worldYY = cosZ * cosX;
        float worldYZ = -sinX;
        float worldZX = sinZ * sinX * cosY - cosZ * sinY;
        float worldZY = cosZ * sinX * cosY + sinZ * sinY;
        float worldZZ = cosX * cosY;

        float windLen = (float)sqrt(wind->x * wind->x + wind->y * wind->y + wind->z * wind->z);
        float windNormInputX = wind->x / windLen;
        float windNormInputY = wind->y / windLen;
        float windNormInputZ = wind->z / windLen;
        CVECTOR windNorm(windNormInputX, windNormInputY, windNormInputZ);
        float windX = windNorm.x;
        float windY = windNorm.y;
        float windZ = windNorm.z;

        float axisLen = (float)sqrt(worldZZ * worldZZ + worldYZ * worldYZ + worldXZ * worldXZ);
        float axisX = worldXZ / axisLen;
        float axisY = worldYZ / axisLen;
        float axisZ = worldZZ / axisLen;
        CVECTOR axis(axisX, axisY, axisZ);
        float axisCopyX = axis.x;
        float axisCopyY = axis.y;
        float axisCopyZ = axis.z;

        float dot = windZ * axisCopyZ + windY * axisCopyY + windX * axisCopyX;
        if (dot > 1.0f)
            dot = 1.0f;
        else if (dot < -1.0f)
            dot = -1.0f;
        float angle = (float)acos((double)dot);

        float windSpeed = (float)sqrt(wind->x * wind->x + wind->y * wind->y + wind->z * wind->z);
        float halfCos = (float)cos((double)(angle * 0.5f));
        float lateralWindForce = ((1.0 - halfCos) * halfCos + 0.4000000059604645)
                                 * (windSpeed * state->m_windForceScale) * state->m_sailState;

        float windSideDot = windNorm.x * m_matrix.m00 + windNorm.y * m_matrix.m01 + windNorm.z * m_matrix.m02;
        if (windSideDot < 0.0)
            lateralWindForce = -lateralWindForce;

        float forwardWindForce =
            (halfCos * halfCos + 0.4000000059604645) * (windSpeed * state->m_windForceScale) * state->m_sailState;

        float forceX = -(state->m_turnDrag * state->m_speed.x);
        float forceZ = -(state->m_speed.z * state->m_forwardDrag);
        forceZ += forwardWindForce;
        forceX += lateralWindForce;

        float windScale = windFactor * 0.30000001f;
        float scaledForceZ = forceZ * windScale;
        float scaledForceX = forceX * windScale;
        float mass = state->m_mass;
        float accelerationZ = scaledForceZ / mass;
        float accelerationY = 0.0f / mass;
        float accelerationX = scaledForceX / mass;

        state->m_speed.x = accelerationX + state->m_speed.x;
        state->m_speed.y = accelerationY + state->m_speed.y;
        state->m_speed.z = accelerationZ + state->m_speed.z;

        float stepZ = dtime * state->m_speed.z;
        float stepY = dtime * state->m_speed.y;
        float stepX = dtime * state->m_speed.x;

        state->m_pos.x = stepZ * worldXZ + stepY * worldXY + stepX * worldXX + state->m_pos.x;
        state->m_pos.y = stepZ * worldYZ + stepY * worldYY + stepX * worldYX + state->m_pos.y;
        state->m_pos.z = stepZ * worldZZ + stepY * worldZY + stepX * worldZX + state->m_pos.z;

        float windSteerTorque = state->m_steer * state->m_windForceScale * windSpeed * 0.5f;
        float angularDragTorque = state->m_angSpeed.y * state->m_turnDrag * -0.039999999f;
        float sailLevelFactor = 1.0f;
        int sailLevel = state->m_sailLevel;
        if (sailLevel == 1)
            sailLevelFactor = 1.4f;
        else if (sailLevel == 2)
            sailLevelFactor = 0.60000002f;
        float newAngSpeedY =
            (angularDragTorque + windSteerTorque) * sailLevelFactor * windFactor / state->m_mass + state->m_angSpeed.y;
        state->m_angSpeed.y = newAngSpeedY;
        state->m_ang.y = newAngSpeedY * dtime + state->m_ang.y;
        state->m_angSpeed.z = newAngSpeedY * 0.80000001f;
        return sailLevel;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)"SHIP::Update(SHIP_STATE *state, CVECTOR *wind, float dtime)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"SHIP::Update(SHIP_STATE *state, CVECTOR *wind, float dtime)");
        throw;
    }
}

// 0x10001990: SHIP::WaveMotion(float ftime)
void SHIP::WaveMotion(float ftime)
{
    try
    {
        int unusedZero0;
        int unusedZero1;
        int unusedZero2;
        int unusedZero3;
        float cellOffsetZ;
        float relativeWaveHeight;
        float gridStepX;
        int sampleRowIndex;
        float worldSampleX;
        float worldSampleY;
        float worldSampleZ;
        float meanSurfaceHeight;
        float lateralForceAmount;
        float waveHeaveForceY;
        float longitudinalForce;
        float waveFactor;
        SHIP_SEA *seaService;
        float rollTorqueValue;
        int zeroScratch;
        float torqueZAxisMoment;
        float boxExtent;
        int gridXCounter;
        float workImpulseSum;

        dword seaId = m_api->FindEntityByName(g_strEntityTypeSea, 0);
        seaService = (SHIP_SEA *)(dword)m_api->GetEntity(seaId);
        if (seaService)
        {
            // boxExtent first holds the inverse-volume wave scale, then the box diagonal.
            boxExtent = 0.0070000002f / (m_boxZ * m_boxY * m_boxX) * 0.71428573f;
            rollTorqueValue = 0.0f;
            zeroScratch = 0;
            torqueZAxisMoment = 0.0f;
            meanSurfaceHeight = 0.0f;
            for (gridXCounter = 0; gridXCounter < 11; ++gridXCounter)
            {
                gridStepX = (float)gridXCounter * m_boxX * 0.1f - m_boxX * 0.5f;
                for (int zRowLoop = 0;; ++zRowLoop)
                {
                    sampleRowIndex = zRowLoop;
                    if (zRowLoop >= 11)
                        break;
                    cellOffsetZ = (float)sampleRowIndex * m_boxZ * 0.1f - m_boxZ * 0.5f;
                    worldSampleX = cellOffsetZ * m_matrix.m20 + gridStepX * m_matrix.m00 + m_state.m_pos.x;
                    worldSampleY = cellOffsetZ * m_matrix.m21 + gridStepX * m_matrix.m01 + m_state.m_pos.y;
                    worldSampleZ = cellOffsetZ * m_matrix.m22 + gridStepX * m_matrix.m02 + m_state.m_pos.z;
                    relativeWaveHeight =
                        (float)(seaService->WaveXZ(worldSampleX, worldSampleZ) - worldSampleY - m_waveOffset);
                    if (m_boxY * 0.5f < relativeWaveHeight)
                        relativeWaveHeight = m_boxY * 1.5f;
                    if (m_boxY * -0.5f > relativeWaveHeight)
                        relativeWaveHeight = m_boxY * -1.5f;
                    meanSurfaceHeight = relativeWaveHeight + meanSurfaceHeight;
                    rollTorqueValue = rollTorqueValue - relativeWaveHeight * cellOffsetZ;
                    torqueZAxisMoment = relativeWaveHeight * gridStepX + torqueZAxisMoment;
                }
            }
            meanSurfaceHeight = meanSurfaceHeight * 0.0082644625f;
            lateralForceAmount = meanSurfaceHeight * m_matrix.m10 * 0.1f;
            waveHeaveForceY = meanSurfaceHeight * m_matrix.m11;
            longitudinalForce = meanSurfaceHeight * m_matrix.m12 * 0.1f;
            workImpulseSum = waveHeaveForceY + m_waveDamping.y;
            float newSpeedY = workImpulseSum + m_state.m_speed.y;
            m_state.m_speed.y = newSpeedY;
            m_waveDamping.y = newSpeedY * -0.15000001f;
            m_state.m_pos.y = newSpeedY * ftime + m_state.m_pos.y;
            if (newSpeedY < 0.0f)
            {
                lateralForceAmount = lateralForceAmount * -0.1f;
                longitudinalForce = longitudinalForce * -0.1f;
            }
            float lateralXDrive = lateralForceAmount * 10.0f + m_waveDamping.x;
            workImpulseSum = lateralXDrive;
            float waveXDriftVelocity = lateralXDrive + m_waveDrift.x;
            m_waveDrift.x = waveXDriftVelocity;
            m_waveDamping.x = waveXDriftVelocity * -0.1f;
            m_state.m_pos.x = waveXDriftVelocity * ftime + m_state.m_pos.x;
            float zForwardDrive = longitudinalForce * 10.0f + m_waveDamping.z;
            workImpulseSum = zForwardDrive;
            float zWaveVelocity = zForwardDrive + m_waveDrift.z;
            m_waveDrift.z = zWaveVelocity;
            m_waveDamping.z = zWaveVelocity * -0.1f;
            m_state.m_pos.z = zWaveVelocity * ftime + m_state.m_pos.z;
            boxExtent = (float)sqrt(m_boxX * m_boxX + m_boxY * m_boxY + m_boxZ * m_boxZ);
            float sizeReferenceOffset = boxExtent - 0.15409f;
            waveFactor = 0.5f - sizeReferenceOffset * 0.28237516f;
            workImpulseSum = waveFactor * rollTorqueValue + m_waveAngularDamping.x;
            float newRollSpeedValue = workImpulseSum + m_state.m_angSpeed.x;
            m_state.m_angSpeed.x = newRollSpeedValue;
            waveFactor = (m_boxZ - 0.142359f) * 0.69566083f + 0.2f;
            m_waveAngularDamping.x = -(newRollSpeedValue * waveFactor);
            m_state.m_ang.x = newRollSpeedValue * ftime + m_state.m_ang.x;
            float pitchTorqueGain = 5.4000001f - sizeReferenceOffset * 3.0510149f;
            waveFactor = pitchTorqueGain;
            float zTorqueImpulse = pitchTorqueGain * torqueZAxisMoment + m_waveAngularDamping.z;
            workImpulseSum = zTorqueImpulse;
            float newAngSpeedZ = zTorqueImpulse + m_state.m_angSpeed.z;
            m_state.m_angSpeed.z = newAngSpeedZ;
            waveFactor = (m_boxX - 0.037032001f) * 3.0909405f + 0.02f;
            m_waveAngularDamping.z = -(newAngSpeedZ * waveFactor);
            m_state.m_ang.z = newAngSpeedZ * ftime + m_state.m_ang.z;
            if (fabs(m_state.m_angSpeed.x) > 1.0 || fabs(newAngSpeedZ) > 1.0)
            {
                unusedZero0 = 0;
                unusedZero1 = 0;
                m_waveAngularDamping.x = 0.0f;
                m_waveAngularDamping.y = 0.0f;
                m_waveAngularDamping.z = 0.0f;
                unusedZero2 = 0;
                unusedZero3 = 0;
                m_state.m_angSpeed.x = 0.0f;
                m_state.m_angSpeed.y = 0.0f;
                m_state.m_angSpeed.z = 0.0f;
            }
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)"SHIP::WaveMotion(float ftime)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"SHIP::WaveMotion(float ftime)");
        throw;
    }
}
