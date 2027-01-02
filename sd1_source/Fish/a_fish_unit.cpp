#include <windows.h>
#include <math.h>
#include "FISH.h"

FISH_UNIT::FISH_UNIT()
{
    m_visible = false;
    m_z = 0.0f;
    m_y = 0.0f;
    m_x = 0.0f;
    m_pitch = 0.0f;
    m_yaw = 0.0f;
    m_roll = 0.0f;
    m_speed = 0.25f;
    m_pitchVel = 0.0f;
    m_yawVel = 0.0f;
}

FISH_UNIT::~FISH_UNIT()
{
}

void FISH_UNIT::Update(float delta)
{
    float pitchStep = delta * m_pitchVel;
    m_pitch += pitchStep * 10.0f;
    if (m_pitch > 0.31415927f)
        m_pitch = 0.31415927f;
    if (m_pitch < -0.31415927f)
        m_pitch = -0.31415927f;

    float yawStep = delta * m_yawVel;
    m_yaw += yawStep * 10.0f;
    if (m_yaw > 6.2831855f)
        m_yaw -= 6.2831855f;
    if (m_yaw < -6.2831855f)
        m_yaw += 6.2831855f;

    m_yawVel -= yawStep * 0.3f;
    m_pitchVel -= pitchStep * 0.1f;

    if (m_y > -0.1 && m_pitchVel < 0.0f)
        m_pitchVel = 0.0f;

    m_roll = m_yawVel * 8.0f;

    float step = delta * m_speed;
    m_x += (float)sin(m_yaw) * step;
    float verticalDelta = -(float)sin(m_pitch);
    m_y += verticalDelta * step;
    float horizontalScale = (float)cos(m_yaw);
    horizontalScale *= (float)cos(m_pitch);
    m_z += horizontalScale * step;

    if (m_y > 0.0f)
        m_y = 0.0f;
}

void FISH_UNIT::MakeMatrix(float *matrix)
{
    float angle = m_yaw + 1.5707964f;
    float cosAngle, sinPitch, cosRoll, sinRoll, sinAngle, cosPitch;
    cosAngle = cos(angle);
    sinAngle = sin(angle);
    cosRoll = cos(m_roll);
    sinRoll = sin(m_roll);
    cosPitch = cos(m_pitch);
    sinPitch = sin(m_pitch);

    matrix[0] = sinPitch * sinRoll * sinAngle + cosPitch * cosAngle;
    matrix[1] = sinPitch * cosRoll;
    matrix[2] = sinPitch * sinRoll * cosAngle - cosPitch * sinAngle;
    matrix[4] = cosPitch * sinRoll * sinAngle - sinPitch * cosAngle;
    matrix[5] = cosPitch * cosRoll;
    matrix[6] = cosPitch * sinRoll * cosAngle + sinPitch * sinAngle;
    matrix[8] = cosRoll * sinAngle;
    matrix[9] = -sinRoll;
    matrix[10] = cosRoll * cosAngle;

    matrix[3] = 0.0f;
    matrix[7] = 0.0f;
    matrix[11] = 0.0f;
    matrix[12] = m_x;
    matrix[13] = m_y;
    matrix[14] = m_z;
    matrix[15] = 1.0f;
}
