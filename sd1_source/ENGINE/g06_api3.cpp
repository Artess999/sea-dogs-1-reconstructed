#include <windows.h>
#include "g_view.h"
#include <stdlib.h>
#include <string.h>
#include "g06_interfaces.h"

// ---------------------------------------------------------------------------
// ENGINE_CORE_API: 45-slot core/system interface implementation.
// Reference vtables: derived 0x4315F4, base 0x431A20.
// ---------------------------------------------------------------------------

long ENGINE_CORE_API::LoadTexture(dword fileName, dword outIndex)
{
    return !lpContext->LoadTexture((const char *)fileName, (int *)outIndex);
}

void ENGINE_CORE_API::FreeTexture(dword index)
{
    lpContext->FreeTexture((int)index);
}

long ENGINE_CORE_API::GetTextureInfo(dword index, dword outA, dword outB, dword outC)
{
    return (long)lpContext->GetTextureInfo((int)index, (dword *)outA, (dword *)outB, (dword *)outC);
}

void ENGINE_CORE_API::TextureSlotUnused(dword slot)
{
    lpContext->TextureSlotUnused((int)slot);
}

long ENGINE_CORE_API::BindTextureSlot(dword slot, dword textureIndex)
{
    return !lpContext->BindTextureSlot((int)slot, (int)textureIndex);
}

long ENGINE_CORE_API::LoadTextureResource(dword fileName)
{
    return (long)lpContext->CreateTexture((const char *)fileName);
}

ENGINE_CONTEXT_SLOT *ENGINE_CORE_API::GetContextSlot(dword index)
{
    if ((long)index < 0 || (long)index >= 0x800)
        return 0;
    return (ENGINE_CONTEXT_SLOT *)&lpContext->m_slots[index];
}

long ENGINE_CORE_API::GetTextureDesc(dword index)
{
    return (long)lpContext->GetTextureDesc((int)index);
}

void ENGINE_CORE_API::SetRenderStateBlock(dword, dword, dword, dword, dword, dword, dword, dword)
{
}

void ENGINE_CORE_API::DrawClippedPolygon(dword textureId, dword verts, dword mode)
{
    ViewAs<ENGINE_G12_RENDERER>(lpContext)->DrawClippedPolygon((int)textureId, (const ENGINE_G12_VERTEX *)verts,
                                                               (int)mode);
}

void ENGINE_CORE_API::DrawGridSprite(float x, dword y, float z, float size, dword layer, float alpha, dword columns,
                                     dword rows, dword frame)
{
    ViewAs<ENGINE_G12_RENDERER>(lpContext)->DrawGridSprite(x, reinterpret_cast<float &>(y), z, size, (int)layer, alpha,
                                                           (int)columns, (int)rows, (int)frame);
}

void ENGINE_CORE_API::DrawProjectedTriangles(dword verts, dword textureId)
{
    ViewAs<ENGINE_G12_RENDERER>(lpContext)->DrawProjectedTriangles((const ENGINE_G12_VERTEX *)verts, (int)textureId);
}

void ENGINE_CORE_API::DrawMesh(dword mesh)
{
    ViewAs<ENGINE_G12_RENDERER>(lpContext)->DrawMesh(ViewAddress<ENGINE_G12_MESH>(mesh));
}

void ENGINE_CORE_API::AnimateInstance(dword index)
{
    ViewAs<G04_CACHE>(&g_geometryCache)->AnimateInstance((int)m_nLayerId, (int)index);
}

void ENGINE_CORE_API::SetGamma(float value)
{
    lpContext->m_gamma = value;
}

dword ENGINE_CORE_API::IsInstanceVisible(dword coreItemId)
{
    return (dword)ViewAs<G04_CACHE>(&g_geometryCache)->IsInstanceVisible((int)m_nLayerIndex, (int)coreItemId);
}

float ENGINE_CORE_API::GetInstanceDistance(dword coreItemId, float)
{
    return ViewAs<G04_CACHE>(&g_geometryCache)->GetInstanceDistance((int)m_nLayerIndex, (int)coreItemId);
}

long ENGINE_CORE_API::CheckObjectState(dword, dword, dword)
{
    return 0;
}

float ENGINE_CORE_API::GetBounds(float indexArg, float outAArg, float outBArg)
{
    int index = reinterpret_cast<int &>(indexArg);
    float *outA = reinterpret_cast<float *&>(outAArg);
    float *outB = reinterpret_cast<float *&>(outBArg);
    return ViewAs<G04_CACHE>(&g_geometryCache)->GetBounds(index, outA, outB);
}

long ENGINE_CORE_API::GetFrameCount(dword index)
{
    return (long)ViewAs<G04_CACHE>(&g_geometryCache)->GetFrameCount((int)index);
}

long ENGINE_CORE_API::GetTrack(dword outKeyBase, dword outKeyBase2, dword index, dword subIndex)
{
    return (long)ViewAs<G04_CACHE>(&g_geometryCache)
        ->GetTrack((void **)outKeyBase, (void **)outKeyBase2, (int)index, (int)subIndex);
}

float ENGINE_CORE_API::GetAnimTime(float indexArg)
{
    return ViewAs<G04_CACHE>(&g_geometryCache)->GetAnimTime(reinterpret_cast<int &>(indexArg));
}

float ENGINE_CORE_API::ComputeAnimation(dword index, float time)
{
    return (float)ViewAs<G04_CACHE>(&g_geometryCache)->ComputeAnimation((int)index, time);
}

