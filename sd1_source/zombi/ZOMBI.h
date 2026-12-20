#ifndef _ZOMBI_H_
#define _ZOMBI_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "d_types.h"
#include "vec3.h"
#include "idf.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

class ZOMBI_SERVICE
{
public:
    virtual ~ZOMBI_SERVICE();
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
    virtual dword v13(char *name);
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
    virtual dword v26(dword id);
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual float v32(float *start, float *end, void *hitId, void *hitFlag, void *hitParam, float *out, dword flag,
                      void *filterList);
};

// An engine entity/model looked up through VAPI::v40.
struct ZOMBI_ENTITY_OBJ
{
    byte pad_000[4];     // +0x000
    dword m_id;          // +0x004 object id
    byte pad_008[4];     // +0x008 .. +0x00B
    dword m_flags;       // +0x00C
    dword m_handle;      // +0x010 (engine handle)
    byte pad_014[0xA0];  // +0x014 .. +0x0B3
    float m_origin[3];   // +0x0B4 .. +0x0BF collision probe origin
    byte pad_0C0[0x50];  // +0x0C0 .. +0x10F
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

// A small scene object returned by VAPI::v75: position and angle.
struct ZOMBI_SCENE_OBJ
{
    byte pad_00[0x18];  // +0x00 .. +0x17
    float x;            // +0x18
    float y;            // +0x1C
    float z;            // +0x20
    float unk_24;       // +0x24
    float angle;        // +0x28
};

// A land_sector object looked up through VAPI::v40.
struct ZOMBI_LAND_SECTOR
{
    byte pad_0000[0x5228];  // +0x0000 .. +0x5227
    dword m_collisionId;    // +0x5228 collision filter id
};

union ZOMBI_VALUE
{
    dword w;
    float f;
};

struct ZOMBI_SEGMENT
{
    byte pad_00[0x20];  // +0x00 .. +0x1F
    dword m_flags;      // +0x20
    char m_name[4];     // +0x24 .. +0x27
};

// One record of the control table returned by event 0xBD4 (unused by this
// module's own code but kept for layout parity with the shared v1 frame).
struct ZOMBI_CONTROL_ENTRY
{
    dword unk_00;    // +0x00
    byte pad_04[8];  // +0x04 .. +0x0B
    dword unk_0C;    // +0x0C
    dword unk_10;    // +0x10
};

class ZOMBI_IDF
{
public:
    ZOMBI_IDF();
    virtual ~ZOMBI_IDF();
    virtual BOOL Open(const char *filename);

    void Close();
    BOOL LoadIndex();
    BOOL ReadHeader();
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

// Shared v1 entity base (11 virtual slots: Entity's nine + two setters).
class ZOMBI_BASE : public Entity
{
public:
    ZOMBI_BASE();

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
    byte pad_0C4[0x40];  // +0x0C4 .. +0x103
    dword unk_104[3];    // +0x104 .. +0x10F
    byte pad_110[0x30];  // +0x110 .. +0x13F
    float m_value[6];    // +0x140 .. +0x157
};

// Intermediate base class: same vtable as ZOMBI_BASE, adds the cached model
// position, angle and path point fields at +0x158..+0x16B.
class ZOMBI_CORE : public ZOMBI_BASE
{
public:
    float m_cachedX;          // +0x158
    float m_cachedZ;          // +0x15C
    float m_cachedAngle;      // +0x160
    dword m_cachedPathPoint;  // +0x164
    dword unk_168;  // +0x168
};

struct ZOMBI_ACTION
{
    char name[0x18];   // +0x00 .. +0x17
    int start_action;  // +0x18
    int end_action;    // +0x1C
    int unk_20;        // +0x20
    int speed;         // +0x24
};

struct ZOMBI_ACTION_AREA
{
    ZOMBI_ACTION actions[39];  // +0x224C8 .. (first 35 records used)
};

class ZOMBI : public ZOMBI_CORE
{
public:
    ZOMBI();
    virtual ~ZOMBI();

