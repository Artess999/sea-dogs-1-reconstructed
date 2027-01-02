#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "message_cursor.h"
#include "twn_fontoms/TWN_FONTOMS.h"
#include "idf_test_writer.h"

class Group5TwnApi : public FakeVapi
{
public:
    Group5TwnApi()
    {
        findName = "";
        entity = 0;
        nextEntity = -1;
    }

    virtual long FindEntityByName(const char *moduleName, const char *)
    {
        return strcmp(moduleName, findName) == 0 ? 5 : -1;
    }
    virtual dword GetEntity(dword) { return (dword)entity; }
    virtual long SelectNextEntity() { return nextEntity; }

    const char *findName;
    GAME_ENTITY *entity;
    long nextEntity;
};

static int twnActionEmpty(const TWN_ACTION &action)
{
    for (int i = 0; i < TWN_ACTION_NAME_CAPACITY; ++i)
    {
        if (action.name[i] != 0)
            return 0;
    }
    return action.start_action == 0 && action.end_action == 0 && action.unk_20 == 0 && action.speed == 0;
}

static void checkAllActionsEmpty(TWN_FONTOMS *twn)
{
    for (int i = 0; i < TWN_FONTOMS_ACTIONS; ++i)
        SD1_CHECK(twnActionEmpty(twn->m_actions[i]));
}

SD1_TEST(twn_load_actions_missing_file_zeroes_actions)
{
    TWN_FONTOMS *twn = new TWN_FONTOMS;
    memset(twn->m_actions, 0xAA, sizeof(twn->m_actions));
    twn->TWN_FONTOMS::LoadActions("sd1_source\\BUILD\\behavior\\group5_missing_actions.idf");
    checkAllActionsEmpty(twn);
    delete twn;
}

SD1_TEST(twn_load_actions_missing_name_and_sentinel)
{
    const char *path = "sd1_source\\BUILD\\behavior\\group5_twn_no_name.idf";
    Sd1IdfRecord records[2];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 1;
    records[0].names[0] = "start_action";
    records[0].values[0] = "10";
    records[1].fieldCount = 1;
    records[1].names[0] = "name";
    records[1].values[0] = "0";
    SD1_CHECK_INT(Sd1WriteIdfFile(path, records, 2), 1);

    TWN_FONTOMS *twn = new TWN_FONTOMS;
    memset(twn->m_actions, 0xAA, sizeof(twn->m_actions));
    twn->TWN_FONTOMS::LoadActions(path);
    checkAllActionsEmpty(twn);
    delete twn;
    DeleteFileA(path);

    memset(records, 0, sizeof(records));
    records[0].fieldCount = 3;
    records[0].names[0] = "name";
    records[0].values[0] = "do_some1";
    records[0].names[1] = "start_action";
    records[0].values[1] = "10";
    records[0].names[2] = "end_action";
    records[0].values[2] = "20";
    SD1_CHECK_INT(Sd1WriteIdfFile(path, records, 1), 1);
    twn = new TWN_FONTOMS;
    memset(twn->m_actions, 0xAA, sizeof(twn->m_actions));
    twn->TWN_FONTOMS::LoadActions(path);
    SD1_CHECK_STR(twn->m_actions[24].name, "do_some1");
    SD1_CHECK_INT(twn->m_actions[24].start_action, 10);
    SD1_CHECK_INT(twn->m_actions[24].end_action, 20);
    delete twn;
    DeleteFileA(path);
}

SD1_TEST(twn_process_message_missing_target)
{
    TWN_FONTOMS *twn = new TWN_FONTOMS;
    twn->m_target = 0;
    MESSAGE_CURSOR message;
    memset(&message, 0, sizeof(message));
    message.head.type = MSG_CHARACTER_CONFIGURE;
    SD1_CHECK_INT(twn->ProcessMessage((LPBYTE)&message), 0);
    delete twn;
}

SD1_TEST(twn_target_queries_ignore_missing_entity)
{
    Group5TwnApi api;
    api.findName = "zombi";
    api.entity = 0;
    api.nextEntity = -1;
    TWN_FONTOMS *twn = new TWN_FONTOMS;
    twn->m_api = &api;
    SD1_CHECK_INT(twn->CheckZombi(), 0);
    api.findName = "man";
    SD1_CHECK_INT(twn->CheckMan(), 0);
    delete twn;
}

