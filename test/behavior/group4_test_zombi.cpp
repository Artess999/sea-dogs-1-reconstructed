#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "fake_api.h"
#include "camera.h"
#include "zombi/ZOMBI.h"
#include "idf_test_writer.h"

class Group4ZombiApi : public FakeVapi
{
public:
    Group4ZombiApi()
        : m_serviceDummy(0), m_zombiId(-1), m_manId(-1), m_landSectorId(-1), m_zombiEntity(0), m_manEntity(0),
          m_landSectorEntity(0), m_camera(0), m_nextEntity(-1), m_lastEntityHandle(0)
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

    virtual long FindEntityByName(const char *name, const char *)
    {
        if (strcmp(name, "zombi") == 0)
            return m_zombiId;
        if (strcmp(name, "man") == 0)
            return m_manId;
        if (strcmp(name, "land_sector") == 0)
            return m_landSectorId;
        return -1;
    }

    virtual dword GetEntity(dword handle)
    {
        m_lastEntityHandle = handle;
        if ((long)handle == m_zombiId && m_zombiEntity)
            return (dword)m_zombiEntity;
        if ((long)handle == m_manId && m_manEntity)
            return (dword)m_manEntity;
        if ((long)handle == m_landSectorId && m_landSectorEntity)
            return (dword)m_landSectorEntity;
        return 0;
    }

    virtual long SelectNextEntity()
    {
        return m_nextEntity;
    }

    virtual void *GetCamera(dword)
    {
        return m_camera;
    }

    int m_serviceDummy;
    long m_zombiId;
    long m_manId;
    long m_landSectorId;
    GAME_ENTITY *m_zombiEntity;
    GAME_ENTITY *m_manEntity;
    GAME_ENTITY *m_landSectorEntity;
    ENGINE_CAMERA_RECORD *m_camera;
    long m_nextEntity;
    dword m_lastEntityHandle;
};

class Group4ZombiMesh : public FakeService
{
public:
    Group4ZombiMesh() : m_traceResult(2.0f)
    {
    }

    virtual float TraceModel(dword, dword, dword, dword, dword, dword, dword, dword)
    {
        return m_traceResult;
    }

    float m_traceResult;
};

class Group4ZombiSound : public SOUND_API
{
public:
    Group4ZombiSound() : m_playCount(0), m_x(0.0f), m_y(0.0f), m_z(0.0f)
    {
        m_name[0] = 0;
    }

    virtual long PlaySoundByName(const char *name, dword position, dword)
    {
        ++m_playCount;
        strncpy(m_name, name ? name : "", sizeof(m_name) - 1);
        m_name[sizeof(m_name) - 1] = 0;
        const float *coordinates = (const float *)position;
        if (coordinates)
        {
            m_x = coordinates[0];
            m_y = coordinates[1];
            m_z = coordinates[2];
        }
        return 3;
    }

    int m_playCount;
    char m_name[32];
    float m_x;
    float m_y;
    float m_z;
};

static int zombiAllZeroBytes(const void *data, int size)
{
    const unsigned char *bytes = (const unsigned char *)data;
    for (int i = 0; i < size; ++i)
    {
        if (bytes[i] != 0)
            return 0;
    }
    return 1;
}

static void zombiMakeDirectories(const char *directory)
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

SD1_TEST(zombi_constructor_and_init_initialize_state)
{
    ZOMBI *zombi = new ZOMBI;
    SD1_CHECK_INT(zombi->m_actionNotifyTargetId, 0);
    SD1_CHECK_INT(zombi->m_avoidDirection, 0);
    SD1_CHECK(zombi->m_model == 0);
    SD1_CHECK(zombiAllZeroBytes(zombi->m_actions, sizeof(zombi->m_actions)));

    Group4ZombiApi api;
    memset(zombi->m_actions, 0xAA, sizeof(zombi->m_actions));
    SD1_CHECK_INT(zombi->Init(&api), 1);
    SD1_CHECK_INT(zombi->m_avoidDirection, 0);
    SD1_CHECK_INT(zombi->m_frame, 0);
    SD1_CHECK_INT(zombi->m_actionEnd, 0);
    SD1_CHECK(zombiAllZeroBytes(zombi->m_actions, sizeof(zombi->m_actions)));
    delete zombi;
}

