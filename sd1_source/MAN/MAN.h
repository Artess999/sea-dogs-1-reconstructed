#ifndef _MAN_H_
#define _MAN_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "d_types.h"
#include "idf.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

class MAN_SERVICE
{
public:
    virtual ~MAN_SERVICE();
    virtual dword v01(char *name, float *pos, dword flag);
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
    virtual double v19(dword handle, float *boundsA, float *boundsB);
    virtual long v20(dword handle);
    virtual void *v21(void *points, void *other, dword handle, dword groupIndex);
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
    virtual float v32(float *start, float *end, void *hitId, void *hitFlag, void *hitParam, float *out, dword flag,
                      void *filterList);
};

// The game info object returned by VAPI::v31; mouse inversion flags at +0xA8.
struct MAN_GAME_INFO
{
    byte pad_00[0xA8];
    dword m_mouseInvertFlags;  // +0x0A8
};

// A model/zombi entity resolved through VAPI::v40.
struct MAN_ENTITY_OBJ
{
    byte pad_000[0x0C];  // +0x000 .. +0x00B
    dword m_flags;       // +0x00C
    dword m_handle;      // +0x010
    byte pad_014[0xFC];  // +0x014 .. +0x10F
    float unk_110[3];    // +0x110 .. +0x11B
    float unk_11C[3];    // +0x11C .. +0x127
    float unk_128[3];    // +0x128 .. +0x133
    float unk_134;       // +0x134
    byte pad_138[8];     // +0x138 .. +0x13F
    float x;             // +0x140
    float y;             // +0x144
    float z;             // +0x148
    float unk_14C;       // +0x14C
    float angle;         // +0x150
    float unk_154;       // +0x154
};

// Segment descriptor returned by MAN_SERVICE::v21.
struct MAN_SEGMENT
{
    byte pad_00[0x20];  // +0x00 .. +0x1F
    dword m_flags;      // +0x20
    char m_name[4];     // +0x24 .. +0x27
};

// One record of the control table returned by event 0xBD4.
struct MAN_CONTROL_ENTRY
{
    dword m_type;     // +0x00 control type
    byte pad_04[8];   // +0x04 .. +0x0B
    dword m_code;     // +0x0C primary binding code
    dword m_altCode;  // +0x10 alternate binding code
};

class MAN_CONTROLS
{
public:
    int Find(int type, int code);

    byte pad_000[0x104];                // +0x000 .. +0x103
    MAN_CONTROL_ENTRY m_entries[0x60];  // +0x104..
};

class MAN_IDF
{
public:
    MAN_IDF();
    virtual ~MAN_IDF();
    virtual BOOL Open(const char *filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char *FindField(int record, const char *fieldName);

    dword m_header0;              // +0x0004
    int m_recordCount;            // +0x0008
    dword m_header2;              // +0x000C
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
    dword unk_222B8;              // +0x222B8
    int m_lastFieldIndex;         // +0x222BC
};

// ---------------------------------------------------------------------------
// The shared v1 entity base (11 virtual slots: Entity's nine + two setters).
// ---------------------------------------------------------------------------
class MAN_BASE : public Entity
{
public:
    MAN_BASE();

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta, dword viewIndex);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5);

    dword m_id;          // +0x004
    dword unk_08;        // +0x008
    dword m_flags;       // +0x00C
    long m_handle;       // +0x010
    dword unk_14;        // +0x014
    dword unk_18;        // +0x018
    byte pad_01C[0x24];  // +0x01C .. +0x03F
    dword unk_40;        // +0x040
    byte pad_044[0x38];  // +0x044 .. +0x07B
    dword unk_7C;        // +0x07C
    byte pad_080[4];     // +0x080 .. +0x083
    float m_matrix[16];  // +0x084 .. +0x0C3
    byte pad_0C4[0x20];  // +0x0C4 .. +0x0E3
    float unk_E4;        // +0x0E4
    byte pad_0E8[0x1C];  // +0x0E8 .. +0x103
    dword unk_104[3];    // +0x104 .. +0x10F
    byte pad_110[0x30];  // +0x110 .. +0x13F
    float m_value[6];    // +0x140 .. +0x157
};

// Intermediate base class: same vtable as MAN_BASE, adds the cached position
// fields at +0x158..+0x16F.
class MAN_CORE : public MAN_BASE
{
public:
    float m_cachedX;            // +0x158
    float m_cachedZ;            // +0x15C
    float m_cachedAngle;        // +0x160
    dword unk_164;              // +0x164
    MAN_GAME_INFO *m_gameInfo;  // +0x168
    dword unk_16C;              // +0x16C
};

