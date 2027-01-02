#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "fake_api.h"
#include "engine_config.h"
#include "layer_data.h"
#include "land_sector/LAND_SECTOR.h"
#include "alphablender_item.h"
#include "idf_test_writer.h"

class Group4LandExtra : public FakeVapi
{
public:
    virtual long __cdecl Send_Message(long, long, long, char *, ...)
    {
        return 0;
    }
};

class Group4LandService : public FakeService
{
public:
    Group4LandService()
    {
        memset(&m_layerData, 0, sizeof(m_layerData));
    }

    virtual void SetGamma(float)
    {
    }

    virtual void *GetLayerData()
    {
        return &m_layerData;
    }

    LAYER_DATA m_layerData;
};

class Group4LandSound : public SOUND_API
{
public:
    virtual long PlaySoundByName(const char *, dword, dword)
    {
        return 0;
    }
};

class Group4LandApi : public FakeVapi
{
public:
    Group4LandApi()
        : m_renderService(0), m_soundService(0), m_api2dDummy(0), m_gameConfig(0), m_zombiId(-1), m_manId(-1),
          m_scanHandle(-1), m_scanEntity(0), m_locationModel(0), m_coordinatorModel(0), m_nextEntity(-1),
          m_lastGetEntity(0), m_alphaBlender(0)
    {
        memset(&m_config, 0, sizeof(m_config));
    }

    virtual long GetLayerId()
    {
        return 0;
    }

    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 1)
            return &m_api2dDummy;
        if (interfaceType == 2)
            return m_renderService;
        if (interfaceType == 3)
            return m_soundService;
        return 0;
    }

    virtual void *GetLog()
    {
        return 0;
    }

    virtual void *GetGameConfig()
    {
        return m_gameConfig;
    }

    virtual void GetScreenSize(void *)
    {
    }

    virtual void *GetCoreInterface(long)
    {
        return &m_extra;
    }

    virtual long FindEntityByName(const char *name, const char *)
    {
        if (strcmp(name, "zombi") == 0)
            return m_zombiId;
        if (strcmp(name, "man") == 0)
            return m_manId;
        if (strcmp(name, "coordinator") == 0)
            return 11;
        return -1;
    }

    virtual dword GetEntity(dword handle)
    {
        m_lastGetEntity = handle;
        if ((long)handle == m_zombiId && (long)handle == m_scanHandle)
            return (dword)m_scanEntity;
        if ((long)handle == 10)
            return (dword)m_locationModel;
        if ((long)handle == 11)
            return (dword)m_coordinatorModel;
        return 0;
    }

    virtual long SelectNextEntity()
    {
        return m_nextEntity;
    }

    virtual long CreateEntityDefault(const char *name, long, long)
    {
        if (strcmp(name, "model") == 0)
            return 10;
        if (strcmp(name, "coordinator") == 0)
            return 11;
        return 12;
    }

    virtual long __cdecl Send_Message(long message, long, long, char *, ...)
    {
        if (message == MSG_ALPHABLENDER_CREATE_ITEM)
            return (long)m_alphaBlender;
        return 0;
    }

    virtual dword __cdecl Send_Command(long, long, long, char *, ...)
    {
        return 0;
    }

    Group4LandExtra m_extra;
    Group4LandService *m_renderService;
    Group4LandSound *m_soundService;
    int m_api2dDummy;
    ENGINE_CONFIG m_config;
    ENGINE_CONFIG *m_gameConfig;
    long m_zombiId;
    long m_manId;
    long m_scanHandle;
    GAME_ENTITY *m_scanEntity;
    GAME_ENTITY *m_locationModel;
    GAME_ENTITY *m_coordinatorModel;
    long m_nextEntity;
    dword m_lastGetEntity;
    ALPHABLENDER_ITEM *m_alphaBlender;
};

static void landMakeDirectories(const char *directory)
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

