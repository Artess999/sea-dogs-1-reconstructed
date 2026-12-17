#ifndef _MAN_H_
#define _MAN_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"

// ---------------------------------------------------------------------------
// Engine interface (the v1 VAPI layout, only the slots MAN calls typed).
// ---------------------------------------------------------------------------
class MAN_API
{
public:
    virtual ~MAN_API();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual dword v06(dword flag, void * value);
    virtual void v07();
    virtual void v08(dword handle);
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
    virtual void v29(void * out);
    virtual void v30();
    virtual void * v31();
    virtual void v32();
    virtual void v33(float alpha, void * out);
    virtual void v34();
    virtual dword v35(char * name, dword a, dword b);
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void * v40(dword id);
    virtual void v41();
    virtual dword v42(char * name, char * a);
    virtual dword v43();
    virtual void v44();
    virtual void v45();
    virtual void * v46(dword cmd, dword a, dword b, char * fmt, ...);
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void * v50(dword kind);
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void * v59(void * source);
    virtual void * v60(void * a);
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
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78(void * point);
};

class MAN_SERVICE
{
public:
    virtual ~MAN_SERVICE();
    virtual dword v01(char * name, float * pos, dword flag);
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
    virtual double v19(dword handle, float * a, float * b);
    virtual long v20(dword handle);
    virtual void * v21(void * a, void * b, dword c, dword d);
    virtual void v22();
    virtual float v23(dword handle, float value);
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual float v32(float * a, float * b, void * c, void * d, void * e,
                      float * f, dword g, void * h);
};

// The game info object returned by VAPI::v31; mouse inversion flags at +0xA8.
struct MAN_GAME_INFO
{
    byte  pad_00[0xA8];
    dword m_flagsA8;            // +0x0A8
};

// A model/zombi entity resolved through VAPI::v40.
struct MAN_ENTITY_OBJ
{
    byte  pad_000[0x0C];        // +0x000 .. +0x00B
    dword m_flags;              // +0x00C
    dword m_handle;             // +0x010
    byte  pad_014[0xFC];        // +0x014 .. +0x10F
    float m_110[3];             // +0x110 .. +0x11B
    float m_11C[3];             // +0x11C .. +0x127
    float m_128[3];             // +0x128 .. +0x133
    float m_134;                // +0x134
    byte  pad_138[8];           // +0x138 .. +0x13F
    float x;                    // +0x140
    float y;                    // +0x144
    float z;                    // +0x148
    float unk_14C;              // +0x14C
    float angle;                // +0x150
    float unk_154;              // +0x154
};

// Segment descriptor returned by MAN_SERVICE::v21.
struct MAN_SEGMENT
{
    byte  pad_00[0x20];         // +0x00 .. +0x1F
    dword m_flags;              // +0x20
    char  m_name[4];            // +0x24 .. +0x27
};

// One record of the control table returned by event 0xBD4.
struct MAN_CONTROL_ENTRY
{
    dword m_00;                 // +0x00
    byte  pad_04[8];            // +0x04 .. +0x0B
    dword m_0C;                 // +0x0C
    dword m_10;                 // +0x10
};

class MAN_CONTROLS
{
public:
    int Find(int type, int code);

    byte pad_000[0x104];                    // +0x000 .. +0x103
    MAN_CONTROL_ENTRY m_entries[0x60];      // +0x104..
};

struct MAN_IDF_FIELD
{
    dword id;                   // +0x00
    char  name[0x40];           // +0x04 .. +0x43
    char  value[0x40];          // +0x44 .. +0x83
};

struct MAN_IDF_CACHE_ENTRY
{
    dword fieldCount;           // +0x00
    MAN_IDF_FIELD fields[32];   // +0x04 .. +0x1083
};

