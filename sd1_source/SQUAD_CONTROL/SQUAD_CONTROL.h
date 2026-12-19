#ifndef _SQUAD_CONTROL_H_
#define _SQUAD_CONTROL_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "service.h"
#include "vapi.h"

// ---------------------------------------------------------------------------
// Engine interfaces used by SQUAD_CONTROL.
// ---------------------------------------------------------------------------

class SQC_LOG
{
public:
    virtual void v00();
    virtual void v01(void * arg);
};

struct SQC_ICON_BAR
{
    dword m_00;     // +0x00
    dword m_04;     // +0x04
    float m_08;     // +0x08
    float m_0C;     // +0x0C
    float m_10;     // +0x10
};

struct SQC_KEY_ENTRY
{
    dword m_00;     // +0x00
    dword m_04;     // +0x04
    dword m_08;     // +0x08
    dword m_0C;     // +0x0C
    dword m_10;     // +0x10
};

class SQC_KEY_TABLE
{
public:
    int Find(dword a2, dword a3);

    byte m_pad00[0x104];        // +0x000 .. +0x103
    SQC_KEY_ENTRY m_entries[96];// +0x104 .. +0x883
};

class SQC_API
{
public:
    virtual ~SQC_API();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual dword v05(char * a, char * b);
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void *v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22(dword a);
    virtual void v23(RECT_F rect, dword flag);
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29(void * out);
    virtual void v30();
    virtual void *v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual dword v35(char * name, dword size, dword flags);
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void *v40(long id);
    virtual void v41();
    virtual dword v42(char * name, dword flag);
    virtual dword v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void *v50(dword kind);
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void *v59(void * source);
    virtual void *v60(dword kind);
    virtual void v61();
    virtual dword v62(dword a, dword b, dword c);
    virtual void v63();
    virtual dword v64(dword a, dword b, dword c, dword d, dword e);
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual dword v87(char * name, dword height, dword flags);
    virtual void v88(dword font);
    virtual void v89(dword font);
    virtual void v90(dword r, dword g, dword b);
    virtual void v91();
    virtual void v92();
    virtual dword v93(char * text);
    virtual void v94(dword x, dword y, char * text);
};

// The render/log object returned by SQC_API::v60(-1): its first dword is the
// dispatch table and the three event entries live at +0xB4/+0xB8/+0xBC.
class SQC_DISPATCH
{
public:
    VAPI_DISPATCH_TABLE *m_table;   // +0x00

    dword Cmd(dword cmd, dword a, dword b, dword c)
    {
        return m_table->cmd(this, cmd, a, b, c);
    }
    dword Event(dword cmd, dword a, dword b, char * fmt, ...)
    {
        va_list args;
        va_start(args, fmt);
        dword result = m_table->event(this, cmd, a, b, fmt, args);
        va_end(args);
        return result;
    }
    dword EventArgs(dword cmd, dword a, dword b, ...)
    {
        va_list args;
        va_start(args, b);
        dword result = ((dword (__cdecl *)(SQC_DISPATCH *, dword, dword, dword, ...))
                         m_table->event)(this, cmd, a, b);
        va_end(args);
        return result;
    }
};

// ---------------------------------------------------------------------------
// Geometry / face helpers.
// ---------------------------------------------------------------------------

struct SQC_FACE
{
    float x;        // +0x00
    float y;        // +0x04
    float u;        // +0x08
    float v;        // +0x0C
    dword color;    // +0x10
    dword back;     // +0x14
    float a;        // +0x18
    float b;        // +0x1C
};

// A small two-triangle textured quad (0xF8 bytes).
class SQC_QUAD
{
public:
    SQC_QUAD();
    void SetColor(dword color);
    int Setup(int texture, RECT rc, SERVICE * service);
    int SetupEx(int texture, RECT rc, SERVICE * service, RECT texRect,
                RECT srcRect);
    void SetRect(const RECT * rc);
    void Draw();

    SERVICE *m_service;         // +0x00
    SQC_FACE m_faces[6];        // +0x04 .. +0xC3
    int m_texture;              // +0xC4
    RECT m_rect;                // +0xC8 .. +0xD7
    int m_D8;                   // +0xD8
    int m_DC;                   // +0xDC
    int m_texW;                 // +0xE0
    int m_texH;                 // +0xE4
    int m_srcLeft;              // +0xE8
    int m_srcTop;               // +0xEC
    int m_srcRight;             // +0xF0
    int m_srcBottom;            // +0xF4
};

