#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "fake_api.h"
#include "drunkard/drunkard.h"
#include "idf_test_writer.h"

class Group4DrunkardService : public FakeService
{
public:
    Group4DrunkardService() : m_frameCount(0), m_getTrackCount(8)
    {
        memset(m_groups, 0, sizeof(m_groups));
    }

    virtual long GetFrameCount(dword)
    {
        return m_frameCount;
    }

    virtual long GetTrack(dword, dword, dword, dword subIndex)
    {
        if (subIndex < (dword)m_getTrackCount)
            return (long)&m_groups[subIndex];
        return 0;
    }

    virtual float GetBounds(dword, float *, float *)
    {
        return 0.0f;
    }

    virtual float ComputeAnimation(dword, float)
    {
        return 0.0f;
    }

    long m_frameCount;
    int m_getTrackCount;
    GeometryGroup m_groups[8];
};

class Group4DrunkardApi : public FakeVapi
{
public:
    Group4DrunkardApi() : m_serviceDummy(0), m_entity(0), m_createdId(7)
    {
    }

    virtual long GetLayerId()
    {
        return 0;
    }

    virtual void *GetService(long, long)
    {
        return &m_serviceDummy;
    }

    virtual void GetScreenSize(void *)
    {
    }

    virtual long CreateEntityDefault(const char *, long, long)
    {
        return m_createdId;
    }

    virtual dword GetEntity(dword)
    {
        return (dword)m_entity;
    }

    virtual long LoadResourceByName(long, const char *)
    {
        return 5;
    }

    int m_serviceDummy;
    GAME_ENTITY *m_entity;
    long m_createdId;
};

static int drunkardAllZeroBytes(const void *data, int size)
{
    const unsigned char *bytes = (const unsigned char *)data;
    for (int i = 0; i < size; ++i)
    {
        if (bytes[i] != 0)
            return 0;
    }
    return 1;
}

static void drunkardMakeDirectories(const char *directory)
{
    char partial[MAX_PATH];
    int length = (int)strlen(directory);
    for (int i = 1; i <= length; ++i)
    {
        if (directory[i - 1] == '\\' || i == length)
        {
            memcpy(partial, directory, i);
            partial[i] = 0;
            CreateDirectoryA(partial, 0);
        }
    }
}

SD1_TEST(drunkard_constructor_and_init_initialize_state)
{
    DRUNKARD *drunkard = new DRUNKARD;
    SD1_CHECK(drunkard->m_target == 0);
    SD1_CHECK(drunkardAllZeroBytes(drunkard->m_anims, sizeof(drunkard->m_anims)));
    SD1_CHECK(drunkardAllZeroBytes(drunkard->m_queue, sizeof(drunkard->m_queue)));

    Group4DrunkardApi api;
    memset(drunkard->m_anims, 0xAA, sizeof(drunkard->m_anims));
    SD1_CHECK_INT(drunkard->Init(&api), 1);
    SD1_CHECK_INT(drunkard->m_frame, 0);
    SD1_CHECK(drunkardAllZeroBytes(drunkard->m_anims, sizeof(drunkard->m_anims)));
    delete drunkard;
}

SD1_TEST(drunkard_configure_missing_entity_and_group_cap)
{
    DRUNKARD drunkard;
    Group4DrunkardApi api;
    Group4DrunkardService service;
    drunkard.m_api = &api;
    drunkard.m_service = &service;
    drunkard.m_soundService = (SOUND_API *)&service;
    char buffer[160];
    memset(buffer, 0, sizeof(buffer));
    MESSAGE_HEAD *head = (MESSAGE_HEAD *)buffer;
    head->type = MSG_CHARACTER_CONFIGURE;
    dword *lengthField = (dword *)(buffer + sizeof(MESSAGE_HEAD));
    char *text = buffer + sizeof(MESSAGE_HEAD) + sizeof(dword);
    *lengthField = 4;
    strcpy(text, "mdl");

    api.m_entity = 0;
    SD1_CHECK_INT(drunkard.ProcessMessage((LPBYTE)buffer), 1);
    SD1_CHECK(drunkard.m_target == 0);

    GAME_ENTITY target;
    api.m_entity = &target;
    for (int groupIndex = 0; groupIndex < 8; ++groupIndex)
        strcpy(service.m_groups[groupIndex].m_name, "btl1");
    service.m_frameCount = 8;
    SD1_CHECK_INT(drunkard.ProcessMessage((LPBYTE)buffer), 1);
    SD1_CHECK(drunkard.m_target == &target);
    SD1_CHECK_INT(drunkard.m_btl1Count, DRUNKARD_ANIMATION_GROUP_CAPACITY);
    SD1_CHECK_INT(drunkard.m_btl2Count, 0);
    SD1_CHECK_INT(drunkard.m_mug1Count, 0);
    SD1_CHECK_INT(drunkard.m_mug2Count, 0);
}

