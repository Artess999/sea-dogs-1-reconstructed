#ifndef _SQUAD_CONTROL_H_
#define _SQUAD_CONTROL_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "face.h"
#include "idf.h"
#include "log.h"
#include "entity.h"
#include "message.h"
#include "service.h"
#include "sound_api.h"
#include "vapi.h"

// ---------------------------------------------------------------------------
// Engine interfaces used by SQUAD_CONTROL.
// ---------------------------------------------------------------------------

struct SQC_ICON_BAR
{
    dword m_topOffset;     // +0x00 top edge within the icon
    dword m_bottomOffset;  // +0x04 bottom edge within the icon
    float m_uvTop;         // +0x08 atlas V of the top edge
    float m_uvBottom;      // +0x0C atlas V of the bottom edge
    float m_value;         // +0x10 current bar fill ratio
};

struct SQC_KEY_ENTRY
{
    dword m_eventType;     // +0x00
    dword unk_04;          // +0x04
    dword unk_08;          // +0x08
    dword m_primaryKey;    // +0x0C
    dword m_secondaryKey;  // +0x10
};

class SQC_KEY_TABLE
{
public:
    int Find(dword eventType, dword keyCode);

    byte unk_000[0x104];       // +0x000 .. +0x103
    SQC_KEY_ENTRY m_keys[96];  // +0x104 .. +0x883
};

// The render/log object returned by VAPI::v60(-1): its first dword is the
// dispatch table and the three event entries live at +0xB4/+0xB8/+0xBC.
class SQC_DISPATCH
{
public:
    VAPI_DISPATCH_TABLE *m_table;  // +0x00

    void Cmd(dword cmd, dword arg0, dword arg1, void *fmt)
    {
        m_table->Send_Command(this, cmd, arg0, arg1, (char *)fmt);
    }

    dword Event(dword cmd, dword arg0, dword arg1, char *fmt, ...)
    {
        va_list args;
        va_start(args, fmt);
        dword result = (dword)m_table->Send_Message(this, cmd, arg0, arg1, fmt, args);
        va_end(args);
        return result;
    }

    dword EventArgs(dword cmd, dword arg0, dword arg1, ...)
    {
        va_list args;
        va_start(args, arg1);
        dword result = (dword)((long(__cdecl *)(SQC_DISPATCH *, dword, dword, dword, ...))m_table->Send_Message)(
            this, cmd, arg0, arg1);
        va_end(args);
        return result;
    }
};

// ---------------------------------------------------------------------------
// Geometry / face helpers.
// ---------------------------------------------------------------------------
class SQC_QUAD
{
public:
    SQC_QUAD();
    void SetColor(dword color);
    int Setup(int texture, RECT rc, SERVICE *service);
    int SetupEx(int texture, RECT rc, SERVICE *service, RECT texRect, RECT srcRect);
    void SetRect(const RECT *rc);
    void Draw();

    SERVICE *m_service;        // +0x00
    TEXTURED_FACE m_faces[6];  // +0x04 .. +0xC3
    int m_texture;             // +0xC4
    RECT m_rect;               // +0xC8 .. +0xD7
    RECT m_texRect;            // +0xD8 .. +0xE7
    RECT m_srcRect;            // +0xE8 .. +0xF7
};

struct SQC_SHIP_OBJECT;

// The 12-face ship status icon (0x20C bytes).
class ICON_HP
{
public:
    ICON_HP();
    int Setup(int texture, RECT rc, RECT texRect, SERVICE *service);
    int SetupEx(SQC_SHIP_OBJECT *ship, int texture, RECT rc, SERVICE *service, RECT texRect, RECT srcRect);
    void SetRect(const RECT *rc);
    void Realize();
    void Update();
    void SetState(BOOL state);
    void Flash(BOOL startFlash);

    void ApplyFaceColor(dword color)
    {
        for (int i = 0; i < 6; ++i)
        {
            m_faces[i].color = color;
            m_faces[i + 6].color = color;
        }
    }

    SERVICE *m_service;         // +0x000
    dword m_flashOn;            // +0x004
    dword m_healthChecks;       // +0x008
    dword m_flashTimer;         // +0x00C
    TEXTURED_FACE m_faces[12];  // +0x010 .. +0x18F
    int m_texNormal;            // +0x190
    int m_texDisabled;          // +0x194
    RECT m_rect;                // +0x198 .. +0x1A7
    RECT m_texRect;             // +0x1A8 .. +0x1B7
    RECT m_srcRect;             // +0x1B8 .. +0x1C7
    void *m_owner;              // +0x1C8 (engine ship object)
    SQC_ICON_BAR m_bars[3];     // +0x1CC .. +0x207
    dword m_state;              // +0x208
};

