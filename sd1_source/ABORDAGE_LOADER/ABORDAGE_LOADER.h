#ifndef _ABORDAGE_LOADER_H_
#define _ABORDAGE_LOADER_H_

#include <windows.h>
#include <stdlib.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// ---------------------------------------------------------------------------
// Module-local floating constants, in reference .rdata order.
// ---------------------------------------------------------------------------
extern const float  g_zeroF;
extern const double g_pi;
extern const double g_inv2Pi;
extern const double g_twoPi;
extern const double g_threePiHalf;
extern const double g_piHalf;
extern const float  g_three;
extern const float  g_inv600;
extern const float  g_inv800;
extern const float  g_fadeTime;
extern const float  g_0p2;
extern const float  g_150;
extern const float  g_one;
extern const float  g_0p15;
extern const float  g_255;
extern const float  g_105;
extern const float  g_inv1500;
extern const float  g_3000;
extern const double g_zeroD;
extern const float  g_0p1;

// ---------------------------------------------------------------------------
// Strings and zero-initialised module globals shared between translation units.
// ---------------------------------------------------------------------------
extern char g_default[28];
extern char g_iniDefault[28];

// The engine game-info block returned by VAPI::v31(); Init keeps two copies.
struct ABORDAGE_GAMEINFO
{
    byte  unk_00[0x6C];   // +0x00 .. +0x6B
    dword m_6C;           // +0x6C
    byte  unk_70[0x04];   // +0x70 .. +0x73
    char  m_name[1];      // +0x74 language name
    byte  unk_75[0x2B];   // +0x75 .. +0x9F
    dword m_A0;           // +0xA0
    byte  unk_A4[0x40];   // +0xA4 .. +0xE3
};                        // 0xE4 bytes

// One 0x20-byte textured face/vertex passed to SERVICE::v12.
struct ABORDAGE_FACE
{
    float x;              // +0x00
    float y;              // +0x04
    float u;              // +0x08
    float v;              // +0x0C
    dword color;          // +0x10
    dword back;           // +0x14
    float tw;             // +0x18
    float th;             // +0x1C
};

// The render node returned by VAPI::v75(0).
struct ABORDAGE_NODE
{
    dword kind;           // +0x00
    dword unk_04;         // +0x04
    dword id;             // +0x08
    dword unk_0C;         // +0x0C
    float x;              // +0x10
    float unk_14;         // +0x14
    float y;              // +0x18
    float m_1C;           // +0x1C
    float z;              // +0x20
    float m_24;           // +0x24
    float angle;          // +0x28
    dword m_2C;           // +0x2C
    byte  unk_30[0x04];   // +0x30 .. +0x33
    int   m_34;           // +0x34
    byte  unk_38[0x04];   // +0x38 .. +0x3B
    int   m_3C;           // +0x3C
};

// The context-1 node service (VAPI::v59(v50(1))).
class ABORDAGE_NODE_SERVICE
{
public:
    virtual ~ABORDAGE_NODE_SERVICE();          // +0x00
    virtual void n01();                        // +0x04
    virtual long CreateNode(void * desc);      // +0x08
    virtual void n03();                        // +0x0C
    virtual void n04();                        // +0x10
    virtual void n05();                        // +0x14
    virtual void n06();                        // +0x18
    virtual void n07();                        // +0x1C
    virtual void ReleaseNode(long id);         // +0x20
};

// The node descriptor filled in Init and passed to CreateNode.
struct ABORDAGE_NODE_DESC
{
    dword unk_00;         // +0x00
    dword unk_04;         // +0x04
    int   width;          // +0x08
    int   height;         // +0x0C
};

// The ship / entity returned by VAPI::v40(id). Only touched fields are named.
struct ABORDAGE_ENTITY
{
    byte  unk_00[0x50];   // +0x00 .. +0x4F
    void *m_50;           // +0x50 ship data pointer
    byte  unk_54[0xC8];   // +0x54 .. +0x11B
    float m_11C;          // +0x11C
    byte  unk_120[0x20];  // +0x120 .. +0x13F
    float m_140;          // +0x140
    dword m_144;          // +0x144
    float m_148;          // +0x148
    dword m_14C;          // +0x14C
    float m_150;          // +0x150
};

