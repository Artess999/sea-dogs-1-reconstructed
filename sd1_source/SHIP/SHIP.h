#ifndef _SHIP_H_
#define _SHIP_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdarg.h>
#include "d_types.h"
#define CVECTOR_OUT_OF_LINE
#include "cvector.h"
#undef CVECTOR_OUT_OF_LINE
#include "idf.h"
#include "player_types.h"
#include "log.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// ---------------------------------------------------------------------------
// Small geometry helper shared by the module.
// ---------------------------------------------------------------------------

CVECTOR * __fastcall VecDivide(CVECTOR * out, const CVECTOR * in, float scale);

// ---------------------------------------------------------------------------
// Engine interfaces used by SHIP.  VAPI/SERVICE carry the base layout; these
// local interfaces name the slots the module actually calls.
// ---------------------------------------------------------------------------


class SHIP_GAME_INFO
{
public:
    virtual void g00();
};

class SHIP_SEA
{
public:
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual double WaveXZ(float x, float z);
};

struct SHIP_GAME_INFO_LAYOUT
{
    byte  pad_000[0x74];
    char  language[0x34];
};


class SHIP_SERVICE2
{
public:
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual dword s06(const char * name);
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual double s19(dword handle, void * a, void * b);
    virtual int s20(dword handle);
    virtual void * s21(void * a, void * b, dword c, dword d);
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25(dword handle, dword flag);
    virtual void s26(dword id);
    virtual dword s27(dword a, dword b);
    virtual dword s28(dword a, dword * out);
    virtual void * s29();
    virtual void s30();
    virtual void * s31(CVECTOR * pos, CVECTOR * ang, float * box, int * count,
                       dword flags, dword * types);
    virtual float s32(void * a, void * b, void * c, void * d, void * e,
                      void * f, dword g, void * h);
    virtual void s33();
    virtual void s34();
    virtual void s35(void * data);
    virtual dword s36(void * vec, dword * out);
    virtual dword s37(dword id);
    virtual long s38();
};

class SHIP_REG_IFACE
{
public:
    virtual void s00(dword a);
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual dword s05();
    virtual void s06();
    virtual void s07(void * matrix);
    virtual void s08();
};

class SHIP_COORD
{
public:
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual double s11(dword kind);
    virtual void s12();
    virtual dword s13(dword kind);
    virtual void s14(dword kind, dword flags);
};

class SHIP_SERVICE3
{
public:
    virtual void s00();
    virtual dword s01(char * name, void * pos, dword flag);
    virtual void s02();
    virtual void s03(dword id, dword flag);
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual dword s13(char * name);
};

// ---------------------------------------------------------------------------
// Shared path helper and IDF reader.
// ---------------------------------------------------------------------------
class SHIP_PATH
{
public:
    SHIP_PATH(const char * sub, const char * logic, const char * lang);
    ~SHIP_PATH();
    const char * ResolveIni(char * source);
    const char * ResolveText(char * buffer, const char * key);

    char m_path[1280];      // +0x000
    char m_iniFile[256];    // +0x500
    char m_lang[256];       // +0x600
};

const char * __fastcall SHIP_FindDelimiter(const char * text, const char * delim);
class SHIP_IDF
{
public:
    SHIP_IDF();
    virtual ~SHIP_IDF();
    virtual int Open(const char * fileName);

    void Close();
    int LoadIndex();
    int LoadRecord(int index);
    int FindRecord(const char * fieldName, const char * fieldValue);
    const char * GetField(int index, const char * fieldName);

    dword m_header04;                 // +0x0004
    dword m_recordCount;              // +0x0008
    dword m_header0C;                 // +0x000C
    dword m_fieldCount;               // +0x0010
    IDF_FIELD m_fields[32];      // +0x0014 .. +0x1093
    int m_cacheEnabled;               // +0x1094
    int m_cacheCount;                 // +0x1098
    int m_cacheNext;                  // +0x109C
    dword m_cacheIndices[32];         // +0x10A0 .. +0x111F
    IDF_CACHE_ENTRY m_cache[32]; // +0x1120 .. +0x2219F
    HANDLE m_file;                    // +0x221A0
    int m_cachedRecord;               // +0x221A4
    dword m_unk_221A8;                // +0x221A8
    char m_fileName[260];             // +0x221AC .. +0x222AF
    dword * m_recordOffsets;          // +0x222B0
    dword * m_recordKeys;             // +0x222B4
    dword m_queryRecord;              // +0x222B8
    dword m_queryField;               // +0x222BC
};

