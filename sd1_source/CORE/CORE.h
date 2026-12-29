#ifndef _CORE_H_
#define _CORE_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "camera.h"
#include "path.h"
#include "log.h"
#include "idf_reader.h"
#include "entity.h"
#include "entity_base.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "engine_config.h"
#include "service.h"
#include "api2d.h"
#include "sound_api.h"
#include "engine_views.h"
#include "coordinator.h"
#include "game_date.h"
#include "player_types.h"
#include "game_codes.h"

class LOG;

enum LCORE_MODE
{
    LCORE_MODE_MAIN = 0,
    LCORE_MODE_INTERFACE = 1,
    LCORE_MODE_SUBLEVEL = 2
};

enum CORE_ACTION_COMMAND
{
    CORE_ACTION_CMD_CLOSE = 0,
    CORE_ACTION_CMD_ADD = 1,
    CORE_ACTION_CMD_DELETE = 2,
    CORE_ACTION_CMD_SET_FOR = 3,
    CORE_ACTION_CMD_COMPLETE = 4,
    CORE_ACTION_CMD_DESTROY = 5,
    CORE_ACTION_CMD_PLAY = 6,
    CORE_ACTION_CMD_LAUNCH = 7,
    CORE_ACTION_CMD_CHECK = 8,
    CORE_ACTION_CMD_ADVANCE = 9,
    CORE_ACTION_CMD_OPEN = 10,
    CORE_ACTION_CMD_MESSAGE_BOX = 11,
    CORE_ACTION_CMD_SET = 12
};

enum CORE_ACTION_ARG_TYPE
{
    CORE_ACTION_ARG_PERSON = 0,
    CORE_ACTION_ARG_GAME = 1,
    CORE_ACTION_ARG_SHIP = 2,
    CORE_ACTION_ARG_ITEM = 3,
    CORE_ACTION_ARG_GOODS = 4,
    CORE_ACTION_ARG_RECORD = 5,
    CORE_ACTION_ARG_QUEST = 6,
    CORE_ACTION_ARG_LOCATION = 7,
    CORE_ACTION_ARG_EXPERIENCE = 8,
    CORE_ACTION_ARG_MODULE = 9,
    CORE_ACTION_ARG_CHARACTERISTICS = 10,
    CORE_ACTION_ARG_FILE = 11,
    CORE_ACTION_ARG_RANK = 12,
    CORE_ACTION_ARG_DIALOG = 13,
    CORE_ACTION_ARG_DLINK = 14,
    CORE_ACTION_ARG_STORY_LINE = 15,
    CORE_ACTION_ARG_STRING = 16,
    CORE_ACTION_ARG_INTERFACE = 17,
    CORE_ACTION_ARG_PLAYSIDE = 18,
    CORE_ACTION_ARG_MODEL = 19,
    CORE_ACTION_ARG_REPUTATION = 20,
    CORE_ACTION_ARG_DNODE = 21,
    CORE_ACTION_ARG_STATE = 22,
    CORE_ACTION_ARG_OFFICER = 23,
    CORE_ACTION_ARG_OFFICER_RANK = 24,
    CORE_ACTION_ARG_ENGINE_MOVIE = 25,
    CORE_ACTION_ARG_QUANTITY = 26,
    CORE_ACTION_ARG_HULL_HP = 27,
    CORE_ACTION_ARG_TEAM_HP = 28
};

enum CORE_STORY_CHECK
{
    CORE_STORY_CHECK_OBTAIN = 1,
    CORE_STORY_CHECK_KILL = 2,
    CORE_STORY_CHECK_ESCORT = 3,
    CORE_STORY_CHECK_MATCH = 4
};

enum LCORE_STATE
{
    LCORE_STATE_NONE = -1,
    LCORE_STATE_MAIN = 0,
    LCORE_STATE_INTERFACE = 1,
    LCORE_STATE_SUBLEVEL = 2
};

struct CORE_ARG_DESC
{
    char *name;
    char *type;
};

#include "CORE_data.h"
#include "ui_globals.h"

const char *__fastcall CORE_FindDelimiter(const char *text, const char *delim);
void __cdecl CORE_Trace(void *self, const char *fmt, ...);

struct CORE_DIALOG_LINK
{
    int offset;
    int flags;
    char *name;
    char *value;
};

