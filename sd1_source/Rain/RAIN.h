#ifndef _RAIN_H_
#define _RAIN_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Rain.dll: falling rain drops with a splash ring on the sea surface.
// The object is 0x60D4 bytes: the standard 0x158 entity base, the two texture
// handles, the drop and splash pools, and the view/service pointers.

struct RAIN_VEC3
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
};

struct RAIN_DROP
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
};

struct RAIN_SPLASH
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
    dword timer;            // +0x0C
};

// One billboard vertex submitted through the mesh descriptor.
struct RAIN_VERTEX
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
    float pad0;             // +0x0C
    float pad1;             // +0x10
    float pad2;             // +0x14
    float u;                // +0x18
    float v;                // +0x1C
    dword color;            // +0x20 (0x00555555)
    dword color2;           // +0x24 (0xFF000000)
};

// One indexed triangle of the drop mesh.
struct RAIN_TRI
{
    dword v0;               // +0x00
    dword v1;               // +0x04
    dword v2;               // +0x08
    dword texture;          // +0x0C
};

// Descriptor passed to SERVICE::v13.
struct RAIN_MESH
{
    dword m_00;             // +0x00
    RAIN_VERTEX *m_vertices;    // +0x04
    RAIN_TRI *m_triangles;      // +0x08
    int m_vertexCount;      // +0x0C
    int m_triangleCount;    // +0x10
};

// The "sea" interface reached through VAPI v40(v42("sea", 0)): slot 0x2C
// returns the water height at (x, z).
class RAIN_SEA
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
    virtual float GetHeight(float x, float z);
};

// View/camera descriptor returned by VAPI v75(0): camera position at +0x18.
struct RAIN_VIEW
{
    char  pad[0x18];        // +0x00 .. +0x17
    RAIN_VEC3 pos;          // +0x18 .. +0x23
};

// The 0x158 base prefix shared with the other effect entities.
class RAIN_BASE : public Entity
{
public:
    RAIN_BASE();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(dword a, dword b, dword c, dword d, dword e, dword f);

    dword m_04;             // +0x004
    dword m_08;             // +0x008
    dword m_flags;          // +0x00C
    long  m_handle0;        // +0x010 (ctor -1)
    dword m_14;             // +0x014
    dword m_18;             // +0x018 (ctor 1)
    char  pad1C[0x68];      // +0x01C .. +0x083
    float m_quad[16];       // +0x084 .. +0x0C3
    char  padC4[0x40];      // +0x0C4 .. +0x103
    dword m_104[3];         // +0x104 .. +0x10F
    char  pad110[0x30];     // +0x110 .. +0x13F
    union
    {
        float f[6];
        dword u[6];
    } m_values;             // +0x140 .. +0x157
};

class RAIN : public RAIN_BASE
{
public:
    RAIN()
    {
        m_dropCount = 0;
        m_splashCount = 0;
        m_60C0 = 1.0f;
        m_handle = -1;
    }

    virtual ~RAIN()
    {
        if (m_handle != -1)
            m_sound->v03((dword)m_handle, 0);
    }

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);

    void DrawDrops();

    long  m_texture158;     // +0x158 (cloud.tf)
    long  m_texture15C;     // +0x15C (spl_rain.tf)
    RAIN_DROP m_drops[700]; // +0x160 .. +0x222F
    int   m_dropCount;      // +0x2230
    RAIN_SPLASH m_splashes[1000]; // +0x2234 .. +0x60B3
    int   m_splashCount;    // +0x60B4
    RAIN_VIEW *m_view;      // +0x60B8
    long  m_handle;         // +0x60BC (sound handle, ctor -1)
    float m_60C0;           // +0x60C0 (ctor 1.0f)
    RAIN_SEA *m_sea;        // +0x60C4
    VAPI  *m_api;           // +0x60C8
    SERVICE *m_service;     // +0x60CC (context 2)
    SERVICE *m_sound;       // +0x60D0 (context 3)
};

#endif