// ---------------------------------------------------------------------------
// Game player/ship object reached through the SHIP +0x50 field and the main
// player returned by dispatch event 0xBC5.  Layout matches CORE_PLAYER.
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// SHIP_STATE is the 0xD8-byte physics/state block at SHIP +0x158.
// ---------------------------------------------------------------------------
struct SHIP_STATE
{
    dword    m_flags;       // +0x00 (SHIP+0x158)
    dword    m_enemyId;     // +0x04 (SHIP+0x15C)
    float    m_08;          // +0x08 (0.01f)
    float    m_0C;          // +0x0C (0.04f)
    float    m_10;          // +0x10 (0.2f)
    float    m_14;          // +0x14 (0.5f)
    float    m_18;          // +0x18 (0.002f)
    float    m_1C;          // +0x1C (0.07075f)
    float    m_timeAccum;   // +0x20 (SHIP+0x178)
    CVECTOR  m_pos;         // +0x24 (SHIP+0x17C)
    CVECTOR  m_ang;         // +0x30 (SHIP+0x188)
    CVECTOR  m_speed;       // +0x3C (SHIP+0x194)
    CVECTOR  m_angSpeed;    // +0x48 (SHIP+0x1A0)
    float    m_sailState;   // +0x54 (SHIP+0x1AC)
    float    m_1B0;         // +0x58 (SHIP+0x1B0)
    float    m_1B4;         // +0x5C
    double   m_1B8;         // +0x60 (SHIP+0x1B8)
    double   m_1C0;         // +0x68 (SHIP+0x1C0)
    int      m_sailLevel;   // +0x70 (SHIP+0x1C8)
    int      m_1CC;         // +0x74 (SHIP+0x1CC)
    int      m_1D0;         // +0x78 (SHIP+0x1D0)
    float    m_1D4;         // +0x7C (SHIP+0x1D4)
    float    m_1D8;         // +0x80
    float    m_1DC;         // +0x84
    float    m_1E0;         // +0x88
    float    m_1E4;         // +0x8C
    float    m_1E8;         // +0x90
    dword    m_entityId;    // +0x94 (SHIP+0x1EC)
    char     m_nameA[0x20]; // +0x98 (SHIP+0x1F0)
    char     m_nameB[0x20]; // +0xB8 (SHIP+0x210)
};

struct SHIP_MATRIX
{
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;
};

union SHIP_DEF_VALUE
{
    float f;
    dword d;
};

struct SHIP_DEF_RECORD
{
    dword m_field_00;       // +0x000
    dword m_type;           // +0x004
    dword m_subtype;        // +0x008
    char  m_name[0x100];    // +0x00C .. +0x10B
    SHIP_DEF_VALUE m_values[6]; // +0x10C .. +0x123
    int   m_parent;         // +0x124
};

struct SHIP_ENTITY
{
    byte  m_pad_000[0x04];
    dword m_field_04;       // +0x04
    byte  m_pad_008[0x04];
    dword m_field_0C;       // +0x0C
    dword m_field_10;       // +0x10
    byte  m_pad_014[0x0C];  // +0x14 .. +0x1F
    dword m_field_20;       // +0x20
    byte  m_pad_024[0x04];  // +0x24 .. +0x27
    dword m_field_28;       // +0x28
    byte  m_pad_02C[0x08];  // +0x2C .. +0x33
    dword m_field_34;       // +0x34
    byte  m_pad_038[0x18];  // +0x38 .. +0x4F
    dword m_field_50;       // +0x50
    byte  m_pad_054[0x30];  // +0x54 .. +0x83
    SHIP_MATRIX m_matrix;   // +0x84 .. +0xC3
    byte  m_pad_0C4[0x40];  // +0xC4 .. +0x103
    float m_ax;             // +0x104
    float m_ay;             // +0x108
    float m_az;             // +0x10C
    float m_f110;           // +0x110
    float m_f114;           // +0x114
    float m_f118;           // +0x118
    float m_f11C;           // +0x11C
    float m_f120;           // +0x120
    float m_f124;           // +0x124
    dword m_128;            // +0x128
    dword m_12C;            // +0x12C
    dword m_130;            // +0x130
    float m_134;            // +0x134
    byte  m_pad_138[0x08];  // +0x138 .. +0x13F
    float m_destX;          // +0x140
    float m_destY;          // +0x144
    float m_destZ;          // +0x148
    float m_destA;          // +0x14C
    float m_destB;          // +0x150
    float m_destC;          // +0x154
};

struct SHIP_MESH_VERTEX
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
    byte  m_pad[0x1C];      // +0x0C .. +0x27
};

struct SHIP_MESH_RESULT
{
    byte  m_pad[0x08];
    dword m_vertexCount;    // +0x08
    dword m_count;          // +0x0C
};

