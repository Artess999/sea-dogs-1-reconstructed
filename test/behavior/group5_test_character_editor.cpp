#include "test_framework.h"
#include <windows.h>
#include <new.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "CHARACTER_EDITOR.h"
#include "idf_test_writer.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"

class Group5CharacterService : public FakeService
{
public:
    Group5CharacterService() { textureLoads = 0; }
    virtual long LoadTextureResource(dword)
    {
        ++textureLoads;
        return 1;
    }
    int textureLoads;
};

class Group5CharacterApi : public FakeVapi
{
public:
    Group5CharacterApi()
    {
        service = 0;
        font = 0;
        nextHandle = 500;
        garbageDeleteCount = 0;
        captureText[0] = 0;
        for (int i = 0; i < CHARACTER_EDITOR_FIELD_COUNT; ++i)
            editTexts[i] = "";
    }

    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType) { return interfaceType == 2 ? service : 0; }
    virtual void *GetCoreInterface(long) { return this; }
    virtual void *GetFont(dword) { return font; }
    virtual void GetScreenSize(void *screenSize)
    {
        long *size = (long *)screenSize;
        size[0] = 800;
        size[1] = 600;
    }
    virtual void SetFrameFlags(dword) {}
    virtual long CreateEntityDefault(const char *, long, long) { return nextHandle++; }
    virtual dword DeleteEntity(dword handle)
    {
        if (handle == 0x7F7F7F7Fu)
            ++garbageDeleteCount;
        return 0;
    }
    virtual dword GetEntity(dword) { return 0; }
    virtual long SetWatcher(long, long, long) { return 0; }
    virtual dword __cdecl Send_Command(long, long, long, char *, ...) { return 0; }
    virtual long __cdecl Send_Message(long message, long destination, long, char *fmt, ...)
    {
        va_list args;
        va_start(args, fmt);
        if (message == MSG_XWINDOWS_GET_TEXT)
        {
            va_end(args);
            int index = (int)destination - 1000;
            if (index >= 0 && index < CHARACTER_EDITOR_FIELD_COUNT)
                return (long)editTexts[index];
            return 0;
        }
        if (message == MSG_XWINDOWS_SET_STRING && fmt && fmt[0] == 's')
        {
            va_arg(args, int);
            const char *text = va_arg(args, const char *);
            if (text)
            {
                strncpy(captureText, text, sizeof(captureText) - 1);
                captureText[sizeof(captureText) - 1] = 0;
            }
        }
        va_end(args);
        return 0;
    }

    Group5CharacterService *service;
    ENGINE_FONT_DATA *font;
    int nextHandle;
    int garbageDeleteCount;
    const char *editTexts[CHARACTER_EDITOR_FIELD_COUNT];
    char captureText[1024];
};

static char g_ceOldDirectory[MAX_PATH];
static const char g_ceTempDirectory[] = "C:\\Users\\Artem\\AppData\\Local\\Temp\\g5ce";

static void enterCharacterDirectory()
{
    GetCurrentDirectoryA(sizeof(g_ceOldDirectory), g_ceOldDirectory);
    CreateDirectoryA(g_ceTempDirectory, 0);
    CreateDirectoryA("C:\\Users\\Artem\\AppData\\Local\\Temp\\g5ce\\resource", 0);
    CreateDirectoryA("C:\\Users\\Artem\\AppData\\Local\\Temp\\g5ce\\resource\\characters", 0);
    CreateDirectoryA("C:\\Users\\Artem\\AppData\\Local\\Temp\\g5ce\\RESOURCE", 0);
    CreateDirectoryA("C:\\Users\\Artem\\AppData\\Local\\Temp\\g5ce\\RESOURCE\\DIALOGS", 0);
    SetCurrentDirectoryA(g_ceTempDirectory);
}

static void leaveCharacterDirectory()
{
    SetCurrentDirectoryA(g_ceOldDirectory);
}

