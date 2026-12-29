#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
/* VC6 lays the CVECTOR(float) temporary fields out in reverse slot order here. */
#define CVECTOR_FLOAT_REVERSE
/* Update's reference instantiation uses const-ref dot operands and these normalize locals. */
#define CVECTOR_CONST_REF_DOT
#define CVECTOR_UPDATE_NORMALIZE_LOCALS
#include "SHIP.h"
#include "sea_entity.h"

static const char g_traceShipUpdate[] = "SHIP::Update(SHIP_STATE *state, CVECTOR *wind, float dtime)";
static const char g_traceShipWaveMotion[] = "SHIP::WaveMotion(float ftime)";

static inline float ShipVectorLength(const CVECTOR *vec)
{
    return (float)sqrt(vec->x * vec->x + vec->y * vec->y + vec->z * vec->z);
}

static inline CVECTOR ShipUnitVector(const CVECTOR *vec)
{
    float length = (float)sqrt(vec->x * vec->x + vec->y * vec->y + vec->z * vec->z);
    CVECTOR result;
    result = CVECTOR(vec->x / length, vec->y / length, vec->z / length);
    return result;
}

static inline CVECTOR ShipNormalize(const CVECTOR &v)
{
    return !v;
}

// 0x10001160: SHIP::Update(SHIP_STATE *state, CVECTOR *wind, float dtime)
int SHIP::Update(SHIP_STATE *state, CVECTOR *wind, float dtime)
{
    try
    {
        float windVal = 1.0f;
        if (m_owner)
        {
            windVal = m_owner->m_ship.m_crewRatio;
            if (windVal < 0.0f)
                windVal = 0.0f;
            else if (windVal > 0.5f)
                windVal = 0.5f;
            windVal = windVal * 1.2f + 0.40000001f;
            windVal = (float)m_owner->GetStat(0) * windVal;
            windVal = windVal * 0.088888891f + 0.2f;
        }

        state->m_timeAccum = dtime + state->m_timeAccum;

        float cosPitch = (float)cos((double)state->m_ang.y);
        float sinAngleY = (float)sin((double)state->m_ang.y);
        float cosRollAngle = (float)cos((double)state->m_ang.x);
        float sinX = (float)sin((double)state->m_ang.x);
        float cosAngleZ = (float)cos((double)state->m_ang.z);
        float sinZ = (float)sin((double)state->m_ang.z);

        float worldXX = sinZ * sinX * sinAngleY + cosAngleZ * cosPitch;
        float worldXY = cosAngleZ * sinX * sinAngleY - sinZ * cosPitch;
        float shipXZ = cosRollAngle * sinAngleY;
        float rotRowYX = sinZ * cosRollAngle;
        float formYY = cosAngleZ * cosRollAngle;
        float matrixYZ = -sinX;
        float matZX = sinZ * sinX * cosPitch - cosAngleZ * sinAngleY;
        float orientationZY = cosAngleZ * sinX * cosPitch + sinZ * sinAngleY;
        float rotRowZZ = cosRollAngle * cosPitch;

        CVECTOR forwardAxis = CVECTOR(shipXZ, matrixYZ, rotRowZZ);
        float windDot = ShipNormalize(forwardAxis) | ShipNormalize(*wind);
        if (windDot > 1.0f)
            windDot = 1.0f;
        else if (windDot < -1.0f)
            windDot = -1.0f;
        float forceAngle = (float)acos((double)windDot);

        CVECTOR windForce;
        windForce.x = ((1.0 - cos(forceAngle * 0.5f)) * cos(forceAngle * 0.5f) + 0.4000000059604645)
                      * (ShipVectorLength(wind) * state->m_windForceScale) * state->m_sailState;

        if ((ShipUnitVector(wind) | CVECTOR(m_matrix.m00, m_matrix.m01, m_matrix.m02)) < 0.0)
            windForce.x = -windForce.x;

        windForce.y = 0.0f;
        windForce.z = (float)(cos(forceAngle * 0.5f) * cos(forceAngle * 0.5f) + 0.4000000059604645)
                      * (ShipVectorLength(wind) * state->m_windForceScale) * state->m_sailState;

        CVECTOR hullDrag;
        hullDrag.x = -(state->m_turnDrag * state->m_speed.x);
        hullDrag.y = 0.0f;
        hullDrag.z = -(state->m_speed.z * state->m_forwardDrag);

        state->m_speed += (hullDrag + windForce) * (windVal * 0.30000001f) / state->m_mass;

        CVECTOR moveStep = dtime * state->m_speed;

        state->m_pos.x += moveStep.z * shipXZ + moveStep.y * worldXY + moveStep.x * worldXX;
        state->m_pos.y += moveStep.z * matrixYZ + moveStep.y * formYY + moveStep.x * rotRowYX;
        state->m_pos.z += moveStep.z * rotRowZZ + moveStep.y * orientationZY + moveStep.x * matZX;

        float yawTorque = (state->m_steer * state->m_windForceScale) * ShipVectorLength(wind) * 0.5f;
        float dragYawTorque = state->m_angSpeed.y * state->m_turnDrag * -0.039999999f;
        float sailResponse = 1.0f;
        if (state->m_sailLevel == 1)
            sailResponse = 1.4f;
        else if (state->m_sailLevel == 2)
            sailResponse = 0.60000002f;
        state->m_angSpeed.y =
            (dragYawTorque + yawTorque) * sailResponse * windVal / state->m_mass + state->m_angSpeed.y;
        state->m_ang.y = state->m_angSpeed.y * dtime + state->m_ang.y;
        state->m_angSpeed.z = state->m_angSpeed.y * 0.80000001f;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceShipUpdate);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceShipUpdate);
        throw;
    }
    return state->m_sailLevel;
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
        SEA *seaInterface;
        float worldPointZ;
        float wavePointY;
        float xCellOffset;
        int zIndex;
        float worldPointX;
        float cellStepZ;
        float relativeHeight;

        seaInterface = (SEA *)m_api->GetEntity(m_api->FindEntityByName("sea", 0));
        if (!seaInterface)
            return;

        hullExtent = 0.0070000002f / (m_boundsB.z * m_boundsB.y * m_boundsB.x) * 0.71428573f;
        waveTorque.x = 0.0f;
        waveTorque.y = 0.0f;
        waveTorque.z = 0.0f;
        avgSurfaceHeight = 0.0f;

        for (xIndex = 0; xIndex < 11; ++xIndex)
        {
            xCellOffset = (float)xIndex * m_boundsB.x * 0.1f - m_boundsB.x * 0.5f;
            for (zIndex = 0; zIndex < 11; ++zIndex)
            {
                cellStepZ = (float)zIndex * m_boundsB.z * 0.1f - m_boundsB.z * 0.5f;
                worldPointX = cellStepZ * m_matrix.m20 + xCellOffset * m_matrix.m00 + m_state.m_pos.x;
                wavePointY = cellStepZ * m_matrix.m21 + xCellOffset * m_matrix.m01 + m_state.m_pos.y;
                worldPointZ = cellStepZ * m_matrix.m22 + xCellOffset * m_matrix.m02 + m_state.m_pos.z;
                relativeHeight =
                    (float)(seaInterface->WaveHeight(worldPointX, worldPointZ) - wavePointY - m_waveOffset);
                if (m_boundsB.y * 0.5f < relativeHeight)
                    relativeHeight = m_boundsB.y * 1.5f;
                if (m_boundsB.y * -0.5f > relativeHeight)
                    relativeHeight = m_boundsB.y * -1.5f;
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

        hullExtent = (float)sqrt((float)~m_boundsB);
        waveMultiplier = 0.5f - (hullExtent - 0.15409f) * 0.28237516f;
        impulseSum = waveMultiplier * waveTorque.x + m_waveAngularDamping.x;
        m_state.m_angSpeed.x = impulseSum + m_state.m_angSpeed.x;
        waveMultiplier = (m_boundsB.z - 0.142359f) * 0.69566083f + 0.2f;
        m_waveAngularDamping.x = -(m_state.m_angSpeed.x * waveMultiplier);
        m_state.m_ang.x = m_state.m_angSpeed.x * ftime + m_state.m_ang.x;

        waveMultiplier = 5.4000001f - (hullExtent - 0.15409f) * 3.0510149f;
        impulseSum = waveMultiplier * waveTorque.z + m_waveAngularDamping.z;
        m_state.m_angSpeed.z = impulseSum + m_state.m_angSpeed.z;
        waveMultiplier = (m_boundsB.x - 0.037032001f) * 3.0909405f + 0.02f;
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
        g_log->AppendTrace((void *)g_traceShipWaveMotion);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceShipWaveMotion);
        throw;
    }
}
