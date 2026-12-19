#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "SHIP.h"

// 0x10001160: SHIP::Update(SHIP_STATE *state, CVECTOR *wind, float dtime)
int SHIP::UpdateState(SHIP_STATE * state, CVECTOR * wind, float dtime)
{
    try
    {
        float windFactor = 1.0f;
        PLAYER * player = m_player;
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

        float v114 = sinZ * sinX * sinY + cosZ * cosY;
        float v112 = cosZ * sinX * sinY - sinZ * cosY;
        float v111 = cosX * sinY;
        float v110 = sinZ * cosX;
        float v109 = cosZ * cosX;
        float v105 = -sinX;
        float v103 = sinZ * sinX * cosY - cosZ * sinY;
        float v130 = cosZ * sinX * cosY + sinZ * sinY;
        float v126 = cosX * cosY;

        float windLen = (float)sqrt(wind->x * wind->x + wind->y * wind->y +
                                    wind->z * wind->z);
        float v17 = wind->x / windLen;
        float v19 = wind->y / windLen;
        float v21 = wind->z / windLen;
        CVECTOR windNorm(v17, v19, v21);
        float v97 = windNorm.x;
        float v98 = windNorm.y;
        float v99 = windNorm.z;

        float axisLen = (float)sqrt(v126 * v126 + v105 * v105 + v111 * v111);
        float v18 = v111 / axisLen;
        float v20 = v105 / axisLen;
        float v22 = v126 / axisLen;
        CVECTOR axis(v18, v20, v22);
        float v94 = axis.x;
        float v95 = axis.y;
        float v96 = axis.z;

        float dot = v99 * v96 + v98 * v95 + v97 * v94;
        if (dot > 1.0f)
            dot = 1.0f;
        else if (dot < -1.0f)
            dot = -1.0f;
        float angle = (float)acos((double)dot);

        float windSpeed = (float)sqrt(wind->x * wind->x + wind->y * wind->y +
                                      wind->z * wind->z);
        float halfCos = (float)cos((double)(angle * 0.5f));
        float v127 = ((1.0 - halfCos) * halfCos + 0.4000000059604645) *
                     (windSpeed * state->m_18) * state->m_sailState;

        float dot2 = windNorm.x * m_matrix.m00 + windNorm.y * m_matrix.m01 +
                     windNorm.z * m_matrix.m02;
        if (dot2 < 0.0)
            v127 = -v127;

        float v129 = (halfCos * halfCos + 0.4000000059604645) *
                     (windSpeed * state->m_18) * state->m_sailState;

        float forceX = -(state->m_10 * state->m_speed.x);
        float forceZ = -(state->m_speed.z * state->m_08);
        forceZ += v129;
        forceX += v127;

        float v42 = windFactor * 0.30000001f;
        float v43 = forceZ * v42;
        float v45 = forceX * v42;
        float v35 = state->m_14;
        float v36 = v43 / v35;
        float v37 = 0.0f / v35;
        float v38 = v45 / v35;

        state->m_speed.x = v38 + state->m_speed.x;
        state->m_speed.y = v37 + state->m_speed.y;
        state->m_speed.z = v36 + state->m_speed.z;

        float v28 = dtime * state->m_speed.z;
        float v29 = dtime * state->m_speed.y;
        float v30 = dtime * state->m_speed.x;

        state->m_pos.x = v28 * v111 + v29 * v112 + v30 * v114 + state->m_pos.x;
        state->m_pos.y = v28 * v105 + v29 * v109 + v30 * v110 + state->m_pos.y;
        state->m_pos.z = v28 * v126 + v29 * v130 + v30 * v103 + state->m_pos.z;

        float v104 = state->m_1B0 * state->m_18 * windSpeed * 0.5f;
        float v117 = state->m_angSpeed.y * state->m_10 * -0.039999999f;
        float v135 = 1.0f;
        int result = state->m_sailLevel;
        if (result == 1)
            v135 = 1.4f;
        else if (result == 2)
            v135 = 0.60000002f;
        float v16 = (v117 + v104) * v135 * windFactor / state->m_14 +
                    state->m_angSpeed.y;
        state->m_angSpeed.y = v16;
        state->m_ang.y = v16 * dtime + state->m_ang.y;
        state->m_angSpeed.z = v16 * 0.80000001f;
        return result;
    }
    catch (int e)
    {
        dword_1001E984->Log((void *)e);
        dword_1001E984->Log((void *)"SHIP::Update(SHIP_STATE *state, CVECTOR *wind, float dtime)");
        throw 0;
    }
    catch (...)
    {
        dword_1001E984->Log((void *)"SHIP::Update(SHIP_STATE *state, CVECTOR *wind, float dtime)");
        throw;
    }
}