    virtual dword Init(void *api);
    virtual dword f2(dword delta);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta, dword viewIndex);
    virtual dword ProcessMessage(dword msg, dword wParam, dword lParam);
    virtual dword ProcessMessage(LPBYTE pData);

    int CheckPathPoint();
    int ScanZombies();
    int ScanMen();
    BOOL IsFacing(int id);
    int AvoidCollisions();
    int SelectPathPoint();
    void UpdateAI(dword delta);
    void SetRingActions(int action1, int action2, int action3, int action4);
    void LoadActions(const char *filename);
    void LoadSounds(const char *name);
    void AddTrajectoryPoint(float x, float z);

    ZOMBI_IDF m_idf;       // +0x016C .. +0x2242B
    dword unk_2242C;       // +0x2242C
    dword unk_22430;       // +0x22430
    byte pad_22434[0x1C];  // +0x22434 .. +0x2244F

    VAPI *m_api;                 // +0x22450
    ZOMBI_SERVICE *m_meshService;  // +0x22454
    dword m_accumulatedTime;       // +0x22458
    dword m_modelId;             // +0x2245C
    dword m_modelHandle;         // +0x22460
    dword unk_22464;             // +0x22464
    dword m_actionEnd;           // +0x22468
    dword unk_2246C;             // +0x2246C
    dword unk_22470;             // +0x22470
    float m_frame;               // +0x22474
    byte pad_22478[4];           // +0x22478 .. +0x2247B
    ZOMBI_ENTITY_OBJ *m_model;   // +0x2247C
    byte pad_22480[0x0C];        // +0x22480 .. +0x2248B
    dword m_segmentPoints;       // +0x2248C
    dword m_segmentOther;        // +0x22490
    ZOMBI_SEGMENT *m_sab1[2];    // +0x22494 .. +0x2249B
    ZOMBI_SEGMENT *m_sab2[2];    // +0x2249C .. +0x224A3
    dword m_sab1Count;           // +0x224A4
    dword m_sab2Count;           // +0x224A8
    ZOMBI_SERVICE *m_soundService;  // +0x224AC
    byte pad_224B0[0x0C];        // +0x224B0 .. +0x224BB
    dword unk_224BC;             // +0x224BC
    byte pad_224C0[8];           // +0x224C0 .. +0x224C7
    ZOMBI_ACTION m_actions[39];  // +0x224C8 .. +0x22ADF
    byte pad_22AE0[0x1B8];       // +0x22AE0 .. +0x22C97

    dword m_actionRing[17];  // +0x22C98 .. +0x22CDB
    char m_actionRingIndex;  // +0x22CDC
    byte pad_22CDD[7];     // +0x22CDD .. +0x22CE3
    dword unk_22CE4;       // +0x22CE4
    dword unk_22CE8;       // +0x22CE8
    dword unk_22CEC;       // +0x22CEC
    dword m_turnRight;     // +0x22CF0
    dword m_turnLeft;      // +0x22CF4
    dword unk_22CF8;       // +0x22CF8
    dword unk_22CFC;       // +0x22CFC
    dword unk_22D00;       // +0x22D00
    dword unk_22D04;       // +0x22D04
    dword unk_22D08;       // +0x22D08
    dword unk_22D0C;       // +0x22D0C
    dword unk_22D10;       // +0x22D10
    dword unk_22D14;       // +0x22D14
    byte pad_22D18[0x0C];  // +0x22D18 .. +0x22D23
    dword m_collisionTargetId;  // +0x22D24
    byte pad_22D28[4];     // +0x22D28 .. +0x22D2B
    dword unk_22D2C;       // +0x22D2C
    byte pad_22D30[0x10];  // +0x22D30 .. +0x22D3F
    dword m_animationHandle;  // +0x22D40
    dword unk_22D44;          // +0x22D44

    union
    {
        dword m_payloadWord;  // +0x22D48
        float m_payloadFloat;
    };