// The ship data block at entity->m_50; fields used by the boarding transition.
struct ABORDAGE_SHIP_DATA
{
    byte  unk_000[0x518]; // +0x000 .. +0x517
    int   m_518;          // +0x518
    byte  unk_51C[0x10];  // +0x51C .. +0x52B
    int   m_52C;          // +0x52C
    byte  unk_530[0x324]; // +0x530 .. +0x853
    int   m_854;          // +0x854
};

// ---------------------------------------------------------------------------
// Path / INI helper (0x700 bytes).
// ---------------------------------------------------------------------------
class ABORDAGE_LOADER_PATH
{
public:
    ABORDAGE_LOADER_PATH(const char * a2, const char * a3,
                         const char * a4);
    ~ABORDAGE_LOADER_PATH();

    dword GetIniString(const char * app, const char * key, char * out);
    int   ResolveIni(char * source);

    char m_dir[0x100];      // +0x000 .. +0x0FF
    char m_key[0x400];      // +0x100 .. +0x4FF
    char m_ini[0x100];      // +0x500 .. +0x5FF
    char m_language[0x100]; // +0x600 .. +0x6FF
};

// ---------------------------------------------------------------------------
// Binary IDF reader (0x222C0 bytes).
// ---------------------------------------------------------------------------
struct ABORDAGE_IDF_FIELD
{
    dword id;             // +0x00
    char  name[0x40];     // +0x04 .. +0x43
    char  value[0x40];    // +0x44 .. +0x83
};                        // 0x84 bytes

struct ABORDAGE_IDF_CACHE_ENTRY
{
    dword fieldCount;                 // +0x00
    ABORDAGE_IDF_FIELD fields[32];    // +0x04 .. +0x1083
};                                    // 0x1084 bytes

class ABORDAGE_LOADER_IDF
{
public:
    ABORDAGE_LOADER_IDF();
    virtual ~ABORDAGE_LOADER_IDF();
    virtual BOOL Open(const char * filename);

    void Close();
    BOOL ReadHeader();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char * FindField(int index, const char * fieldName);

    dword m_04;                                  // +0x004
    int   m_count;                               // +0x008
    dword m_0C;                                  // +0x00C
    dword m_fieldCount;                          // +0x010
    ABORDAGE_IDF_FIELD m_fields[32];             // +0x014 .. +0x1093
    dword m_cacheEnabled;                        // +0x1094
    int   m_cacheCount;                          // +0x1098
    int   m_cacheNext;                           // +0x109C
    dword m_cacheIndex[32];                      // +0x10A0 .. +0x111F
    ABORDAGE_IDF_CACHE_ENTRY m_cache[32];        // +0x1120 .. +0x2219F
    HANDLE m_file;                               // +0x221A0
    long  m_current;                             // +0x221A4
    dword m_221A8;                               // +0x221A8
    char  m_filename[0x104];                     // +0x221AC .. +0x222AF
    dword *m_offsets;                            // +0x222B0
    dword *m_keys;                               // +0x222B4
    dword m_222B8;                               // +0x222B8
    int   m_fieldIndex;                          // +0x222BC
};

// ---------------------------------------------------------------------------
// World data loader (0x34C8C bytes): an IDF reader followed by the loaded
// ship/cannon/nation/officer/item/skill/island tables and UI state.
// ---------------------------------------------------------------------------
struct ABORDAGE_SHIP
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
};                             // 0xE0 bytes

struct ABORDAGE_CANNON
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
};                             // 0xAC bytes

struct ABORDAGE_NATION
{
    char  m_name[0x40];        // +0x00 .. +0x3F
    char  m_filename[0x40];    // +0x40 .. +0x7F
    char  m_text[0x40];        // +0x80 .. +0xBF
    char  m_music[0x40];       // +0xC0 .. +0xFF
    byte  unk_100[0x0C];       // +0x100 .. +0x10B
};                             // 0x10C bytes

