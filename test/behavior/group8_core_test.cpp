#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include "fake_api.h"
#include "fake_api2d.h"
#include "CORE/CORE.h"
#include "message_cursor.h"
#include "CORE/b_run_internal.h"

class RecordingSound : public SOUND_API
{
public:
    int m_controlMusicCalls;
    dword m_lastControlMusic;
    float m_progress;

    RecordingSound() : m_controlMusicCalls(0), m_lastControlMusic(0), m_progress(-1.0f)
    {
    }

    virtual void ControlMusic(dword value)
    {
        ++m_controlMusicCalls;
        m_lastControlMusic = value;
    }

    virtual float GetMusicProgress(dword name)
    {
        char *buffer = (char *)name;
        if (buffer)
            buffer[0] = 0;
        return m_progress;
    }
};

static int WriteBytes(const char *path, const void *data, dword size)
{
    HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (file == INVALID_HANDLE_VALUE)
        return 0;
    DWORD written = 0;
    BOOL ok = WriteFile(file, data, size, &written, 0);
    CloseHandle(file);
    return ok && written == size;
}

static void PrepareLcore(LCORE *core)
{
    core->m_screenTexture = -1;
    core->m_renderer = 0;
    core->m_audio = 0;
    core->m_players = 0;
    core->m_playerCount = 0;
    core->m_scriptCount = 0;
    for (int i = 0; i < (int)(CORE_LOADING_TEXTURE_COUNT); ++i)
        g_loadingTextures[i] = -1;
}

static void ReleaseLcoreScripts(LCORE *core)
{
    core->m_scriptCount = 0;
}

SD1_TEST(group8_date_format_month_bounds)
{
    GAME_DATE date;
    char buffer[128];
    date.Set(2020, 1, 15, 12, 30);
    date.Format(buffer);
    SD1_CHECK_STR(buffer, "January 15, 2020, 12.30");
    date.Set(2020, 12, 31, 23, 59);
    date.Format(buffer);
    SD1_CHECK_STR(buffer, "December 31, 2020, 23.59");
    date.Set(2020, 13, 1, 0, 0);
    date.Format(buffer);
    SD1_CHECK_STR(buffer, "January 1, 2020, 0.0");
    date.Set(2020, 0, 1, 0, 0);
    date.Format(buffer);
    SD1_CHECK_STR(buffer, "January 1, 2020, 0.0");
}

SD1_TEST(group8_parse_quoted_value_bounds)
{
    char input[512];
    memset(input, 'A', sizeof(input));
    input[0] = '"';
    input[500] = '"';
    input[501] = 0;
    char *cursor = input;
    int remain = 501;
    char out[24];
    memset(out, 'Z', sizeof(out));
    SD1_CHECK(ParseQuotedValue(&cursor, &remain, out, sizeof(out)));
    SD1_CHECK_INT(strlen(out), sizeof(out) - 1);
    SD1_CHECK_INT(out[sizeof(out) - 1], 0);
    SD1_CHECK_INT(out[sizeof(out) - 2], 'A');

    char shortInput[] = "\"hello\"";
    cursor = shortInput;
    remain = 7;
    SD1_CHECK(ParseQuotedValue(&cursor, &remain, out, sizeof(out)));
    SD1_CHECK_STR(out, "hello");
}

SD1_TEST(group8_parse_location_delimiter_scan)
{
    CORE_ACTION action;
    PLAYER_LOCATION location;
    char noDot[] = "Harbor";
    memset(&location, 0, sizeof(location));
    location.m_type = 55;
    SD1_CHECK_INT(action.ParseLocation(&location, noDot), 1);
    SD1_CHECK_STR(location.m_name, "Harbor");
    SD1_CHECK_INT(location.m_type, PLAYER_LOCATION_TYPE_VOID);

    char withType[] = "PortTown.street";
    SD1_CHECK_INT(action.ParseLocation(&location, withType), 1);
    SD1_CHECK_STR(location.m_name, "PortTown");
    SD1_CHECK_INT(location.m_type, PLAYER_LOCATION_TYPE_STREET);

    char noType[] = "PortTown.";
    SD1_CHECK_INT(action.ParseLocation(&location, noType), 1);
    SD1_CHECK_STR(location.m_name, "PortTown");
    SD1_CHECK_INT(location.m_type, PLAYER_LOCATION_TYPE_VOID);
}

