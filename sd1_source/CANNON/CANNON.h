#ifndef _CANNON_H_
#define _CANNON_H_

#include <windows.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "log.h"

class CANNON_SHIP;
class CANNON_ENTITY;
class CANNON_KEYTABLE;
class CANNON_LIGHT;
class CANNON_API;
class CANNON;
class CANNON_IDF;
class CANNON_WORLD;

struct CANNON_VEC3
{
    float x;
    float y;
    float z;
};

// One IDF field record (0x84 bytes).
struct CANNON_FIELD
{
    dword unk_00;           // +0x00
    char  name[0x40];       // +0x04
    char  value[0x40];      // +0x44
};

struct CANNON_CACHE_ENTRY
{
    dword fieldCount;             // +0x000
    CANNON_FIELD fields[32];      // +0x004
};

// One ship record of ships.idf (0xE0 bytes).
struct CANNON_SHIP_RECORD
{
    int   shipClass;              // +0x000
    char  type[0x40];             // +0x004
    int   capacity;               // +0x044
    int   maxCrew;                // +0x048
    int   minCrew;                // +0x04C
    int   length;                 // +0x050
    float speedRate;              // +0x054
    float turnRate;               // +0x058
    int   hitPoint;               // +0x05C
    int   draft[2];               // +0x060
    int   damageMin;              // +0x068
    int   cannonForward;          // +0x06C
    int   cannonBack[3];          // +0x070
    int   deckCannons[3];         // +0x07C
    int   deckCannonCount;        // +0x088
    int   cannonsTotal;           // +0x08C
    int   buyPrice;               // +0x090
    int   sellPrice;              // +0x094
    char  filename[0x40];         // +0x098
    int   name;                   // +0x0D8
    int   weaponType;             // +0x0DC
};

// One cannon record of cannons.idf (0xAC bytes).
struct CANNON_WEAPON_RECORD
{
    char  name[0x40];             // +0x00
    int   fireRange;              // +0x40
    float damage;                 // +0x44
    int   reloadTime;             // +0x48
    int   weight;                 // +0x4C
    int   price;                  // +0x50
    int   pad_54;                 // +0x54
    int   params[5];              // +0x58
    char  filename[0x40];         // +0x6C
};

// One nation record of nations.idf (0x10C bytes).
struct CANNON_NATION_RECORD
{
    char  name[0x40];             // +0x00
    char  filename[0x40];         // +0x40
    char  text[0x40];             // +0x80
    char  music[0x40];            // +0xC0
    byte  pad_100[0x0C];          // +0x100
};

// One island record of islands_x.idf (0x11C bytes).
struct CANNON_ISLAND_RECORD
{
    char  className[0x40];        // +0x000
    char  name[0x40];             // +0x040
    char  town[0x40];             // +0x080
    char  tradeName[0x40];        // +0x0C0
    int   nation;                 // +0x100
    int   mapCell;                // +0x104
    int   type[3];                // +0x108
    int   pad_114[2];             // +0x114
};

// One officer record of officer.idf (0x118 bytes).
struct CANNON_OFFICER_RECORD
{
    char  name[0x40];             // +0x00
    int   officerClass;           // +0x40
    int   shipClass;              // +0x44
    int   gradation;              // +0x48
    int   minValue;               // +0x4C
    int   maxValue;               // +0x50
    char  text[0x40];             // +0x54
    char  noExitsText[0x40];      // +0x94
    char  filename[0x40];         // +0xD4
    int   salary;                 // +0x114
};

// One item record of items.idf (0xC4 bytes).
struct CANNON_ITEM_RECORD
{
    char  name[0x44];             // +0x00
    char  filename[0x40];         // +0x44
    char  description[0x40];      // +0x84
};

// One skill record of skills.idf (0xCC bytes).
struct CANNON_SKILL_RECORD
{
    char  name[0x40];             // +0x00
    int   upgradePerPoint;        // +0x40
    char  filename[0x40];         // +0x44
    int   minValue;               // +0x84
    int   maxValue;               // +0x88
    char  text[0x40];             // +0x8C
};

// The large embedded IDF / world data object at CANNON + 0x158.
class CANNON_IDF
{
public:
    CANNON_IDF();
    virtual ~CANNON_IDF();
    virtual int Open(const char * filename);

