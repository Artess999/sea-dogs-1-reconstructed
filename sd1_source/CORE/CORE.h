#ifndef _CORE_H_
#define _CORE_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "log.h"
#include "idf.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

class LOG;
class CORE_PLAYER;
struct CORE_PLAYER_SAVE;

struct CORE_ENV
{
    byte unk_000[0x74];  // +0x000
    char lang[0x34];     // +0x074
    dword flags;         // +0x0A8
};

typedef dword(__cdecl *CORE_DISPATCH_FN)(void *, ...);

struct CORE_API_VTABLE
{
    void *slots_00[0xA8 / 4];            // +0x000 .. +0x0A7
    void *s42;                           // +0x0A8 (VAPI::v42 thiscall)
    void *slots_AC[(0xB4 - 0xAC) / 4];   // +0x0AC .. +0x0B3
    CORE_DISPATCH_FN cmd;                // +0x0B4
    CORE_DISPATCH_FN event;              // +0x0B8
    CORE_DISPATCH_FN eventRet;           // +0x0BC
    void *slots_C0[(0x108 - 0xC0) / 4];  // +0x0C0 .. +0x107
    void *s66;                           // +0x108 (VAPI::v66 thiscall)
};

class CORE_SERVICE1
{
public:
    virtual void Destroy();
    virtual void IsTextureLoaded();
    virtual void FreeTexture();
    virtual void GetTextureInfo();
    virtual void MarkTextureSlotUnused();
    virtual void BindTextureSlot();
    virtual void LoadTextureResource();
    virtual void GetContextSlot();
    virtual void GetTextureDesc();
    virtual void SetRenderStateBlock();
    virtual void DrawClippedPolygon();
    virtual void DrawGridSprite();
    virtual void DrawProjectedTriangles();
    virtual void DrawMesh();
    virtual void AnimateInstance();
    virtual void SetGamma();
    virtual void GetCoreItemId();
    virtual void GetInstanceDistance();
    virtual void CheckAnchor();
    virtual void GetBounds();
    virtual void GetFrameCount();
    virtual void GetTrack();
    virtual void GetAnimTime();
    virtual void ComputeAnimation();
    virtual void GetAnimIndex();
    virtual void SetAnimIndex();
    virtual void RenderCoreItem();
    virtual void SetRenderState(int state, int value);
};

class CORE_RENDER
{
public:
    virtual void Destroy();
    virtual void BeginFrame();
    virtual int CreateSprite(RECT *rect);
    virtual int LoadSprite(const char *name);
    virtual void DrawImage();
    virtual void DrawSpriteBlend(int layer, int destId, int srcId, RECT *destRect, RECT *srcRect, int flags);
    virtual void DrawSprite();
    virtual void GetSpriteRect(int sprite, RECT *out);
    virtual int ReleaseSprite(int sprite);
    virtual void UnlockSurface();
    virtual void LockSurfaceRect();
    virtual void LockSurface();
    virtual void ReleaseSpriteDC();
    virtual void GetSpriteDC();
    virtual void GetFrame();
    virtual void SaveScreenTga(int sprite, const char *fileName);
};

class CORE_AUDIO
{
public:
    virtual void Destroy();
    virtual void PlaySound(void *name, int position, int flags);
    virtual void SetSoundParam();
    virtual void ControlSound(int soundId, int start);
    virtual void LoadMusic(const char *name, int flag);
    virtual void SetSoundParams();
    virtual void ControlMusic(int command);
    virtual float GetMusicProgress(char *name);
    virtual void ReleaseSound();
    virtual void SetMasterVolume(float value);
};

struct CORE_ARG_DESC
{
    char *name;
    char *type;
};

struct CORE_LOCATION
{
    char name[64];
    int type;
    int extra;
};

struct CORE_VIEW
{
    byte unk_00[0x6C];  // +0x00 .. +0x6B
    int flags;          // +0x6C
    byte unk_70[0x30];  // +0x70 .. +0x9F
    int unk_A0;         // +0xA0
};

#include "CORE_data.h"

// ---------------------------------------------------------------------------
// Path / interface-ini helper (0x1000D4E0..0x1000D740).
// ---------------------------------------------------------------------------
class CORE_PATH
{
public:
    CORE_PATH(const char *sub, const char *logic, const char *lang);

    ~CORE_PATH()
    {
    }

    const char *ResolveIni(char *source);
    const char *ResolveText(char *buffer, const char *key);

