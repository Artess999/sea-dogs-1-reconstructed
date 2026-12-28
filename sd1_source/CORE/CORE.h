#ifndef _CORE_H_
#define _CORE_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "path.h"
#include "log.h"
#include "idf_reader.h"
#include "entity.h"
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

class LOG;

struct CORE_ARG_DESC
{
    char *name;
    char *type;
};

#include "CORE_data.h"
#include "ui_globals.h"

// ---------------------------------------------------------------------------
// Path / interface-ini helper (0x1000D4E0..0x1000D740).
// ---------------------------------------------------------------------------

const char *__fastcall CORE_FindDelimiter(const char *text, const char *delim);
void __cdecl CORE_Trace(void *self, const char *fmt, ...);

// ---------------------------------------------------------------------------
// IDF record reader (0x1000D770..0x1000DD70).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Dialogue file state machine embedded in CORE_ACTION (+0x130).
// ---------------------------------------------------------------------------
struct CORE_DIALOG_LINK
{
    int offset;   // +0x00
    int flags;    // +0x04
    char *name;   // +0x08
    char *value;  // +0x0C
};


class CORE_DIALOG : public Entity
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

    byte unk_004[0x80];             // +0x0004 .. +0x0083
    char m_fileName[260];           // +0x0084
    char *m_origData;               // +0x0188
    char *m_editData;               // +0x018C
    dword m_dataSize;               // +0x0190
    int m_currentOffset;            // +0x0194
    char *m_currentName;            // +0x0198
    char *m_currentValue;           // +0x019C
    int m_linkCount;                // +0x01A0
    CORE_DIALOG_LINK m_links[256];  // +0x01A4 .. +0x11A4
    dword unk_11A4[1];              // +0x11A4
};

// Quest record file (0x1000E900..0x1000ECB0).
// ---------------------------------------------------------------------------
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

    dword unk_00;             // +0x000
    dword m_recordCount;      // +0x004
    dword unk_08;             // +0x008
    dword unk_rec0;           // +0x00C
    int m_recLength;          // +0x010
    void *m_recData;          // +0x014
    char m_recName[0x40];     // +0x018 .. +0x057
    char m_recCommand[0x40];  // +0x058 .. +0x097
    char m_recNext[0x80];     // +0x098 .. +0x117
    int m_currentRecord;      // +0x118
    char m_basePath[260];     // +0x11C
    char m_fileName[260];     // +0x220
    char m_fullPath[260];     // +0x324
    int m_isOpen;             // +0x428
    void *m_buffer;           // +0x42C
    int m_bufferCap;          // +0x430
};

// ---------------------------------------------------------------------------
// Controls ini table (0x10003970..0x10003A70) uses the shared KEY_TABLE.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Action script manager (0x10001000..0x100037B0), static at 0x1001E398.
// ---------------------------------------------------------------------------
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

    VAPI *m_api;                   // +0x004
    VAPI *m_dispatch;              // +0x008
    int m_audioService;            // +0x00C
    int m_msgTerminal;             // +0x010
    PLAYER *m_currentPlayer;       // +0x014
    PLAYER **m_players;            // +0x018
    int m_playerCount;             // +0x01C
    int m_logEnabled;              // +0x020
    char m_text[260];              // +0x024 .. +0x127
    int m_window;                  // +0x128
    int m_interfaceValue;          // +0x12C
    CORE_DIALOG m_dialog;          // +0x130 .. +0x12D7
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
    char name[64];  // +0x000
    int nation;     // +0x040
    byte unk[720];  // +0x044
};

struct CORE_WORLD_TABLE
{
    dword count;                     // +0x000
    CORE_ISLAND_RECORD islands[64];  // +0x004
};

extern CORE_WORLD_TABLE g_worldTable;

// ---------------------------------------------------------------------------
// LCORE: main game logic entity (vtable 0x100172F8, size 0x998).
// ---------------------------------------------------------------------------
struct CORE_PACKET
{
    dword id;             // +0x00
    dword command;        // +0x04
    dword source;         // +0x08
    PLAYER *dialogPlayer;  // +0x0C
    dword argument;       // +0x10

    union
    {
        char data[1];  // +0x14
        PLAYER *player;
        PLAYER_LOCATION location;
    };
};