    void  Close();
    int   LoadIndex();
    int   LoadRecord(int index);
    int   FindRecord(const char * field, const char * value);
    const char * GetField(int index, const char * field);

    dword m_header0;              // +0x004
    int   m_recordCount;          // +0x008
    dword m_header2;              // +0x00C
    dword m_fieldCount;           // +0x010
    CANNON_FIELD m_fields[32];    // +0x014 .. +0x1093
    dword m_cacheEnabled;         // +0x1094
    int   m_cacheCount;           // +0x1098
    int   m_cacheNext;            // +0x109C
    dword m_cacheIds[32];         // +0x10A0 .. +0x111F
    CANNON_CACHE_ENTRY m_cache[32]; // +0x1120 .. +0x2219F
    HANDLE m_hFile;               // +0x221A0
    dword m_currentRecord;        // +0x221A4
    dword m_221A8;                // +0x221A8
    char  m_filename[MAX_PATH];   // +0x221AC .. +0x222AF
    dword *m_offsets;             // +0x222B0
    dword *m_keys;                // +0x222B4
    dword m_222B8;                // +0x222B8
    int   m_lastFieldIndex;       // +0x222BC
};

// Extended world data embedded in CANNON (starts at +0x158).
class CANNON_WORLD
{
public:
    CANNON_WORLD();
    ~CANNON_WORLD();

    inline const char * GetField(int index, const char * name);

    int LoadShips();
    int LoadCannons();
    int LoadNations();
    int LoadOfficers();
    int LoadItems();
    int LoadSkills();
    int LoadIslands();
    int FindSkill(const char * name);
    void LoadAll();

    CANNON_IDF m_idf;                    // +0x000 .. +0x222BF
    CANNON_SHIP_RECORD m_ships[64];      // +0x222C0 .. +0x25ABF
    int   m_shipCount;                   // +0x25AC0
    int   m_maxShipClass;                // +0x25AC4
    byte  pad_25AC8[0x5C];               // +0x25AC8 .. +0x25B23
    int   m_25B24;                       // +0x25B24
    CANNON_WEAPON_RECORD m_cannons[32];  // +0x25B28 .. +0x270A7
    int   m_cannonCount;                 // +0x270A8
    CANNON_NATION_RECORD m_nations[5];   // +0x270AC .. +0x275E7
    int   m_nationCount;                 // +0x275E8
    CANNON_ISLAND_RECORD m_islands[48];  // +0x275EC .. +0x2AB2B
    int   m_islandCount;                 // +0x2AB2C
    int   m_2AB30;                       // +0x2AB30
    int   m_2AB34;                       // +0x2AB34
    CANNON_OFFICER_RECORD m_officers[16];// +0x2AB38 .. +0x2BCB7
    int   m_officerCount;                // +0x2BCB8
    CANNON_ITEM_RECORD m_items[128];     // +0x2BCBC .. +0x31EBB
    int   m_itemCount;                   // +0x31EBC
    CANNON_SKILL_RECORD m_skills[32];    // +0x31EC0 .. +0x3383F
    int   m_skillCount;                  // +0x33840
    char  m_default[0x40];               // +0x33844 .. +0x33883
};

// The key table returned by event 0xBD4.
class CANNON_KEYTABLE
{
public:
    dword Find(dword a, dword b);

    byte  pad_000[0x104];           // +0x000 .. +0x103
    struct KEY_ENTRY
    {
        dword unk_00;               // +0x00
        dword unk_04;               // +0x04
        dword unk_08;               // +0x08
        dword key;                  // +0x0C
        dword desc;                 // +0x10
    } m_entries[96];                // +0x104 .. +0x883
};

// Render node returned by the context-2 service.
struct CANNON_NODE
{
    byte  unk_00[0x08];             // +0x00 .. +0x07
    dword kind;                     // +0x08
    CANNON_VEC3 pos;                // +0x0C .. +0x17
    byte  unk_18[0x0C];             // +0x18 .. +0x23
    CANNON_VEC3 color;              // +0x24 .. +0x2F
    float m_30;                     // +0x30
    float m_34;                     // +0x34
};

// One light node attached to a cannonball (0x30 bytes).
class CANNON_LIGHT
{
public:
    CANNON_LIGHT();
    virtual ~CANNON_LIGHT();

