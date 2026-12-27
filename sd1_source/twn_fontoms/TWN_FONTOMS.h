#ifndef _TWN_FONTOMS_H_
#define _TWN_FONTOMS_H_

#include <windows.h>
#include <math.h>
#include "d_types.h"
#include "cvector.h"
#include "game_data.h"
#include "idf_reader.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

#define TWN_FONTOMS_ACTIONS 35

// Typed cursor over the message payload starting at message->reserved.
union TWN_WORD_FLOAT
{
    dword word;
    float value;
};

// A three-float direction/position helper. The module uses plain CVECTOR
// storage for its trace points and for the effect-service position argument.

#include "idf_reader.h"

// One entry of the 35-row animation table at +0x22428.
struct TWN_ACTION
{
    char name[24];     // +0x00
    int start_action;  // +0x18
    int end_action;    // +0x1C
    int unk_20;        // +0x20
    int speed;         // +0x24
};

// The shared 0x158-byte entity prefix (same family as the shared
// GAME_ENTITY base): nine Entity slots followed by SetValue/SetAllValues.

// The model/entity object returned by VAPI::v40.

class TWN_FONTOMS : public GAME_ENTITY
{
public:
    TWN_FONTOMS();
    virtual ~TWN_FONTOMS();

    virtual BOOL Init(void *api);
    virtual dword f2(dword delta);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(dword, dword, dword);
    virtual long ProcessMessage(LPBYTE pData);

    int CheckZombi();
    int CheckMan();
    int CheckTrace();
    void UpdateDirection(dword);
    void SetQueue(int action1, int action2, int action3, int action4);
    void LoadActions(const char *filename);

    IDF m_file;                                 // +0x158 .. +0x22417
    VAPI *m_api;                                // +0x22418
    SERVICE *m_meshService;                     // +0x2241C
    GAME_TARGET *m_target;                      // +0x22420
    SOUND_API *m_soundService;                  // +0x22424
    TWN_ACTION m_actions[TWN_FONTOMS_ACTIONS];  // +0x22428 .. +0x2299F
    dword m_accum;                              // +0x229A0
    dword m_animHandle;                         // +0x229A4
    dword m_frame;                              // +0x229A8
    dword m_frameEnd;                           // +0x229AC

    union
    {
        dword m_queue[17];  // +0x229B0 .. +0x229F3 (indices 0..14 used)

        struct
        {
            int m_queueStorage[16];  // +0x229B0 .. +0x229EF
            char m_slot;             // +0x229F0
            byte pad_229F1[3];       // +0x229F1 .. +0x229F3
        };
    };

    byte pad_229F4[4];                          // +0x229F4 .. +0x229F7
    dword m_contextId;                          // +0x229F8
    byte pad_229FC[4];                          // +0x229FC .. +0x229FF
    CVECTOR m_tracePoints[6];                   // +0x22A00 .. +0x22A47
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
