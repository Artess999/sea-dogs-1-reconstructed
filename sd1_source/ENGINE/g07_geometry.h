#ifndef _G07_GEOMETRY_H_
#define _G07_GEOMETRY_H_

#include <windows.h>
#include "ENGINE.h"

// ---------------------------------------------------------------------------
// Geometry data structures used by the ENGINE model parser, BSP builder and
// collision query paths (reference 0x403140..0x4066b0).
// ---------------------------------------------------------------------------

struct GeometryVertexKey
{
    dword  m_index;     // +0x00
    dword  m_pad;       // +0x04
    double m_x;         // +0x08
    double m_y;         // +0x10
    double m_z;         // +0x18
};                      // 0x20

struct GeometryTriangle
{
    dword m_id;                  // +0x00
    dword m_pad04;               // +0x04
    GeometryVertexKey m_v[3];    // +0x08 .. +0x67
    double m_normal[3];          // +0x68 .. +0x7f
    double m_d;                  // +0x80 .. +0x87
};                               // 0x88

struct BspNode
{
    BspNode *m_back;        // +0x00
    BspNode *m_front;       // +0x04
    float    m_normal[3];   // +0x08
    float    m_d;           // +0x14
    dword    m_ids[1];      // +0x18, variable length, last id has high bit set
};

struct BspBuildNode
{
    int               m_backCount;       // +0x00
    BspNode          *m_record;          // +0x04
    GeometryTriangle **m_frontTriangles; // +0x08
    GeometryTriangle **m_backTriangles;  // +0x0c
    BspBuildNode     *m_frontChild;      // +0x10
    BspBuildNode     *m_backChild;       // +0x14

    ~BspBuildNode();
    BspNode *Build(GeometryTriangle **triangles, int count);
};

struct GeometryVertex
{
    float m_x;          // +0x00
    float m_y;          // +0x04
    float m_z;          // +0x08
    float m_unk[7];     // +0x0c .. +0x27
};                      // 0x28

struct GeometryTriangleIndices
{
    word m_index[3];    // 6 bytes per triangle
};

struct GeometryGroup
{
    dword m_unk_00;                     // +0x00
    dword m_unk_04;                     // +0x04
    dword m_vertexCount;                // +0x08
    dword m_triangleCount;              // +0x0c
    byte  m_unk_10[0x44];               // +0x10 .. +0x53
    float m_axisX[3];                   // +0x54
    float m_pad_60;                     // +0x60
    float m_axisY[3];                   // +0x64
    float m_pad_70;                     // +0x70
    float m_axisZ[3];                   // +0x74
    float m_pad_80;                     // +0x80
    float m_origin[3];                  // +0x84
    float m_pad_90;                     // +0x90
    GeometryVertex m_vertices[1];       // +0x94 (variable length)

    GeometryTriangleIndices *GetTriangles()
    {
        return (GeometryTriangleIndices *)&m_vertices[m_vertexCount];
    }
};

struct GeometryModelData
{
    int             m_groupCount;       // +0x00
    int             m_useTriangleScan;  // +0x04
    dword           m_unk_08;           // +0x08
    GeometryGroup  *m_groups[1];        // +0x0c (variable length)
};

struct GeometryMeshVertex
{
    float m_x;          // +0x00
    float m_y;          // +0x04
    float m_z;          // +0x08
    float m_unk[7];     // +0x0c .. +0x27
};                      // 0x28

struct GeometryMeshTriangle
{
    dword m_index[4];   // +0x00 (first three used)
};                      // 0x10

struct GeometryMesh
{
    dword                  m_unk_00;        // +0x00
    GeometryMeshVertex    *m_vertices;      // +0x04
    GeometryMeshTriangle  *m_triangles;     // +0x08
    dword                  m_unk_0c;        // +0x0c
    int                    m_triangleCount; // +0x10
};

struct GeometryObject
{
    dword m_unk_00;                 // +0x00
    dword m_id;                     // +0x04
    dword m_id2;                    // +0x08
    dword m_flags;                  // +0x0c
    union
    {
        int           m_cacheIndex; // +0x10 when flags & 2
        GeometryMesh *m_mesh;       // +0x10 when flags & 0x40
    } m_geometry;                   // +0x10
    dword m_unk_14[8];              // +0x14 .. +0x33
    dword m_id3;                    // +0x34
    byte  m_unk_38[0x4c];           // +0x38 .. +0x83
    float m_row0[3];                // +0x84
    float m_pad_90;                 // +0x90
    float m_row1[3];                // +0x94
    float m_pad_a0;                 // +0xa0
    float m_row2[3];                // +0xa4
    float m_pad_b0;                 // +0xb0
    float m_pos[3];                 // +0xb4
    byte  m_unk_c0[0x74];           // +0xc0 .. +0x133
    float m_radius;                 // +0x134
};