struct SQC_SHIP_OBJECT;

// The 12-face ship status icon (0x20C bytes).
class ICON_HP
{
public:
    ICON_HP();
    int Setup(int a2, RECT rcA, RECT rcB, SERVICE * service);
    int SetupEx(SQC_SHIP_OBJECT * ship, int texture, RECT rcA,
                SERVICE * service, RECT rcB, RECT rcC);
    void SetRect(const RECT * rc);
    void Realize();
    void Update();
    void SetState(BOOL state);
    void Flash(BOOL set_new);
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
    SQC_FACE m_faces[12];       // +0x010 .. +0x18F
    int m_texNormal;            // +0x190
    int m_texDisabled;          // +0x194
    RECT m_rect;                // +0x198 .. +0x1A7
    int m_1A8;                  // +0x1A8
    int m_1AC;                  // +0x1AC
    int m_1B0;                  // +0x1B0
    int m_1B4;                  // +0x1B4
    int m_1B8;                  // +0x1B8
    int m_1BC;                  // +0x1BC
    int m_1C0;                  // +0x1C0
    int m_1C4;                  // +0x1C4
    void *m_owner;              // +0x1C8 (engine ship object)
    SQC_ICON_BAR m_bars[3];     // +0x1CC .. +0x207
    dword m_state;              // +0x208
};

// The engine ship object / system data block.
struct SQC_SHIP_OBJECT
{
    int FindSquadMember(long value);
    dword GetA(int index);
    dword GetB(int index);
    int FindNameA(const char * name);
    dword GetByNameA(const char * name);
    int FindNameB(const char * name);
    dword GetByNameB(const char * name);

    byte  pad_000[0x94];        // +0x000 .. +0x093
    dword m_94;                 // +0x094
    SQC_SHIP_OBJECT *m_98;      // +0x098
    byte  pad_09C[0x10];        // +0x09C .. +0x0AB
    dword m_AC;                 // +0x0AC
    byte  pad_0B0[0x07C];       // +0x0B0 .. +0x12B
    long  m_squad[8];           // +0x12C .. +0x14B
    byte  pad_14C[0x70];        // +0x14C .. +0x1BB
    long  m_id;                 // +0x1BC
    int   m_hp;                 // +0x1C0
    int   m_1C4;                // +0x1C4
    int   m_iconIndex;          // +0x1C8
    byte  pad_1CC[0x08];        // +0x1CC .. +0x1D3
    dword m_valuesA[0x80];      // +0x1D4 .. +0x3D3
    byte  pad_3D4[0x94];        // +0x3D4 .. +0x467
    byte  m_468[0x48];          // +0x468 .. +0x4AF
    byte  pad_4B0[0x08];        // +0x4B0 .. +0x4B7
    union
    {
        dword m_4B8;            // +0x4B8
        struct
        {
            byte m_4B8_lo;      // +0x4B8
            byte m_4B9;         // +0x4B9
            byte m_4BA;         // +0x4BA
            byte m_4BB;         // +0x4BB
        };
    };
    byte  pad_4BC[0x3C];        // +0x4BC .. +0x4F7
    char  m_4F8[0x24];          // +0x4F8 .. +0x51B
    dword m_51C;                // +0x51C
    float m_520;                // +0x520
    dword m_524;                // +0x524
    dword m_528;                // +0x528
    dword m_52C;                // +0x52C
    float m_530;                // +0x530
    byte  m_534;                // +0x534
    byte  pad_535[0x2B];        // +0x535 .. +0x55F
    dword m_valuesB[0x80];      // +0x560 .. +0x75F
    byte  pad_760[0x94];        // +0x760 .. +0x7F3
    float m_7F4;                // +0x7F4
    float m_7F8;                // +0x7F8
    byte  pad_7FC[0x25C];       // +0x7FC .. +0xA57
    char (*m_namesA)[0x20];     // +0xA58
    char (*m_namesB)[0x20];     // +0xA5C
};

typedef SQC_SHIP_OBJECT SQC_SYSTEM;

struct SQC_ENTITY
{
    dword m_00;                 // +0x000
    dword m_04;                 // +0x004
    dword m_08;                 // +0x008
    byte pad_0C[0x44];          // +0x00C .. +0x04F
    SQC_SHIP_OBJECT *m_50;      // +0x050
};

struct SQC_OBJECT_IFACE
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06(dword arg);
};

