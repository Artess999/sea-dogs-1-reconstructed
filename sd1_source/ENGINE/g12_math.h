#ifndef _G12_MATH_H_
#define _G12_MATH_H_

#include <windows.h>
#include "d_types.h"
#include "g11_skin.h"

// ---------------------------------------------------------------------------
// Shared vertex and geometry helpers used by the projection/clipping routines.
// ---------------------------------------------------------------------------
struct ENGINE_G12_VEC3
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
};

struct ENGINE_G12_VERTEX
{
    float x;                // +0x00 screen / clip x
    float y;                // +0x04 screen / clip y
    float z;                // +0x08 depth / clip z
    float rhw;              // +0x0C reciprocal homogeneous w
    dword color0;           // +0x10 diffuse
    dword color1;           // +0x14 specular / alpha
    float u;                // +0x18 texture u
    float v;                // +0x1C texture v
};

struct ENGINE_G12_MATRIX4
{
    float m[4][4];          // +0x00 .. +0x3C row-major 4x4
};

struct ENGINE_G12_MODEL_VERTEX
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
    float unk_0C;           // +0x0C
    float unk_10;           // +0x10
    float unk_14;           // +0x14
    float u;                // +0x18
    float v;                // +0x1C
    dword color0;           // +0x20
    dword color1;           // +0x24
};

struct ENGINE_G12_TRIANGLE
{
    int index[3];           // +0x00, +0x04, +0x08 vertex indices
    int group;              // +0x0C texture / material group
};

struct ENGINE_G12_MESH
{
    dword flags;                        // +0x00 bit 0: backface test
    ENGINE_G12_MODEL_VERTEX * verts;    // +0x04
    ENGINE_G12_TRIANGLE * tris;         // +0x08
    int vertCount;                      // +0x0C
    int triCount;                       // +0x10
};

// The render-device interface behind the pointer at ENGINE+0x9C17C.
// Only vtable slots 22 (render state) and 28 (DrawPrimitive) are used here.
class ENGINE_G12_DEVICE
{
public:
    virtual int __stdcall Unk00() = 0;
    virtual int __stdcall Unk01() = 0;
    virtual int __stdcall Unk02() = 0;
    virtual int __stdcall Unk03() = 0;
    virtual int __stdcall Unk04() = 0;
    virtual int __stdcall Unk05() = 0;
    virtual int __stdcall Unk06() = 0;
    virtual int __stdcall Unk07() = 0;
    virtual int __stdcall Unk08() = 0;
    virtual int __stdcall Unk09() = 0;
    virtual int __stdcall Unk10() = 0;
    virtual int __stdcall Unk11() = 0;
    virtual int __stdcall Unk12() = 0;
    virtual int __stdcall Unk13() = 0;
    virtual int __stdcall Unk14() = 0;
    virtual int __stdcall Unk15() = 0;
    virtual int __stdcall Unk16() = 0;
    virtual int __stdcall Unk17() = 0;
    virtual int __stdcall Unk18() = 0;
    virtual int __stdcall Unk19() = 0;
    virtual int __stdcall Unk20() = 0;
    virtual int __stdcall Unk21() = 0;
    virtual int __stdcall SetRenderState(dword state, dword value) = 0;
    virtual int __stdcall Unk23() = 0;
    virtual int __stdcall Unk24() = 0;
    virtual int __stdcall Unk25() = 0;
    virtual int __stdcall Unk26() = 0;
    virtual int __stdcall Unk27() = 0;
    virtual int __stdcall DrawPrimitive(dword primitive, dword fvf,
                                        const void * vertices, dword count,
                                        dword flags) = 0;
};

// ---------------------------------------------------------------------------
// Engine renderer/projection state (the large server object used by the
// camera, projection and clipping methods 0x41B470 .. 0x41DF50).
// ---------------------------------------------------------------------------
class ENGINE_G12_RENDERER
{
public:
    void SetupCamera(float posX, float posY, float posZ,
                     float angleX, float angleY, float angleZ);
    void UpdateCamera(float posX, float posY, float posZ,
                      float angleX, float angleY, float angleZ);
    void ApplyCamera(float posX, float posY, float posZ,
                     float angleX, float angleY, float angleZ,
                     ENGINE_G12_MATRIX4 * matrix, int useMatrix);
    void DrawClippedPolygon(int textureId,
                            const ENGINE_G12_VERTEX * verts, int mode);
    void DrawGridSprite(float x, float y, float z, float size, int layer,
                        float alpha, int columns, int rows, int frame);
    void DrawProjectedTriangles(const ENGINE_G12_VERTEX * verts,
                                int textureId);
    void DrawMesh(ENGINE_G12_MESH * mesh);
    void ApplyTransform(const ENGINE_G12_MATRIX4 * matrix);

