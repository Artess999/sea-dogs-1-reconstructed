#ifndef _SMOKE_H_
#define _SMOKE_H_

#include "d_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "engine_views.h"
#include "log.h"

union SMOKE_FIELD
{
    dword u;
    long s;
    float f;
};

// One vertex of the 32-byte face record SERVICE::DrawClippedPolygon draws.
class SMOKE_BASE : public Entity
{
public:
    SMOKE_BASE();
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual long Realize(dword delta, long viewIndex);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(dword value0, dword value1, dword value2, dword value3, dword value4, dword value5);

    dword unk_04;         // +0x004
    dword unk_08;         // +0x008
    dword m_flags;        // +0x00C
    long m_handle;        // +0x010
    dword unk_14;         // +0x014
    dword unk_18;         // +0x018 set to 1 by the constructor
    char m_pad1C[0x68];   // +0x01C .. +0x083
    float m_matrix[16];   // +0x084 .. +0x0C3
    char m_padC4[0x40];   // +0x0C4 .. +0x103
    dword unk_104[3];     // +0x104 .. +0x10F zeroed by the constructor
    char m_pad110[0x30];  // +0x110 .. +0x13F

    union
    {
        float f[6];
        dword u[6];
    } m_values;  // +0x140 .. +0x157
};

// The 0x234 fire-fort effect embedded in every smoke cloud.
extern SOUND_API *g_soundService;
extern LOG *g_log;

class CFireFort
{
public:
    CFireFort();
    virtual ~CFireFort();

    void Init(float extentX, float extentZ, float duration, long flags);
    void Reset();
    void Update(float x, float y, float z, int delta);
    void SetUV(int quadIndex, int frameIndex);
    void Prepare(float x, float y, float z);
    void SetQuad(int quadIndex, float baseX, float baseY, float baseZ, float topX, float topY, float topZ);
    void Draw(SERVICE *service);

    union SMOKE_TIME
    {
        float f;
        dword u;
    };

    SMOKE_TIME m_elapsed;          // +0x004
    SMOKE_TIME m_duration;         // +0x008
    float m_invDuration;           // +0x00C
    float m_phase[4];              // +0x010 .. +0x01F
    TEXTURED_VERTEX3 m_faces[16];  // +0x020 .. +0x21F
    float m_extentX;               // +0x220 base footprint extent X
    float m_extentZ;               // +0x224 base footprint extent Z
    long m_flags;                  // +0x228
    long m_handle;                 // +0x22C
    byte m_started;                // +0x230
    byte m_pad231[3];              // +0x231 .. +0x233
};

// One of the 32 smoke clouds in CSmokeContainer.
struct SMOKE_PARTICLE
{
    float life;        // +0x00
    float lifeSpeed;   // +0x04
    float x;           // +0x08
    float y;           // +0x0C
    float z;           // +0x10
    float ctrlX;       // +0x14
    float ctrlY;       // +0x18
    float ctrlZ;       // +0x1C
    float targetX;     // +0x20
    float targetY;     // +0x24
    float targetZ;     // +0x28
    float alphaCtrl;   // +0x2C
    float alphaStart;  // +0x30
    float frame;       // +0x34
    float size;        // +0x38
    float sizeSpeed;   // +0x3C
    byte flag;         // +0x40
    byte pad[3];       // +0x41 .. +0x43
};

class CSmoke
{
public:
    CSmoke();
    virtual ~CSmoke();

    void Init(float x, float y, float z, int duration, float *matrix, long flags, dword countdown, float fireExtentX,
              float fireExtentZ);
    void Transform(float *matrix);
    void Update(dword delta, float angle, float radius);
    void Draw(SERVICE *service);
    byte SpawnParticle(int particleIndex, float sinOffset, float cosOffset);

    bool IsActive()
    {
        return m_active != 0;
    }

    void Kill()
    {
        m_active = 0;
        m_fire.Reset();
    }

    byte m_active;                   // +0x004
    byte m_pad05[3];                 // +0x005 .. +0x007
    float m_duration;                // +0x008
    float m_invDuration;             // +0x00C
    float m_elapsed;                 // +0x010
    byte m_parity;                   // +0x014
    byte m_pad15[3];                 // +0x015 .. +0x017
    dword m_countdown;               // +0x018
    float m_localX;                  // +0x01C
    float m_localY;                  // +0x020
    float m_localZ;                  // +0x024
    float m_worldX;                  // +0x028
    float m_worldY;                  // +0x02C
    float m_worldZ;                  // +0x030
    SMOKE_PARTICLE m_particles[32];  // +0x034 .. +0x8B3
    float m_fade;                    // +0x8B4
    float m_size;                    // +0x8B8
    CFireFort m_fire;                // +0x8BC .. +0xAEF
    dword m_spawnAccum;              // +0xAF0
    long m_texture;                  // +0xAF4
};

// The exported container entity: 0x158 base + 32 clouds + api/service/coord.
class CSmokeContainer : public SMOKE_BASE
{
public:
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual long Realize(dword delta, long viewIndex);
    virtual dword ProcessMessage(LPBYTE data);

    CSmoke m_smoke[32];        // +0x158 .. +0x16057
    VAPI *m_api;               // +0x16058
    SERVICE *m_service;        // +0x1605C
    COORDINATOR_API *m_coord;  // +0x16060
};

struct SMOKE_MESSAGE_BODY
{
    dword duration;     // +0x00
    long flags;         // +0x04
    float x;            // +0x08
    float y;            // +0x0C
    float z;            // +0x10
    float fireExtentX;  // +0x14 base footprint extent X
    float fireExtentZ;  // +0x18 base footprint extent Z
};

// Type 0x0E payload for CSmokeContainer::ProcessMessage.
struct SMOKE_MESSAGE_0E
{
    MESSAGE_HEAD head;  // +0x00

    union
    {
        SMOKE_MESSAGE_BODY body;
        SMOKE_FIELD fields[7];
    };
};

#endif
