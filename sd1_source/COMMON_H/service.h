#ifndef _SERVICE_H_
#define _SERVICE_H_

#include "d_types.h"

// Render state ids accepted by SERVICE::SetRenderState/GetRenderState. Values
// match the Direct3D state identifiers used by the original engine.
enum RENDER_STATE_ID
{
    RENDER_STATE_ANTIALIAS = 0x02,         // D3DRENDERSTATE_ANTIALIAS
    RENDER_STATE_TEXTUREADDRESS = 0x03,    // D3DRENDERSTATE_TEXTUREADDRESS
    RENDER_STATE_ZENABLE = 0x07,           // D3DRENDERSTATE_ZENABLE
    RENDER_STATE_FILLMODE = 0x08,          // D3DRENDERSTATE_FILLMODE
    RENDER_STATE_ZWRITEENABLE = 0x0E,      // D3DRENDERSTATE_ZWRITEENABLE
    RENDER_STATE_ALPHATESTENABLE = 0x0F,   // D3DRENDERSTATE_ALPHATESTENABLE
    RENDER_STATE_TEXTUREMAG = 0x11,        // D3DRENDERSTATE_TEXTUREMAG
    RENDER_STATE_TEXTUREMIN = 0x12,        // D3DRENDERSTATE_TEXTUREMIN
    RENDER_STATE_SRCBLEND = 0x13,          // D3DRENDERSTATE_SRCBLEND
    RENDER_STATE_DESTBLEND = 0x14,         // D3DRENDERSTATE_DESTBLEND
    RENDER_STATE_TEXTUREMAPBLEND = 0x15,   // D3DRENDERSTATE_TEXTUREMAPBLEND
    RENDER_STATE_CULLMODE = 0x16,          // D3DRENDERSTATE_CULLMODE
    RENDER_STATE_ZFUNC = 0x17,             // D3DRENDERSTATE_ZFUNC
    RENDER_STATE_DITHERENABLE = 0x1A,      // D3DRENDERSTATE_DITHERENABLE
    RENDER_STATE_ALPHABLENDENABLE = 0x1B,  // D3DRENDERSTATE_ALPHABLENDENABLE
    RENDER_STATE_FOGENABLE = 0x1C,         // D3DRENDERSTATE_FOGENABLE
    RENDER_STATE_FOGCOLOR = 0x22,          // D3DRENDERSTATE_FOGCOLOR
    RENDER_STATE_TEXTUREADDRESSV = 0x2D    // D3DRENDERSTATE_TEXTUREADDRESSV
};

enum RENDER_BLEND_FACTOR
{
    RENDER_BLEND_ZERO = 1,          // D3DBLEND_ZERO
    RENDER_BLEND_ONE = 2,           // D3DBLEND_ONE
    RENDER_BLEND_SRCCOLOR = 3,      // D3DBLEND_SRCCOLOR
    RENDER_BLEND_INVSRCCOLOR = 4,   // D3DBLEND_INVSRCCOLOR
    RENDER_BLEND_SRCALPHA = 5,      // D3DBLEND_SRCALPHA
    RENDER_BLEND_INVSRCALPHA = 6,   // D3DBLEND_INVSRCALPHA
    RENDER_BLEND_DESTALPHA = 7,     // D3DBLEND_DESTALPHA
    RENDER_BLEND_INVDESTALPHA = 8,  // D3DBLEND_INVDESTALPHA
    RENDER_BLEND_DESTCOLOR = 9,     // D3DBLEND_DESTCOLOR
    RENDER_BLEND_INVDESTCOLOR = 10  // D3DBLEND_INVDESTCOLOR
};

enum RENDER_CULL_MODE
{
    RENDER_CULL_NONE = 1,  // D3DCULL_NONE
    RENDER_CULL_CW = 2,    // D3DCULL_CW
    RENDER_CULL_CCW = 3    // D3DCULL_CCW
};