// ---------------------------------------------------------------------------
// Canonical owner interfaces (minimal local views; method names/signatures and
// global decorated names match the owning groups' definitions).
// ---------------------------------------------------------------------------

class LAYER;
class SERVER
{
public:
    byte m_unk_0000[0x478B4];
    LAYER *m_layerPtrs[0x400];
};
extern SERVER g_server;                                 // 0x77dd28 (G01)

class ENGINE_SERVER
{
public:
    int GetCoreIndex(int handle);                       // 0x421d90 (G02)
};

class ENGINE_ENTITY;

class LAYER
{
public:
    ENGINE_ENTITY *GetEntity(int handle);               // 0x4125c0 (G09)

    byte m_pad_0000[0x3d28];                            // +0x0000 .. +0x3d27
    GeometryObject **m_objects;                         // +0x3d28 (G09 m_entities)
    int m_objectCount;                                  // +0x3d2c (G09 m_entityCount)
    int *m_idToObject;                                  // +0x3d30 (G09 m_handleMap)
};

extern LAYER *g_layerList[0x400];                       // 0x7c55dc (G01)

struct G04_TRACK;

class G04_CACHE
{
public:
    int GetFrameCount(int index);                       // 0x410170 (G04)
    G04_TRACK *GetTrack(void **outKeyBase, void **outKeyBase2,
                        int index, int subIndex);       // 0x4101b0 (G04)
};

// G08 owns the shared collision workspace at 0x439e20.  G07 accesses its
// result fields at the same reference offsets through this layout view.
struct CollisionQueryState;
extern CollisionQueryState g_collisionQuery;            // 0x439e20 (G08)

struct G07CollisionWorkspace
{
    byte  m_pad_000[0x0c];                              // +0x00
    dword m_bspHitTriangleIndex;                        // +0x0c (0x439e2c)
    dword m_hitGroupIndex;                              // +0x10 (0x439e30)
    byte  m_pad_014[0x34];                              // +0x14 .. +0x47
    float m_hitNormal[3];                               // +0x48 (0x439e68)
    byte  m_pad_054[4];                                 // +0x54 .. +0x57
    float m_treeHitNormal[3];                           // +0x58 (0x439e78)
    byte  m_pad_064[0x3c];                              // +0x64 .. +0x9f
    dword m_hitTriangleIndex;                           // +0xa0 (0x439ec0)
    dword m_pad_0a4;                                    // +0xa4
    GeometryGroup **m_activeGroupTable;                 // +0xa8 (0x439ec8)
    dword m_bspHitGroupIndex;                           // +0xac (0x439ecc)
    float m_treeHitT;                                   // +0xb0 (0x439ed0)
    float m_bestHitDistance;                            // +0xb4 (0x439ed4)
};

static __inline G07CollisionWorkspace *G07CollisionWorkspaceView()
{
    return (G07CollisionWorkspace *)&g_collisionQuery;
}

// Aliases preserving the reference field names in the G07 implementation.
#define g_bspHitTriangleIndex (G07CollisionWorkspaceView()->m_bspHitTriangleIndex)
#define g_hitGroupIndex (G07CollisionWorkspaceView()->m_hitGroupIndex)
#define g_hitNormal (G07CollisionWorkspaceView()->m_hitNormal)
#define g_treeHitNormal (G07CollisionWorkspaceView()->m_treeHitNormal)
#define g_hitTriangleIndex (G07CollisionWorkspaceView()->m_hitTriangleIndex)
#define g_activeGroupTable (G07CollisionWorkspaceView()->m_activeGroupTable)
#define g_bspHitGroupIndex (G07CollisionWorkspaceView()->m_bspHitGroupIndex)
#define g_treeHitT (G07CollisionWorkspaceView()->m_treeHitT)
#define g_bestHitDistance (G07CollisionWorkspaceView()->m_bestHitDistance)