SD1_TEST(group8_run_action_invalid_dlink_does_not_scan_past_end)
{
    PLAYER player;
    PLAYER *players[1];
    players[0] = &player;
    g_action.SetData(&player, players, 1, 0);
    g_action.m_logEnabled = 0;
    char command[] = "SET State \"1\" DLink \"abc\"";
    SD1_CHECK_INT(g_action.RunAction(command), 1);
}

SD1_TEST(group8_run_action_ratio_fractions)
{
    PLAYER player;
    PLAYER *players[1];
    players[0] = &player;
    FakeVapi api;
    g_action.m_api = &api;
    g_action.m_dispatch = &api;
    g_action.m_logEnabled = 0;
    g_action.SetData(&player, players, 1, 0);
    player.m_ship.m_hullMax = 100;
    player.m_ship.m_hullCur = 50;
    player.m_ship.m_crewMax = 200;
    player.m_ship.m_crewCur = 50;
    char hullCommand[] = "ADD hull_hp \"10\"";
    SD1_CHECK_INT(g_action.RunAction(hullCommand), 1);
    SD1_CHECK_INT(player.m_ship.m_hullCur, 60);
    SD1_CHECK_NEAR(player.m_ship.m_hullRatio, 0.6f, 0.0001f);
    char crewCommand[] = "ADD team_hp \"50\"";
    SD1_CHECK_INT(g_action.RunAction(crewCommand), 1);
    SD1_CHECK_INT(player.m_ship.m_crewCur, 100);
    SD1_CHECK_NEAR(player.m_ship.m_crewRatio, 0.5f, 0.0001f);
    g_action.m_api = 0;
    g_action.m_dispatch = 0;
    g_action.m_currentPlayer = 0;
}

SD1_TEST(group8_set_status_message_clear_stops)
{
    RecordingSound sound;
    LCORE core;
    PrepareLcore(&core);
    core.m_audio = &sound;
    strcpy(core.m_pendingMessage, "old");
    core.m_pendingMessageFlags = 3;
    core.m_pendingMessageTimer = 99;
    core.SetStatusMessage("", 1, 50);
    SD1_CHECK_INT(core.m_pendingMessage[0], 0);
    SD1_CHECK_INT(core.m_pendingMessageFlags, 0);
    SD1_CHECK_INT(core.m_pendingMessageTimer, 0);
    SD1_CHECK_INT(sound.m_controlMusicCalls, 0);

    core.SetStatusMessage(0, 1, 50);
    SD1_CHECK_INT(core.m_pendingMessage[0], 0);
    SD1_CHECK_INT(core.m_pendingMessageFlags, 0);
    SD1_CHECK_INT(core.m_pendingMessageTimer, 0);
    SD1_CHECK_INT(sound.m_controlMusicCalls, 0);

    char text[] = "new";
    core.SetStatusMessage(text, 1, 50);
    SD1_CHECK_STR(core.m_pendingMessage, "new");
    SD1_CHECK_INT(core.m_pendingMessageFlags, 1);
    SD1_CHECK_INT(core.m_pendingMessageTimer, 50);
    SD1_CHECK_INT(sound.m_controlMusicCalls, 1);
    SD1_CHECK_INT(sound.m_lastControlMusic, 0xFFFFFFFFu);
    core.m_audio = 0;
    ReleaseLcoreScripts(&core);
}

