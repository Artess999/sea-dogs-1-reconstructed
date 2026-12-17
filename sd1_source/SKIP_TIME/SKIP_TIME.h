#ifndef _SKIP_TIME_H_
#define _SKIP_TIME_H_

#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "service.h"

// ---------------------------------------------------------------------------
// Module floating constants in reference .rdata order.
// ---------------------------------------------------------------------------
extern const float  g_zeroF;
extern const double g_pi;
extern const double g_inv2Pi;
extern const double g_twoPi;
extern const double g_threePiHalf;
extern const double g_piHalf;
extern const float  g_three;
extern const float  g_0p2;
extern const float  g_0p85;
extern const float  g_150;
extern const float  g_0p15;
extern const float  g_255;
extern const float  g_105;
extern const float  g_one;
extern const float  g_inv1500;
extern const float  g_fadeTime;
extern const double g_seven;

// ---------------------------------------------------------------------------
// Module initialized data in reference .data order.
// ---------------------------------------------------------------------------
extern char *       g_months[12];
extern char         g_month_jan[8];
extern char         g_month_feb[9];
extern char         g_month_mar[6];
extern char         g_month_apr[6];
extern char         g_month_may[4];
extern char         g_month_jun[5];
extern char         g_month_jul[5];
extern char         g_month_aug[7];
extern char         g_month_sep[10];
extern char         g_month_oct[8];
extern char         g_month_nov[9];
extern char         g_month_dec[9];
extern char         g_dateFormat[17];

// Loader strings (ships, cannons, dead shells, nations, dead crew, officers,
// items, skills, islands) and error messages.
extern char g_resourceWorlds[26];
extern char g_classKey1[6];
extern char g_format1[3];
extern char g_class_0[6];
extern char g_d_0[3];
extern char g_name[5];
extern char g_type[5];
extern char g_d_1[3];
extern char g_capacity[9];
extern char g_d_2[3];
extern char g_maxcrew[8];
extern char g_d_3[3];
extern char g_mincrew[8];
extern char g_d_4[3];
extern char g_length[7];
extern char g_formatF1[3];
extern char g_speedrate[10];
extern char g_formatF2[3];
extern char g_turnrate[9];
extern char g_d_5[3];
extern char g_hitpoint[9];
extern char g_dD[6];
extern char g_draft[6];
extern char g_d_6[3];
extern char g_damagemin[10];
extern char g_dDD[9];
extern char g_cannonback[11];
extern char g_d_7[3];
extern char g_cannonforward[14];
extern char g_d_8[3];
extern char g_cannonstotal[13];
extern char g_d_9[3];
extern char g_buyprice[9];
extern char g_d_10[3];
extern char g_sellprice[10];
extern char g_d_11[3];
extern char g_weaponType[12];
extern char g_dDD_0[9];
extern char g_deckcannons[12];
extern char g_filename[9];

extern char g_resourceWorlds_0[28];
extern char g_name_0[5];
extern char g_filename_0[9];
extern char g_d_12[3];
extern char g_firerange[10];
extern char g_formatF3[3];
extern char g_damage[7];
extern char g_d_13[3];
extern char g_reloadtime[11];
extern char g_d_14[3];
extern char g_weight[7];
extern char g_d_15[3];
extern char g_price[6];
extern char g_dDDDD[15];
extern char g_params[7];
extern char g_filename_1[9];

extern char g_resourceWorlds_6[27];
extern char g_shelltypes[11];
extern char g_d_26[3];
extern char g_class_3[6];
extern char g_shellD[8];
extern char g_d_27[3];
extern char g_hull[5];
extern char g_d_28[3];
extern char g_rigging[8];
extern char g_d_29[3];
extern char g_crew[5];
extern char g_d_30[3];
extern char g_weight_0[7];
extern char g_d_31[3];
extern char g_buy[4];
extern char g_d_32[3];
extern char g_sell[5];
extern char g_d_33[3];
extern char g_rangeadjust[12];
extern char g_filename_6[9];

extern char g_resourceWorlds_1[28];
extern char g_name_1[5];
extern char g_filename_2[9];
extern char g_text[5];
extern char g_music[6];

extern char g_resourceWorlds_7[25];
extern char g_crewtypes[10];
extern char g_d_34[3];
extern char g_class_4[6];
extern char g_crewD[7];
extern char g_d_35[3];
extern char g_buy_0[4];

