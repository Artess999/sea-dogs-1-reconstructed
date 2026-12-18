#ifndef _TARGET_H_
#define _TARGET_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "TARGET_strings.h"

// ---------------------------------------------------------------------------
// Engine interfaces used by this module.
// ---------------------------------------------------------------------------

struct TARGET_GAMEINFO
{
    byte unk_00[0x74];      // +0x00 .. +0x73
    char name[1];           // +0x74 language token
};

struct TARGET_VIEW
{
    byte  unk_00[0x30];     // +0x00 .. +0x2F
    int   m_30;             // +0x30
    int   m_34;             // +0x34
    int   m_38;             // +0x38
    int   m_3C;             // +0x3C
};

// Slot N of the engine API is at vtable offset N*4.
class TARGET_API
{
public:
    virtual ~TARGET_API();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual dword v05(char * name, dword arg);
    virtual dword v06(dword flag, char * name);
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22(void * clip);
    virtual dword v23(RECT_F rect, dword flag);
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29(void * size);
    virtual void v30();
    virtual TARGET_GAMEINFO *v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void *v40(dword id);
    virtual void v41();
    virtual long v42(char * name, dword arg);
    virtual void v43();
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
    virtual void v60();
    virtual void v61();
    virtual void v62(dword a, dword b, dword c);
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual dword v73(dword arg);
    virtual void v74();
    virtual void *v75(dword arg);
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
    virtual long v87(char * name, dword height, dword flags);
    virtual void v88(dword font);
    virtual void v89(dword font);
    virtual void v90(dword r, dword g, dword b);
    virtual void v91();
    virtual dword v92();
    virtual dword v93(char * text);
    virtual void v94(dword x, dword y, char * text);
};

class TARGET_SERVICE
{
public:
    virtual ~TARGET_SERVICE();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual dword v06(char * name);
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual dword v12(void * face, dword texture);
    virtual void v13();
    virtual void v14(dword handle);
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual double v19(dword handle, float * a, float * b);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual double v23(dword handle, float value);
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27(dword a, dword b);
    virtual dword v28(dword a, dword * out);
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual float v32(float * a, float * b, dword * hitId, dword * hitFlag,
                      dword * hitParam, float * out, dword flag,
                      dword * list);
    virtual void v33();
    virtual void v34();
    virtual void v35(void * data);
};

// ---------------------------------------------------------------------------
// Faces, quads and the 0xF8 panel helper.
// ---------------------------------------------------------------------------

struct TARGET_FACE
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

struct TARGET_QUAD
{
    TARGET_FACE face[6];    // +0x00 .. +0xBF

    void Setup(float left, float right, float bottom, float top);
};

void __fastcall SetupFace(TARGET_FACE * face, int color, float x, float y,
                          float u, float v, float a, float b, int back);

// The textured panel: owner, six faces, texture handle and three rects.
class TARGET_PANEL
{
public:
    TARGET_PANEL();

    dword Setup(long handle, RECT rc, TARGET_SERVICE * owner);
    dword SetupTextured(long texture, RECT rcA, TARGET_SERVICE * owner,
                        RECT rcB, RECT rcC);
    void Draw();

    TARGET_SERVICE *m_owner;     // +0x000
    TARGET_FACE m_face[6];       // +0x004 .. +0x0C3
    long m_handle;               // +0x0C4
    RECT m_rectA;                // +0x0C8
    RECT m_rectB;                // +0x0D8
    RECT m_rectC;                // +0x0E8
};

struct TARGET_MATRIX
{
    float m[16];                 // +0x00 .. +0x3F

    void Build(float a2, float a3, float a4, float a5, float a6,
               float a7, float a8);
};

// ---------------------------------------------------------------------------
// Engine-owned player/system state at entity +0x50.
// ---------------------------------------------------------------------------

class TARGET_SYSTEMDATA
{
public:
    dword GetItemCount(dword index);
    int FindTypeA(char * name);
    int FindTypeB(char * name);