class CORE_DIALOG : public Entity, public ENTITY_BASE_FIELDS
{
public:
    CORE_DIALOG();
    virtual ~CORE_DIALOG();
    int Load(const char *fileName);
    int Parse(char *nodeName);
    int FindLinkAt(int offset);
    int FindNextAttribute(int start, char **out);
    int FindTag(int start, char tag, char **out);
    int SetState(char *pathName, const char *nodeName, int state);

    char m_fileName[260];
    char *m_origData;
    char *m_editData;
    dword m_dataSize;
    int m_currentOffset;
    char *m_currentName;
    char *m_currentValue;
    int m_linkCount;
    CORE_DIALOG_LINK m_links[256];
    dword unk_11A4[1];
};

class CORE_SCRIPT
{
public:
    CORE_SCRIPT();
    void FreeBuffer();
    int SetBasePath(const char *path);
    int Open(const char *fileName);
    int LoadRecord(int index);
    BOOL LoadRecordAt(int index);
    int GetCurrentRecord();
    int LoadRecordByName(char *name);

    dword unk_00;
    dword m_recordCount;
    dword unk_08;
    dword unk_rec0;
    int m_recLength;
    void *m_recData;
    char m_recName[0x40];
    char m_recCommand[0x40];
    char m_recNext[0x80];
    int m_currentRecord;
    char m_basePath[260];
    char m_fileName[260];
    char m_fullPath[260];
    int m_isOpen;
    void *m_buffer;
    int m_bufferCap;
};

class CORE_ACTION
{
public:
    CORE_ACTION();

    virtual ~CORE_ACTION()
    {
    }

    int SetData(PLAYER *current, PLAYER **players, int count, int audioService);
    void LogMessage(int, const char *text);
    void LogActionMessage(const char *text);
    void SetInterface(VAPI *api, int interfaceValue);
    int LoadAction(VAPI *api, const char *name);
    int RunAction(char *text);
    void GetGoodsText(char *name, const char *key, char *out);
    int FindCommand(char *text, dword *outPos);
    int FindArgDesc(char *text, dword *outPos);
    int ParseLocation(PLAYER_LOCATION *out, char *text);

    VAPI *m_api;
    VAPI *m_dispatch;
    int m_audioService;
    int m_msgTerminal;
    PLAYER *m_currentPlayer;
    PLAYER **m_players;
    int m_playerCount;
    int m_logEnabled;
    char m_text[260];
    int m_window;
    int m_interfaceValue;
    CORE_DIALOG m_dialog;
};

extern CORE_ACTION g_action;
extern KEY_TABLE g_controls;

struct SCRIPT_ARG_SLOT
{
    char text[260];
    int type;
};

extern SCRIPT_ARG_SLOT g_scriptArgs[16];
extern char g_eventText[27][128];
extern dword g_marqueStates[5];
extern char g_goodsNames[128][32];
extern char g_itemNames[128][32];
extern char ExistingFileName[256];
extern char NewFileName[260];

struct CORE_ISLAND_RECORD
{
    char name[64];
    int nation;
    byte unk[720];
};

struct CORE_WORLD_TABLE
{
    dword count;
    CORE_ISLAND_RECORD islands[64];
};

extern CORE_WORLD_TABLE g_worldTable;

struct CORE_PACKET
{
    dword id;
    dword command;
    dword source;
    PLAYER *dialogPlayer;
    dword argument;

    union
    {
        char data[1];
        PLAYER *player;
        PLAYER_LOCATION location;
    };
};

union CORE_PACKET_FIELD
{
    dword value;
    PLAYER *player;
};

struct CORE_UI_NODE;

struct CORE_UI_NODE : public GAME_ENTITY
{
    int data[54];
};

struct CORE_WORLD_STATE
{
    dword m_flags;
    dword m_slot;
    int nodeHandle;
    byte rest[0x61 - 0x0C];
};

struct CORE_CHAR_RECORD
{
    int active;
    int unk_04;
    PLAYER *player;
    int unk_0C;
    int data[54];
};

struct CORE_CORE_TABLE
{
    int count;
    int unk_04;
    CORE_CHAR_RECORD chars[32];
    ENGINE_CAMERA_RECORD world;
    byte coordData[0x280];
    byte pad_1FE9[3];
    int hasCoordData;
};

