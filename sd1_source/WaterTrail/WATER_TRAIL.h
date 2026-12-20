#ifndef _WATER_TRAIL_H_
#define _WATER_TRAIL_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "log.h"

// ---- engine interfaces used by the module -------------------------------

// The coordinator entity returned by v40("coordinator","coordinator"): the
// three methods called here are at slots 11, 13 and 15.  The other slots are
// unknown placeholders that keep the reference vtable offsets.
class WATER_TRAIL_COORDINATOR
{
public:
    virtual ~WATER_TRAIL_COORDINATOR();
    virtual void unkSlot04();
    virtual void unkSlot08();
    virtual void unkSlot0C();
    virtual void unkSlot10();
    virtual void unkSlot14();
    virtual void unkSlot18();
    virtual void unkSlot1C();
    virtual void unkSlot20();
    virtual void unkSlot24();
    virtual void unkSlot28();
    virtual float GetValue(dword id);
    virtual void unkSlot30();
    virtual void SetValue(dword id);
    virtual void unkSlot38();
    virtual void GetColor(dword id, float *color);
};

// The sea entity returned by v40("sea",0): WaveHeight is at slot 11
// (vtable offset 0x2C). Its mesh description pointer is at +0x10.  The other
// slots are unknown placeholders that keep the reference vtable offsets.
class TRAIL_SEA
{
public:
    virtual ~TRAIL_SEA();
    virtual void unkSlot04();
    virtual void unkSlot08();
    virtual void unkSlot0C();
    virtual void unkSlot10();
    virtual void unkSlot14();
    virtual void unkSlot18();
    virtual void unkSlot1C();
    virtual void unkSlot20();
    virtual void unkSlot24();
    virtual void unkSlot28();
    virtual float WaveHeight(float x, float z);

    byte pad_04[0x0C];  // +0x04 .. +0x0F
    void *m_mesh;       // +0x10
};

struct TRAIL_MESH_VERTEX
{
    float x;            // +0x00
    float y;            // +0x04
    float z;            // +0x08
    byte unk_0C[0x0C];  // +0x0C .. +0x17
    float u;            // +0x18
    float v;            // +0x1C
    dword diffuse;      // +0x20
    dword specular;     // +0x24
};

struct TRAIL_FACE
{
    int index0;  // +0x00
    int index1;  // +0x04
    int index2;  // +0x08
    int pad;     // +0x0C
};

struct TRAIL_SEA_MESH
{
    byte pad_00[4];               // +0x00
    TRAIL_MESH_VERTEX *vertices;  // +0x04
    TRAIL_FACE *faces;            // +0x08
    byte pad_0C[4];               // +0x0C
    int faceCount;                // +0x10
};

struct TRAIL_PARTICLES_MESH
{
    byte pad_00[0x10];     // +0x00 .. +0x0F
    TRAIL_SEA_MESH *mesh;  // +0x10
};

struct TRAIL_WORLD_SYSTEM
{
    byte pad_000[0x51C];  // +0x000 .. +0x51B
    dword state;          // +0x51C
};

struct TRAIL_WORLD_ENTITY
{
    byte pad_00[0x0C];   // +0x000 .. +0x00B
    dword flags;         // +0x00C
    byte pad_10[0x40];   // +0x010 .. +0x04F
    void *system;        // +0x050
    byte pad_54[0x30];   // +0x054 .. +0x083
    float matrix[16];    // +0x084 .. +0x0C3
    byte pad_C4[0x54];   // +0x0C4 .. +0x117
    float meshOffsetZ;   // +0x118
    float boxX;          // +0x11C
    float boxY;          // +0x120
    float boxZ;          // +0x124
    byte pad_128[0x18];  // +0x128 .. +0x13F
    float x;             // +0x140
    float pad_144;       // +0x144
    float z;             // +0x148
    float pad_14C;       // +0x14C
    float angle;         // +0x150
    byte pad_154[0x48];  // +0x154 .. +0x19B
    float speed;         // +0x19C
};

struct TRAIL_VIEW
{
    byte pad_00[0x18];  // +0x000 .. +0x017
    float x;            // +0x018
    byte pad_1C[0x04];  // +0x01C .. +0x01F
    float z;            // +0x020
    byte pad_24[0x20];  // +0x024 .. +0x043
    float fovTan;       // +0x044
    byte pad_48[0x0C];  // +0x048 .. +0x053
    int viewWidth;      // +0x054
};

