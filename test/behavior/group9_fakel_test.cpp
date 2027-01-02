#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "Fakel.h"

SD1_TEST(group9_fakel_set_pos_value_is_bounded)
{
    FAKEL *fakel = new FAKEL;
    memset(&fakel->m_pos, 0, sizeof(fakel->m_pos));
    fakel->m_pos.x = 1.0f;
    fakel->m_pos.y = 2.0f;
    fakel->m_pos.z = 3.0f;
    fakel->m_dir.x = 4.0f;
    SD1_CHECK_INT(fakel->SetValue(static_cast<dword>(GAME_VECTOR_COMPONENT_COUNT), 9.0f), 0);
    SD1_CHECK_NEAR(fakel->m_pos.x, 1.0f, 0.0001f);
    SD1_CHECK_NEAR(fakel->m_pos.y, 2.0f, 0.0001f);
    SD1_CHECK_NEAR(fakel->m_pos.z, 3.0f, 0.0001f);
    SD1_CHECK_NEAR(fakel->m_dir.x, 4.0f, 0.0001f);
    SD1_CHECK_INT(fakel->SetValue(2, 7.0f), 1);
    SD1_CHECK_NEAR(fakel->m_pos.z, 7.0f, 0.0001f);
    delete fakel;
}