enum RENDER_COMPARE_FUNC
{
    RENDER_COMPARE_NEVER = 1,         // D3DCMP_NEVER
    RENDER_COMPARE_LESS = 2,          // D3DCMP_LESS
    RENDER_COMPARE_EQUAL = 3,         // D3DCMP_EQUAL
    RENDER_COMPARE_LESSEQUAL = 4,     // D3DCMP_LESSEQUAL
    RENDER_COMPARE_GREATER = 5,       // D3DCMP_GREATER
    RENDER_COMPARE_NOTEQUAL = 6,      // D3DCMP_NOTEQUAL
    RENDER_COMPARE_GREATEREQUAL = 7,  // D3DCMP_GREATEREQUAL
    RENDER_COMPARE_ALWAYS = 8         // D3DCMP_ALWAYS
};

enum RENDER_TEXTURE_BLEND
{
    RENDER_TBLEND_DECAL = 1,          // D3DTBLEND_DECAL
    RENDER_TBLEND_MODULATE = 2,       // D3DTBLEND_MODULATE
    RENDER_TBLEND_DECALALPHA = 3,     // D3DTBLEND_DECALALPHA
    RENDER_TBLEND_MODULATEALPHA = 4,  // D3DTBLEND_MODULATEALPHA
    RENDER_TBLEND_DECALMASK = 5,      // D3DTBLEND_DECALMASK
    RENDER_TBLEND_MODULATEMASK = 6,   // D3DTBLEND_MODULATEMASK
    RENDER_TBLEND_COPY = 7,           // D3DTBLEND_COPY
    RENDER_TBLEND_ADD = 8             // D3DTBLEND_ADD
};

enum RENDER_TEXTURE_ADDRESS
{
    RENDER_TADDRESS_WRAP = 1,    // D3DTADDRESS_WRAP
    RENDER_TADDRESS_MIRROR = 2,  // D3DTADDRESS_MIRROR
    RENDER_TADDRESS_CLAMP = 3,   // D3DTADDRESS_CLAMP
    RENDER_TADDRESS_BORDER = 4   // D3DTADDRESS_BORDER
};

enum RENDER_TEXTURE_FILTER
{
    RENDER_FILTER_NEAREST = 1,           // D3DFILTER_NEAREST
    RENDER_FILTER_LINEAR = 2,            // D3DFILTER_LINEAR
    RENDER_FILTER_MIPNEAREST = 3,        // D3DFILTER_MIPNEAREST
    RENDER_FILTER_MIPLINEAR = 4,         // D3DFILTER_MIPLINEAR
    RENDER_FILTER_LINEARMIPNEAREST = 5,  // D3DFILTER_LINEARMIPNEAREST
    RENDER_FILTER_LINEARMIPLINEAR = 6    // D3DFILTER_LINEARMIPLINEAR
};

enum RENDER_ANTIALIAS_MODE
{
    RENDER_ANTIALIAS_NONE = 0,            // D3DANTIALIAS_NONE
    RENDER_ANTIALIAS_SORTDEPENDENT = 1,   // D3DANTIALIAS_SORTDEPENDENT
    RENDER_ANTIALIAS_SORTINDEPENDENT = 2  // D3DANTIALIAS_SORTINDEPENDENT
};

enum RENDER_FILL_MODE
{
    RENDER_FILL_POINT = 1,      // D3DFILL_POINT
    RENDER_FILL_WIREFRAME = 2,  // D3DFILL_WIREFRAME
    RENDER_FILL_SOLID = 3       // D3DFILL_SOLID
};