// The engine ship object / system data block.
struct SQC_SHIP_OBJECT
{
    int FindSquadMember(long memberRef);
    dword GetItemCount(int index);
    dword GetGoodCount(int index);
    int FindGoodIndex(const char *name);
    dword GetGoodCountByName(const char *name);
    int FindItemIndex(const char *name);
    dword GetItemCountByName(const char *name);

    byte pad_000[0x94];             // +0x000 .. +0x093
    int m_stateFlags;               // +0x094 command availability flags
    SQC_SHIP_OBJECT *m_targetShip;  // +0x098
    byte pad_09C[0x10];             // +0x09C .. +0x0AB
    dword m_state;                  // +0x0AC
    byte pad_0B0[0x07C];            // +0x0B0 .. +0x12B
    long m_squadMembers[8];         // +0x12C .. +0x14B
    byte pad_14C[0x70];             // +0x14C .. +0x1BB
    long m_id;                      // +0x1BC
    int m_hp;                       // +0x1C0
    int unk_1C4;                    // +0x1C4
    int m_iconIndex;                // +0x1C8 flag icon index
    byte pad_1CC[0x08];             // +0x1CC .. +0x1D3
    dword m_items[0x80];            // +0x1D4 .. +0x3D3
    byte pad_3D4[0x94];             // +0x3D4 .. +0x467
    byte m_location[0x48];          // +0x468 .. +0x4AF location payload (PLAYER_LOCATION)
    byte pad_4B0[0x08];             // +0x4B0 .. +0x4B7

    union
    {
        dword m_viewState;  // +0x4B8

        struct
        {
            byte m_viewState_lo;  // +0x4B8
            byte m_viewMode;      // +0x4B9
            byte unk_4BA;         // +0x4BA
            byte unk_4BB;         // +0x4BB
        };
    };

    byte pad_4BC[0x3C];          // +0x4BC .. +0x4F7
    char m_model[0x24];          // +0x4F8 .. +0x51B ship model filename (and trailing dword)
    dword m_hullCur;             // +0x51C
    float m_hullRatio;           // +0x520
    dword m_crewMax;             // +0x524
    dword unk_528;               // +0x528
    dword m_crewCur;             // +0x52C
    float m_crewRatio;           // +0x530
    byte m_cannonType;           // +0x534 first byte of the cannon type name
    byte pad_535[0x2B];          // +0x535 .. +0x55F
    dword m_goods[0x80];         // +0x560 .. +0x75F
    byte pad_760[0x94];          // +0x760 .. +0x7F3
    float m_curRig;              // +0x7F4
    float m_rigRatio;            // +0x7F8
    byte pad_7FC[0x25C];         // +0x7FC .. +0xA57
    char (*m_goodsNames)[0x20];  // +0xA58
    char (*m_itemNames)[0x20];   // +0xA5C
};

typedef SQC_SHIP_OBJECT SQC_SYSTEM;

struct SQC_ENTITY
{
    dword unk_00;             // +0x000
    dword unk_04;             // +0x004
    dword unk_08;             // +0x008
    byte pad_0C[0x44];        // +0x00C .. +0x04F
    SQC_SHIP_OBJECT *m_ship;  // +0x050
};

struct SQC_OBJECT_IFACE
{
    virtual void unkSlot00();
    virtual void unkSlot04();
    virtual void unkSlot08();
    virtual void unkSlot0C();
    virtual void unkSlot10();
    virtual void unkSlot14();
    virtual void ProcessMessage(dword messagePtr);
};

struct SQC_GAME_INFO
{
    byte pad_000[0x74];  // +0x000 .. +0x073
    char m_language[1];  // +0x074 language name
};

// The ship-info panel (0x224 bytes in the control object).
class SQC_SHIP_INFO
{
public:
    ~SQC_SHIP_INFO();
    int Init(VAPI *api, SERVICE *service);
    void SetSystem(SQC_SYSTEM *system);
    void Draw(RECT *rc);
    void SetFormat(const char *text);

    VAPI *m_api;           // +0x000
    SERVICE *m_service;    // +0x004
    char m_format[0x100];  // +0x008 .. +0x107
    SQC_SYSTEM *m_system;  // +0x108
    SQC_QUAD m_quad;       // +0x10C .. +0x203
    int m_texture;         // +0x204
    long m_font;           // +0x208
    byte pad_20C[0x18];    // +0x20C .. +0x223
};

