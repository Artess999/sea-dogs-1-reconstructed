#ifndef _NSEA_H_
#define _NSEA_H_

#include <windows.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// ---------------------------------------------------------------------------
// Module-local math helpers.  The 3x3 matrix is stored row-major, as in the
// reference: out.x = m[0]*v.x + m[1]*v.y + m[2]*v.z, and so on.
// ---------------------------------------------------------------------------

struct NSEA_VEC3
{
    float x;
    float y;
    float z;

    NSEA_VEC3 * Copy(const NSEA_VEC3 * src);
};

inline NSEA_VEC3 MakeVec(float a, float b, float c)
{
    NSEA_VEC3 v;
    v.x = a;
    v.y = b;
    v.z = c;
    return v;
}

struct NSEA_MAT3
{
    float m[9];
};

NSEA_VEC3 * __fastcall Vec3Set(NSEA_VEC3 * out, float x, float y, float z);
NSEA_VEC3 * __fastcall Vec3Div(NSEA_VEC3 * out, const NSEA_VEC3 * src,
                               float scale);

NSEA_VEC3 * __fastcall Mat3MulVec(NSEA_VEC3 * out, const NSEA_MAT3 * m,
                                  const NSEA_VEC3 * v);
NSEA_MAT3 * __fastcall Mat3MulMat(NSEA_MAT3 * out, const NSEA_MAT3 * a,
                                  const NSEA_MAT3 * b);
NSEA_MAT3 * __fastcall Mat3Scale(NSEA_MAT3 * out, const NSEA_VEC3 * s);

// ---------------------------------------------------------------------------
// Wave grids.  The 8-byte element is a complex coefficient of the static
// wave spectrum; the 16-byte element carries two complex values (height and
// normal/slope) in the spatial domain.
// ---------------------------------------------------------------------------

struct NSEA_COMPLEX
{
    float m_re;             // +0x00
    float m_im;             // +0x04

    NSEA_COMPLEX() {}
    ~NSEA_COMPLEX() {}
    NSEA_COMPLEX * Copy(const NSEA_COMPLEX * src);
};

struct NSEA_GRID_CELL
{
    NSEA_COMPLEX m_height;  // +0x00 height (re), phase (im)
    NSEA_COMPLEX m_normal;  // +0x08 slope normal X (re), Z (im)

    NSEA_GRID_CELL() {}
    ~NSEA_GRID_CELL() {}
};

struct NSEA_LOD
{
    int m_size;             // +0x00 grid side (32)
    int m_levels;           // +0x04 mip levels (5)
    float m_scale;          // +0x08
    float m_angleStep;      // +0x0c
    float m_maxHeight;      // +0x10
    float m_minHeight;      // +0x14
    NSEA_COMPLEX *m_spectrum;       // +0x18
    NSEA_GRID_CELL *m_grids[5];     // +0x1c .. +0x2c

    void GenerateSpectrum(float a2, float a3, float a4, float a5, float a6);
    void Update(float time);
    void UpdateBounds();
};

// ---------------------------------------------------------------------------
// Mesh records submitted through SERVICE::v13.
// ---------------------------------------------------------------------------

struct NSEA_VERTEX
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
    float nx;               // +0x0c
    float ny;               // +0x10
    float nz;               // +0x14
    float u;                // +0x18
    float v;                // +0x1c
    dword diffuse;          // +0x20
    dword specular;         // +0x24
};

struct NSEA_TRI
{
    dword a;                // +0x00
    dword b;                // +0x04
    dword c;                // +0x08
    dword texture;          // +0x0c
};

struct NSEA_MESH
{
    dword m_00;             // +0x00
    NSEA_VERTEX *m_vertices;    // +0x04
    NSEA_TRI *m_triangles;  // +0x08
    int m_vertexCount;      // +0x0c
    int m_triangleCount;    // +0x10
};

// Camera/view descriptor returned by VAPI::v75(0).
struct NSEA_VIEW
{
    byte  unk_00[0x18];     // +0x00 .. +0x17
    float m_x;              // +0x18
    float m_y;              // +0x1c
    float m_z;              // +0x20
    float m_ax;             // +0x24
    float m_ay;             // +0x28
    float m_az;             // +0x2c
    byte  unk_30[0x14];     // +0x30 .. +0x43
    float m_44;             // +0x44
    byte  unk_48[0x0c];     // +0x48 .. +0x53
    int   m_54;             // +0x54
    int   m_58;             // +0x58
};

// ---------------------------------------------------------------------------
// Entity hierarchy.
// ---------------------------------------------------------------------------

class NSEA_MID;