SD1_TEST(zombi_load_sounds_handles_missing_file_and_long_tokens)
{
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group4_zombi_tmp";
    zombiMakeDirectories("sd1_source\\BUILD\\behavior\\group4_zombi_tmp\\RESOURCE\\WORLDS\\locations\\snd");
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));

    ZOMBI zombi;
    zombi.LoadSounds("missing_sound_file");
    SD1_CHECK_STR(zombi.m_sndNames[0], "");

    char path[128];
    strcpy(path, "RESOURCE\\WORLDS\\locations\\snd\\long.snd");
    FILE *stream = fopen(path, "w");
    SD1_CHECK(stream != 0);
    if (stream)
    {
        for (int slot = 1; slot < ZOMBI_SOUND_SLOT_COUNT; ++slot)
            fprintf(stream, "s%d ", slot);
        for (int i = 0; i < 120; ++i)
            fputc('A', stream);
        fputc('\n', stream);
        fclose(stream);
    }
    zombi.m_noIdleSound = 0x11223344;
    zombi.LoadSounds("long");
    SD1_CHECK_STR(zombi.m_sndNames[0], "s1");
    SD1_CHECK_STR(zombi.m_sndNames[10], "s11");
    SD1_CHECK_INT(strlen(zombi.m_sndNames[11]), ZOMBI_SOUND_NAME_CAPACITY - 1);
    SD1_CHECK_INT(zombi.m_noIdleSound, 0x11223344);

    DeleteFileA(path);
    SetCurrentDirectoryA(originalDirectory);
}

SD1_TEST(zombi_idf_open_failure_cache_and_negative_records)
{
    const char *validPath = "sd1_source\\BUILD\\behavior\\group4_zombi_idf.idf";
    const char *shortPath = "sd1_source\\BUILD\\behavior\\group4_zombi_short.idf";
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
    SD1_CHECK_INT(idf.Open("sd1_source\\BUILD\\behavior\\group4_missing_zombi.idf"), 0);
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

SD1_TEST(zombi_load_actions_clears_and_handles_malformed_files)
{
    ZOMBI zombi;
    memset(zombi.m_actions, 0xAA, sizeof(zombi.m_actions));
    zombi.LoadActions("sd1_source\\BUILD\\behavior\\group4_missing_zombi_actions.idf");
    SD1_CHECK(zombiAllZeroBytes(zombi.m_actions, sizeof(zombi.m_actions)));

    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group4_zombi_actions_tmp";
    zombiMakeDirectories("sd1_source\\BUILD\\behavior\\group4_zombi_actions_tmp\\RESOURCE\\WORLDS\\CHARACTERS");
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));

    Sd1IdfRecord animTypes[1];
    memset(animTypes, 0, sizeof(animTypes));
    animTypes[0].fieldCount = 2;
    animTypes[0].names[0] = "name";
    animTypes[0].values[0] = "model.idf";
    animTypes[0].names[1] = "anim_file";
    animTypes[0].values[1] = "anim.idf";
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\anim_types.idf", animTypes, 1), 1);

    Sd1IdfRecord actions[1];
    memset(actions, 0, sizeof(actions));
    actions[0].fieldCount = 1;
    actions[0].names[0] = "name";
    actions[0].values[0] = "do_some1";
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\CHARACTERS\\anim.idf", actions, 1), 1);

    memset(zombi.m_actions, 0xAA, sizeof(zombi.m_actions));
    zombi.LoadActions("RESOURCE\\WORLDS\\CHARACTERS\\model.idf");
    SD1_CHECK_STR(zombi.m_actions[24].name, "do_some1");
    SD1_CHECK_INT(zombi.m_actions[24].start_action, 0);
    SD1_CHECK_INT(zombi.m_actions[24].end_action, 0);

    zombi.m_pointCount = ZOMBI_POINT_CAPACITY;
    zombi.AddTrajectoryPoint(1.0f, 2.0f);
    SD1_CHECK_INT(zombi.m_pointCount, ZOMBI_POINT_CAPACITY);

    DeleteFileA("RESOURCE\\WORLDS\\CHARACTERS\\anim.idf");
    DeleteFileA("RESOURCE\\WORLDS\\anim_types.idf");
    SetCurrentDirectoryA(originalDirectory);
}