struct SHIP_PLAYER_HOLDER
{
    byte   m_pad[0x50];
    PLAYER * m_player;      // +0x50
};

struct SHIP_MESSAGE_EXT
{
    MESSAGE_HEAD head;      // +0x00 .. +0x0F
    SHIP_DEF_VALUE payload[16]; // +0x10 .. +0x4F
};

struct SHIP_ENTRY
{
    int   m_entityId;       // +0x00
    int   m_ownerIndex;     // +0x04
    int   m_field_08;       // +0x08
    dword m_type;           // +0x0C
    dword m_subtype;        // +0x10
    dword m_field_14;       // +0x14
};

// ---------------------------------------------------------------------------
// Entity hierarchy: SHIP_BASE (11 slots), SHIP_MID (12 slots), SHIP (16 slots).
// ---------------------------------------------------------------------------
extern char byte_1001E990[4];
extern char byte_1001E994[4];

class SHIP_BASE : public Entity
{
public:
    SHIP_BASE();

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
    void * m_10;                // +0x010
    dword m_14;                 // +0x014
    dword m_18;                 // +0x018
    byte  m_pad_01C[0x28 - 0x1C]; // +0x01C .. +0x027
    dword m_unk_28;             // +0x028
    byte  m_pad_02C[0x40 - 0x2C]; // +0x02C .. +0x03F
    dword m_40;                 // +0x040
    byte  m_pad_044[0x50 - 0x44]; // +0x044 .. +0x04F
    PLAYER * m_player;          // +0x050
    byte  m_pad_054[0x84 - 0x54]; // +0x054 .. +0x083
    SHIP_MATRIX m_matrix;       // +0x084 .. +0x0C3
    byte  m_pad_0C4[0x104 - 0xC4]; // +0x0C4 .. +0x103
    float m_104[3];             // +0x104 .. +0x10F
    float m_110;                // +0x110
    float m_114;                // +0x114
    float m_118;                // +0x118
    float m_boxX;               // +0x11C
    float m_boxY;               // +0x120
    float m_boxZ;               // +0x124
    float m_128;                // +0x128
    float m_12C;                // +0x12C
    float m_130;                // +0x130
    float m_134;                // +0x134
    byte  m_pad_138[8];         // +0x138 .. +0x13F
    float m_value[6];           // +0x140 .. +0x157
};

struct SHIP_CONTROL_RECORD
{
    dword m_key;            // +0x00
    dword m_04;             // +0x04
    dword m_08;             // +0x08
    dword m_code1;          // +0x0C
    dword m_code2;          // +0x10
};

class SHIP_CONTROLS
{
public:
    int FindControl(dword key, dword code);

    byte m_fileName[0x104];              // +0x000 .. +0x103
    SHIP_CONTROL_RECORD m_records[96];   // +0x104 .. +0x883
};

class SHIP_MID : public SHIP_BASE
{
public:
    virtual void OnWave(float value);
};

class SHIP : public SHIP_MID
{
public:
    SHIP() : m_idf()
    {
        m_entries = 0;
        m_lastDate = 0.0;
        m_state.m_1B8 = 0.0;
        m_state.m_1C0 = 0.0;
        m_4774 = -1;
        m_4770 = -1;
        m_4768 = -1;
        m_476C = -1;
        m_state.m_sailLevel = 0;
        m_4738 = 0;
        m_4734 = 0;
        m_47C4 = -1;
        m_47C8 = -1;
        m_mainPlayer = 0;
        m_48BC = 0;
        memset(m_tailIds, 0xFF, sizeof(m_tailIds));
        m_state.m_1D4 = 0.0f;
        m_48C0 = 0;
        m_state.m_1D8 = 0.0f;
        m_state.m_1DC = 0.0f;
        strcpy(m_state.m_nameA, byte_1001E990);
        strcpy(m_state.m_nameB, byte_1001E994);
        m_48C9 = 0;
        m_48C8 = 0;
        m_path = 0;
        m_4744 = 0;
    }
    virtual ~SHIP();

