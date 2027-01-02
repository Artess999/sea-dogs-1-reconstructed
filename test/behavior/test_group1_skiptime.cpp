#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <new.h>
#include "fake_api.h"
#include "fake_api2d.h"
#include "layer_data.h"
#include "idf_test_writer.h"
#include "group1_test_helpers.h"
#include "SKIP_TIME/SKIP_TIME.h"

class SkipSound : public SOUND_API
{
public:
    virtual ~SkipSound() {}
    virtual long PlaySoundByName(const char *, dword, dword) { return 0; }
    virtual long SetSoundParam(dword, dword, dword) { return 0; }
    virtual void ControlSound(dword, void *) {}
    virtual void PlayMusic(char *, dword) {}
    virtual void SetSoundParams(CVECTOR, CVECTOR) {}
    virtual void ControlMusic(dword) {}
    virtual float GetMusicProgress(dword) { return 0.0f; }
    virtual void ReleaseSound(dword) {}
    virtual void SetMasterVolume(float) {}
    virtual dword IsMusicEnabled() { return 0; }
    virtual dword IsSoundEnabled() { return 0; }
    virtual dword IsSoundPlayingById(dword) { return 0; }
    virtual dword IsSoundPlaying(char *) { return 0; }
};

class SkipService : public FakeService
{
public:
    SkipService() { memset(&m_layer, 0, sizeof(m_layer)); }
    LAYER_DATA m_layer;
    virtual long LoadTextureResource(dword) { return 0; }
    virtual void *GetLayerData() { return &m_layer; }
};

class SkipVapi : public FakeVapi
{
public:
    SkipVapi()
        : m_service(0), m_sound(0), m_nodeApi(0), m_config(0), m_returnCore(true), m_returnRender(true),
          m_returnSound(true), m_returnNode(true), m_entities(0)
    {
    }

    SkipService *m_service;
    SkipSound *m_sound;
    FakeApi2D *m_nodeApi;
    ENGINE_CONFIG *m_config;
    bool m_returnCore;
    bool m_returnRender;
    bool m_returnSound;
    bool m_returnNode;
    dword m_entities;

    virtual void *GetService(long, long type)
    {
        if (type == 2)
            return m_returnRender ? m_service : 0;
        if (type == 3)
            return m_returnSound ? m_sound : 0;
        if (type == 1)
            return m_returnNode ? m_nodeApi : 0;
        return 0;
    }

    virtual void *GetCoreInterface(long)
    {
        return m_returnCore ? this : 0;
    }

    virtual long GetLayerId() { return 0; }
    virtual void GetScreenSize(void *out)
    {
        if (out)
        {
            ((int *)out)[0] = 100;
            ((int *)out)[1] = 80;
        }
    }
    virtual void *GetGameConfig() { return m_config; }
    virtual long LoadTextureResource(dword) { return 0; }
    virtual long FindEntityByName(const char *, const char *) { return -1; }
    virtual dword GetEntity(dword) { return m_entities; }
    virtual long GetEntityCount() { return 0; }
    virtual void *GetEntityByIndex(dword) { return 0; }
    virtual void *GetCamera(dword) { return 0; }
    virtual long __cdecl Send_Message(long, long, long, char *, ...) { return 0; }
    virtual dword __cdecl Send_Command(long, long, long, char *, ...) { return 0; }
    virtual void *__cdecl Send_Event_For_Reply(long, long, long, char *, ...) { return 0; }
};

SD1_TEST(skip_time_select_behavior8_handles_missing_ship_model)
{
    SKIP_TIME *skip = new SKIP_TIME;
    SkipVapi api;
    SkipService service;
    SkipSound sound;
    FakeApi2D nodeApi;
    api.m_service = &service;
    api.m_sound = &sound;
    api.m_nodeApi = &nodeApi;
    skip->m_world.api = &api;
    PLAYER *primary = (PLAYER *)calloc(1, sizeof(PLAYER));
    PLAYER *selected = (PLAYER *)calloc(1, sizeof(PLAYER));
    SHIP *selectedShip = (SHIP *)calloc(1, sizeof(SHIP));
    SHIP *primaryShip = (SHIP *)calloc(1, sizeof(SHIP));
    strcpy(primary->m_ship.m_model, "unknown_model");
    strcpy(selected->m_ship.m_model, "also_unknown");
    selectedShip->m_owner = selected;
    primaryShip->m_owner = primary;
    primary->m_profile.m_nodeHandle = 2;
    skip->m_world.primaryShip = primary;
    skip->m_world.selectionArg = 1;
    skip->m_world.shipLinkCount = 0;
    skip->m_world.m_shipCount = 0;
    api.m_entities = (dword)selectedShip;
    skip->SelectBehavior8();
    SD1_CHECK_INT(skip->m_world.selectionArg, 1);
    free(primaryShip);
    free(selectedShip);
    free(selected);
    free(primary);
    delete skip;
}

