#ifndef _SHELF_H_
#define _SHELF_H_

#include "d_types.h"
#include "vec3.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Type 0x0D payload (message +0x10): reserved dword then the texture name.
struct SHELF_MESSAGE_0D
{
    dword reserved;  // +0x00 (= message +0x10)
    char name[1];    // +0x04 (= message +0x14)
};

// shelf.dll: procedural sea-shelf terrain mesh entity. The 0xD0-byte object
// owns a 256x256 height texture, a 17x17 vertex grid plus four boundary
// skirts (357 vertices, 640 triangles) and the mesh descriptor submitted to
// the renderer through SERVICE::DrawMesh.
// the yaw used by the distant billboard plane at +0x28.
struct SHELF_VIEW
{
    char pad0[0x18];  // +0x00 .. +0x17
    VEC3 pos;         // +0x18
    char pad1[0x04];  // +0x24 .. +0x27
    float yaw;        // +0x28 distant billboard plane yaw
};

// The island descriptor returned by VAPI::v40(v42("ISLAND", 0)).
struct SHELF_ISLAND
{
    char pad0[0x110];  // +0x000 .. +0x10F
    float x;           // +0x110
    char pad1[0x04];   // +0x114 .. +0x117
    float z;           // +0x118
    float rx;          // +0x11C
    char pad2[0x04];   // +0x120 .. +0x123
    float rz;          // +0x124
};

// One terrain vertex (40 bytes). The twelve bytes at +0x0C..+0x17 are not
// touched by this module.
struct SHELF_VERTEX
{
    union
    {
        struct
        {
            float x;  // +0x00
            float y;  // +0x04
            float z;  // +0x08
        };

        VEC3 pos;  // +0x00 .. +0x0B
    };

    float pad[3];  // +0x0C .. +0x17
    float u;       // +0x18
    float v;       // +0x1C
    dword color;   // +0x20
    dword color2;  // +0x24
};

// One textured triangle (16 bytes).
struct SHELF_TRIANGLE
{
    int v[3];      // +0x00 .. +0x0B
    long texture;  // +0x0C
};

// Mesh descriptor passed to SERVICE::DrawMesh (at +0xB4 in the object).
struct SHELF_MESH
{
    dword mode;                 // +0x00
    SHELF_VERTEX *vertices;     // +0x04
    SHELF_TRIANGLE *triangles;  // +0x08
    int vertexCount;            // +0x0C
    int triangleCount;          // +0x10
    int unk_14;                 // +0x14
    int unk_18;                 // +0x18
};

// One vertex of the 32-byte face record SERVICE::DrawClippedPolygon draws. The u field at
// +0x0C is deliberately not written by this module.
extern byte *g_height;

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

    virtual dword Init(void *api);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);

    dword m_id;          // +0x004
    dword unk_08;        // +0x008
    dword m_flags;       // +0x00C
    long unk_10;         // +0x010
    char pad0[0x70];     // +0x014 .. +0x083
    VAPI *m_api;         // +0x084
    SERVICE *m_service;  // +0x088
    dword unk_8C;        // +0x08C
    dword unk_90;        // +0x090
    float unk_94;        // +0x094
    float unk_98;        // +0x098
    float m_uvScale;     // +0x09C
    dword unk_A0;        // +0x0A0
    dword unk_A4;        // +0x0A4
    long m_texture;      // +0x0A8
    float m_cellSize;    // +0x0AC grid cell size
    int m_gridCells;     // +0x0B0 grid cell count per side
    SHELF_MESH m_mesh;   // +0x0B4 .. +0x0CF
};

#endif
