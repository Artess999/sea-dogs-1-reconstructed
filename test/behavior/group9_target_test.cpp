#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "TARGET.h"

SD1_TEST(group9_target_destructor_survives_failed_init)
{
    TARGET *target = new TARGET;
    SD1_CHECK(target->m_api == 0);
    SD1_CHECK(target->m_path == 0);
    delete target;
    target = new TARGET;
    SD1_CHECK_INT(target->Init(0), 0);
    delete target;
    FakeVapi api;
    target = new TARGET;
    SD1_CHECK_INT(target->Init(&api), 0);
    delete target;
}

SD1_TEST(group9_target_set_value_is_bounded)
{
    TARGET *target = new TARGET;
    for (int i = 0; i < GAME_ENTITY_VALUE_COUNT; ++i)
        target->m_value[i] = 1.0f;
    SD1_CHECK_INT(target->SetValue(GAME_ENTITY_VALUE_COUNT, 5.0f), 0);
    for (int j = 0; j < GAME_ENTITY_VALUE_COUNT; ++j)
        SD1_CHECK_NEAR(target->m_value[j], 1.0f, 0.0001f);
    delete target;
}