// The generic %-named icon button (0x120 bytes stride).
class SQC_ACTION_ICON
{
public:
    SQC_ACTION_ICON();
    int Setup(VAPI *api, SERVICE *service, const char *name);
    dword SetActive(dword active);
    void Draw(RECT *rc);

    VAPI *m_api;          // +0x000
    SERVICE *m_service;   // +0x004
    dword unk_08;         // +0x008
    SQC_QUAD m_quad;      // +0x00C .. +0x103
    dword m_active;       // +0x104
    int m_texNormal;      // +0x108
    int m_texActive;      // +0x10C
    byte pad_110[0x10];   // +0x110 .. +0x11F
};

// The top-left command button (0x148 bytes).
class SQC_COMMAND
{
public:
    SQC_COMMAND();
    ~SQC_COMMAND();
    int Setup(VAPI *api, SERVICE *service);
    dword SetText(const char *text);
    void Draw(RECT *rc);

    VAPI *m_api;          // +0x000
    SERVICE *m_service;   // +0x004
    dword unk_08;         // +0x008
    SQC_QUAD m_quad;      // +0x00C .. +0x103
    dword m_visible;      // +0x104
    int m_texture;        // +0x108
    long m_font;          // +0x10C
    byte pad_110[0x14];   // +0x110 .. +0x123
    char m_text[0x20];    // +0x124 .. +0x143
    dword m_textWidth;    // +0x144
};

// One of the 256 squad members (0x658 bytes).
class SQC_ENTRY;

class SQC_SHIP_DATA
{
public:
    SQC_SHIP_DATA();
    ~SQC_SHIP_DATA();
    int Init(SQC_SHIP_OBJECT *ship, SERVICE *service, VAPI *api);
    int Draw(RECT *rc);
    dword SetSelected(dword selected);

    SERVICE *m_service;       // +0x000
    VAPI *m_api;              // +0x004
    SQC_SHIP_OBJECT *m_ship;  // +0x008
    SQC_QUAD m_quad1;         // +0x00C .. +0x103
    SQC_QUAD m_quad2;         // +0x104 .. +0x1FB
    SQC_QUAD m_quad3;         // +0x1FC .. +0x2F3
    byte pad_2F4[0x10];       // +0x2F4 .. +0x303
    dword m_selected;         // +0x304
    long m_font;              // +0x308
    dword unk_30C;            // +0x30C
    char m_class[0x20];       // +0x310 .. +0x32F
    dword unk_330;            // +0x330
    int m_actionIndex;        // +0x334
    dword m_target;           // +0x338 target ship pointer
};

class SQC_ENTRY
{
public:
    SQC_SHIP_OBJECT *m_ship;  // +0x000
    long m_shipId;            // +0x004
    dword m_active;           // +0x008
    dword unk_00C[3];         // +0x00C .. +0x017
    SQC_QUAD m_quad;          // +0x018 .. +0x10F
    ICON_HP m_icon;           // +0x110 .. +0x31B
    SQC_SHIP_DATA m_data;     // +0x31C .. +0x657
};

// The localized path / INI helper (0x700 bytes).
class SQC_PATH
{
public:
    SQC_PATH(const char *pathSuffix, const char *pathPrefix, const char *language);
    dword ReadIni(const char *app, const char *key, char *out);
    const char *ResolveIni(char *source);
    const char *GetString(char *buffer, const char *key);

    char m_path[0x500];      // +0x000 .. +0x4FF
    char m_iniPath[0x100];   // +0x500 .. +0x5FF
    char m_language[0x100];  // +0x600 .. +0x6FF
};

class SQC_IDF
{
public:
    SQC_IDF();
    virtual ~SQC_IDF();
    virtual BOOL Open(const char *filename);

    void Close();
    BOOL LoadIndex();
    BOOL ReadHeader();
    BOOL LoadRecord(int index);
    int FindRecord(const char *name, const char *value);
    const char *FindField(int record, const char *fieldName);

