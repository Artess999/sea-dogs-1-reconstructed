#ifndef _FACE_H_
#define _FACE_H_

#include "d_types.h"

// The 32-byte textured quad vertex shared by the WS controls and the other
// 2D/3D screen-facing modules.
struct TEXTURED_FACE
{
    float x;      // +0x00
    float y;      // +0x04
    float u;      // +0x08
    float v;      // +0x0C
    dword color;  // +0x10
    dword back;   // +0x14
    float a;      // +0x18
    float b;      // +0x1C
};

// Sprite variant carrying texture width/height instead of the generic a/b pair.
struct TEXTURED_SPRITE_FACE
{
    float x;      // +0x00
    float y;      // +0x04
    float u;      // +0x08
    float v;      // +0x0C
    dword color;  // +0x10
    dword back;   // +0x14
    float tw;     // +0x18
    float th;     // +0x1C
};

// Textured quad with a z coordinate (particles, fire, sky and shelves).
struct TEXTURED_VERTEX3
{
    float x;      // +0x00
    float y;      // +0x04
    float z;      // +0x08
    float u;      // +0x0C
    dword color;  // +0x10
    dword back;   // +0x14
    float tw;     // +0x18
    float th;     // +0x1C
};

// Six-face box built by the WS controls on the stack.
struct WS_BOX
{
    TEXTURED_FACE face[6];
};

// Transformed-lit vertex used by the NAVIGATOR/Lightning overlays.
struct D3D_TLVERTEX
{
    float x;
    float y;
    float z;
    float rhw;
    dword color;
    dword color2;
    float u;
    float v;
};

// Trail/marker billboard vertex. Byte-aligned: BLOOD_ITEM stores a 32-entry
// array immediately after its one-byte flag (first record at item+5).
#pragma pack(push, 1)
struct SPRITE_TRAIL_VERTEX
{
    dword unk_00;
    float x;
    float y;
    float z;
    float m_size;
    dword m_rotation;
    dword color;
    dword m_frameIndex;
};

#pragma pack(pop)

// Position/uv/normal vertex shared by the engine geometry mesh queries,
// AlphaBlender and DAMAGE (0x28 bytes).
struct Vertex3DF
{
    float x;         // +0x00
    float y;         // +0x04
    float z;         // +0x08
    float u;         // +0x0C
    float v;         // +0x10
    dword diffuse;   // +0x14
    dword specular;  // +0x18
    float nx;        // +0x1C
    float ny;        // +0x20
    float nz;        // +0x24
};

// Triangle slot descriptor (three vertex indices).
struct Triangle3DF
{
    unsigned short indices[3];
};

#endif
