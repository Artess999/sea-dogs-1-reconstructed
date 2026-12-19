#ifndef _BOARDING_H_
#define _BOARDING_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

// ---------------------------------------------------------------------------
// Small engine-side structures used by this module.
// ---------------------------------------------------------------------------

struct CVECTOR
{
    float x;
    float y;
    float z;
};

// A text/logging interface returned by API slot 0x30.
class BRD_LOG
{
public:
    virtual void v00();          // +0x00
    virtual void v01(void * arg); // +0x04
};

// The font/UI control object returned by API slot 0x34. Only the height
// at +0x1314 is read.
struct BRD_FONT_OBJECT
{
    byte  unk_0000[0x1314];      // +0x0000 .. +0x1313
    int   fontHeight;            // +0x1314
};

struct BRD_POINT
{
    int x;                       // +0x00
    int y;                       // +0x04
};

// Descriptor passed to API slot 0x110 in CBoarding::InitPlayers.
struct BRD_VIEW_DESC
{
    dword m_00;                  // +0x00 = 5
    dword m_04;                  // +0x04
    dword m_08;                  // +0x08 entity id
    dword m_0C[9];               // +0x0C .. +0x2F
    dword m_30;                  // +0x30 = 0
    dword m_34;                  // +0x34 = 0
    dword m_38;                  // +0x38 screen width
    dword m_3C;                  // +0x3C screen height
};

// The game player/ship object. Only the fields Boarding reads or writes.
class PLAYER
{
public:
    int GetStat(int index);
    int UpdateExperience(int delta);
    int CalcLevel(int xp);
    int XpForLevel(int level);

    byte  unk_000[0x84];         // +0x000 .. +0x083
    int   m_84;                  // +0x084 next level threshold
    int   m_88;                  // +0x088 level-up flag
    byte  unk_08C[0xEC - 0x8C];  // +0x08C .. +0x0EB
    int   m_EC;                  // +0x0EC ship type
    byte  unk_0F0[0x128 - 0xF0]; // +0x0F0 .. +0x127
    PLAYER *m_128;               // +0x128 linked officer/next player
    byte  unk_12C[0x1C4 - 0x12C]; // +0x12C .. +0x1C3
    int   m_1C4;                 // +0x1C4
    int   m_1C8;                 // +0x1C8 nation (0..3)
    int   m_1CC;                 // +0x1CC rank/level
    int   m_1D0;                 // +0x1D0 experience accumulator
    byte  unk_1D4[0x3E0 - 0x1D4]; // +0x1D4 .. +0x3DF
    int   m_3E0;                 // +0x3E0
    byte  unk_3E4[0x3E8 - 0x3E4]; // +0x3E4 .. +0x3E7
    char  m_3E8[0x80];           // +0x3E8 requested character model
    char  m_468[0x40];           // +0x468 ship name
    int   m_4A8;                 // +0x4A8 ship class
    byte  unk_4AC[0x518 - 0x4AC]; // +0x4AC .. +0x517
    int   m_518;                 // +0x518
    byte  unk_51C[0x524 - 0x51C]; // +0x51C .. +0x523
    int   m_524;                 // +0x524
    byte  unk_528[0x52C - 0x528]; // +0x528 .. +0x52B
    int   m_52C;                 // +0x52C current hit points
    float m_530;                 // +0x530 ratio written by EndBoarding
    byte  unk_534[0x7C0 - 0x534]; // +0x534 .. +0x7BF
    int   m_7C0;                 // +0x7C0
    byte  unk_7C4[0x83C - 0x7C4]; // +0x7C4 .. +0x83B
    int   m_83C[9];              // +0x83C .. +0x85F stats
    int   m_860;                 // +0x860 stat penalty
    int   m_864;                 // +0x864 flags
    byte  unk_868[0xA40 - 0x868]; // +0x868 .. +0xA3F
    PLAYER *m_A40[6];            // +0xA40 .. +0xA57 linked officers
    byte  unk_A58[8];            // +0xA58 .. +0xA5F
};

