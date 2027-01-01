#ifndef _NSEA_H_
#define _NSEA_H_

#include <windows.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define NSEA_LOD_GRID_LEVEL_COUNT 5
#define NSEA_MATRIX_ELEMENT_COUNT 9
#define NSEA_CORRECTION_VERTEX_STRIDE 2

#define NSEA_GRID_PLANE_COUNT 5
enum
{
    NSEA_LOD_COUNT = 4,
    NSEA_SPECTRUM_SAMPLES = 1024,
    NSEA_MESH_VERTEX_COUNT = 4485,
    NSEA_MESH_TRIANGLE_COUNT = 8704,
    NSEA_GRID_SIZE = 4096,
    NSEA_MIN_GRID = 8,
    NSEA_LOD_LIMIT = 64,
    NSEA_BASE_GRID = 32
};

inline CVECTOR MakeVec(float x, float y, float z)
{
    CVECTOR vector;
    vector.x = x;
    vector.y = y;
    vector.z = z;
    return vector;
}

struct NSEA_MAT3
{
    float m[NSEA_MATRIX_ELEMENT_COUNT];
};

CVECTOR *__fastcall Vec3Set(CVECTOR *out, float x, float y, float z);
CVECTOR *__fastcall Vec3Div(CVECTOR *out, const CVECTOR *src, float scale);

CVECTOR *__fastcall Mat3MulVec(CVECTOR *out, const NSEA_MAT3 *mat, const CVECTOR *vec);
NSEA_MAT3 *__fastcall Mat3MulMat(NSEA_MAT3 *out, const NSEA_MAT3 *left, const NSEA_MAT3 *right);
NSEA_MAT3 *__fastcall Mat3Scale(NSEA_MAT3 *out, const CVECTOR *scale);

struct NSEA_COMPLEX
{
    float m_re;
    float m_im;

    NSEA_COMPLEX()
    {
    }

    ~NSEA_COMPLEX()
    {
    }

    NSEA_COMPLEX *Copy(const NSEA_COMPLEX *src);
};

struct NSEA_GRID_CELL
{
    NSEA_COMPLEX m_height;
    NSEA_COMPLEX m_normal;

    NSEA_GRID_CELL()
    {
    }

    ~NSEA_GRID_CELL()
    {
    }
};

struct NSEA_LOD
{
    int m_size;
    int m_levels;
    float m_scale;
    float m_angleStep;
    float m_maxHeight;
    float m_minHeight;
    NSEA_COMPLEX *m_spectrum;
    NSEA_GRID_CELL *m_grids[NSEA_LOD_GRID_LEVEL_COUNT];

    void GenerateSpectrum(float angleCount, float amplitudeScale, float windSpeed, float windDirX, float windDirZ);
    void Update(float time);
    void UpdateBounds();
};

inline void NSEA_InitLods(NSEA_LOD *lods);

struct NSEA_VERTEX
{
    CVECTOR pos;
    CVECTOR normal;
    float u;
    float v;
    dword diffuse;
    dword specular;
};

struct NSEA_TRI
{
    dword vertexA;
    dword vertexB;
    dword vertexC;
    long texture;
};

struct NSEA_MESH
{
    dword m_flags;
    NSEA_VERTEX *m_vertices;
    NSEA_TRI *m_triangles;
    int m_vertexCount;
    int m_triangleCount;
};

class NSEA_MID;

class NSEA_MID : public GAME_ENTITY
{
public:
    NSEA_MID()
    {
        NSEA_InitLods(m_lods);
    }

    virtual float GetHeight(dword x, dword z);
    virtual dword GetFlags();
    virtual void SetData(dword, dword, dword, dword, dword);

    int m_gridSize;
    int m_minGrid;
    int m_lodLimit;
    int m_baseGrid;
    float m_cellScale;
    int m_heightTotalBytes;
    byte **m_heightMap;
    int m_lodMax;
    int m_lodMin;
    float m_matrix[NSEA_MATRIX_ELEMENT_COUNT];
    CVECTOR m_cam;
    float m_inv[NSEA_MATRIX_ELEMENT_COUNT];
    CVECTOR m_origin;
    CVECTOR m_planes[NSEA_GRID_PLANE_COUNT];
    long m_material;
    dword unk_21c;
    NSEA_MESH m_mesh;
    dword unk_234;
    int unk_238;
    NSEA_LOD m_lods[NSEA_LOD_COUNT];
};

class NSEA : public NSEA_MID
{
public:
    NSEA();
    virtual ~NSEA();

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);
    virtual float GetHeight(dword x, dword z);

    void UpdateTransform(float x, float y, float z, float ax, float ay, float az, float invTan, float aspect,
                         float viewWidth, float viewHeight);
    float CalcDistanceFactor(CVECTOR point);
    void UpdateLodLevels(CVECTOR min, CVECTOR max);
    int TestPoint(CVECTOR point);
    int TestBox(CVECTOR min, CVECTOR max);
    void BuildQuadtree(int x, int y, int level, int visible);

    char NeighborBottom(int x, int y, int level);
    char NeighborTop(int x, int y, int level);
    char NeighborLeft(int x, int y, int level);
    char NeighborRight(int x, int y, int level);
    char NeighborBottomLeft(int x, int y, int level);
    char NeighborBottomRight(int x, int y, int level);
    char NeighborTopLeft(int x, int y, int level);
    char NeighborTopRight(int x, int y, int level);

    void GeneratePatch(int x, int y, int level);
    void FillPatchVertices(NSEA_VERTEX *verts, int originX, int originZ, int cells, int lod);
    void AddRowCorrection(NSEA_VERTEX *verts, int x, int z, int cells, int lod);
    void AddColumnCorrection(NSEA_VERTEX *verts, int x, int z, int cells, int lod);
    void AddCornerVertex(NSEA_VERTEX *vert, int x, int z, int lod);
    void ColorizeVertices();
    void BuildPatch(int x, int y, int size, int lod, int flags);

    VAPI *m_api;
    SERVICE *m_service;
};

extern float g_nseaTime;

__declspec(dllexport) Entity *CreateEntity();

#endif
