#ifndef _LIGHTNING_H_
#define _LIGHTNING_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

// Lightning.dll: procedural lightning/strike entity. The object is 0xC7AC
// bytes: the standard 0x158 base, the view/api/service pointers, the storm
// counters, and the two geometry buffers (1024 40-byte vertices and 512
// 16-byte texture triangles) plus 128 3D path points.
// and the screen/viewport integers at +0x30..+0x3F.
struct LIGHTNING_VIEW
{
    char pad_00[0x18];   // +0x00 .. +0x17
    float m_positionX;   // +0x18
    char m_positionY[0x04];  // +0x1C .. +0x1F
    float m_positionZ;       // +0x20
    char m_pitch[0x04];      // +0x24 .. +0x27
    float m_yaw;             // +0x28
    char m_roll[0x04];       // +0x2C .. +0x2F
    int m_screenLeft;        // +0x30
    int m_screenTop;         // +0x34
    int m_screenRight;       // +0x38
    int m_screenBottom;      // +0x3C
};

// One vertex handed to the renderer through the mesh descriptor (40 bytes).
// The three floats at +0x0C..+0x17 are left untouched by this module.
struct LIGHTNING_VERTEX
{
    CVECTOR pos;      // +0x00 .. +0x0B
    float pad_0C[3];  // +0x0C .. +0x17
    float u;          // +0x18
    float v;          // +0x1C
    dword color;      // +0x20 (0x00555555)
    dword color2;     // +0x24 (0xFF606060)
};

// One indexed textured triangle (16 bytes).
struct LIGHTNING_TRIANGLE
{
    int m_vertex0;  // +0x00
    int m_vertex1;  // +0x04
    int m_vertex2;  // +0x08
    long texture;   // +0x0C
};

// Descriptor passed to SERVICE::DrawMesh (+0xC780 in the object).
struct LIGHTNING_MESH
{
    dword m_flags;                    // +0x00
    LIGHTNING_VERTEX *m_vertices;     // +0x04
    LIGHTNING_TRIANGLE *m_triangles;  // +0x08
    int m_vertexCount;                // +0x0C
    int m_triangleCount;              // +0x10
    int unk_14;                       // +0x14
    int unk_18;                       // +0x18
};

// Screen-space triangle vertex used by the flash pass (32 bytes).

// Sprite/quad record SERVICE::GetLight returns and the draw pass fills.
struct LIGHTNING_QUAD
{
    char pad_00[0x08];  // +0x00 .. +0x07
    int m_kind;         // +0x08 (2)
    CVECTOR pos;        // +0x0C .. +0x14
    char pad_18[0x0C];  // +0x18 .. +0x23
    CVECTOR color;      // +0x24 .. +0x2C (1.0, 0.8, 0.8)
    float m_scale;      // +0x30 (3.0f)
    int m_exponent;     // +0x34 (0)
};

class LIGHTNING : public GAME_ENTITY
{
public:
    virtual ~LIGHTNING();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long);

    void GenerateStrike();
    void AddSegment(CVECTOR start, CVECTOR end);
    void DrawThunder(dword mode);

    dword m_timer;         // +0x158
    long m_handle;         // +0x15C
    long m_texture;        // +0x160
    dword unk_164;         // +0x164
    int m_pointCount;      // +0x168
    int m_life;            // +0x16C
    int m_progress;        // +0x170
    int m_triangleCursor;  // +0x174
    int m_vertexCursor;    // +0x178
    byte m_active;         // +0x17C
    byte m_quadVisible;    // +0x17D
    byte m_thunder;        // +0x17E
    byte pad_17F;          // +0x17F

    CVECTOR m_points[128];                // +0x180 .. +0x77F
    LIGHTNING_VERTEX m_vertices[1024];    // +0x780 .. +0xA77F
    LIGHTNING_TRIANGLE m_triangles[512];  // +0xA780 .. +0xC77F
    LIGHTNING_MESH m_mesh;                // +0xC780 .. +0xC79B
    LIGHTNING_VIEW *m_view;               // +0xC79C
    VAPI *m_api;                          // +0xC7A0
    SERVICE *m_service;                   // +0xC7A4
    SOUND_API *m_sound;                   // +0xC7A8
};

#endif