enum RENDER_TEXTURE_OP
{
    RENDER_TOP_DISABLE = 1,      // D3DTOP_DISABLE
    RENDER_TOP_SELECTARG1 = 2,   // D3DTOP_SELECTARG1
    RENDER_TOP_SELECTARG2 = 3,   // D3DTOP_SELECTARG2
    RENDER_TOP_MODULATE = 4,     // D3DTOP_MODULATE
    RENDER_TOP_MODULATE2X = 5,   // D3DTOP_MODULATE2X
    RENDER_TOP_MODULATE4X = 6,   // D3DTOP_MODULATE4X
    RENDER_TOP_ADD = 7,          // D3DTOP_ADD
    RENDER_TOP_ADDSIGNED = 8,    // D3DTOP_ADDSIGNED
    RENDER_TOP_ADDSIGNED2X = 9,  // D3DTOP_ADDSIGNED2X
    RENDER_TOP_SUBTRACT = 10,    // D3DTOP_SUBTRACT
    RENDER_TOP_ADDSMOOTH = 11    // D3DTOP_ADDSMOOTH
};

enum RENDER_TEXTURE_ARGUMENT
{
    RENDER_TA_DIFFUSE = 0,  // D3DTA_DIFFUSE
    RENDER_TA_CURRENT = 1,  // D3DTA_CURRENT
    RENDER_TA_TEXTURE = 2,  // D3DTA_TEXTURE
    RENDER_TA_TFACTOR = 3,  // D3DTA_TFACTOR
    RENDER_TA_SPECULAR = 4  // D3DTA_SPECULAR
};

enum RENDER_TEXTURE_MAG_FILTER
{
    RENDER_TMAG_POINT = 1,          // D3DTFG_POINT
    RENDER_TMAG_LINEAR = 2,         // D3DTFG_LINEAR
    RENDER_TMAG_FLATCUBIC = 3,      // D3DTFG_FLATCUBIC
    RENDER_TMAG_GAUSSIANCUBIC = 4,  // D3DTFG_GAUSSIANCUBIC
    RENDER_TMAG_ANISOTROPIC = 5     // D3DTFG_ANISOTROPIC
};

enum RENDER_TEXTURE_MIN_FILTER
{
    RENDER_TMIN_POINT = 1,       // D3DTFN_POINT
    RENDER_TMIN_LINEAR = 2,      // D3DTFN_LINEAR
    RENDER_TMIN_ANISOTROPIC = 3  // D3DTFN_ANISOTROPIC
};

enum RENDER_TEXTURE_MIP_FILTER
{
    RENDER_TMIP_NONE = 1,   // D3DTFP_NONE
    RENDER_TMIP_POINT = 2,  // D3DTFP_POINT
    RENDER_TMIP_LINEAR = 3  // D3DTFP_LINEAR
};

enum TEXTURE_STAGE_STATE_ID
{
    TEXTURE_STAGE_COLOROP = 1,     // D3DTSS_COLOROP
    TEXTURE_STAGE_COLORARG1 = 2,   // D3DTSS_COLORARG1
    TEXTURE_STAGE_COLORARG2 = 3,   // D3DTSS_COLORARG2
    TEXTURE_STAGE_ALPHAOP = 4,     // D3DTSS_ALPHAOP
    TEXTURE_STAGE_ALPHAARG1 = 5,   // D3DTSS_ALPHAARG1
    TEXTURE_STAGE_ALPHAARG2 = 6,   // D3DTSS_ALPHAARG2
    TEXTURE_STAGE_MAGFILTER = 16,  // D3DTSS_MAGFILTER
    TEXTURE_STAGE_MINFILTER = 17,  // D3DTSS_MINFILTER
    TEXTURE_STAGE_MIPFILTER = 18   // D3DTSS_MIPFILTER
};

struct ENGINE_FLOAT3;
struct ENGINE_CONTEXT_SLOT;

