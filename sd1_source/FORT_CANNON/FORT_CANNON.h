#ifndef _FORT_CANNON_H_
#define _FORT_CANNON_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

class FORT_CANNON_DATA;
struct FORT_CANNON_ENTITY;
struct FORT_CANNON_NODE;
struct FORT_CANNON_GUN_INFO;
struct FORT_CANNON_GAMEINFO;
class FORT_CANNON_GUN;
class FORT_CANNON_PATH;

struct FORT_CANNON_VEC3
{
    float x;
    float y;
    float z;
};

// One 0x68-byte cannonball / shot record at +0x22C.
struct FORT_CANNON_SHOT
{
    FORT_CANNON_VEC3 pos;   // +0x00 .. +0x0B
    float m_0C;             // +0x0C
    float m_10;             // +0x10 (aim yaw)
    float m_14;             // +0x14
    float m_sin;            // +0x18 sin(m_10)
    float m_cos;            // +0x1C cos(m_10)
    int   m_timer;          // +0x20
    float m_health;         // +0x24
    float m_heights[16];    // +0x28 .. +0x67
};

// One target entry (0x10 bytes) at +0x3650.
struct FORT_CANNON_TARGET
{
    dword id;               // +0x00
    FORT_CANNON_ENTITY *entity; // +0x04
    float dist;             // +0x08
    float score;            // +0x0C
};

// Render node returned by the context-2 service (v38/v40).
struct FORT_CANNON_NODE
{
    byte  unk_00[0x08];     // +0x00 .. +0x07
    dword kind;             // +0x08
    FORT_CANNON_VEC3 pos;   // +0x0C .. +0x17
    byte  unk_18[0x0C];     // +0x18 .. +0x23
    FORT_CANNON_VEC3 color; // +0x24 .. +0x2F
    float m_30;             // +0x30
    float m_34;             // +0x34
};

// Entity returned by the engine API (v40). Only touched fields are named.
struct FORT_CANNON_ENTITY
{
    byte  unk_00[0x50];     // +0x00 .. +0x4F
    FORT_CANNON_DATA *m_50; // +0x50
    byte  unk_54[0x60];     // +0x54 .. +0xB3
    float m_x;              // +0xB4
    float m_y;              // +0xB8
    float m_z;              // +0xBC
    byte  unk_C0[0x54];     // +0xC0 .. +0x113
    float m_114;            // +0x114
    byte  unk_118[0x08];    // +0x118 .. +0x11F
    float m_120;            // +0x120
    byte  unk_124[0x10];    // +0x124 .. +0x133
    float m_134;            // +0x134
};

// Entity descriptor returned by API v39(index) in Init.
struct FORT_CANNON_GUN_INFO
{
    dword unk_00;           // +0x00
    dword id;               // +0x04
    byte  unk_08[0x38];     // +0x08 .. +0x3F
    byte  flags;            // +0x40
};

// Game info object returned by API v31(); language name at +0x74.
struct FORT_CANNON_GAMEINFO
{
    byte  unk_00[0x74];     // +0x00 .. +0x73
    char  name[1];          // +0x74 language string
    byte  unk_75[0x33];     // +0x75 .. +0xA7
    dword flags;            // +0xA8
};