extern char g_resourceWorlds_2[28];
extern char g_name_2[5];
extern char g_d_16[3];
extern char g_class_1[6];
extern char g_d_17[3];
extern char g_shipclass[10];
extern char g_d_18[3];
extern char g_gradation[10];
extern char g_d_19[3];
extern char g_min[4];
extern char g_d_20[3];
extern char g_max[4];
extern char g_d_21[3];
extern char g_salary[7];
extern char g_text_0[5];
extern char g_noExitsText[14];
extern char g_s[3];
extern char g_filename_3[9];
extern char g_0[2];

extern char g_resourceWorlds_3[26];
extern char g_name_3[5];
extern char g_filename_4[9];
extern char g_s_0[3];
extern char g_description[12];
extern char g_s_1[3];

extern char g_resourceWorlds_4[27];
extern char g_name_4[5];
extern char g_s_2[3];
extern char g_filename_5[9];
extern char g_d_22[3];
extern char g_upgradePerPoin[18];
extern char g_d_23[3];
extern char g_minValue[10];
extern char g_d_24[3];
extern char g_maxValue[10];
extern char g_s_3[3];
extern char g_text_1[5];

extern char g_resourceWorlds_5[30];
extern char g_name_5[5];
extern char g_class_2[6];
extern char g_d_25[3];
extern char g_mapCell[9];
extern char g_dDD_1[9];
extern char g_type_0[5];
extern char g_tradeName[11];
extern char g_town[5];
extern char g_d_26b[3];
extern char g_nation[7];

extern char g_errorShips[24];
extern char g_errorCheckCann[26];
extern char g_errorCheckNati[26];
extern char g_errorCheckOffi[27];
extern char g_errorCheckItem[24];
extern char g_errorCheckSkil[25];
extern char g_errorCheckIsla[28];

extern char g_monthTable[13][32];

extern char g_toolbarWhiteZa[28];
extern char g_navigator[10];
extern char g_ll[3];
extern char g_none_0[5];
extern char g_none[5];
extern char g_s_4[2];
extern char g_ll_0[3];
extern char g_f0[2];
extern char g_ls0[3];
extern char g_f1[2];
extern char g_ls1[3];
extern char g_f2[2];
extern char g_ls2[3];
extern char g_f3[2];
extern char g_ls3[3];
extern char g_f4[2];
extern char g_ls4[3];

// ---------------------------------------------------------------------------
// Engine interface layout as reached by this module.
// ---------------------------------------------------------------------------
class SKIP_TIME_API
{
public:
    virtual ~SKIP_TIME_API();                       // +0x000 slot 0
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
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
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual dword v29(void * out);                  // +0x074 screen size
    virtual void v30();
    virtual void *v31();                            // +0x07C game info
    virtual void v32(void * info, dword flag);      // +0x080 set game info
    virtual void v33(float alpha, void * out);      // +0x084 fade
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual int v38();                              // +0x098 entity count
    virtual void *v39(dword index);                 // +0x09C entity by index
    virtual void *v40(dword id);                    // +0x0A0 entity by id
    virtual void v41();
    virtual dword v42(char * name, char * a);       // +0x0A8 id lookup
    virtual void v43();
    virtual void v44();
    virtual void v45(dword cmd, dword a, dword b, char * fmt, ...);
    virtual void *v46(dword cmd, dword a, dword b, char * fmt, ...);
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void *v50(dword kind);                  // +0x0C8 context lookup
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void *v59(void * source);               // +0x0EC context service
    virtual void *v60(void * a);                    // +0x0F0
    virtual void v61();
    virtual void v62(dword a, dword b, dword c);    // +0x0F8
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71(dword a, void * b);            // +0x11C node submit
    virtual void v72();
    virtual dword v73(dword a);                     // +0x124 state check
    virtual void v74();
    virtual void *v75(dword a);                     // +0x12C render node
    virtual void v76();
    virtual void v77(dword a, void * b);            // +0x134
};

struct SKIP_NODE_SERVICE
{
    virtual ~SKIP_NODE_SERVICE();                   // +0x00
    virtual void n01();
    virtual long CreateNode(void * desc);           // +0x08
    virtual void n03();
    virtual void n04();
    virtual void n05(dword a, long b, long c, void * d, void * e,
                     dword f);                      // +0x14
    virtual void n06();
    virtual void n07();
    virtual void ReleaseNode(long handle);          // +0x20
};

// ---------------------------------------------------------------------------
// Data blocks.
// ---------------------------------------------------------------------------
struct SKIP_GAME_INFO
{
    byte  unk_00[0x14];     // +0x00 .. +0x13
    byte  m_flags14;        // +0x14 bit 0
    byte  unk_15[0x57];     // +0x15 .. +0x6B
    dword m_6C;             // +0x6C
    byte  unk_70[0x30];     // +0x70 .. +0x9F
    dword m_A0;             // +0xA0
    byte  unk_A4[0x40];     // +0xA4 .. +0xE3
};                          // 0xE4