class MAN_IDF
{
public:
    MAN_IDF();
    virtual ~MAN_IDF();
    virtual BOOL Open(const char * filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char * FindField(int record, const char * fieldName);

    dword m_header0;                     // +0x0004
    int   m_recordCount;                 // +0x0008
    dword m_header2;                     // +0x000C
    dword m_fieldCount;                  // +0x0010
    MAN_IDF_FIELD m_fields[32];          // +0x0014 .. +0x1093
    dword m_cacheEnabled;                // +0x1094
    int   m_cacheCount;                  // +0x1098
    int   m_cacheNext;                   // +0x109C
    dword m_cacheIds[32];                // +0x10A0 .. +0x111F
    MAN_IDF_CACHE_ENTRY m_cache[32];     // +0x1120 .. +0x2219F
    HANDLE m_hFile;                      // +0x221A0
    dword m_currentRecord;               // +0x221A4
    dword unk_221A8;                     // +0x221A8
    char  m_filename[MAX_PATH];          // +0x221AC .. +0x222AF
    dword * m_offsets;                   // +0x222B0
    dword * m_keys;                      // +0x222B4
    dword unk_222B8;                     // +0x222B8
    int   m_lastFieldIndex;              // +0x222BC
};

// ---------------------------------------------------------------------------
// The shared v1 entity base (11 virtual slots: Entity's nine + two setters).
// ---------------------------------------------------------------------------
class MAN_BASE : public Entity
{
public:
    MAN_BASE();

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
    byte  pad_01C[0x24];        // +0x01C .. +0x03F
    dword m_40;                 // +0x040
    byte  pad_044[0x38];        // +0x044 .. +0x07B
    dword m_7C;                 // +0x07C
    byte  pad_080[4];           // +0x080 .. +0x083
    float m_matrix[16];         // +0x084 .. +0x0C3
    byte  pad_0C4[0x20];        // +0x0C4 .. +0x0E3
    float m_E4;                 // +0x0E4
    byte  pad_0E8[0x1C];        // +0x0E8 .. +0x103
    dword unk_104[3];           // +0x104 .. +0x10F
    byte  pad_110[0x30];        // +0x110 .. +0x13F
    float m_value[6];           // +0x140 .. +0x157
};

// Intermediate base class: same vtable as MAN_BASE, adds the cached position
// fields at +0x158..+0x16F.
class MAN_CORE : public MAN_BASE
{
public:
    float m_158;                // +0x158
    float m_15C;                // +0x15C
    float m_160;                // +0x160
    dword unk_164;              // +0x164
    MAN_GAME_INFO * m_gameInfo; // +0x168
    dword unk_16C;              // +0x16C
};

struct MAN_ACTION
{
    char  name[0x18];           // +0x00 .. +0x17
    int   start_action;         // +0x18
    int   end_action;           // +0x1C
    int   unk_20;               // +0x20
    int   speed;                // +0x24
};

union MAN_PAYLOAD_CURSOR
{
    dword * words;
    char *  bytes;
    float * floats;
};

union MAN_VALUE
{
    dword w;
    float f;
};

class MAN : public MAN_CORE
{
public:
    MAN();
    virtual ~MAN() {}

    virtual dword Init(void * api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta);
    virtual dword f5(dword msg, dword wParam, dword lParam);
    virtual dword ProcessMessage(MESSAGE * message);

    void Update(int delta);
    void CheckCollision();
    void LoadActions(const char * filename);
    void LoadSnd(const char * name);

    MAN_IDF m_idf;              // +0x0170 .. +0x2242F

