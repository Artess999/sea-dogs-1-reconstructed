#ifndef _TORNADO_H_
#define _TORNADO_H_

#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "d_types.h"
#include "engine_views.h"
#include "coordinator.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

#define TORNADO_SMOKE_PARTICLE_STATE_COUNT 256

enum
{
    TORNADO_SMOKE_RINGS = 17,
    TORNADO_SMOKE_RADIALS = 24,
    TORNADO_SMOKE_CELL_COLUMNS = 16,
    TORNADO_SMOKE_CELL_ROWS = TORNADO_SMOKE_RADIALS - 1,
    TORNADO_SMOKE_VERTEX_COUNT = TORNADO_SMOKE_RADIALS * TORNADO_SMOKE_RINGS,
    TORNADO_SMOKE_CELL_COUNT = TORNADO_SMOKE_CELL_ROWS * TORNADO_SMOKE_CELL_COLUMNS,
    TORNADO_SMOKE_TRIANGLES_PER_CELL = 2
};

struct TORNADO_PARTICLE_VERTEX
{
    dword unk_00;
    float x;
    float y;
    float z;
    float size;
    dword unk_14;
    dword color;
    dword frame;
};

struct TORNADO_PARTICLE_STATE
{
    float radius;
    float radialVelocity;
    float angle;
    float angularVelocity;
    float height;
    float verticalVelocity;
    float age;
};

class TORNADO_PARTICLES
{
public:
    TORNADO_PARTICLES();
    virtual ~TORNADO_PARTICLES();

    void Update(float delta, float x, float z);

    TORNADO_PARTICLE_VERTEX m_vertices[TORNADO_SMOKE_PARTICLE_STATE_COUNT];
    TORNADO_PARTICLE_STATE m_states[TORNADO_SMOKE_PARTICLE_STATE_COUNT];
    float m_spawnTimer;
    dword m_vertexCount;
};

struct TORNADO_RING
{
    float sinAngle;
    float cosAngle;
    float u;
    float scale;
};

struct TORNADO_RADIAL
{
    float param;
    float power6;
    float radius;
    float wobble;
    dword unk_10;
    float height;
    float brightness;
};

struct TORNADO_SMOKE_VERTEX
{
    float x;
    float y;
    float z;
    dword unk_0C;
    dword unk_10;
    dword unk_14;
    float tw;
    float th;
    dword color;
    dword back;
};

struct TORNADO_SMOKE_CELL
{
    dword index0;
    dword index1;
    dword index2;
    dword texture0;
    dword index3;
    dword index4;
    dword index5;
    dword texture1;
};

struct TORNADO_SMOKE_MESH
{
    dword m_flags;
    void *vertices;
    void *cells;
    dword vertexCount;
    dword cellCount;
    dword unk_14;
    dword unk_18;
};

class TORNADO_SMOKE
{
public:
    TORNADO_SMOKE(int texture);
    void Update(float delta);

    TORNADO_RING m_rings[TORNADO_SMOKE_RINGS];
    TORNADO_RADIAL m_radial[TORNADO_SMOKE_RADIALS];
    char pad_3B0[0x1200];
    TORNADO_SMOKE_VERTEX m_vertices[TORNADO_SMOKE_VERTEX_COUNT];
    TORNADO_SMOKE_CELL m_cells[TORNADO_SMOKE_CELL_COUNT];
    TORNADO_SMOKE_MESH m_mesh;
    float m_texScrollU;
    float m_texScrollV;
    float m_ringPhase;
    float m_radialPhase;
    float m_ringDriftAngle;
    float m_radialDriftAngle;
    float m_brightnessPhase;
    float m_offsetX;
    float m_offsetZ;
};

class TORNADO : public GAME_ENTITY
{
public:
    TORNADO();

    virtual ~TORNADO();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    void ResetWind();

    VAPI *m_api;
    SERVICE *m_renderer;
    SOUND_API *m_soundService;
    COORDINATOR *m_coordinator;
    TORNADO_SMOKE *m_smoke;
    TORNADO_PARTICLES m_particles;
    float m_windX;
    float m_windZ;
    dword m_accumMs;
    float m_windTimer;
};

#endif
