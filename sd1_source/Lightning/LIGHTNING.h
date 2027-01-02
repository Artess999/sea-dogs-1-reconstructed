#ifndef _LIGHTNING_H_
#define _LIGHTNING_H_

#include "d_types.h"
#include "camera.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

#define LIGHTNING_VERTEX_CAPACITY 1024
#define LIGHTNING_TRIANGLE_CAPACITY 512
#define LIGHTNING_SEGMENT_VERTEX_COUNT 8
#define LIGHTNING_SEGMENT_TRIANGLE_COUNT 4

#define LIGHTNING_POINT_CAPACITY 128
struct LIGHTNING_VERTEX
{
    CVECTOR pos;
    float m_normalX;
    float m_normalY;
    float m_normalZ;
    float u;
    float v;
    dword color;
    dword color2;
};

struct LIGHTNING_TRIANGLE
{
    int m_vertex0;
    int m_vertex1;
    int m_vertex2;
    long texture;
};

struct LIGHTNING_MESH
{
    dword m_flags;
    LIGHTNING_VERTEX *m_vertices;
    LIGHTNING_TRIANGLE *m_triangles;
    int m_vertexCount;
    int m_triangleCount;
    int unk_14;
    int unk_18;
};

struct LIGHTNING_QUAD
{
    char pad_00[0x08];
    int m_kind;
    CVECTOR pos;
    char pad_18[0x0C];
    CVECTOR color;
    float m_scale;
    int m_exponent;
};

class LIGHTNING : public GAME_ENTITY
{
public:
    LIGHTNING();
    virtual ~LIGHTNING();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long);

    void GenerateStrike();
    void AddSegment(CVECTOR start, CVECTOR end);
    void DrawThunder(dword mode);

    dword m_timer;
    long m_handle;
    long m_texture;
    dword unk_164;
    int m_pointCount;
    int m_life;
    int m_progress;
    int m_triangleCursor;
    int m_vertexCursor;
    byte m_active;
    byte m_quadVisible;
    byte m_thunder;
    byte pad_17F;

    CVECTOR m_points[LIGHTNING_POINT_CAPACITY];
    LIGHTNING_VERTEX m_vertices[LIGHTNING_VERTEX_CAPACITY];
    LIGHTNING_TRIANGLE m_triangles[LIGHTNING_TRIANGLE_CAPACITY];
    LIGHTNING_MESH m_mesh;
    ENGINE_CAMERA_RECORD *m_view;
    VAPI *m_api;
    SERVICE *m_service;
    SOUND_API *m_sound;
};

#endif