struct ABORDAGE_OFFICER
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
};                             // 0x118 bytes

struct ABORDAGE_ITEM
{
    char  m_name[0x40];        // +0x00 .. +0x3F
    dword unk_40;              // +0x40
    char  m_filename[0x40];    // +0x44 .. +0x83
    char  m_description[0x40]; // +0x84 .. +0xC3
};                             // 0xC4 bytes

struct ABORDAGE_SKILL
{
    char  m_name[0x40];        // +0x00 .. +0x3F
    int   m_upgradePerPoint;   // +0x40
    char  m_filename[0x40];    // +0x44 .. +0x83
    int   m_minValue;          // +0x84
    int   m_maxValue;          // +0x88
    char  m_text[0x40];        // +0x8C .. +0xCB
};                             // 0xCC bytes

struct ABORDAGE_ISLAND
{
    char  m_class[0x40];       // +0x00 .. +0x3F
    char  m_name[0x40];        // +0x40 .. +0x7F
    char  m_town[0x40];        // +0x80 .. +0xBF
    char  m_tradeName[0x40];   // +0xC0 .. +0xFF
    int   m_nation;            // +0x100
    int   m_mapCell;           // +0x104
    int   m_type[3];           // +0x108 .. +0x113
    byte  unk_114[0x08];       // +0x114 .. +0x11B
};                             // 0x11C bytes

class ABORDAGE_LOADER_WORLD
{
public:
    ABORDAGE_LOADER_WORLD();
    ~ABORDAGE_LOADER_WORLD();

    int LoadShips();
    int LoadCannons();
    int LoadNations();
    int LoadOfficers();
    int LoadItems();
    int LoadSkills();
    int LoadIslands();
    void LoadAll();
    const char * GetField(int index, const char * name);

