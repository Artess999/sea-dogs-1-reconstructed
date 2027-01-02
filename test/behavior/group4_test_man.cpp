#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "fake_api.h"
#include "MAN/MAN.h"
#include "idf_test_writer.h"

class Group4ManExtra : public FakeVapi
{
public:
    Group4ManExtra() : m_controls(0)
    {
    }

    virtual long __cdecl Send_Message(long message, long, long, char *, ...)
    {
        if (message == MSG_CORE_GET_CONTROLS)
            return (long)m_controls;
        return 0;
    }

    KEY_TABLE *m_controls;
};

class Group4ManApi : public FakeVapi
{
public:
    Group4ManApi() : m_serviceDummy(0), m_controls(0)
    {
        memset(&m_config, 0, sizeof(m_config));
    }

    virtual long GetLayerId()
    {
        return 0;
    }

    virtual void *GetService(long, long)
    {
        return &m_serviceDummy;
    }

    virtual void *GetCoreInterface(long)
    {
        return &m_extra;
    }

    virtual void *GetGameConfig()
    {
        return &m_config;
    }

    virtual void GetSetTimeScale(float, float *oldValue)
    {
        if (oldValue)
            *oldValue = 1.0f;
    }

    virtual long FindEntityByName(const char *, const char *)
    {
        return -1;
    }

    virtual long SelectNextEntity()
    {
        return -1;
    }

    Group4ManExtra m_extra;
    int m_serviceDummy;
    KEY_TABLE *m_controls;
    ENGINE_CONFIG m_config;
};

static int allZeroBytes(const void *data, int size)
{
    const unsigned char *bytes = (const unsigned char *)data;
    for (int i = 0; i < size; ++i)
    {
        if (bytes[i] != 0)
            return 0;
    }
    return 1;
}

static void makePathDirectories(const char *directory)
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

SD1_TEST(man_constructor_and_init_initialize_state)
{
    MAN *man = new MAN;
    SD1_CHECK_INT(man->m_actionNotifyTargetId, 0);
    SD1_CHECK_INT(man->m_actionEventParam, 0);
    SD1_CHECK(man->m_controls == 0);
    SD1_CHECK(man->m_model == 0);
    SD1_CHECK(allZeroBytes(man->m_actions, sizeof(man->m_actions)));

    Group4ManApi api;
    KEY_TABLE controls;
    api.m_controls = &controls;
    api.m_extra.m_controls = &controls;
    memset(man->m_actions, 0xAA, sizeof(man->m_actions));
    SD1_CHECK_INT(man->Init(&api), 1);
    SD1_CHECK_INT(man->m_controls == &controls, 1);
    SD1_CHECK_INT(man->m_actionId, 0);
    SD1_CHECK_INT(man->m_actionEnd, 0);
    SD1_CHECK(allZeroBytes(man->m_actions, sizeof(man->m_actions)));
    delete man;

    MAN *noControlsMan = new MAN;
    Group4ManApi noControlsApi;
    noControlsApi.m_controls = 0;
    noControlsApi.m_extra.m_controls = 0;
    SD1_CHECK_INT(noControlsMan->Init(&noControlsApi), 0);
    SD1_CHECK(noControlsMan->m_controls == 0);
    delete noControlsMan;
}