struct SQC_GAME_INFO
{
    byte pad_000[0x74];         // +0x000 .. +0x073
    char m_74[1];               // +0x074 language name
};

// The ship-info panel (0x224 bytes in the control object).
class SQC_SHIP_INFO
{
public:
    ~SQC_SHIP_INFO();
    int Init(SQC_API * api, SERVICE * service);
    void SetSystem(SQC_SYSTEM * system);
    void Draw(RECT * rc);
    void SetFormat(const char * text);

    SQC_API *m_api;             // +0x000
    SERVICE *m_service;         // +0x004
    char m_format[0x100];       // +0x008 .. +0x107
    SQC_SYSTEM *m_system;       // +0x108
    SQC_QUAD m_quad;            // +0x10C .. +0x203
    int m_texture;              // +0x204
    long m_font;                // +0x208
    byte m_pad20C[0x18];        // +0x20C .. +0x223
};

// The generic %-named icon button (0x120 bytes stride).
class SQC_ACTION_ICON
{
public:
    SQC_ACTION_ICON();
    int Setup(SQC_API * api, SERVICE * service, const char * name);
    dword SetActive(dword active);
    void Draw(RECT * rc);

    SQC_API *m_api;             // +0x000
    SERVICE *m_service;         // +0x004
    dword m_08;                 // +0x008
    SQC_QUAD m_quad;            // +0x00C .. +0x103
    dword m_active;             // +0x104
    int m_texNormal;            // +0x108
    int m_texActive;            // +0x10C
    byte m_pad110[0x10];        // +0x110 .. +0x11F
};

// The top-left command button (0x148 bytes).
class SQC_COMMAND
{
public:
    SQC_COMMAND();
    ~SQC_COMMAND();
    int Setup(SQC_API * api, SERVICE * service);
    dword SetText(const char * text);
    void Draw(RECT * rc);

    SQC_API *m_api;             // +0x000
    SERVICE *m_service;         // +0x004
    dword m_08;                 // +0x008
    SQC_QUAD m_quad;            // +0x00C .. +0x103
    dword m_visible;            // +0x104
    int m_texture;              // +0x108
    long m_font;                // +0x10C
    byte m_pad110[0x14];        // +0x110 .. +0x123
    char m_text[0x20];          // +0x124 .. +0x143
    dword m_textWidth;          // +0x144
};

// One of the 256 squad members (0x658 bytes).
class SQC_ENTRY;

class SQC_SHIP_DATA
{
public:
    SQC_SHIP_DATA();
    ~SQC_SHIP_DATA();
    int Init(SQC_SHIP_OBJECT * ship, SERVICE * service, SQC_API * api);
    int Draw(RECT * rc);
    dword SetSelected(dword selected);

    SERVICE *m_service;         // +0x000
    SQC_API *m_api;             // +0x004
    SQC_SHIP_OBJECT *m_ship;    // +0x008
    SQC_QUAD m_quad1;           // +0x00C .. +0x103
    SQC_QUAD m_quad2;           // +0x104 .. +0x1FB
    SQC_QUAD m_quad3;           // +0x1FC .. +0x2F3
    byte m_pad2F4[0x10];        // +0x2F4 .. +0x303
    dword m_selected;           // +0x304
    long m_font;                // +0x308
    dword m_30C;                // +0x30C
    char m_class[0x20];         // +0x310 .. +0x32F
    dword m_330;                // +0x330
    int   m_334;                // +0x334
    dword m_338;                // +0x338
};

class SQC_ENTRY
{
public:
    SQC_SHIP_OBJECT *m_ship;    // +0x000
    long m_shipId;              // +0x004
    dword m_state;              // +0x008
    dword m_00C[3];             // +0x00C .. +0x017
    SQC_QUAD m_quad;            // +0x018 .. +0x10F
    ICON_HP m_icon;             // +0x110 .. +0x31B
    SQC_SHIP_DATA m_data;       // +0x31C .. +0x657
};

// The localized path / INI helper (0x700 bytes).
class SQC_PATH
{
public:
    SQC_PATH(const char * a2, const char * a3, const char * a4);
    dword ReadIni(const char * app, const char * key, char * out);
    const char * ResolveIni(char * source);
    const char * GetString(char * buffer, const char * key);

    char m_path[0x500];         // +0x000 .. +0x4FF
    char m_iniPath[0x100];      // +0x500 .. +0x5FF
    char m_language[0x100];     // +0x600 .. +0x6FF
};

