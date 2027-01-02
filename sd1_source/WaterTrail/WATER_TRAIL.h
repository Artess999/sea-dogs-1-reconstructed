#ifndef _WATER_TRAIL_H_
#define _WATER_TRAIL_H_

#include "d_types.h"
#include "camera.h"
#include "entity.h"
#include "game_entity.h"
#include "ship_entity.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "log.h"
#include "engine_views.h"
#include "sea_entity.h"
#include "coordinator.h"

#define WATERTRAIL_COUNT_TABLE_CAPACITY 64
#define WATERTRAIL_POINT_COUNT 128
#define WATERTRAIL_PARTICLE_COUNT 32
#define WATERTRAIL_RENDER_TRIANGLE_CAPACITY 2048
#define WATERTRAIL_INDEX_CAPACITY 2048

#define WATERTRAIL_CANDIDATE_CAPACITY 8096
#define WATERTRAIL_POLY_BUFFER_CAPACITY 16

#define WATERTRAIL_MATRIX_ELEMENT_COUNT 16
struct TRAIL_MESH_VERTEX
{
    float x;
    float y;
    float z;
    byte unk_0C[0x0C];
    float u;
    float v;
    dword diffuse;
    dword specular;
};

struct TRAIL_FACE
{
    int index0;
    int index1;
    int index2;
    int pad;
};

struct TRAIL_SEA_MESH
{
    dword flags;
    TRAIL_MESH_VERTEX *vertices;
    TRAIL_FACE *faces;
    int vertexCount;
    int faceCount;
};

struct TRAIL_WORLD_ENTITY : GAME_ENTITY
{
    SHIP_STATE m_state;
};

class TRAIL_CORE_VERTEX
{
public:
    dword unk_00;
    float x;
    float y;
    float z;
    float size;
    float rotation;
    dword diffuse;
    dword unk_1C;
};

class TRAIL_CLIP_VERTEX
{
public:
    float x;
    float y;
    float z;
    float dist;
    byte flag;
    byte pad[3];

    void CopyXYZ(const TRAIL_CLIP_VERTEX &src);
};

struct TRAIL_LINE
{
    float nx;
    float nz;
    float offset;

    float Eval(const TRAIL_CLIP_VERTEX &vertex) const;
    float Eval(float x, float z) const;
};

struct TRAIL_TRIANGLE_RECORD
{
    TRAIL_MESH_VERTEX vertices[3];
};

struct TRAIL_INDEX
{
    dword index0;
    dword index1;
    dword index2;
    long texture;
};

struct TRAIL_RENDER_DESC
{
    dword m_flags;
    TRAIL_MESH_VERTEX *vertices;
    TRAIL_INDEX *indices;
    dword vertexCount;
    dword triangleCount;
    dword unk_14;
    dword unk_18;
    dword candidateCount;
};

class WATER_TRAIL;
class TRAIL_POINT;
class TRAIL_PARTICLE;

class TRAIL_POINT
{
public:
    TRAIL_POINT();
    virtual ~TRAIL_POINT();

    int Reset(int slotIndex, float x, float z, float power, float sinv, float cosv, float size, float pAx, float pAz);
    void Update(float delta);
    void Append(TRAIL_CORE_VERTEX *buffer, int *pointCount, float alpha, float *color);

    float x;
    float y;
    float z;
    float vx;
    float vz;
    float life;
    float age;
    float invLife;
    float arcHeight;
    float baseSize;
    float pointSize;
    float opacity;
    float trailOffset;
    float rotation;
    byte active;
    byte autoSize;
    byte pad_3E[2];
};

class WATER_TRAIL_CORE
{
public:
    WATER_TRAIL_CORE();
    virtual ~WATER_TRAIL_CORE();

    void Update(dword delta, float *pointA, float *pointB, float sinv, float cosv, float power);
    int Spawn(int trailIndex, float x, float z, float power, float sinv, float cosv, float size, float pAx, float pAz);
    void Render(SERVICE *renderer, float alpha, float *color);
    void SetTrailOffset(float value);
    void SetBaseSize(float value);

    dword m_counts[WATERTRAIL_COUNT_TABLE_CAPACITY];
    TRAIL_POINT m_points[128];
    TRAIL_CORE_VERTEX m_vertices[256];
    dword accumTime;
    float pointSize;
    byte started;
    byte pad_410D[3];
    float lastX;
    float lastZ;
    dword spawnInterval;
};

class TRAIL_PARTICLE
{
public:
    TRAIL_PARTICLE();
    virtual ~TRAIL_PARTICLE();

    void Update(int delta);
    void Render(SERVICE *renderer, float alpha, float *color);