long ENGINE_CORE_API::GetAnimIndex(dword index)
{
    return (long)ViewAs<G04_CACHE>(&g_geometryCache)->GetAnimIndex((int)index);
}

long ENGINE_CORE_API::SetAnimIndex(dword index, dword newIndex)
{
    return (long)ViewAs<G04_CACHE>(&g_geometryCache)->SetAnimIndex((int)index, (int)newIndex);
}

void ENGINE_CORE_API::RenderCoreItem(dword itemIndex)
{
    ViewAs<ENGINE_SERVER>(&g_server)->RenderCoreItem((int)m_nLayerId, (int)itemIndex);
}

void ENGINE_CORE_API::SetRenderState(dword state, dword value)
{
    lpContext->SetRenderState((int)state, (dword)value);
}

long ENGINE_CORE_API::GetRenderState(dword state, dword outValue)
{
    return (long)lpContext->GetRenderState((int)state, (dword *)outValue);
}

void *ENGINE_CORE_API::GetLayerData()
{
    int idx = ViewAs<ENGINE_SERVER>(&g_server)->GetCoreIndex((int)m_nLayerId);
    if (idx < 0)
        return 0;
    LAYER *layer = g_server.m_layerPtrs[idx];
    return &layer->m_layerData;
}

void ENGINE_CORE_API::ResetLayerLights()
{
    ViewAddress<ENGINE_LIGHT_CACHE>(g_lightCache)->ResetLayer((int)m_nLayerId);
}

long ENGINE_CORE_API::QueryCollision(dword origin, dword angles, dword extents, dword outCount, dword flags,
                                     dword handles)
{
    return (long)ViewAs<CollisionWorld>(&g_geometryCache)
        ->Query((int)m_nLayerId, (float *)origin, (float *)angles, (float *)extents, (int *)outCount, (int)flags,
                (int *)handles);
}

float ENGINE_CORE_API::TraceModel(dword start, dword end, dword objectIdOut, dword groupOut, dword triangleOut,
                                  dword normalOut, dword flags, dword idList)
{
    return (float)ViewAs<EngineGeometry>(&g_geometryCache)
        ->TraceModel((int)m_nLayerId, (const float *)start, (const float *)end, (dword *)objectIdOut, (dword *)groupOut,
                     (dword *)triangleOut, (float *)normalOut, (char)flags, (const dword *)idList);
}

void ENGINE_CORE_API::ProjectToScreen(dword, dword world, dword screen)
{
    lpContext->ProjectToScreen((const float *)world, (float *)screen);
}

void ENGINE_CORE_API::UnprojectFromScreen(dword, dword screen, dword world)
{
    lpContext->UnprojectFromScreen((const float *)screen, (float *)world);
}

void ENGINE_CORE_API::ApplyTransform(dword matrix)
{
    ViewAs<ENGINE_G12_RENDERER>(lpContext)->ApplyTransform((const ENGINE_G12_MATRIX4 *)matrix);
}

void ENGINE_CORE_API::UpdateCamera(const ENGINE_FLOAT3 *position, const ENGINE_FLOAT3 *angles)
{
    ViewAs<ENGINE_G12_RENDERER>(lpContext)->UpdateCamera(position->x, position->y, position->z, angles->x, angles->y,
                                                         angles->z);
}

void ENGINE_CORE_API::UpdateEntityTransform(dword handle)
{
    LAYER *layer = g_server.m_layerPtrs[m_nLayerIndex];
    layer->UpdateEntityTransform((int)handle);
}

long ENGINE_CORE_API::AddLight()
{
    return (long)ViewAddress<ENGINE_LIGHT_CACHE>(g_lightCache)->AddLight((int)m_nLayerId, 0);
}

void ENGINE_CORE_API::RemoveLight(dword slot)
{
    ViewAddress<ENGINE_LIGHT_CACHE>(g_lightCache)->RemoveLight((int)m_nLayerId, (int)slot);
}

long ENGINE_CORE_API::GetLight(dword slot)
{
    return (long)ViewAddress<ENGINE_LIGHT_CACHE>(g_lightCache)->GetLight((int)m_nLayerId, (int)slot);
}

void ENGINE_CORE_API::RealizeLightNode(dword entityHandle, dword, dword)
{
    int result = ViewAs<ENGINE_SERVER>(&g_server)->GetCoreIndex((int)m_nLayerId);
    if (result < 0)
        return;
    LAYER *layer = g_server.m_layerPtrs[result];
    ENGINE_ENTITY *entity = layer->GetEntity((int)entityHandle);
    ViewAddress<ENGINE_LIGHT_CACHE>(g_lightCache)->RealizeNode(ViewAs<G10_LAYER_NODE>(entity), 0, (int)m_nLayerId);
}

bool ENGINE_CORE_API::SetGlobalParam(dword index, dword value, dword param)
{
    return lpContext->SetGlobalParam((int)index, (dword)value, reinterpret_cast<float &>(param));
}

void ENGINE_CORE_API::SetTextureStageState(dword stage, dword type, dword value)
{
    lpContext->SetTextureStageState((dword)stage, (dword)type, (dword)value);
}

void ENGINE_CORE_API::DrawSpriteQuads(dword reserved, dword textureId, dword gridWidth, dword gridHeight, dword count,
                                      dword sprites)
{
    lpContext->DrawSpriteQuads((int)reserved, (int)textureId, (int)gridWidth, (int)gridHeight, (int)count,
                               ViewAddress<ENGINE_SPRITE_INSTANCE>(sprites));
}
