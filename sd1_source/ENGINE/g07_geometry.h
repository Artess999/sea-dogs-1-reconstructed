#ifndef _ENGINE_GEOMETRY_H_
#define _ENGINE_GEOMETRY_H_

#include <windows.h>
#include "ENGINE.h"
#include "g09_layer.h"

struct GeometryVertexKey
{
    dword m_index;
    dword m_pad;
    double m_x;
    double m_y;
    double m_z;
};

struct GeometryTriangle
{
    dword m_id;
    dword m_pad04;
    GeometryVertexKey m_v[3];
    double m_normal[ENGINE_VECTOR_COMPONENT_COUNT];
    double m_d;
};

struct BspNode
{
    BspNode *m_back;
    BspNode *m_front;
    float m_normal[ENGINE_VECTOR_COMPONENT_COUNT];
    float m_d;
    dword m_ids[1];
};

struct BspBuildNode
{
    int m_backCount;
    BspNode *m_record;
    GeometryTriangle **m_frontTriangles;
    GeometryTriangle **m_backTriangles;
    BspBuildNode *m_frontChild;
    BspBuildNode *m_backChild;

    ~BspBuildNode();
    BspNode *Build(GeometryTriangle **triangles, int triangleCount);
};

struct GeometryModelData
{
    int m_groupCount;
    int m_useTriangleScan;
    dword m_unk_08;
    GeometryGroup *m_groups[1];
};

struct GeometryMeshVertex
{
    float m_x;
    float m_y;
    float m_z;
    float m_unk[7];
};

struct GeometryMeshTriangle
{
    dword m_index[4];
};

struct GeometryMesh
{
    dword m_unk_00;
    GeometryMeshVertex *m_vertices;
    GeometryMeshTriangle *m_triangles;
    dword m_unk_0c;
    int m_triangleCount;
};

class PLAYER;

struct GeometryObject
{
    void *m_vtable;
    dword m_id;
    dword m_serviceId;
    dword m_flags;

    union
    {
        int m_cacheIndex;
        GeometryMesh *m_mesh;
    } m_geometry;

    dword m_configId;
    dword m_active;
    dword unk_1C;
    dword m_refId;
    dword unk_24;
    dword m_level;
    byte pad_02C[0x08];
    dword m_linkId;
    byte pad_038[0x08];
    dword m_categoryFlags;
    byte pad_044[0x0c];
    PLAYER *m_owner;
    byte pad_054[0x28];
    dword unk_7C;
    byte pad_080[0x04];
    float m_row0[ENGINE_VECTOR_COMPONENT_COUNT];
    float m_m03;
    float m_row1[ENGINE_VECTOR_COMPONENT_COUNT];
    float m_m13;
    float m_row2[ENGINE_VECTOR_COMPONENT_COUNT];
    float m_m23;
    float m_pos[ENGINE_VECTOR_COMPONENT_COUNT];
    float m_m33;
    byte pad_0C4[0x20];
    float unk_E4;
    byte pad_0E8[0x1c];
    GAME_VECTOR m_angles;
    CVECTOR m_boundsA;
    CVECTOR m_boundsB;
    CVECTOR unk_128;
    float m_radius;
};

class LAYER;
extern SERVER g_server;

class ENGINE_ENTITY;

extern LAYER *g_layerList[ENGINE_LAYER_LIST_CAPACITY];

struct GeometryGroup;

struct CollisionQueryState;
extern CollisionQueryState g_collisionQuery;

struct CollisionQueryWorkspace
{
    byte m_pad_000[0x0c];
    dword m_bspHitTriangleIndex;
    dword m_hitGroupIndex;
    byte m_pad_014[0x34];
    float m_hitNormal[ENGINE_VECTOR_COMPONENT_COUNT];
    byte m_pad_054[4];
    float m_treeHitNormal[ENGINE_VECTOR_COMPONENT_COUNT];
    byte m_pad_064[0x3c];
    dword m_hitTriangleIndex;
    dword m_pad_0a4;
    GeometryGroup **m_activeGroupTable;
    dword m_bspHitGroupIndex;
    float m_treeHitT;
    float m_bestHitDistance;
};

static __inline CollisionQueryWorkspace *CollisionQueryWorkspaceView()
{
    return (CollisionQueryWorkspace *)&g_collisionQuery;
}

#define g_bspHitTriangleIndex (CollisionQueryWorkspaceView()->m_bspHitTriangleIndex)
#define g_hitGroupIndex (CollisionQueryWorkspaceView()->m_hitGroupIndex)
#define g_hitNormal (CollisionQueryWorkspaceView()->m_hitNormal)
#define g_treeHitNormal (CollisionQueryWorkspaceView()->m_treeHitNormal)
#define g_hitTriangleIndex (CollisionQueryWorkspaceView()->m_hitTriangleIndex)
#define g_activeGroupTable (CollisionQueryWorkspaceView()->m_activeGroupTable)
#define g_bspHitGroupIndex (CollisionQueryWorkspaceView()->m_bspHitGroupIndex)
#define g_treeHitT (CollisionQueryWorkspaceView()->m_treeHitT)
#define g_bestHitDistance (CollisionQueryWorkspaceView()->m_bestHitDistance)

struct GeometryVec3
{
    float m_x;
    float m_y;
    float m_z;

    GeometryVec3 *Set(float x, float y, float z);
};

float *__fastcall GeometryScaleVector(float *out, const float *in, float scale);
float *__fastcall GeometryNegateVector(float *out, const float *in);
float *__fastcall GeometrySubtractVector(float *out, const float *left, const float *right);
double __fastcall GeometryLengthSquared(const float *vector);
double __fastcall GeometryDot(const float *left, const float *right);
float *__fastcall GeometryCross(float *out, const float *left, const float *right);

void GeometryNullStub1();
void GeometryNullStub2();
void GeometryNullStub3();
void GeometryNullStub4();

extern GEOMETRY g_geometryCache;
extern const double g_d_zero;
extern const double g_d_one;

extern byte *g_geometryBitBuffer;
extern int g_geometryBitPosition;
extern double *g_candidateNormal;

extern int g_bestTriangleIndex;
extern dword g_tempVertexKey;
extern int g_bestSplitCount;
extern dword g_bestScore;
extern int g_bestBackCount;
extern int g_bestFrontCount;
extern int g_curSplitCount;
extern double g_secondEdgeT;
extern int g_candidateLoop;
extern int g_otherLoop;
extern int g_prevVertexIndex;
extern int g_curScore;
extern int g_frontCount;
extern dword g_planeKey0;
extern dword g_planeKey1;
extern dword g_planeKey2;
extern int g_nodeIdCount;
extern int g_oddVertex;
extern int g_nextVertexKey;
#define ENGINE_VERTEX_DISTANCE_COUNT 3

extern double g_vertexDistances[ENGINE_VERTEX_DISTANCE_COUNT];
extern dword *g_bspIdWrite;
extern double g_candidatePlaneD;
extern GeometryVertexKey g_intersection1;
extern GeometryVertexKey g_intersection2;
extern int g_nextVertexIndex;
extern GeometryTriangle *g_currentTriangle;
extern BspNode *g_bspNodeWrite;
extern GeometryTriangle *g_lastAllocatedTriangle;
extern GeometryTriangle g_planeTriangle;

#endif
