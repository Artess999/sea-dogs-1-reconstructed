#ifndef _CAMERA_FOLLOW_H_
#define _CAMERA_FOLLOW_H_

#include "engine_config.h"
#include <math.h>
#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "engine_views.h"
#include "coordinator.h"
#include "log.h"
#include "face.h"
#include "ui_globals.h"

// The game's three-float vector.

struct CAMERA_MESH_INFO
{
    byte unk_00[0x0C];  // +0x00 .. +0x0B
    int triangleCount;  // +0x0C
};

// One 8-byte result from the context-2 geometry query: entity id and packed
// (triangle index | part << 16).
struct CAMERA_MESH_ENTRY
{
    dword entityId;    // +0x00
    dword packedInfo;  // +0x04
};

struct CAMERA_OWNER
{
    byte pad_000[0x1C4];  // +0x000 .. +0x1C3
    dword state;          // +0x1C4
};

// An engine entity returned by VAPI::v40.
struct CAMERA_ENTITY
{
    void **vptr;          // +0x00
    byte pad_004[4];      // +0x04
    dword entityId;       // +0x08
    byte pad_00C[4];      // +0x0C
    dword meshHandle;     // +0x10
    byte pad_014[0x3C];   // +0x14 .. +0x4F
    CAMERA_OWNER *owner;  // +0x50
    byte pad_054[0x30];   // +0x54 .. +0x83
    float matrix[16];     // +0x84 .. +0xC3
    byte pad_0C4[0x44];   // +0xC4 .. +0x107
    float unk_108;        // +0x108
    byte pad_10C[0x28];   // +0x10C .. +0x133
    float radius;         // +0x134
    byte pad_138[8];      // +0x138 .. +0x13F
    float pos[3];         // +0x140 .. +0x14B
    float pitch;          // +0x14C
    float yaw;            // +0x150
    float roll;           // +0x154
};

// The camera view object returned by VAPI::v75.
struct CAMERA_VIEW
{
    byte pad_000[0x18];  // +0x00 .. +0x17
    CVECTOR pos;         // +0x18 .. +0x23
    float pitch;         // +0x24
    float yaw;           // +0x28
    float roll;          // +0x2C
};

// The 0x64-byte view descriptor passed to VAPI::v71.
struct CAMERA_VIEW_DESC
{
    dword mode;        // +0x00
    dword pad04;       // +0x04
    dword handle;      // +0x08
    dword flag;        // +0x0C
    float scale;       // +0x10
    byte pad14[0x50];  // +0x14 .. +0x63
};

// The sea object reached through v40("sea"); slot 11 (+0x2C) is WaveHeight.

// One 4-byte message payload word.
union CAMERA_FOLLOW_WORD
{
    dword d;
    float f;
};

// Payload overlay for the message types this module handles. The payload
// starts at MESSAGE::reserved (+0x10).
struct CAMERA_FOLLOW_MESSAGE
{
    MESSAGE_HEAD head;             // +0x00
    CAMERA_FOLLOW_WORD params[1];  // +0x10
};


extern char g_strGeometryError[];
extern const char g_funcMoveName[];
extern const char g_funcTraceName[];

class Camera : public GAME_ENTITY
{
public:
    virtual ~Camera()
    {
        m_api->SetWatcher(0, m_id, 0);
    }

    virtual BOOL Init(void *apiPtr);
    virtual long Execute(dword time);
    virtual long ProcessMessage(dword Msg, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pData);

    CVECTOR Move(CVECTOR prev_pos, CVECTOR pos);
    float trace(long geoid, Vertex3DF **_vrt, Triangle3DF **_trg, CVECTOR *pos);

    ENGINE_CONFIG *m_gameInfo;         // +0x158
    float m_mouseSensitivity;          // +0x15C
    long m_targetId;                   // +0x160
    long m_lastTargetId;               // +0x164
    long m_lookTargetId;               // +0x168
    float m_viewDistance;              // +0x16C
    dword m_targetIds[16];             // +0x170 .. +0x1AF
    byte m_controlsEnabled;            // +0x1B0
    byte m_lookMode;                   // +0x1B1
    byte m_yawFollowTarget;            // +0x1B2
    byte pad_1B3;                      // +0x1B3
    float m_distanceBias;              // +0x1B4
    CVECTOR m_savedLookPos;            // +0x1B8 .. +0x1C3
    CVECTOR m_currentPos;              // +0x1C4 .. +0x1CF
    long m_targetMarkerId;             // +0x1D0
    float m_heightOffset;              // +0x1D4
    float m_viewScale;                 // +0x1D8
    byte m_moveForward;                // +0x1DC
    byte m_moveBackward;               // +0x1DD
    byte pad_1DE[2];                   // +0x1DE .. +0x1DF
    dword m_controlFlags;              // +0x1E0
    byte m_snapToTarget;               // +0x1E4
    byte pad_1E5[3];                   // +0x1E5 .. +0x1E7
    float m_targetYawOffset;           // +0x1E8
    float m_pitchOffset;               // +0x1EC
    COORDINATOR *m_coordinator;        // +0x1F0
    VAPI *m_api;                       // +0x1F4
    SERVICE *m_renderService;          // +0x1F8
    SOUND_API *m_soundService;         // +0x1FC
    KEY_TABLE *m_controls;             // +0x200
};

#endif