static void initializeEditorHandles(CHARACTER_EDITOR *editor)
{
    editor->m_bg = -1;
    editor->m_model = -1;
    editor->m_rightList = -1;
    editor->m_hmenu = -1;
    editor->m_charList = -1;
    editor->m_addressHandle = -1;
    editor->m_page = 0;
    for (int i = 0; i < CHARACTER_EDITOR_FIELD_COUNT; ++i)
    {
        editor->m_labelHandles[i] = -1;
        editor->m_valueHandles[i] = -1;
        editor->m_buttonHandles[i] = -1;
    }
    memset(editor->m_values, 0, sizeof(editor->m_values));
    memset(&editor->m_islandInfo, 0, sizeof(editor->m_islandInfo));
    memset(&editor->m_rectList, 0, sizeof(editor->m_rectList));
    memset(&editor->m_rectBg, 0, sizeof(editor->m_rectBg));
    memset(&editor->m_rectRight, 0, sizeof(editor->m_rectRight));
}

SD1_TEST(character_init_initializes_right_list)
{
    Group5CharacterService service;
    Group5CharacterApi api;
    ENGINE_FONT_DATA font;
    memset(&font, 0, sizeof(font));
    font.m_fontHeight = 12;
    api.service = &service;
    api.font = &font;

    char storage[sizeof(CHARACTER_EDITOR)];
    memset(storage, 0x7F, sizeof(storage));
    CHARACTER_EDITOR *editor = new (storage) CHARACTER_EDITOR;
    SD1_CHECK_INT(editor->Init(&api), 1);
    SD1_CHECK_INT(api.garbageDeleteCount, 0);
    SD1_CHECK(editor->m_rightList > 0);
}

SD1_TEST(character_save_bounds_profile_strings)
{
    enterCharacterDirectory();
    Group5CharacterService service;
    Group5CharacterApi api;
    api.service = &service;

    static char longTitle[400];
    static char longName[400];
    static char longModel[400];
    static char longShip[400];
    static char longSpeech[400];
    static char longDialog[400];
    memset(longTitle, 'T', sizeof(longTitle) - 1);
    longTitle[sizeof(longTitle) - 1] = 0;
    memset(longName, 'N', sizeof(longName) - 1);
    longName[sizeof(longName) - 1] = 0;
    memset(longModel, 'M', sizeof(longModel) - 1);
    longModel[sizeof(longModel) - 1] = 0;
    memset(longShip, 'S', sizeof(longShip) - 1);
    longShip[sizeof(longShip) - 1] = 0;
    memset(longSpeech, 'P', sizeof(longSpeech) - 1);
    longSpeech[sizeof(longSpeech) - 1] = 0;
    memset(longDialog, 'D', sizeof(longDialog) - 1);
    longDialog[sizeof(longDialog) - 1] = 0;
    for (int i = 0; i < CHARACTER_EDITOR_FIELD_COUNT; ++i)
        api.editTexts[i] = "0";
    api.editTexts[0] = longTitle;
    api.editTexts[1] = longName;
    api.editTexts[5] = longModel;
    api.editTexts[7] = longShip;
    api.editTexts[8] = longSpeech;
    api.editTexts[6] = longDialog;
    api.editTexts[4] = "1";
    api.editTexts[10] = "NPC";
    api.editTexts[11] = g_ranks[0];

    CHARACTER_EDITOR *editor = new CHARACTER_EDITOR;
    initializeEditorHandles(editor);
    editor->m_api = &api;
    editor->m_id = 1;
    for (int editorFieldIndex = 0; editorFieldIndex < CHARACTER_EDITOR_FIELD_COUNT; ++editorFieldIndex)
        editor->m_valueHandles[editorFieldIndex] = 1000 + editorFieldIndex;
    g_characterData.m_profile.m_unk_1B8 = 0x13572468;
    g_characterData.m_profile.m_nodeHandle = 0x24681357;

    SD1_CHECK_INT(editor->SaveCharacter(), 1);
    SD1_CHECK_INT(strlen(g_characterData.m_profile.m_title), PLAYER_PROFILE_TITLE_CAPACITY - 1);
    SD1_CHECK_INT(strlen(g_characterData.m_profile.m_name), PLAYER_PROFILE_NAME_CAPACITY - 1);
    SD1_CHECK_INT(strlen(g_characterData.m_profile.m_model), PLAYER_PROFILE_MODEL_CAPACITY - 1);
    SD1_CHECK_INT(strlen(g_characterData.m_profile.m_shipName), PLAYER_PROFILE_SHIP_NAME_CAPACITY - 1);
    SD1_CHECK_INT(strlen(g_characterData.m_profile.m_speech), PLAYER_PROFILE_SPEECH_CAPACITY - 1);
    SD1_CHECK_INT(strlen(g_characterData.m_profile.m_dialogFile), PLAYER_PROFILE_DIALOG_FILE_CAPACITY - 1);
    SD1_CHECK_INT(g_characterData.m_profile.m_unk_1B8, 0x13572468);
    SD1_CHECK_INT(g_characterData.m_profile.m_nodeHandle, 0x24681357);
    SD1_CHECK_INT(strlen(editor->m_values[1]), CHARACTER_EDITOR_FIELD_TEXT_CAPACITY - 1);

    char filePath[256];
    sprintf(filePath, "resource\\characters\\%s.mtx", g_characterData.m_profile.m_name);
    DeleteFileA(filePath);
    leaveCharacterDirectory();
}