    void Launch(float x, float y, float z,
                float vx, float vy, float vz);
    CANNON_NODE * Update(dword delta);

    float m_04;                     // +0x04
    float m_08;                     // +0x08
    float m_0C;                     // +0x0C
    CANNON_VEC3 m_velocity;         // +0x10 .. +0x1B
    long  m_handle;                 // +0x1C
    int   m_timer;                  // +0x20
    CANNON_NODE *m_node;            // +0x24
    SERVICE *m_service;             // +0x28
    float m_angle;                  // +0x2C
};

// The log object returned by VAPI slot 12.
class CANNON_LOG
{
public:
    virtual void v00();
    virtual void v01(void * text);
};

extern CANNON_LOG *g_log;
extern CANNON_KEYTABLE *g_keyTable;

// The engine API as CANNON reaches it (offsets are the reference slots).
class CANNON_API
{
public:
    virtual ~CANNON_API();
    virtual void a01();
    virtual void a02();
    virtual void a03();
    virtual void a04();
    virtual dword a05(char * name, dword a);
    virtual void a06();
    virtual void a07();
    virtual void a08();
    virtual void a09();
    virtual void a10();
    virtual void a11();
    virtual CANNON_LOG *a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual dword a34();
    virtual dword a35(char * name, dword a, dword b);
    virtual void a36();
    virtual dword a37(dword a);
    virtual int a38();
    virtual void *a39(int index);
    virtual CANNON_ENTITY *a40(dword id);
    virtual void a41();
    virtual dword a42(char * name, dword a);
    virtual void a43();
    virtual void a44();
    virtual dword a45(dword cmd, dword a, dword b, char * fmt, ...);
    virtual dword a46(dword cmd, dword a, dword b, char * fmt, ...);
    virtual dword a47(dword cmd, dword a, dword b, char * fmt, ...);
    virtual void a48();
    virtual void a49();
    virtual void *a50(dword kind);
    virtual void a51();
    virtual void a52();
    virtual void a53();
    virtual void a54();
    virtual void a55();
    virtual void a56();
    virtual void a57();
    virtual void a58();
    virtual void *a59(void * source);
    virtual VAPI_DISPATCH_OBJECT *a60(dword a);
    virtual void a61();
    virtual dword a62(dword a, dword b, dword c);
    virtual void a63();
    virtual dword a64(dword a, dword b, dword c, dword d, dword e);
    virtual void a65();
};

// Interface for the kind-3 service (slot offsets 4/0C/30/34 used here).
class CANNON_SERVICE3
{
public:
    virtual ~CANNON_SERVICE3();
    virtual dword v01(char * name, void * data, dword a);
    virtual void v02();
    virtual void v03(dword id, dword b);
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual dword v12(dword id);
    virtual dword v13(char * name);
};

// Officer stats pointer subtype of the ship data object.
struct CANNON_OFFICER_OBJ
{
    byte  pad_000[0x83C];           // +0x000 .. +0x83B
    int   m_stats[9];               // +0x83C .. +0x85F
};

// The ship data object reached through CANNON entity +0x50 / api->a40(id)->+0x50.
class CANNON_SHIP
{
public:
    int   FindItemIndex(const char * name);
    dword GetItemCount(const char * name);
    int   ConsumeItem(const char * name, int count);
    int   AddItem(int index, int amount);
    int   GetSkill(int index);

