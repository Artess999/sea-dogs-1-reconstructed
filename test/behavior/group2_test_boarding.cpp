#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "Boarding.h"
#include "idf_test_writer.h"

class BoardingTestService : public FakeService
{
public:
    BoardingTestService()
    {
        removeCount = 0;
    }
    virtual long LoadTextureResource(dword) { return 1; }
    virtual void RemoveLight(dword) { ++removeCount; }
    int removeCount;
};

class BoardingTestApi : public FakeVapi
{
public:
    BoardingTestApi()
    {
        deleteCount = 0;
        createCount = 0;
        font = 0;
        fontIndex = 5;
        service = 0;
    }
    virtual long GetLayerId() { return 0; }
    virtual void *GetCoreInterface(long) { return this; }
    virtual long Send_Message(long, long, long, char *, ...) { return 0; }
    virtual dword DeleteEntity(dword) { ++deleteCount; return 0; }
    virtual long CreateEntityDefault(const char *, long, long)
    {
        ++createCount;
        return createCount;
    }
    virtual long LoadFont(const char *, const char *) { return fontIndex; }
    virtual void *GetFont(dword) { return font; }
    virtual long MeasureText(long, const char *) { return 10; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return service;
        return 0;
    }
    int deleteCount;
    int createCount;
    void *font;
    long fontIndex;
    BoardingTestService *service;
};

SD1_TEST(boarding_idf_bounds_and_cache)
{
    const char *path = "sd1_source\\BUILD\\behavior_group2\\group2_boarding.idf";
    Sd1IdfRecord records[2];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 1;
    records[0].names[0] = "name";
    records[0].values[0] = "first";
    records[1].fieldCount = 1;
    records[1].names[0] = "name";
    records[1].values[0] = "second";
    SD1_CHECK_INT(Sd1WriteIdfFile(path, records, 2), 1);

    IDF idf;
    SD1_CHECK_INT(idf.Open(path), 1);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.LoadRecord(1), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 1);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(-1), 0);
    SD1_CHECK(idf.FindField(-1, "name") == 0);
    SD1_CHECK(idf.NextField(-1, "name") == 0);
    idf.Close();

    SD1_CHECK_INT(idf.Open("Z:\\group2_missing_boarding.idf"), 0);
    SD1_CHECK_INT((int)idf.m_hFile, 0);
    idf.Close();
    DeleteFileA(path);
}

SD1_TEST(boarding_actor_unknown_action_is_rejected)
{
    char playerStorage[sizeof(PLAYER)];
    memset(playerStorage, 0, sizeof(playerStorage));
    PLAYER *player = (PLAYER *)playerStorage;
    CBOARDING_HUD hud;
    CActorController controller(0, player, &hud);
    controller.m_currentAction = -1;
    SD1_CHECK_INT(controller.StartAction(0x1234, 0.0f, 0.5f, 0), 0);
    SD1_CHECK_INT(controller.m_currentAction, -1);
    SD1_CHECK_INT(controller.StartAction(0, 0.0f, 0.5f, 0), 1);
    SD1_CHECK_INT(controller.m_currentAction, -1);
}

SD1_TEST(boarding_end_boarding_name_append_is_bounded)
{
    BoardingTestApi api;
    BoardingTestService service;
    api.service = &service;
    char playerStorage[sizeof(PLAYER)];
    memset(playerStorage, 0, sizeof(playerStorage));
    PLAYER *player = (PLAYER *)playerStorage;
    player->m_ship.m_crewCur = 1;

    CBoarding *boarding = new CBoarding;
    boarding->m_api = &api;
    boarding->m_owner = player;
    boarding->m_rival = 0;
    strcpy(player->m_profile.m_location.m_name, "fort");
    player->m_profile.m_location.m_type = PLAYER_LOCATION_TYPE_FORT;
    boarding->EndBoarding();
    SD1_CHECK_STR(player->m_profile.m_location.m_name, "fort_");

    boarding->m_ended = 0;
    memset(player->m_profile.m_location.m_name, 'A', sizeof(player->m_profile.m_location.m_name));
    player->m_profile.m_location.m_name[sizeof(player->m_profile.m_location.m_name) - 1] = 0;
    player->m_profile.m_location.m_type = PLAYER_LOCATION_TYPE_FORT;
    boarding->EndBoarding();
    SD1_CHECK_INT((int)strlen(player->m_profile.m_location.m_name),
                  (int)sizeof(player->m_profile.m_location.m_name) - 1);
    SD1_CHECK_INT(player->m_profile.m_location.m_name[sizeof(player->m_profile.m_location.m_name) - 1], 0);
    delete boarding;
}

SD1_TEST(boarding_load_man_deletes_created_model_on_error)
{
    char originalDir[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDir), originalDir);
    const char *workDir = "sd1_source\\BUILD\\behavior_group2\\boardingwork";
    CreateDirectoryA(workDir, 0);
    SetCurrentDirectoryA(workDir);

    BoardingTestApi api;
    BoardingTestService service;
    api.service = &service;
    char playerStorage[sizeof(PLAYER)];
    memset(playerStorage, 0, sizeof(playerStorage));
    PLAYER *player = (PLAYER *)playerStorage;
    CBoarding *boarding = new CBoarding;
    boarding->m_api = &api;
    char name[MAX_PATH];
    name[0] = 0;
    SD1_CHECK_INT(boarding->LoadMan(player, name), -1);
    SD1_CHECK_INT(api.deleteCount, 1);
    delete boarding;
    SetCurrentDirectoryA(originalDir);
}

SD1_TEST(boarding_hud_setup_guards_null_font)
{
    BoardingTestApi api;
    BoardingTestService service;
    api.service = &service;
    api.font = 0;
    char playerStorage[sizeof(PLAYER)];
    memset(playerStorage, 0, sizeof(playerStorage));
    PLAYER *player = (PLAYER *)playerStorage;
    CBOARDING_HUD hud;
    SD1_CHECK_INT(hud.Setup(&api, &service, player, 0.0f, 0.0f, 1), 0);
}

SD1_TEST(boarding_load_action_file_returns_success)
{
    char originalDir[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDir), originalDir);
    const char *workDir = "sd1_source\\BUILD\\behavior_group2\\boardingwork";
    CreateDirectoryA(workDir, 0);
    char resourceDir[MAX_PATH];
    sprintf(resourceDir, "%s\\resource", workDir);
    CreateDirectoryA(resourceDir, 0);
    char worldsDir[MAX_PATH];
    sprintf(worldsDir, "%s\\worlds", resourceDir);
    CreateDirectoryA(worldsDir, 0);
    char charactersDir[MAX_PATH];
    sprintf(charactersDir, "%s\\characters", worldsDir);
    CreateDirectoryA(charactersDir, 0);
    SetCurrentDirectoryA(workDir);
    SD1_CHECK_INT(Sd1WriteIdfFile("resource\\worlds\\characters\\g2empty_b.idf", 0, 0), 1);

    char playerStorage[sizeof(PLAYER)];
    memset(playerStorage, 0, sizeof(playerStorage));
    PLAYER *player = (PLAYER *)playerStorage;
    CBOARDING_HUD hud;
    CActorController controller(0, player, &hud);
    SD1_CHECK_INT(controller.LoadActionFile("g2empty"), 1);
    SD1_CHECK_INT(controller.m_actionCount, 0);
    DeleteFileA("resource\\worlds\\characters\\g2empty_b.idf");
    DeleteFileA("board.log");
    SetCurrentDirectoryA(originalDir);
}