class NSEA_BASE : public Entity
{
public:
    NSEA_BASE();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5);

    dword m_04;             // +0x004
    dword m_08;             // +0x008
    dword m_flags;          // +0x00c
    long  m_handle;         // +0x010
    dword m_14;             // +0x014
    dword m_18;             // +0x018
    byte  pad_1C[0x68];     // +0x01c .. +0x083
    dword m_matrix[16];     // +0x084 .. +0x0c3
    byte  pad_C4[0x40];     // +0x0c4 .. +0x103
    dword m_104[3];         // +0x104 .. +0x10f
    byte  pad_110[0x30];    // +0x110 .. +0x13f
    float m_value[6];       // +0x140 .. +0x157
};

// The intermediate class owns the four wave layers and all terrain state.
// Its constructor is inlined into NSEA::NSEA (the reference switches the
// vptr to off_1000A138 while the layers are built, then to off_1000A100).
class NSEA_MID : public NSEA_BASE
{
public:
    NSEA_MID()
    {
        NSEA_LOD * lod = m_lods;
        int count = 4;
        do
        {
            lod->m_scale = 10.0f;
            lod->m_size = 32;
            lod->m_levels = 5;
            lod->m_spectrum = new NSEA_COMPLEX[1024];
            int dim = lod->m_size;
            int levels = lod->m_levels;
            if (levels > 0)
            {
                NSEA_GRID_CELL ** grid = &lod->m_grids[0];
                int i = 0;
                do
                {
                    int cells = dim * dim;
                    *grid = new NSEA_GRID_CELL[cells];
                    dim >>= 1;
                    ++i;
                    ++grid;
                }
                while (i < levels);
            }
            ++lod;
        }
        while (--count);
    }

    virtual float GetHeight(dword a, dword b);
    virtual dword GetFlags();
    virtual void SetData(dword a, dword b, dword c, dword d, dword e);

    int m_gridSize;          // +0x158 (4096)
    int m_minGrid;           // +0x15c (8)
    int m_lodLimit;          // +0x160 (64)
    int m_baseGrid;          // +0x164 (32)
    float m_cellScale;       // +0x168 (0.01f)
    int m_heightTotalBytes;  // +0x16c
    byte **m_heightMap;      // +0x170 pointer array (10 levels)
    int m_lodMax;            // +0x174
    int m_lodMin;            // +0x178
    float m_matrix[9];       // +0x17c .. +0x19f
    float m_cam[3];          // +0x1a0 .. +0x1ab
    float m_inv[9];          // +0x1ac .. +0x1cf
    float m_origin[3];       // +0x1d0 .. +0x1db
    NSEA_VEC3 m_planes[5];   // +0x1dc .. +0x217
    dword m_material;        // +0x218
    dword m_unk21c;          // +0x21c
    NSEA_MESH m_mesh;        // +0x220 .. +0x233
    dword m_unk234;          // +0x234
    int m_unk238;            // +0x238
    NSEA_LOD m_lods[4];      // +0x23c .. +0x2fb
};

class NSEA : public NSEA_MID
{
public:
    NSEA();
    virtual ~NSEA();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual float GetHeight(dword a, dword b);

    // Internal helpers (declared here so the reference call graph is kept).
    void UpdateTransform(float x, float y, float z, float ax, float ay,
                         float az, float a8, float a9, float a10, float a11);
    float CalcDistanceFactor(NSEA_VEC3 p);
    void UpdateLodLevels(float x0, float y0, float z0, float x1, float y1,
                         float z1);
    int TestPoint(NSEA_VEC3 p);
    int TestBox(float x0, float y0, float z0, float x1, float y1, float z1);
    void BuildQuadtree(int x, int y, int level, int visible);

    char NeighborA(int x, int y, int level);
    char NeighborB(int x, int y, int level);
    char NeighborC(int x, int y, int level);
    char NeighborD(int x, int y, int level);
    char NeighborE(int x, int y, int level);
    char NeighborF(int x, int y, int level);
    char NeighborG(int x, int y, int level);
    char NeighborH(int x, int y, int level);

    void GeneratePatch(int x, int y, int level);
    void FillPatchVertices(NSEA_VERTEX * verts, int x0, int z0, int cells,
                           int lod);
    void AddRowCorrection(NSEA_VERTEX * verts, int x, int z, int cells,
                          int lod);
    void AddColumnCorrection(NSEA_VERTEX * verts, int x, int z, int cells,
                             int lod);
    void AddCornerVertex(NSEA_VERTEX * vert, int x, int z, int lod);
    void ColorizeVertices();
    void BuildPatch(int x, int y, int size, int lod, int flags);

    VAPI *m_api;             // +0x2fc
    SERVICE *m_service;      // +0x300
};

// Global time accumulator used by Realize and the FFT layer update.
extern float g_nseaTime;

__declspec(dllexport) Entity * CreateEntity();

#endif