    dword unk_0004;               // +0x0004
    int m_recordCount;            // +0x0008
    dword unk_000C;               // +0x000C
    dword m_fieldCount;           // +0x0010
    IDF_FIELD m_fields[32];       // +0x0014 .. +0x1093
    dword m_cacheEnabled;         // +0x1094
    int m_cacheCount;             // +0x1098
    int m_cacheNext;              // +0x109C
    dword m_cacheIds[32];         // +0x10A0 .. +0x111F
    IDF_CACHE_ENTRY m_cache[32];  // +0x1120 .. +0x2219F
    HANDLE m_hFile;               // +0x221A0
    dword m_currentRecord;        // +0x221A4
    dword unk_221A8;              // +0x221A8
    char m_filename[MAX_PATH];    // +0x221AC .. +0x222AF
    dword *m_offsets;             // +0x222B0
    dword *m_keys;                // +0x222B4
    dword m_lastRecord;           // +0x222B8
    int m_lastFieldIndex;         // +0x222BC
};

// ---------------------------------------------------------------------------
// The squad control entity (0x66844 bytes).
// ---------------------------------------------------------------------------

class SQUAD_CONTROL : public Entity
{
public:
    virtual dword Init(void *api);
    virtual dword Execute(dword DeltaTime);
    virtual dword Realize(dword DeltaTime, dword viewport_code);
    virtual dword ProcessMessage(dword iMsg, dword wParam, dword lParam);
    virtual dword ProcessMessage(LPBYTE pMData);

    // helpers
    int AddShip(long engineId);
    void AddAllShips();
    void DelAllShips();
    int DelShip(long engineId);
    int ActivateSelection();
    int CountInactive();
    int CycleActionNext();
    int CycleActionPrev();
    int CycleCommandNext();
    int CycleCommandPrev();
    int UpdateCommandState();
    int SelectNextShip();
    int SelectOtherPrev();
    int FindPlayerIndex();
    int SetSquadActive(int active);

    dword m_id;                         // +0x004
    dword unk_08;                       // +0x008
    dword m_flags;                      // +0x00C
    byte pad_10[0x40];                  // +0x010 .. +0x04F
    SQC_SHIP_OBJECT *m_playerShip;      // +0x050
    byte pad_54[0x30];                  // +0x054 .. +0x083
    VAPI *m_api;                        // +0x084
    SQC_DISPATCH *m_dispatch;           // +0x088
    SERVICE *m_service2;                // +0x08C
    SOUND_API *m_service3;              // +0x090
    int m_shipCount;                    // +0x094
    SQC_ENTRY m_entries[256];           // +0x098 .. +0x65897
    int m_uiMode;                       // +0x65898 1=normal 3=select ship 4=select action 5=select command
    int m_rebuildList;                  // +0x6589C
    int unk_658A0;                      // +0x658A0
    SQC_SHIP_INFO m_shipInfo;           // +0x658A4 .. +0x65AC7
    SQC_ACTION_ICON m_actionIcons[4];   // +0x65AC8 .. +0x65F47
    SQC_ACTION_ICON m_commandIcons[5];  // +0x65F48 .. +0x664E7
    SQC_COMMAND m_command;              // +0x664E8 .. +0x6662F
    SQC_QUAD m_quadTime;                // +0x66630 .. +0x66727
    SQC_QUAD m_quadInfo;                // +0x66728 .. +0x6681F
    dword m_currentShip;                // +0x66820 active ship/system pointer
    int m_selectedIndex;                // +0x66824
    int m_commandIndex;                 // +0x66828
    int unk_6682C;                      // +0x6682C
    int m_showCommand;                  // +0x66830
    int m_hasSpyglass;                  // +0x66834
    int m_viewMode;                     // +0x66838
    dword m_markerHandle;               // +0x6683C
    dword m_hideInterface;              // +0x66840
};

// ---------------------------------------------------------------------------
// Global module data (0_data.cpp).
// ---------------------------------------------------------------------------