// 4-byte word cursor over the packet payload (packet + 0x10).
union CORE_PACKET_FIELD
{
    dword value;
    PLAYER *player;
};

struct CORE_UI_NODE;

struct CORE_UI_NODE
{
    void *vtable;              // +0x000
    int id;                    // +0x004
    byte unk_008[0x24];        // +0x008 .. +0x02B
    int unk_2C;                // +0x02C
    byte unk_030[0x20];        // +0x030 .. +0x04F
    PLAYER *player;            // +0x050
    byte unk_054[0xEC];        // +0x054 .. +0x13F
    int fieldValues[6];        // +0x140 .. +0x157
    int data[54];              // +0x158 .. +0x22F
};

struct CORE_WORLD_STATE
{
    dword m_flags;           // +0x00
    dword m_slot;            // +0x04
    int nodeHandle;          // +0x08
    byte rest[0x61 - 0x0C];  // +0x0C
};

struct CORE_CHAR_RECORD
{
    int active;           // +0x00
    int unk_04;           // +0x04
    PLAYER *player;       // +0x08
    int unk_0C;           // +0x0C
    int data[54];         // +0x10 .. +0xE7
};

#pragma pack(push, 1)
struct CORE_WORLD_BLOCK
{
    byte unk_00[0x18];  // +0x00 .. +0x17
    int fieldValues[6];  // +0x18 .. +0x2F
    byte unk_30[0x31];  // +0x30 .. +0x60
};

#pragma pack(pop)

struct CORE_CORE_TABLE
{
    int count;                   // +0x0000
    int unk_04;                  // +0x0004
    CORE_CHAR_RECORD chars[32];  // +0x0008 .. +0x1D07
    CORE_WORLD_BLOCK world;      // +0x1D08 .. +0x1D68
    byte coordData[0x280];       // +0x1D69 .. +0x1FE8
    byte pad_1FE9[3];            // +0x1FE9 .. +0x1FEB
    int hasCoordData;            // +0x1FEC
};

struct CORE_TOWN_RECORD
{
    int index;            // +0x00
    PLAYER *player;       // +0x04
    int active;           // +0x08
    int data[4];          // +0x0C
};

extern CORE_CORE_TABLE g_coreTable;
extern int g_townRecordCount;
extern CORE_TOWN_RECORD g_townRecords[32];
extern CORE_WORLD_BLOCK g_townWorldBlock;
extern int g_loadingFrame;
extern int g_lastLoadingTick;
extern char g_pathLogic[4];
extern char g_pathSub[4];
extern char g_defaultSubName[64];

struct LCORE_SLOT
{
    int handle;     // +0x00
    int window;     // +0x04
    VAPI *iface;    // +0x08
    char name[64];  // +0x0C
};

class LCORE : public Entity
{
public:
    LCORE();
    virtual ~LCORE();
    virtual BOOL Init(void *_API);
    virtual long Execute(dword DeltaTime);
    virtual long Realize(dword delta, long viewIndex);
    virtual long ProcessMessage(dword iMsg, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pMData);

    dword StepMessage(int delta);                            // 0x10004440 helper? actually virtual slot3
    void Tick(int delta);                                    // 0x10004170
    void SetStatusMessage(char *text, int flags, int time);  // 0x10004270
    void ClearGameData();                                    // 0x10006870
    int LoadCharacterFiles();                                // 0x10006960
    int SyncLocationToPlayers();                             // 0x10006E20
    int LoadWorldTables();                                   // 0x10006F30
    int LoadInterface(char *logic_name, char *sub_name);     // 0x10007150
    int LoadMain(char *logic_name, char *sub_name);          // 0x100078B0
    int LoadSublevel(char *logic_name, PLAYER *sub_PTR);     // 0x10007F00
    int LoadCharacters();                                    // 0x100083C0
    int OpenDialogTerminal(PLAYER *player);                  // 0x10008C00
    int LoadQuest(const char *name, int loadAction);         // 0x10008DC0
    int AdvanceStoryLine(long sl_index);                     // 0x10008F00
    int SetStoryLineQuest(char *story_name, char *quest_name);  // 0x100090F0
    void CheckQuests();                                         // 0x100092D0
    void HandlePlayerDeath(CORE_PACKET *packet);             // 0x10009A30
    void RestoreGameState();                                 // 0x10009FF0
    int SaveGame(const char *file);                          // 0x1000A430
    int WriteChunk(HANDLE hSaveFile, const char *fileName);  // 0x1000AEB0
    int LoadGame(const char *file);                          // 0x1000B0F0
    int ReadChunk(HANDLE hFile);                             // 0x1000AFD0
    int SaveDialogFiles(HANDLE hFile);                       // 0x1000BE30
    PLAYER *FindPlayerByLocation(PLAYER_LOCATION *loc);      // 0x1000BF90
    int CORE_CompressFile(const char *src, const char *dst);    // 0x1000C000
    int CORE_DecompressFile(const char *src, const char *dst);  // 0x1000C210
    void GetLocationText(PLAYER_LOCATION *loc, char *out);      // 0x1000C420
    void SetPause(int pause);                                // 0x1000C690
    int UpdateLoadingScreen();                               // 0x1000C810
    void SaveAuto();                                         // 0x1000C950
    void CheckMarques();                                     // 0x1000CB40
    int ProcessPacket(CORE_PACKET *packet);                  // 0x10004D40 body
    int ProcessMessage3(dword msg, dword wParam, dword lParam);  // 0x10004680 body
    int UpdateFrame(dword delta);                            // 0x10004440 body