SD1_TEST(drunkard_execute_handles_zero_weights_and_zero_id)
{
    DRUNKARD drunkard;
    Group4DrunkardService service;
    GAME_ENTITY target;
    drunkard.m_active = 1;
    drunkard.m_mode = 1;
    drunkard.m_service = &service;
    drunkard.m_target = &target;
    drunkard.m_animHandle = 1;
    drunkard.m_id = 0;
    drunkard.m_slot = 0;
    drunkard.m_queue[0] = 8;
    drunkard.m_frame = 0;
    drunkard.m_frameEnd = 999;
    drunkard.m_prevChoice = -1;
    drunkard.m_accum = 0;
    memset(drunkard.m_anims, 0, sizeof(drunkard.m_anims));

    SD1_CHECK_INT(drunkard.Execute(32), 1);
    SD1_CHECK_INT(drunkard.m_queue[1], 10);

    drunkard.m_anims[10].priority = 1;
    drunkard.m_anims[11].priority = 2;
    drunkard.m_slot = 0;
    drunkard.m_queue[0] = 8;
    drunkard.m_frame = 0;
    drunkard.m_accum = 0;
    SD1_CHECK_INT(drunkard.Execute(32), 1);
}

SD1_TEST(drunkard_load_anim_set_handles_missing_and_malformed_files)
{
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group4_drunkard_tmp";
    drunkardMakeDirectories("sd1_source\\BUILD\\behavior\\group4_drunkard_tmp\\RESOURCE\\WORLDS\\CHARACTERS");
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));

    DRUNKARD drunkard;
    memset(drunkard.m_anims, 0xAA, sizeof(drunkard.m_anims));
    drunkard.LoadAnimSet("RESOURCE\\WORLDS\\missing.cff");
    SD1_CHECK(drunkardAllZeroBytes(drunkard.m_anims, sizeof(drunkard.m_anims)));

    Sd1IdfRecord animTypes[1];
    memset(animTypes, 0, sizeof(animTypes));
    animTypes[0].fieldCount = 2;
    animTypes[0].names[0] = "name";
    animTypes[0].values[0] = "m.cff";
    animTypes[0].names[1] = "anim_file";
    animTypes[0].values[1] = "a.idf";
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\anim_types.idf", animTypes, 1), 1);

    Sd1IdfRecord actions[3];
    memset(actions, 0, sizeof(actions));
    actions[0].fieldCount = 4;
    actions[0].names[0] = "name";
    actions[0].values[0] = "do_some1";
    actions[0].names[1] = "start_action";
    actions[0].values[1] = "10";
    actions[0].names[2] = "end_action";
    actions[0].values[2] = "20";
    actions[0].names[3] = "class";
    actions[0].values[3] = "5";
    actions[1].fieldCount = 1;
    actions[1].names[0] = "name";
    actions[1].values[0] = "talk_1";
    actions[2].fieldCount = 4;
    actions[2].names[0] = "name";
    actions[2].values[0] = "talk_2";
    actions[2].names[1] = "start_action";
    actions[2].values[1] = "100";
    actions[2].names[2] = "end_action";
    actions[2].values[2] = "110";
    actions[2].names[3] = "class";
    actions[2].values[3] = "5";
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\CHARACTERS\\a.idf", actions, 3), 1);

    memset(drunkard.m_anims, 0xAA, sizeof(drunkard.m_anims));
    drunkard.LoadAnimSet("RESOURCE\\WORLDS\\m.cff");
    SD1_CHECK_STR(drunkard.m_anims[0].name, "do_some1");
    SD1_CHECK_INT(drunkard.m_anims[0].start_action, 10);
    SD1_CHECK_INT(drunkard.m_anims[0].end_action, 20);
    SD1_CHECK_INT(drunkard.m_anims[0].priority, 5);
    SD1_CHECK_STR(drunkard.m_anims[10].name, "talk_1");
    SD1_CHECK_INT(drunkard.m_anims[10].start_action, 0);
    SD1_CHECK_INT(drunkard.m_anims[10].end_action, 0);
    SD1_CHECK_INT(drunkard.m_anims[10].priority, 0);
    SD1_CHECK_STR(drunkard.m_anims[11].name, "talk_2");
    SD1_CHECK_INT(drunkard.m_anims[11].start_action, 100);
    SD1_CHECK_INT(drunkard.m_anims[11].end_action, 110);
    SD1_CHECK_INT(drunkard.m_anims[11].priority, 5);

    DeleteFileA("RESOURCE\\WORLDS\\CHARACTERS\\a.idf");
    DeleteFileA("RESOURCE\\WORLDS\\anim_types.idf");
    SetCurrentDirectoryA(originalDirectory);
}

