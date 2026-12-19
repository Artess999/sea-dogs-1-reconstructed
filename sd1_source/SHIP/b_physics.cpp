#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "SHIP.h"

// 0x10001160: SHIP::Update(SHIP_STATE *state, CVECTOR *wind, float dtime)
int SHIP::UpdateState(SHIP_STATE * state, CVECTOR * wind, float dtime)
{
    float windFactor = 1.0f;
    if (m_player)
    {
        windFactor = m_player->m_ship.m_crewRatio;
        if (windFactor >= 0.0f)
        {
            if (windFactor > 0.5f)
                windFactor = 0.5f;
        }
        else
        {
            windFactor = 0.0f;
        }
        windFactor = windFactor * 1.2f + 0.40000001f;
        int stat0 = m_player->GetStat(0);
        windFactor = (float)stat0 * windFactor * 0.088888891f + 0.2f;
    }

    state->m_timeAccum = dtime + state->m_timeAccum;

    double cosY = cos((double)state->m_ang.y);
    double sinY = sin((double)state->m_ang.y);
    double cosX = cos((double)state->m_ang.x);
    double sinX = sin((double)state->m_ang.x);
    double cosZ = cos((double)state->m_ang.z);
    double sinZ = sin((double)state->m_ang.z);

    double v114 = (sinZ * sinX) * sinY + cosZ * cosY;
    double v112 = (cosZ * sinX) * sinY - sinZ * cosY;
    double v111 = cosX * sinY;
    double v110 = sinZ * cosX;
    double v109 = cosZ * cosX;
    double v105 = -sinX;
    double v103 = (sinZ * sinX) * cosY - cosZ * sinY;
    double v130 = (cosZ * sinX) * cosY + sinZ * sinY;
    double v126 = cosX * cosY;

    float windLen = sqrtf(wind->x * wind->x + wind->y * wind->y + wind->z * wind->z);
    CVECTOR windNorm(wind->x / windLen, wind->y / windLen, wind->z / windLen);

    double axisLen = sqrt(v126 * v126 + v105 * v105 + v111 * v111);
    CVECTOR axis(v111 / axisLen, v105 / axisLen, v126 / axisLen);

    double dot = windNorm.z * axis.z + windNorm.y * axis.y + windNorm.x * axis.x;
    if (dot > 1.0)
        dot = 1.0;
    else if (dot < -1.0)
        dot = -1.0;
    double angle = acos(dot);

    float windSpeed = sqrtf(wind->x * wind->x + wind->y * wind->y + wind->z * wind->z);
    double halfCos = cos(angle * 0.5);
    double v127 = ((1.0 - halfCos) * halfCos + 0.4000000059604645) *
                  (windSpeed * state->m_18) * state->m_sailState;

    float dot2 = windNorm.x * m_matrix.m00 + windNorm.y * m_matrix.m01 + windNorm.z * m_matrix.m02;
    if (dot2 < 0.0f)
        v127 = -v127;

    double v129 = (halfCos * halfCos + 0.4000000059604645) *
                  (windSpeed * state->m_18) * state->m_sailState;

    double v120 = -(state->m_10 * state->m_speed.x);
    double v14 = -(state->m_speed.z * state->m_08);
    double forceZ = v14 + v129;
    double forceX = v120 + v127;

    float v42 = windFactor * 0.30000001f;
    double v43 = forceZ * v42;
    double v45 = forceX * v42;
    float v35 = state->m_14;
    double v36 = v43 / v35;
    double v37 = 0.0 / v35;
    double v38 = v45 / v35;

    state->m_speed.x = (float)(v38 + state->m_speed.x);
    state->m_speed.y = (float)(v37 + state->m_speed.y);
    state->m_speed.z = (float)(v36 + state->m_speed.z);

    float v28 = dtime * state->m_speed.z;
    float v29 = dtime * state->m_speed.y;
    float v30 = dtime * state->m_speed.x;

    state->m_pos.x = (float)(v28 * v111 + v29 * v112 + v30 * v114 + state->m_pos.x);
    state->m_pos.y = (float)(v28 * v105 + v29 * v109 + v30 * v110 + state->m_pos.y);
    state->m_pos.z = (float)(v28 * v126 + v29 * v130 + v30 * v103 + state->m_pos.z);

    double v104 = state->m_1B0 * state->m_18 * windSpeed * 0.5;
    double v117 = state->m_angSpeed.y * state->m_10 * -0.039999999;

    float v135 = 1.0f;
    int result = state->m_sailLevel;
    if (result == 1)
        v135 = 1.4f;
    else if (result == 2)
        v135 = 0.60000002f;

    double v16 = (v117 + v104) * v135 * windFactor / state->m_14 + state->m_angSpeed.y;
    state->m_angSpeed.y = (float)v16;
    state->m_ang.y = (float)(v16 * dtime + state->m_ang.y);
    state->m_angSpeed.z = (float)(v16 * 0.80000001);
    return result;
}