// ---- object layouts ------------------------------------------------------

class TRAIL_CORE_VERTEX
{
public:
    dword unk_00;   // +0x00
    float x;        // +0x04
    float y;        // +0x08
    float z;        // +0x0C
    float size;     // +0x10
    float rotation;  // +0x14
    dword diffuse;  // +0x18
    dword unk_1C;   // +0x1C
};

class TRAIL_CLIP_VERTEX
{
public:
    float x;      // +0x00
    float y;      // +0x04
    float z;      // +0x08
    float dist;   // +0x0C
    byte flag;    // +0x10
    byte pad[3];  // +0x11 .. +0x13

    void CopyXYZ(const TRAIL_CLIP_VERTEX &src);
};

struct TRAIL_LINE
{
    float nx;  // +0x00
    float nz;  // +0x04
    float d;   // +0x08

    float Eval(const TRAIL_CLIP_VERTEX &vertex) const;
    float Eval(float x, float z) const;
};

struct TRAIL_TRIANGLE_RECORD
{
    TRAIL_MESH_VERTEX vertices[3];  // +0x00 .. +0x77
};

struct TRAIL_INDEX
{
    dword i0;       // +0x00
    dword i1;       // +0x04
    dword i2;       // +0x08
    dword texture;  // +0x0C
};

struct TRAIL_RENDER_DESC
{
    dword unk_00;                 // +0x00
    TRAIL_MESH_VERTEX *vertices;  // +0x04
    TRAIL_INDEX *indices;         // +0x08
    dword vertexCount;            // +0x0C
    dword triangleCount;          // +0x10
    dword unk_14;                 // +0x14
    dword unk_18;                 // +0x18
    dword candidateCount;         // +0x1C
    float matrix[16];             // +0x20 .. +0x5F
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
    void Append(TRAIL_CORE_VERTEX *buffer, int *count, float alpha, float *color);

    float x;            // +0x04
    float y;            // +0x08
    float z;            // +0x0C
    float vx;           // +0x10
    float vz;           // +0x14
    float life;         // +0x18
    float age;          // +0x1C
    float invLife;      // +0x20
    float arcHeight;    // +0x24
    float baseSize;     // +0x28
    float pointSize;    // +0x2C
    float opacity;      // +0x30
    float trailOffset;  // +0x34
    float rotation;     // +0x38
    byte active;        // +0x3C
    byte autoSize;      // +0x3D
    byte pad_3E[2];     // +0x3E .. +0x3F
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

    dword m_counts[64];                 // +0x004 .. +0x103
    TRAIL_POINT m_points[128];          // +0x104 .. +0x2103
    TRAIL_CORE_VERTEX m_vertices[256];  // +0x2104 .. +0x4103
    dword accumTime;                    // +0x4104
    float pointSize;                    // +0x4108
    byte started;                       // +0x410C
    byte pad_410D[3];                   // +0x410D .. +0x410F
    float lastX;                        // +0x4110
    float lastZ;                        // +0x4114
    dword spawnInterval;                // +0x4118
};

class TRAIL_PARTICLE
{
public:
    TRAIL_PARTICLE();
    virtual ~TRAIL_PARTICLE();

    void Update(int delta);
    void Render(SERVICE *renderer, float alpha, float *color);

    float x;               // +0x04
    float z;               // +0x08
    float dirSin;          // +0x0C
    float dirCos;          // +0x10
    float opacity;         // +0x14
    float leftX;           // +0x18
    float leftZ;           // +0x1C
    float rightX;          // +0x20
    float rightZ;          // +0x24
    float widthScale;      // +0x28
    float timeScale;       // +0x2C
    int age;               // +0x30
    float life;            // +0x34
    float radius;          // +0x38
    float heightOffset;    // +0x3C
    float fadeIn;          // +0x40
    float fadeRate;        // +0x44
    TRAIL_PARTICLE *next;  // +0x48
    TRAIL_PARTICLE *prev;  // +0x4C
};

class WATER_TRAIL_BASE : public Entity
{
public:
    WATER_TRAIL_BASE();