// The engine API vtable, laid out as the reference's 65 slots. Only slots
// used by this module carry signatures; the rest keep the vtable spacing.
class FORT_CANNON_API
{
public:
    virtual ~FORT_CANNON_API();                 // +0x000
    virtual void a01();                         // +0x004
    virtual void a02();                         // +0x008
    virtual void a03();                         // +0x00C
    virtual void a04();                         // +0x010
    virtual void a05();                         // +0x014
    virtual void a06();                         // +0x018
    virtual void a07();                         // +0x01C
    virtual void a08();                         // +0x020
    virtual void a09();                         // +0x024
    virtual void a10();                         // +0x028
    virtual void a11();                         // +0x02C
    virtual void a12();                         // +0x030
    virtual void a13();                         // +0x034
    virtual void a14();                         // +0x038
    virtual void a15();                         // +0x03C
    virtual void a16();                         // +0x040
    virtual void a17();                         // +0x044
    virtual void a18();                         // +0x048
    virtual void a19();                         // +0x04C
    virtual void a20();                         // +0x050
    virtual void a21();                         // +0x054
    virtual void a22();                         // +0x058
    virtual void a23();                         // +0x05C
    virtual void a24();                         // +0x060
    virtual void a25();                         // +0x064
    virtual void a26();                         // +0x068
    virtual void a27();                         // +0x06C
    virtual void a28();                         // +0x070
    virtual void a29();                         // +0x074
    virtual void a30();                         // +0x078
    virtual FORT_CANNON_GAMEINFO *a31();        // +0x07C
    virtual void a32();                         // +0x080
    virtual void a33();                         // +0x084
    virtual void a34();                         // +0x088
    virtual dword a35(char * name, dword a, dword b); // +0x08C
    virtual void a36();                         // +0x090
    virtual dword a37(dword id);                // +0x094
    virtual int a38();                          // +0x098
    virtual FORT_CANNON_GUN_INFO *a39(int index); // +0x09C
    virtual FORT_CANNON_ENTITY *a40(dword id);  // +0x0A0
    virtual void a41();                         // +0x0A4
    virtual dword a42(char * name, char * a);   // +0x0A8
    virtual void a43();                         // +0x0AC
    virtual void a44();                         // +0x0B0
    virtual void a45(dword cmd, dword a, dword b, char * fmt, ...); // +0x0B4
    virtual void *a46(dword cmd, dword a, dword b, char * fmt, ...); // +0x0B8
    virtual dword a47(dword cmd, dword a, dword b, char * fmt, ...); // +0x0BC
    virtual void a48();                         // +0x0C0
    virtual void a49();                         // +0x0C4
    virtual void *a50(dword kind);              // +0x0C8
    virtual void a51();                         // +0x0CC
    virtual void a52();                         // +0x0D0
    virtual void a53();                         // +0x0D4
    virtual void a54();                         // +0x0D8
    virtual void a55();                         // +0x0DC
    virtual void a56();                         // +0x0E0
    virtual void a57();                         // +0x0E4
    virtual void a58();                         // +0x0E8
    virtual void *a59(void * source);           // +0x0EC
    virtual void a60();                         // +0x0F0
    virtual void a61();                         // +0x0F4
    virtual void a62();                         // +0x0F8
    virtual void a63();                         // +0x0FC
    virtual dword a64(dword a, void * b, dword c, dword d, dword e); // +0x100
    virtual void a65();                         // +0x104
};

// Coordinator entity vtable (only GetFloat at +0x2C is called).
class FORT_CANNON_COORDINATOR
{
public:
    virtual void c00();                 // +0x00
    virtual void c01();                 // +0x04
    virtual void c02();                 // +0x08
    virtual void c03();                 // +0x0C
    virtual void c04();                 // +0x10
    virtual void c05();                 // +0x14
    virtual void c06();                 // +0x18
    virtual void c07();                 // +0x1C
    virtual void c08();                 // +0x20
    virtual void c09();                 // +0x24
    virtual void c10();                 // +0x28
    virtual float GetFloat(int index);  // +0x2C
};

// The fort logic/state object at entity +0x50. Layout matches the shared
// 0xA60-byte fort struct; only methods/fields touched here are named.
class FORT_CANNON_DATA
{
public:
    int GetValue(int index);
    int AddValue(int amount);

