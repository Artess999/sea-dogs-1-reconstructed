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
typedef dword (__cdecl * API_EVENT)(void * api, dword cmd, dword target,
                                    dword id, char * fmt, ...);

#define API_EVENT_OF(iface) (((API_EVENT *)*(void ***)(iface))[0xB8 / 4])

// Coordinator interface reached through v40(v42("coordinator", ...)): slot 15
// (offset 0x3C) writes three floats for the requested index.
class TORNADO_COORD
{
public:
    virtual void c00();
    virtual void c01();
    virtual void c02();
    virtual void c03();
    virtual void c04();
    virtual void c05();
    virtual void c06();
    virtual void c07();
    virtual void c08();
    virtual void c09();
    virtual void c10();
    virtual void c11();
    virtual void c12();
    virtual void c13();
    virtual void c14();
    virtual void GetVec3(dword index, float * out);
    virtual void GetVec3B(dword index, float * out);
};

// The shared 0x158-byte base: Entity's nine slots plus SetValue and Set6.
class TORNADO_BASE : public Entity
{
public:
    TORNADO_BASE();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);   // slot 9
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5);                       // slot 10

    dword m_04;             // +0x004
    dword m_08;             // +0x008
    dword m_0C;             // +0x00C
    dword m_10;             // +0x010
    dword m_14;             // +0x014
    dword m_18;             // +0x018
    dword m_1C;             // +0x01C
    dword m_20;             // +0x020
    char  m_pad0[0x60];     // +0x024 .. +0x083
    dword m_quad[16];       // +0x084 .. +0x0C3
    char  m_pad1[0x40];     // +0x0C4 .. +0x103
    dword m_104[3];         // +0x104 .. +0x10F
    char  m_pad2[0x30];     // +0x110 .. +0x13F
    float m_value[6];       // +0x140 .. +0x157
};

// One render record emitted by the particle subsystem (0x20 bytes).
struct TORNADO_PARTICLE_VERTEX
{
    dword f00;              // +0x00 always 0
    float x;                // +0x04
    float f08;              // +0x08 state e
    float z;                // +0x0C
    float size;             // +0x10 2*sqrt(age/3)
    dword f14;              // +0x14 always 0
    dword color;            // +0x18 0xFFFFFF
    dword index;            // +0x1C (int)(age/3*15)
};

// One persistent particle state record (0x1C bytes): a, b, c, d, e, f, g.
struct TORNADO_PARTICLE_STATE
{
    float a;
    float b;
    float c;
    float d;
    float e;
    float f;
    float g;
};

// The 0x3C0C-byte particle subsystem at Tornado+0x16C.
class TORNADO_PARTICLES
{
public:
    TORNADO_PARTICLES();
    virtual ~TORNADO_PARTICLES();

    void Update(float delta, float x, float z);

    TORNADO_PARTICLE_VERTEX m_vertices[256];   // +0x004 .. +0x2003
    TORNADO_PARTICLE_STATE  m_states[256];     // +0x2004 .. +0x3C03
    float m_timer;                             // +0x3C04
    dword m_count;                             // +0x3C08
};

// One ring record (0x10 bytes) of the smoke object.
struct TORNADO_RING
{
    float a;                // +0x00 sin(i*0.39269909)
    float b;                // +0x04 cos(i*0.39269909)
    float c;                // +0x08 i*0.0625
    float d;                // +0x0C scale
};

// One radial record (0x1C bytes) of the smoke object.
struct TORNADO_RADIAL
{
    float t;                // +0x00 i*0.043478262
    float p6;               // +0x04 pow(t, 6)
    float radius;           // +0x08 31.2*p6 + 0.19999999*t + 1
    float c;                // +0x0C (0.25 - (t-0.3)^2)*4
    dword zero;             // +0x10 0
    float x100;             // +0x14 t*100
    float y;                // +0x18 (1 - sqrt(t))*76.5
};

// One vertex of the smoke mesh (0x28 bytes).
struct TORNADO_SMOKE_VERTEX
{
    float x;                // +0x00
    float f04;              // +0x04
    float z;                // +0x08
    dword f0C;              // +0x0C (unused)
    dword f10;              // +0x10 (unused)
    dword f14;              // +0x14 (unused)
    float tw;               // +0x18
    float th;               // +0x1C
    dword color;            // +0x20
    dword back;             // +0x24 0xFF000000
};

// One cell of the smoke index/quad buffer (0x20 bytes).
struct TORNADO_SMOKE_CELL
{
    dword f00;
    dword f04;
    dword f08;
    dword tex0;
    dword f10;
    dword f14;
    dword f18;
    dword tex1;
};

// The mesh descriptor at smoke+0x8370 (0x1C bytes).
struct TORNADO_SMOKE_MESH
{
    dword f00;              // +0x00 0
    void * vertices;        // +0x04
    void * cells;           // +0x08
    dword vertexCount;      // +0x0C 0x198
    dword cellCount;        // +0x10 0x2E0
    dword f14;              // +0x14 0
    dword f18;              // +0x18 0
};

// The 0x83B0-byte smoke subsystem allocated by Tornado::Init.
class TORNADO_SMOKE
{
public:
    TORNADO_SMOKE(int texture);
    void Update(float delta);

    TORNADO_RING m_rings[17];                 // +0x000 .. +0x10F
    TORNADO_RADIAL m_radial[24];              // +0x110 .. +0x3AF
    char m_pad3B0[0x1200];                    // +0x3B0 .. +0x15AF
    TORNADO_SMOKE_VERTEX m_vertices[24][17];  // +0x15B0 .. +0x556F
    TORNADO_SMOKE_CELL m_cells[23 * 16];      // +0x5570 .. +0x836F
    TORNADO_SMOKE_MESH m_mesh;                // +0x8370 .. +0x838B
    float m_838C;                             // +0x838C
    float m_8390;                             // +0x8390
    float m_8394;                             // +0x8394
    float m_8398;                             // +0x8398
    float m_839C;                             // +0x839C
    float m_83A0;                             // +0x83A0
    float m_83A4;                             // +0x83A4
    float m_83A8;                             // +0x83A8
    float m_83AC;                             // +0x83AC
};

// Ship fields read by Tornado::Realize.
struct TORNADO_SHIP
{
    char  pad0[0x11C];      // +0x000 .. +0x11B
    float f11C;             // +0x11C
    char  pad1[4];          // +0x120 .. +0x123
    float f124;             // +0x124
    char  pad2[0x18];       // +0x128 .. +0x13F
    float x;                // +0x140
    char  pad3[4];          // +0x144 .. +0x147
    float z;                // +0x148
};

// Tornado.dll: a wind-driven particle veil plus a smoke mesh, driven by the
// three floats the coordinator returns for indices 3 and 4.
class TORNADO : public TORNADO_BASE
{
public:
    TORNADO();

    virtual ~TORNADO();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    void ResetWind();

    VAPI *m_api;                // +0x158
    SERVICE *m_renderer;        // +0x15C
    SERVICE *m_service3;        // +0x160
    TORNADO_COORD *m_coord;     // +0x164
    TORNADO_SMOKE *m_smoke;     // +0x168
    TORNADO_PARTICLES m_particles; // +0x16C .. +0x3D77
    float m_windX;              // +0x3D78
    float m_windZ;              // +0x3D7C
    dword m_accumMs;            // +0x3D80
    float m_windTimer;          // +0x3D84
};

#endif
