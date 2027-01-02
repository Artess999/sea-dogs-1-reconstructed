#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "Rain/RAIN.h"

SD1_TEST(rain_execute_compaction_rechecks_swapped_element)
{
    RAIN *rain = new RAIN;
    FakeVapi api;
    rain->m_api = &api;
    ENGINE_CAMERA_RECORD view;
    memset(&view, 0, sizeof(view));
    rain->m_view = &view;
    rain->m_sea = 0;
    rain->m_dropCount = RAIN_MAX_DROPS;
    for (int dropIndex = 0; dropIndex < RAIN_MAX_DROPS; ++dropIndex)
    {
        rain->m_drops[dropIndex].x = 0.0f;
        rain->m_drops[dropIndex].y = 10.0f;
        rain->m_drops[dropIndex].z = 0.0f;
    }
    rain->m_drops[0].y = -1.0f;
    rain->m_drops[RAIN_MAX_DROPS - 1].y = -1.0f;

    rain->m_splashCount = RAIN_MAX_SPLASHES;
    for (int splashIndex = 0; splashIndex < RAIN_MAX_SPLASHES; ++splashIndex)
    {
        rain->m_splashes[splashIndex].pos.x = 0.0f;
        rain->m_splashes[splashIndex].pos.y = 0.0f;
        rain->m_splashes[splashIndex].pos.z = 0.0f;
        rain->m_splashes[splashIndex].timer = 0;
    }
    rain->m_splashes[0].timer = 500;
    rain->m_splashes[RAIN_MAX_SPLASHES - 1].timer = 500;

    SD1_CHECK_INT(rain->Execute(0), 1);
    SD1_CHECK_INT(rain->m_dropCount, RAIN_MAX_DROPS - 2);
    SD1_CHECK_INT(rain->m_splashCount, RAIN_MAX_SPLASHES - 2);
    for (int checkDropIndex = 0; checkDropIndex < rain->m_dropCount; ++checkDropIndex)
        SD1_CHECK(rain->m_drops[checkDropIndex].y >= 0.0f);
    for (int checkSplashIndex = 0; checkSplashIndex < rain->m_splashCount; ++checkSplashIndex)
        SD1_CHECK(rain->m_splashes[checkSplashIndex].timer <= 400);
    delete rain;
}