// The model/light entity returned by API slot 0x40.
struct BRD_ENTITY
{
    byte  unk_000[0x0C];         // +0x000 .. +0x00B
    dword m_0C;                  // +0x00C flags
    int   m_10;                  // +0x010 handle
    byte  unk_014[0xD0];         // +0x014 .. +0x0E3
    float m_E4;                  // +0x0E4 set to 100.0 by the actor hook
    byte  unk_E8[0x58];          // +0x0E8 .. +0x13F
    float m_140;                 // +0x140
    float m_144;                 // +0x144 decoration offset
    float m_148;                 // +0x148
    float m_14C;                 // +0x14C
    float m_150;                 // +0x150
    float m_154;                 // +0x154
};

// The light descriptor filled by CBoarding::CreateLight.
struct BRD_LIGHT
{
    dword unk_00;                // +0x00
    dword unk_04;                // +0x04
    dword flags;                 // +0x08
    CVECTOR pos;                 // +0x0C .. +0x17
    dword unk_18;                // +0x18
    dword unk_1C;                // +0x1C
    dword unk_20;                // +0x20
    CVECTOR color;               // +0x24 .. +0x2F
    float intensity;             // +0x30
    float attenuation;           // +0x34
};

// The shared two-dimensional rendering service (API slot 0xEC context 2/3).
class BRD_SERVICE
{
public:
    virtual ~BRD_SERVICE();              // +0x00
    virtual void s01(void * a, dword b, dword c); // +0x04
    virtual void s02();                  // +0x08
    virtual void s03();                  // +0x0C
    virtual void s04();                  // +0x10
    virtual void s05();                  // +0x14
    virtual dword s06(char * name);       // +0x18
    virtual void s07();                  // +0x1C
    virtual void s08();                  // +0x20
    virtual void s09();                  // +0x24
    virtual void s10();                  // +0x28
    virtual void s11();                  // +0x2C
    virtual void s12(void * face, dword texture); // +0x30
    virtual void s13();                  // +0x34
    virtual void s14();                  // +0x38
    virtual void s15();                  // +0x3C
    virtual void s16();                  // +0x40
    virtual void s17();                  // +0x44
    virtual void s18();                  // +0x48
    virtual void s19();                  // +0x4C
    virtual int s20(dword handle);       // +0x50
    virtual dword s21(void * a, void * b, dword handle, int index); // +0x54
    virtual void s22();                  // +0x58
    virtual float s23(dword handle, float value); // +0x5C
    virtual void s24();                  // +0x60
    virtual void s25();                  // +0x64
    virtual void s26();                  // +0x68
    virtual void s27(dword a, dword b);   // +0x6C
    virtual void s28();                  // +0x70
    virtual void * s29();                 // +0x74
    virtual void s30();                  // +0x78
    virtual void s31();                  // +0x7C
    virtual void s32();                  // +0x80
    virtual void s33();                  // +0x84
    virtual void s34();                  // +0x88
    virtual void s35();                  // +0x8C
    virtual void s36();                  // +0x90
    virtual void s37();                  // +0x94
    virtual int s38();                   // +0x98
    virtual void s39(int id);            // +0x9C
    virtual void * s40(int id);          // +0xA0
};