    ABORDAGE_LOADER_IDF m_idf;             // +0x000 .. +0x222BF
    ABORDAGE_SHIP ships[64];               // +0x222C0 .. +0x25ABF
    int   shipCount;                       // +0x25AC0
    int   shipMaxClass;                    // +0x25AC4
    byte  unk_25AC8[0x5C];                 // +0x25AC8 .. +0x25B23
    dword unk_25B24;                       // +0x25B24
    ABORDAGE_CANNON cannons[32];           // +0x25B28 .. +0x270A7
    int   cannonCount;                     // +0x270A8
    ABORDAGE_NATION nations[5];            // +0x270AC .. +0x275E7
    int   nationCount;                     // +0x275E8
    ABORDAGE_ISLAND islands[48];           // +0x275EC .. +0x2AB2B
    int   islandCount;                     // +0x2AB2C
    byte  unk_2AB30[0x04];                 // +0x2AB30 .. +0x2AB33
    dword unk_2AB34;                       // +0x2AB34
    ABORDAGE_OFFICER officers[16];         // +0x2AB38 .. +0x2BCB7
    int   officerCount;                    // +0x2BCB8
    ABORDAGE_ITEM items[128];              // +0x2BCBC .. +0x31EBB
    int   itemCount;                       // +0x31EBC
    ABORDAGE_SKILL skills[32];             // +0x31EC0 .. +0x3383F
    int   skillCount;                      // +0x33840
    char  defaultField[0x40];              // +0x33844 .. +0x33883
    int   screenW;                         // +0x33884
    int   screenH;                         // +0x33888
    ABORDAGE_ENTITY *entity1;              // +0x3388C
    ABORDAGE_ENTITY *entity2;              // +0x33890
    dword id1;                             // +0x33894
    dword id2;                             // +0x33898
    float e1x;                             // +0x3389C
    dword unk_338A0;                       // +0x338A0
    float e1y;                             // +0x338A4
    float e2x;                             // +0x338A8
    float unk_338AC;                       // +0x338AC
    float e2y;                             // +0x338B0
    float posX;                            // +0x338B4
    float posY;                            // +0x338B8
    float posZ;                            // +0x338BC
    float distance;                        // +0x338C0
    float stopDistance;                    // +0x338C4
    float dx;                              // +0x338C8
    float dy;                              // +0x338CC
    float travelDen;                       // +0x338D0
    VAPI *api;                             // +0x338D4
    VAPI *extra;                           // +0x338D8
    ABORDAGE_NODE_SERVICE *nodeApi;        // +0x338DC
    SERVICE *service;                      // +0x338E0
    SERVICE *service3;                     // +0x338E4
    byte  unk_338E8[0x10];                 // +0x338E8 .. +0x338F7
    dword active;                          // +0x338F8
    ABORDAGE_LOADER_PATH *path;            // +0x338FC
    ABORDAGE_NODE_DESC nodeDesc;           // +0x33900 .. +0x3390F
    dword lastTick;                        // +0x33910
    dword unk_33914;                       // +0x33914
    dword unk_33918;                       // +0x33918
    float scaleX;                          // +0x3391C
    float scaleY;                          // +0x33920
    dword unk_33924;                       // +0x33924
    byte  unk_33928[0x1030];               // +0x33928 .. +0x34957
    void *shipData1;                       // +0x34958
    void *shipData2;                       // +0x3495C
    byte  unk_34960[0x104];                // +0x34960 .. +0x34A63
    dword tickDelta;                       // +0x34A64
    dword tickNow;                         // +0x34A68
    dword shade;                           // +0x34A6C
    ABORDAGE_FACE faces[5];                // +0x34A70 .. +0x34B0F
    byte  unk_34B10[0x20];                 // +0x34B10 .. +0x34B2F
    float m_34B30;                         // +0x34B30
    float m_34B34;                         // +0x34B34
    float m_34B38;                         // +0x34B38
    float m_34B3C;                         // +0x34B3C
    dword state;                           // +0x34B40
    dword texture;                         // +0x34B44
    float timer;                           // +0x34B48
    byte  unk_34DA8[0x10];                 // +0x34B4C .. +0x34B5B
    dword unk_34DB8;                       // +0x34B5C
    float screenWf;                        // +0x34B60
    float alpha1;                          // +0x34B64
    float alpha2;                          // +0x34B68
    byte  unk_34DC8[0x10C];                // +0x34B6C .. +0x34C77
    int   width3;                          // +0x34C78
    int   height3;                         // +0x34C7C
    float angleOffset;                     // +0x34C80
    dword navigatorId;                     // +0x34C84
    dword navigatorEvent;                  // +0x34C88
};                                         // 0x34C8C bytes

// ---------------------------------------------------------------------------
// The exported entity (0x34EE8 bytes).
// ---------------------------------------------------------------------------
class ABORDAGE_LOADER : public Entity
{
public:
    virtual ~ABORDAGE_LOADER();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    dword m_04;                       // +0x004
    dword m_08;                       // +0x008
    dword m_flags;                    // +0x00C
    byte  unk_010[0x78];              // +0x010 .. +0x087
    ABORDAGE_GAMEINFO *m_gameInfo;    // +0x088
    ABORDAGE_GAMEINFO m_gameInfo1;    // +0x08C .. +0x16F
    ABORDAGE_GAMEINFO m_gameInfo2;    // +0x170 .. +0x253
    long  m_handle1;                  // +0x254
    long  m_handle2;                  // +0x258
    ABORDAGE_LOADER_WORLD m_world;    // +0x25C .. +0x34EE7
};

// ---------------------------------------------------------------------------
// Module helpers in e_util.cpp.
// ---------------------------------------------------------------------------
int  __fastcall InitNodes(ABORDAGE_NODE_SERVICE * service);
void __fastcall SetCurrentNode(long handle);
void __stdcall SetScale(float sx, float sy);
BOOL __fastcall GetCursorPoint(LPPOINT pt);
void ReleaseNodes();
long __fastcall AllocateNode(void * desc);

#endif