    virtual dword Init(void *api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword, dword);
    virtual dword ProcessMessage(MESSAGE *message);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5);

    dword m_id;          // +0x004
    dword unk_08;        // +0x008
    dword m_flags;       // +0x00C
    long m_handle;       // +0x010
    dword unk_14;        // +0x014
    dword unk_18;        // +0x018
    dword unk_1C;        // +0x01C
    dword m_targetId;    // +0x020
    dword unk_24;        // +0x024
    dword unk_28;        // +0x028
    byte pad_2C[0x08];   // +0x02C .. +0x033
    dword unk_34;        // +0x034
    byte pad_38[0x08];   // +0x038 .. +0x03F
    dword unk_40;        // +0x040
    byte pad_44[0x0C];   // +0x044 .. +0x04F
    void *unk_50;        // +0x050
    byte pad_54[0x30];   // +0x054 .. +0x083
    float m_matrix[16];  // +0x084 .. +0x0C3
    byte pad_C4[0x40];   // +0x0C4 .. +0x103
    dword unk_104[3];    // +0x104 .. +0x10F
    byte pad_110[0x24];  // +0x110 .. +0x133
    float m_radius;      // +0x134
    byte pad_138[0x08];  // +0x138 .. +0x13F
    float m_value[6];    // +0x140 .. +0x157
};

class WATER_TRAIL : public WATER_TRAIL_BASE
{
public:
    virtual ~WATER_TRAIL()
    {
    }

    virtual dword Init(void *api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword delta, dword viewIndex);
    virtual dword ProcessMessage(MESSAGE *message);

    void UpdateTrail(dword delta);
    void ResetTrail();

    VAPI *m_api;                          // +0x158
    SERVICE *m_service2;                  // +0x15C
    WATER_TRAIL_COORDINATOR *m_service3;  // +0x160
    WATER_TRAIL_CORE m_core;              // +0x164 .. +0x427F
    TRAIL_PARTICLE m_particles[32];       // +0x4280 .. +0x4C7F
    TRAIL_WORLD_ENTITY *shipEntity;       // +0x4C80
    TRAIL_WORLD_ENTITY *emitterEntity;    // +0x4C84
    dword spawnElapsed;                   // +0x4C88
    dword spawnInterval;                  // +0x4C8C
    dword unk_4C90;                       // +0x4C90
    float anchorX;                        // +0x4C94
    float anchorZ;                        // +0x4C98
    float sternOffset;                    // +0x4C9C
    float spawnDistanceFactor;            // +0x4CA0
    byte enabled;                         // +0x4CA4
    byte pad_4CA5[3];                     // +0x4CA5 .. +0x4CA7
    float localAx;                        // +0x4CA8
    float localAy;                        // +0x4CAC
    float localAz;                        // +0x4CB0
    float localBx;                        // +0x4CB4
    float localBy;                        // +0x4CB8
    float localBz;                        // +0x4CBC
    dword unk_4CC0;                       // +0x4CC0
    float configuredTrailOffset;          // +0x4CC4
    float configuredBaseSize;             // +0x4CC8

    WATER_TRAIL()
    {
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

// ---- module data ---------------------------------------------------------

extern int g_frothTexture;
extern char g_frothTextureName[];
extern int g_trailTexture;
extern TRAIL_CLIP_VERTEX *g_polyCur;
extern TRAIL_CLIP_VERTEX *g_polyOut;
extern char g_trailTextureName[];
extern char g_coordinatorType[];
extern char g_coordinatorClass[];
extern char g_seaName[];

extern TRAIL_SEA *g_sea;
extern dword g_unk_bb24;
extern TRAIL_LINE g_lineB;
extern dword g_polyCount;
extern TRAIL_TRIANGLE_RECORD g_renderTriangles[2048];
extern TRAIL_LINE g_edge2Line;
extern dword g_unk_47B44;
extern TRAIL_INDEX g_indices[2048];
extern TRAIL_LINE g_edge1Line;
extern int g_candidates[8096];
extern float g_centerDistanceB;
extern float g_edgeLengthScale;
extern dword g_projectionMode;
extern float g_centerDistanceA;
extern dword g_unk_579E4;
extern TRAIL_CLIP_VERTEX g_polyBufferA[16];
extern TRAIL_CLIP_VERTEX g_polyBufferB[16];
extern float g_centerX;
extern float g_centerZ;
extern TRAIL_LINE g_lineA;
extern dword g_unk_57C7C;
extern TRAIL_RENDER_DESC g_renderDesc;
extern TRAIL_SEA *g_seaObject;
extern float *g_colorPtr;
extern byte g_unk_57CE8[0x204];
extern byte g_dropCandidate;

// ---- helpers -------------------------------------------------------------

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
