#include "test_framework.h"
#include <windows.h>
#include "fake_api.h"
#include "sea_sector/SEA_SECTOR.h"

SD1_TEST(group9_sea_sector_destructor_survives_uninitialized_and_failed_init)
{
    SEA_SECTOR *sector = new SEA_SECTOR;
    delete sector;
    sector = new SEA_SECTOR;
    SD1_CHECK_INT(sector->Init(0), 0);
    delete sector;
}
