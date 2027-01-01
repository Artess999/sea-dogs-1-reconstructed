#ifndef _FACE_H_
#define _FACE_H_

#include "d_types.h"

#define TEXTURED_QUAD_FACE_COUNT 6

struct TEXTURED_FACE
{
    float x;
    float y;
    float u;
    float v;
    dword color;
    dword back;
    float a;
    float b;
};

struct TEXTURED_SPRITE_FACE
{
    float x;
    float y;
    float u;
    float v;
    dword color;
    dword back;
    float tw;
    float th;
};

struct TEXTURED_VERTEX3
{
    float x;
    float y;
    float z;
    float u;
    dword color;
    dword back;
    float tw;
    float th;
};

struct WS_BOX
{
    TEXTURED_FACE face[TEXTURED_QUAD_FACE_COUNT];
};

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

struct Vertex3DF
{
    float x;
    float y;
    float z;
    float u;
    float v;
    dword diffuse;
    dword specular;
    float nx;
    float ny;
    float nz;
};

struct Triangle3DF
{
    unsigned short indices[3];
};

#endif