SD1_TEST(drunkard_load_anim_set_bounds_record_count_and_sums_anim_weights)
{
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group4_drunkard_tmp";
    drunkardMakeDirectories("sd1_source\\BUILD\\behavior\\group4_drunkard_tmp\\RESOURCE\\WORLDS\\CHARACTERS");
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));

    Sd1IdfRecord animTypes[1];
    memset(animTypes, 0, sizeof(animTypes));
    animTypes[0].fieldCount = 2;
    animTypes[0].names[0] = "name";
    animTypes[0].values[0] = "m.cff";
    animTypes[0].names[1] = "anim_file";
    animTypes[0].values[1] = "a.idf";
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\anim_types.idf", animTypes, 1), 1);

    Sd1IdfRecord actions[2];
    memset(actions, 0, sizeof(actions));
    actions[0].fieldCount = 4;
    actions[0].names[0] = "name";
    actions[0].values[0] = "do_some1";
    actions[0].names[1] = "start_action";
    actions[0].values[1] = "10";
    actions[0].names[2] = "end_action";
    actions[0].values[2] = "20";
    actions[0].names[3] = "class";
    actions[0].values[3] = "2";
    actions[1].fieldCount = 4;
    actions[1].names[0] = "name";
    actions[1].values[0] = "talk_2";
    actions[1].names[1] = "start_action";
    actions[1].values[1] = "100";
    actions[1].names[2] = "end_action";
    actions[1].values[2] = "110";
    actions[1].names[3] = "class";
    actions[1].values[3] = "5";
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\CHARACTERS\\a.idf", actions, 2), 1);
    DRUNKARD drunkard;
    drunkard.LoadAnimSet("RESOURCE\\WORLDS\\m.cff");
    SD1_CHECK_INT(drunkard.m_totalWeight, 7);

    static Sd1IdfRecord manyActions[40];
    memset(manyActions, 0, sizeof(manyActions));
    for (int i = 0; i < 40; ++i)
    {
        manyActions[i].fieldCount = 4;
        manyActions[i].names[0] = "name";
        manyActions[i].values[0] = "do_some1";
        manyActions[i].names[1] = "start_action";
        manyActions[i].values[1] = "10";
        manyActions[i].names[2] = "end_action";
        manyActions[i].values[2] = "20";
        manyActions[i].names[3] = "class";
        manyActions[i].values[3] = "3";
    }
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\CHARACTERS\\a.idf", manyActions, 40), 1);
    drunkard.LoadAnimSet("RESOURCE\\WORLDS\\m.cff");
    SD1_CHECK_INT(drunkard.m_totalWeight, 3);

    DeleteFileA("RESOURCE\\WORLDS\\CHARACTERS\\a.idf");
    DeleteFileA("RESOURCE\\WORLDS\\anim_types.idf");
    SetCurrentDirectoryA(originalDirectory);
}

SD1_TEST(drunkard_idf_open_failure_cache_and_negative_records)
{
    const char *validPath = "sd1_source\\BUILD\\behavior\\group4_drunkard_idf.idf";
    const char *shortPath = "sd1_source\\BUILD\\behavior\\group4_drunkard_short.idf";
    Sd1IdfRecord records[2];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 2;
    records[0].names[0] = "name";
    records[0].values[0] = "first";
    records[0].names[1] = "value";
    records[0].values[1] = "one";
    records[1].fieldCount = 2;
    records[1].names[0] = "name";
    records[1].values[0] = "second";
    records[1].names[1] = "value";
    records[1].values[1] = "two";
    SD1_CHECK_INT(Sd1WriteIdfFile(validPath, records, 2), 1);
    FILE *shortFile = fopen(shortPath, "wb");
    SD1_CHECK(shortFile != 0);
    if (shortFile)
    {
        dword partial = 1;
        fwrite(&partial, sizeof(partial), 1, shortFile);
        fclose(shortFile);
    }

    DRUNKARD_IDF idf;
    SD1_CHECK_INT(idf.Open("sd1_source\\BUILD\\behavior\\group4_missing_drunkard.idf"), 0);
    SD1_CHECK_INT(idf.m_hFile, 0);
    idf.Close();
    SD1_CHECK_INT(idf.Open(shortPath), 0);
    SD1_CHECK_INT(idf.m_hFile, 0);
    idf.Close();

    SD1_CHECK_INT(idf.Open(validPath), 1);
    SD1_CHECK_INT(idf.LoadRecord(1), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 1);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(-1), 0);
    SD1_CHECK(idf.FindField(-1, "name") == 0);
    SD1_CHECK(idf.FindField(2, "name") == 0);
    idf.Close();

    DeleteFileA(validPath);
    DeleteFileA(shortPath);
}
