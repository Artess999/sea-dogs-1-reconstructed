#ifndef _TORNADO_H_
#define _TORNADO_H_

#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// vapi slot 0xB8: a printf-style cdecl event; the api pointer is passed as
// the first stack argument (same shape as ADDRESS_MAKER / SHADER).

// Coordinator interface reached through v40(v42("coordinator", ...)): slot 15
// (offset 0x3C) writes three floats for the requested index.
class TORNADO_COORD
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
    virtual void GetVec3(dword index, float *out);
    virtual void GetVec3B(dword index, float *out);
};

// The shared 0x158-byte base: Entity's nine slots plus SetValue and Set6.
class TORNADO_BASE : public Entity
{
public:
    TORNADO_BASE();

    virtual dword Init(void *api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword, dword);
    virtual dword ProcessMessage(MESSAGE *message);
    virtual dword SetValue(dword index, float value);  // slot 9
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4,
                               float value5);  // slot 10

    dword m_id;          // +0x004 entity id
    dword unk_08;        // +0x008 unused
    dword m_flags;       // +0x00C object flags
    long m_handle;       // +0x010 default model handle (-1)
    dword unk_14;        // +0x014 unused
    dword unk_18;        // +0x018 set to 1 by the constructor
    dword unk_1C;        // +0x01C unused
    dword unk_20;        // +0x020 unused
    char pad_024[0x60];  // +0x024 .. +0x083
    dword m_matrix[16];  // +0x084 .. +0x0C3
    char pad_0C4[0x40];  // +0x0C4 .. +0x103
    dword unk_104[3];    // +0x104 .. +0x10F zeroed by the constructor
    char pad_110[0x30];  // +0x110 .. +0x13F
    float m_value[6];    // +0x140 .. +0x157
};

// One render record emitted by the particle subsystem (0x20 bytes).
struct TORNADO_PARTICLE_VERTEX
{
    dword unk_00;  // +0x00 always 0
    float x;       // +0x04
    float y;       // +0x08 vertical position
    float z;       // +0x0C
    float size;    // +0x10 2*sqrt(age/3)
    dword unk_14;  // +0x14 always 0
    dword color;   // +0x18 0xFFFFFF
    dword frame;   // +0x1C (int)(age/3*15)
};

// One persistent particle state record (0x1C bytes).
struct TORNADO_PARTICLE_STATE
{
    float radius;            // distance from the funnel axis
    float radialVelocity;    // d(radius)/dt
    float angle;             // angle around the funnel axis
    float angularVelocity;   // d(angle)/dt
    float height;            // vertical position
    float verticalVelocity;  // d(height)/dt
    float age;               // seconds lived, respawns at 3.0
};

// The 0x3C0C-byte particle subsystem at Tornado+0x16C.
class TORNADO_PARTICLES
{
public:
    TORNADO_PARTICLES();
    virtual ~TORNADO_PARTICLES();

    void Update(float delta, float x, float z);

    TORNADO_PARTICLE_VERTEX m_vertices[256];  // +0x004 .. +0x2003
    TORNADO_PARTICLE_STATE m_states[256];     // +0x2004 .. +0x3C03
    float m_spawnTimer;                       // +0x3C04
    dword m_vertexCount;                      // +0x3C08
};

// One ring record (0x10 bytes) of the smoke object.
struct TORNADO_RING
{
    float sinAngle;  // +0x00 sin(i*0.39269909)
    float cosAngle;  // +0x04 cos(i*0.39269909)
    float u;         // +0x08 i*0.0625
    float scale;     // +0x0C wobble scale
};

// One radial record (0x1C bytes) of the smoke object.
struct TORNADO_RADIAL
{
    float param;       // +0x00 i*0.043478262 (0..1 along the radius)
    float power6;      // +0x04 pow(param, 6)
    float radius;      // +0x08 31.2*power6 + 0.19999999*param + 1
    float wobble;      // +0x0C (0.25 - (param-0.3)^2)*4
    dword unk_10;      // +0x10 0
    float height;      // +0x14 param*100
    float brightness;  // +0x18 (1 - sqrt(param))*76.5
};