// 0x10001990: SHIP::WaveMotion(float ftime)
void SHIP::WaveMotion(float ftime)
{
    dword seaId = m_api->s42(aSea, 0);
    SHIP_SEA * sea = (SHIP_SEA *)(dword)m_api->s40(seaId);
    if (!sea)
        return;

    float waveScale = 0.0070000002f / (m_boxZ * m_boxY * m_boxX) * 0.71428573f;
    float sumY = 0.0f;
    float sumPitch = 0.0f;
    int count = 0;
    float sumRoll = 0.0f;
    float sumHeave = 0.0f;

    for (int i = 0; i < 11; ++i)
    {
        float x = (float)i * m_boxX * 0.1f - m_boxX * 0.5f;
        for (int j = 0; j < 11; ++j)
        {
            float z = (float)j * m_boxZ * 0.1f - m_boxZ * 0.5f;
            float px = z * m_matrix.m20 + x * m_matrix.m00 + m_state.m_pos.x;
            float py = z * m_matrix.m21 + x * m_matrix.m01 + m_state.m_pos.y;
            float pz = z * m_matrix.m22 + x * m_matrix.m02 + m_state.m_pos.z;
            double waveY = sea->WaveXZ(px, pz);
            float diff = (float)(waveY - py - m_47D0);
            if (m_boxY * 0.5f < diff)
                diff = m_boxY * 1.5f;
            if (diff < m_boxY * -0.5f)
                diff = m_boxY * -1.5f;
            sumHeave += diff;
            sumPitch -= diff * z;
            sumRoll += diff * x;
        }
    }

    sumHeave = sumHeave * 0.0082644625f;
    float forceX = sumHeave * m_matrix.m10 * 0.1f;
    float forceY = sumHeave * m_matrix.m11;
    float forceZ = sumHeave * m_matrix.m12 * 0.1f;

    float vy = forceY + m_waveA.y + m_state.m_speed.y;
    m_state.m_speed.y = vy;
    m_waveA.y = vy * -0.15000001f;
    m_state.m_pos.y = vy * ftime + m_state.m_pos.y;

    if (vy < 0.0f)
    {
        forceX = forceX * -0.100000001f;
        forceZ = forceZ * -0.100000001f;
    }

    float vx = forceX * 10.0f + m_waveA.x + m_waveC.x;
    m_waveC.x = vx;
    m_waveA.x = vx * -0.100000001f;
    m_state.m_pos.x = vx * ftime + m_state.m_pos.x;

    float vz = forceZ * 10.0f + m_waveA.z + m_waveC.z;
    m_waveC.z = vz;
    m_waveA.z = vz * -0.100000001f;
    m_state.m_pos.z = vz * ftime + m_state.m_pos.z;

    float boxLen = sqrtf(m_boxX * m_boxX + m_boxY * m_boxY + m_boxZ * m_boxZ);
    float v17 = boxLen - 0.15409f;
    float v38 = 0.5f - v17 * 0.28237516f;
    float rollForce = v38 * sumPitch + m_waveB.x;
    float rollVel = rollForce + m_state.m_angSpeed.x;
    m_state.m_angSpeed.x = rollVel;
    v38 = (m_boxZ - 0.142359f) * 0.69566083f + 0.2f;
    m_waveB.x = -(rollVel * v38);
    m_state.m_ang.x = rollVel * ftime + m_state.m_ang.x;

    float v19 = 5.4000001f - v17 * 3.0510149f;
    v38 = v19;
    float pitchForce = v19 * sumRoll + m_waveB.z;
    float pitchVel = pitchForce + m_state.m_angSpeed.z;
    m_state.m_angSpeed.z = pitchVel;
    v38 = (m_boxX - 0.037032001f) * 3.0909405f + 0.02f;
    m_waveB.z = -(pitchVel * v38);
    m_state.m_ang.z = pitchVel * ftime + m_state.m_ang.z;

    if (fabs(m_state.m_angSpeed.x) > 1.0f || fabs(pitchVel) > 1.0f)
    {
        m_waveB.x = 0.0f;
        m_waveB.y = 0.0f;
        m_waveB.z = 0.0f;
        m_state.m_angSpeed.x = 0.0f;
        m_state.m_angSpeed.y = 0.0f;
        m_state.m_angSpeed.z = 0.0f;
    }
}
