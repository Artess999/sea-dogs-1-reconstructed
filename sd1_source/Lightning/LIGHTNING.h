#ifndef _LIGHTNING_H_
#define _LIGHTNING_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Lightning.dll: procedural lightning/strike entity. The object is 0xC7AC
// bytes: the standard 0x158 base, the view/api/service pointers, the storm
// counters, and the two geometry buffers (1024 40-byte vertices and 512
// 16-byte texture triangles) plus 128 3D path points.

struct LIGHTNING_VEC3
{
    float x;
    float y;
    float z;
};

// VAPI::v75(0) view descriptor: camera position at +0x18, direction at +0x24
// and the screen/viewport integers at +0x30..+0x3F.
struct LIGHTNING_VIEW
{
    char  pad0[0x18];    // +0x00 .. +0x17
    float m_18;          // +0x18
    char  pad1[0x04];    // +0x1C .. +0x1F
    float m_20;          // +0x20
    char  pad2[0x04];    // +0x24 .. +0x27
    float m_28;          // +0x28
    char  pad3[0x04];    // +0x2C .. +0x2F
    int   m_30;          // +0x30
    int   m_34;          // +0x34
    int   m_38;          // +0x38
    int   m_3C;          // +0x3C
};

// One vertex handed to the renderer through the mesh descriptor (40 bytes).
// The three floats at +0x0C..+0x17 are left untouched by this module.
struct LIGHTNING_VERTEX
{
    float x;             // +0x00
    float y;             // +0x04
    float z;             // +0x08
    float pad[3];        // +0x0C .. +0x17
    float u;             // +0x18
    float v;             // +0x1C
    dword color;         // +0x20 (0x00555555)
    dword color2;        // +0x24 (0xFF606060)
};

// One indexed textured triangle (16 bytes).
struct LIGHTNING_TRIANGLE
{
    int   v0;            // +0x00
    int   v1;            // +0x04
    int   v2;            // +0x08
    long  texture;       // +0x0C
};

// Descriptor passed to SERVICE::v13 (+0xC780 in the object).
struct LIGHTNING_MESH
{
    dword m_00;          // +0x00
    LIGHTNING_VERTEX *m_vertices;    // +0x04
    LIGHTNING_TRIANGLE *m_triangles; // +0x08
    int   m_vertexCount; // +0x0C
    int   m_triangleCount; // +0x10
    int   m_14;          // +0x14
    int   m_18;          // +0x18
};

// Screen-space triangle vertex used by the flash pass (32 bytes).
struct LIGHTNING_FLASH_VERTEX
{
    float x;             // +0x00
    float y;             // +0x04
    float z;             // +0x08 (0.001f)
    float rhw;           // +0x0C (0.5f)
    dword color;         // +0x10 (0x00808080)
    dword color2;        // +0x14 (0xFF000000)
    float u;             // +0x18
    float v;             // +0x1C
};

// Sprite/quad record SERVICE::v40 returns and the draw pass fills.
struct LIGHTNING_QUAD
{
    char  pad0[0x08];    // +0x00 .. +0x07
    int   m_08;          // +0x08 (2)
    LIGHTNING_VEC3 pos;  // +0x0C .. +0x14
    char  pad1[0x0C];    // +0x18 .. +0x23
    LIGHTNING_VEC3 scale; // +0x24 .. +0x2C (1.0, 0.8, 0.8)
    float m_30;          // +0x30 (3.0f)
    int   m_34;          // +0x34 (0)
};

class LIGHTNING_BASE : public Entity
{
public:
    LIGHTNING_BASE();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5);

    dword m_id;             // +0x004
    dword m_8;              // +0x008
    dword m_flags;          // +0x00C
    long  m_handle0;        // +0x010 (base handle, ctor -1)
    dword m_14;             // +0x014
    dword m_18;             // +0x018
    char  pad0[0x18];       // +0x01C .. +0x033
    dword m_34;             // +0x034
    char  pad1[0x18];       // +0x038 .. +0x04F
    void *m_50;             // +0x050
    char  pad2[0x30];       // +0x054 .. +0x083
    float m_quad[4][4];     // +0x084 .. +0x0C3
    char  pad3[0x40];       // +0x0C4 .. +0x103
    dword m_104[3];         // +0x104 .. +0x10F
    float m_110[3];         // +0x110 .. +0x11B
    float m_11C[3];         // +0x11C .. +0x127
    float m_128[3];         // +0x128 .. +0x133
    float m_134;            // +0x134
    dword m_138;            // +0x138
    dword m_13C;            // +0x13C
    float m_value[6];       // +0x140 .. +0x157
};

class LIGHTNING : public LIGHTNING_BASE
{
public:
    virtual ~LIGHTNING();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);

    void GenerateStrike();
    void AddSegment(LIGHTNING_VEC3 a, LIGHTNING_VEC3 b);
    dword DrawThunder(dword mode);

    dword m_timer;          // +0x158
    long  m_handle;         // +0x15C
    long  m_texture;        // +0x160
    dword m_164;            // +0x164
    int   m_pointCount;     // +0x168
    int   m_life;           // +0x16C
    int   m_progress;       // +0x170
    int   m_triangleCursor; // +0x174
    int   m_vertexCursor;   // +0x178
    byte  m_active;         // +0x17C
    byte  m_quadVisible;    // +0x17D
    byte  m_thunder;        // +0x17E
    byte  pad_17F;          // +0x17F

    LIGHTNING_VEC3 m_points[128];            // +0x180 .. +0x77F
    LIGHTNING_VERTEX m_vertices[1024];       // +0x780 .. +0xA77F
    LIGHTNING_TRIANGLE m_triangles[512];     // +0xA780 .. +0xC77F
    LIGHTNING_MESH m_mesh;                   // +0xC780 .. +0xC79B
    LIGHTNING_VIEW *m_view;                  // +0xC79C
    VAPI  *m_api;                            // +0xC7A0
    SERVICE *m_service;                      // +0xC7A4
    SERVICE *m_sound;                        // +0xC7A8
};

#endif