    char m_path[1280];    // +0x000
    char m_iniFile[256];  // +0x500
    char m_lang[256];     // +0x600
};

const char *__fastcall CORE_FindDelimiter(const char *text, const char *delim);
void __cdecl CORE_Trace(void *self, const char *fmt, ...);

// ---------------------------------------------------------------------------
// IDF record reader (0x1000D770..0x1000DD70).
// ---------------------------------------------------------------------------
class CORE_IDF
{
public:
    CORE_IDF();
    virtual ~CORE_IDF();
    virtual int Open(const char *fileName);

    void Close();
    int LoadIndex();
    int LoadRecord(int index);
    int FindRecord(const char *fieldName, const char *fieldValue);
    int FindKey(const char *key);
    const char *GetField(int index, const char *fieldName);

    dword unk_header04;           // +0x0004
    dword m_recordCount;          // +0x0008
    dword unk_header0C;           // +0x000C
    dword m_fieldCount;           // +0x0010
    IDF_FIELD m_fields[32];       // +0x0014
    int m_cacheEnabled;           // +0x1094 (0x4244)
    int m_cacheCount;             // +0x1098
    int m_cacheNext;              // +0x109C
    dword m_cacheIndices[32];     // +0x10A0
    IDF_CACHE_ENTRY m_cache[32];  // +0x1120
    HANDLE m_file;                // +0x221A0 (139680)
    int m_cachedRecord;           // +0x221A4
    dword unk_221A8;              // +0x221A8
    char m_fileName[260];         // +0x221AC
    dword *m_recordOffsets;       // +0x222AC
    dword *m_recordKeys;          // +0x222B0
    dword m_queryRecord;          // +0x222B8
    dword m_queryField;           // +0x222BC
};

// ---------------------------------------------------------------------------
// Calendar date (0x1000DDE0..0x1000DEC0).
// ---------------------------------------------------------------------------
class CORE_DATE
{
public:
    CORE_DATE();

    virtual ~CORE_DATE()
    {
    }

    void Set(int year, int month, int day, int hour, int minute);
    void Format(char *buffer);

    dword unk_04;       // +0x04
    dword unk_08;       // +0x08
    dword unk_0C;       // +0x0C
    dword unk_10;       // +0x10
    dword unk_14;       // +0x14
    int unk_18;         // +0x18
    dword unk_1C[6];    // +0x1C .. +0x33
    dword unk_34;       // +0x34
    dword m_minute;     // +0x38
    dword m_hour;       // +0x3C
    dword m_day;        // +0x40
    dword m_month;      // +0x44
    dword m_year;       // +0x48
    dword unk_4C;       // +0x4C (1.0f)
    dword unk_50;       // +0x50 (-1)
    dword unk_54;       // +0x54
    dword unk_58;       // +0x58
};

// ---------------------------------------------------------------------------
// Player record (0x1000DF10..0x1000E8E0).
// ---------------------------------------------------------------------------
class CORE_PLAYER;

struct CORE_PLAYER_PROFILE
{
    char title[0x20];        // +0x000 (player+0x178)
    char name[0x20];         // +0x020 (player+0x198)
    int unk_040;             // +0x040 (player+0x1B8)
    int nodeHandle;          // +0x044 (player+0x1BC)
    int unk_048;             // +0x048 (player+0x1C0)
    int isPlayer;            // +0x04C (player+0x1C4)
    int nation;              // +0x050 (player+0x1C8)
    int monthCount;          // +0x054 (player+0x1CC)
    int timeAccum;           // +0x058 (player+0x1D0)
    int items[128];          // +0x05C (player+0x1D4)
    int unk_3D4;             // +0x25C (player+0x3D4)
    int experience;          // +0x260 (player+0x3D8)
    int originalNation;      // +0x264 (player+0x3DC)
    int reputation;          // +0x268 (player+0x3E0)
    int flags;               // +0x26C (player+0x3E4)
    char model[0x20];        // +0x270 (player+0x3E8)
    char shipName[0x20];     // +0x290 (player+0x408)
    char dialog[0x40];       // +0x2B0 (player+0x428)
    CORE_LOCATION location;  // +0x2F0 (player+0x468)
};