    byte  unk_000[0x1BC];        // +0x000 .. +0x1BB
    dword m_entityId;            // +0x1BC
    dword unk_1C0;               // +0x1C0
    dword unk_1C4;               // +0x1C4
    int   m_nation;              // +0x1C8
    dword unk_1CC;               // +0x1CC
    dword unk_1D0;               // +0x1D0
    dword m_itemCounts[0x80];    // +0x1D4 .. +0x3D3
    byte  unk_3D4[0x94];         // +0x3D4 .. +0x467
    char  m_islandName[0x48];    // +0x468 .. +0x4AF
    byte  unk_4B0[0x28];         // +0x4B0 .. +0x4D7
    char  m_name4D8[0x20];       // +0x4D8 .. +0x4F7
    char  m_name4F8[0x20];       // +0x4F8 .. +0x517 ("fort", ship class...)
    dword m_518;                 // +0x518
    dword m_51C;                 // +0x51C
    float m_520;                 // +0x520
    dword m_524;                 // +0x524
    dword m_528;                 // +0x528
    dword m_52C;                 // +0x52C
    dword m_530;                 // +0x530
    char  m_weaponType[0x40];    // +0x534 .. +0x573
    byte  unk_574[0x24C];        // +0x574 .. +0x7BF
    int   m_type7C0;             // +0x7C0
    int   m_7C4;                 // +0x7C4
    byte  unk_7C8[0x30];         // +0x7C8 .. +0x7F7
    float m_7F8;                 // +0x7F8
    byte  unk_7FC[0x40];         // +0x7FC .. +0x83B
    int   m_83C;                 // +0x83C
    int   m_840;                 // +0x840
    int   m_844;                 // +0x844
    int   m_848;                 // +0x848
    int   m_84C;                 // +0x84C
    byte  unk_850[0x208];        // +0x850 .. +0xA57
    char (*m_typeNamesA)[0x20];  // +0xA58
    char (*m_typeNamesB)[0x20];  // +0xA5C
    byte  unk_A60[0x04];         // +0xA60 .. +0xA63
};

// Engine entity returned by v40(): fields read by the target logic.
struct TARGET_ENTITY
{
    byte  unk_00[0x50];          // +0x00 .. +0x4F
    TARGET_SYSTEMDATA *m_50;     // +0x50
    byte  unk_54[0x60];          // +0x54 .. +0xB3
    float m_B4;                  // +0xB4
    float m_B8;                  // +0xB8
    float m_BC;                  // +0xBC
    byte  unk_C0[0x44];          // +0xC0 .. +0x103
    float m_104;                 // +0x104
    float m_108;                 // +0x108
    float m_10C;                 // +0x10C
    byte  unk_110[0x8C];         // +0x110 .. +0x19B
    float m_19C;                 // +0x19C
};

// ---------------------------------------------------------------------------
// Entity bases and the 0xF8/0x700 helpers.
// ---------------------------------------------------------------------------

class TARGET_BASE : public Entity
{
public:
    TARGET_BASE();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5);

    dword m_id;                         // +0x004
    dword m_08;                         // +0x008
    dword m_flags;                      // +0x00C
    long  m_handle;                     // +0x010
    dword m_14;                         // +0x014
    dword m_18;                         // +0x018
    dword m_1C;                         // +0x01C
    dword m_20;                         // +0x020
    byte  pad0[0x2C];                   // +0x024 .. +0x04F
    TARGET_SYSTEMDATA *m_50;            // +0x050
    byte  pad1[0x30];                   // +0x054 .. +0x083
    TARGET_MATRIX m_matrix;             // +0x084 .. +0x0C3
    byte  pad2[0x40];                   // +0x0C4 .. +0x103
    dword m_104[3];                     // +0x104 .. +0x10F
    float m_110[3];                     // +0x110 .. +0x11B
    float m_11C[3];                     // +0x11C .. +0x127
    dword m_128;                        // +0x128
    dword m_12C;                        // +0x12C
    dword m_130;                        // +0x130
    dword m_134;                        // +0x134
    byte  pad3[0x08];                   // +0x138 .. +0x13F
    float m_value[6];                   // +0x140 .. +0x157
};

// The localized INI path helper (0x700 bytes).
class TARGET_PATH
{
public:
    TARGET_PATH(const char * a2, const char * a3, const char * a4);
    ~TARGET_PATH();

    void ResolveIni(char * source);

    char m_dir[0x100];      // +0x000 .. +0x0FF
    char m_key[0x400];      // +0x100 .. +0x4FF
    char m_ini[0x100];      // +0x500 .. +0x5FF
    char m_language[0x100]; // +0x600 .. +0x6FF
};

// Binary IDF reader, identical to the ISLAND-family layout (0x222C0 bytes).
struct TARGET_FIELD
{
    dword unk_00;           // +0x00
    char  name[0x40];       // +0x04 .. +0x43
    char  value[0x40];      // +0x44 .. +0x83
};

struct TARGET_CACHE_ENTRY
{
    dword fieldCount;       // +0x00
    TARGET_FIELD fields[32];// +0x04 .. +0x1083
};

