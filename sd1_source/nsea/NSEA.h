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

    NSEA_VEC3 *Copy(const NSEA_VEC3 *src);
};

inline NSEA_VEC3 MakeVec(float x, float y, float z)
{
    NSEA_VEC3 result;
    result.x = x;
    result.y = y;
    result.z = z;
    return result;
}

struct NSEA_MAT3
{
    float m[9];
};

NSEA_VEC3 *__fastcall Vec3Set(NSEA_VEC3 *out, float x, float y, float z);
NSEA_VEC3 *__fastcall Vec3Div(NSEA_VEC3 *out, const NSEA_VEC3 *src, float scale);

NSEA_VEC3 *__fastcall Mat3MulVec(NSEA_VEC3 *out, const NSEA_MAT3 *mat, const NSEA_VEC3 *vec);
NSEA_MAT3 *__fastcall Mat3MulMat(NSEA_MAT3 *out, const NSEA_MAT3 *left, const NSEA_MAT3 *right);
NSEA_MAT3 *__fastcall Mat3Scale(NSEA_MAT3 *out, const NSEA_VEC3 *scale);

// ---------------------------------------------------------------------------
// Wave grids.  The 8-byte element is a complex coefficient of the static
// wave spectrum; the 16-byte element carries two complex values (height and
// normal/slope) in the spatial domain.
// ---------------------------------------------------------------------------

struct NSEA_COMPLEX
{
    float m_re;  // +0x00
    float m_im;  // +0x04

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
    NSEA_COMPLEX m_height;  // +0x00 height (re), phase (im)
    NSEA_COMPLEX m_normal;  // +0x08 slope normal X (re), Z (im)

    NSEA_GRID_CELL()
    {
    }

    ~NSEA_GRID_CELL()
    {
    }
};

struct NSEA_LOD
{
    int m_size;                  // +0x00 grid side (32)
    int m_levels;                // +0x04 mip levels (5)
    float m_scale;               // +0x08
    float m_angleStep;           // +0x0c
    float m_maxHeight;           // +0x10
    float m_minHeight;           // +0x14
    NSEA_COMPLEX *m_spectrum;    // +0x18
    NSEA_GRID_CELL *m_grids[5];  // +0x1c .. +0x2c

    void GenerateSpectrum(float angleCount, float amplitudeScale, float windSpeed, float windDirX, float windDirZ);
    void Update(float time);
    void UpdateBounds();
};

inline void NSEA_InitLods(NSEA_LOD *lods);

// ---------------------------------------------------------------------------
// Mesh records submitted through SERVICE::DrawMesh.
// ---------------------------------------------------------------------------

struct NSEA_VERTEX
{
    float x;         // +0x00
    float y;         // +0x04
    float z;         // +0x08
    float nx;        // +0x0c
    float ny;        // +0x10
    float nz;        // +0x14
    float u;         // +0x18
    float v;         // +0x1c
    dword diffuse;   // +0x20
    dword specular;  // +0x24
};

struct NSEA_TRI
{
    dword a;        // +0x00
    dword b;        // +0x04
    dword c;        // +0x08
    dword texture;  // +0x0c
};

struct NSEA_MESH
{
    dword unk_00;             // +0x00
    NSEA_VERTEX *m_vertices;  // +0x04
    NSEA_TRI *m_triangles;    // +0x08
    int m_vertexCount;        // +0x0c
    int m_triangleCount;      // +0x10
};

// Camera/view descriptor returned by VAPI::v75(0).
struct NSEA_VIEW
{
    byte unk_00[0x18];  // +0x00 .. +0x17
    float m_x;          // +0x18
    float m_y;          // +0x1c
    float m_z;          // +0x20
    float m_ax;         // +0x24
    float m_ay;         // +0x28
    float m_az;         // +0x2c
    byte unk_30[0x14];  // +0x30 .. +0x43
    float m_tan;        // +0x44
    byte unk_48[0x0c];  // +0x48 .. +0x53
    int m_width;        // +0x54
    int m_height;       // +0x58
};

// ---------------------------------------------------------------------------
// Entity hierarchy.
// ---------------------------------------------------------------------------

class NSEA_MID;

class NSEA_BASE : public Entity
{
public:
    NSEA_BASE();

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5);

    dword unk_04;        // +0x004
    dword unk_08;        // +0x008
    dword m_flags;       // +0x00c
    long m_handle;       // +0x010
    dword unk_14;        // +0x014
    dword unk_18;        // +0x018
    byte pad_1C[0x68];   // +0x01c .. +0x083
    dword m_matrix[16];  // +0x084 .. +0x0c3
    byte pad_C4[0x40];   // +0x0c4 .. +0x103
    dword unk_104[3];    // +0x104 .. +0x10f
    byte pad_110[0x30];  // +0x110 .. +0x13f
    float m_value[6];    // +0x140 .. +0x157
};

// The intermediate class owns the four wave layers and all terrain state.
// Its constructor is inlined into NSEA::NSEA (the reference switches the
// vptr to off_1000A138 while the layers are built, then to off_1000A100).
class NSEA_MID : public NSEA_BASE
{
public:
    NSEA_MID()
    {
        NSEA_InitLods(m_lods);
    }

    virtual float GetHeight(dword x, dword z);
    virtual dword GetFlags();
    virtual void SetData(dword, dword, dword, dword, dword);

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
    dword unk_21c;           // +0x21c
    NSEA_MESH m_mesh;        // +0x220 .. +0x233
    dword unk_234;           // +0x234
    int unk_238;             // +0x238
    NSEA_LOD m_lods[4];      // +0x23c .. +0x2fb
};

class NSEA : public NSEA_MID
{
public:
    NSEA();
    virtual ~NSEA();

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual float GetHeight(dword x, dword z);

    // Internal helpers (declared here so the reference call graph is kept).
    void UpdateTransform(float x, float y, float z, float ax, float ay, float az, float invTan, float aspect,
                         float viewWidth, float viewHeight);
    float CalcDistanceFactor(NSEA_VEC3 p);
    void UpdateLodLevels(float x0, float y0, float z0, float x1, float y1, float z1);
    int TestPoint(NSEA_VEC3 p);
    int TestBox(float x0, float y0, float z0, float x1, float y1, float z1);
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
    void FillPatchVertices(NSEA_VERTEX *verts, int x0, int z0, int cells, int lod);
    void AddRowCorrection(NSEA_VERTEX *verts, int x, int z, int cells, int lod);
    void AddColumnCorrection(NSEA_VERTEX *verts, int x, int z, int cells, int lod);
    void AddCornerVertex(NSEA_VERTEX *vert, int x, int z, int lod);
    void ColorizeVertices();
    void BuildPatch(int x, int y, int size, int lod, int flags);

    VAPI *m_api;         // +0x2fc
    SERVICE *m_service;  // +0x300
};

// Global time accumulator used by Realize and the FFT layer update.
extern float g_nseaTime;

__declspec(dllexport) Entity *CreateEntity();

#endif