    byte m_unk_0000[0x9C17C];               // +0x000000
    ENGINE_G12_DEVICE * m_device;           // +0x9C17C
    byte m_unk_9C180[0x9C1D8 - 0x9C180];    // +0x9C180
    double m_clipX[10];                     // +0x9C1D8
    double m_clipY[10];                     // +0x9C228
    double m_clipZ[10];                     // +0x9C278
    float m_polyU[10];                      // +0x9C2C8
    float m_polyV[10];                      // +0x9C2F0
    dword m_polyColor0[10];                 // +0x9C318
    dword m_polyColor1[10];                 // +0x9C340
    int m_polyCount;                        // +0x9C368
    dword m_unk_9C36C;                      // +0x9C36C
    dword m_unk_9C370;                      // +0x9C370
    float m_centerX;                        // +0x9C374
    float m_centerY;                        // +0x9C378
    float m_clipLeft;                       // +0x9C37C
    float m_clipRight;                      // +0x9C380
    float m_clipTop;                        // +0x9C384
    float m_clipBottom;                     // +0x9C388
    float m_projScale;                      // +0x9C38C
    float m_orient[9];                      // +0x9C390
    dword m_unk_9C3B4;                      // +0x9C3B4
    dword m_unk_9C3B8;                      // +0x9C3B8
    int m_statVertices;                     // +0x9C3BC
    ENGINE_G12_VEC3 m_frustum[4];           // +0x9C3C0 .. +0x9C3EC
    int m_screenWidth;                      // +0x9C3F0
    int m_screenHeight;                     // +0x9C3F4
    int m_unk_9C3F8;                        // +0x9C3F8
    int m_unk_9C3FC;                        // +0x9C3FC
    float m_angleX;                         // +0x9C400
    float m_angleY;                         // +0x9C404
    float m_angleZ;                         // +0x9C408
    float m_posX;                           // +0x9C40C
    float m_posY;                           // +0x9C410
    float m_posZ;                           // +0x9C414
    float m_cosY;                           // +0x9C418
    float m_sinY;                           // +0x9C41C
    float m_cosX;                           // +0x9C420
    float m_sinX;                           // +0x9C424
    float m_cosZ;                           // +0x9C428
    float m_sinZ;                           // +0x9C42C
    float m_cosNegY;                        // +0x9C430
    float m_sinNegY;                        // +0x9C434
    float m_cosNegX;                        // +0x9C438
    float m_sinNegX;                        // +0x9C43C
    float m_cosNegZ;                        // +0x9C440
    float m_sinNegZ;                        // +0x9C444
    float m_projTan;                        // +0x9C448
    float m_projAspect;                     // +0x9C44C
    float m_projInvTan;                     // +0x9C450
    float m_projInvAspect;                  // +0x9C454
    float m_view[9];                        // +0x9C458
    float m_worldToClip[3][4];              // +0x9C47C .. +0x9C4A8
};

// ---------------------------------------------------------------------------
// Globals shared with the engine renderer/geometry code.
// ---------------------------------------------------------------------------
extern byte * g_alphaRamp;                  // 0x44D710
extern float dword_44D5CC;                  // 0x44D5CC (defined in G04 data)
extern float g_projScaleCached;             // 0x44D714
extern float g_planeScaleACached;           // 0x44D718
extern float g_planeScaleBCached;           // 0x44D71C
extern float g_activeDepthAlphaScale;       // 0x44D724
extern float g_clipTz;                      // 0x44D728
extern float g_clipTx;                      // 0x44D72C
extern float g_clipTy;                      // 0x44D730
extern float g_clipM01;                     // 0x44D734
extern float g_clipM00;                     // 0x44D738
extern float g_clipM02;                     // 0x44D73C
extern float g_clipM11;                     // 0x44FF40
extern float g_clipM10;                     // 0x44FF44
extern float g_clipM12;                     // 0x44FF48
extern float g_clipM21;                     // 0x44FF4C
extern float g_clipM20;                     // 0x44FF50
extern float g_clipM22;                     // 0x44FF54
extern float g_screenCenterX;               // 0x711F58
extern float g_screenCenterY;               // 0x711F5C
extern ENGINE_CLIP_COUNTS g_clipCounts;     // 0x711F6C
extern float g_clipScaleB;                  // 0x711F70
extern ENGINE_TRANSFORMED_VERTEX g_transformedVertices[32768]; // 0x591F58
extern ENGINE_G12_VERTEX g_screenVertices[256];                // 0x44FF58

// Constants in .rdata and initialized globals in .data.
extern const float g_f_zero;                // 0x4312A0
extern const double g_d_zero;               // 0x4312A8
extern const double g_d_one;                // 0x4312D0
extern const float g_f_one_1;               // 0x4312DC
extern const float g_f_half;                // 0x43130C
extern const float g_f_depthMask;           // 0x431B50
extern const double g_d_256;                // 0x431B78
extern const float g_f_minTriangleArea;     // 0x431B80
extern const float g_f_areaLimit;           // 0x431B84
extern const float g_f_neg255;              // 0x431B88
extern float g_invZScale;                   // 0x4373F8 (1.0f)
extern float flt_437404;                    // 0x437404 (G04 owner)

int __stdcall ClipPolygonVertices(ENGINE_G12_VERTEX * verts,
                                  const float * plane, float distance,
                                  int count);

#endif
