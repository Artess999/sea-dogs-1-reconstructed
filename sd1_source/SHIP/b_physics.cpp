#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "SHIP.h"

// 0x10001160: SHIP::Update(SHIP_STATE *state, CVECTOR *wind, float dtime)
int SHIP::Update(SHIP_STATE *state, CVECTOR *wind, float dtime)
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
        float impulseSum;
        int xIndex;
        CVECTOR waveTorque;
        float hullExtent;
        float avgSurfaceHeight;
        float lateralForce;
        float verticalLift;
        float thrustForce;
        float waveMultiplier;
        SEA_API *seaInterface;
        float worldPointZ;
        float wavePointY;
        float xCellOffset;
        int zIndex;
        float worldPointX;
        float cellStepZ;
        float relativeHeight;

        seaInterface = (SEA_API *)m_api->GetEntity(m_api->FindEntityByName(g_strEntityTypeSea, 0));
        if (!seaInterface)
            return;

        hullExtent = 0.0070000002f / (m_box.z * m_box.y * m_box.x) * 0.71428573f;
        waveTorque.x = 0.0f;
        waveTorque.y = 0.0f;
        waveTorque.z = 0.0f;
        avgSurfaceHeight = 0.0f;

        for (xIndex = 0; xIndex < 11; ++xIndex)
        {
            xCellOffset = (float)xIndex * m_box.x * 0.1f - m_box.x * 0.5f;
            for (zIndex = 0; zIndex < 11; ++zIndex)
            {
                cellStepZ = (float)zIndex * m_box.z * 0.1f - m_box.z * 0.5f;
                worldPointX = cellStepZ * m_matrix.m20 + xCellOffset * m_matrix.m00 + m_state.m_pos.x;
                wavePointY = cellStepZ * m_matrix.m21 + xCellOffset * m_matrix.m01 + m_state.m_pos.y;
                worldPointZ = cellStepZ * m_matrix.m22 + xCellOffset * m_matrix.m02 + m_state.m_pos.z;
                relativeHeight =
                    (float)(seaInterface->WaveHeight(worldPointX, worldPointZ) - wavePointY - m_waveOffset);
                if (m_box.y * 0.5f < relativeHeight)
                    relativeHeight = m_box.y * 1.5f;
                if (m_box.y * -0.5f > relativeHeight)
                    relativeHeight = m_box.y * -1.5f;
                avgSurfaceHeight = relativeHeight + avgSurfaceHeight;
                waveTorque.x = waveTorque.x - relativeHeight * cellStepZ;
                waveTorque.z = relativeHeight * xCellOffset + waveTorque.z;
            }
        }

        avgSurfaceHeight = avgSurfaceHeight * 0.0082644625f;
        lateralForce = avgSurfaceHeight * m_matrix.m10 * 0.1f;
        verticalLift = avgSurfaceHeight * m_matrix.m11;
        thrustForce = avgSurfaceHeight * m_matrix.m12 * 0.1f;

        impulseSum = verticalLift + m_waveDamping.y;
        m_state.m_speed.y = impulseSum + m_state.m_speed.y;
        m_waveDamping.y = m_state.m_speed.y * -0.15000001f;
        m_state.m_pos.y = m_state.m_speed.y * ftime + m_state.m_pos.y;
        if (m_state.m_speed.y < 0.0f)
        {
            lateralForce = lateralForce * -0.1f;
            thrustForce = thrustForce * -0.1f;
        }

        impulseSum = lateralForce * 10.0f + m_waveDamping.x;
        m_waveDrift.x = impulseSum + m_waveDrift.x;
        m_waveDamping.x = m_waveDrift.x * -0.1f;
        m_state.m_pos.x = m_waveDrift.x * ftime + m_state.m_pos.x;

        impulseSum = thrustForce * 10.0f + m_waveDamping.z;
        m_waveDrift.z = impulseSum + m_waveDrift.z;
        m_waveDamping.z = m_waveDrift.z * -0.1f;
        m_state.m_pos.z = m_waveDrift.z * ftime + m_state.m_pos.z;

        hullExtent = (float)sqrt((float)~m_box);
        waveMultiplier = 0.5f - (hullExtent - 0.15409f) * 0.28237516f;
        impulseSum = waveMultiplier * waveTorque.x + m_waveAngularDamping.x;
        m_state.m_angSpeed.x = impulseSum + m_state.m_angSpeed.x;
        waveMultiplier = (m_box.z - 0.142359f) * 0.69566083f + 0.2f;
        m_waveAngularDamping.x = -(m_state.m_angSpeed.x * waveMultiplier);
        m_state.m_ang.x = m_state.m_angSpeed.x * ftime + m_state.m_ang.x;

        waveMultiplier = 5.4000001f - (hullExtent - 0.15409f) * 3.0510149f;
        impulseSum = waveMultiplier * waveTorque.z + m_waveAngularDamping.z;
        m_state.m_angSpeed.z = impulseSum + m_state.m_angSpeed.z;
        waveMultiplier = (m_box.x - 0.037032001f) * 3.0909405f + 0.02f;
        m_waveAngularDamping.z = -(m_state.m_angSpeed.z * waveMultiplier);
        m_state.m_ang.z = m_state.m_angSpeed.z * ftime + m_state.m_ang.z;

        if (fabs(m_state.m_angSpeed.x) > 1.0 || fabs(m_state.m_angSpeed.z) > 1.0)
        {
            m_waveAngularDamping = CVECTOR(0.0f);
            m_state.m_angSpeed = CVECTOR(0.0f);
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