struct SKIP_GAME_OBJ
{
    dword unk_00;           // +0x00
    dword m_id;             // +0x04 entity id
    byte  unk_08[0x38];     // +0x08 .. +0x3F
    byte  m_flags40;        // +0x40 bit 2
};

struct SKIP_IDF_FIELD
{
    dword id;               // +0x00
    char  name[0x40];       // +0x04 .. +0x43
    char  value[0x40];      // +0x44 .. +0x83
};                          // 0x84

struct SKIP_IDF_CACHE_ENTRY
{
    dword fieldCount;               // +0x00
    SKIP_IDF_FIELD fields[32];      // +0x04 .. +0x1083
};                                  // 0x1084

class SKIP_TIME_IDF
{
public:
    SKIP_TIME_IDF();
    virtual ~SKIP_TIME_IDF();
    virtual BOOL Open(const char * filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char * FindField(int record, const char * fieldName);

    dword m_header0;                        // +0x0004
    int   m_recordCount;                    // +0x0008
    dword m_header2;                        // +0x000C
    dword m_fieldCount;                     // +0x0010
    SKIP_IDF_FIELD m_fields[32];            // +0x0014 .. +0x1093
    dword m_cacheEnabled;                   // +0x1094
    int   m_cacheCount;                     // +0x1098
    int   m_cacheNext;                      // +0x109C
    dword m_cacheIds[32];                   // +0x10A0 .. +0x111F
    SKIP_IDF_CACHE_ENTRY m_cache[32];       // +0x1120 .. +0x2219F
    HANDLE m_hFile;                         // +0x221A0
    long  m_currentRecord;                  // +0x221A4
    dword unk_221A8;                        // +0x221A8
    char  m_filename[MAX_PATH];             // +0x221AC .. +0x222AF
    dword *m_offsets;                       // +0x222B0
    dword *m_keys;                          // +0x222B4
    dword unk_222B8;                        // +0x222B8
    int   m_lastFieldIndex;                 // +0x222BC
};                                          // 0x222C0

struct SKIP_SHIP
{
    int   m_class;             // +0x00
    char  m_type[0x40];        // +0x04 .. +0x43
    int   m_capacity;          // +0x44
    int   m_maxCrew;           // +0x48
    int   m_minCrew;           // +0x4C
    int   m_length;            // +0x50
    float m_speedRate;         // +0x54
    float m_turnRate;          // +0x58
    int   m_hitPoint;          // +0x5C
    int   m_draft[2];          // +0x60 .. +0x67
    int   m_damageMin;         // +0x68
    int   m_cannonForward;     // +0x6C
    int   m_cannonBack[3];     // +0x70 .. +0x7B
    int   m_deckCannons[3];    // +0x7C .. +0x87
    int   m_cannonCount;       // +0x88
    int   m_cannonTotal;       // +0x8C
    int   m_buyPrice;          // +0x90
    int   m_sellPrice;         // +0x94
    char  m_filename[0x40];    // +0x98 .. +0xD7
    int   m_nameId;            // +0xD8
    int   m_weaponType;        // +0xDC
};                             // 0xE0

struct SKIP_CANNON
{
    char  m_name[0x40];        // +0x00 .. +0x3F
    int   m_fireRange;         // +0x40
    float m_damage;            // +0x44
    int   m_reloadTime;        // +0x48
    int   m_weight;            // +0x4C
    int   m_price;             // +0x50
    int   unk_54;              // +0x54
    int   m_params[5];         // +0x58 .. +0x6B
    char  m_filename[0x40];    // +0x6C .. +0xAB
};                             // 0xAC

struct SKIP_NATION
{
    char  m_name[0x40];        // +0x00 .. +0x3F
    char  m_filename[0x40];    // +0x40 .. +0x7F
    char  m_text[0x40];        // +0x80 .. +0xBF
    char  m_music[0x40];       // +0xC0 .. +0xFF
    byte  unk_100[0x0C];       // +0x100 .. +0x10B
};                             // 0x10C

struct SKIP_OFFICER
{
    char  m_name[0x40];        // +0x00 .. +0x3F
    int   m_class;             // +0x40
    int   m_shipClass;         // +0x44
    int   m_gradation;         // +0x48
    int   m_min;               // +0x4C
    int   m_max;               // +0x50
    char  m_text[0x40];        // +0x54 .. +0x93
    char  m_noExitsText[0x40]; // +0x94 .. +0xD3
    char  m_filename[0x40];    // +0xD4 .. +0x113
    int   m_salary;            // +0x114
};                             // 0x118

struct SKIP_ITEM
{
    char  m_name[0x40];        // +0x00 .. +0x3F
    dword unk_40;              // +0x40
    char  m_filename[0x40];    // +0x44 .. +0x83
    char  m_description[0x40]; // +0x84 .. +0xC3
};                             // 0xC4

struct SKIP_SKILL
{
    char  m_name[0x40];        // +0x00 .. +0x3F
    int   m_upgradePerPoint;   // +0x40
    char  m_filename[0x40];    // +0x44 .. +0x83
    int   m_minValue;          // +0x84
    int   m_maxValue;          // +0x88
    char  m_text[0x40];        // +0x8C .. +0xCB
};                             // 0xCC

struct SKIP_ISLAND
{
    char  m_class[0x40];       // +0x00 .. +0x3F
    char  m_name[0x40];        // +0x40 .. +0x7F
    char  m_town[0x40];        // +0x80 .. +0xBF
    char  m_tradeName[0x40];   // +0xC0 .. +0xFF
    int   m_nation;            // +0x100
    int   m_mapCell;           // +0x104
    int   m_type[3];           // +0x108 .. +0x113
    byte  unk_114[0x08];       // +0x114 .. +0x11B
};                             // 0x11C

struct SKIP_FACE
{
    float x;                   // +0x00
    float y;                   // +0x04
    float u;                   // +0x08
    float v;                   // +0x0C
    dword color;               // +0x10
    dword back;                // +0x14
    float tw;                  // +0x18
    float th;                  // +0x1C
};                             // 0x20

struct SKIP_NODE_DESC
{
    dword unk_00;              // +0x00
    dword unk_04;              // +0x04
    int   width;               // +0x08
    int   height;              // +0x0C
};                             // 0x10

struct SKIP_NODE
{
    dword kind;                // +0x00
    dword unk_04;              // +0x04
    dword unk_08;              // +0x08
    dword unk_0C;              // +0x0C
    float x;                   // +0x10
    dword unk_14[8];           // +0x14 .. +0x33
    int   m_34;                // +0x34
    dword unk_38;              // +0x38
    int   m_3C;                // +0x3C
};                             // 0x40

struct SKIP_SHIP_DATA
{
    byte  unk_000[0x130];      // +0x000 .. +0x12F
    void *m_group[7];          // +0x130 .. +0x14B
    byte  unk_14C[0x70];       // +0x14C .. +0x1BB
    dword m_1BC;               // +0x1BC
    byte  unk_1C0[4];          // +0x1C0 .. +0x1C3
    dword m_1C4;               // +0x1C4
    byte  unk_1C8[0x330];      // +0x1C8 .. +0x4F7
    char  m_className[0x24];   // +0x4F8 .. +0x51B
    int   m_51C;               // +0x51C
};

struct SKIP_ENTITY
{
    byte  unk_000[0x50];       // +0x000 .. +0x04F
    SKIP_SHIP_DATA *m_ship;    // +0x050
    byte  unk_054[0xEC];       // +0x054 .. +0x13F
    float m_x;                 // +0x140
    float unk_144;             // +0x144
    float m_z;                 // +0x148
    float unk_14C;             // +0x14C
    float m_angle;             // +0x150
    byte  unk_154[0x48];       // +0x154 .. +0x19B
    float m_19C;               // +0x19C
};

struct SKIP_SHIP_LINK
{
    dword id;                  // +0x00
    SKIP_SHIP_DATA *data;      // +0x04
};

class SKIP_TIME_WORLD
{
public:
    SKIP_TIME_WORLD();
    ~SKIP_TIME_WORLD();

