#include "test_framework.h"
#include <windows.h>
#include "SPYGLASS/SPYGLASS.h"
#include "fake_api.h"

SD1_TEST(spyglass_constructor_initializes_state_and_failed_init_destroys_safely)
{
    SPYGLASS spy;
    SD1_CHECK(spy.m_api == 0);
    SD1_CHECK(spy.m_service == 0);
    SD1_CHECK_INT(spy.m_viewId, -1);
    SD1_CHECK_INT(spy.Init(0), 0);
    SD1_CHECK(spy.m_api == 0);
    SD1_CHECK_INT(spy.m_viewId, -1);
}

SD1_TEST(spyglass_failed_service_lookup_leaves_invalid_view_and_destroys_safely)
{
    FakeVapi api;
    SPYGLASS spy;
    SD1_CHECK_INT(spy.Init(&api), 0);
    SD1_CHECK(spy.m_api == &api);
    SD1_CHECK(spy.m_service == 0);
    SD1_CHECK_INT(spy.m_viewId, -1);
}