    float x;
    float z;
    float dirSin;
    float dirCos;
    float opacity;
    float leftX;
    float leftZ;
    float rightX;
    float rightZ;
    float widthScale;
    float timeScale;
    int age;
    float life;
    float radius;
    float heightOffset;
    float fadeIn;
    float fadeRate;
    TRAIL_PARTICLE *next;
    TRAIL_PARTICLE *prev;
};

class WATER_TRAIL : public GAME_ENTITY
{
public:
    virtual ~WATER_TRAIL()
    {
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long viewIndex);
    virtual long ProcessMessage(LPBYTE pData);

    void UpdateTrail(dword delta);
    void ResetTrail();

    VAPI *m_api;
    SERVICE *m_renderService;
    COORDINATOR *m_coordinator;
    WATER_TRAIL_CORE m_core;
    TRAIL_PARTICLE m_particles[WATERTRAIL_PARTICLE_COUNT];
    TRAIL_WORLD_ENTITY *shipEntity;
    TRAIL_WORLD_ENTITY *emitterEntity;
    dword spawnElapsed;
    dword spawnInterval;
    dword unk_4C90;
    float anchorX;
    float anchorZ;
    float sternOffset;
    float spawnDistanceFactor;
    byte enabled;
    byte pad_4CA5[3];
    float localAx;
    float localAy;
    float localAz;
    float localBx;
    float localBy;
    float localBz;
    dword unk_4CC0;
    float configuredTrailOffset;
    float configuredBaseSize;

    WATER_TRAIL()
    {
        m_api = 0;
        m_renderService = 0;
        m_coordinator = 0;
        shipEntity = 0;
        emitterEntity = 0;
        spawnElapsed = 0;
        sternOffset = 0.0f;
        enabled = 0;
        spawnDistanceFactor = 1.0f;
        configuredTrailOffset = 1.0f;
        configuredBaseSize = 1.0f;
        spawnInterval = 100;
        unk_4CC0 = 200;
    }
};

extern int g_frothTexture;
extern int g_trailTexture;
extern TRAIL_CLIP_VERTEX *g_polyCur;
extern TRAIL_CLIP_VERTEX *g_polyOut;

extern SEA *g_sea;
extern dword g_unk_bb24;
extern TRAIL_LINE g_lineB;
extern dword g_polyCount;
extern TRAIL_TRIANGLE_RECORD g_renderTriangles[WATERTRAIL_RENDER_TRIANGLE_CAPACITY];
extern TRAIL_LINE g_edge2Line;
extern dword g_unk_47B44;
extern TRAIL_INDEX g_indices[WATERTRAIL_INDEX_CAPACITY];
extern TRAIL_LINE g_edge1Line;
extern int g_candidates[WATERTRAIL_CANDIDATE_CAPACITY];
extern float g_centerDistanceB;
extern float g_edgeLengthScale;
extern dword g_projectionMode;
extern float g_centerDistanceA;
extern dword g_unk_579E4;
extern TRAIL_CLIP_VERTEX g_polyBufferA[WATERTRAIL_POLY_BUFFER_CAPACITY];
extern TRAIL_CLIP_VERTEX g_polyBufferB[WATERTRAIL_POLY_BUFFER_CAPACITY];
extern float g_centerX;
extern float g_centerZ;
extern TRAIL_LINE g_lineA;
extern dword g_unk_57C7C;
extern TRAIL_RENDER_DESC g_renderDesc;
extern float g_trailMatrix[WATERTRAIL_MATRIX_ELEMENT_COUNT];
extern SEA *g_seaObject;
extern float *g_colorPtr;
extern byte g_unk_57CE8[0x204];
extern byte g_dropCandidate;

void __fastcall IntersectClipVertices(const TRAIL_CLIP_VERTEX *first, const TRAIL_CLIP_VERTEX *second,
                                      TRAIL_CLIP_VERTEX *out);
void __fastcall ProjectVertexToLines(const TRAIL_MESH_VERTEX *vertex, float *outAx, float *outAz, float *outBx,
                                     float *outBz, const TRAIL_LINE *lineA, const TRAIL_LINE *lineB);
void __fastcall ProjectVertexToEdges(TRAIL_MESH_VERTEX *vertex, TRAIL_PARTICLE *refParticle, TRAIL_PARTICLE *);
void __fastcall FinishVertexUV(TRAIL_MESH_VERTEX *vertex, TRAIL_PARTICLE *, TRAIL_PARTICLE *);
byte __fastcall ClipPolygon(TRAIL_LINE *line);
int __fastcall BuildStrip(TRAIL_PARTICLE *prevParticle, TRAIL_PARTICLE *currParticle, TRAIL_MESH_VERTEX *vertices,
                          TRAIL_FACE *faces, float heightOffset);

#endif
