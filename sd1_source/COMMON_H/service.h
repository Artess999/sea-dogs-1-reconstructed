#ifndef _SERVICE_H_
#define _SERVICE_H_

#include "d_types.h"

// Render state ids accepted by SERVICE::SetRenderState/GetRenderState. Values
// match the Direct3D state identifiers used by the original engine.
enum RENDER_STATE_ID
{
    RENDER_STATE_TEXTUREADDRESS = 0x03,    // D3DRENDERSTATE_TEXTUREADDRESS
    RENDER_STATE_ZENABLE = 0x07,           // D3DRENDERSTATE_ZENABLE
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