// 0x10001990: SHIP::WaveMotion(float ftime)
void SHIP::WaveMotion(float ftime)
{
    try
    {
        int v23;
        int v24;
        int v25;
        int v26;
        float v27;
        float v28;
        float v29;
        int v30;
        float v31;
        float v32;
        float v33;
        float v34;
        float v35;
        float v36;
        float v37;
        float v38;
        SHIP_SEA * v39;
        float v40;
        int v41;
        float v42;
        float v43;
        int i;
        float v45;

        dword seaId = m_api->s42(aSea, 0);
        v39 = (SHIP_SEA *)(dword)m_api->s40(seaId);
        if (v39)
        {
            v43 = 0.0070000002f / (m_boxZ * m_boxY * m_boxX) * 0.71428573f;
            v40 = 0.0f;
            v41 = 0;
            v42 = 0.0f;
            v34 = 0.0f;
            for (i = 0; i < 11; ++i)
            {
                v29 = (float)i * m_boxX * 0.1f - m_boxX * 0.5f;
                for (int j = 0; ; ++j)
                {
                    v30 = j;
                    if (j >= 11)
                        break;
                    v27 = (float)v30 * m_boxZ * 0.1f - m_boxZ * 0.5f;
                    v31 = v27 * m_matrix.m20 + v29 * m_matrix.m00 +
                          m_state.m_pos.x;
                    v32 = v27 * m_matrix.m21 + v29 * m_matrix.m01 +
                          m_state.m_pos.y;
                    v33 = v27 * m_matrix.m22 + v29 * m_matrix.m02 +
                          m_state.m_pos.z;
                    v28 = (float)(v39->WaveXZ(v31, v33) - v32 - m_47D0);
                    if (m_boxY * 0.5f < v28)
                        v28 = m_boxY * 1.5f;
                    if (m_boxY * -0.5f > v28)
                        v28 = m_boxY * -1.5f;
                    v34 = v28 + v34;
                    v40 = v40 - v28 * v27;
                    v42 = v28 * v29 + v42;
                }
            }
            v34 = v34 * 0.0082644625f;
            v35 = v34 * m_matrix.m10 * 0.1f;
            v36 = v34 * m_matrix.m11;
            v37 = v34 * m_matrix.m12 * 0.1f;
            v45 = v36 + m_waveA.y;
            float v12 = v45 + m_state.m_speed.y;
            m_state.m_speed.y = v12;
            m_waveA.y = v12 * -0.15000001f;
            m_state.m_pos.y = v12 * ftime + m_state.m_pos.y;
            if (v12 < 0.0f)
            {
                v35 = v35 * -0.1f;
                v37 = v37 * -0.1f;
            }
            float v13 = v35 * 10.0f + m_waveA.x;
            v45 = v13;
            float v14 = v13 + m_waveC.x;
            m_waveC.x = v14;
            m_waveA.x = v14 * -0.1f;
            m_state.m_pos.x = v14 * ftime + m_state.m_pos.x;
            float v15 = v37 * 10.0f + m_waveA.z;
            v45 = v15;
            float v16 = v15 + m_waveC.z;
            m_waveC.z = v16;
            m_waveA.z = v16 * -0.1f;
            m_state.m_pos.z = v16 * ftime + m_state.m_pos.z;
            v43 = (float)sqrt(m_boxX * m_boxX + m_boxY * m_boxY +
                              m_boxZ * m_boxZ);
            float v17 = v43 - 0.15409f;
            v38 = 0.5f - v17 * 0.28237516f;
            v45 = v38 * v40 + m_waveB.x;
            float v18 = v45 + m_state.m_angSpeed.x;
            m_state.m_angSpeed.x = v18;
            v38 = (m_boxZ - 0.142359f) * 0.69566083f + 0.2f;
            m_waveB.x = -(v18 * v38);
            m_state.m_ang.x = v18 * ftime + m_state.m_ang.x;
            float v19 = 5.4000001f - v17 * 3.0510149f;
            v38 = v19;
            float v20 = v19 * v42 + m_waveB.z;
            v45 = v20;
            float v21 = v20 + m_state.m_angSpeed.z;
            m_state.m_angSpeed.z = v21;
            v38 = (m_boxX - 0.037032001f) * 3.0909405f + 0.02f;
            m_waveB.z = -(v21 * v38);
            m_state.m_ang.z = v21 * ftime + m_state.m_ang.z;
            if (fabs(m_state.m_angSpeed.x) > 1.0 || fabs(v21) > 1.0)
            {
                v23 = 0;
                v24 = 0;
                m_waveB.x = 0.0f;
                m_waveB.y = 0.0f;
                m_waveB.z = 0.0f;
                v25 = 0;
                v26 = 0;
                m_state.m_angSpeed.x = 0.0f;
                m_state.m_angSpeed.y = 0.0f;
                m_state.m_angSpeed.z = 0.0f;
            }
        }
    }
    catch (int e)
    {
        dword_1001E984->Log((void *)e);
        dword_1001E984->Log((void *)"SHIP::WaveMotion(float ftime)");
        throw 0;
    }
    catch (...)
    {
        dword_1001E984->Log((void *)"SHIP::WaveMotion(float ftime)");
        throw;
    }
}
