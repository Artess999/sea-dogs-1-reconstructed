#ifndef _SHELF_H_
#define _SHELF_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Type 0x0D payload (message +0x10): reserved dword then the texture name.
struct SHELF_MESSAGE_0D
{
    dword reserved;         // +0x00 (= message +0x10)
    char  name[1];          // +0x04 (= message +0x14)
};

// shelf.dll: procedural sea-shelf terrain mesh entity. The 0xD0-byte object
// owns a 256x256 height texture, a 17x17 vertex grid plus four boundary
// skirts (357 vertices, 640 triangles) and the mesh descriptor submitted to
// the renderer through SERVICE::v13.

struct SHELF_VEC3
{
    float x;
    float y;
    float z;
};

// Camera descriptor returned by VAPI::v75(0): camera position at +0x18 and
// the yaw used by the distant billboard plane at +0x28.
struct SHELF_VIEW
{
    char  pad0[0x18];    // +0x00 .. +0x17
    SHELF_VEC3 pos;      // +0x18
    char  pad1[0x04];    // +0x24 .. +0x27
    float angle;         // +0x28
};

// The island descriptor returned by VAPI::v40(v42("ISLAND", 0)).
struct SHELF_ISLAND
{
    char  pad0[0x110];   // +0x000 .. +0x10F
    float x;             // +0x110
    char  pad1[0x04];    // +0x114 .. +0x117
    float z;             // +0x118
    float rx;            // +0x11C
    char  pad2[0x04];    // +0x120 .. +0x123
    float rz;            // +0x124
};

// One terrain vertex (40 bytes). The twelve bytes at +0x0C..+0x17 are not
// touched by this module.
struct SHELF_VERTEX
{
    union
    {
        struct
        {
            float x;     // +0x00
            float y;     // +0x04
            float z;     // +0x08
        };
        SHELF_VEC3 pos;  // +0x00 .. +0x0B
    };
    float pad[3];        // +0x0C .. +0x17
    float u;             // +0x18
    float v;             // +0x1C
    dword color;         // +0x20
    dword color2;        // +0x24
};

// One textured triangle (16 bytes).
struct SHELF_TRIANGLE
{
    int   v[3];          // +0x00 .. +0x0B
    long  texture;       // +0x0C
};

// Mesh descriptor passed to SERVICE::v13 (at +0xB4 in the object).
struct SHELF_MESH
{
    dword mode;                  // +0x00
    SHELF_VERTEX *vertices;      // +0x04
    SHELF_TRIANGLE *triangles;   // +0x08
    int vertexCount;             // +0x0C
    int triangleCount;           // +0x10
    int m_14;                    // +0x14
    int m_18;                    // +0x18
};

// One vertex of the 32-byte face record SERVICE::v10 draws. The u field at
// +0x0C is deliberately not written by this module.
struct SHELF_FACE
{
    float x;             // +0x00
    float y;             // +0x04
    float z;             // +0x08
    float u;             // +0x0C
    dword color;         // +0x10
    dword back;          // +0x14
    float tw;            // +0x18
    float th;            // +0x1C
};

extern byte * g_height;

class SHELF : public Entity
{
public:
    SHELF();
    virtual ~SHELF()
    {
        delete[] g_height;
        delete[] m_mesh.vertices;
        delete[] m_mesh.triangles;
    }

    virtual dword Init(void * api);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    dword m_04;                 // +0x004
    dword m_08;                 // +0x008
    dword m_flags;              // +0x00C
    long  m_10;                 // +0x010
    char  pad0[0x70];           // +0x014 .. +0x083
    VAPI *m_api;                // +0x084
    SERVICE *m_service;         // +0x088
    dword m_8C;                 // +0x08C
    dword m_90;                 // +0x090
    float m_94;                 // +0x094
    float m_98;                 // +0x098
    float m_9C;                 // +0x09C
    dword m_A0;                 // +0x0A0
    dword m_A4;                 // +0x0A4
    long  m_texture;            // +0x0A8
    float m_AC;                 // +0x0AC grid cell size
    int   m_B0;                 // +0x0B0 grid cell count per side
    SHELF_MESH m_mesh;          // +0x0B4 .. +0x0CF
};

#endif