static __inline GeometryGroup *G07FetchGroup(G04_CACHE *cache,
                                             GeometryVertex **verticesOut,
                                             GeometryTriangleIndices **indicesOut,
                                             int model, int group)
{
    void *vertexData = 0;
    void *indexData = 0;
    G04_TRACK *track = cache->GetTrack(&vertexData, &indexData, model, group);
    *verticesOut = (GeometryVertex *)vertexData;
    *indicesOut = (GeometryTriangleIndices *)indexData;
    return (GeometryGroup *)track;
}

class EngineGeometry : public ENGINE_CACHE
{
public:
    BspNode *LoadGeometry(int model, HANDLE hFile);     // 0x403db0
    double TraceModel(int model, const float *start, const float *end,
                      dword *objectIdOut, dword *groupOut,
                      dword *triangleOut, float *normalOut,
                      char flags, const dword *idList); // 0x404d00
    char TraceMeshTriangles(const float *start, const float *end,
                            int model);                 // 0x4055e0
    char TraceBsp(BspNode *node, const double *start,
                  const double *end);                   // 0x405c70
    char IntersectMesh(GeometryMesh *mesh, const float *start,
                       const float *end);               // 0x406130
};

struct GeometryVec3
{
    float m_x;
    float m_y;
    float m_z;

    GeometryVec3 *Set(float x, float y, float z);       // 0x406550
};

float * __fastcall GeometryScaleVector(float *out, const float *in, float scale); // 0x405c30
float * __fastcall GeometryNegateVector(float *out, const float *in);            // 0x406570
float * __fastcall GeometrySubtractVector(float *out, const float *a, const float *b); // 0x4065b0
double __fastcall GeometryLengthSquared(const float *v);                         // 0x406600
double __fastcall GeometryDot(const float *a, const float *b);                   // 0x406620
float * __fastcall GeometryCross(float *out, const float *a, const float *b);    // 0x406640

// Null stubs in the reference geometry code.
void GeometryNullStub1();                               // 0x404ce0
void GeometryNullStub2();                               // 0x404cf0
void GeometryNullStub3();                               // 0x4066a0
void GeometryNullStub4();                               // 0x4066b0

// ---------------------------------------------------------------------------
// Shared and scratch globals (reference addresses in comments).
// ---------------------------------------------------------------------------

extern ENGINE_CACHE g_geometryCache;                    // 0x7c9388 (z_entry/G01)

extern byte  *g_geometryBitBuffer;                      // 0x439e10
extern int    g_geometryBitPosition;                    // 0x439e14
extern double *g_candidateNormal;                       // 0x439e18

extern int    g_bestTriangleIndex;                      // 0x439cb0
extern dword  g_tempVertexKey;                          // 0x439cb4
extern int    g_bestSplitCount;                         // 0x439cb8
extern dword  g_bestScore;                              // 0x439cbc
extern int    g_bestBackCount;                          // 0x439cc0
extern int    g_bestFrontCount;                         // 0x439cc4
extern int    g_curSplitCount;                          // 0x439cc8
extern double g_secondEdgeT;                            // 0x439cd0
extern int    g_candidateLoop;                          // 0x439cd8
extern int    g_otherLoop;                              // 0x439cdc
extern int    g_prevVertexIndex;                        // 0x439ce0
extern int    g_curScore;                               // 0x439ce4
extern int    g_frontCount;                             // 0x439ce8
extern dword  g_planeKey0;                              // 0x439cec
extern dword  g_planeKey1;                              // 0x439cf0
extern dword  g_planeKey2;                              // 0x439cf4
extern int    g_nodeIdCount;                            // 0x439cf8
extern int    g_oddVertex;                              // 0x439cfc
extern int    g_nextVertexKey;                          // 0x439d00
extern double g_vertexDistances[3];                     // 0x439d08
extern dword *g_bspIdWrite;                             // 0x439d20
extern double g_candidatePlaneD;                        // 0x439d28
extern GeometryVertexKey g_intersection1;               // 0x439d30
extern GeometryVertexKey g_intersection2;               // 0x439d50
extern int    g_nextVertexIndex;                        // 0x439d74
extern GeometryTriangle *g_currentTriangle;             // 0x439d78
extern BspNode *g_bspNodeWrite;                         // 0x439d80
extern GeometryTriangle *g_lastAllocatedTriangle;       // 0x439d84
extern GeometryTriangle g_planeTriangle;                // 0x439d88

#endif