struct CORE_SHIP_DATA
{
    byte unk_000[0x44];  // +0x000
    int hullMax;         // +0x044 (player+0x518)
    int hullCur;         // +0x048 (player+0x51C)
    float hullRatio;     // +0x04C (player+0x520)
    int crewMax;         // +0x050 (player+0x524)
    int unk_054;         // +0x054 (player+0x528)
    int crewCur;         // +0x058 (player+0x52C)
    float crewRatio;     // +0x05C (player+0x530)
    byte unk_060[0x2C];  // +0x060 .. +0x08B
    int goods[128];      // +0x08C (player+0x560)
    byte unk_28C[0x60];  // +0x28C .. +0x2EB
    int unk_2EC;         // +0x2EC (player+0x7C0)
};

struct CORE_PLAYER_HEADER
{
    CORE_PLAYER *pointer;  // +0x00
    char name[32];         // +0x04
};

struct CORE_PLAYER_BLOCK
{
    int unk_000[9];    // +0x000
    int level;         // +0x024
    int flags;         // +0x028
    int unk_02C[117];  // +0x02C
};

struct CORE_PLAYER_SAVE
{
    dword size;                   // 0
    int state;                    // 1
    CORE_PLAYER *parent;          // 2
    CORE_PLAYER *children[8];     // 3
    int unk_14C[11];              // 11
    CORE_PLAYER_PROFILE profile;  // 22 (206 dwords)
    int unk_4B0[9];               // 228
    CORE_SHIP_DATA ship;          // 237 (188 dwords)
    int unk_7C4[10];              // 425
    int unk_7EC[20];              // 435
    dword date[6];                // 455
    CORE_PLAYER_BLOCK block;      // 461 (128 dwords)
    int slot;                     // 589
    CORE_PLAYER *slots[6];        // 590
};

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

class CORE_PATH;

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

class CORE_PLAYER : public Entity
{
public:
    CORE_PLAYER();

    virtual ~CORE_PLAYER()
    {
    }

    void SetNameTables(char *goodsNames, char *itemNames);
    int GetGoods(const char *name);
    int AddGoods(const char *name, int amount);
    int GetItem(const char *name);
    int AddItem(const char *name, int amount);
    int TakeItem(const char *name, int amount);
    int FindChild(CORE_PLAYER *child);
    int AddChild(CORE_PLAYER *child);
    int RemoveChild(CORE_PLAYER *child);
    CORE_PLAYER_SAVE *SaveToBuffer(dword *size);
    int LoadFromBuffer(CORE_PLAYER_SAVE *buffer);
    CORE_PLAYER_SAVE *SaveRecord(dword *size);
    int LoadRecord(CORE_PLAYER_SAVE *buffer);
    int AdvanceTime(int delta);
    int SetChildSlot(CORE_PLAYER *other);
    int RemoveChildSlot(CORE_PLAYER *other);
    int FindChildSlot(CORE_PLAYER *other);

    byte unk_004[0x80];             // +0x004 .. +0x083
    int m_elapsedTime;              // +0x084
    int m_levelUpPending;           // +0x088
    dword unk_08C;                  // +0x08C
    dword *m_pMarqueStates;         // +0x090
    int m_stateFlags;               // +0x094
    dword unk_098;                  // +0x098
    dword *m_pNationCount;          // +0x09C
    dword unk_0A0;                  // +0x0A0
    dword unk_0A4;                  // +0x0A4
    dword unk_0A8;                  // +0x0A8
    int m_state;                    // +0x0AC
    CORE_DATE m_date;               // +0x0B0 .. +0x10B
    byte unk_10C[0x1C];             // +0x10C .. +0x127
    CORE_PLAYER *m_parent;          // +0x128
    CORE_PLAYER *m_children[8];     // +0x12C .. +0x14B
    int unk_14C[11];                // +0x14C .. +0x177
    CORE_PLAYER_PROFILE m_profile;  // +0x178 .. +0x4AF
    int unk_4B0[9];                 // +0x4B0 .. +0x4D3
    CORE_SHIP_DATA m_ship;          // +0x4D4 .. +0x7C3
    int unk_7C4[10];                // +0x7C4 .. +0x7EB
    int unk_7EC[20];                // +0x7EC .. +0x83B
    CORE_PLAYER_BLOCK m_block;      // +0x83C .. +0xA3B
    int m_slot;                     // +0xA3C
    CORE_PLAYER *m_slots[6];        // +0xA40 .. +0xA57
    char *m_goodsNames;             // +0xA58
    char *m_itemNames;              // +0xA5C
};