static void writePlayerFile(const char *name, PLAYER &source, int overrideSlot)
{
    int size = 0;
    void *data = source.SerializeData(&size);
    if (!data)
        return;
    if (overrideSlot >= 0)
        ((PLAYER_RECORD *)data)->slot = overrideSlot;
    char path[256];
    sprintf(path, "resource\\characters\\%s.mtx", name);
    FILE *file = fopen(path, "wb");
    if (file)
    {
        fwrite(data, 1, size, file);
        fclose(file);
    }
    free(data);
}

SD1_TEST(character_load_rejects_truncated_file_and_closes_handle)
{
    enterCharacterDirectory();
    char path[256];
    strcpy(path, "resource\\characters\\short.mtx");
    FILE *file = fopen(path, "wb");
    SD1_CHECK(file != 0);
    if (file)
    {
        dword tag = sizeof(PLAYER_RECORD);
        fwrite(&tag, sizeof(tag), 1, file);
        fclose(file);
    }
    Group5CharacterService service;
    Group5CharacterApi api;
    api.service = &service;
    CHARACTER_EDITOR *editor = new CHARACTER_EDITOR;
    initializeEditorHandles(editor);
    editor->m_api = &api;
    editor->m_id = 1;
    SD1_CHECK_INT(editor->LoadCharacter("short"), 0);
    SD1_CHECK(DeleteFileA(path) != 0);
    leaveCharacterDirectory();
}

SD1_TEST(character_load_bounds_rank_index)
{
    enterCharacterDirectory();
    PLAYER source;
    memset(&source.m_profile, 0, sizeof(source.m_profile));
    strcpy(source.m_profile.m_name, "slotholder");
    strcpy(source.m_profile.m_title, "title");
    source.m_profile.m_rankNum = 1;
    source.m_slotBlock.m_slot = 100;
    writePlayerFile("slotholder", source, -1);

    Group5CharacterService service;
    Group5CharacterApi api;
    api.service = &service;
    CHARACTER_EDITOR *editor = new CHARACTER_EDITOR;
    initializeEditorHandles(editor);
    editor->m_api = &api;
    editor->m_id = 1;
    SD1_CHECK_INT(editor->LoadCharacter("slotholder"), 1);
    SD1_CHECK_STR(editor->m_values[11], "");
    SD1_CHECK_INT(g_characterData.m_slotBlock.m_slot, -1);
    DeleteFileA("resource\\characters\\slotholder.mtx");
    leaveCharacterDirectory();
}