// The engine API object. Slots not called by Boarding are placeholders to
// keep the offsets exact.
class BRD_API
{
public:
    virtual ~BRD_API();                  // +0x00
    virtual void a01();                  // +0x04
    virtual void a02();                  // +0x08
    virtual void a03();                  // +0x0C
    virtual void a04();                  // +0x10
    virtual void a05();                  // +0x14
    virtual void a06();                  // +0x18
    virtual void a07();                  // +0x1C
    virtual void a08();                  // +0x20
    virtual void a09();                  // +0x24
    virtual void a10();                  // +0x28
    virtual void a11();                  // +0x2C
    virtual BRD_LOG * a12();             // +0x30
    virtual BRD_FONT_OBJECT * a13(dword font); // +0x34
    virtual void a14();                  // +0x38
    virtual void a15();                  // +0x3C
    virtual dword a16(char * name, char * work); // +0x40
    virtual int a17(dword font, char * text); // +0x44
    virtual void a18();                  // +0x48
    virtual void a19();                  // +0x4C
    virtual void a20();                  // +0x50
    virtual dword a21(dword font, RECT_F * rect, char * text, dword flag); // +0x54
    virtual void a22();                  // +0x58
    virtual void a23(RECT_F rect, dword flag); // +0x5C
    virtual void a24();                  // +0x60
    virtual void a25();                  // +0x64
    virtual void a26();                  // +0x68
    virtual void a27();                  // +0x6C
    virtual void a28();                  // +0x70
    virtual void a29(void * out);        // +0x74
    virtual void a30();                  // +0x78
    virtual void a31();                  // +0x7C
    virtual void a32();                  // +0x80
    virtual void a33();                  // +0x84
    virtual void a34();                  // +0x88
    virtual dword a35(char * name, dword a, dword b); // +0x8C
    virtual void a36();                  // +0x90
    virtual void a37(dword id);          // +0x94
    virtual void a38();                  // +0x98
    virtual void a39();                  // +0x9C
    virtual BRD_ENTITY * a40(int id);    // +0xA0
    virtual void a41();                  // +0xA4
    virtual void a42();                  // +0xA8
    virtual void a43();                  // +0xAC
    virtual void a44(dword id, dword flag); // +0xB0
    virtual void a45();                  // +0xB4
    virtual void a46();                  // +0xB8 (event table entry, __cdecl)
    virtual void a47();                  // +0xBC
    virtual void a48();                  // +0xC0
    virtual void a49();                  // +0xC4
    virtual dword a50(dword kind);       // +0xC8
    virtual void a51();                  // +0xCC
    virtual void a52();                  // +0xD0
    virtual void a53();                  // +0xD4
    virtual void a54(dword a);           // +0xD8
    virtual void a55();                  // +0xDC
    virtual void a56();                  // +0xE0
    virtual void a57();                  // +0xE4
    virtual void a58();                  // +0xE8
    virtual void * a59(dword kind);      // +0xEC
    virtual void * a60(void * arg);      // +0xF0
    virtual void a61();                  // +0xF4
    virtual dword a62(dword a, dword b, dword c); // +0xF8
    virtual void a63();                  // +0xFC
    virtual void a64();                  // +0x100
    virtual void a65();                  // +0x104
    virtual void a66();                  // +0x108
    virtual void a67();                  // +0x10C
    virtual dword a68(void * desc);      // +0x110
    virtual void a69();                  // +0x114
    virtual void a70();                  // +0x118
    virtual void a71();                  // +0x11C
    virtual void a72();                  // +0x120
    virtual void a73();                  // +0x124
    virtual void a74();                  // +0x128
    virtual void a75();                  // +0x12C
    virtual void a76();                  // +0x130
    virtual void a77(dword a, dword b);   // +0x134
    virtual void a78(BRD_POINT * pt);    // +0x138
};

// ---------------------------------------------------------------------------
// Geometry and data records.
// ---------------------------------------------------------------------------

struct BRD_FACE
{
    float x;                     // +0x00
    float y;                     // +0x04
    float u;                     // +0x08
    float v;                     // +0x0C
    dword color;                 // +0x10
    dword back;                  // +0x14
    float a;                     // +0x18
    float b;                     // +0x1C
};

struct BRD_ACTION_ENTRY
{
    dword id;                    // +0x00
    float start;                 // +0x04
    float end;                   // +0x08
    float speed;                 // +0x0C
    float power;                 // +0x10
};

struct BRD_ACTION_DEF
{
    char * name;                 // +0x00
    int    id;                   // +0x04
    float  power;                // +0x08
};

// One field of an IDF record (132 bytes).
struct BRD_FIELD
{
    dword unk_00;                // +0x00
    char  name[0x40];            // +0x04
    char  value[0x40];           // +0x44
};

struct BRD_CACHE_ENTRY
{
    dword fieldCount;            // +0x00
    BRD_FIELD fields[32];        // +0x04 .. +0x1083
};

// The binary IDF reader (0x222C0 bytes).
class CBOARDING_IDF
{
public:
    CBOARDING_IDF();
    virtual ~CBOARDING_IDF();
    virtual BOOL Open(const char * filename);

    void Close();
    BOOL ReadHeader();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char * FindField(int record, const char * fieldName);
    const char * NextField(int record, const char * fieldName);
    int FindName(const char * name);