// ---------------------------------------------------------------------------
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
    dword m_recLength;        // +0x010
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
    dword m_bufferCap;        // +0x430
};

// ---------------------------------------------------------------------------
// Controls ini table (0x10003970..0x10003A70).
// ---------------------------------------------------------------------------
struct CORE_CONTROL
{
    int key;    // +0x00
    int unk_04;  // +0x04
    int unk_08;  // +0x08
    int code1;  // +0x0C
    int code2;  // +0x10
};

class CORE_CONTROLS
{
public:
    CORE_CONTROLS();
    int Load();
    int Find(int key, int code);

    char m_fileName[260];         // +0x000
    CORE_CONTROL m_controls[96];  // +0x104 .. +0x883
};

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

    int SetData(CORE_PLAYER *current, CORE_PLAYER **players, int count, int audioService);
    void LogMessage(int, const char *text);
    void SetInterface(VAPI *api, int interfaceValue);
    int LoadAction(VAPI *api, const char *name);
    int RunAction(char *text);
    void GetGoodsText(char *name, const char *key, char *out);
    int FindCommand(char *text, dword *outPos);
    int FindArgDesc(char *text, dword *outPos);
    int ParseLocation(CORE_LOCATION *out, char *text);

    VAPI *m_api;                   // +0x004
    VAPI *m_dispatch;              // +0x008
    int m_audioService;            // +0x00C
    int m_msgTerminal;             // +0x010
    CORE_PLAYER *m_currentPlayer;  // +0x014
    CORE_PLAYER **m_players;       // +0x018
    int m_playerCount;             // +0x01C
    int m_logEnabled;              // +0x020
    char m_text[260];              // +0x024 .. +0x127
    int m_window;                  // +0x128
    int m_interfaceValue;          // +0x12C
    CORE_DIALOG m_dialog;          // +0x130 .. +0x12D7
};

extern CORE_ACTION g_action;
extern CORE_CONTROLS g_controls;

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
extern LOG *g_log;
extern char ExistingFileName[256];
extern char NewFileName[260];

struct CORE_NATION_RECORD
{
    char name[64];  // +0x000
    int nation;     // +0x040
    byte unk[720];  // +0x044
};

struct CORE_NATION_TABLE
{
    dword count;                     // +0x000
    CORE_NATION_RECORD nations[64];  // +0x004
};

extern CORE_NATION_TABLE g_nationTable;
#define g_nations g_nationTable.nations

struct CORE_API_OBJECT
{
    CORE_API_VTABLE *vtable;  // +0x000
};

inline CORE_API_VTABLE *CORE_ApiTable(VAPI *api)
{
    return reinterpret_cast<CORE_API_OBJECT *>(api)->vtable;
}

// ---------------------------------------------------------------------------
// LCORE: main game logic entity (vtable 0x100172F8, size 0x998).
// ---------------------------------------------------------------------------
struct CORE_PACKET
{
    dword unk_00;         // +0x00
    dword command;        // +0x04
    dword unk_08;         // +0x08
    CORE_PLAYER *dialogPlayer;  // +0x0C
    dword argument;       // +0x10

    union
    {
        char data[1];  // +0x14
        CORE_PLAYER *player;
        CORE_LOCATION location;
    };
};

struct CORE_UI_NODE;

struct CORE_NODE_VTABLE
{
    void *slots[17];                       // +0x00 .. +0x40
    void *(*getData)(CORE_UI_NODE *node);  // +0x44
};

struct CORE_UI_NODE
{
    CORE_NODE_VTABLE *vtable;  // +0x000
    int id;                    // +0x004
    byte unk_008[0x24];        // +0x008 .. +0x02B
    int unk_2C;                // +0x02C
    byte unk_030[0x20];        // +0x030 .. +0x04F
    CORE_PLAYER *player;       // +0x050
    byte unk_054[0xEC];        // +0x054 .. +0x13F
    int fieldValues[6];        // +0x140 .. +0x157
    int data[54];              // +0x158 .. +0x22F
};

struct CORE_WORLD_STATE
{
    dword unk_00;            // +0x00
    dword unk_04;            // +0x04
    int nodeHandle;          // +0x08
    byte rest[0x61 - 0x0C];  // +0x0C
};

struct CORE_CHAR_RECORD
{
    int active;           // +0x00
    int unk_04;           // +0x04
    CORE_PLAYER *player;  // +0x08
    int unk_0C;           // +0x0C
    int data[54];         // +0x10 .. +0xE7
};

