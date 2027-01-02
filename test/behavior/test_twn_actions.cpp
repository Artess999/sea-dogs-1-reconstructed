#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "twn_fontoms/TWN_FONTOMS.h"
#include "idf_test_writer.h"

static int twnActionIsZero(const TWN_ACTION &action)
{
    if (action.name[0] != 0)
        return 0;
    for (int i = 1; i < TWN_ACTION_NAME_CAPACITY; ++i)
    {
        if (action.name[i] != 0)
            return 0;
    }
    return action.start_action == 0 && action.end_action == 0 && action.unk_20 == 0 && action.speed == 0;
}

SD1_TEST(twn_load_actions_handles_missing_speed)
{
    const char *path = "sd1_source\\BUILD\\behavior\\twn_actions_test.idf";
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
    records[1].values[3] = "55";
    records[2].fieldCount = 1;
    records[2].names[0] = "name";
    records[2].values[0] = "0";
    SD1_CHECK_INT(Sd1WriteIdfFile(path, records, 3), 1);

    TWN_FONTOMS *twn = new TWN_FONTOMS;
    memset(twn->m_actions, 0xAA, sizeof(twn->m_actions));
    twn->TWN_FONTOMS::LoadActions(path);

    SD1_CHECK_STR(twn->m_actions[24].name, "do_some1");
    SD1_CHECK_INT(twn->m_actions[24].start_action, 10);
    SD1_CHECK_INT(twn->m_actions[24].end_action, 20);
    SD1_CHECK_INT(twn->m_actions[24].speed, 0);
    SD1_CHECK_INT(twn->m_actions[24].unk_20, 0);

    SD1_CHECK_STR(twn->m_actions[29].name, "talk_1");
    SD1_CHECK_INT(twn->m_actions[29].start_action, 100);
    SD1_CHECK_INT(twn->m_actions[29].end_action, 110);
    SD1_CHECK_INT(twn->m_actions[29].speed, 55);

    for (int i = 0; i < TWN_FONTOMS_ACTIONS; ++i)
    {
        if (i == 24 || i == 29)
            continue;
        SD1_CHECK(twnActionIsZero(twn->m_actions[i]));
    }

    delete twn;
    DeleteFileA(path);
}