SD1_TEST(land_sector_init_null_api_and_failed_init_destructor_are_safe) {
    LAND_SECTOR *sector = new LAND_SECTOR;
    SD1_CHECK_INT(sector->m_inputTargetId, (int)-1);
    SD1_CHECK_INT(sector->m_alphaBlenderId, -1);
    SD1_CHECK_INT(sector->m_effectIdA, -1);
    SD1_CHECK_INT(sector->m_effectIdB, -1);
    SD1_CHECK_INT(sector->Init(0), 0);
    delete sector;

    LAND_SECTOR failedSector;
    Group4LandApi api;
    api.m_renderService = 0;
    api.m_soundService = 0;
    SD1_CHECK_INT(failedSector.Init(&api), 0);
}

SD1_TEST(land_sector_process_message_uses_initialized_target_and_empty_name_guards) {
    LAND_SECTOR sector;
    Group4LandApi api;
    Group4LandService service;
    Group4LandSound sound;
    sector.m_api = &api;
    sector.m_renderService = &service;
    sector.m_soundService = &sound;
    sector.m_nationIndex = -1;
    char buffer[64];
    memset(buffer, 0, sizeof(buffer));
    MESSAGE_HEAD *head = (MESSAGE_HEAD *)buffer;
    head->type = MSG_ENGINE_DEACTIVATE_INTERFACE;
    SD1_CHECK_INT(sector.ProcessMessage((LPBYTE)buffer), 0);
    SD1_CHECK_INT(api.m_lastGetEntity, (dword)-1);

    sector.m_msgB.name[0] = 0;
    head->type = MSG_NAVIGATOR_UPDATE_COMBAT;
    SD1_CHECK_INT(sector.ProcessMessage((LPBYTE)buffer), 0);

    sector.m_msgC.type = PLAYER_LOCATION_TYPE_SHIP;
    sector.m_msgC.name[0] = 0;
    head->type = MSG_LAND_SECTOR_ACTION_FINISHED;
    SD1_CHECK_INT(sector.ProcessMessage((LPBYTE)buffer), 0);
}

SD1_TEST(land_sector_execute_skips_missing_location_and_scan_model) {
    LAND_SECTOR sector;
    Group4LandApi api;
    Group4LandService service;
    Group4LandSound sound;
    GAME_ENTITY *player = (GAME_ENTITY *)calloc(1, sizeof(GAME_ENTITY));
    GAME_ENTITY *enemy = (GAME_ENTITY *)calloc(1, sizeof(GAME_ENTITY));
    player->m_pos.x = 0.0f;
    player->m_pos.y = 0.0f;
    player->m_pos.z = 0.0f;
    player->m_dir.y = 0.0f;
    enemy->m_pos.x = 0.0f;
    enemy->m_pos.y = 0.0f;
    enemy->m_pos.z = 0.3f;
    sector.m_api = &api;
    sector.m_renderService = &service;
    sector.m_soundService = &sound;
    sector.m_playerModel = player;
    sector.m_playerSpawned = 1;
    sector.m_locationLoaded = 1;
    sector.m_locationCount = 0;
    sector.m_displayedTargetId = -1;
    sector.m_lastExitId = -1;
    sector.m_effectsPending = 0;
    sector.m_realizePaused = 0;
    sector.m_msgB.type = 0;
    sector.m_soundTimer = 0;
    sector.m_makeLightActive = 0;
    sector.m_soundStarted = 0;
    api.m_zombiId = 5;
    api.m_scanHandle = 5;
    api.m_scanEntity = enemy;
    api.m_nextEntity = -1;

    SD1_CHECK_INT(sector.Execute(0), 1);
    SD1_CHECK_INT(sector.m_targetEntityId, 5);
    SD1_CHECK_INT(sector.m_displayedTargetId, -1);

    sector.m_targetEntityId = -1;
    sector.m_displayedTargetId = -1;
    api.m_scanEntity = 0;
    SD1_CHECK_INT(sector.Execute(0), 1);
    SD1_CHECK_INT(sector.m_targetEntityId, -1);
    free(player);
    free(enemy);
}