extern char g_strNoCommand[];
extern char g_strIconsCommandTextTf[];
extern char g_strArial[];
extern char g_strIconsShipStatusTf[];
extern char g_strIconsShipStatusDisabledTf[];
extern char g_strIconsShipInfoTf[];
extern char g_strArial_2[];
extern char g_strCannonballs[];
extern char g_strFormatInt[];
extern char g_strGrapes[];
extern char g_strFormatInt_2[];
extern char g_strKnippels[];
extern char g_strFormatInt_3[];
extern char g_strBombs[];
extern char g_strFormatInt_4[];
extern char g_strIconsActionActiveTfFormat[];
extern char g_strIconsActionNormalTfFormat[];
extern char g_strArial_3[];
extern char g_strResourceWorldsShipsIdf[];
extern char g_strIconsItemUnknownTf[];
extern char g_strFieldFilename[];
extern char g_strIconsUnknown1Tf[];
extern char g_strFieldClass[];
extern char g_strZero[];
extern char g_strFieldIcon[];
extern char g_strIconsUnknown1Tf_2[];
extern char g_strIconsShipSelectedTfFormat[];
extern char g_strIconsUnknown1Tf_3[];
extern char g_strIconsShipNormalTfFormat[];
extern char g_strIconsUnknown2Tf[];
extern char g_strIconsFlagTfFormat[];
extern char g_strInterfaceIniPathFormat[];
extern char g_strIniAppName[];
extern char g_strKeyTemplate[];
extern char g_strJanuary[];
extern char g_strFebruary[];
extern char g_strMarch[];
extern char g_strApril[];
extern char g_strMay[];
extern char g_strJune[];
extern char g_strJuly[];
extern char g_strAugust[];
extern char g_strSeptember[];
extern char g_strOctober[];
extern char g_strNovember[];
extern char g_strDecember[];
extern char g_strFollowMe[];
extern char g_strDestroy[];
extern char g_strCapture[];
extern char g_strRunAway[];
extern char g_strSeaMap[];
extern char g_strLand[];
extern char g_strBoarding[];
extern char g_strSailTo[];
extern char g_strAssault[];
extern char g_strSuperiorGlass[];
extern char g_strFineCraftedGlass[];
extern char g_strGoodGlass[];
extern char g_strIconFollowMe[];
extern char g_strIconDestroy[];
extern char g_strIconBoard[];
extern char g_strIconRunaway[];
extern char g_strIconMap[];
extern char g_strIconTown[];
extern char g_strIconBoard_2[];
extern char g_strIconChase[];
extern char g_strIconAssault[];
extern char g_strIconsTimeActiveTf[];
extern char g_strMarker[];
extern char g_strInfoBar[];
extern char g_strFormatLb[];
extern char g_strFormatLl[];
extern char g_strPlane[];
extern char g_strAbordageLoader[];
extern char g_strAbordageLoader_2[];
extern char g_strFormatS[];
extern char g_strFormatLl_2[];
extern char g_strGotoBoard[];
extern char g_strFormatS_2[];
extern char g_strGotoTown[];
extern char g_strGotoTown_2[];
extern char g_strFormatS_3[];
extern char g_strFormatS_4[];
extern char g_strGotoTown_3[];
extern char g_strGotoTown_4[];
extern char g_strFormatS_5[];
extern char g_strMap[];
extern char g_strMap_2[];
extern char g_strMap_3[];
extern char g_strMap_4[];
extern char g_strFormatSs[];
extern char g_strGotoMap[];
extern char g_strGotoMap_2[];
extern char g_strFormatS_6[];
extern char g_strFormatS_7[];
extern char g_strGotoTown_5[];
extern char g_strGotoTown_6[];
extern char g_strFormatS_8[];
extern char g_strAbordageLoader_3[];
extern char g_strAbordageLoader_4[];
extern char g_strFormatS_9[];
extern char g_strFormatLl_3[];
extern char g_strGotoBoard_2[];
extern char g_strFormatS_10[];
extern char g_strGotoTown_7[];
extern char g_strGotoTown_8[];
extern char g_strFormatS_11[];
extern char g_strFormatLl_4[];
extern char g_strFormatL[];
extern char g_strFormatLb_2[];
extern char g_strFormatLl_5[];
extern char g_strFormatLl_6[];
extern char g_strSkipTime[];
extern char g_strSkipTime_2[];
extern char g_strFormatS_12[];
extern char g_strShip[];
extern char g_strShip_2[];
extern char g_strFormatLl_7[];
extern char g_strFormatLl_8[];
extern char g_strIconsShipStatusTf_2[];
extern char g_strShip_3[];
extern char g_strFort[];
extern char g_strFormatLb_3[];
extern char g_strFormatLb_4[];
extern char g_strFormatLb_5[];
extern char g_strFormatLb_6[];

extern char g_textBuffer[0x104];
extern char g_iniDefaultString[12];
extern char g_actionText[4][0x80];
extern void *g_logObject;
extern char g_commandText[5][0x80];
extern void *g_keyTable;
extern char g_pathPrefix[4];
extern char g_pathSuffix[0x10];
extern char *g_monthNames[12];
extern char *g_actionNames[4];
extern char *g_commandNames[5];
extern char *g_glassNames[3];

// helpers
const char *__fastcall SQC_FindChar(const char *text, const char *substring);
const char *__fastcall SQC_SkipToChar(const char *text, char *out, const char *stop);

__declspec(dllexport) Entity *CreateEntity(char *name);

#endif