    dword m_header0;                 // +0x0004
    int   m_recordCount;             // +0x0008
    dword m_header2;                 // +0x000C
    dword m_fieldCount;              // +0x0010
    BRD_FIELD m_fields[32];          // +0x0014 .. +0x1093
    dword m_cacheEnabled;            // +0x1094
    int   m_cacheCount;              // +0x1098
    int   m_cacheNext;               // +0x109C
    dword m_cacheIds[32];            // +0x10A0 .. +0x111F
    BRD_CACHE_ENTRY m_cache[32];     // +0x1120 .. +0x2219F
    HANDLE m_hFile;                  // +0x221A0
    dword m_currentRecord;           // +0x221A4
    dword unk_221A8;                 // +0x221A8
    char  m_filename[MAX_PATH];      // +0x221AC .. +0x222AF
    dword *m_offsets;                // +0x222B0
    dword *m_keys;                   // +0x222B4
    dword unk_222B8;                 // +0x222B8
    int   m_lastFieldIndex;          // +0x222BC
};

struct BRD_KEY_ENTRY
{
    dword type;                      // +0x00
    dword pad[2];                    // +0x04 .. +0x0B
    dword key1;                      // +0x0C
    dword key2;                      // +0x10
};

// The key table returned by the world dispatch event 0xBD4.
class CBOARDING_KEY_TABLE
{
public:
    int Find(int type, int key);

    byte  unk_000[0x104];            // +0x000 .. +0x103
    BRD_KEY_ENTRY m_keys[96];        // +0x104 .. +0x883 (20-byte entries)
};

struct BRD_ATTACH_ITEM
{
    byte  unk_00[0x20];          // +0x00 .. +0x1F
    dword flags;                 // +0x20
    dword tag;                   // +0x24
}; 

struct BRD_VIEW_STATE
{
    dword  m_00;                 // +0x00
    byte * m_04;                 // +0x04
    dword  m_08;                 // +0x08
    dword  m_0C;                 // +0x0C
    dword  m_10;                 // +0x10
    dword  m_14;                 // +0x14
    dword  m_18;                 // +0x18
    dword  m_1C;                 // +0x1C
};

// The 16-byte callback object used by actors (vtable 0x1000f4f0).
class CBOARDING_HOOK
{
public:
    CBOARDING_HOOK(BRD_ENTITY * entity, BRD_API * api, BRD_SERVICE * service);
    virtual void v0(float value);         // +0x00  (0x10005b20)
    virtual void v1(float a, float b, float c); // +0x04
    virtual void v2(float a, float b, float c); // +0x08
    virtual ~CBOARDING_HOOK();            // +0x0C
    void ToggleSwords(int side);

    BRD_ENTITY * m_entity;           // +0x04
    BRD_API *    m_api;              // +0x08
    BRD_SERVICE *m_service;          // +0x0C
};

// The orbit/camera helper target stored in the base value block.
struct BRD_ORBIT
{
    float x;                     // +0x00
    float y;                     // +0x04
    float z;                     // +0x08
    float angle1;                // +0x0C
    float angle2;                // +0x10
    float extra;                 // +0x14
};

union BRD_VALUE_BLOCK
{
    float m_value[6];
    BRD_ORBIT m_orbit;
};

// The mouse/orbit controller at CBoarding+0x190 (vtable 0x1000f4d0).
class CBOARDING_CAMERA
{
public:
    CBOARDING_CAMERA(BRD_ORBIT * target);
    virtual ~CBOARDING_CAMERA();          // +0x00

    void SetAngles(float a, float b);
    void AddDelta(float dx, float dy);
    void UpdateOrbit();
    void Update(float delta);

    byte       m_locked;             // +0x04
    BRD_ORBIT *m_target;             // +0x08
    float      m_sens;               // +0x0C
    float      m_dy;                 // +0x10
    float      m_dx;                 // +0x14
};

// The HUD bar/status widget at CBoarding+0x1E4 and +0x4D4.
class CBOARDING_HUD
{
public:
    CBOARDING_HUD();
    virtual void SetHealth(float value);                  // +0x00 (0x10006290)
    virtual void SetPower(float value, int mode);         // +0x04 (0x10006440)
    virtual void SetAlpha(float alpha);                   // +0x08 (0x10006590)
    virtual ~CBOARDING_HUD();                             // +0x0C

    byte Setup(BRD_API * api, BRD_SERVICE * service, PLAYER * player,
               float x, float y, byte left);
    void SetPosition(float x, float y);
    void Draw();