SD1_TEST(group8_check_quests_match_uses_island_name)
{
    LCORE core;
    PrepareLcore(&core);
    CORE_SCRIPT *script = new CORE_SCRIPT;
    unsigned char record[128];
    memset(record, 0, sizeof(record));
    int offset = 0;
    record[offset++] = CORE_STORY_CHECK_MATCH;
    record[offset++] = CORE_ACTION_ARG_PLAYSIDE;
    dword nameLength = 1;
    memcpy(record + offset, &nameLength, sizeof(nameLength));
    offset += sizeof(nameLength);
    record[offset++] = 'X';
    record[offset++] = CORE_ACTION_ARG_LOCATION;
    dword skipped = 0;
    memcpy(record + offset, &skipped, sizeof(skipped));
    offset += sizeof(skipped);
    strcpy((char *)(record + offset), "IslandB");
    offset += 72;
    script->m_isOpen = 1;
    script->m_recordCount = 2;
    script->m_currentRecord = 0;
    script->m_recLength = offset;
    script->m_recData = record;
    script->m_buffer = 0;
    core.m_scripts[0] = script;
    core.m_scriptCount = 1;
    core.m_questAdvanced = 0;

    memset(&g_worldTable, 0, sizeof(g_worldTable));
    g_worldTable.count = 2;
    strcpy(g_worldTable.islands[0].name, "IslandA");
    g_worldTable.islands[0].nation = 5;
    strcpy(g_worldTable.islands[1].name, "IslandB");
    g_worldTable.islands[1].nation = 0;
    core.CheckQuests();
    SD1_CHECK_INT(core.m_questAdvanced, 1);

    core.m_questAdvanced = 0;
    core.m_scripts[0]->m_currentRecord = 0;
    memset(record + offset - 72, 0, 72);
    strcpy((char *)(record + offset - 72), "IslandA");
    core.CheckQuests();
    SD1_CHECK_INT(core.m_questAdvanced, 0);

    memset(&g_worldTable, 0, sizeof(g_worldTable));
    script->m_recData = 0;
    script->m_recLength = 0;
    ReleaseLcoreScripts(&core);
    delete script;
}

SD1_TEST(group8_dialog_parse_link_capacity)
{
    CORE_DIALOG dialog;
    char data[8192];
    int offset = 0;
    offset += sprintf(data + offset, "<N Node>");
    for (int i = 0; i < 300; ++i)
        offset += sprintf(data + offset, "<L a,b,1>");
    dialog.m_origData = (char *)malloc(offset + 1);
    dialog.m_editData = (char *)malloc(offset + 1);
    memcpy(dialog.m_origData, data, offset + 1);
    memcpy(dialog.m_editData, data, offset + 1);
    dialog.m_dataSize = offset;
    SD1_CHECK_INT(dialog.Parse("Node"), 1);
    SD1_CHECK_INT(dialog.m_linkCount, CORE_DIALOG_LINK_CAPACITY);
}

