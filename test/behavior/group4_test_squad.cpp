#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "fake_api.h"
#include "SQUAD_CONTROL/SQUAD_CONTROL.h"
#include "idf_test_writer.h"

static KEY_TABLE *g_squadControls = 0;
static PLAYER *g_squadPlayer = 0;
static VAPI_DISPATCH_TABLE g_squadDispatchTable;
static long __cdecl Group4SquadSendMessage(void *, long message, long, long, char *, ...)
{
    if (message == MSG_CORE_GET_CONTROLS)
        return (long)g_squadControls;
    if (message == MSG_CORE_GET_PLAYER)
        return (long)g_squadPlayer;
    return 0;
}

struct Group4SquadDispatchObject
{
    VAPI_DISPATCH_TABLE *table;
};

class Group4SquadService : public FakeService
{
public:
    Group4SquadService() : m_drawCount(0)
    {
    }

    virtual long LoadTextureResource(dword)
    {
        return 1;
    }

    virtual void DrawProjectedTriangles(dword, dword)
    {
        ++m_drawCount;
    }

    int m_drawCount;
};

class Group4SquadVapi : public FakeVapi
{
public:
    Group4SquadVapi()
        : m_service(0), m_sound(0), m_config(0), m_player(0), m_dispatch(0), m_createdId(77), m_deleteCount(0),
          m_deletedHandle(0), m_zeroSetEventCount(0), m_zeroSetWatcherCount(0), m_getEntity(0)
    {
        memset(&m_apiConfig, 0, sizeof(m_apiConfig));
    }

    virtual long GetLayerId()
    {
        return 0;
    }

    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return m_service;
        if (interfaceType == 3)
            return m_sound;
        return 0;
    }

    virtual void *GetLog()
    {
        return 0;
    }

    virtual void *GetCoreInterface(long)
    {
        return m_dispatch;
    }

    virtual void *GetGameConfig()
    {
        return m_config;
    }

    virtual long CreateEntityDefault(const char *, long, long)
    {
        return m_createdId;
    }

    virtual dword DeleteEntity(dword handle)
    {
        ++m_deleteCount;
        m_deletedHandle = handle;
        return 1;
    }

    virtual long SetEvent(long add, long, long, long, long)
    {
        if (add == 0)
            ++m_zeroSetEventCount;
        return 1;
    }

    virtual long SetWatcher(long add, long, long)
    {
        if (add == 0)
            ++m_zeroSetWatcherCount;
        return 1;
    }

    virtual void GetScreenSize(void *)
    {
    }

    virtual long MeasureCurrentText(char *text)
    {
        return text ? (long)strlen(text) : 0;
    }

    virtual dword GetEntity(dword)
    {
        return (dword)m_getEntity;
    }

    Group4SquadService *m_service;
    SOUND_API *m_sound;
    ENGINE_CONFIG *m_config;
    PLAYER *m_player;
    void *m_dispatch;
    ENGINE_CONFIG m_apiConfig;
    long m_createdId;
    int m_deleteCount;
    dword m_deletedHandle;
    int m_zeroSetEventCount;
    int m_zeroSetWatcherCount;
    GAME_ENTITY *m_getEntity;
};

static int squadAllZeroBytes(const void *data, int size)
{
    const unsigned char *bytes = (const unsigned char *)data;
    for (int i = 0; i < size; ++i)
    {
        if (bytes[i] != 0)
            return 0;
    }
    return 1;
}

SD1_TEST(squad_quad_setup_failure_initializes_faces_and_skips_draw)
{
    Group4SquadService service;
    SQC_QUAD quad;
    SD1_CHECK(squadAllZeroBytes(quad.m_faces, sizeof(quad.m_faces)));
    RECT rect;
    rect.left = 0;
    rect.top = 0;
    rect.right = 64;
    rect.bottom = 50;
    SD1_CHECK_INT(quad.Setup(-1, rect, &service), 0);
    SD1_CHECK(squadAllZeroBytes(quad.m_faces, sizeof(quad.m_faces)));
    quad.Draw();
    SD1_CHECK_INT(service.m_drawCount, 0);
    SD1_CHECK_INT(quad.Setup(5, rect, &service), 1);
    SD1_CHECK(quad.m_faces[0].x == 0.0f);
    quad.Draw();
    SD1_CHECK_INT(service.m_drawCount, 2);
}