struct SQC_IDF_FIELD
{
    dword unk_00;               // +0x00
    char  name[0x40];           // +0x04 .. +0x43
    char  value[0x40];          // +0x44 .. +0x83
};

struct SQC_IDF_CACHE
{
    dword fieldCount;               // +0x00
    SQC_IDF_FIELD fields[32];       // +0x04 .. +0x1083
};

class SQC_IDF
{
public:
    SQC_IDF();
    virtual ~SQC_IDF();
    virtual BOOL Open(const char * filename);

    void Close();
    BOOL LoadIndex();
    BOOL ReadHeader();
    BOOL LoadRecord(int index);
    int FindRecord(const char * name, const char * value);
    const char * FindField(int record, const char * fieldName);

    dword m_header0;                    // +0x0004
    int   m_recordCount;                // +0x0008
    dword m_header2;                    // +0x000C
    dword m_fieldCount;                 // +0x0010
    SQC_IDF_FIELD m_fields[32];         // +0x0014 .. +0x1093
    dword m_cacheEnabled;               // +0x1094
    int   m_cacheCount;                 // +0x1098
    int   m_cacheNext;                  // +0x109C
    dword m_cacheIds[32];               // +0x10A0 .. +0x111F
    SQC_IDF_CACHE m_cache[32];          // +0x1120 .. +0x2219F
    HANDLE m_hFile;                     // +0x221A0
    dword m_currentRecord;              // +0x221A4
    dword unk_221A8;                    // +0x221A8
    char  m_filename[MAX_PATH];         // +0x221AC .. +0x222AF
    dword *m_offsets;                   // +0x222B0
    dword *m_keys;                      // +0x222B4
    dword m_lastRecord;                 // +0x222B8
    int   m_lastFieldIndex;             // +0x222BC
};

// ---------------------------------------------------------------------------
// The squad control entity (0x66844 bytes).
// ---------------------------------------------------------------------------

class SQUAD_CONTROL : public Entity
{
public:
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword delta, dword code);
    virtual dword f5(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(MESSAGE * message);

    // helpers
    int  AddShip(long engineId);
    void AddAllShips();
    void DelAllShips();
    int  DelShip(long engineId);
    int  ActivateSelection();
    int  CountInactive();
    int  CycleActionNext();
    int  CycleActionPrev();
    int  CycleCommandNext();
    int  CycleCommandPrev();
    int  UpdateCommandState();
    int  SelectNextShip();
    int  SelectOtherPrev();
    int  FindPlayerIndex();
    int  SetSquadActive(int active);

    dword m_04;                         // +0x004
    dword m_08;                         // +0x008
    dword m_flags;                      // +0x00C
    byte  m_pad10[0x40];                // +0x010 .. +0x04F
    SQC_SHIP_OBJECT *m_playerShip;      // +0x050
    byte  m_pad54[0x30];                // +0x054 .. +0x083
    SQC_API *m_api;                     // +0x084
    SQC_DISPATCH *m_dispatch;           // +0x088
    SERVICE *m_service2;                // +0x08C
    SERVICE *m_service3;                // +0x090
    int   m_shipCount;                  // +0x094
    SQC_ENTRY m_entries[256];           // +0x098 .. +0x65897
    int   m_65898;                      // +0x65898
    int   m_rebuildList;                // +0x6589C
    int   m_658A0;                      // +0x658A0
    SQC_SHIP_INFO m_shipInfo;           // +0x658A4 .. +0x65AC7
    SQC_ACTION_ICON m_actionIcons[4];   // +0x65AC8 .. +0x65F47
    SQC_ACTION_ICON m_commandIcons[5];  // +0x65F48 .. +0x664E7
    SQC_COMMAND m_command;              // +0x664E8 .. +0x6662F
    SQC_QUAD m_quadTime;                // +0x66630 .. +0x66727
    SQC_QUAD m_quadInfo;                // +0x66728 .. +0x6681F
    dword m_66820;                      // +0x66820
    int   m_selectedIndex;              // +0x66824
    int   m_66828;                      // +0x66828
    int   m_6682C;                      // +0x6682C
    int   m_66830;                      // +0x66830
    int   m_66834;                      // +0x66834
    int   m_66838;                      // +0x66838
    dword m_6683C;                      // +0x6683C
    dword m_66840;                      // +0x66840
};

// ---------------------------------------------------------------------------
// Global module data (0_data.cpp).
// ---------------------------------------------------------------------------

