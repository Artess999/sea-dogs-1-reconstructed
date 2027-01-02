#include "test_framework.h"
#include <windows.h>
#include <float.h>
#include <string.h>
#include "fake_api.h"
#include "EXPLOSION/EXPLOSION.h"

class Group4ExplosionService : public FakeService
{
public:
    Group4ExplosionService() : m_drawCount(0), m_x(0.0f), m_y(0.0f), m_z(0.0f)
    {
    }

    virtual void DrawGridSprite(float x, float y, float z, float size, dword layer, float alpha, dword columns,
                                dword rows, dword frame)
    {
        ++m_drawCount;
        m_x = x;
        m_y = y;
        m_z = z;
    }

    int m_drawCount;
    float m_x;
    float m_y;
    float m_z;
};

SD1_TEST(explosion_zero_velocity_particle_produces_finite_position)
{
    EXPLOSION explosion;
    Group4ExplosionService service;
    explosion.m_service = &service;
    explosion.m_origin.x = 0.0f;
    explosion.m_origin.y = 0.0f;
    explosion.m_origin.z = 0.0f;
    for (int particleIndex = 0; particleIndex < EXPLOSION_PARTICLE_COUNT; ++particleIndex)
        explosion.m_particle[particleIndex].ratio = 1.0f;
    explosion.m_particle[0].ratio = 0.0f;
    explosion.m_particle[0].counter = 0;
    explosion.m_particle[0].pos.x = 9.0f;
    explosion.m_particle[0].pos.y = 9.0f;
    explosion.m_particle[0].pos.z = 9.0f;
    explosion.m_particle[0].vel.x = 0.0f;
    explosion.m_particle[0].vel.y = 0.0f;
    explosion.m_particle[0].vel.z = 0.0f;

    SD1_CHECK_INT(explosion.Realize(0, 0), 1);
    SD1_CHECK_INT(service.m_drawCount, 1);
    SD1_CHECK_INT(_isnan(service.m_x), 0);
    SD1_CHECK_INT(_isnan(service.m_y), 0);
    SD1_CHECK_INT(_isnan(service.m_z), 0);
    SD1_CHECK_NEAR(service.m_x, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(service.m_y, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(service.m_z, 0.0f, 0.0001f);
}

SD1_TEST(explosion_nonzero_velocity_particle_keeps_direction)
{
    EXPLOSION explosion;
    Group4ExplosionService service;
    explosion.m_service = &service;
    explosion.m_origin.x = 0.0f;
    explosion.m_origin.y = 0.0f;
    explosion.m_origin.z = 0.0f;
    for (int particleIndex = 0; particleIndex < EXPLOSION_PARTICLE_COUNT; ++particleIndex)
        explosion.m_particle[particleIndex].ratio = 1.0f;
    explosion.m_particle[0].ratio = 0.0f;
    explosion.m_particle[0].counter = 0;
    explosion.m_particle[0].vel.x = 3.0f;
    explosion.m_particle[0].vel.y = 4.0f;
    explosion.m_particle[0].vel.z = 0.0f;

    SD1_CHECK_INT(explosion.Realize(0, 0), 1);
    SD1_CHECK_INT(service.m_drawCount, 1);
    SD1_CHECK_NEAR(service.m_x, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(service.m_y, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(service.m_z, 0.0f, 0.0001f);
}