    virtual dword Init(void * api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual void OnWave(float value);
    virtual void Move(float ftime);
    virtual void PointMove();
    virtual void WaveMotion(float ftime);
    virtual int Sink(PLAYER * player);

    void ExecutePhysics(float ftime);
    int AdvancedExecute(dword dtime);
    int UpdateState(SHIP_STATE * state, CVECTOR * wind, float dtime);
    int LoadDef();
    void Ship2Ship(PLAYER * player);
    int CriticalHit(PLAYER * iam, PLAYER * enemy, CVECTOR pnt);
    void HitEffect(float x, float y, float z, int flag);
    int UpdateSails();
    bool IsMode(int mode);

    SHIP_STATE m_state;                 // +0x158 .. +0x22F
    SHIP_PATH * m_path;                 // +0x230
    char m_textHoldFull[0x100];         // +0x234 .. +0x333
    char m_textYouGot[0x100];           // +0x334 .. +0x433
    char m_textDestroy[0x100];          // +0x434 .. +0x533
    char m_textExp[0x100];              // +0x534 .. +0x633
    char m_textCritical[0x100];         // +0x634 .. +0x733
    char m_goodsNames[128][128];        // +0x734 .. +0x4733
    float m_4734;                       // +0x4734
    float m_4738;                       // +0x4738
    dword m_473C;                       // +0x473C
    dword m_4740;                       // +0x4740
    void * m_4744;                      // +0x4744
    byte  m_4748;                       // +0x4748
    byte  m_pad_4749[3];                // +0x4749 .. +0x474B
    float m_474C;                       // +0x474C
    float m_4750;                       // +0x4750
    byte  m_4754;                       // +0x4754
    byte  m_pad_4755[3];                // +0x4755 .. +0x4757
    float m_4758;                       // +0x4758
    dword m_475C;                       // +0x475C
    dword m_4760;                       // +0x4760
    dword m_4764;                       // +0x4764
    int   m_4768;                       // +0x4768
    int   m_476C;                       // +0x476C
    int   m_4770;                       // +0x4770
    int   m_4774;                       // +0x4774
    int   m_4778;                       // +0x4778
    int   m_477C;                       // +0x477C
    PLAYER * m_mainPlayer;              // +0x4780
    dword m_4784;                       // +0x4784
    double m_lastDate;                  // +0x4788
    dword m_4790;                       // +0x4790
    dword m_4794;                       // +0x4794
    CVECTOR m_waveA;                    // +0x4798
    CVECTOR m_waveB;                    // +0x47A4
    CVECTOR m_waveC;                    // +0x47B0
    float m_47BC;                       // +0x47BC
    int   m_47C0;                       // +0x47C0
    int   m_47C4;                       // +0x47C4
    int   m_47C8;                       // +0x47C8
    dword m_47CC;                       // +0x47CC
    float m_47D0;                       // +0x47D0
    dword m_47D4;                       // +0x47D4
    SHIP_STATE m_savedState;            // +0x47D8 .. +0x48AF
    float m_48B0;                       // +0x48B0
    float m_48B4;                       // +0x48B4
    float m_48B8;                       // +0x48B8
    dword m_48BC;                       // +0x48BC
    dword m_48C0;                       // +0x48C0
    SHIP_COORD * m_coordinator;         // +0x48C4
    byte  m_48C8;                       // +0x48C8
    byte  m_48C9;                       // +0x48C9
    byte  m_pad_48CA[2];                // +0x48CA .. +0x48CB
    dword m_48CC;                       // +0x48CC
    char  m_formatBuffer[0x204];        // +0x48D0 .. +0x4AD3
    SHIP_ENTRY * m_entries;             // +0x4AD4
    int   m_entryCount;                 // +0x4AD8
    int   m_4ADC;                       // +0x4ADC
    SHIP_IDF m_idf;                     // +0x4AE0 .. +0x26D9F
    dword m_26DA0;                      // +0x26DA0
    float m_waveSamples[20];            // +0x26DA4 .. +0x26DF3
    float m_26DF4;                      // +0x26DF4
    float m_26DF8;                      // +0x26DF8
    float m_26DFC;                      // +0x26DFC
    VAPI * m_api;                   // +0x26E00
    SHIP_SERVICE2 * m_service2;         // +0x26E04
    SHIP_SERVICE3 * m_service3;         // +0x26E08
    SHIP_CONTROLS * m_controls;         // +0x26E0C
    dword m_26E10;                      // +0x26E10
    dword m_26E14;                      // +0x26E14
    dword m_26E18;                      // +0x26E18
    int   m_modelId;                    // +0x26E1C
    dword m_tailIds[32];                // +0x26E20 .. +0x26E9F
};

__declspec(dllexport) Entity * CreateEntity(char * name);

// ---------------------------------------------------------------------------
// Data globals (defined in 0_data.cpp).
// ---------------------------------------------------------------------------
#include "SHIP_data.h"

extern LOG * dword_1001E984;
extern int dword_1001E834;
extern char byte_1001E734[256];
extern char byte_1001E990[4];
extern char byte_1001E994[4];
extern char unk_1001E998[4];
extern float flt_1001E844[16];
extern char byte_1001E99C[4];
extern char byte_1001E9A0[4];
extern char aDefExt[5];
extern char aFormatL1001D334[4];
extern char byte_1001D330;
extern char Default[12];

#endif