extern char aNoCommand[];
extern char aIconsCommandTe[];
extern char aArial_0[];
extern char aIconsShipStatu_0[];
extern char aIconsShipStatu_1[];
extern char aIconsShipInfoT[];
extern char aArial[];
extern char aCannonballs[];
extern char aD[];
extern char aGrapes[];
extern char aD_0[];
extern char aKnippels[];
extern char aD_1[];
extern char aBombs[];
extern char aD_2[];
extern char aIconsSATf[];
extern char aIconsSNTf[];
extern char aArial_1[];
extern char FileName[];
extern char aIconsItUnkTf[];
extern char String1[];
extern char aIconsUnk1Tf[];
extern char aClass[];
extern char a0[];
extern char aIcon[];
extern char aIconsUnk1Tf_0[];
extern char aIconsS1Tf[];
extern char aIconsUnk1Tf_1[];
extern char aIconsS2Tf[];
extern char aIconsUnk2Tf[];
extern char aIconsTflagDTf[];
extern char Format[];
extern char AppName[];
extern char aS[];
extern char aJanuary[];
extern char aFebruary[];
extern char aMarch[];
extern char aApril[];
extern char aMay[];
extern char aJune[];
extern char aJuly[];
extern char aAugust[];
extern char aSeptember[];
extern char aOctober[];
extern char aNovember[];
extern char aDecember[];
extern char aFollowMe[];
extern char aDestroy_0[];
extern char aCapture[];
extern char aRunAway[];
extern char aSeaMap[];
extern char aLand[];
extern char aBoarding[];
extern char aSailTo[];
extern char aAssault_0[];
extern char aSuperiorGlass[];
extern char aFineCraftedGla[];
extern char aGoodGlass[];
extern char aFollowme[];
extern char aDestroy[];
extern char aBoard[];
extern char aRunaway[];
extern char aMap2[];
extern char aTown[];
extern char aBoard_0[];
extern char aChase[];
extern char aAssault[];
extern char aIconsTimeATf[];
extern char aMarker[];
extern char aInfoBar[];
extern char aLb_0[];
extern char aLl_5[];
extern char aPlane[];
extern char aAbordageLoader[];
extern char aAbordageLoader_0[];
extern char aS_0[];
extern char aLl[];
extern char aGotoboard[];
extern char aS_1[];
extern char aGototown[];
extern char aGototown_0[];
extern char aS_2[];
extern char aS_3[];
extern char aGototown_1[];
extern char aGototown_2[];
extern char aS_4[];
extern char aMap[];
extern char aMap_0[];
extern char aMap_1[];
extern char aMap_2[];
extern char aSs[];
extern char aGotomap[];
extern char aGotomap_0[];
extern char aS_5[];
extern char aS_6[];
extern char aGototown_3[];
extern char aGototown_4[];
extern char aS_7[];
extern char aAbordageLoader_1[];
extern char aAbordageLoader_2[];
extern char aS_8[];
extern char aLl_0[];
extern char aGotoboard_0[];
extern char aS_9[];
extern char aGototown_5[];
extern char aGototown_6[];
extern char aS_10[];
extern char aLl_1[];
extern char aL[];
extern char aLb[];
extern char aLl_2[];
extern char aLl_6[];
extern char aSkipTime[];
extern char aSkipTime_0[];
extern char aS_11[];
extern char aShip[];
extern char aShip_0[];
extern char aLl_3[];
extern char aLl_4[];
extern char aIconsShipStatu[];
extern char aShip_1[];
extern char aFort[];
extern char aLb_1[];
extern char aLb_2[];
extern char aLb_3[];
extern char aLb_4[];

extern char g_sqzTextBuffer[0x104];
extern char g_defaultString[12];
extern char g_sqzMsgText[4][0x80];
extern void *g_logObject;
extern char g_sqzInfoText[5][0x80];
extern void *g_keyTable;
extern char g_sqzPathExtraA[4];
extern char g_sqzPathExtraB[0x10];
extern char *g_monthNames[12];
extern char *g_actionNames[4];
extern char *g_commandNames[5];
extern char *g_glassNames[3];

// helpers
const char * __fastcall SQC_FindChar(const char * text, const char * ch);
const char * __fastcall SQC_SkipToChar(const char * text, char * out,
                                       const char * stop);

__declspec(dllexport) Entity * CreateEntity(char * name);

#endif
