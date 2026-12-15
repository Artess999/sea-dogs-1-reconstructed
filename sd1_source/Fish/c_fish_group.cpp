#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "FISH.h"

FISH_GROUP::FISH_GROUP()
{
    m_count = 0;
    m_vz = 0.0f;
    m_vx = 0.0f;
    m_24 = 0.0f;
    m_20 = 0.0f;
    m_28 = 0.0f;
}

FISH_GROUP::~FISH_GROUP()
{
}

void FISH_GROUP::Add(FISH_UNIT * unit)
{
    if (m_count < 1)
        m_units[m_count++] = unit;
}

void FISH_GROUP::Init(float x, float z)
{
    (void)x;
    (void)z;

    float dist = (float)rand() * 0.00045777764f + 5.0f;
    float angle = (float)rand() * 0.00019174779f;
    m_y = 0.0f;
    m_x = (float)cos(angle) * dist;
    m_z = (float)sin(angle) * dist;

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

void FISH_GROUP::AddForce(FISH_GROUP * other)
{
    float dx = m_x - other->m_x;
    float dz = m_z - other->m_z;
    float d2 = dz * dz + dx * dx;
    if (d2 != 0.0f)
    {
        float inv = 1.0f / d2;
        m_forceX += inv * dx;
        m_forceZ += inv * dz;
    }
}

void FISH_GROUP::Update(float x, float z, float delta)
{
    float dx = x - m_x;
    float dz = z - m_z;
    float d2 = dz * dz + dx * dx;

    if (d2 < 4.0f)
    {
        if (d2 > 1.0f)
        {
            float f = d2 - 1.0f;
            dx *= f;
            dz *= f;
        }
        else
        {
            dx = -dx;
            dz = -dz;
        }
    }

    m_y = (d2 > 400.0f) ? -1.0f : -0.2f;

    bool visible = d2 < 900.0f;

    if (d2 != 0.0f)
    {
        float inv = 1.0f / (float)sqrt(d2);
        dx *= inv;
        dz *= inv;
    }

    float fx, fz;
    fx = m_forceX * 0.8f + dx * 0.5f;
    fz = m_forceZ * 0.8f + dz * 0.5f;

    if ((rand() & 0x7F) == 0)
    {
        m_20 = 0.05f - (float)rand() * 0.0000030518511f;
        m_24 = 0.05f - (float)rand() * 0.0000030518511f;
    }

    if ((rand() & 0x3F) == 0)
    {
        float q = (float)(rand() & 3) * (1.0f / 3.0f);
        m_28 = q * q * -0.2f;
    }

    float nx = (fx * 0.6f + m_20) * delta * 0.8f + m_vx;
    float nz = (fz * 0.6f + m_24) * delta * 0.8f + m_vz;
    m_vx = nx - nx * 0.0001f;
    m_vz = nz - nz * 0.0001f;

    if (m_vx > 0.5f)
        m_vx = 0.5f;
    if (m_vx < -0.5f)
        m_vx = -0.5f;
    if (m_vz > 0.5f)
        m_vz = 0.5f;
    if (m_vz < -0.5f)
        m_vz = -0.5f;

    float newX = delta * m_vx + m_x;
    float newY = m_28 + m_y;
    float newZ = delta * m_vz + m_z;
    m_x = newX;
    m_y = newY;
    m_z = newZ;

    for (int i = 0; i < m_count; ++i)
    {
        FISH_UNIT * unit = m_units[i];
        unit->m_04 = visible;
        float s = (float)sin(unit->m_yaw);
        float c = (float)cos(unit->m_yaw);
        float cdx = newX - unit->m_x;
        float cdz = newZ - unit->m_z;
        float cd2 = cdz * cdz + cdx * cdx;
        if (cd2 != 0.0f)
        {
            float inv = 1.0f / (float)sqrt(cd2);
            cdx = cdx * inv;
            cdz = cdz * inv;
        }
        float v25 = cdx * c - cdz * s;
        float v26 = cdz * c + cdx * s;
        unit->m_speed += (v26 + 0.3f) * delta * 0.001f;
        if (unit->m_speed > 0.4f)
            unit->m_speed = 0.4f;
        if (unit->m_speed < 0.1f)
            unit->m_speed = 0.1f;

        if (v26 > 0.0f)
        {
            if (v25 > 0.0f)
                v25 = 2.0f - v25;
            else
                v25 = -2.0f - v25;
        }
        unit->m_yawVel += v25 * delta * 0.02f;
        unit->m_pitchVel += (unit->m_y - newY) * delta * 0.01f;
    }
}