    BRD_API *     m_api;             // +0x04
    BRD_SERVICE * m_service;         // +0x08
    PLAYER *      m_player;          // +0x0C
    dword         m_texBg;           // +0x10
    dword         m_texMask;         // +0x14
    dword         m_font;            // +0x18
    dword         m_texEnergy;       // +0x1C
    BRD_FACE      m_facesA[4];       // +0x20 .. +0x9F
    BRD_FACE      m_facesB[4];       // +0xA0 .. +0x11F
    BRD_FACE      m_facesC[4];       // +0x120 .. +0x19F
    BRD_FACE      m_facesD[4];       // +0x1A0 .. +0x21F
    BRD_FACE      m_facesE[4];       // +0x220 .. +0x29F
    char          m_textA[0x10];     // +0x2A0 .. +0x2AF
    RECT_F        m_rectA;           // +0x2B0 .. +0x2BF
    char          m_textB[0x10];     // +0x2C0 .. +0x2CF
    RECT_F        m_rectB;           // +0x2D0 .. +0x2DF
    byte          m_left;            // +0x2E0
    byte          pad_2E1[3];        // +0x2E1 .. +0x2E3
    int           m_maxValue;        // +0x2E4
    dword         unk_2E8;           // +0x2E8
    float         m_alpha;           // +0x2EC
};

// ---------------------------------------------------------------------------
// Actor classes.
// ---------------------------------------------------------------------------

class CBOARDING_ACTOR
{
public:
    CBOARDING_ACTOR(CBOARDING_HOOK * hook, PLAYER * player, CBOARDING_HUD * hud);
    virtual ~CBOARDING_ACTOR();
    virtual void SetOpponent(CBOARDING_ACTOR * opponent);
    virtual void OnEvent(int type, int id, char flag);
    virtual void Update(float delta);
    virtual void OnKeyDown(int key);
    virtual void OnKeyUp(int key);
    virtual void OnHit(char flag);

    int   FindAction(int id);
    byte  StartAction(int id, float a3, float a4, unsigned short flags);
    void  SetActionPos(float t);
    void  StopAction();
    int   GetCurrentActionId();
    float GetActionDuration();
    float GetActionPos();
    float GetActionPos2();
    void  Advance(float delta);
    void  UpdateHud();
    void  PlayHook();
    void  LoadActionFile(const char * name);
    void  AdjustWeights(float * weights, int index, float factor);
    void  ClampWeights(float * weights, float upper, float lower);
    float CalcDamage();

    const char *      m_04;          // +0x04
    CBOARDING_HUD *   m_08;          // +0x08
    CBOARDING_ACTOR * m_0C;          // +0x0C
    CBOARDING_HOOK *  m_10;          // +0x10
    BRD_ACTION_ENTRY *m_14;          // +0x14
    int               m_18;          // +0x18
    int               m_1C;          // +0x1C
    float             m_20;          // +0x20
    float             m_24;          // +0x24
    float             m_28;          // +0x28
    float             m_2C;          // +0x2C
    float             m_30;          // +0x30
    word              m_34;          // +0x34
    word              pad_36;        // +0x36
    float             m_38;          // +0x38
    float             m_3C;          // +0x3C
    float             m_40;          // +0x40
    float             m_44;          // +0x44
    float             m_48;          // +0x48
    float             m_4C;          // +0x4C
    float             m_50;          // +0x50
    float             m_54;          // +0x54
    float             m_58;          // +0x58
    byte              m_5C;          // +0x5C
    byte              m_5D;          // +0x5D
    byte              m_5E;          // +0x5E
    byte              pad_5F;        // +0x5F
    float             m_60;          // +0x60
    float             m_64;          // +0x64
    float             m_68;          // +0x68
    float             m_6C;          // +0x6C
    PLAYER *          m_70;          // +0x70
};

class CBOARDING_PLAYER : public CBOARDING_ACTOR
{
public:
    CBOARDING_PLAYER(CBOARDING_HOOK * hook, PLAYER * player, CBOARDING_HUD * hud);
    virtual ~CBOARDING_PLAYER();
    virtual void Update(float delta);
    virtual void OnKeyDown(int key);
    virtual void OnKeyUp(int key);

