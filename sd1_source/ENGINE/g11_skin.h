#ifndef _G11_SKIN_H_
#define _G11_SKIN_H_

#include <windows.h>
#include "ENGINE.h"

struct ENGINE_MESH_VERTEX
{
    float x;
    float y;
    float z;
    float texU;
    float texV;
    dword diffuse;
    dword specular;
    dword m_normalX;
    dword m_normalY;
    dword m_normalZ;
};

struct ENGINE_SUBMESH
{
    int textureIndex;
    float scale;
    dword stageValue2;
    dword stageValue3;
    dword stageValue1;
};

struct ENGINE_GEOMETRY_HEADER
{
    int enabled;
    int m_textureHandle;
    int vertexCount;
    int triangleCount;
    float radius;
    float centerX;
    float centerY;
    float centerZ;
    dword flags;
    dword m_unk_24;
    ENGINE_GEOM_MATERIAL m_material;
    ENGINE_SUBMESH *m_subRecords;
    float transform[4][4];
};

struct ENGINE_GEOMETRY_DATA
{
    ENGINE_GEOMETRY_HEADER header;
    ENGINE_MESH_VERTEX vertices[1];
};

struct ENGINE_TRANSFORMED_VERTEX
{
    float clipX;
    float clipY;
    float clipZ;
    byte clipFlags[4];
    float screenX;
    float screenY;
    float fog;
    float invZ;
    dword diffuse;
    dword color;
    float texU;
    float texV;
};

struct ENGINE_SCREEN_VERTEX
{
    float screenX;
    float screenY;
    float fog;
    float invZ;
    dword diffuse;
    dword specular;
    float tex0u;
    float tex0v;
    float tex1u;
    float tex1v;
};

struct ENGINE_CLIP_COUNTS
{
    byte plane0;
    byte plane1;
    byte plane2;
    byte plane3;
};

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
    virtual void __stdcall SetRenderState(dword state, dword value) = 0;
    virtual void __stdcall Unk23() = 0;
    virtual void __stdcall Unk24() = 0;
    virtual void __stdcall Unk25() = 0;
    virtual void __stdcall Unk26() = 0;
    virtual void __stdcall Unk27() = 0;
    virtual void __stdcall DrawPrimitive(dword primitiveType, dword fvf, void *vertices, dword vertexCount,
                                         dword flags) = 0;
    virtual void __stdcall DrawIndexedPrimitive(dword primitiveType, dword fvf, void *vertices, dword vertexCount,
                                                const word *indices, dword indexCount, dword flags) = 0;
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
    virtual void __stdcall SetTextureStageState(dword stage, dword state, dword value) = 0;
};

extern ENGINE_SCREEN_VERTEX g_geometryVertexBuffer[32768];
extern ENGINE_SCREEN_VERTEX g_clippedVertexBuffer[256];
extern dword g_geometryCullFlag;

extern byte *g_alphaRamp;
extern float g_secondTextureScale;
extern float g_invZScale;
extern float g_depthFogScale;
extern float g_clipScaleB;
extern float g_activeDepthAlphaScale;

extern float g_clipM00;
extern float g_clipM01;
extern float g_clipM02;
extern float g_clipTx;
extern float g_clipM10;
extern float g_clipM11;
extern float g_clipM12;
extern float g_clipTy;
extern float g_clipM20;
extern float g_clipM21;
extern float g_clipM22;
extern float g_clipTz;

extern ENGINE_TRANSFORMED_VERTEX g_transformedVertices[32768];
extern ENGINE_CLIP_COUNTS g_clipCounts;
extern GEOMETRY g_geometryCache;

#endif