    byte  pad_000[0x90];            // +0x000 .. +0x08F
    int  *m_90;                     // +0x090
    byte  pad_094[0x18];            // +0x094 .. +0x0AB
    byte  m_AC;                     // +0x0AC
    byte  pad_0AD[0x7F];            // +0x0AD .. +0x12B
    CANNON_SHIP *m_friends[8];      // +0x12C .. +0x14B
    byte  pad_14C[0x70];            // +0x14C .. +0x1BB
    int   m_1BC;                    // +0x1BC
    int   m_1C0;                    // +0x1C0
    int   m_1C4;                    // +0x1C4
    int   m_1C8;                    // +0x1C8
    byte  pad_1CC[0x08];            // +0x1CC .. +0x1D3
    int   m_1D4[128];               // +0x1D4 .. +0x3D3
    byte  pad_3D4[0x154];           // +0x3D4 .. +0x527
    int   m_528;                    // +0x528
    int   m_52C;                    // +0x52C
    dword m_530;                    // +0x530
    char  m_name[0x20];             // +0x534 .. +0x553
    int   m_554;                    // +0x554
    byte  pad_558[0x08];            // +0x558 .. +0x55F
    int   m_itemCounts[128];        // +0x560 .. +0x75F
    byte  pad_760[0x60];            // +0x760 .. +0x7BF
    int   m_7C0;                    // +0x7C0
    struct BORT_STATE
    {
        int   count;                // +0x00
        float progress;             // +0x04
    } m_borts[5];                   // +0x7C4 .. +0x7EB
    byte  pad_7EC[0x50];            // +0x7EC .. +0x83B
    int   m_skills[9];              // +0x83C .. +0x85F
    int   m_penalty;                // +0x860
    byte  pad_864[0x1DC];           // +0x864 .. +0xA3F
    CANNON_OFFICER_OBJ *m_officers[6]; // +0xA40 .. +0xA57
    char *m_itemNames;              // +0xA58
};

// Engine object returned by CANNON_API::a40.
class CANNON_ENTITY
{
public:
    virtual ~CANNON_ENTITY();
    virtual dword Init(void * api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword LoadState(dword state);
    virtual dword CreateState(dword state, dword mode);

    byte  pad_004[0x3C];            // +0x004 .. +0x03F
    byte  m_40;                     // +0x040 flags
    byte  pad_041[0x0F];            // +0x041 .. +0x04F
    CANNON_SHIP *m_50;              // +0x050
    byte  pad_054[0xB0];            // +0x054 .. +0x103
    float m_104;                    // +0x104
    float m_108;                    // +0x108
    float m_10C;                    // +0x10C
    byte  pad_110[0x10];            // +0x110 .. +0x11F
    float m_120;                    // +0x120
    byte  pad_124[0x1C];            // +0x124 .. +0x13F
    float m_140;                    // +0x140
    float m_144;                    // +0x144
    float m_148;                    // +0x148
    float m_14C;                    // +0x14C
    float m_150;                    // +0x150
    float m_154;                    // +0x154
};

// One target record (0x108 bytes) in the target table.
struct CANNON_TARGET_RECORD
{
    dword id;                       // +0x000
    CANNON_SHIP *ship;              // +0x004
    byte  pad_008[0x100];           // +0x008 .. +0x107
};

// One fort shot record (0x68 bytes).
struct CANNON_FORT_SHOT
{
    float x;                        // +0x00
    float y;                        // +0x04
    float z;                        // +0x08
    byte  pad_0C[0x18];             // +0x0C .. +0x23
    float health;                   // +0x24
    byte  pad_28[0x40];             // +0x28 .. +0x67
};

// One gun record (0x2C bytes) at CANNON + 0x33E74.
struct CANNON_GUN
{
    CANNON_VEC3 v1;                 // +0x00 .. +0x0B
    CANNON_VEC3 v2;                 // +0x0C .. +0x17
    int   m_18;                     // +0x18
    int   m_active;                 // +0x1C
    int   m_bort;                   // +0x20
    int   m_timer;                  // +0x24
    int   m_firing;                 // +0x28
};

// One bort slot (0x38 bytes) at CANNON + 0x33D50.
struct CANNON_BORT
{
    CANNON_VEC3 aim;                // +0x00 .. +0x0B
    float m_0C;                     // +0x0C
    float m_10;                     // +0x10
    float m_14;                     // +0x14
    int   m_18;                     // +0x18
    int   m_1C;                     // +0x1C
    int   m_20;                     // +0x20
    float m_24;                     // +0x24
    int   m_28;                     // +0x28
    float m_2C;                     // +0x2C
    float m_30;                     // +0x30
    float m_34;                     // +0x34
};

// Engine descriptor returned by CANNON_API::a39.
struct CANNON_ENTITY_DESC
{
    byte  pad_000[0x04];            // +0x00
    dword id;                       // +0x04
    byte  pad_008[0x38];            // +0x08 .. +0x3F
    byte  flags;                    // +0x40
};

// Message payloads (message + 0x10 onward).
struct CANNON_MESSAGE_7EC
{
    dword m_10;                     // +0x10
    char  text[1];                  // +0x14
};

struct CANNON_MESSAGE_0E
{
    MESSAGE_HEAD head;              // +0x00 .. +0x0F
    dword pad_10;                   // +0x10
    dword pad_14;                   // +0x14
    CANNON_VEC3 v1;                 // +0x18 .. +0x23
    dword direction;                // +0x24
    CANNON_VEC3 v2;                 // +0x28 .. +0x33
    int   wtype;                    // +0x34
    float dispers;                  // +0x38
    float rtime;                    // +0x3C
};

// Typed cursor over the message payload.
union CANNON_MESSAGE_CURSOR
{
    MESSAGE *message;
    dword *words;
    float *floats;
    char *chars;
    CANNON_VEC3 *vecs;
};

// Plane engagement record returned by event 2300.
struct CANNON_HIT_RECORD
{
    dword m_id;                     // +0x00
    void *m_ship;                   // +0x04
    dword m_08;                     // +0x08
    dword m_flags;                  // +0x0C
};

// Payload views relative to MESSAGE::reserved (+0x10).
struct CANNON_PAYLOAD_7EC
{
    dword word0;                    // +0x00 (= message +0x10)
    char  text[1];                  // +0x04 (= message +0x14)
};

struct CANNON_PAYLOAD_0E
{
    dword word0;                    // +0x00 (= message +0x10)
    dword word1;                    // +0x04 (= message +0x14)
    CANNON_VEC3 v1;                 // +0x08 (= message +0x18)
    dword direction;                // +0x14 (= message +0x24)
    CANNON_VEC3 v2;                 // +0x18 (= message +0x28)
    int   wtype;                    // +0x24 (= message +0x34)
    float dispers;                  // +0x28 (= message +0x38)
    float rtime;                    // +0x2C (= message +0x3C)
};

struct CANNON_PAYLOAD_15
{
    dword word0;                    // +0x00 (= message +0x10)
    dword word1;                    // +0x04 (= message +0x14)
    dword word2;                    // +0x08 (= message +0x18)
};

struct CANNON_PAYLOAD_203
{
    dword word0;                    // +0x00 (= message +0x10)
};

struct CANNON_MESSAGE_15
{
    MESSAGE_HEAD head;              // +0x00 .. +0x0F
    dword m_10;                     // +0x10
    dword m_14;                     // +0x14
    dword m_18;                     // +0x18
};

struct CANNON_MESSAGE_203
{
    MESSAGE_HEAD head;              // +0x00 .. +0x0F
    dword m_10;                     // +0x10
};

struct CANNON_WEAPON_TYPE
{
    float reloadTime;               // +0x00
    float fireRange;                // +0x04
    float damage;                   // +0x08
};

class CANNON_BASE : public Entity
{
public:
    CANNON_BASE();
    virtual ~CANNON_BASE() {}

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5);