SD1_TEST(skip_time_init_initializes_scale_and_checks_services)
{
    void *memory = malloc(sizeof(SKIP_TIME));
    memset(memory, 0x7F, sizeof(SKIP_TIME));
    SKIP_TIME *skip = new (memory) SKIP_TIME;
    SkipVapi api;
    SkipService service;
    SkipSound sound;
    FakeApi2D nodeApi;
    ENGINE_CONFIG config;
    memset(&config, 0, sizeof(config));
    api.m_service = &service;
    api.m_sound = &sound;
    api.m_nodeApi = &nodeApi;
    api.m_config = &config;
    SD1_CHECK_INT(skip->Init(&api), 1);
    SD1_CHECK_NEAR(skip->m_world.scaleX, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(skip->m_world.scaleY, 0.0f, 0.0001f);
    SD1_CHECK_INT(skip->m_world.width3, 0);
    SD1_CHECK_INT(skip->m_world.height3, 0);
    skip->~SKIP_TIME();
    free(memory);
}

SD1_TEST(skip_time_init_requires_render_and_node_services)
{
    SkipVapi api;
    SkipService service;
    SkipSound sound;
    FakeApi2D nodeApi;
    api.m_service = &service;
    api.m_sound = &sound;
    api.m_nodeApi = &nodeApi;
    SKIP_TIME *skip = new SKIP_TIME;
    api.m_returnRender = false;
    SD1_CHECK_INT(skip->Init(&api), 0);
    delete skip;

    api.m_returnRender = true;
    api.m_returnNode = false;
    skip = new SKIP_TIME;
    SD1_CHECK_INT(skip->Init(&api), 0);
    delete skip;
}

SD1_TEST(skip_time_destructor_handles_fresh_and_failed_init_objects)
{
    SKIP_TIME *fresh = new SKIP_TIME;
    delete fresh;

    void *memory = malloc(sizeof(SKIP_TIME));
    memset(memory, 0x55, sizeof(SKIP_TIME));
    SKIP_TIME *failed = new (memory) SKIP_TIME;
    SkipVapi api;
    api.m_returnRender = false;
    SD1_CHECK_INT(failed->Init(&api), 0);
    failed->~SKIP_TIME();
    free(memory);
}

SD1_TEST(skip_time_execute_tolerates_missing_camera_and_config)
{
    SKIP_TIME *skip = new SKIP_TIME;
    SkipVapi api;
    SkipService service;
    SkipSound sound;
    api.m_service = &service;
    api.m_sound = &sound;
    api.m_config = 0;
    skip->m_world.api = &api;
    skip->m_world.m_soundService = &sound;
    skip->m_world.m_renderService = &service;
    skip->m_world.fadeState = -1;
    skip->m_world.fadeTimer = 1500.0f;
    skip->m_world.screenWidth = 100;
    skip->m_world.screenHeight = 80;
    skip->m_world.baseFov = 1.0f;
    skip->m_world.lastTick = 0;
    skip->m_world.navigatorId = 0;
    SD1_CHECK_INT(skip->Execute(16), 1);
    SD1_CHECK_INT(skip->m_world.fadeState, 0);
    delete skip;
}

SD1_TEST(skip_time_world_data_constructor_and_loaders)
{
    char tempDir[MAX_PATH];
    Group1MakeTempDir("skiptime_world", tempDir, sizeof(tempDir));
    Group1Cwd cwd;
    cwd.ChangeTo(tempDir);
    Group1EnsureDir("RESOURCE\\WORLDS");

    Sd1IdfRecord officers[WORLD_OFFICER_CAPACITY];
    memset(officers, 0, sizeof(officers));
    for (int i = 0; i < WORLD_OFFICER_CAPACITY; ++i)
    {
        officers[i].fieldCount = 1;
        officers[i].names[0] = "name";
        officers[i].values[0] = "Officer";
    }
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\officer.idf", officers, WORLD_OFFICER_CAPACITY));

    Sd1IdfRecord islands[1];
    memset(islands, 0, sizeof(islands));
    islands[0].fieldCount = 3;
    islands[0].names[0] = "name";
    islands[0].values[0] = "Island";
    islands[0].names[1] = "map_cell";
    islands[0].values[1] = "10,20,30";
    islands[0].names[2] = "type";
    islands[0].values[2] = "1,2,3";
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\islands_x.idf", islands, 1));

    WORLD_DATA *data = new WORLD_DATA;
    SD1_CHECK_INT(data->m_skills[0].m_filename[0], 0);
    SD1_CHECK_INT(data->m_cannons[0].m_params[4], 0);
    SD1_CHECK_INT(data->m_islands[0].unk_114, 0);
    SD1_CHECK_INT(data->LoadOfficers(), WORLD_OFFICER_CAPACITY);
    SD1_CHECK_INT(data->m_officerCount, WORLD_OFFICER_CAPACITY);
    SD1_CHECK_INT(data->m_items[0].m_name[0], 0);
    SD1_CHECK_INT(data->LoadIslands(), 1);
    SD1_CHECK_INT(data->m_islands[0].m_mapCell, 10);
    SD1_CHECK_INT(data->m_islands[0].unk_114, 20);
    SD1_CHECK_INT(data->m_islands[0].unk_118, 30);
    delete data;
}

SD1_TEST(skip_time_idf_open_load_cache_and_failure_cleanup)
{
    char tempDir[MAX_PATH];
    Group1MakeTempDir("skiptime_idf", tempDir, sizeof(tempDir));
    char path[MAX_PATH];
    sprintf(path, "%s\\skiptime.idf", tempDir);
    Sd1IdfRecord records[2];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 1;
    records[0].names[0] = "name";
    records[0].values[0] = "one";
    records[1].fieldCount = 1;
    records[1].names[0] = "name";
    records[1].values[0] = "two";
    SD1_CHECK(Sd1WriteIdfFile(path, records, 2));
    IDF idf;
    SD1_CHECK_INT(idf.Open(path), 1);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.LoadRecord(1), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 1);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(-1), 0);
    idf.Close();
    SD1_CHECK_INT((int)idf.m_hFile, 0);
    IDF failed;
    SD1_CHECK_INT(failed.Open("missing_skiptime.idf"), 0);
    SD1_CHECK_INT((int)failed.m_hFile, 0);
    failed.Close();
}