    byte  unk_000[0x84];        // +0x000 .. +0x083
    dword m_84;                 // +0x084
    dword m_88;                 // +0x088
    byte  unk_08C[0x04];        // +0x08C .. +0x08F
    int  *m_90;                 // +0x090
    byte  unk_094[0x18];        // +0x094 .. +0x0AB
    byte  m_AC;                 // +0x0AC
    byte  unk_0AD[0x7B];        // +0x0AD .. +0x127
    FORT_CANNON_DATA *m_128;    // +0x128
    byte  unk_12C[0x20];        // +0x12C .. +0x14B
    char  m_14C[0x20];          // +0x14C .. +0x16B
    byte  unk_16C[0x0C];        // +0x16C .. +0x177
    byte  unk_178[0x20];        // +0x178 .. +0x197
    char  m_198[0x2C];          // +0x198 .. +0x1C3
    dword m_1C4;                // +0x1C4
    int   m_1C8;                // +0x1C8
    int   m_1CC;                // +0x1CC
    int   m_1D0;                // +0x1D0
    byte  unk_1D4[0x20C];       // +0x1D4 .. +0x3DF
    int   m_3E0;                // +0x3E0
    byte  unk_3E4[0x84];        // +0x3E4 .. +0x467
    dword m_468[18];            // +0x468 .. +0x4AF
    byte  unk_4B0[0x48];        // +0x4B0 .. +0x4F7
    char  m_4F8[0x20];          // +0x4F8 .. +0x517
    dword m_518;                // +0x518
    dword m_51C;                // +0x51C
    float m_520;                // +0x520
    byte  unk_524[0x29C];       // +0x524 .. +0x7BF
    int   m_7C0;                // +0x7C0
    int   m_7C4;                // +0x7C4
    byte  unk_7C8[0x34];        // +0x7C8 .. +0x7FB
    dword targets[16];          // +0x7FC .. +0x83B
    dword m_83C[9];             // +0x83C .. +0x85F
    int   m_860;                // +0x860
    dword m_864;                // +0x864
    byte  unk_868[0x1D8];       // +0x868 .. +0xA3F
    FORT_CANNON_DATA *m_A40[6]; // +0xA40 .. +0xA57
    byte  unk_A58[0x08];        // +0xA58 .. +0xA5F
};

// The 0x2C-byte embedded gun slot at +0x174 (four of them).
class FORT_CANNON_GUN
{
public:
    FORT_CANNON_GUN();
    virtual ~FORT_CANNON_GUN();

    void Launch(float x, float y, float z, float vx, float vy, float vz);
    void Update(dword delta);

    dword unk_04;               // +0x04
    dword unk_08;               // +0x08
    dword unk_0C;               // +0x0C
    FORT_CANNON_VEC3 m_velocity; // +0x10 .. +0x1B
    long  m_handle;             // +0x1C
    int   m_timer;              // +0x20
    FORT_CANNON_NODE *m_node;   // +0x24
    SERVICE *m_service;         // +0x28
};

// The localized INI path helper (0x700 bytes), copies the ISLAND_PATH shape.
class FORT_CANNON_PATH
{
public:
    FORT_CANNON_PATH(const char * a2, const char * a3, const char * a4);
    ~FORT_CANNON_PATH();

    int   ResolveIni(char * source);
    char * GetKey(const char * key);

    char m_dir[0x100];          // +0x000 .. +0x0FF
    char m_key[0x400];          // +0x100 .. +0x4FF
    char m_ini[0x100];          // +0x500 .. +0x5FF
    char m_language[0x100];     // +0x600 .. +0x6FF
};

// Message layouts used by ProcessMessage.
// Payload views relative to MESSAGE::reserved (+0x10).
struct FORT_CANNON_PAYLOAD_0E
{
    dword reserved;             // +0x00 (= message +0x10)
    dword argument;             // +0x04 (= message +0x14)
    FORT_CANNON_VEC3 pos;       // +0x08 .. +0x13 (= message +0x18)
    dword m_14;                 // +0x14 (= message +0x24)
    FORT_CANNON_VEC3 angles;    // +0x18 .. +0x23 (= message +0x28)
};