struct MAN_ACTION
{
    char name[0x18];   // +0x00 .. +0x17
    int start_action;  // +0x18
    int end_action;    // +0x1C
    int unk_20;        // +0x20
    int speed;         // +0x24
};

union MAN_PAYLOAD_CURSOR
{
    dword *words;
    char *bytes;
    float *floats;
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

    virtual ~MAN()
    {
    }

    virtual dword Init(void *api);
    virtual dword f2(dword delta);
    virtual dword Execute(dword delta);
    virtual dword ProcessMessage(dword msg, dword wParam, dword lParam);
    virtual dword ProcessMessage(LPBYTE pData);

    void Update(int delta);
    void CheckCollision();
    void LoadActions(const char *filename);
    void LoadSnd(const char *name);

    MAN_IDF m_idf;  // +0x0170 .. +0x2242F

    dword unk_22430;            // +0x22430
    dword unk_22434;            // +0x22434
    byte pad_22438[0x24];       // +0x22438 .. +0x2245B
    VAPI *m_api;                // +0x2245C
    MAN_SERVICE *m_meshService;  // +0x22460
    dword m_accumulatedTime;     // +0x22464
    dword m_modelId;            // +0x22468
    dword m_modelHandle;        // +0x2246C
    dword unk_22470;            // +0x22470
    dword m_actionId;           // +0x22474
    dword m_actionEnd;          // +0x22478
    dword unk_2247C;            // +0x2247C
    dword unk_22480;            // +0x22480
    dword unk_22484;            // +0x22484
    MAN_ENTITY_OBJ *m_model;    // +0x22488
    byte pad_2248C[0x10];       // +0x2248C .. +0x2249B
    dword m_segmentPoints;      // +0x2249C
    dword m_segmentOther;       // +0x224A0
    MAN_SEGMENT *m_sab1[2];     // +0x224A4 .. +0x224AB
    MAN_SEGMENT *m_sab2[2];     // +0x224AC .. +0x224B3
    float m_lookDeltaX;         // +0x224B4
    float m_mouseX;             // +0x224B8
    float m_cursorX;            // +0x224BC
    float m_lookDeltaY;         // +0x224C0
    float m_mouseY;             // +0x224C4
    float m_cursorY;            // +0x224C8
    MAN_SERVICE *m_soundService;  // +0x224CC
    byte pad_224D0[0x0C];       // +0x224D0 .. +0x224DB
    dword unk_224DC;            // +0x224DC
    byte pad_224E0[8];          // +0x224E0 .. +0x224E7
    MAN_ACTION m_actions[39];   // +0x224E8 .. +0x22AFF
    byte pad_22B00[0xC8];       // +0x22B00 .. +0x22BC7
    dword m_actionRing[17];     // +0x22BC8 .. +0x22C0B
    char m_actionRingIndex;     // +0x22C0C
    byte pad_22C0D[7];          // +0x22C0D .. +0x22C13
    dword unk_22C14;            // +0x22C14
    dword unk_22C18;            // +0x22C18
    dword unk_22C1C;            // +0x22C1C
    dword m_turnRight;          // +0x22C20
    dword m_turnLeft;           // +0x22C24
    dword unk_22C28;            // +0x22C28
    dword unk_22C2C;            // +0x22C2C
    dword unk_22C30;            // +0x22C30
    dword unk_22C34;            // +0x22C34
    dword unk_22C38;            // +0x22C38
    dword unk_22C3C;            // +0x22C3C
    dword unk_22C40;            // +0x22C40
    dword unk_22C44;            // +0x22C44
    byte pad_22C48[0x0C];       // +0x22C48 .. +0x22C53
    dword m_collisionTargetId;  // +0x22C54
    dword unk_22C58;            // +0x22C58
    dword unk_22C5C;            // +0x22C5C
    byte pad_22C60[0x10];       // +0x22C60 .. +0x22C6F
    dword m_animationHandle;    // +0x22C70
    dword m_visible;            // +0x22C74
    MAN_VALUE m_payloadValue;   // +0x22C78
    float m_moveSpeed;          // +0x22C7C
    dword m_toolbarId;          // +0x22C80
    char unk_22C84;             // +0x22C84
    byte pad_22C85[3];          // +0x22C85 .. +0x22C87
    dword unk_22C88;            // +0x22C88
    byte pad_22C8C[0x0C];       // +0x22C8C .. +0x22C97
    dword unk_22C98;            // +0x22C98
    byte unk_22C9C;             // +0x22C9C
    char unk_22C9D;             // +0x22C9D
    byte unk_22C9E;             // +0x22C9E
    byte m_walkForward;         // +0x22C9F
    byte unk_22CA0;             // +0x22CA0
    byte m_walkBack;            // +0x22CA1
    byte unk_22CA2;             // +0x22CA2
    byte unk_22CA3;             // +0x22CA3
    byte unk_22CA4;             // +0x22CA4
    byte pad_22CA5[0x0B];       // +0x22CA5 .. +0x22CAF
    dword unk_22CB0;            // +0x22CB0
    dword unk_22CB4;            // +0x22CB4
    dword m_runEnabled;         // +0x22CB8
    dword m_stepRemainder;      // +0x22CBC
    dword unk_22CC0;            // +0x22CC0
    dword m_screenWidth;        // +0x22CC4 (screen width)
    dword m_screenHeight;       // +0x22CC8 (screen height)
    float m_probePositions[21];  // +0x22CCC .. +0x22D1C
    byte pad_22D20[0x30];       // +0x22D20 .. +0x22D4F
    float m_hitOut[3];          // +0x22D50 .. +0x22D5B
    float m_hitScratch;         // +0x22D5C
    MAN_SEGMENT *m_currentSegment;  // +0x22D60
    dword m_modelReady;             // +0x22D64
    byte pad_22D68[0x18];       // +0x22D68 .. +0x22D7F
    dword unk_22D80;            // +0x22D80
    dword unk_22D84;            // +0x22D84
    dword m_remainingActions;   // +0x22D88
    dword m_updateTime;         // +0x22D8C
    byte pad_22D90[0x0C];       // +0x22D90 .. +0x22D9B
    dword unk_22D9C;            // +0x22D9C
    dword unk_22DA0;            // +0x22DA0
    char m_soundFileName[0x50];  // +0x22DA4 .. +0x22DF3
    char m_modelFileName[0x50];  // +0x22DF4 .. +0x22E43
    dword m_sab1Count;          // +0x22E44
    dword m_sab2Count;          // +0x22E48
    dword m_forwardKeyDown;     // +0x22E4C
    dword m_stepPeriod;         // +0x22E50
    float unk_22E54;            // +0x22E54
    float unk_22E58;            // +0x22E58
    dword unk_22E5C[8];         // +0x22E5C .. +0x22E7B
    dword m_avoidTurnLeft;      // +0x22E7C
    dword m_avoidTurnRight;     // +0x22E80
    dword m_blockedByZombie;    // +0x22E84
    byte pad_22E88[4];          // +0x22E88 .. +0x22E8B
    dword m_zombieInFront;      // +0x22E8C
    float m_angleOffset;        // +0x22E90
    dword m_controlsLocked;     // +0x22E94
    dword m_scriptedRotation;   // +0x22E98
    char m_actionsPath[0x34];   // +0x22E9C .. +0x22ECF
    dword m_rotateLeftKey;      // +0x22ED0
    dword m_rotateRightKey;     // +0x22ED4
    byte pad_22ED8[8];          // +0x22ED8 .. +0x22EDF
    dword m_autoTurnLeft;       // +0x22EE0
    dword m_isFakel2;           // +0x22EE4
    float m_rotationStartAngle;  // +0x22EE8
    dword m_rotationTarget;      // +0x22EEC
    float m_rotationStep;        // +0x22EF0
    float unk_22EF4;             // +0x22EF4
    float unk_22EF8;             // +0x22EF8
    dword m_stepDelay;           // +0x22EFC
    dword m_walkBackLatched;     // +0x22F00
    dword m_idleTime;            // +0x22F04
    byte pad_22F08[0x14];       // +0x22F08 .. +0x22F1B
    char m_soundName[0x50];     // +0x22F1C .. +0x22F6B
    char m_sndNames[12][0x50];  // +0x22F6C .. +0x2332B
    dword m_collisionBlocked;   // +0x2332C
    float m_lastLookDelta;      // +0x23330
    MAN_CONTROLS *m_controls;   // +0x23334
    VAPI *m_extra;              // +0x23338
};

// ---------------------------------------------------------------------------
// Dead controls strings and month names (.data globals).
extern char g_s_controlsIni[26];
extern char g_s_controlFmt[10];
extern char g_s_controls[9];
extern char g_s_controlLayout[15];
extern int g_deadControlCount;
extern char *g_months[12];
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