    inline const char * GetField(int index, const char * name);

    int FindShipIndex(const char * name);
    int LoadShips();
    int LoadCannons();
    int LoadNations();
    int LoadOfficers();
    int LoadItems();
    int LoadSkills();
    int LoadIslands();
    void LoadAll();

    SKIP_TIME_IDF m_idf;              // +0x00000 .. +0x222BF
    SKIP_SHIP ships[64];              // +0x222C0 .. +0x25ABF
    int   shipCount;                  // +0x25AC0
    int   shipMaxClass;               // +0x25AC4
    byte  unk_25AC8[0x5C];            // +0x25AC8 .. +0x25B23
    dword unk_25B24;                  // +0x25B24
    SKIP_CANNON cannons[32];          // +0x25B28 .. +0x270A7
    int   cannonCount;                // +0x270A8
    SKIP_NATION nations[5];           // +0x270AC .. +0x275E7
    int   nationCount;                // +0x275E8
    SKIP_ISLAND islands[48];          // +0x275EC .. +0x2AB2B
    int   islandCount;                // +0x2AB2C
    byte  unk_2AB30[4];               // +0x2AB30 .. +0x2AB33
    dword unk_2AB34;                  // +0x2AB34
    SKIP_OFFICER officers[16];        // +0x2AB38 .. +0x2BCB7
    int   officerCount;               // +0x2BCB8
    SKIP_ITEM items[128];             // +0x2BCBC .. +0x31EBB
    int   itemCount;                  // +0x31EBC
    SKIP_SKILL skills[32];            // +0x31EC0 .. +0x3383F
    int   skillCount;                 // +0x33840
    char  defaultField[0x40];         // +0x33844 .. +0x33883
    SKIP_SHIP_DATA *primaryShip;      // +0x33884
    SKIP_SHIP_LINK shipLinks[256];    // +0x33888 .. +0x34087
    int   shipLinkCount;              // +0x34088
    int   screenWidth;                // +0x3408C
    int   screenHeight;               // +0x34090
    SKIP_TIME_API *api;               // +0x34094
    void *extra;                      // +0x34098
    SKIP_NODE_SERVICE *nodeApi;       // +0x3409C
    SERVICE *service2;                // +0x340A0
    SERVICE *service3;                // +0x340A4
    byte  unk_340A8[0x14];            // +0x340A8 .. +0x340BB
    SKIP_NODE_DESC nodeDesc;          // +0x340BC .. +0x340CB
    dword lastTick;                   // +0x340CC
    dword unk_3432C;                  // +0x340D0
    dword unk_34330;                  // +0x340D4
    float scaleX;                     // +0x340D8
    float scaleY;                     // +0x340DC
    dword unk_3433C;                  // +0x340E0
    byte  unk_34340[0x1130];          // +0x340E4 .. +0x35213
    dword tickDelta;                  // +0x35214 (E+0x35470)
    dword tickNow;                    // +0x35218
    int   shade;                      // +0x3521C
    SKIP_FACE faces[5];               // +0x35220 .. +0x352BF
    byte  unk_3551C[0x20];            // +0x352C0 .. +0x352DF
    float alpha;                      // +0x352E0 (E+0x3553C)
    float offset;                     // +0x352E4 (E+0x35540)
    float offsetBase;                 // +0x352E8 (E+0x35544)
    float unk_35548;                  // +0x352EC
    int   state;                      // +0x352F0 (E+0x3554C)
    dword texture;                    // +0x352F4
    float timer;                      // +0x352F8 (E+0x35554)
    byte  unk_35558[0x10];            // +0x352FC .. +0x3530B
    dword unk_35568;                  // +0x3530C
    float screenWf;                   // +0x35310
    float alpha1;                     // +0x35314
    float alpha2;                     // +0x35318
    byte  unk_35578[0x10C];           // +0x3531C .. +0x35427
    int   width3;                     // +0x35428 (E+0x35684)
    int   height3;                    // +0x3542C (E+0x35688)
    dword navigatorId;                // +0x35430 (E+0x3568C)
    dword navigatorEvent;             // +0x35434 (E+0x35690)
    dword targetId;                   // +0x35438 (E+0x35694)
    dword targetShip;                 // +0x3543C (E+0x35698)
    int   timerInt;                   // +0x35440 (E+0x3569C)
    dword selectionArg;               // +0x35444 (E+0x356A0)
    dword selection;                  // +0x35448 (E+0x356A4)
};                                    // 0x3544C

class SKIP_TIME : public Entity
{
public:
    virtual ~SKIP_TIME()
    {
        if (m_handle >= 0)
            m_world.nodeApi->ReleaseNode(m_handle);
        m_handle = -1;
        m_world.api->v33(1.0f, 0);
    }

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    int  AddShip(int id);
    int  IsOwnShip(int id);
    void SelectBehavior8();
    void SelectBehaviorDefault();
    void SelectBehavior7();

    dword m_04;                       // +0x004
    dword m_08;                       // +0x008
    dword m_0C;                       // +0x00C
    byte  unk_010[0x74];              // +0x010 .. +0x083
    long  m_handle;                   // +0x084
    byte  unk_088[8];                 // +0x088 .. +0x08F
    SKIP_GAME_INFO *m_gameInfo;       // +0x090
    SKIP_GAME_INFO m_gameInfo1;       // +0x094 .. +0x177
    SKIP_GAME_INFO m_gameInfo2;       // +0x178 .. +0x25B
    SKIP_TIME_WORLD m_world;          // +0x25C .. +0x356A7
};                                    // 0x356A8

#endif