struct FORT_CANNON_PAYLOAD_200
{
    float damage;               // +0x00 (= message +0x10)
    dword m_04;                 // +0x04 (= message +0x14)
    FORT_CANNON_VEC3 pos;       // +0x08 .. +0x13 (= message +0x18)
    dword m_14;                 // +0x14 (= message +0x24)
    dword m_18;                 // +0x18 (= message +0x28)
};

struct FORT_CANNON_PAYLOAD_CA00
{
    FORT_CANNON_SHOT **out;     // +0x00 (= message +0x10)
};

union FORT_CANNON_PAYLOAD
{
    FORT_CANNON_PAYLOAD_0E m0E;
    FORT_CANNON_PAYLOAD_200 m200;
    FORT_CANNON_PAYLOAD_CA00 mCA00;
};

// Standard 11-slot entity base (0x158 bytes), same shape as FORT_BASE.
class FORT_CANNON_BASE : public Entity
{
public:
    FORT_CANNON_BASE();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5);

    dword m_id;                 // +0x004
    dword m_08;                 // +0x008
    dword m_flags;              // +0x00C
    long  m_handle;             // +0x010
    dword m_14;                 // +0x014
    dword m_18;                 // +0x018
    char  pad0[0x0C];           // +0x01C .. +0x027
    dword m_28;                 // +0x028
    char  pad1[0x08];           // +0x02C .. +0x033
    dword m_34;                 // +0x034
    char  pad2[0x08];           // +0x038 .. +0x03F
    dword m_40;                 // +0x040
    char  pad3[0x0C];           // +0x044 .. +0x04F
    FORT_CANNON_DATA *m_50;     // +0x050
    char  pad4[0x30];           // +0x054 .. +0x083
    float m_matrix[16];         // +0x084 .. +0x0C3
    char  pad5[0x40];           // +0x0C4 .. +0x103
    float m_104[3];             // +0x104 .. +0x10F
    char  pad6[0x30];           // +0x110 .. +0x13F
    float m_value[6];           // +0x140 .. +0x157
};

class FORT_CANNON : public FORT_CANNON_BASE
{
public:
    FORT_CANNON();
    virtual ~FORT_CANNON();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword ProcessMessage(MESSAGE * message);

    dword SpawnShot(FORT_CANNON_VEC3 pos, FORT_CANNON_VEC3 angles,
                    dword extra);
    void FireShot(int index, float * target);
    int  SelectTarget(int index, float * out);
    void ApplyDamage(float damage, FORT_CANNON_VEC3 pos,
                     dword a6, dword a7);
    void DistributeShots();
    dword AddTarget(dword id);

    float m_158;                // +0x158 gravity / 2
    byte  m_15C;                // +0x15C one-shot event flag
    FORT_CANNON_API *m_api;     // +0x160
    SERVICE *m_service2;        // +0x164
    SERVICE *m_service3;        // +0x168
    long  m_16C;                // +0x16C explosion_x id
    FORT_CANNON_DATA *m_170;    // +0x170
    FORT_CANNON_GUN m_guns[4];  // +0x174 .. +0x223
    FORT_CANNON_PATH *m_path;   // +0x224
    int   m_228;                // +0x228 started flag
    FORT_CANNON_SHOT m_shots[128]; // +0x22C .. +0x362B
    int   m_shotCount;          // +0x362C
    char  m_name[0x20];         // +0x3630 .. +0x364F
    FORT_CANNON_TARGET m_targets[256]; // +0x3650 .. +0x464F
    int   m_targetCount;        // +0x4650
    FORT_CANNON_TARGET *m_candidates[256]; // +0x4654 .. +0x4A53
    int   m_4A54;               // +0x4A54
    int   m_4A58;               // +0x4A58
    byte  m_4A5C;               // +0x4A5C destroyed flag
    float m_4A60;               // +0x4A60
};

#endif