    dword m_id;                     // +0x004
    dword m_08;                     // +0x008
    dword m_flags;                  // +0x00C
    long  m_handle;                 // +0x010
    byte  pad_014[0x04];            // +0x014 .. +0x017
    dword m_18;                     // +0x018
    byte  pad_01C[0x18];            // +0x01C .. +0x033
    dword m_34;                     // +0x034
    byte  pad_038[0x18];            // +0x038 .. +0x04F
    CANNON_SHIP *m_50;              // +0x050
    byte  pad_054[0x30];            // +0x054 .. +0x083
    float m_matrix[16];             // +0x084 .. +0x0C3
    byte  pad_0C4[0x40];            // +0x0C4 .. +0x103
    float m_104[3];                 // +0x104 .. +0x10F
    byte  pad_110[0x30];            // +0x110 .. +0x13F
    float m_value[6];               // +0x140 .. +0x157
};

class CANNON : public CANNON_BASE
{
public:
    virtual ~CANNON() { UnloadCannons(); }

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f5(dword iMsg, dword wParam, dword lParam);
    virtual dword ProcessMessage(MESSAGE * message);

    float CalculateAngleForCannon(int bort, float angle);
    float CalculateAngle(int bort, float angle);
    BOOL   CheckAngleX(long bort, float angle);
    int    GetFirstCannonIdxFromBort(long bort);
    void   FireSingleCannon(long idx);
    int    AcceptStateChanges();
    void   LoadWeaponTypes();
    dword  AddCannon(CANNON_VEC3 v1, CANNON_VEC3 v2, long direction,
                     long wtype, float dispers, float rtime);
    int    Add_Object(long id);
    int    Del_Object(long id);
    void   UnloadCannons();
    int    LoadCannon(long idx);
    int    isFriend(long id);
    int    isEnemy(long id);
    static int __stdcall GetBortFromAngle(float angle);
    static int __stdcall GetBortFromAngleForShip(float angle);
    double GetMaximumDistance();
    double GetMaximumDistance(long bort);
    BOOL   isCanFire(long bort, CANNON_VEC3 *v_src, CANNON_VEC3 *v_dst);
    void   CalculateAllSkills();
    void   Fire();
    void   AddLight(float x, float y, float z,
                    float vx, float vy, float vz, float angle);

