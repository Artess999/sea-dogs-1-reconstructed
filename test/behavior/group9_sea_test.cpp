#include "test_framework.h"
#include <windows.h>
#include <math.h>
#include <string.h>
#include "fake_api.h"
#include "SEA/SEA.h"

class Group9SeaApi : public FakeVapi
{
public:
    FakeService m_service;

    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return &m_service;
        return 0;
    }
    virtual long FindEntityByName(const char *, const char *) { return -1; }
    virtual dword GetEntity(dword) { return 0; }
};

SD1_TEST(group9_sea_init_initializes_sun_and_sky_fields)
{
    SEA *sea = new SEA;
    Group9SeaApi api;
    SD1_CHECK_INT(sea->Init(&api), 1);
    SD1_CHECK_NEAR(sea->m_sunDir.x, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(sea->m_sunDir.y, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(sea->m_sunDir.z, 50.0f, 0.0001f);
    SD1_CHECK_NEAR(sea->m_skyColor.x, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(sea->m_skySpecular.y, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(sea->m_skyBrightArea, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(sea->m_directColor.x, 1.0f, 0.0001f);
    SD1_CHECK_INT(sea->Execute(10), 1);
    SD1_CHECK(sea->m_sunDir.z > 0.0f);
    delete sea;
}

SD1_TEST(group9_sea_game_entity_set_value_is_bounded)
{
    SEA *sea = new SEA;
    sea->m_pMap = 0;
    sea->m_pPhaseOffsets = 0;
    sea->m_pSteps = 0;
    sea->m_pCounts = 0;
    sea->m_pRadial = 0;
    sea->m_pRingCounts = 0;
    for (int i = 0; i < GAME_ENTITY_VALUE_COUNT; ++i)
        sea->m_value[i] = 1.0f;
    SD1_CHECK_INT(sea->SetValue(GAME_ENTITY_VALUE_COUNT, 9.0f), 0);
    for (int j = 0; j < GAME_ENTITY_VALUE_COUNT; ++j)
        SD1_CHECK_NEAR(sea->m_value[j], 1.0f, 0.0001f);
    SD1_CHECK_INT(sea->SetValue(GAME_ENTITY_VALUE_COUNT - 1, 2.0f), 1);
    SD1_CHECK_NEAR(sea->m_value[GAME_ENTITY_VALUE_COUNT - 1], 2.0f, 0.0001f);
    delete sea;
}