    dword m_id;                    // +0x004
    byte m_serviceId[4];           // +0x008 .. +0x00B
    int m_ready;                   // +0x00C
    byte unk_10[0x74];             // +0x010 .. +0x083
    VAPI *m_api;                   // +0x084
    SERVICE *m_service;            // +0x088
    API2D *m_renderer;             // +0x08C
    SOUND_API *m_audio;            // +0x090
    void *m_movieApi;              // +0x094 GetService(-1, 4): engine SERVER_API_4 movie interface (m_api4)
    PLAYER **m_players;            // +0x098
    PLAYER *m_subPlayer;           // +0x09C sublevel PLAYER pointer (trace: sub_PTR)
    int m_playerCount;             // +0x0A0
    int unk_A4;                    // +0x0A4
    int m_selectedPlayer;          // +0x0A8
    PLAYER_LOCATION m_location;    // +0x0AC .. +0x0F3
    PLAYER_LOCATION m_prevLocation;  // +0x0F4 .. +0x13B
    LCORE_SLOT m_slots[3];         // +0x13C .. +0x21F
    int m_mode;                    // +0x220
    int m_state;                   // +0x224
    char m_menuName[64];           // +0x228
    char m_subName[64];            // +0x268
    char m_musicName[64];          // +0x2A8
    byte unk_2E8;                  // +0x2E8
    byte unk_2E9[0x3F];            // +0x2E9 .. +0x327
    int m_dialogWindow;            // +0x328
    int m_returnToMenu;            // +0x32C
    int unk_330;                   // +0x330
    int m_musicPending;            // +0x334
    CORE_SCRIPT *m_scripts[256];   // +0x338 .. +0x737
    int m_scriptCount;             // +0x738
    void *m_interfaceData;         // +0x73C
    int m_interfaceDataSize;       // +0x740
    int m_questAdvanced;           // +0x744
    int m_questCheckPending;       // +0x748
    int m_screenTexture;           // +0x74C
    char m_message[256];           // +0x750 .. +0x84F
    char m_pendingMessage[256];    // +0x850 .. +0x94F
    int m_messageFlags;            // +0x950
    int m_pendingMessageFlags;     // +0x954
    int m_messageTimer;            // +0x958
    int m_pendingMessageTimer;     // +0x95C
    int m_loadedSeaWorld;          // +0x960
    int m_loadedLandWorld;         // +0x964
    int m_escapeBlocked;           // +0x968
    float m_fadeLevel;             // +0x96C
    int m_forceInterfaceReload;    // +0x970
    int m_previousViewMode;        // +0x974
    int m_paused;                  // +0x978
    int m_cinemaMenu;              // +0x97C
    int m_previousMode;            // +0x980
    int unk_984;                   // +0x984
    int m_cinemaMenuReady;         // +0x988 cinema menu ready to exit
    int m_cdPresent;               // +0x98C
    int m_sequenceTimer;           // +0x990
    int unk_994;                   // +0x994
};

Entity *CreateCoreEntity(char *name);

#endif
