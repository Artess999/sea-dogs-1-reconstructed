#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "idf_test_writer.h"
#include "group1_test_helpers.h"
#include "RANSACK/RANSACK_data.h"

static int WriteManyWorldRecords(const char *path, const char *fieldName, int recordCount)
{
    static Sd1IdfRecord records[WORLD_ITEM_CAPACITY + 8];
    memset(records, 0, sizeof(records));
    for (int i = 0; i < recordCount; ++i)
    {
        records[i].fieldCount = 1;
        records[i].names[0] = fieldName;
        records[i].values[0] = "1";
    }
    return Sd1WriteIdfFile(path, records, recordCount);
}

SD1_TEST(group9_ransack_world_loaders_preserve_fraction_and_bounds)
{
    char tempDir[MAX_PATH];
    Group1MakeTempDir("ransack_group9", tempDir, sizeof(tempDir));
    Group1Cwd cwd;
    cwd.ChangeTo(tempDir);
    Group1EnsureDir("RESOURCE\\WORLDS");

    Sd1IdfRecord cannons[1];
    memset(cannons, 0, sizeof(cannons));
    cannons[0].fieldCount = 4;
    cannons[0].names[0] = "name";
    cannons[0].values[0] = "TestGun";
    cannons[0].names[1] = "firerange";
    cannons[0].values[1] = "12.5";
    cannons[0].names[2] = "params";
    cannons[0].values[2] = "1,2";
    cannons[0].names[3] = "filename";
    cannons[0].values[3] = "gun";
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\cannons.idf", cannons, 1));
    WORLD_DATA *data = new WORLD_DATA;
    data->m_cannons[0].m_params[2] = 7;
    data->m_cannons[0].unk_54 = 9;
    SD1_CHECK_INT(data->LoadCannons(), 1);
    SD1_CHECK_NEAR(data->m_cannons[0].m_firerange, 12.5f, 0.0001f);
    SD1_CHECK_STR(data->m_cannons[0].m_name, "TestGun");
    SD1_CHECK_STR(data->m_cannons[0].m_filename, "gun");
    SD1_CHECK_INT(data->m_cannons[0].m_params[0], 1);
    SD1_CHECK_INT(data->m_cannons[0].m_params[1], 2);
    SD1_CHECK_INT(data->m_cannons[0].m_params[2], 0);
    SD1_CHECK_INT(data->m_cannons[0].m_params[4], 0);
    SD1_CHECK_INT(data->m_cannons[0].unk_54, 0);
    delete data;

    Sd1IdfRecord nation[1];
    memset(nation, 0, sizeof(nation));
    nation[0].fieldCount = 2;
    nation[0].names[0] = "name";
    nation[0].values[0] = "Eng";
    nation[0].names[1] = "text";
    nation[0].values[1] = "England";
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\nations.idf", nation, 1));
    data = new WORLD_DATA;
    strcpy(data->m_nations[0].m_filename, "stale");
    SD1_CHECK_INT(data->LoadNations(), 1);
    SD1_CHECK_STR(data->m_nations[0].m_name, "Eng");
    SD1_CHECK_INT(data->m_nations[0].m_filename[0], 0);
    delete data;

    Sd1IdfRecord islands[1];
    memset(islands, 0, sizeof(islands));
    islands[0].fieldCount = 2;
    islands[0].names[0] = "name";
    islands[0].values[0] = "Island";
    islands[0].names[1] = "map_cell";
    islands[0].values[1] = "10,20,30";
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\islands_x.idf", islands, 1));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadIslands(), 1);
    SD1_CHECK_INT(data->m_islands[0].m_mapCell, 10);
    SD1_CHECK_INT(data->m_islands[0].unk_114, 20);
    SD1_CHECK_INT(data->m_islands[0].unk_118, 30);
    delete data;

    SD1_CHECK(WriteManyWorldRecords("RESOURCE\\WORLDS\\cannons.idf", "name", WORLD_CANNON_CAPACITY + 8));
    data = new WORLD_DATA;
    data->m_nations[0].m_name[0] = 'X';
    SD1_CHECK_INT(data->LoadCannons(), WORLD_CANNON_CAPACITY);
    SD1_CHECK_INT(data->m_cannonCount, WORLD_CANNON_CAPACITY);
    SD1_CHECK_INT(data->m_nations[0].m_name[0], 'X');
    delete data;

    SD1_CHECK(WriteManyWorldRecords("RESOURCE\\WORLDS\\nations.idf", "name", WORLD_NATION_CAPACITY + 8));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadNations(), WORLD_NATION_CAPACITY);
    SD1_CHECK_INT(data->m_nationCount, WORLD_NATION_CAPACITY);
    delete data;

    SD1_CHECK(WriteManyWorldRecords("RESOURCE\\WORLDS\\ships.idf", "class", WORLD_SHIP_CAPACITY + 8));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadShips(), WORLD_SHIP_CAPACITY);
    SD1_CHECK_INT(data->m_shipCount, WORLD_SHIP_CAPACITY);
    delete data;

    SD1_CHECK(WriteManyWorldRecords("RESOURCE\\WORLDS\\officer.idf", "name", WORLD_OFFICER_CAPACITY + 8));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadOfficers(), WORLD_OFFICER_CAPACITY);
    SD1_CHECK_INT(data->m_officerCount, WORLD_OFFICER_CAPACITY);
    delete data;

    SD1_CHECK(WriteManyWorldRecords("RESOURCE\\WORLDS\\items.idf", "name", WORLD_ITEM_CAPACITY + 8));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadItems(), WORLD_ITEM_CAPACITY);
    SD1_CHECK_INT(data->m_itemCount, WORLD_ITEM_CAPACITY);
    delete data;

    SD1_CHECK(WriteManyWorldRecords("RESOURCE\\WORLDS\\skills.idf", "name", WORLD_SKILL_CAPACITY + 8));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadSkills(), WORLD_SKILL_CAPACITY);
    SD1_CHECK_INT(data->m_skillCount, WORLD_SKILL_CAPACITY);
    delete data;

    SD1_CHECK(WriteManyWorldRecords("RESOURCE\\WORLDS\\islands_x.idf", "name", WORLD_ISLAND_CAPACITY + 8));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadIslands(), WORLD_ISLAND_CAPACITY);
    SD1_CHECK_INT(data->m_islandCount, WORLD_ISLAND_CAPACITY);
    delete data;
}
