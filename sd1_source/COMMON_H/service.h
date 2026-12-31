#ifndef _SERVICE_H_
#define _SERVICE_H_

#include "d_types.h"

enum RENDER_STATE_ID
{
    RENDER_STATE_ANTIALIAS = 0x02,
    RENDER_STATE_TEXTUREADDRESS = 0x03,
    RENDER_STATE_ZENABLE = 0x07,
    RENDER_STATE_FILLMODE = 0x08,
    RENDER_STATE_ZWRITEENABLE = 0x0E,
    RENDER_STATE_ALPHATESTENABLE = 0x0F,
    RENDER_STATE_TEXTUREMAG = 0x11,
    RENDER_STATE_TEXTUREMIN = 0x12,
    RENDER_STATE_SRCBLEND = 0x13,
    RENDER_STATE_DESTBLEND = 0x14,
    RENDER_STATE_TEXTUREMAPBLEND = 0x15,
    RENDER_STATE_CULLMODE = 0x16,
    RENDER_STATE_ZFUNC = 0x17,
    RENDER_STATE_DITHERENABLE = 0x1A,
    RENDER_STATE_ALPHABLENDENABLE = 0x1B,
    RENDER_STATE_FOGENABLE = 0x1C,
    RENDER_STATE_FOGCOLOR = 0x22,
    RENDER_STATE_TEXTUREADDRESSV = 0x2D
};

enum RENDER_BLEND_FACTOR
{
    RENDER_BLEND_ZERO = 1,
    RENDER_BLEND_ONE = 2,
    RENDER_BLEND_SRCCOLOR = 3,
    RENDER_BLEND_INVSRCCOLOR = 4,
    RENDER_BLEND_SRCALPHA = 5,
    RENDER_BLEND_INVSRCALPHA = 6,
    RENDER_BLEND_DESTALPHA = 7,
    RENDER_BLEND_INVDESTALPHA = 8,
    RENDER_BLEND_DESTCOLOR = 9,
    RENDER_BLEND_INVDESTCOLOR = 10
};

enum RENDER_CULL_MODE
{
    RENDER_CULL_NONE = 1,
    RENDER_CULL_CW = 2,
    RENDER_CULL_CCW = 3
};

enum RENDER_COMPARE_FUNC
{
    RENDER_COMPARE_NEVER = 1,
    RENDER_COMPARE_LESS = 2,
    RENDER_COMPARE_EQUAL = 3,
    RENDER_COMPARE_LESSEQUAL = 4,
    RENDER_COMPARE_GREATER = 5,
    RENDER_COMPARE_NOTEQUAL = 6,
    RENDER_COMPARE_GREATEREQUAL = 7,
    RENDER_COMPARE_ALWAYS = 8
};

enum RENDER_TEXTURE_BLEND
{
    RENDER_TBLEND_DECAL = 1,
    RENDER_TBLEND_MODULATE = 2,
    RENDER_TBLEND_DECALALPHA = 3,
    RENDER_TBLEND_MODULATEALPHA = 4,
    RENDER_TBLEND_DECALMASK = 5,
    RENDER_TBLEND_MODULATEMASK = 6,
    RENDER_TBLEND_COPY = 7,
    RENDER_TBLEND_ADD = 8
};

enum RENDER_TEXTURE_ADDRESS
{
    RENDER_TADDRESS_WRAP = 1,
    RENDER_TADDRESS_MIRROR = 2,
    RENDER_TADDRESS_CLAMP = 3,
    RENDER_TADDRESS_BORDER = 4
};

enum RENDER_TEXTURE_FILTER
{
    RENDER_FILTER_NEAREST = 1,
    RENDER_FILTER_LINEAR = 2,
    RENDER_FILTER_MIPNEAREST = 3,
    RENDER_FILTER_MIPLINEAR = 4,
    RENDER_FILTER_LINEARMIPNEAREST = 5,
    RENDER_FILTER_LINEARMIPLINEAR = 6
};

enum RENDER_ANTIALIAS_MODE
{
    RENDER_ANTIALIAS_NONE = 0,
    RENDER_ANTIALIAS_SORTDEPENDENT = 1,
    RENDER_ANTIALIAS_SORTINDEPENDENT = 2
};

enum RENDER_FILL_MODE
{
    RENDER_FILL_POINT = 1,
    RENDER_FILL_WIREFRAME = 2,
    RENDER_FILL_SOLID = 3
};

enum RENDER_TEXTURE_OP
{
    RENDER_TOP_DISABLE = 1,
    RENDER_TOP_SELECTARG1 = 2,
    RENDER_TOP_SELECTARG2 = 3,
    RENDER_TOP_MODULATE = 4,
    RENDER_TOP_MODULATE2X = 5,
    RENDER_TOP_MODULATE4X = 6,
    RENDER_TOP_ADD = 7,
    RENDER_TOP_ADDSIGNED = 8,
    RENDER_TOP_ADDSIGNED2X = 9,
    RENDER_TOP_SUBTRACT = 10,
    RENDER_TOP_ADDSMOOTH = 11
};

