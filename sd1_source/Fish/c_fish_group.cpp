#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "FISH.h"

FISH_GROUP::FISH_GROUP()
{
    m_count = 0;
    m_vz = 0.0f;
    m_vx = 0.0f;
    m_wanderZ = 0.0f;
    m_wanderX = 0.0f;
    m_yOffset = 0.0f;
}

FISH_GROUP::~FISH_GROUP()
{
}

void FISH_GROUP::Add(FISH_UNIT *unit)
{
    if (m_count < FISH_GROUP_UNIT_CAPACITY)
        m_units[m_count++] = unit;
}

void FISH_GROUP::Init(float x, float z)
{

    float dist = (float)rand() * 0.00045777764f + 5.0f;
    float angle = (float)rand() * 0.00019174779f;
    m_y = 0.0f;
    m_x = (float)cos(angle) * dist + x;
    m_z = (float)sin(angle) * dist + z;

    for (int i = 0; i < m_count; ++i)
    {
        m_units[i]->m_x = (float)rand() * 0.000076296274f + m_x;
        m_units[i]->m_y = (float)rand() * 0.000030518509f + 1.0f;
        m_units[i]->m_z = (float)rand() * 0.000076296274f + m_z;
    }
}

void FISH_GROUP::Clear()
{
    m_forceZ = 0.0f;
    m_forceX = 0.0f;
}

void FISH_GROUP::AddForce(FISH_GROUP *other)
{
    float offsetX = m_x - other->m_x;
    float offsetZ = m_z - other->m_z;
    float distanceSq = offsetZ * offsetZ + offsetX * offsetX;
    if (distanceSq != 0.0f)
    {
        float inverseDistanceSq = 1.0f / distanceSq;
        m_forceX += inverseDistanceSq * offsetX;
        m_forceZ += inverseDistanceSq * offsetZ;
    }
}

void FISH_GROUP::Update(float x, float z, float delta)
{
    float offsetX = x - m_x;
    float offsetZ = z - m_z;
    float distanceSq = offsetZ * offsetZ + offsetX * offsetX;

    if (distanceSq < 4.0f)
    {
        if (distanceSq > 1.0f)
        {
            float pushScale = distanceSq - 1.0f;
            offsetX *= pushScale;
            offsetZ *= pushScale;
        }
        else
        {
            offsetX = -offsetX;
            offsetZ = -offsetZ;
        }
    }

    m_y = (distanceSq > 400.0f) ? -1.0f : -0.2f;

    bool visible = distanceSq < 900.0f;

    if (distanceSq != 0.0f)
    {
        float inverseDistance = 1.0f / (float)sqrt(distanceSq);
        offsetX *= inverseDistance;
        offsetZ *= inverseDistance;
    }

    offsetX = m_forceX * 0.8f + offsetX * 0.5f;
    offsetZ = m_forceZ * 0.8f + offsetZ * 0.5f;

    if ((rand() & 0x7F) == 0)
    {
        m_wanderX = 0.05f - (float)rand() * 0.0000030518511f;
        m_wanderZ = 0.05f - (float)rand() * 0.0000030518511f;
    }

    if ((rand() & 0x3F) == 0)
    {
        float wave = (float)(rand() & 3) * (1.0f / 3.0f);
        m_yOffset = wave * wave * -0.2f;
    }

    float newVelocityX = (offsetX * 0.6f + m_wanderX) * delta * 0.8f + m_vx;
    float newVelocityZ = (offsetZ * 0.6f + m_wanderZ) * delta * 0.8f + m_vz;
    m_vx = newVelocityX - newVelocityX * 0.0001f;
    m_vz = newVelocityZ - newVelocityZ * 0.0001f;

    if (m_vx > 0.5f)
        m_vx = 0.5f;
    if (m_vx < -0.5f)
        m_vx = -0.5f;
    if (m_vz > 0.5f)
        m_vz = 0.5f;
    if (m_vz < -0.5f)
        m_vz = -0.5f;

    float inverseDistance = 0.0f;
    float newX = delta * m_vx + m_x;
    float newY = m_yOffset + m_y;
    float newZ = delta * m_vz + m_z;
    m_x = newX;
    m_y = newY;
    m_z = newZ;

    for (int i = 0; i < m_count; ++i)
    {
        m_units[i]->m_visible = visible;
        float sinYaw = (float)sin(m_units[i]->m_yaw);
        float cosYaw = (float)cos(m_units[i]->m_yaw);
        float unitDx = newX - m_units[i]->m_x;
        float unitDz = newZ - m_units[i]->m_z;
        float unitDistanceSq = unitDz * unitDz + unitDx * unitDx;
        if (unitDistanceSq != 0.0f)
        {
            inverseDistance = 1.0f / (float)sqrt(unitDistanceSq);
            unitDx = unitDx * inverseDistance;
            unitDz = unitDz * inverseDistance;
        }
        float lateralOffset = unitDx * cosYaw - unitDz * sinYaw;
        float forwardOffset = unitDz * cosYaw + unitDx * sinYaw;
        m_units[i]->m_speed += (forwardOffset + 0.3f) * delta * 0.001f;
        if (m_units[i]->m_speed > 0.4f)
            m_units[i]->m_speed = 0.4f;
        if (m_units[i]->m_speed < 0.1f)
            m_units[i]->m_speed = 0.1f;

        if (forwardOffset > 0.0f)
        {
            if (lateralOffset > 0.0f)
                lateralOffset = 2.0f - lateralOffset;
            else
                lateralOffset = -2.0f - lateralOffset;
        }
        m_units[i]->m_yawVel += lateralOffset * delta * 0.02f;
        m_units[i]->m_pitchVel += (m_units[i]->m_y - newY) * delta * 0.01f;
    }
}
