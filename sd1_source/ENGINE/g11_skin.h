#ifndef _G11_SKIN_H_
#define _G11_SKIN_H_

#include <windows.h>
#include "ENGINE.h"

// ---------------------------------------------------------------------------
// Geometry/render data used by the skinned and dynamic geometry paths
// (reference 0x418110 / 0x418770 / 0x4191A0).
// ---------------------------------------------------------------------------

struct ENGINE_VECTOR3F
{
    float x;
    float y;
    float z;
};

// A vertex in the geometry file cache.  The file stores 40 bytes per vertex.
struct ENGINE_MESH_VERTEX
{
    float x;            // +0x00
    float y;            // +0x04
    float z;            // +0x08
    float texU;         // +0x0C
    float texV;         // +0x10
    dword diffuse;      // +0x14
    dword specular;     // +0x18
    dword unk_1C;       // +0x1C
    dword unk_20;       // +0x20
    dword unk_24;       // +0x24
};

// One material/texture submesh descriptor (20 bytes).
struct ENGINE_SUBMESH
{
    int   textureIndex; // +0x00
    float scale;        // +0x04 (used as the shading scale of submesh 1)
    dword arg2;         // +0x08
    dword arg3;         // +0x0C
    dword arg1;         // +0x10
};

// Geometry record header.  The cached vertex array immediately follows it at
// +0x94; the 16-bit triangle index array follows the vertices.
struct ENGINE_GEOMETRY_HEADER
{
    int    enabled;       // +0x00
    int    unk_04;        // +0x04
    int    vertexCount;   // +0x08
    int    triangleCount; // +0x0C
    float  radius;        // +0x10
    float  centerX;       // +0x14
    float  centerY;       // +0x18
    float  centerZ;       // +0x1C
    dword  flags;         // +0x20
    byte   unk_24[0x28];  // +0x24 .. +0x4B
    int    submeshCount;  // +0x4C
    ENGINE_SUBMESH *submeshes; // +0x50
    float  transform[4][4];    // +0x54 .. +0x93
};

struct ENGINE_GEOMETRY_DATA
{
    ENGINE_GEOMETRY_HEADER header;
    ENGINE_MESH_VERTEX vertices[1]; // variable length, starts at +0x94
};

// Transformed vertex used by the triangle clipper (48 bytes, 0x591F58).
struct ENGINE_TRANSFORMED_VERTEX
{
    float clipX;        // +0x00
    float clipY;        // +0x04
    float clipZ;        // +0x08
    byte  clipFlags[4]; // +0x0C .. +0x0F
    float screenX;      // +0x10
    float screenY;      // +0x14
    float fog;          // +0x18
    float invZ;         // +0x1C
    dword diffuse;      // +0x20
    dword color;        // +0x24
    float texU;         // +0x28
    float texV;         // +0x2C
};

// Rendered D3D vertex sent in the 0x2C4 format (40 bytes).
struct ENGINE_SCREEN_VERTEX
{
    float screenX;      // +0x00
    float screenY;      // +0x04
    float fog;          // +0x08
    float invZ;         // +0x0C
    dword diffuse;      // +0x10
    dword specular;     // +0x14
    float tex0u;        // +0x18
    float tex0v;        // +0x1C
    float tex1u;        // +0x20
    float tex1v;        // +0x24
};

// The four packed clip-plane outside counts at 0x711F6C.
struct ENGINE_CLIP_COUNTS
{
    byte plane0;
    byte plane1;
    byte plane2;
    byte plane3;
};

// Renderer device interface (the object at ENGINE+0x9C17C).  Only the slots
// called by the geometry paths are named; unknown slots preserve the layout.
class ENGINE_RENDER_DEVICE
{
public:
    virtual void __stdcall Unk00() = 0;
    virtual void __stdcall Unk01() = 0;
    virtual void __stdcall Unk02() = 0;
    virtual void __stdcall Unk03() = 0;
    virtual void __stdcall Unk04() = 0;
    virtual void __stdcall Unk05() = 0;
    virtual void __stdcall Unk06() = 0;
    virtual void __stdcall Unk07() = 0;
    virtual void __stdcall Unk08() = 0;
    virtual void __stdcall Unk09() = 0;
    virtual void __stdcall Unk10() = 0;
    virtual void __stdcall Unk11() = 0;
    virtual void __stdcall Unk12() = 0;
    virtual void __stdcall Unk13() = 0;
    virtual void __stdcall Unk14() = 0;
    virtual void __stdcall Unk15() = 0;
    virtual void __stdcall Unk16() = 0;
    virtual void __stdcall Unk17() = 0;
    virtual void __stdcall Unk18() = 0;
    virtual void __stdcall Unk19() = 0;
    virtual void __stdcall Unk20() = 0;
    virtual void __stdcall Unk21() = 0;
    virtual void __stdcall SetRenderState(dword state, dword value) = 0; // +0x58
    virtual void __stdcall Unk23() = 0;
    virtual void __stdcall Unk24() = 0;
    virtual void __stdcall Unk25() = 0;
    virtual void __stdcall Unk26() = 0;
    virtual void __stdcall Unk27() = 0;
    virtual void __stdcall DrawPrimitive(dword primitiveType, dword fvf,
        void * vertices, dword vertexCount, dword flags) = 0; // +0x70
    virtual void __stdcall DrawIndexedPrimitive(dword primitiveType, dword fvf,
        void * vertices, dword vertexCount, const word * indices,
        dword indexCount, dword flags) = 0; // +0x74
    virtual void __stdcall Unk30() = 0;
    virtual void __stdcall Unk31() = 0;
    virtual void __stdcall Unk32() = 0;
    virtual void __stdcall Unk33() = 0;
    virtual void __stdcall Unk34() = 0;
    virtual void __stdcall Unk35() = 0;
    virtual void __stdcall Unk36() = 0;
    virtual void __stdcall Unk37() = 0;
    virtual void __stdcall Unk38() = 0;
    virtual void __stdcall Unk39() = 0;
    virtual void __stdcall SetTextureStageState(dword stage, dword state,
        dword value) = 0; // +0xA0
};