    dword m_22430;              // +0x22430
    dword m_22434;              // +0x22434
    byte  pad_22438[0x24];      // +0x22438 .. +0x2245B
    MAN_API * m_api;            // +0x2245C
    MAN_SERVICE * m_service2;   // +0x22460
    dword m_22464;              // +0x22464
    dword m_modelId;            // +0x22468
    dword m_2246C;              // +0x2246C
    dword m_22470;              // +0x22470
    dword m_actionId;           // +0x22474
    dword m_actionEnd;          // +0x22478
    dword m_2247C;              // +0x2247C
    dword m_22480;              // +0x22480
    dword unk_22484;            // +0x22484
    MAN_ENTITY_OBJ * m_model;   // +0x22488
    byte  pad_2248C[0x10];      // +0x2248C .. +0x2249B
    dword m_2249C;              // +0x2249C
    dword m_224A0;              // +0x224A0
    MAN_SEGMENT * m_sab1[2];    // +0x224A4 .. +0x224AB
    MAN_SEGMENT * m_sab2[2];    // +0x224AC .. +0x224B3
    float m_224B4;              // +0x224B4
    float m_224B8;              // +0x224B8
    float m_224BC;              // +0x224BC
    float m_224C0;              // +0x224C0
    float m_224C4;              // +0x224C4
    float m_224C8;              // +0x224C8
    MAN_SERVICE * m_service3;   // +0x224CC
    byte  pad_224D0[0x0C];      // +0x224D0 .. +0x224DB
    dword m_224DC;              // +0x224DC
    byte  pad_224E0[8];         // +0x224E0 .. +0x224E7
    MAN_ACTION m_actions[39];   // +0x224E8 .. +0x22AFF
    byte  pad_22B00[0xC8];      // +0x22B00 .. +0x22BC7
    dword m_ring[17];           // +0x22BC8 .. +0x22C0B
    char  m_currentIndex;       // +0x22C0C
    byte  pad_22C0D[7];         // +0x22C0D .. +0x22C13
    dword m_22C14;              // +0x22C14
    dword m_22C18;              // +0x22C18
    dword m_22C1C;              // +0x22C1C
    dword m_22C20;              // +0x22C20
    dword m_22C24;              // +0x22C24
    dword m_22C28;              // +0x22C28
    dword m_22C2C;              // +0x22C2C
    dword m_22C30;              // +0x22C30
    dword m_22C34;              // +0x22C34
    dword m_22C38;              // +0x22C38
    dword m_22C3C;              // +0x22C3C
    dword m_22C40;              // +0x22C40
    dword m_22C44;              // +0x22C44
    byte  pad_22C48[0x0C];      // +0x22C48 .. +0x22C53
    dword m_22C54;              // +0x22C54
    dword m_22C58;              // +0x22C58
    dword m_22C5C;              // +0x22C5C
    byte  pad_22C60[0x10];      // +0x22C60 .. +0x22C6F
    dword m_22C70;              // +0x22C70
    dword m_22C74;              // +0x22C74
    MAN_VALUE m_22C78;          // +0x22C78
    float m_22C7C;              // +0x22C7C
    dword m_22C80;              // +0x22C80
    char  m_22C84;              // +0x22C84
    byte  pad_22C85[3];         // +0x22C85 .. +0x22C87
    dword m_22C88;              // +0x22C88
    byte  pad_22C8C[0x0C];      // +0x22C8C .. +0x22C97
    dword m_22C98;              // +0x22C98
    byte  m_22C9C;              // +0x22C9C
    char  m_22C9D;              // +0x22C9D
    byte  m_22C9E;              // +0x22C9E
    byte  m_22C9F;              // +0x22C9F
    byte  m_22CA0;              // +0x22CA0
    byte  m_22CA1;              // +0x22CA1
    byte  m_22CA2;              // +0x22CA2
    byte  m_22CA3;              // +0x22CA3
    byte  m_22CA4;              // +0x22CA4
    byte  pad_22CA5[0x0B];      // +0x22CA5 .. +0x22CAF
    dword m_22CB0;              // +0x22CB0
    dword m_22CB4;              // +0x22CB4
    dword m_22CB8;              // +0x22CB8
    dword m_22CBC;              // +0x22CBC
    dword m_22CC0;              // +0x22CC0
    dword m_22CC4;              // +0x22CC4 (screen width)
    dword m_22CC8;              // +0x22CC8 (screen height)
    float m_positions[21];      // +0x22CCC .. +0x22D1C
    byte  pad_22D20[0x30];      // +0x22D20 .. +0x22D4F
    float m_22D50[3];           // +0x22D50 .. +0x22D5B
    float m_22D5C;              // +0x22D5C
    MAN_SEGMENT * m_22D60;      // +0x22D60
    dword m_22D64;              // +0x22D64
    byte  pad_22D68[0x18];      // +0x22D68 .. +0x22D7F
    dword m_22D80;              // +0x22D80
    dword m_22D84;              // +0x22D84
    dword m_22D88;              // +0x22D88
    dword m_22D8C;              // +0x22D8C
    byte  pad_22D90[0x0C];      // +0x22D90 .. +0x22D9B
    dword m_22D9C;              // +0x22D9C
    dword m_22DA0;              // +0x22DA0
    char  m_buf_22DA4[0x50];    // +0x22DA4 .. +0x22DF3
    char  m_buf_22DF4[0x50];    // +0x22DF4 .. +0x22E43
    dword m_sab1Count;          // +0x22E44
    dword m_sab2Count;          // +0x22E48
    dword m_22E4C;              // +0x22E4C
    dword m_22E50;              // +0x22E50
    float m_22E54;              // +0x22E54
    float m_22E58;              // +0x22E58
    dword m_22E5C[8];           // +0x22E5C .. +0x22E7B
    dword m_22E7C;              // +0x22E7C
    dword m_22E80;              // +0x22E80
    dword m_22E84;              // +0x22E84
    byte  pad_22E88[4];         // +0x22E88 .. +0x22E8B
    dword m_22E8C;              // +0x22E8C
    float m_22E90;              // +0x22E90
    dword m_22E94;              // +0x22E94
    dword m_22E98;              // +0x22E98
    char  m_path_22E9C[0x34];   // +0x22E9C .. +0x22ECF
    dword m_22ED0;              // +0x22ED0
    dword m_22ED4;              // +0x22ED4
    byte  pad_22ED8[8];         // +0x22ED8 .. +0x22EDF
    dword m_22EE0;              // +0x22EE0
    dword m_22EE4;              // +0x22EE4
    float m_22EE8;              // +0x22EE8
    dword m_22EEC;              // +0x22EEC
    float m_22EF0;              // +0x22EF0
    float m_22EF4;              // +0x22EF4
    float m_22EF8;              // +0x22EF8
    dword m_22EFC;              // +0x22EFC
    dword m_22F00;              // +0x22F00
    dword m_22F04;              // +0x22F04
    byte  pad_22F08[0x14];      // +0x22F08 .. +0x22F1B
    char  m_buf_22F1C[0x50];    // +0x22F1C .. +0x22F6B
    char  m_sndNames[12][0x50]; // +0x22F6C .. +0x2332B
    dword m_2332C;              // +0x2332C
    float m_23330;              // +0x23330
    MAN_CONTROLS * m_controls;  // +0x23334
    MAN_API * m_extra;          // +0x23338
};

// ---------------------------------------------------------------------------
// Module constants (.rdata) in reference order.
// ---------------------------------------------------------------------------
extern const float  g_pi;           // 0x1000c170
extern const float  g_f_063;        // 0x1000c174 0.062831856
extern const float  g_f_neg01;      // 0x1000c178 -0.1
extern const float  g_f_01;         // 0x1000c17c 0.1
extern const float  g_f_zero;       // 0x1000c180 0.0
extern const float  g_f_00015;      // 0x1000c184 0.0015
extern const double g_d_zero;       // 0x1000c188 0.0
extern const float  g_f_100;        // 0x1000c190 100.0
extern const float  g_f_05236;      // 0x1000c194 0.52359879
extern const float  g_f_pi2;        // 0x1000c198 1.5707964
extern const float  g_f_03;         // 0x1000c19c 0.3
extern const float  g_f_20944;      // 0x1000c1a0 2.0943952
extern const double g_d_0091;       // 0x1000c1a8 0.091
extern const double g_d_025;        // 0x1000c1b0 0.25
extern const float  g_f_042;        // 0x1000c1b8 0.42
extern const float  g_f_005236;     // 0x1000c1bc 0.052359879
extern const float  g_f_0395;       // 0x1000c1c0 0.395
extern const float  g_f_0375;       // 0x1000c1c4 0.375
extern const float  g_f_06;         // 0x1000c1c8 0.6
extern const double g_d_05;         // 0x1000c1d0 0.5
extern const float  g_f_05;         // 0x1000c1d8 0.5
extern const float  g_f_1;          // 0x1000c1dc 1.0
extern const double g_d_0395;       // 0x1000c1e0 0.395
extern const float  g_f_07854;      // 0x1000c1e8 0.78539819
extern const double g_d_0375;       // 0x1000c1f0 0.375
extern const double g_d_0275;       // 0x1000c1f8 0.275
extern const double g_d_0285;       // 0x1000c200 0.285
extern const float  g_f_2;          // 0x1000c208 2.0
extern const float  g_f_007854;     // 0x1000c20c 0.078539819
extern const float  g_f_00012;      // 0x1000c210 0.0012
extern const float  g_f_00005;      // 0x1000c214 0.0005
extern const float  g_f_0001;       // 0x1000c218 0.001
extern const float  g_f_00001;      // 0x1000c21c 0.0001

// ---------------------------------------------------------------------------
// Dead controls strings and month names (.data globals).
extern char g_s_controlsIni[26];
extern char g_s_controlFmt[10];
extern char g_s_controls[9];
extern char g_s_controlLayout[15];
extern int  g_deadControlCount;
extern char * g_months[12];
extern char g_month_jan[8];
extern char g_month_feb[9];
extern char g_month_mar[6];
extern char g_month_apr[6];
extern char g_month_may[4];
extern char g_month_jun[5];
extern char g_month_jul[5];
extern char g_month_aug[7];
extern char g_month_sep[10];
extern char g_month_oct[8];
extern char g_month_nov[9];
extern char g_month_dec[9];
extern char g_dateFormat[17];

#endif
