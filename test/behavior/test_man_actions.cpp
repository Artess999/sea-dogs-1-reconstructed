#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "MAN/MAN.h"
#include "idf_test_writer.h"

static int manActionIsZero(const MAN_ACTION &action)
{
    if (action.name[0] != 0)
        return 0;
    for (int i = 1; i < MAN_ACTION_NAME_CAPACITY; ++i)
    {
        if (action.name[i] != 0)
            return 0;
    }
    return action.start_action == 0 && action.end_action == 0 && action.unk_20 == 0 && action.speed == 0;
}

SD1_TEST(man_load_actions_clears_all_records_and_handles_missing_speed)
{
    const char *path = "sd1_source\\BUILD\\behavior\\man_actions_test.idf";
    Sd1IdfRecord records[3];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 3;
    records[0].names[0] = "name";
    records[0].values[0] = "do_some1";
    records[0].names[1] = "start_action";
    records[0].values[1] = "10";
    records[0].names[2] = "end_action";
    records[0].values[2] = "20";
    records[1].fieldCount = 4;
    records[1].names[0] = "name";
    records[1].values[0] = "talk_1";
    records[1].names[1] = "start_action";
    records[1].values[1] = "100";
    records[1].names[2] = "end_action";
    records[1].values[2] = "110";
    records[1].names[3] = "speed";
    records[1].values[3] = "75";
    records[2].fieldCount = 1;
    records[2].names[0] = "name";
    records[2].values[0] = "0";
    SD1_CHECK_INT(Sd1WriteIdfFile(path, records, 3), 1);

    MAN *man = new MAN;
    memset(man->m_actions, 0xAA, sizeof(man->m_actions));
    man->MAN::LoadActions(path);

    SD1_CHECK_STR(man->m_actions[24].name, "do_some1");
    SD1_CHECK_INT(man->m_actions[24].start_action, 10);
    SD1_CHECK_INT(man->m_actions[24].end_action, 20);
    SD1_CHECK_INT(man->m_actions[24].speed, 0);
    SD1_CHECK_INT(man->m_actions[24].unk_20, 0);

    SD1_CHECK_STR(man->m_actions[29].name, "talk_1");
    SD1_CHECK_INT(man->m_actions[29].start_action, 100);
    SD1_CHECK_INT(man->m_actions[29].end_action, 110);
    SD1_CHECK_INT(man->m_actions[29].speed, 75);

    for (int i = 0; i < MAN_ACTION_COUNT; ++i)
    {
        if (i == 24 || i == 29)
            continue;
        SD1_CHECK(manActionIsZero(man->m_actions[i]));
    }
    SD1_CHECK(manActionIsZero(man->m_actions[35]));
    SD1_CHECK(manActionIsZero(man->m_actions[36]));
    SD1_CHECK(manActionIsZero(man->m_actions[37]));
    SD1_CHECK(manActionIsZero(man->m_actions[38]));

    delete man;
    DeleteFileA(path);
}