    byte CheckAction(int id);

    byte m_74;                       // +0x74
    byte m_75;                       // +0x75
    byte m_76;                       // +0x76
    byte m_77;                       // +0x77
    byte m_78;                       // +0x78
    byte m_79;                       // +0x79
    byte m_7A;                       // +0x7A
    byte m_7B;                       // +0x7B
};

class CBOARDING_FIGHTER : public CBOARDING_ACTOR
{
public:
    CBOARDING_FIGHTER(CBOARDING_HOOK * hook, PLAYER * player, CBOARDING_HUD * hud);
    virtual ~CBOARDING_FIGHTER();
    virtual void SetOpponent(CBOARDING_ACTOR * opponent);
    virtual void OnEvent(int type, int id, char flag);
    virtual void Update(float delta);
    virtual void OnHit(char flag);

    float m_w1[4];                   // +0x74 .. +0x83
    float m_84;                      // +0x84
    float m_88;                      // +0x88
    float m_8C;                      // +0x8C
    float m_90;                      // +0x90
    byte  m_94;                      // +0x94
    byte  m_95;                      // +0x95
    word  pad_96;                    // +0x96
    float m_w2[4];                   // +0x98 .. +0xA7
    float m_A8;                      // +0xA8
    float m_AC;                      // +0xAC
    float m_w3[4];                   // +0xB0 .. +0xBF
    float m_C0;                      // +0xC0
    float m_C4;                      // +0xC4
    float m_C8;                      // +0xC8
    float m_CC;                      // +0xCC
    float m_D0;                      // +0xD0

    void ChooseAttack(int index);
    void ChooseSpecial(int index);
    void AttackHit(int index);
};

// ---------------------------------------------------------------------------
// Main entity.
// ---------------------------------------------------------------------------

class CBOARDING_BASE : public Entity
{
public:
    CBOARDING_BASE();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5);

    dword m_id;                      // +0x004
    dword m_08;                      // +0x008
    dword m_flags;                   // +0x00C
    long  m_handle;                  // +0x010
    dword m_14;                      // +0x014
    dword m_18;                      // +0x018
    char  pad0[0x0C];                // +0x01C .. +0x027
    dword m_28;                      // +0x028
    char  pad1[0x08];                // +0x02C .. +0x033
    dword m_34;                      // +0x034
    char  pad2[0x08];                // +0x038 .. +0x03F
    dword m_40;                      // +0x040
    char  pad3[0x0C];                // +0x044 .. +0x04F
    void *m_50;                      // +0x050
    char  pad4[0x30];                // +0x054 .. +0x083
    float m_matrix[16];              // +0x084 .. +0x0C3
    char  pad5[0x40];                // +0x0C4 .. +0x103
    dword m_104[3];                  // +0x104 .. +0x10F
    char  pad6[0x0C];                // +0x110 .. +0x11B
    dword m_11C;                     // +0x11C
    dword m_120;                     // +0x120
    dword m_124;                     // +0x124
    char  pad7[0x18];                // +0x128 .. +0x13F
    BRD_VALUE_BLOCK m_values;        // +0x140 .. +0x157
};

class CBOARDING_ACTOR;

class CBOARDING_IFACE
{
public:
    virtual void OnActorEvent(CBOARDING_ACTOR * actor) = 0;          // +0x00 (0x10004a50)
    virtual void OnActorSide(int side, CBOARDING_ACTOR * actor) = 0; // +0x04 (0x10004ac0)
    virtual void OnActorHit(CBOARDING_ACTOR * actor) = 0;            // +0x08 (0x10004b20)
    virtual void OnInvoke(void * arg) = 0;                           // +0x0C (0x10004fc0)
    virtual byte IsFort() = 0;                                      // +0x10 (0x10004fe0)
};

// The player-model record used by LoadDecoration's output array.
struct BRD_PREDEF_MANS_POSITION
{
    float m_left1[3];                // +0x00 .. +0x0B
    float m_left2[3];                // +0x0C .. +0x17
    float m_right1[3];               // +0x18 .. +0x23
    float m_right2[3];               // +0x24 .. +0x2F
};

class CBoarding : public CBOARDING_IFACE, public CBOARDING_BASE
{
public:
    CBoarding();
    virtual ~CBoarding();

