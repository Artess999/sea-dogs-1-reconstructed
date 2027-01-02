#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "idf_test_writer.h"
#include "group1_test_helpers.h"
#include "FANTOMS/FANTOMS.h"

SD1_TEST(group9_fantoms_loaders_preserve_fraction_and_bounds)
{
    char tempDir[MAX_PATH];
    Group1MakeTempDir("fantoms_group9", tempDir, sizeof(tempDir));
    Group1Cwd cwd;
    cwd.ChangeTo(tempDir);
    Group1EnsureDir("RESOURCE\\WORLDS");

    Sd1IdfRecord cannons[1];
    memset(cannons, 0, sizeof(cannons));
    cannons[0].fieldCount = 4;
    cannons[0].names[0] = "name";
    cannons[0].values[0] = "Gun";
    cannons[0].names[1] = "firerange";
    cannons[0].values[1] = "12.5";
    cannons[0].names[2] = "params";
    cannons[0].values[2] = "1,2,3";
    cannons[0].names[3] = "filename";
    cannons[0].values[3] = "gun";
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\cannons.idf", cannons, 1));
    WORLD_DATA *data = new WORLD_DATA;
    SD1_CHECK_INT(data->CheckCannons(), 1);
    SD1_CHECK_NEAR(data->m_cannons[0].m_firerange, 12.5f, 0.0001f);
    SD1_CHECK_INT(data->m_cannons[0].m_params[0], 1);
    SD1_CHECK_INT(data->m_cannons[0].m_params[3], 0);
    SD1_CHECK_INT(data->m_cannons[0].m_params[4], 0);
    SD1_CHECK_INT(data->m_cannons[0].unk_54, 0);
    delete data;

    static Sd1IdfRecord manyCannons[WORLD_CANNON_CAPACITY + 8];
    memset(manyCannons, 0, sizeof(manyCannons));
    for (int i = 0; i < (int)(WORLD_CANNON_CAPACITY + 8); ++i)
    {
        manyCannons[i].fieldCount = 1;
        manyCannons[i].names[0] = "name";
        manyCannons[i].values[0] = "Gun";
    }
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\cannons.idf", manyCannons, WORLD_CANNON_CAPACITY + 8));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->CheckCannons(), WORLD_CANNON_CAPACITY);
    SD1_CHECK_INT(data->m_cannonCount, WORLD_CANNON_CAPACITY);
    delete data;

    Sd1IdfRecord nations[1];
    memset(nations, 0, sizeof(nations));
    nations[0].fieldCount = 2;
    nations[0].names[0] = "name";
    nations[0].values[0] = "Eng";
    nations[0].names[1] = "text";
    nations[0].values[1] = "England";
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\nations.idf", nations, 1));
    data = new WORLD_DATA;
    strcpy(data->m_nations[0].m_filename, "stale");
    SD1_CHECK_INT(data->CheckNations(), 1);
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
    SD1_CHECK_INT(data->CheckIslands(), 1);
    SD1_CHECK_INT(data->m_islands[0].m_mapCell, 10);
    SD1_CHECK_INT(data->m_islands[0].unk_114, 20);
    SD1_CHECK_INT(data->m_islands[0].unk_118, 30);
    delete data;

    Sd1IdfRecord skills[1];
    memset(skills, 0, sizeof(skills));
    skills[0].fieldCount = 2;
    skills[0].names[0] = "name";
    skills[0].values[0] = "Skill";
    skills[0].names[1] = "filename";
    skills[0].values[1] = "";
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\skills.idf", skills, 1));
    data = new WORLD_DATA;
    strcpy(data->m_skills[0].m_filename, "stale");
    SD1_CHECK_INT(data->CheckSkills(), 1);
    SD1_CHECK_INT(data->m_skills[0].m_filename[0], 0);
    delete data;

    static Sd1IdfRecord goods[FANTOMS_GOODS_LIMIT + 12];
    memset(goods, 0, sizeof(goods));
    for (int j = 0; j < (int)(FANTOMS_GOODS_LIMIT + 12); ++j)
    {
        goods[j].fieldCount = 3;
        goods[j].names[0] = "name";
        goods[j].values[0] = "Good";
        goods[j].names[1] = "type";
        goods[j].values[1] = "1";
        goods[j].names[2] = "weight";
        goods[j].values[2] = "5";
    }
    SD1_CHECK(Sd1WriteIdfFile("resource\\worlds\\goods.idf", goods, FANTOMS_GOODS_LIMIT + 12));
    FANTOMS *fantoms = new FANTOMS;
    fantoms->LoadGoods();
    SD1_CHECK_INT(fantoms->m_goodsType[FANTOMS_GOODS_LIMIT - 1], 1);
    delete fantoms;
}