SD1_TEST(group8_compress_decompress_roundtrip)
{
    LCORE core;
    PrepareLcore(&core);
    const char *srcPath = "sd1_source\\BUILD\\behavior\\group8_compress_src.bin";
    const char *cmpPath = "sd1_source\\BUILD\\behavior\\group8_compress_mid.bin";
    const char *dstPath = "sd1_source\\BUILD\\behavior\\group8_compress_dst.bin";
    const int sizes[] = {1, 2, 3, 127, 128, 300};
    for (int s = 0; s < (int)(sizeof(sizes) / sizeof(sizes[0])); ++s)
    {
        int size = sizes[s];
        char *data = (char *)malloc(size);
        for (int i = 0; i < size; ++i)
            data[i] = (char)('A' + (i / 3) % 7);
        SD1_CHECK(WriteBytes(srcPath, data, size));
        SD1_CHECK_INT(core.CORE_CompressFile(srcPath, cmpPath), 1);
        SD1_CHECK_INT(core.CORE_DecompressFile(cmpPath, dstPath), 1);
        HANDLE dst = CreateFileA(dstPath, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
        SD1_CHECK(dst != INVALID_HANDLE_VALUE);
        DWORD got = 0;
        char *result = (char *)malloc(size);
        SD1_CHECK(ReadFile(dst, result, size, &got, 0));
        CloseHandle(dst);
        SD1_CHECK_INT((int)got, size);
        SD1_CHECK(memcmp(result, data, size) == 0);
        free(result);
        free(data);
    }
    DeleteFileA(srcPath);
    DeleteFileA(cmpPath);
    DeleteFileA(dstPath);
    ReleaseLcoreScripts(&core);
}

SD1_TEST(group8_decompress_rejects_invalid_bounds)
{
    LCORE core;
    PrepareLcore(&core);
    const char *cmpPath = "sd1_source\\BUILD\\behavior\\group8_decompress_invalid.bin";
    const char *dstPath = "sd1_source\\BUILD\\behavior\\group8_decompress_invalid.out";
    unsigned char header[4];
    dword hugeSize = 0xFFFFFFFFu;
    memcpy(header, &hugeSize, sizeof(hugeSize));
    SD1_CHECK(WriteBytes(cmpPath, header, sizeof(header)));
    SD1_CHECK_INT(core.CORE_DecompressFile(cmpPath, dstPath), 0);

    unsigned char shortData[3] = {1, 2, 3};
    SD1_CHECK(WriteBytes(cmpPath, shortData, sizeof(shortData)));
    SD1_CHECK_INT(core.CORE_DecompressFile(cmpPath, dstPath), 0);

    unsigned char expandBad[8];
    dword outSize = 4;
    memcpy(expandBad, &outSize, sizeof(outSize));
    expandBad[4] = 0x06;
    expandBad[5] = 'a';
    expandBad[6] = 'b';
    expandBad[7] = 'c';
    SD1_CHECK(WriteBytes(cmpPath, expandBad, sizeof(expandBad)));
    SD1_CHECK_INT(core.CORE_DecompressFile(cmpPath, dstPath), 0);

    DeleteFileA(cmpPath);
    DeleteFileA(dstPath);
    ReleaseLcoreScripts(&core);
}

SD1_TEST(group8_decompress_rejects_truncated_stream)
{
    LCORE core;
    PrepareLcore(&core);
    const char *cmpPath = "sd1_source\\BUILD\\behavior\\group8_decompress_truncated.bin";
    const char *dstPath = "sd1_source\\BUILD\\behavior\\group8_decompress_truncated.out";
    DeleteFileA(dstPath);
    unsigned char stream[4 + 1 + 2];
    dword declaredSize = 8;
    memcpy(stream, &declaredSize, sizeof(declaredSize));
    stream[4] = 0x02;
    stream[5] = 'a';
    stream[6] = 'b';
    SD1_CHECK(WriteBytes(cmpPath, stream, sizeof(stream)));
    SD1_CHECK_INT(core.CORE_DecompressFile(cmpPath, dstPath), 0);
    SD1_CHECK(GetFileAttributesA(dstPath) == (DWORD)-1);
    DeleteFileA(cmpPath);
    DeleteFileA(dstPath);
    ReleaseLcoreScripts(&core);
}

SD1_TEST(group8_decompress_accepts_legacy_final_run_overrun)
{
    LCORE core;
    PrepareLcore(&core);
    const char *cmpPath = "sd1_source\\BUILD\\behavior\\group8_decompress_legacy.bin";
    const char *dstPath = "sd1_source\\BUILD\\behavior\\group8_decompress_legacy.out";
    const int prefixSize = 72;
    const int outSize = 150;
    unsigned char stream[4 + 1 + 72 + 2];
    dword declaredSize = (dword)outSize;
    memcpy(stream, &declaredSize, sizeof(declaredSize));
    stream[4] = (unsigned char)prefixSize;
    memset(stream + 5, 'K', prefixSize);
    stream[5 + prefixSize] = 0xFF;
    stream[6 + prefixSize] = 0x00;
    SD1_CHECK(WriteBytes(cmpPath, stream, sizeof(stream)));
    SD1_CHECK_INT(core.CORE_DecompressFile(cmpPath, dstPath), 1);
    HANDLE dst = CreateFileA(dstPath, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    SD1_CHECK(dst != INVALID_HANDLE_VALUE);
    SD1_CHECK_INT((int)GetFileSize(dst, 0), outSize);
    unsigned char result[150];
    DWORD got = 0;
    SD1_CHECK(ReadFile(dst, result, sizeof(result), &got, 0));
    CloseHandle(dst);
    SD1_CHECK_INT((int)got, outSize);
    for (int prefixIndex = 0; prefixIndex < prefixSize; ++prefixIndex)
        SD1_CHECK_INT(result[prefixIndex], 'K');
    for (int tailIndex = prefixSize; tailIndex < outSize; ++tailIndex)
        SD1_CHECK_INT(result[tailIndex], 0);

    unsigned char missingRunValue[5];
    dword smallSize = 4;
    memcpy(missingRunValue, &smallSize, sizeof(smallSize));
    missingRunValue[4] = 0x82;
    SD1_CHECK(WriteBytes(cmpPath, missingRunValue, sizeof(missingRunValue)));
    SD1_CHECK_INT(core.CORE_DecompressFile(cmpPath, dstPath), 0);

    DeleteFileA(cmpPath);
    DeleteFileA(dstPath);
    ReleaseLcoreScripts(&core);
}

static char g_group8SavedDir[MAX_PATH];

static void EnterWorkDir(const char *name)
{
    GetCurrentDirectoryA(MAX_PATH, g_group8SavedDir);
    char path[MAX_PATH];
    sprintf(path, "sd1_source\\BUILD\\behavior\\%s", name);
    CreateDirectoryA(path, 0);
    SetCurrentDirectoryA(path);
}

static void LeaveWorkDir(const char *name)
{
    SetCurrentDirectoryA(g_group8SavedDir);
    char path[MAX_PATH];
    sprintf(path, "sd1_source\\BUILD\\behavior\\%s", name);
    RemoveDirectoryA(path);
}

SD1_TEST(group8_write_chunk_and_save_dialog_files)
{
    LCORE core;
    PrepareLcore(&core);
    const char *sourcePath = "sd1_source\\BUILD\\behavior\\group8_chunk_source.bin";
    const char *savePath = "sd1_source\\BUILD\\behavior\\group8_chunk_save.bin";
    char sourceData[] = "chunk-data";
    SD1_CHECK(WriteBytes(sourcePath, sourceData, sizeof(sourceData)));
    HANDLE save = CreateFileA(savePath, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    SD1_CHECK(save != INVALID_HANDLE_VALUE);
    SD1_CHECK_INT(core.WriteChunk(save, sourcePath), 1);
    CloseHandle(save);
    DeleteFileA(savePath);
    DeleteFileA(sourcePath);

    EnterWorkDir("group8_dialog_work");
    CreateDirectoryA("RESOURCE", 0);
    CreateDirectoryA("RESOURCE\\DIALOGS", 0);
    const char *dialogPath = "RESOURCE\\DIALOGS\\group8_dialog_test.d";
    char dialogData[] = "<N Start>";
    SD1_CHECK(WriteBytes(dialogPath, dialogData, sizeof(dialogData)));
    const char *save2Path = "group8_dialog_save.bin";
    HANDLE save2 = CreateFileA(save2Path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    SD1_CHECK(save2 != INVALID_HANDLE_VALUE);
    int handleDelta = 0;
    typedef BOOL(__stdcall * GetProcessHandleCountFn)(HANDLE, PDWORD);
    GetProcessHandleCountFn getHandleCount =
        (GetProcessHandleCountFn)GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetProcessHandleCount");
    DWORD before = 0;
    if (getHandleCount)
        getHandleCount(GetCurrentProcess(), &before);
    for (int i = 0; i < 20; ++i)
        core.SaveDialogFiles(save2);
    DWORD after = 0;
    if (getHandleCount)
        getHandleCount(GetCurrentProcess(), &after);
    if (getHandleCount)
        handleDelta = (int)(after - before);
    SD1_CHECK(handleDelta < 5);
    CloseHandle(save2);
    DeleteFileA(dialogPath);
    DeleteFileA(save2Path);
    RemoveDirectoryA("RESOURCE\\DIALOGS");
    RemoveDirectoryA("RESOURCE");
    LeaveWorkDir("group8_dialog_work");
    ReleaseLcoreScripts(&core);
}

class SublevelTestApi : public FakeVapi
{
public:
    ENGINE_CONFIG m_config;
    CORE_UI_NODE m_node;

    SublevelTestApi()
    {
        memset(&m_config, 0, sizeof(m_config));
        m_node.m_owner = 0;
    }

    virtual void *GetGameConfig() { return &m_config; }
    virtual long CreateCore(const char *) { return 1; }
    virtual long DestroyCore(long) { return 0; }
    virtual void *GetCoreInterface(long) { return this; }
    virtual long CreateEntityDefault(const char *, long, long) { return 4; }
    virtual long SetControlledEntity(long) { return 0; }
    virtual long GetSelectedEntityId() { return 5; }
    virtual dword GetEntity(dword) { return (dword)&m_node; }
    virtual long __cdecl Send_Message(long, long, long, char *, ...) { return 7; }
};

SD1_TEST(group8_load_sublevel_skips_owner_without_selected_player)
{
    SublevelTestApi api;
    RecordingSound sound;
    FakeApi2D renderer;
    LCORE *core = new LCORE;
    PrepareLcore(core);
    core->m_api = &api;
    core->m_audio = &sound;
    core->m_renderer = &renderer;
    core->m_selectedPlayer = -1;
    PLAYER *sentinel = new PLAYER;
    PLAYER **storage = (PLAYER **)malloc(sizeof(PLAYER *) * 3);
    storage[0] = 0;
    storage[1] = sentinel;
    storage[2] = 0;
    core->m_players = storage + 1;
    core->m_playerCount = 1;
    strcpy(g_loadingScreenPathSublevel, "");
    char logicName[] = "sublevel";
    PLAYER *subPlayer = new PLAYER;
    SD1_CHECK_INT(core->LoadSublevel(logicName, subPlayer), 1);
    SD1_CHECK(api.m_node.m_owner == 0);
    core->m_players = 0;
    core->m_playerCount = 0;
    delete subPlayer;
    delete sentinel;
    free(storage);
    ReleaseLcoreScripts(core);
    delete core;
}

class RecordLogApi : public FakeVapi
{
public:
    char m_lastLog[256];
    int m_logCount;

    RecordLogApi()
    {
        m_lastLog[0] = 0;
        m_logCount = 0;
    }

    virtual long __cdecl Send_Message(long, long, long, char *fmt, ...)
    {
        if (fmt && strcmp(fmt, "s") == 0)
        {
            va_list args;
            va_start(args, fmt);
            dword length = va_arg(args, dword);
            const char *text = va_arg(args, const char *);
            va_end(args);
            if (text && length > 0)
            {
                strncpy(m_lastLog, text, sizeof(m_lastLog) - 1);
                m_lastLog[sizeof(m_lastLog) - 1] = 0;
            }
            ++m_logCount;
        }
        return 0;
    }
};

SD1_TEST(group8_record_action_requires_quest_file_handle)
{
    EnterWorkDir("group8_record_work");
    CreateDirectoryA("RESOURCE", 0);
    CreateDirectoryA("RESOURCE\\TEXTS", 0);
    CreateDirectoryA("RESOURCE\\TEXTS\\RECORDS", 0);
    CreateDirectoryA("RESOURCE\\QUESTS", 0);
    const char *recordPath = "RESOURCE\\TEXTS\\RECORDS\\group8record.rcd";
    char recordData[] = "record body";
    SD1_CHECK(WriteBytes(recordPath, recordData, sizeof(recordData)));
    const char *questPath = "RESOURCE\\QUESTS\\english.qst";
    char questInitial[] = "BEFORE";
    SD1_CHECK(WriteBytes(questPath, questInitial, sizeof(questInitial)));
    HANDLE lock = CreateFileA(questPath, GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    SD1_CHECK(lock != INVALID_HANDLE_VALUE);

    PLAYER player;
    PLAYER *players[1];
    players[0] = &player;
    RecordLogApi api;
    g_action.m_api = &api;
    g_action.m_dispatch = &api;
    g_action.m_logEnabled = 0;
    g_action.SetData(&player, players, 1, 0);
    char command[] = "ADD RECORD \"group8record\"";
    SD1_CHECK_INT(g_action.RunAction(command), 1);
    SD1_CHECK_INT(api.m_logCount, 1);
    SD1_CHECK_STR(api.m_lastLog, "Missing quest file");
    CloseHandle(lock);
    char after[64];
    memset(after, 0, sizeof(after));
    HANDLE readBack = CreateFileA(questPath, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (readBack != INVALID_HANDLE_VALUE)
    {
        DWORD got = 0;
        ReadFile(readBack, after, sizeof(after) - 1, &got, 0);
        CloseHandle(readBack);
    }
    SD1_CHECK_STR(after, "BEFORE");
    g_action.m_api = 0;
    g_action.m_dispatch = 0;
    g_action.m_currentPlayer = 0;
    DeleteFileA(recordPath);
    DeleteFileA(questPath);
    RemoveDirectoryA("RESOURCE\\TEXTS\\RECORDS");
    RemoveDirectoryA("RESOURCE\\TEXTS");
    RemoveDirectoryA("RESOURCE\\QUESTS");
    RemoveDirectoryA("RESOURCE");
    LeaveWorkDir("group8_record_work");
}

SD1_TEST(group8_process_message_rejects_invalid_target_player_index)
{
    LCORE *core = new LCORE;
    PrepareLcore(core);
    core->m_sequenceTimer = 0;
    core->m_selectedPlayer = 0;
    core->m_playerCount = 1;
    core->m_players = (PLAYER **)malloc(sizeof(PLAYER *));
    core->m_players[0] = new PLAYER;
    strcpy(core->m_players[0]->m_profile.m_name, "Solo");
    memset(&core->m_location, 0, sizeof(core->m_location));
    core->m_location.m_type = PLAYER_LOCATION_TYPE_STREET;
    strcpy(core->m_location.m_name, "Current");

    char message[256];
    memset(message, 0, sizeof(message));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
    cursor->head.type = MSG_CORE_SET_PLAYER_LOCATION;
    cursor->payload.word.firstWord = 100;
    cursor->payload.word.secondWord = 0;
    PLAYER_LOCATION incoming;
    memset(&incoming, 0, sizeof(incoming));
    incoming.m_type = PLAYER_LOCATION_TYPE_TAVERN;
    strcpy(incoming.m_name, "Intruder");
    memcpy((byte *)&cursor->payload.word + 2 * sizeof(dword), &incoming, sizeof(incoming));
    SD1_CHECK_INT(core->ProcessMessage((LPBYTE)message), 1);
    SD1_CHECK_INT(core->m_location.m_type, PLAYER_LOCATION_TYPE_STREET);
    SD1_CHECK_STR(core->m_location.m_name, "Current");
    SD1_CHECK_INT(core->m_players[0]->m_profile.m_location.m_type, 0);

    core->m_playerCount = 2;
    core->m_players = (PLAYER **)realloc(core->m_players, sizeof(PLAYER *) * 2);
    core->m_players[1] = new PLAYER;
    cursor->payload.word.firstWord = 1;
    SD1_CHECK_INT(core->ProcessMessage((LPBYTE)message), 1);
    SD1_CHECK_INT(core->m_players[1]->m_profile.m_location.m_type, PLAYER_LOCATION_TYPE_TAVERN);
    SD1_CHECK_STR(core->m_players[1]->m_profile.m_location.m_name, "Intruder");
    ReleaseLcoreScripts(core);
    delete core;
}

static int AppendBytes(char *buffer, int offset, const void *data, int size)
{
    memcpy(buffer + offset, data, size);
    return offset + size;
}

SD1_TEST(group8_load_game_releases_handle_on_header_failure)
{
    EnterWorkDir("group8_loadgame_handle_work");
    CreateDirectoryA("resource", 0);
    CreateDirectoryA("resource\\saves", 0);
    char data[128];
    memset(data, 0, sizeof(data));
    int offset = sizeof(PLAYER_LOCATION);
    int badCount = -1;
    offset = AppendBytes(data, offset, &badCount, sizeof(badCount));
    SD1_CHECK(WriteBytes("resource\\saves\\temp.dat", data, offset));

    LCORE *core = new LCORE;
    PrepareLcore(core);
    FakeVapi api;
    core->m_api = &api;
    typedef BOOL(__stdcall * GetProcessHandleCountFn)(HANDLE, PDWORD);
    GetProcessHandleCountFn getHandleCount =
        (GetProcessHandleCountFn)GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetProcessHandleCount");
    DWORD before = 0;
    if (getHandleCount)
        getHandleCount(GetCurrentProcess(), &before);
    for (int i = 0; i < 20; ++i)
    {
        SD1_CHECK(WriteBytes("resource\\saves\\temp.dat", data, offset));
        SD1_CHECK_INT(core->LoadGame("missing_input.sav"), 0);
    }
    DWORD after = 0;
    if (getHandleCount)
        getHandleCount(GetCurrentProcess(), &after);
    if (getHandleCount)
        SD1_CHECK((int)(after - before) < 5);
    DeleteFileA("resource\\saves\\temp.dat");
    RemoveDirectoryA("resource\\saves");
    RemoveDirectoryA("resource");
    ReleaseLcoreScripts(core);
    delete core;
    LeaveWorkDir("group8_loadgame_handle_work");
}

SD1_TEST(group8_load_game_grows_player_record_buffer)
{
    EnterWorkDir("group8_loadgame_buffer_work");
    CreateDirectoryA("resource", 0);
    CreateDirectoryA("resource\\saves", 0);
    char *data = (char *)malloc(200000);
    memset(data, 0, 200000);
    int offset = sizeof(PLAYER_LOCATION);
    int playerCount = 2;
    offset = AppendBytes(data, (int)offset, &playerCount, sizeof(playerCount));
    PLAYER_HEADER headers[2];
    memset(headers, 0, sizeof(headers));
    headers[0].pointer = 0;
    headers[1].pointer = 0;
    strcpy(headers[0].name, "First");
    strcpy(headers[1].name, "Second");
    offset = AppendBytes(data, offset, headers, sizeof(headers));
    dword smallSize = sizeof(dword);
    dword smallTag = 0;
    offset = AppendBytes(data, offset, &smallSize, sizeof(smallSize));
    offset = AppendBytes(data, offset, &smallTag, sizeof(smallTag));
    PLAYER_RECORD *record = (PLAYER_RECORD *)calloc(1, sizeof(PLAYER_RECORD));
    record->size = sizeof(PLAYER_RECORD);
    record->profile.m_isPlayer = PLAYER_KIND_HUMAN;
    strcpy(record->profile.m_name, "SecondHuman");
    record->profile.m_rankNum = 1;
    dword largeSize = sizeof(PLAYER_RECORD);
    offset = AppendBytes(data, offset, &largeSize, sizeof(largeSize));
    offset = AppendBytes(data, offset, record, sizeof(PLAYER_RECORD));
    free(record);
    int questCount = 0;
    offset = AppendBytes(data, offset, &questCount, sizeof(questCount));
    int scriptCount = 0;
    offset = AppendBytes(data, offset, &scriptCount, sizeof(scriptCount));
    offset = AppendBytes(data, offset, &g_marqueStates, sizeof(g_marqueStates));
    offset = AppendBytes(data, offset, &g_worldTable, sizeof(g_worldTable));
    int chunkCount = 0;
    offset = AppendBytes(data, offset, &chunkCount, sizeof(chunkCount));
    byte marker = 0;
    offset = AppendBytes(data, offset, &marker, sizeof(marker));
    int fallbackCount = 0;
    offset = AppendBytes(data, offset, &fallbackCount, sizeof(fallbackCount));
    SD1_CHECK(WriteBytes("resource\\saves\\temp.dat", data, offset));
    free(data);

    LCORE *core = new LCORE;
    PrepareLcore(core);
    FakeVapi api;
    core->m_api = &api;
    memset(&core->m_location, 0, sizeof(core->m_location));
    SD1_CHECK_INT(core->LoadGame("missing_input.sav"), 1);
    SD1_CHECK_INT(core->m_playerCount, 2);
    SD1_CHECK_INT(core->m_selectedPlayer, 1);
    SD1_CHECK_STR(core->m_players[1]->m_profile.m_name, "SecondHuman");
    ReleaseLcoreScripts(core);
    delete core;
    DeleteFileA("resource\\saves\\temp.dat");
    RemoveDirectoryA("resource\\saves");
    RemoveDirectoryA("resource");
    LeaveWorkDir("group8_loadgame_buffer_work");
}