struct CORE_WORLD_BLOCK
{
    byte unk_00[0x18];  // +0x00 .. +0x17
    int fieldValues[6];  // +0x18 .. +0x2F
    byte unk_30[0x31];  // +0x30 .. +0x60
};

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
    CORE_PLAYER *player;  // +0x04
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
    virtual dword Init(void *api);
    virtual dword Execute(dword DeltaTime);
    virtual dword Realize(dword delta, dword viewIndex);
    virtual dword ProcessMessage(dword iMsg, dword wParam, dword lParam);
    virtual dword ProcessMessage(LPBYTE pMData);

    dword StepMessage(int delta);                            // 0x10004440 helper? actually virtual slot3
    void Tick(int delta);                                    // 0x10004170
    void SetStatusMessage(char *text, int flags, int time);  // 0x10004270
    dword NoCD(int delta, int viewIndex);                    // 0x10006750
    void ClearGameData();                                    // 0x10006870
    int LoadCharacterFiles();                                // 0x10006960
    int SyncLocationToPlayers();                             // 0x10006E20
    int LoadWorldTables();                                   // 0x10006F30
    int LoadInterface(char *logic, char *sub);               // 0x10007150
    int LoadMain(char *logic, char *sub);                    // 0x100078B0
    int LoadSublevel(char *logic, int sub);                  // 0x10007F00
    int LoadCharacters();                                    // 0x100083C0
    int OpenDialogTerminal(CORE_PLAYER *player);             // 0x10008C00
    int LoadQuest(const char *name, int loadAction);         // 0x10008DC0
    int AdvanceStoryLine(int index);                         // 0x10008F00
    int SetStoryLineQuest(const char *story, char *quest);   // 0x100090F0
    int CheckQuests();                                       // 0x100092D0
    int HandlePlayerDeath(CORE_PACKET *packet);              // 0x10009A30
    int RestoreGameState();                                  // 0x10009FF0
    int SaveGame(const char *file);                          // 0x1000A430
    int LoadGame(const char *file);                          // 0x1000B0F0
    int SaveDialogFiles(HANDLE hFile);                       // 0x1000BE30
    CORE_PLAYER *FindPlayerByLocation(CORE_LOCATION *loc);   // 0x1000BF90
    dword GetLocationText(CORE_LOCATION *loc, char *out);    // 0x1000C420
    int SetPause(int pause);                                 // 0x1000C690
    int UpdateLoadingScreen();                               // 0x1000C810
    int SaveAuto();                                          // 0x1000C950
    void CheckMarques();                                     // 0x1000CB40
    int ProcessPacket(CORE_PACKET *packet);                  // 0x10004D40 body
    int ProcessMessage3(dword msg, dword wParam, dword lParam);  // 0x10004680 body
    int UpdateFrame(dword delta);                            // 0x10004440 body

    dword m_id;                    // +0x004
    byte unk_08[4];                // +0x008 .. +0x00B
    int m_ready;                   // +0x00C
    byte unk_10[0x74];             // +0x010 .. +0x083
    VAPI *m_api;                   // +0x084
    CORE_SERVICE1 *m_service1;     // +0x088
    CORE_RENDER *m_renderer;       // +0x08C
    CORE_AUDIO *m_audio;           // +0x090
    void *m_service4;              // +0x094
    CORE_PLAYER **m_players;       // +0x098
    int m_sublevel;                // +0x09C
    int m_playerCount;             // +0x0A0
    int unk_A4;                    // +0x0A4
    int m_selectedPlayer;          // +0x0A8
    CORE_LOCATION m_location;      // +0x0AC .. +0x0F3
    CORE_LOCATION m_prevLocation;  // +0x0F4 .. +0x13B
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
    int unk_988;                   // +0x988
    int m_cdPresent;               // +0x98C
    int m_sequenceTimer;           // +0x990
    int unk_994;                   // +0x994
};

int __stdcall CORE_WriteChunk(HANDLE hFile, const char *lpFileName);  // 0x1000AEB0
int __stdcall CORE_ReadChunk(HANDLE hFile);                           // 0x1000AFD0
int __stdcall CORE_CompressFile(const char *src, const char *dst);    // 0x1000C000
int __stdcall CORE_DecompressFile(const char *src, const char *dst);  // 0x1000C210

Entity *CreateCoreEntity(char *name);

#endif