SD1_TEST(zombi_update_ai_uses_y_z_speech_position_and_handles_zero_id)
{
    ZOMBI zombi;
    Group4ZombiApi api;
    Group4ZombiMesh mesh;
    Group4ZombiSound sound;
    GAME_ENTITY model;
    GAME_ENTITY zombieEntity;
    zombi.m_api = &api;
    zombi.m_meshService = &mesh;
    zombi.m_soundService = &sound;
    zombi.m_model = &model;
    zombi.m_id = 0;
    zombi.m_value[0] = 0.0f;
    zombi.m_value[1] = 2.5f;
    zombi.m_value[2] = 0.0f;
    zombi.m_value[4] = 0.0f;
    zombi.m_pointCount = 1;
    zombi.m_filteredCount = 1;
    zombi.m_filtered[0].x = 0.0f;
    zombi.m_filtered[0].z = 0.0f;
    zombi.m_needPathPoint = 1;
    zombieEntity.m_pos.x = 0.0f;
    zombieEntity.m_pos.y = 0.0f;
    zombieEntity.m_pos.z = 0.5f;
    zombieEntity.m_dir.y = 3.0f;
    api.m_zombiId = 5;
    api.m_zombiEntity = &zombieEntity;
    api.m_manId = -1;

    zombi.UpdateAI(16);
    SD1_CHECK_INT(sound.m_playCount >= 1, 1);
    SD1_CHECK_STR(sound.m_name, "nSpeech");
    SD1_CHECK_NEAR(sound.m_x, 0.0f, 0.001f);
    SD1_CHECK_NEAR(sound.m_y, 2.5f, 0.001f);
    SD1_CHECK_NEAR(sound.m_z, 0.0f, 0.001f);
}

SD1_TEST(zombi_null_entity_checks_are_safe)
{
    ZOMBI zombi;
    Group4ZombiApi api;
    Group4ZombiMesh mesh;
    Group4ZombiSound sound;
    GAME_ENTITY model;
    ENGINE_CAMERA_RECORD camera;
    memset(&camera, 0, sizeof(camera));
    zombi.m_api = &api;
    zombi.m_meshService = &mesh;
    zombi.m_soundService = &sound;
    api.m_zombiId = 5;
    api.m_manId = 6;
    api.m_zombiEntity = 0;
    api.m_manEntity = 0;
    api.m_nextEntity = -1;

    SD1_CHECK_INT(zombi.ScanZombies(), 0);
    SD1_CHECK_INT(zombi.ScanMen(), 0);
    SD1_CHECK_INT(zombi.IsFacing(5), 0);

    char buffer[64];
    memset(buffer, 0, sizeof(buffer));
    ((MESSAGE_HEAD *)buffer)->type = MSG_ZOMBI_ALERT;
    SD1_CHECK_INT(zombi.ProcessMessage((LPBYTE)buffer), 1);
    ((MESSAGE_HEAD *)buffer)->type = MSG_CHARACTER_START_TALK;
    SD1_CHECK_INT(zombi.ProcessMessage((LPBYTE)buffer), 1);
    ((MESSAGE_HEAD *)buffer)->type = MSG_ENGINE_REFRESH_ENTITY;
    SD1_CHECK_INT(zombi.ProcessMessage((LPBYTE)buffer), 1);

    zombi.m_modelReady = 1;
    zombi.m_model = &model;
    api.m_camera = &camera;
    api.m_landSectorId = 9;
    api.m_landSectorEntity = 0;
    SD1_CHECK_INT(zombi.Realize(0, 0), 0);
}
