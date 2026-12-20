#ifndef _FACE_H_
#define _FACE_H_

#include "d_types.h"

// The 32-byte textured quad vertex shared by the WS controls and the other
// 2D/3D screen-facing modules.
struct TEXTURED_FACE
{
    float x;        // +0x00
    float y;        // +0x04
    float u;        // +0x08
    float v;        // +0x0C
    dword color;    // +0x10
    dword back;     // +0x14
    float a;        // +0x18
    float b;        // +0x1C
};

// Sprite variant carrying texture width/height instead of the generic a/b pair.
struct TEXTURED_SPRITE_FACE
{
    float x;        // +0x00
    float y;        // +0x04
    float u;        // +0x08
    float v;        // +0x0C
    dword color;    // +0x10
    dword back;     // +0x14
    float tw;       // +0x18
    float th;       // +0x1C
};

// Textured quad with a z coordinate (particles, fire, sky and shelves).
struct TEXTURED_VERTEX3
{
    float x;        // +0x00
    float y;        // +0x04
    float z;        // +0x08
    float u;        // +0x0C
    dword color;    // +0x10
    dword back;     // +0x14
    float tw;       // +0x18
    float th;       // +0x1C
};

// Six-face box built by the WS controls on the stack.
struct WS_BOX
{
    TEXTURED_FACE face[6];

    void Setup(RECT_F rect);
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

// Trail/marker billboard vertex.
struct SPRITE_TRAIL_VERTEX
{
    dword m_00;
    float x;
    float y;
    float z;
    float u;
    dword m_14;
    dword color;
    dword m_1C;
};

// Position/normal/uv vertex used by AlphaBlender and DAMAGE.
struct MESH_VERTEX
{
    float x;
    float y;
    float z;
    float u;
    float v;
    float unk_14;
    float unk_18;
    float nx;
    float ny;
    float nz;
};

#endif