    // Entity / CBOARDING_BASE overrides.
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword delta, dword code);
    virtual dword f5(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(MESSAGE * message);

    // CBOARDING_IFACE overrides.
    virtual void OnActorEvent(CBOARDING_ACTOR * actor);
    virtual void OnActorSide(int side, CBOARDING_ACTOR * actor);
    virtual void OnActorHit(CBOARDING_ACTOR * actor);
    virtual void OnInvoke(void * arg);
    virtual byte IsFort();

    // Module methods.
    byte InitPlayers(PLAYER * real, PLAYER * rival);
    byte  LoadDecoration(PLAYER * real, PLAYER * rival,
                         BRD_PREDEF_MANS_POSITION * out);
    int   LoadMan(PLAYER * player, char * nameOut);
    void  LoadActions(char * name, CBOARDING_ACTOR * actor);
    void  Release();
    int   CreateLight(CVECTOR & pos, CVECTOR & spect, long flags,
                      float intensity, float attenuation);
    void  EndBoarding();
    void  PlayMovie(char * actionName);
    byte  HitCheck(float a, float b, float c);

    BRD_API *            m_api;          // +0x15C
    BRD_SERVICE *        m_service2;     // +0x160
    BRD_SERVICE *        m_service3;     // +0x164
    CBOARDING_KEY_TABLE *m_keyTable;     // +0x168
    int                  m_screenW;      // +0x16C
    int                  m_screenH;      // +0x170
    dword                m_texBlood;     // +0x174
    int                  m_modelId;      // +0x178
    int                  m_modelLeft;    // +0x17C
    int                  m_modelRight;   // +0x180
    dword                m_texShadow1;   // +0x184
    dword                m_texShadow2;   // +0x188
    int                  m_viewId;       // +0x18C
    CBOARDING_CAMERA    m_camera;        // +0x190 .. +0x1A7
    CBOARDING_HOOK *     m_hookLeft;     // +0x1A8
    CBOARDING_HOOK *     m_hookRight;    // +0x1AC
    CBOARDING_ACTOR *    m_actorLeft;    // +0x1B0
    CBOARDING_ACTOR *    m_actorRight;   // +0x1B4
    int                  m_startTimer;   // +0x1B8
    byte                 m_started;      // +0x1BC
    byte                 pad_1BD[3];     // +0x1BD .. +0x1BF
    int                  m_light1;       // +0x1C0
    int                  m_light2;       // +0x1C4
    BRD_LIGHT *          m_lightObj;     // +0x1C8
    byte                 m_battleOn;     // +0x1CC
    byte                 pad_1CD[3];     // +0x1CD .. +0x1CF
    int                  m_timeLeft;     // +0x1D0
    int                  m_time2;        // +0x1D4
    byte                 m_angleFlag;    // +0x1D8
    float                m_angleVal;     // +0x1DC
    byte                 m_angleDir;     // +0x1E0
    byte                 m_ended;        // +0x1E1
    byte                 pad_1E2[2];     // +0x1E2 .. +0x1E3
    CBOARDING_HUD        m_hudLeft;      // +0x1E4 .. +0x4D3
    CBOARDING_HUD        m_hudRight;     // +0x4D4 .. +0x7C3
    PLAYER *             m_rival;        // +0x7C4
    BRD_VIEW_STATE       m_viewSave;     // +0x7C8 .. +0x7E7
    byte                 m_viewChar;     // +0x7E8
    byte                 m_viewFlag;     // +0x7E9
    byte                 pad_7EA[2];     // +0x7EA .. +0x7EB
    int                  m_introTimer;   // +0x7EC
    float                m_lightScale;   // +0x7F0
    dword                m_texLight;     // +0x7F4
    int                  m_lightTimer;   // +0x7F8
    byte                 m_fort;         // +0x7FC
    byte                 m_movieStarted; // +0x7FD
    char                 m_movieAction[0x20]; // +0x7FE .. +0x81D
    char                 m_endAction[0x20];   // +0x81E .. +0x83D
    char                 pad_83E[2];     // +0x83E .. +0x83F
    int                  m_ratio;        // +0x840
    dword                m_texShader;    // +0x844
    byte                 m_hitEnabled;   // +0x848
    byte                 pad_849[3];     // +0x849 .. +0x84B
    int                  m_hitTimer;     // +0x84C
    CBOARDING_ACTOR *    m_hitActor;     // +0x850
    float                m_totalTime;    // +0x854
};

