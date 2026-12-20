#ifndef _CAMERA_FOLLOW_H_
#define _CAMERA_FOLLOW_H_

#include <math.h>
#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "log.h"

struct CAMERA_VERTEX;
class CAMERA_FOLLOW_VIEW_API;
class CAMERA_FOLLOW_SERVICE;
class CAMERA_FOLLOW_COORDINATOR;
class CAMERA_FOLLOW_CONTROLS;

// The game's three-float vector.

// Rendering mesh vertex as the context-2 service returns it: 10 floats,
// only x/y/z are used here.
struct Vertex3DF
{
    CVECTOR pos;      // +0x00 .. +0x0B
    float unk_0C[7];  // +0x0C .. +0x27
};

// Triangle slot descriptor (three vertex indices).
struct Triangle3DF
{
    unsigned short indices[3];
};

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
    float x;             // +0x18
    float y;             // +0x1C
    float z;             // +0x20
    float pitch;         // +0x24
    float yaw;           // +0x28
    float roll;          // +0x2C
};

struct CAMERA_GAMEINFO
{
    byte pad_000[0xA8];  // +0x00 .. +0xA7
    dword flags;         // +0xA8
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

// The sea object reached through v40("sea"); slot 0x2C is WaveXZ.

// Context-2 core service (geometry queries, animation tracks, entity transforms).
class CAMERA_FOLLOW_SERVICE
{
public:
    virtual void unkSlot00();
    virtual void unkSlot04();
    virtual void unkSlot08();
    virtual void unkSlot0C();
    virtual void unkSlot10();
    virtual void unkSlot14();
    virtual void unkSlot18();
    virtual void unkSlot1C();
    virtual void unkSlot20();
    virtual void unkSlot24();
    virtual void unkSlot28();
    virtual void unkSlot2C();
    virtual void unkSlot30();
    virtual void unkSlot34();
    virtual void unkSlot38();
    virtual void SetDepthFogScale(float value);
    virtual void unkSlot40();
    virtual void unkSlot44();
    virtual void unkSlot48();
    virtual void unkSlot4C();
    virtual long GetPartCount(dword handle);
    virtual CAMERA_MESH_INFO *GetPartMesh(Vertex3DF **vertices, unsigned short **indices, dword handle, dword part);
    virtual void unkSlot58();
    virtual void unkSlot5C();
    virtual void unkSlot60();
    virtual dword SetMeshFrame(dword handle, dword frame);
    virtual void unkSlot68();
    virtual void unkSlot6C();
    virtual void unkSlot70();
    virtual void unkSlot74();
    virtual void unkSlot78();
    virtual CAMERA_MESH_ENTRY *QueryCollision(CVECTOR *origin, CVECTOR *angles, CVECTOR *extents, int *count, int flags,
                                              dword *ids);
    virtual void unkSlot80();
    virtual void unkSlot84();
    virtual void unkSlot88();
    virtual void unkSlot8C();
    virtual void unkSlot90();
    virtual void UpdateEntityTransform(dword handle);
};

// Context-3 service (sound listener): receives the camera position and angles.
class CAMERA_FOLLOW_VIEW_API
{
public:
    virtual void unkSlot00();
    virtual void unkSlot04();
    virtual void unkSlot08();
    virtual void unkSlot0C();
    virtual void unkSlot10();
    virtual void SetSoundListener(CVECTOR position, CVECTOR angles);
};

// Coordinator object returned by v40(v42("coordinator", 0)).
class CAMERA_FOLLOW_COORDINATOR
{
public:
    virtual void unkSlot00();
    virtual void unkSlot04();
    virtual void unkSlot08();
    virtual void unkSlot0C();
    virtual void unkSlot10();
    virtual void unkSlot14();
    virtual void unkSlot18();
    virtual void unkSlot1C();
    virtual void unkSlot20();
    virtual void unkSlot24();
    virtual void unkSlot28();
    virtual void unkSlot2C();
    virtual void unkSlot30();
    virtual dword GetFlags(dword id);
};

// One 0x14-byte control binding record.
struct CAMERA_CONTROL_ENTRY
{
    dword type;      // +0x00
    byte pad_04[8];  // +0x04 .. +0x0B
    dword codeA;     // +0x0C
    dword codeB;     // +0x10
};

class CAMERA_FOLLOW_CONTROLS
{
public:
    int Find(int type, int code);

    byte pad_000[0x104];                   // +0x000 .. +0x103
    CAMERA_CONTROL_ENTRY m_entries[0x60];  // +0x104 ..
};

// Payload overlay for the message types this module handles. The payload
// starts at MESSAGE::reserved (+0x10) and can be read as dwords or floats.
struct CAMERA_FOLLOW_MESSAGE
{
    MESSAGE_HEAD head;  // +0x00

    union
    {
        dword dwords[6];  // +0x10 ..
        float floats[6];  // +0x10 ..
    };
};

class CAMERA_FOLLOW_BASE : public Entity
{
public:
    CAMERA_FOLLOW_BASE();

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
    byte pad_01C[4];     // +0x01C .. +0x01F
    long m_attachedEntityId;  // +0x020
    byte pad_024[0x10];  // +0x024 .. +0x033
    dword unk_34;        // +0x034
    byte pad_038[8];     // +0x038 .. +0x03F
    dword unk_40;        // +0x040
    byte pad_044[0x0C];  // +0x044 .. +0x04F
    void *unk_50;        // +0x050
    byte pad_054[0x30];  // +0x054 .. +0x083
    float m_matrix[16];  // +0x084 .. +0x0C3
    byte pad_0C4[0x40];  // +0x0C4 .. +0x103
    float m_angles[3];   // +0x104 .. +0x10F
    byte pad_110[0x30];  // +0x110 .. +0x13F

    union
    {
        float floats[6];
        dword dwords[6];

        struct
        {
            float pos[3];  // +0x140 .. +0x14B
            float pitch;   // +0x14C
            float yaw;     // +0x150
            float roll;    // +0x154
        };
    } m_values;  // +0x140 .. +0x157
};

extern void *g_log;
extern char g_strGeometryError[];
extern const char g_funcMoveName[];
extern const char g_funcTraceName[];

class CAMERA_FOLLOW : public CAMERA_FOLLOW_BASE
{
public:
    virtual ~CAMERA_FOLLOW()
    {
        m_api->SetWatcher(0, m_id, 0);
    }

    virtual dword Init(void *apiPtr);
    virtual dword Execute(dword delta);
    virtual dword ProcessMessage(dword msg, dword wParam, dword lParam);
    virtual dword ProcessMessage(LPBYTE pData);

    CVECTOR Move(CVECTOR prev_pos, CVECTOR pos);
    float trace(long geoid, Vertex3DF **outVertices, Triangle3DF **outTriangles, CVECTOR *pos);

    CAMERA_GAMEINFO *m_gameInfo;       // +0x158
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
    CAMERA_FOLLOW_COORDINATOR *m_coordinator;  // +0x1F0
    VAPI *m_api;                               // +0x1F4
    CAMERA_FOLLOW_SERVICE *m_service;          // +0x1F8
    CAMERA_FOLLOW_VIEW_API *m_viewApi;         // +0x1FC
    CAMERA_FOLLOW_CONTROLS *m_controls;        // +0x200
};

#endif