// The engine core interface returned by VAPI::v59(VAPI::v50(), 2).
// Every module sees the same 45-slot vtable (destructor plus 44 methods).
class SERVICE
{
public:
    virtual ~SERVICE();                                                                        // +0x00
    virtual long LoadTexture(dword fileName, dword outIndex);                                  // +0x04
    virtual void FreeTexture(dword index);                                                     // +0x08
    virtual long GetTextureInfo(dword index, dword outA, dword outB, dword outC);              // +0x0C
    virtual void TextureSlotUnused(dword slot);                                                // +0x10
    virtual long BindTextureSlot(dword slot, dword textureIndex);                              // +0x14
    virtual long LoadTextureResource(dword fileName);                                          // +0x18
    virtual ENGINE_CONTEXT_SLOT *GetContextSlot(dword index);                                  // +0x1C
    virtual long GetTextureDesc(dword index);                                                  // +0x20
    virtual void SetRenderStateBlock(dword, dword, dword, dword, dword, dword, dword, dword);  // +0x24
    virtual void DrawClippedPolygon(dword textureId, dword verts, dword mode);                 // +0x28
    virtual void DrawGridSprite(float x, float y, float z, float size, dword layer, float alpha, dword columns,
                                dword rows, dword frame);                                     // +0x2C
    virtual void DrawProjectedTriangles(dword verts, dword textureId);                        // +0x30
    virtual void DrawMesh(dword mesh);                                                        // +0x34
    virtual void AnimateInstance(dword index);                                                // +0x38
    virtual void SetGamma(float value);                                                       // +0x3C
    virtual dword IsInstanceVisible(dword coreItemId);                                        // +0x40
    virtual float GetInstanceDistance(dword coreItemId, float);                               // +0x44
    virtual long CheckObjectState(dword, dword, dword);                                       // +0x48
    virtual float GetBounds(dword handle, float *outA, float *outB);                          // +0x4C
    virtual long GetFrameCount(dword index);                                                  // +0x50
    virtual long GetTrack(dword outKeyBase, dword outKeyBase2, dword index, dword subIndex);  // +0x54
    virtual float GetAnimTime(float indexArg);                                                // +0x58
    virtual float ComputeAnimation(dword index, float time);                                  // +0x5C
    virtual long GetAnimIndex(dword index);                                                   // +0x60
    virtual long SetAnimIndex(dword index, dword newIndex);                                   // +0x64
    virtual void RenderCoreItem(dword itemIndex);                                             // +0x68
    virtual void SetRenderState(dword state, dword value);                                    // +0x6C
    virtual long GetRenderState(dword state, dword outValue);                                 // +0x70
    virtual void *GetLayerData();                                                             // +0x74
    virtual void ResetLayerLights();                                                          // +0x78
    virtual long QueryCollision(dword origin, dword angles, dword extents, dword outCount, dword flags,
                                dword handles);  // +0x7C
    virtual float TraceModel(dword start, dword end, dword objectIdOut, dword groupOut, dword triangleOut,
                             dword normalOut, dword flags, dword idList);                   // +0x80
    virtual void ProjectToScreen(dword, dword world, dword screen);                         // +0x84
    virtual void UnprojectFromScreen(dword, dword screen, dword world);                     // +0x88
    virtual void ApplyTransform(dword matrix);                                              // +0x8C
    virtual void UpdateCamera(const ENGINE_FLOAT3 *position, const ENGINE_FLOAT3 *angles);  // +0x90
    virtual void UpdateEntityTransform(dword handle);                                       // +0x94
    virtual long AddLight();                                                                // +0x98
    virtual void RemoveLight(dword slot);                                                   // +0x9C
    virtual long GetLight(dword slot);                                                      // +0xA0
    virtual void RealizeLightNode(dword entityHandle, dword, dword);                        // +0xA4
    virtual bool SetGlobalParam(dword index, dword value, dword param);                     // +0xA8
    virtual void SetTextureStageState(dword stage, dword type, dword value);                // +0xAC
    virtual void DrawSpriteQuads(dword reserved, dword textureId, dword gridWidth, dword gridHeight, dword count,
                                 dword sprites);  // +0xB0
};

#endif