class TARGET_IDF
{
public:
    TARGET_IDF();
    virtual ~TARGET_IDF();
    virtual BOOL Open(const char * filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char * FindField(int record, const char * fieldName);

    dword m_header0;                    // +0x0004
    int   m_recordCount;                // +0x0008
    dword m_header2;                    // +0x000C
    dword m_fieldCount;                 // +0x0010
    TARGET_FIELD m_fields[32];          // +0x0014 .. +0x1093
    dword m_cacheEnabled;               // +0x1094
    int   m_cacheCount;                 // +0x1098
    int   m_cacheNext;                  // +0x109C
    dword m_cacheIds[32];               // +0x10A0 .. +0x111F
    TARGET_CACHE_ENTRY m_cache[32];     // +0x1120 .. +0x2219F
    HANDLE m_hFile;                     // +0x221A0
    dword m_currentRecord;              // +0x221A4
    dword unk_221A8;                    // +0x221A8
    char  m_filename[MAX_PATH];         // +0x221AC .. +0x222AF
    dword *m_offsets;                   // +0x222B0
    dword *m_keys;                      // +0x222B4
    dword unk_222B8;                    // +0x222B8
    int   m_lastFieldIndex;             // +0x222BC
};

// ---------------------------------------------------------------------------
// The module data tables (global object at 0x1000F870).
// ---------------------------------------------------------------------------

struct TARGET_SHIP
{
    int   m_class;          // +0x000
    char  m_name[0x40];     // +0x004 (type, later the loaded .nme string)
    int   m_capacity;       // +0x044
    int   m_maxcrew;        // +0x048
    int   m_mincrew;        // +0x04C
    int   m_length;         // +0x050
    float m_speedrate;      // +0x054
    float m_turnrate;       // +0x058
    int   m_hitpoint;       // +0x05C
    int   m_draft[2];       // +0x060
    int   m_damagemin;      // +0x068
    int   m_cannonforward;  // +0x06C
    int   m_cannonback[3];  // +0x070
    int   m_deckcannons[3]; // +0x07C
    int   m_cannons;        // +0x088
    int   m_cannonstotal;   // +0x08C
    int   m_buyprice;       // +0x090
    int   m_sellprice;      // +0x094
    char  m_filename[0x40]; // +0x098 .. +0x0D7
    int   m_nameId;         // +0x0D8
    int   m_weaponType;     // +0x0DC
};

struct TARGET_CANNON
{
    char  m_name[0x40];     // +0x000
    int   m_firerange;      // +0x040
    float m_damage;         // +0x044
    int   m_reloadtime;     // +0x048
    int   m_weight;         // +0x04C
    int   m_price;          // +0x050
    int   m_54;             // +0x054
    int   m_params[5];      // +0x058 .. +0x06B
    char  m_filename[0x40]; // +0x06C .. +0x0AB
};

struct TARGET_NATION
{
    char  m_name[0x40];     // +0x000
    char  m_filename[0x40]; // +0x040
    char  m_text[0x40];     // +0x080
    char  m_music[0x4C];    // +0x0C0 .. +0x10B
};

struct TARGET_ISLAND
{
    char  m_00[0x40];       // +0x000 (class, then the loaded .nme string)
    char  m_40[0x40];       // +0x040 (name / file base)
    char  m_80[0x40];       // +0x080 (town)
    char  m_C0[0x40];       // +0x0C0 (trade name)
    int   m_nation;         // +0x100
    int   m_mapCell;        // +0x104
    int   m_type[3];        // +0x108 .. +0x113
    int   m_114;            // +0x114
    int   m_118;            // +0x118
};

struct TARGET_OFFICER
{
    char  m_name[0x40];         // +0x000
    int   m_class;              // +0x040
    int   m_shipclass;          // +0x044
    int   m_gradation;          // +0x048
    int   m_min;                // +0x04C
    int   m_max;                // +0x050
    char  m_text[0x40];         // +0x054
    char  m_noExitsText[0x40];  // +0x094
    char  m_filename[0x40];     // +0x0D4
    int   m_salary;             // +0x114
};

struct TARGET_ITEM
{
    char  m_name[0x40];     // +0x000
    dword m_40;             // +0x040
    char  m_filename[0x40]; // +0x044
    char  m_description[0x40]; // +0x084
};

struct TARGET_SKILL
{
    char  m_name[0x40];     // +0x000
    int   m_upgradePerPoint; // +0x040
    char  m_filename[0x40]; // +0x044
    int   m_minValue;       // +0x084
    int   m_maxValue;       // +0x088
    char  m_text[0x40];     // +0x08C
};

class TARGET_DATA
{
public:
    TARGET_DATA();
    ~TARGET_DATA();

    int  LoadShips();
    int  LoadCannons();
    int  LoadNations();
    int  LoadOfficers();
    int  LoadItems();
    int  LoadSkills();
    int  LoadIslands();
    void CheckAll();
    int  FindShipClass(const char * name);
    int  FindIsland(const char * name);
    const char * GetField(int index, const char * name)
    {
        strcpy(m_scratch, a0);
        const char * value = m_idf.FindField(index, name);
        if (!value)
            return m_scratch;
        return value;
    }

