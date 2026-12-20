#ifndef _TWN_FONTOMS_H_
#define _TWN_FONTOMS_H_

#include <windows.h>
#include <math.h>
#include "d_types.h"
#include "game_data.h"
#include "idf.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

#define TWN_FONTOMS_ACTIONS 35

// Typed cursor over the message payload starting at message->reserved.
union TWN_FONTOMS_MESSAGE_CURSOR
{
    dword *words;
    float *floats;
};

union TWN_WORD_FLOAT
{
    dword word;
    float value;
};

// A three-float direction/position helper. The module uses plain CVECTOR
// storage for its trace points and for the effect-service position argument.
struct TWN_VECTOR
{
    float x;  // +0x00
    float y;  // +0x04
    float z;  // +0x08
};

#include "twn_idf.h"

// One entry of the 35-row animation table at +0x22428.
struct TWN_ACTION
{
    char name[24];     // +0x00
    int start_action;  // +0x18
    int end_action;    // +0x1C
    int unk_20;        // +0x20
    int speed;         // +0x24
};

// The shared 0x158-byte entity prefix (same family as CAM_TWN_BASE /
// DRUNKARD_BASE): nine Entity slots followed by SetValue/SetAllValues.
class TWN_FONTOMS_BASE : public Entity
{
public:
    TWN_FONTOMS_BASE();

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5);

    dword m_id;          // +0x004
    dword unk_08;        // +0x008
    dword m_flags;       // +0x00C
    long m_handle;       // +0x010
    dword unk_14;        // +0x014
    dword unk_18;        // +0x018
    byte pad_01C[0x0C];  // +0x01C .. +0x027
    dword unk_28;        // +0x028
    byte pad_02C[0x08];  // +0x02C .. +0x033
    dword unk_34;        // +0x034
    byte pad_038[0x08];  // +0x038 .. +0x03F
    dword unk_40;        // +0x040
    byte pad_044[0x0C];  // +0x044 .. +0x04F
    void *unk_50;        // +0x050
    byte pad_054[0x30];  // +0x054 .. +0x083
    float m_matrix[16];  // +0x084 .. +0x0C3
    byte pad_0C4[0x40];  // +0x0C4 .. +0x103
    dword unk_104[3];    // +0x104 .. +0x10F
    byte pad_110[0x30];  // +0x110 .. +0x13F

    union
    {
        struct
        {
            float x;        // +0x140
            float y;        // +0x144
            float z;        // +0x148
            float unk_14C;  // +0x14C
            float angle;    // +0x150
            float unk_154;  // +0x154
        } pos;

        float m_value[6];  // +0x140 .. +0x157
    };
};

// Context-2 service object returned through VAPI::v59(VAPI::v50(2)).
class TWN_SERVICE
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
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual float v19(dword handle, float *boundsA, float *boundsB);               // +0x4C
    virtual long v20(dword handle);                                                // +0x50
    virtual void *v21(void *points, void *other, dword handle, dword groupIndex);  // +0x54
    virtual void s22();                                                            // +0x58
    virtual float v23(dword handle, float value);                                  // +0x5C
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual float v32(float *start, float *end, void *hitId, void *hitFlag, void *hitParam, float *out, dword flags,
                      void *filterList);  // +0x80
};

// Context-3 effect service object returned through VAPI::v59(VAPI::v50(3)).
class TWN_SERVICE3
{
public:
    virtual void v00();
    virtual void v01(char *name, float *pos);
};

// The model/entity object returned by VAPI::v40.

class TWN_FONTOMS : public TWN_FONTOMS_BASE
{
public:
    TWN_FONTOMS();
    virtual ~TWN_FONTOMS();

    virtual dword Init(void *api);
    virtual dword f2(dword delta);
    virtual dword Execute(dword delta);
    virtual dword ProcessMessage(dword, dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);

    int CheckZombi();
    int CheckMan();
    int CheckTrace();
    void UpdateDirection(dword);
    void SetQueue(int action1, int action2, int action3, int action4);
    void LoadActions(const char *filename);

    TWN_IDF m_file;                             // +0x158 .. +0x22417
    VAPI *m_api;                                // +0x22418
    TWN_SERVICE *m_service;                     // +0x2241C
    GAME_TARGET *m_target;                      // +0x22420
    TWN_SERVICE3 *m_service3;                   // +0x22424
    TWN_ACTION m_actions[TWN_FONTOMS_ACTIONS];  // +0x22428 .. +0x2299F
    dword m_accum;                              // +0x229A0
    dword m_animHandle;                         // +0x229A4
    dword m_frame;                              // +0x229A8
    dword m_frameEnd;                           // +0x229AC
    int m_queue[15];                            // +0x229B0 .. +0x229EB
    int unk_229EC;                              // +0x229EC
    char m_slot;                                // +0x229F0
    byte pad_229F1[7];                          // +0x229F1 .. +0x229F7
    dword m_contextId;                          // +0x229F8
    byte pad_229FC[4];                          // +0x229FC .. +0x229FF
    TWN_VECTOR m_tracePoints[6];                // +0x22A00 .. +0x22A47
    byte pad_22A48[0x30];                       // +0x22A48 .. +0x22A77
    float m_traceOut[3];                        // +0x22A78 .. +0x22A83
    dword m_targetId;                           // +0x22A84
    dword m_flag;                               // +0x22A88
    byte pad_22A8C[8];                          // +0x22A8C .. +0x22A93
    dword m_active;                             // +0x22A94
    dword m_activeAnim;                         // +0x22A98
    float m_speed;                              // +0x22A9C
    int m_direction;                            // +0x22AA0
    int m_timer;                                // +0x22AA4
};

float __stdcall TwnDist(float x1, float y1, float x2, float y2);

#endif