SD1_TEST(man_null_controls_and_model_operations_are_safe)
{
    MAN man;
    Group4ManApi api;
    man.m_api = &api;
    man.m_controls = 0;
    man.m_model = 0;
    man.m_controlsLocked = 0;
    man.m_gameInfo = 0;
    char messageBuffer[64];
    memset(messageBuffer, 0, sizeof(messageBuffer));

    SD1_CHECK_INT(man.ProcessMessage(WM_KEYDOWN, 'W', 0), 1);
    SD1_CHECK_INT(man.ProcessMessage(WM_KEYUP, 'W', 0), 1);
    SD1_CHECK_INT(man.ProcessMessage(WM_MOUSEMOVE, 0, 0), 1);
    ((MESSAGE_HEAD *)messageBuffer)->type = MSG_ENGINE_DEACTIVATE_INTERFACE;
    SD1_CHECK_INT(man.ProcessMessage((LPBYTE)messageBuffer), 1);
    ((MESSAGE_HEAD *)messageBuffer)->type = MSG_ENGINE_REFRESH_ENTITY;
    SD1_CHECK_INT(man.ProcessMessage((LPBYTE)messageBuffer), 1);
    ((MESSAGE_HEAD *)messageBuffer)->type = MSG_MAN_ROTATE_TO_ANGLE;
    SD1_CHECK_INT(man.ProcessMessage((LPBYTE)messageBuffer), 1);
    man.Update(10);
    man.CheckCollision();
    man.m_modelReady = 1;
    SD1_CHECK_INT(man.Execute(10), 1);
}

SD1_TEST(man_load_snd_handles_missing_file_and_long_tokens)
{
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group4_man_tmp";
    makePathDirectories("sd1_source\\BUILD\\behavior\\group4_man_tmp\\RESOURCE\\WORLDS\\locations\\snd");
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));

    MAN man;
    man.LoadSnd("missing_sound_file");
    SD1_CHECK_STR(man.m_sndNames[0], "");

    char path[128];
    strcpy(path, "RESOURCE\\WORLDS\\locations\\snd\\long.snd");
    FILE *stream = fopen(path, "w");
    SD1_CHECK(stream != 0);
    if (stream)
    {
        for (int slot = 1; slot < MAN_SOUND_SLOT_COUNT; ++slot)
            fprintf(stream, "s%d ", slot);
        for (int i = 0; i < 120; ++i)
            fputc('A', stream);
        fputc('\n', stream);
        fclose(stream);
    }
    man.m_controls = (KEY_TABLE *)0x1234;
    man.m_extra = (VAPI *)0x5678;
    man.LoadSnd("long");
    SD1_CHECK_STR(man.m_sndNames[0], "s1");
    SD1_CHECK_STR(man.m_sndNames[10], "s11");
    SD1_CHECK_INT(strlen(man.m_sndNames[11]), MAN_SOUND_NAME_CAPACITY - 1);
    SD1_CHECK_INT((int)man.m_controls, 0x1234);
    SD1_CHECK_INT((int)man.m_extra, 0x5678);

    DeleteFileA(path);
    SetCurrentDirectoryA(originalDirectory);
}

SD1_TEST(man_idf_open_failure_cache_and_negative_records)
{
    const char *validPath = "sd1_source\\BUILD\\behavior\\group4_man_idf.idf";
    const char *shortPath = "sd1_source\\BUILD\\behavior\\group4_man_short.idf";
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

    IDF idf;
    SD1_CHECK_INT(idf.Open("sd1_source\\BUILD\\behavior\\group4_missing.idf"), 0);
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

SD1_TEST(man_load_actions_clears_on_failed_open_and_handles_missing_fields)
{
    MAN man;
    memset(man.m_actions, 0xAA, sizeof(man.m_actions));
    man.LoadActions("sd1_source\\BUILD\\behavior\\group4_missing_actions.idf");
    SD1_CHECK(allZeroBytes(man.m_actions, sizeof(man.m_actions)));

    const char *malformedPath = "sd1_source\\BUILD\\behavior\\group4_man_malformed.idf";
    Sd1IdfRecord records[1];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 1;
    records[0].names[0] = "name";
    records[0].values[0] = "do_some1";
    SD1_CHECK_INT(Sd1WriteIdfFile(malformedPath, records, 1), 1);
    memset(man.m_actions, 0xAA, sizeof(man.m_actions));
    man.LoadActions(malformedPath);
    SD1_CHECK_STR(man.m_actions[24].name, "do_some1");
    SD1_CHECK_INT(man.m_actions[24].start_action, 0);
    SD1_CHECK_INT(man.m_actions[24].end_action, 0);
    SD1_CHECK_INT(man.m_actions[24].speed, 0);
    DeleteFileA(malformedPath);
}