    TARGET_IDF m_idf;               // +0x00000 .. +0x222BF
    TARGET_SHIP m_ships[64];        // +0x222C0 .. +0x25ABF
    int   m_shipCount;              // +0x25AC0
    int   m_maxShipClass;           // +0x25AC4
    byte  unk_25AC8[0x5C];          // +0x25AC8 .. +0x25B23
    dword m_25B24;                  // +0x25B24
    TARGET_CANNON m_cannons[32];    // +0x25B28 .. +0x270A7
    int   m_cannonCount;            // +0x270A8
    TARGET_NATION m_nations[5];     // +0x270AC .. +0x275E7
    int   m_nationCount;            // +0x275E8
    TARGET_ISLAND m_islands[48];    // +0x275EC .. +0x2AB2B
    int   m_islandCount;            // +0x2AB2C
    dword unk_2AB30;                // +0x2AB30
    dword unk_2AB34;                // +0x2AB34
    TARGET_OFFICER m_officers[16];  // +0x2AB38 .. +0x2BCB7
    int   m_officerCount;           // +0x2BCB8
    TARGET_ITEM m_items[128];       // +0x2BCBC .. +0x31EBB
    int   m_itemCount;              // +0x31EBC
    TARGET_SKILL m_skills[32];      // +0x31EC0 .. +0x3383F
    int   m_skillCount;             // +0x33840
    char  m_scratch[0x44];          // +0x33844 .. +0x33887
};

// The 0x330-byte global UI layout block at 0x1000F540.
struct TARGET_DEFAULT
{
    char m_iniDefault[0xD0];        // +0x000 .. +0x0CF
    TARGET_FACE m_faces[16];        // +0x0D0 .. +0x2CF
    byte m_tail[0x60];              // +0x2D0 .. +0x32F
};

extern TARGET_DEFAULT Default;
extern TARGET_DATA g_targetData;

extern dword g_textureFill;         // 0x100430F8
extern float g_scaleX;              // 0x100430FC
extern dword g_textureTube;         // 0x10043100
extern float g_scaleY;              // 0x10043104
extern char  g_emptyA[4];           // 0x1004310C
extern char  g_emptyB[4];           // 0x10043110
extern char  g_emptyC[8];           // 0x10043114

// ---------------------------------------------------------------------------
// The target panel entity (0x1F9C bytes).
// ---------------------------------------------------------------------------

class TARGET : public TARGET_BASE
{
public:
    TARGET()
    {
        m_font = -1;
    }

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual ~TARGET();

    void UpdateGeometry();

    TARGET_API *m_api;              // +0x158
    TARGET_SERVICE *m_service;      // +0x15C
    char m_bufs[5][0x200];          // +0x160 .. +0xB5F
    char m_goodsNames[32][0x40];    // +0xB60 .. +0x135F
    int  m_goodsCount;              // +0x1360
    long m_cameraEntityId;          // +0x1364
    int  m_scrollMax;               // +0x1368
    float m_scroll;                 // +0x136C
    char m_fmtFortGarrison[0x100];  // +0x1370
    char m_fmtFortCannons[0x100];   // +0x1470
    char m_fmtFortDestruct[0x100];  // +0x1570
    char m_fmtFortLocation[0x100];  // +0x1670
    char m_fmtShipSkills[0x100];    // +0x1770
    char m_fmtShipDamage[0x100];    // +0x1870
    char m_fmtShipCrew[0x100];      // +0x1970
    char m_fmtShipRealShip[0x100];  // +0x1A70
    char m_fmtShipBoat[0x100];      // +0x1B70
    TARGET_PATH *m_path;            // +0x1C70
    int  m_superiorIdx;             // +0x1C74
    int  m_fineIdx;                 // +0x1C78
    int  m_goodIdx;                 // +0x1C7C
    int  m_ordinaryIdx;             // +0x1C80
    TARGET_SYSTEMDATA *m_items;     // +0x1C84
    dword m_showFlag;               // +0x1C88
    float m_scrollSpeed;            // +0x1C8C
    dword m_stateA;                 // +0x1C90
    dword m_stateB;                 // +0x1C94
    dword m_1C98;                   // +0x1C98
    byte  pad1C9C[0x10];            // +0x1C9C .. +0x1CAB
    TARGET_PANEL m_panel1;          // +0x1CAC .. +0x1DA3
    TARGET_PANEL m_panel2;          // +0x1DA4 .. +0x1E9B
    TARGET_PANEL m_panel3;          // +0x1E9C .. +0x1F93
    int  m_panelTimer;              // +0x1F94
    long m_font;                    // +0x1F98
};

extern "C" FILE * TARGET_FopenWrapper(const char * name, const char * mode);

#endif