enum RENDER_TEXTURE_ARGUMENT
{
    RENDER_TA_DIFFUSE = 0,
    RENDER_TA_CURRENT = 1,
    RENDER_TA_TEXTURE = 2,
    RENDER_TA_TFACTOR = 3,
    RENDER_TA_SPECULAR = 4
};

enum RENDER_TEXTURE_MAG_FILTER
{
    RENDER_TMAG_POINT = 1,
    RENDER_TMAG_LINEAR = 2,
    RENDER_TMAG_FLATCUBIC = 3,
    RENDER_TMAG_GAUSSIANCUBIC = 4,
    RENDER_TMAG_ANISOTROPIC = 5
};

enum RENDER_TEXTURE_MIN_FILTER
{
    RENDER_TMIN_POINT = 1,
    RENDER_TMIN_LINEAR = 2,
    RENDER_TMIN_ANISOTROPIC = 3
};

enum RENDER_TEXTURE_MIP_FILTER
{
    RENDER_TMIP_NONE = 1,
    RENDER_TMIP_POINT = 2,
    RENDER_TMIP_LINEAR = 3
};

enum TEXTURE_STAGE_STATE_ID
{
    TEXTURE_STAGE_COLOROP = 1,
    TEXTURE_STAGE_COLORARG1 = 2,
    TEXTURE_STAGE_COLORARG2 = 3,
    TEXTURE_STAGE_ALPHAOP = 4,
    TEXTURE_STAGE_ALPHAARG1 = 5,
    TEXTURE_STAGE_ALPHAARG2 = 6,
    TEXTURE_STAGE_MAGFILTER = 16,
    TEXTURE_STAGE_MINFILTER = 17,
    TEXTURE_STAGE_MIPFILTER = 18
};

struct ENGINE_FLOAT3;
struct ENGINE_CONTEXT_SLOT;

class SERVICE
{
public:
    virtual ~SERVICE();
    virtual long LoadTexture(dword fileName, dword outIndex);
    virtual void FreeTexture(dword index);
    virtual long GetTextureInfo(dword index, dword outA, dword outB, dword outC);
    virtual void TextureSlotUnused(dword slot);
    virtual long BindTextureSlot(dword slot, dword textureIndex);
    virtual long LoadTextureResource(dword fileName);
    virtual ENGINE_CONTEXT_SLOT *GetContextSlot(dword index);
    virtual long GetTextureDesc(dword index);
    virtual void SetRenderStateBlock(dword, dword, dword, dword, dword, dword, dword, dword);
    virtual void DrawClippedPolygon(dword textureId, dword verts, dword mode);
    virtual void DrawGridSprite(float x, float y, float z, float size, dword layer, float alpha, dword columns,
                                dword rows, dword frame);
    virtual void DrawProjectedTriangles(dword verts, dword textureId);
    virtual void DrawMesh(dword mesh);
    virtual void AnimateInstance(dword index);
    virtual void SetGamma(float value);
    virtual dword IsInstanceVisible(dword coreItemId);
    virtual float GetInstanceDistance(dword coreItemId, float);
    virtual long CheckObjectState(dword, dword, dword);
    virtual float GetBounds(dword handle, float *outA, float *outB);
    virtual long GetFrameCount(dword index);
    virtual long GetTrack(dword outVertices, dword outTriangles, dword index, dword subIndex);
    virtual float GetAnimTime(float indexArg);
    virtual float ComputeAnimation(dword index, float time);
    virtual long GetAnimIndex(dword index);
    virtual long SetAnimIndex(dword index, dword newIndex);
    virtual void RenderCoreItem(dword itemIndex);
    virtual void SetRenderState(dword state, dword value);
    virtual long GetRenderState(dword state, dword outValue);
    virtual void *GetLayerData();
    virtual void ResetLayerLights();
    virtual long QueryCollision(dword origin, dword angles, dword extents, dword outCount, dword flags, dword handles);
    virtual float TraceModel(dword start, dword end, dword objectIdOut, dword groupOut, dword triangleOut,
                             dword normalOut, dword flags, dword idList);
    virtual void ProjectToScreen(dword, dword world, dword screen);
    virtual void UnprojectFromScreen(dword, dword screen, dword world);
    virtual void ApplyTransform(dword matrix);
    virtual void UpdateCamera(const ENGINE_FLOAT3 *position, const ENGINE_FLOAT3 *angles);
    virtual void UpdateEntityTransform(dword handle);
    virtual long AddLight();
    virtual void RemoveLight(dword slot);
    virtual long GetLight(dword slot);
    virtual void RealizeLightNode(dword entityHandle, dword, dword);
    virtual bool SetGlobalParam(dword index, dword value, dword secondTextureScale);
    virtual void SetTextureStageState(dword stage, dword type, dword value);
    virtual void DrawSpriteQuads(dword reserved, dword textureId, dword gridWidth, dword gridHeight, dword spriteCount,
                                 dword sprites);
};

#endif
