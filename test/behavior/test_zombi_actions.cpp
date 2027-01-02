#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "zombi/ZOMBI.h"
#include "idf_test_writer.h"

static int zombiActionIsZero(const ZOMBI_ACTION &action)
{
    if (action.name[0] != 0)
        return 0;
    for (int i = 1; i < ZOMBI_ACTION_NAME_CAPACITY; ++i)
    {
        if (action.name[i] != 0)
            return 0;
    }
    return action.start_action == 0 && action.end_action == 0 && action.unk_20 == 0 && action.speed == 0;
}

static void fillNameField(Sd1IdfRecord &record, int index, const char *name, const char *value)
{
    record.names[index] = name;
    record.values[index] = value;
}

SD1_TEST(zombi_load_actions_clears_all_records_and_handles_missing_speed)
{
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\zombi_actions_test";
    CreateDirectoryA(testDirectory, 0);
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));
    CreateDirectoryA("RESOURCE", 0);
    CreateDirectoryA("RESOURCE\\WORLDS", 0);
    CreateDirectoryA("RESOURCE\\WORLDS\\CHARACTERS", 0);

    Sd1IdfRecord animTypes[1];
    memset(animTypes, 0, sizeof(animTypes));
    animTypes[0].fieldCount = 2;
    fillNameField(animTypes[0], 0, "name", "zombi_test_model.idf");
    fillNameField(animTypes[0], 1, "anim_file", "zombi_test_anim.idf");
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\anim_types.idf", animTypes, 1), 1);

    Sd1IdfRecord actions[3];
    memset(actions, 0, sizeof(actions));
    actions[0].fieldCount = 3;
    fillNameField(actions[0], 0, "name", "do_some1");
    fillNameField(actions[0], 1, "start_action", "10");
    fillNameField(actions[0], 2, "end_action", "20");
    actions[1].fieldCount = 4;
    fillNameField(actions[1], 0, "name", "talk_1");
    fillNameField(actions[1], 1, "start_action", "100");
    fillNameField(actions[1], 2, "end_action", "110");
    fillNameField(actions[1], 3, "speed", "75");
    actions[2].fieldCount = 1;
    fillNameField(actions[2], 0, "name", "0");
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\CHARACTERS\\zombi_test_anim.idf", actions, 3), 1);

    ZOMBI *zombi = new ZOMBI;
    memset(zombi->m_actions, 0xAA, sizeof(zombi->m_actions));
    zombi->ZOMBI::LoadActions("RESOURCE\\WORLDS\\CHARACTERS\\zombi_test_model.idf");

    SD1_CHECK_STR(zombi->m_actions[24].name, "do_some1");
    SD1_CHECK_INT(zombi->m_actions[24].start_action, 10);
    SD1_CHECK_INT(zombi->m_actions[24].end_action, 20);
    SD1_CHECK_INT(zombi->m_actions[24].speed, 0);
    SD1_CHECK_INT(zombi->m_actions[24].unk_20, 0);

    SD1_CHECK_STR(zombi->m_actions[29].name, "talk_1");
    SD1_CHECK_INT(zombi->m_actions[29].start_action, 100);
    SD1_CHECK_INT(zombi->m_actions[29].end_action, 110);
    SD1_CHECK_INT(zombi->m_actions[29].speed, 75);

    for (int i = 0; i < ZOMBI_ACTION_COUNT; ++i)
    {
        if (i == 24 || i == 29)
            continue;
        SD1_CHECK(zombiActionIsZero(zombi->m_actions[i]));
    }
    SD1_CHECK(zombiActionIsZero(zombi->m_actions[35]));
    SD1_CHECK(zombiActionIsZero(zombi->m_actions[36]));
    SD1_CHECK(zombiActionIsZero(zombi->m_actions[37]));
    SD1_CHECK(zombiActionIsZero(zombi->m_actions[38]));

    delete zombi;
    SetCurrentDirectoryA(originalDirectory);
    DeleteFileA("sd1_source\\BUILD\\behavior\\zombi_actions_test\\RESOURCE\\WORLDS\\CHARACTERS\\zombi_test_anim.idf");
    DeleteFileA("sd1_source\\BUILD\\behavior\\zombi_actions_test\\RESOURCE\\WORLDS\\anim_types.idf");
    RemoveDirectoryA("sd1_source\\BUILD\\behavior\\zombi_actions_test\\RESOURCE\\WORLDS\\CHARACTERS");
    RemoveDirectoryA("sd1_source\\BUILD\\behavior\\zombi_actions_test\\RESOURCE\\WORLDS");
    RemoveDirectoryA("sd1_source\\BUILD\\behavior\\zombi_actions_test\\RESOURCE");
    RemoveDirectoryA(testDirectory);
    SD1_CHECK(GetFileAttributesA(testDirectory) == (DWORD)-1);
}