// The engine object (global lpContext).  Fields above 0x9C1D8 are the render
// state and the clip-polygon working arrays used by these functions.
class ENGINE
{
public:
    // 0x418110: draw an indexed geometry submesh, or route it through the
    // triangle clipper when its bounding sphere crosses a frustum plane.
    void RenderGeometry(int geometryIndex, int meshIndex, dword flags);

    // 0x418770: transform all geometry vertices, clip triangles crossing the
    // view frustum and submit the resulting clipped triangle batches.
    void RenderClippedGeometry(int geometryIndex, int meshIndex, dword flags);

    // 0x4191A0: clip the current 3+ vertex polygon against all frustum planes.
    // Returns 0 when the polygon degenerates completely.
    int ClipPolygon();

    byte m_unknown_0000[0x9C17C];        // +0x000000 .. +0x09C17B
    ENGINE_RENDER_DEVICE *m_device;      // +0x09C17C
    byte m_unknown_0180[0x58];           // +0x09C180 .. +0x09C1D7

    double m_clipA[10];                  // +0x09C1D8 (clip x, + scratch 7/8)
    double m_clipB[10];                  // +0x09C228 (clip y)
    double m_clipC[10];                  // +0x09C278 (clip z)
    float  m_clipU[10];                  // +0x09C2C8
    float  m_clipV[10];                  // +0x09C2F0
    dword  m_clipColor0[10];             // +0x09C318
    dword  m_clipColor1[10];             // +0x09C340
    int    m_clipCount;                  // +0x09C368
    dword  m_unknown_036C[2];            // +0x09C36C
    float  m_screenOffsetX;              // +0x09C374
    float  m_screenOffsetY;              // +0x09C378
    float  m_clipLeft;                   // +0x09C37C
    float  m_clipRight;                  // +0x09C380
    float  m_clipTop;                    // +0x09C384 (smallest y)
    float  m_clipBottom;                 // +0x09C388 (largest y)
    float  m_projScale;                  // +0x09C38C
    byte   m_unknown_0390[0x2C];         // +0x09C390 .. +0x09C3BB
    dword  m_processedTriangles;         // +0x09C3BC
    ENGINE_VECTOR3F m_frustumPlane[4];   // +0x09C3C0 .. +0x09C3EF
    byte   m_unknown_03F0[0x58];         // +0x09C3F0 .. +0x09C447
    float  m_planeScaleA;                // +0x09C448
    float  m_planeScaleB;                // +0x09C44C
    float  m_planeInvA;                  // +0x09C450
    float  m_planeInvB;                  // +0x09C454
    byte   m_unknown_0458[0x24];         // +0x09C458 .. +0x09C47B
    float  m_cameraRotation[3][3];       // +0x09C47C .. +0x09C49B
    float  m_cameraPosition[3];          // +0x09C4A0 .. +0x09C4AB
};

// Globals owned by this translation unit.
extern ENGINE_SCREEN_VERTEX g_geometryVertexBuffer[32768]; // 0x451F58
extern ENGINE_SCREEN_VERTEX g_clippedVertexBuffer[256];    // 0x44D740
extern dword g_geometryCullFlag;                           // 0x44D720

// Core globals shared with the other renderer groups (declared extern here).
extern byte *g_alphaRamp;                  // 0x44D710
extern float dword_4373F4;                 // 0x4373F4 (G04 owner)
extern float g_invZScale;                  // 0x4373F8
extern float flt_437404;                   // 0x437404
extern float g_clipScaleB;                 // 0x711F70
extern float g_activeDepthAlphaScale;      // 0x44D724

extern float g_clipM00;                    // 0x44D738
extern float g_clipM01;                    // 0x44D734
extern float g_clipM02;                    // 0x44D73C
extern float g_clipTx;                     // 0x44D72C
extern float g_clipM10;                    // 0x44FF44
extern float g_clipM11;                    // 0x44FF40
extern float g_clipM12;                    // 0x44FF48
extern float g_clipTy;                     // 0x44D730
extern float g_clipM20;                    // 0x44FF50
extern float g_clipM21;                    // 0x44FF4C
extern float g_clipM22;                    // 0x44FF54
extern float g_clipTz;                     // 0x44D728

extern ENGINE_TRANSFORMED_VERTEX g_transformedVertices[32768]; // 0x591F58
extern ENGINE_CLIP_COUNTS g_clipCounts;                        // 0x711F6C
extern ENGINE_CACHE g_geometryCache;                           // 0x7C9388

#endif
