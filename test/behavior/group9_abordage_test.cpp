#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "ABORDAGE_LOADER.h"

SD1_TEST(group9_abordage_destructor_survives_failed_init)
{
    ABORDAGE_LOADER *loader = new ABORDAGE_LOADER;
    SD1_CHECK(loader->m_world.path == 0);
    delete loader;

    loader = new ABORDAGE_LOADER;
    SD1_CHECK_INT(loader->Init(0), 0);
    SD1_CHECK(loader->m_world.path == 0);
    delete loader;

    FakeVapi api;
    loader = new ABORDAGE_LOADER;
    SD1_CHECK_INT(loader->Init(&api), 0);
    SD1_CHECK(loader->m_world.path == 0);
    delete loader;
}