SD1_TEST(twn_idf_open_failure_releases_handle)
{
    const char *path = "sd1_source\\BUILD\\behavior\\group5_twn_bad.idf";
    FILE *file = fopen(path, "wb");
    SD1_CHECK(file != 0);
    if (!file)
        return;
    dword header0 = 0;
    int recordCount = 0x7FFFFFFF;
    dword header2 = 0;
    fwrite(&header0, sizeof(header0), 1, file);
    fwrite(&recordCount, sizeof(recordCount), 1, file);
    fwrite(&header2, sizeof(header2), 1, file);
    fclose(file);

    IDF idf;
    SD1_CHECK_INT(idf.Open(path), 0);
    SD1_CHECK(idf.m_hFile == 0);
    SD1_CHECK(DeleteFileA(path) != 0);

    IDF missing;
    SD1_CHECK_INT(missing.Open("sd1_source\\BUILD\\behavior\\group5_missing_file.idf"), 0);
    SD1_CHECK(missing.m_hFile == 0);

    const char *truncatedPath = "sd1_source\\BUILD\\behavior\\group5_twn_truncated.idf";
    FILE *truncated = fopen(truncatedPath, "wb");
    SD1_CHECK(truncated != 0);
    if (truncated)
    {
        dword header0 = 0;
        int recordCount = 1;
        dword header2 = 0;
        fwrite(&header0, sizeof(header0), 1, truncated);
        fwrite(&recordCount, sizeof(recordCount), 1, truncated);
        fwrite(&header2, sizeof(header2), 1, truncated);
        fclose(truncated);
        IDF badRecord;
        SD1_CHECK_INT(badRecord.Open(truncatedPath), 0);
        SD1_CHECK(badRecord.m_hFile == 0);
        SD1_CHECK(badRecord.m_offsets == 0);
        SD1_CHECK(badRecord.m_keys == 0);
        SD1_CHECK(DeleteFileA(truncatedPath) != 0);
    }

    const char *emptyRecordPath = "sd1_source\\BUILD\\behavior\\group5_twn_empty_record.idf";
    FILE *emptyRecord = fopen(emptyRecordPath, "wb");
    SD1_CHECK(emptyRecord != 0);
    if (emptyRecord)
    {
        dword header0 = 0;
        int recordCount = 1;
        dword header2 = 0;
        dword fieldCount = 0;
        fwrite(&header0, sizeof(header0), 1, emptyRecord);
        fwrite(&recordCount, sizeof(recordCount), 1, emptyRecord);
        fwrite(&header2, sizeof(header2), 1, emptyRecord);
        fwrite(&fieldCount, sizeof(fieldCount), 1, emptyRecord);
        fclose(emptyRecord);
        IDF empty;
        SD1_CHECK_INT(empty.Open(emptyRecordPath), 0);
        SD1_CHECK(empty.m_hFile == 0);
        SD1_CHECK(empty.m_offsets == 0);
        SD1_CHECK(empty.m_keys == 0);
        SD1_CHECK(DeleteFileA(emptyRecordPath) != 0);
    }
}

SD1_TEST(twn_load_actions_ignores_long_unmatched_name)
{
    const char *path = "sd1_source\\BUILD\\behavior\\group5_twn_long_name.idf";
    Sd1IdfRecord records[1];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 1;
    records[0].names[0] = "name";
    char longName[80];
    memset(longName, 'X', sizeof(longName) - 1);
    longName[sizeof(longName) - 1] = 0;
    records[0].values[0] = longName;
    SD1_CHECK_INT(Sd1WriteIdfFile(path, records, 1), 1);

    TWN_FONTOMS *twn = new TWN_FONTOMS;
    memset(twn->m_actions, 0xAA, sizeof(twn->m_actions));
    twn->TWN_FONTOMS::LoadActions(path);
    checkAllActionsEmpty(twn);
    delete twn;
    DeleteFileA(path);
}