    CANNON_WORLD m_world;           // +0x158 .. +0x339DB
    CANNON_LIGHT m_lights[4];       // +0x339DC .. +0x33A9B
    CANNON_API *m_api;              // +0x33A9C
    VAPI_DISPATCH_OBJECT *m_dispatch; // +0x33AA0
    VAPI_DISPATCH_OBJECT *m_dispatch2; // +0x33AA4
    CANNON_SERVICE3 *m_service3;    // +0x33AA8
    SERVICE *m_service2;            // +0x33AAC
    byte  pad_33AB0[0x08];          // +0x33AB0 .. +0x33AB7
    CANNON_SHIP *m_ship;            // +0x33AB8
    CANNON_SHIP *m_flagship;        // +0x33ABC
    char  m_message[0x100];         // +0x33AC0 .. +0x33BBF
    int   m_messageTimer;           // +0x33BC0
    int   m_33BC4;                  // +0x33BC4
    int   m_33BC8;                  // +0x33BC8
    int   m_fortId;                 // +0x33BCC
    CANNON_WEAPON_TYPE m_weaponTypes[32]; // +0x33BD0 .. +0x33D4F
    CANNON_BORT m_borts[5];         // +0x33D50 .. +0x33E67
    int   m_33E68;                  // +0x33E68
    int   m_33E6C;                  // +0x33E6C
    int   m_33E70;                  // +0x33E70
    CANNON_GUN m_guns[128];         // +0x33E74 .. +0x35473
    CANNON_FORT_SHOT *m_fortShots;  // +0x35474
    int   m_fortShotCount;          // +0x35478
    int   m_cannonCount;            // +0x3547C
    char  m_lastShipName[0x20];     // +0x35480 .. +0x3549F
    int   m_354A0;                  // +0x354A0
    float m_354A4;                  // +0x354A4
    float m_354A8;                  // +0x354A8
    int   m_354AC;                  // +0x354AC
    byte  pad_354B0[0x38];          // +0x354B0 .. +0x354E7
    float m_fireRangeMod;           // +0x354E8
    byte  pad_354EC[0x0C];          // +0x354EC .. +0x354F7
    int   m_354F8;                  // +0x354F8
    int   m_planeId;                // +0x354FC
    int   m_cameraId;               // +0x35500
    int   m_targetId;               // +0x35504
    int   m_navigatorId;            // +0x35508
    int   m_fortCannonId;           // +0x3550C
    byte  pad_35510[0x08];          // +0x35510 .. +0x35517
    int   m_35518;                  // +0x35518
    int   m_gunReadyTimer;          // +0x3551C
    int  *m_teamFlags;              // +0x35520
    int   m_35524;                  // +0x35524
    int   m_35528;                  // +0x35528
    float m_3552C;                  // +0x3552C
    float m_35530;                  // +0x35530
    int   m_35534;                  // +0x35534
    int   m_35538;                  // +0x35538
    int   m_3553C;                  // +0x3553C
    int   m_35540;                  // +0x35540
    int   m_35544;                  // +0x35544
    int   m_35548;                  // +0x35548
    CANNON_TARGET_RECORD m_targets[256]; // +0x3554C .. +0x45D4B
    int   m_targetCount;            // +0x45D4C
    byte  pad_45D50[0x14];          // +0x45D50 .. +0x45D63
};

#endif