SD1_TEST(land_sector_idf_open_failure_cache_and_negative_records) {
    const char *validPath = "sd1_source\\BUILD\\behavior\\group4_land_idf.idf";
    const char *shortPath = "sd1_source\\BUILD\\behavior\\group4_land_short.idf";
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
    SD1_CHECK_INT(idf.Open("sd1_source\\BUILD\\behavior\\group4_missing_land.idf"), 0);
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

SD1_TEST(land_sector_loaders_handle_missing_and_malformed_data) {
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group4_land_tmp";
    landMakeDirectories("sd1_source\\BUILD\\behavior\\group4_land_tmp\\RESOURCE\\WORLDS\\locations\\snd");
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));

    LAND_SECTOR sector;
    Group4LandApi api;
    Group4LandService service;
    Group4LandSound sound;
    sector.m_api = &api;
    sector.m_renderService = &service;
    sector.m_soundService = &sound;
    api.m_renderService = &service;
    api.m_soundService = &sound;
    sector.m_alphaBlenderId = -1;
    sector.m_locationCount = 0;

    SD1_CHECK_INT(sector.LoadLocatinFile("missing"), 1);
    sector.LoadLocSound("missing");
    sector.m_locations[0].type = 99;
    FILE *emptyFile = fopen("empty.txt", "w");
    if (emptyFile)
    {
        sector.loadpoint(emptyFile, 0);
        fclose(emptyFile);
    }
    SD1_CHECK_INT(sector.m_locations[0].type, 99);

    Sd1IdfRecord goods[140];
    memset(goods, 0, sizeof(goods));
    for (int recordIndex = 0; recordIndex < 140; ++recordIndex)
    {
        goods[recordIndex].fieldCount = 3;
        goods[recordIndex].names[0] = "name";
        goods[recordIndex].values[0] = "g";
        goods[recordIndex].names[1] = "type";
        goods[recordIndex].values[1] = "1";
        goods[recordIndex].names[2] = "weight";
        goods[recordIndex].values[2] = "2";
    }
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\goods.idf", goods, 140), 1);
    sector.m_shipCapacity = 1234;
    sector.LoadGoodsWeight(); SD1_CHECK_INT(sector.m_types[0], 1);
    SD1_CHECK_INT(sector.m_weights[0], 2);
    SD1_CHECK_INT(sector.m_shipCapacity, 1234);

    Sd1IdfRecord malformedGood[1];
    memset(malformedGood, 0, sizeof(malformedGood));
    malformedGood[0].fieldCount = 1;
    malformedGood[0].names[0] = "name";
    malformedGood[0].values[0] = "only";
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\goods.idf", malformedGood, 1), 1);
    sector.LoadGoodsWeight();
    SD1_CHECK_INT(sector.m_types[0], 0);

    Sd1IdfRecord animTypes[1];
    memset(animTypes, 0, sizeof(animTypes));
    animTypes[0].fieldCount = 2;
    animTypes[0].names[0] = "name";
    animTypes[0].values[0] = "model.cff";
    animTypes[0].names[1] = "class";
    animTypes[0].values[1] = "2";
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\anim_types.idf", animTypes, 1), 1);
    SD1_CHECK_INT(sector.CheckModelType("some\\path\\model.cff"), 2);
    memset(animTypes, 0, sizeof(animTypes));
    animTypes[0].fieldCount = 1;
    animTypes[0].names[0] = "name";
    animTypes[0].values[0] = "model.cff";
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\anim_types.idf", animTypes, 1), 1);
    SD1_CHECK_INT(sector.CheckModelType("some\\path\\model.cff"), 0);

    FILE *soundFile = fopen("RESOURCE\\WORLDS\\locations\\snd\\loc.snd", "w");
    SD1_CHECK(soundFile != 0);
    if (soundFile)
    {
        for (int soundIndex = 0; soundIndex < 120; ++soundIndex)
            fputc('S', soundFile);
        for (int tokenIndex = 0; tokenIndex < 10; ++tokenIndex)
            fputs(" token", soundFile);
        fputc('\n', soundFile);
        fclose(soundFile);
    }
    sector.LoadLocSound("loc");
    SD1_CHECK_INT(strlen(sector.m_sound.soundNameA), LAND_SOUND_NAME_CAPACITY - 1);

    Sd1IdfRecord islands[1];
    memset(islands, 0, sizeof(islands));
    islands[0].fieldCount = 3;
    islands[0].names[0] = "name";
    islands[0].values[0] = "town";
    islands[0].names[1] = "town";
    islands[0].values[1] = "tpl";
    islands[0].names[2] = "nation";
    islands[0].values[2] = "1";
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\islands_x.idf", islands, 1), 1);
    FILE *locFile = fopen("RESOURCE\\WORLDS\\locations\\tpl.loc", "w");
    SD1_CHECK(locFile != 0);
    if (locFile)
    {
        fputs("pm null view street tav store ship town\n", locFile);
        fputs("pm null view street tav store ship town 0\n", locFile);
        fclose(locFile);
    }
    GAME_ENTITY *locationModel = (GAME_ENTITY *)calloc(1, sizeof(GAME_ENTITY));
    GAME_ENTITY *coordinatorModel = (GAME_ENTITY *)calloc(1, sizeof(GAME_ENTITY));
    api.m_locationModel = locationModel;
    api.m_coordinatorModel = coordinatorModel;
    api.m_alphaBlender = 0;
    api.m_gameConfig = &api.m_config;
    sector.m_alphaBlenderId = 5;
    sector.m_owner = 0;
    strcpy(sector.m_msgB.name, "town");
    sector.m_msgB.type = PLAYER_LOCATION_TYPE_STREET;
    sector.m_locationCount = 0;
    SD1_CHECK_INT(sector.LoadLocatinFile("town"), 0);
    SD1_CHECK_INT(sector.m_locationCount, 0);

    memset(islands, 0, sizeof(islands));
    islands[0].fieldCount = 3;
    islands[0].names[0] = "name";
    islands[0].values[0] = "";
    islands[0].names[1] = "town";
    islands[0].values[1] = "tpl";
    islands[0].names[2] = "nation";
    islands[0].values[2] = "1";
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\islands_x.idf", islands, 1), 1);
    sector.m_msgB.name[0] = 0;
    sector.m_locationCount = 0;
    SD1_CHECK_INT(sector.LoadLocatinFile(""), 0);

    DeleteFileA("RESOURCE\\WORLDS\\goods.idf");
    DeleteFileA("RESOURCE\\WORLDS\\anim_types.idf");
    DeleteFileA("RESOURCE\\WORLDS\\locations\\snd\\loc.snd");
    DeleteFileA("RESOURCE\\WORLDS\\islands_x.idf");
    DeleteFileA("RESOURCE\\WORLDS\\locations\\tpl.loc");
    DeleteFileA("empty.txt");
    SetCurrentDirectoryA(originalDirectory);
    free(locationModel);
    free(coordinatorModel);
}