// ---------------------------------------------------------------------------
// Internal helpers and module data.
// ---------------------------------------------------------------------------

int __stdcall BoardingStrHash(const char * s);
void AdjustWeights(float * weights, int index, float factor);
void ClampWeights(float * weights, float upper, float lower);

extern CBoarding * g_boarding;
extern BRD_LOG * g_logObject;
extern byte g_blockKey;
extern byte g_attackKey;

// Module data block.
extern BRD_ACTION_DEF g_actionDefs[19];
extern char aToAtackPos[];
extern char aHit2[];
extern char aHit1[];
extern char aHit3[];
extern char aHit4[];
extern char aBlock2[];
extern char aBlock1[];
extern char aBlock3[];
extern char aBlock4[];
extern char aTurnRightAtack[];
extern char aTurnRightAtack_0[];
extern char aTurnRightAtack_1[];
extern char aTurnRightAtack_2[];
extern char aPause1[];
extern char aPause2[];
extern char aPause3[];
extern char aDeath1[];
extern char aDeath2[];
extern char aPain[];
extern char aBlock[];
extern char aFinch[];
extern char aBfall[];
extern char aDeath[];
extern char aResourceWorlds_2[];
extern char aBIdf[];
extern char aResourceWorlds_3[];
extern char aAt[];
extern char aBoardLog[];
extern char aNotFoundAction[];
extern char aStartAction[];
extern char aEndAction[];
extern char aSpeed[];
extern char aPower[];
extern char aAt_0[];
extern char aBoardLog_0[];
extern char aErrorActionSFi[];
extern char aShadow[];
extern char aL[];
extern char aShadow_0[];
extern char aL_0[];
extern char aBlood[];
extern char aMakeLight[];
extern char aL_1[];
extern char aEngland[];
extern char aBFengl[];
extern char aEFengl[];
extern char aPirate[];
extern char aBFpirat[];
extern char aEFpirat[];
extern char aFrance[];
extern char aBFfrance[];
extern char aEFfrance[];
extern char aSpain[];
extern char aBFspain[];
extern char aEFspain[];
extern char aError[];
extern char aResourceWorlds[];
extern char aToAll[];
extern char aBEngl[];
extern char aEEngl[];
extern char aBPirat[];
extern char aEPirat[];
extern char aBFrance[];
extern char aEFrance[];
extern char aBSpain[];
extern char aESpain[];
extern char aKayutaCff[];
extern char aModel[];
extern char aLs[];
extern char aResourceWorlds_0[];
extern char aClass[];
extern char aClass_0[];
extern char aModel_0[];
extern char aResourceWorlds_1[];
extern char aEngl[];
extern char aModel_1[];
extern char aFrnc[];
extern char aModel_2[];
extern char aSpan[];
extern char aModel_3[];
extern char aPira[];
extern char aModel_4[];
extern char aOthe[];
extern char aModel_5[];
extern char aModel_6[];
extern char aEngl_0[];
extern char aPira_0[];
extern char aFrnc_0[];
extern char aSpan_0[];
extern char aModel_7[];
extern char aModels[];
extern char aFormat[];
extern char aCff[];
extern char aLs_1[];
extern char aSwout[];
extern char aSwin[];
extern char aShader[];
extern char aLll[];
extern char aLll_0[];
extern char aUnderscore[];
extern char aS_0[];
extern char aUnderscore_0[];
extern char aS_1[];
extern char aRansack[];
extern char aLl[];
extern char aSs[];
extern char aLl_0[];
extern char aRansack_0[];
extern char aLl_1[];
extern char aSs_0[];
extern char aLl_2[];
extern char aS[];
extern char aBoardingBrdLef[];
extern char aBoardingBrdRig[];
extern char aBoardingBrdMas[];
extern char aBoardingEngybr[];
extern char aFontsFont10hTf[];
extern char aFontsFont10hTf_0[];
extern char aI_0[];
extern char aI_1[];
extern char aStonestepl[];
extern char aWoodstepl[];
extern char aStonestepr[];
extern char aWoodstepr[];

#endif
