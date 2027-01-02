#include "test_framework.h"
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "sea/SEA.cpp"

SD1_TEST(sea_generate_cos_table_fills_capacity_without_touching_sin_wave)
{
    SD1_CHECK_INT(SEA_COS_TABLE_CAPACITY, 1024);
    SD1_CHECK_INT(SEA_COS_TABLE_INDEX_MASK, SEA_COS_TABLE_CAPACITY - 1);

    SEA *sea = (SEA *)calloc(1, sizeof(SEA));
    SD1_CHECK(sea != 0);
    if (!sea)
        return;

    g_sinWave[0] = 12345.0f;
    int tableIndex;
    for (tableIndex = 0; tableIndex < SEA_COS_TABLE_CAPACITY; ++tableIndex)
        g_cosTable[tableIndex] = -999.0f;

    sea->GenerateCosTable();

    for (tableIndex = 0; tableIndex < SEA_COS_TABLE_CAPACITY; ++tableIndex)
    {
        float expected = (float)cos((float)tableIndex * 0.0061359233f);
        SD1_CHECK_NEAR(g_cosTable[tableIndex], expected, 0.0001f);
    }
    SD1_CHECK_NEAR(g_sinWave[0], 12345.0f, 0.0f);
    free(sea);
}