struct CORE_TOWN_RECORD
{
    int index;
    PLAYER *player;
    int active;
    int data[4];
};

extern CORE_CORE_TABLE g_coreTable;
extern int g_townRecordCount;
extern CORE_TOWN_RECORD g_townRecords[32];
extern ENGINE_CAMERA_RECORD g_townWorldBlock;
extern int g_loadingFrame;
extern int g_lastLoadingTick;
extern char g_pathLogic[4];
extern char g_pathSub[4];
extern char g_defaultSubName[64];

struct LCORE_SLOT
{
    int handle;
    int window;
    VAPI *iface;
    char name[64];
};

class LCORE : public Entity, public ENTITY_BASE_FIELDS
{
public:
    LCORE();
    virtual ~LCORE();
    virtual BOOL Init(void *_API);
    virtual long Execute(dword DeltaTime);
    virtual long Realize(dword delta, long viewIndex);
    virtual long ProcessMessage(dword iMsg, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pMData);

    dword StepMessage(int delta);
    void Tick(int delta);
    void SetStatusMessage(char *text, int flags, int time);
    void ClearGameData();
    int LoadCharacterFiles();
    int SyncLocationToPlayers();
    int LoadWorldTables();
    int LoadInterface(char *logic_name, char *sub_name);
    int LoadMain(char *logic_name, char *sub_name);
    int LoadSublevel(char *logic_name, PLAYER *sub_PTR);
    int LoadCharacters();
    int OpenDialogTerminal(PLAYER *player);
    int LoadQuest(const char *name, int loadAction);
    int AdvanceStoryLine(long sl_index);
    int SetStoryLineQuest(char *story_name, char *quest_name);
    void CheckQuests();
    void HandlePlayerDeath(CORE_PACKET *packet);
    void RestoreGameState();
    int SaveGame(const char *file);
    int WriteChunk(HANDLE hSaveFile, const char *fileName);
    int LoadGame(const char *file);
    int ReadChunk(HANDLE hFile);
    int SaveDialogFiles(HANDLE hFile);
    PLAYER *FindPlayerByLocation(PLAYER_LOCATION *loc);
    int CORE_CompressFile(const char *src, const char *dst);
    int CORE_DecompressFile(const char *src, const char *dst);
    void GetLocationText(PLAYER_LOCATION *loc, char *out);
    void SetPause(int pause);
    int UpdateLoadingScreen();
    void SaveAuto();
    void CheckMarques();
    int ProcessPacket(CORE_PACKET *packet);
    int ProcessMessage3(dword msg, dword wParam, dword lParam);
    int UpdateFrame(dword delta);

    VAPI *m_api;
    SERVICE *m_service;
    API2D *m_renderer;
    SOUND_API *m_audio;
    void *m_movieApi;
    PLAYER **m_players;
    PLAYER *m_subPlayer;
    int m_playerCount;
    int unk_A4;
    int m_selectedPlayer;
    PLAYER_LOCATION m_location;
    PLAYER_LOCATION m_prevLocation;
    LCORE_SLOT m_slots[3];
    int m_mode;
    int m_state;
    char m_menuName[64];
    char m_subName[64];
    char m_musicName[64];
    byte unk_2E8;
    byte unk_2E9[0x3F];
    int m_dialogWindow;
    int m_returnToMenu;
    int unk_330;
    int m_musicPending;
    CORE_SCRIPT *m_scripts[256];
    int m_scriptCount;
    void *m_interfaceData;
    int m_interfaceDataSize;
    int m_questAdvanced;
    int m_questCheckPending;
    int m_screenTexture;
    char m_message[256];
    char m_pendingMessage[256];
    int m_messageFlags;
    int m_pendingMessageFlags;
    int m_messageTimer;
    int m_pendingMessageTimer;
    int m_loadedSeaWorld;
    int m_loadedLandWorld;
    int m_escapeBlocked;
    float m_fadeLevel;
    int m_forceInterfaceReload;
    int m_previousViewMode;
    int m_paused;
    int m_cinemaMenu;
    int m_previousMode;
    int unk_984;
    int m_cinemaMenuReady;
    int m_cdPresent;
    int m_sequenceTimer;
    int unk_994;
};

Entity *CreateCoreEntity(char *name);

#endif