SD1_TEST(land_sector_interact_handles_missing_ship_capacity_field) {
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group4_land_ship_tmp";
    landMakeDirectories("sd1_source\\BUILD\\behavior\\group4_land_ship_tmp\\RESOURCE\\WORLDS");
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));

    Sd1IdfRecord ships[1];
    memset(ships, 0, sizeof(ships));
    ships[0].fieldCount = 1;
    ships[0].names[0] = "filename";
    ships[0].values[0] = "ship";
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\ships.idf", ships, 1), 1);

    LAND_SECTOR sector;
    Group4LandApi api;
    Group4LandService service;
    Group4LandSound sound;
    PLAYER *player = (PLAYER *)calloc(1, sizeof(PLAYER));
    strcpy(player->m_ship.m_model, "ship");
    sector.m_api = &api;
    sector.m_renderService = &service;
    sector.m_soundService = &sound;
    sector.m_owner = player;
    sector.m_exitPopupActive = 1;
    strcpy(sector.m_selectedName, "sea");
    sector.m_shipCapacity = 1;
    sector.m_targetEntityId = -1;
    sector.m_msgB.type = PLAYER_LOCATION_TYPE_STREET;
    char buffer[64];
    memset(buffer, 0, sizeof(buffer));
    ((MESSAGE_HEAD *)buffer)->type = MSG_LAND_SECTOR_INTERACT;

    SD1_CHECK_INT(sector.ProcessMessage((LPBYTE)buffer), 0);
    SD1_CHECK_INT(sector.m_shipCapacity, 1);

    DeleteFileA("RESOURCE\\WORLDS\\ships.idf");
    SetCurrentDirectoryA(originalDirectory);
    free(player);
}