SD1_TEST(character_load_round_trip_from_file)
{
    enterCharacterDirectory();
    PLAYER source;
    memset(&source.m_profile, 0, sizeof(source.m_profile));
    strcpy(source.m_profile.m_title, "captain");
    strcpy(source.m_profile.m_model, "model");
    source.m_profile.m_rankNum = 1;
    source.m_slotBlock.m_slot = 0;
    writePlayerFile("loadme", source, -1);

    Group5CharacterService service;
    Group5CharacterApi api;
    api.service = &service;
    CHARACTER_EDITOR *editor = new CHARACTER_EDITOR;
    initializeEditorHandles(editor);
    editor->m_api = &api;
    editor->m_id = 1;
    SD1_CHECK_INT(editor->LoadCharacter("loadme"), 1);
    SD1_CHECK_STR(editor->m_values[0], "captain");
    SD1_CHECK_STR(editor->m_values[1], "loadme");
    SD1_CHECK_STR(editor->m_values[5], "model");
    SD1_CHECK_STR(editor->m_values[11], g_ranks[1]);
    DeleteFileA("resource\\characters\\loadme.mtx");
    leaveCharacterDirectory();
}

SD1_TEST(character_deserialize_negative_rank_uses_default_experience)
{
    PLAYER source;
    memset(&source.m_profile, 0, sizeof(source.m_profile));
    source.m_profile.m_rankNum = -1;
    int size = 0;
    void *data = source.SerializeData(&size);
    SD1_CHECK(data != 0);
    if (data)
    {
        PLAYER restored;
        SD1_CHECK_INT(restored.DeserializeData(data), 0);
        SD1_CHECK_INT(restored.m_nextRank, 3000);
        free(data);
    }
}

SD1_TEST(character_dialog_list_bounds_long_names)
{
    enterCharacterDirectory();
    Group5CharacterService service;
    Group5CharacterApi api;
    api.service = &service;
    CHARACTER_EDITOR *editor = new CHARACTER_EDITOR;
    initializeEditorHandles(editor);
    editor->m_api = &api;
    editor->m_id = 1;

    char prefix[196];
    memset(prefix, 'a', sizeof(prefix) - 1);
    prefix[sizeof(prefix) - 1] = 0;
    strcpy(editor->m_values[1], prefix);
    char filePath[512];
    sprintf(filePath, "RESOURCE\\DIALOGS\\%s_x.d", prefix);
    FILE *file = fopen(filePath, "wb");
    SD1_CHECK(file != 0);
    if (file)
        fclose(file);

    SD1_CHECK_INT(editor->BuildDialogList("dialogs", "*.d"), 1);
    SD1_CHECK_STR(api.captureText, "x.dlg");
    DeleteFileA(filePath);

    memset(editor->m_values[1], 'z', CHARACTER_EDITOR_FIELD_TEXT_CAPACITY - 2);
    editor->m_values[1][CHARACTER_EDITOR_FIELD_TEXT_CAPACITY - 1] = 0;
    SD1_CHECK_INT(editor->BuildDialogList("dialogs", "*.d"), 0);
    delete editor;
    leaveCharacterDirectory();
}

SD1_TEST(idf_open_failure_negative_index_and_cache_record)
{
    const char *badPath = "sd1_source\\BUILD\\behavior\\group5_ce_bad.idf";
    FILE *bad = fopen(badPath, "wb");
    SD1_CHECK(bad != 0);
    if (bad)
    {
        dword header0 = 0;
        int recordCount = 0x7FFFFFFF;
        dword header2 = 0;
        fwrite(&header0, sizeof(header0), 1, bad);
        fwrite(&recordCount, sizeof(recordCount), 1, bad);
        fwrite(&header2, sizeof(header2), 1, bad);
        fclose(bad);
        IDF badIdf;
        SD1_CHECK_INT(badIdf.Open(badPath), 0);
        SD1_CHECK(badIdf.m_hFile == 0);
        SD1_CHECK(DeleteFileA(badPath) != 0);
    }

    const char *path = "sd1_source\\BUILD\\behavior\\group5_ce_ok.idf";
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
    SD1_CHECK_INT(idf.LoadRecord(1), 1);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(-1), 0);
    SD1_CHECK_STR(idf.FindField(1, "name"), "second");
    idf.Close();
    DeleteFileA(path);
}