SD1_TEST(squad_command_set_text_is_bounded)
{
    SQC_COMMAND command;
    Group4SquadVapi api;
    command.m_api = &api;
    command.m_font = 1;
    char longText[160];
    memset(longText, 'X', 120);
    longText[120] = 0;
    SD1_CHECK_INT(command.SetText(longText), SQUAD_CONTROL_TEXT_CAPACITY - 1);
    SD1_CHECK_INT(strlen(command.m_text), SQUAD_CONTROL_TEXT_CAPACITY - 1);
    SD1_CHECK_INT(command.m_text[5], (int)'X');
    SD1_CHECK_INT(command.m_text[SQUAD_CONTROL_TEXT_CAPACITY - 1], 0);
    SD1_CHECK_INT(command.m_textWidth, SQUAD_CONTROL_TEXT_CAPACITY - 1);
}

SD1_TEST(squad_ui_destructors_are_safe_without_init)
{
    SQC_SHIP_DATA *shipData = new SQC_SHIP_DATA;
    SD1_CHECK_INT(shipData->m_font, INVALID_FONT);
    SD1_CHECK(shipData->m_api == 0);
    delete shipData;

    SQC_SHIP_INFO *shipInfo = new SQC_SHIP_INFO;
    SD1_CHECK_INT(shipInfo->m_font, INVALID_FONT);
    delete shipInfo;

    SQC_COMMAND *command = new SQC_COMMAND;
    SD1_CHECK_INT(command->m_font, INVALID_FONT);
    delete command;

    SQUAD_CONTROL *control = new SQUAD_CONTROL;
    delete control;
}

SD1_TEST(squad_ship_data_draw_returns_zero_without_ship)
{
    SQC_SHIP_DATA data;
    Group4SquadVapi api;
    RECT rect;
    rect.left = 0;
    rect.top = 0;
    rect.right = 64;
    rect.bottom = 50;
    SD1_CHECK_INT(data.Draw(&rect), 0);
    data.m_api = &api;
    SD1_CHECK_INT(data.Draw(&rect), 0);
}

SD1_TEST(squad_init_rejects_missing_player_and_rolls_back_on_config_failure)
{
    g_squadDispatchTable.Send_Message = Group4SquadSendMessage;
    Group4SquadDispatchObject dispatchObject;
    dispatchObject.table = &g_squadDispatchTable;

    Group4SquadService service;
    SOUND_API sound;
    Group4SquadVapi api;
    api.m_service = &service;
    api.m_sound = &sound;
    api.m_dispatch = &dispatchObject;
    KEY_TABLE controls;
    g_squadControls = &controls;
    g_squadPlayer = 0;

    SQUAD_CONTROL *noPlayer = new SQUAD_CONTROL;
    noPlayer->m_id = 123;
    SD1_CHECK_INT(noPlayer->Init(&api), 0);
    SD1_CHECK_INT(api.m_zeroSetEventCount, 0);
    delete noPlayer;

    PLAYER *player = (PLAYER *)calloc(1, sizeof(PLAYER));
    g_squadPlayer = player;
    api.m_config = 0;
    SQUAD_CONTROL *failed = new SQUAD_CONTROL;
    failed->m_id = 123;
    SD1_CHECK_INT(failed->Init(&api), 0);
    SD1_CHECK_INT(api.m_deleteCount, 1);
    SD1_CHECK_INT(api.m_deletedHandle, 77);
    SD1_CHECK_INT(api.m_zeroSetEventCount, 4);
    SD1_CHECK_INT(api.m_zeroSetWatcherCount, 1);
    SD1_CHECK_INT(failed->m_markerHandle, 0);
    delete failed;
    free(player);
}

SD1_TEST(squad_realize_handles_missing_player)
{
    SQUAD_CONTROL *control = new SQUAD_CONTROL;
    Group4SquadService service;
    Group4SquadVapi api;
    api.m_service = &service;
    control->m_api = &api;
    control->m_renderService = &service;
    control->m_playerShip = 0;
    control->m_hideInterface = 0;
    control->m_viewMode = 1;
    control->m_uiMode = 2;
    control->m_showCommand = 0;
    control->m_shipCount = 0;
    SD1_CHECK_INT(control->Realize(0, 0), 0);
    delete control;
}

SD1_TEST(squad_idf_open_failure_cache_and_negative_records)
{
    const char *validPath = "sd1_source\\BUILD\\behavior\\group4_squad_idf.idf";
    const char *shortPath = "sd1_source\\BUILD\\behavior\\group4_squad_short.idf";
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
    SD1_CHECK_INT(idf.Open("sd1_source\\BUILD\\behavior\\group4_missing_squad.idf"), 0);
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