    float m_moveSpeed;          // +0x22D4C
    byte pad_22D50[4];          // +0x22D50 .. +0x22D53
    byte unk_22D54;             // +0x22D54
    byte pad_22D55[0x13];       // +0x22D55 .. +0x22D67
    dword unk_22D68;            // +0x22D68
    byte unk_22D6C;             // +0x22D6C
    byte unk_22D6D;             // +0x22D6D
    byte unk_22D6E;             // +0x22D6E
    byte m_canMove;             // +0x22D6F movement flag; scratch point index during model load
    byte unk_22D70;             // +0x22D70
    byte unk_22D71;             // +0x22D71
    byte unk_22D72;             // +0x22D72
    byte unk_22D73;             // +0x22D73
    byte unk_22D74;             // +0x22D74
    byte pad_22D75[0x0B];       // +0x22D75 .. +0x22D7F
    dword unk_22D80;            // +0x22D80
    dword m_scriptMode;         // +0x22D84 0 = free AI, non-zero = scripted
    byte pad_22D88[4];          // +0x22D88 .. +0x22D8B
    dword m_screenWidth;        // +0x22D8C
    dword unk_22D90;            // +0x22D90
    byte pad_22D94[0x78];       // +0x22D94 .. +0x22E0B
    VEC3 m_hitOut;              // +0x22E0C .. +0x22E17
    float m_hitScratch;         // +0x22E18
    dword m_segmentPtr;         // +0x22E1C
    dword m_modelReady;         // +0x22E20
    byte pad_22E24[0x18];       // +0x22E24 .. +0x22E3B
    dword unk_22E3C;            // +0x22E3C
    dword m_remainingActions;   // +0x22E40
    dword m_stepTrigger;        // +0x22E44 one-shot turn and path reselect
    dword m_elapsedTime;        // +0x22E48
    byte pad_22E4C[0x0C];       // +0x22E4C .. +0x22E57
    dword unk_22E58;            // +0x22E58
    dword unk_22E5C;            // +0x22E5C
    char m_modelFileName[0x3C];  // +0x22E60 .. +0x22E9B
    VEC3 m_points[100];         // +0x22E9C .. +0x2334B
    VEC3 m_filtered[100];       // +0x2334C .. +0x237FB
    int m_filteredCount;        // +0x237FC
    dword m_pointCount;         // +0x23800
    dword m_needPathPoint;      // +0x23804
    dword m_pathPointIndex;     // +0x23808
    float m_targetX;            // +0x2380C
    float m_targetZ;            // +0x23810
    dword m_trackingEntity;     // +0x23814
    dword m_hasPointTarget;     // +0x23818
    dword m_talking;            // +0x2381C
    dword m_targetEntityId;     // +0x23820
    dword m_eventEntityId;      // +0x23824
    char m_actionsPath[0x3C];   // +0x23828 .. +0x23863
    dword unk_23864;            // +0x23864
    dword m_actionState;        // +0x23868
    dword m_attackPending;      // +0x2386C
    dword pad_23870[2];         // +0x23870 .. +0x23877
    dword m_voiceType;          // +0x23878 0 citizen, 1 devka, 3 chicken
    dword m_nearbyEntityId;     // +0x2387C
    dword unk_23880;            // +0x23880
    int m_lastPathPointIndex;   // +0x23884
    dword pad_23888;            // +0x23888
    dword unk_2388C;            // +0x2388C
    dword m_entityMode;         // +0x23890 payload mode, 0x0B skips social events
    dword m_speechHandle;       // +0x23894
    char m_soundName[0x50];     // +0x23898 .. +0x238E7
    char m_soundFileName[0x50];  // +0x238E8 .. +0x23937
    char m_sndNames[12][0x50];  // +0x23938 .. +0x23CF7
    dword m_noIdleSound;        // +0x23CF8 traktir_man/null model has no idle sound
    dword m_collisionTimer;     // +0x23CFC
    dword m_stepRemainder;      // +0x23D00
    dword m_stepPeriodOffset;   // +0x23D04 added to the 35-tick step period
    dword m_avoidDirection;     // +0x23D08 -1 reset, 1/2 man avoidance state
    float m_moveDirX;           // +0x23D0C
    float m_moveDirZ;           // +0x23D10
};

float __stdcall CalcDistance(float x1, float y1, float x2, float y2);

// Month names and the byte-identical module .data block.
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
extern int g_deadOne;

#endif