// One vertex of the smoke mesh (0x28 bytes).
struct TORNADO_SMOKE_VERTEX
{
    float x;       // +0x00
    float y;       // +0x04 vertical position
    float z;       // +0x08
    dword unk_0C;  // +0x0C (unused)
    dword unk_10;  // +0x10 (unused)
    dword unk_14;  // +0x14 (unused)
    float tw;      // +0x18 texture u
    float th;      // +0x1C texture v
    dword color;   // +0x20
    dword back;    // +0x24 0xFF000000
};

// One cell of the smoke index/quad buffer (0x20 bytes): two triangles and
// their texture handles.
struct TORNADO_SMOKE_CELL
{
    dword index0;
    dword index1;
    dword index2;
    dword texture0;
    dword index3;
    dword index4;
    dword index5;
    dword texture1;
};

// The mesh descriptor at smoke+0x8370 (0x1C bytes).
struct TORNADO_SMOKE_MESH
{
    dword unk_00;       // +0x00 0
    void *vertices;     // +0x04
    void *cells;        // +0x08
    dword vertexCount;  // +0x0C 0x198
    dword cellCount;    // +0x10 0x2E0
    dword unk_14;       // +0x14 0
    dword unk_18;       // +0x18 0
};

// The 0x83B0-byte smoke subsystem allocated by Tornado::Init.
class TORNADO_SMOKE
{
public:
    TORNADO_SMOKE(int texture);
    void Update(float delta);

    TORNADO_RING m_rings[17];                  // +0x000 .. +0x10F
    TORNADO_RADIAL m_radial[24];               // +0x110 .. +0x3AF
    char pad_3B0[0x1200];                      // +0x3B0 .. +0x15AF
    TORNADO_SMOKE_VERTEX m_vertices[24 * 17];  // +0x15B0 .. +0x556F
    TORNADO_SMOKE_CELL m_cells[23 * 16];       // +0x5570 .. +0x836F
    TORNADO_SMOKE_MESH m_mesh;                 // +0x8370 .. +0x838B
    float m_texScrollU;                        // +0x838C texture u scroll offset
    float m_texScrollV;                        // +0x8390 texture v scroll offset
    float m_ringPhase;                         // +0x8394 ring sway phase
    float m_radialPhase;                       // +0x8398 radial sway phase
    float m_ringDriftAngle;                    // +0x839C drives the ring phase
    float m_radialDriftAngle;                  // +0x83A0 drives the radial phase
    float m_brightnessPhase;                   // +0x83A4 brightness wave phase
    float m_offsetX;                           // +0x83A8 smoke origin x offset
    float m_offsetZ;                           // +0x83AC smoke origin z offset
};

// Ship fields read by Tornado::Realize.
struct TORNADO_SHIP
{
    char pad_000[0x11C];  // +0x000 .. +0x11B
    float m_boundsAX;     // +0x11C first mesh bound x
    char pad_120[4];      // +0x120 .. +0x123
    float m_boundsAZ;     // +0x124 mesh bound z
    char pad_128[0x18];   // +0x128 .. +0x13F
    float x;              // +0x140
    char pad_144[4];      // +0x144 .. +0x147
    float z;              // +0x148
};

// Tornado.dll: a wind-driven particle veil plus a smoke mesh, driven by the
// three floats the coordinator returns for indices 3 and 4.
class TORNADO : public TORNADO_BASE
{
public:
    TORNADO();

    virtual ~TORNADO();
    virtual dword Init(void *api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword, dword);
    virtual dword ProcessMessage(MESSAGE *message);

    void ResetWind();

    VAPI *m_api;                    // +0x158
    SERVICE *m_renderer;            // +0x15C
    SERVICE *m_service3;            // +0x160
    TORNADO_COORD *m_coord;         // +0x164
    TORNADO_SMOKE *m_smoke;         // +0x168
    TORNADO_PARTICLES m_particles;  // +0x16C .. +0x3D77
    float m_windX;                  // +0x3D78
    float m_windZ;                  // +0x3D7C
    dword m_accumMs;                // +0x3D80
    float m_windTimer;              // +0x3D84
};

#endif
