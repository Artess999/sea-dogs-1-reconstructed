#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "g06_interfaces.h"

// ---------------------------------------------------------------------------
// ENGINE_CORE_API: 45-slot core/system interface implementation.
// Reference vtables: derived 0x4315F4, base 0x431A20.
// ---------------------------------------------------------------------------

long ENGINE_CORE_API::Is40B650(dword a, dword b)
{
    return !((ENGINE_CONTEXT *)lpContext)->LoadTexture((const char *)a, (int *)b);
}

void ENGINE_CORE_API::Call40B820(dword a)
{
    ((ENGINE_CONTEXT *)lpContext)->FreeTexture((int)a);
}

long ENGINE_CORE_API::Call40B850(dword a, dword b, dword c, dword d)
{
    return (long)((ENGINE_CONTEXT *)lpContext)->GetTextureInfo(
        (int)a, (dword *)b, (dword *)c, (dword *)d);
}

void ENGINE_CORE_API::Call40B8A0(dword a)
{
    ((ENGINE_CONTEXT *)lpContext)->TextureSlotUnused((int)a);
}

long ENGINE_CORE_API::Is40B8B0(dword a, dword b)
{
    return !((ENGINE_CONTEXT *)lpContext)->BindTexture((int)a, (int)b);
}

long ENGINE_CORE_API::Find424E90(dword a)
{
    return (long)((ENGINE_CONTEXT *)lpContext)->LoadTextureResource((const char *)a);
}

ENGINE_CONTEXT_SLOT * ENGINE_CORE_API::GetContextSlot(dword index)
{
    if ((long)index < 0 || index >= 0x800)
        return 0;
    return &lpContext->m_slots[index];
}

long ENGINE_CORE_API::Call426220(dword a)
{
    return (long)((ENGINE_CONTEXT *)lpContext)->GetTextureDesc((int)a);
}

void ENGINE_CORE_API::RenderState8(dword a, dword b, dword c, dword d,
                                   dword e, dword f, dword g, dword h)
{
    (void)a; (void)b; (void)c; (void)d;
    (void)e; (void)f; (void)g; (void)h;
}

void ENGINE_CORE_API::DrawSprite3D(dword a, dword b, dword c)
{
    ((ENGINE_G12_RENDERER *)lpContext)->DrawClippedPolygon(
        (int)a, (const ENGINE_G12_VERTEX *)b, (int)c);
}

void ENGINE_CORE_API::DrawGeneral9(float a0, dword a1, float a2, float a3,
                                   dword a4, float a5, dword a6, dword a7,
                                   dword a8)
{
    ((ENGINE_G12_RENDERER *)lpContext)->DrawGridSprite(
        a0, reinterpret_cast<float&>(a1), a2, a3, (int)a4, a5,
        (int)a6, (int)a7, (int)a8);
}

void ENGINE_CORE_API::Call41D160(dword a, dword b)
{
    ((ENGINE_G12_RENDERER *)lpContext)->DrawProjectedTriangles(
        (const ENGINE_G12_VERTEX *)a, (int)b);
}

void ENGINE_CORE_API::Call41D5A0(dword a)
{
    ((ENGINE_G12_RENDERER *)lpContext)->DrawMesh((ENGINE_G12_MESH *)a);
}

void ENGINE_CORE_API::RemoveLayerObjects(dword a)
{
    ((G04_CACHE *)&g_geometryCache)->AnimateInstance((int)m_nLayerId, (int)a);
}

void ENGINE_CORE_API::SetGamma(float value)
{
    lpContext->m_gamma = value;
}

dword ENGINE_CORE_API::CacheCall16(dword a)
{
    return (dword)sub_410920((int)m_nLayerIndex, (int)a);
}

float ENGINE_CORE_API::CacheCall17(dword a, float b)
{
    (void)b;
    return ((G04_CACHE *)&g_geometryCache)->GetInstanceDistance(
        (int)m_nLayerIndex, (int)a);
}

long ENGINE_CORE_API::Check18(dword a, dword b, dword c)
{
    (void)a; (void)b; (void)c;
    return 0;
}

float ENGINE_CORE_API::CacheCall19(float a, float b, float c)
{
    int index = reinterpret_cast<int&>(a);
    float * outA = reinterpret_cast<float *&>(b);
    float * outB = reinterpret_cast<float *&>(c);
    return ((G04_CACHE *)&g_geometryCache)->GetBounds(index, outA, outB);
}

long ENGINE_CORE_API::CacheCall20(dword a)
{
    return (long)((G04_CACHE *)&g_geometryCache)->GetFrameCount((int)a);
}

long ENGINE_CORE_API::CacheCall21(dword a, dword b, dword c, dword d)
{
    return (long)((G04_CACHE *)&g_geometryCache)->GetTrack(
        (void **)a, (void **)b, (int)c, (int)d);
}

float ENGINE_CORE_API::CacheCall22(float a)
{
    return ((G04_CACHE *)&g_geometryCache)->GetAnimTime(
        reinterpret_cast<int&>(a));
}

float ENGINE_CORE_API::CacheCall23(dword a, float b)
{
    return (float)((G04_CACHE *)&g_geometryCache)->ComputeAnimation(
        (int)a, b);
}

long ENGINE_CORE_API::CacheCall24(dword a)
{
    return (long)((G04_CACHE *)&g_geometryCache)->GetAnimIndex((int)a);
}

long ENGINE_CORE_API::CacheCall25(dword a, dword b)
{
    return (long)((G04_CACHE *)&g_geometryCache)->SetAnimIndex((int)a, (int)b);
}

void ENGINE_CORE_API::ServerCall26(dword a)
{
    ((ENGINE_SERVER *)&g_server)->RenderCoreItem((int)m_nLayerId, (int)a);
}

void ENGINE_CORE_API::Call40C030(dword a, dword b)
{
    ((ENGINE_CONTEXT *)lpContext)->SetRenderState((int)a, (dword)b);
}

long ENGINE_CORE_API::Call40C050(dword a, dword b)
{
    return (long)((ENGINE_CONTEXT *)lpContext)->GetRenderState(
        (int)a, (dword *)b);
}

void * ENGINE_CORE_API::GetLayerData29()
{
    int idx = ((ENGINE_SERVER *)&g_server)->GetCoreIndex((int)m_nLayerId);
    if (idx < 0)
        return 0;
    LAYER * layer = g_server.m_layerPtrs[idx];
    return &layer->m_unk2CFC;
}

void ENGINE_CORE_API::ReleaseModels30()
{
    ((ENGINE_LIGHT_CACHE *)g_77DD20)->ResetLayer((int)m_nLayerId);
}

long ENGINE_CORE_API::CacheCall31(dword a, dword b, dword c, dword d,
                                  dword e, dword f)
{
    return (long)((CollisionWorld *)&g_geometryCache)->Query(
        (int)m_nLayerId, (float *)a, (float *)b, (float *)c,
        (int *)d, (int)e, (int *)f);
}

float ENGINE_CORE_API::CacheCall32(dword a, dword b, dword c, dword d,
                                   dword e, dword f, dword g, dword h)
{
    return (float)((EngineGeometry *)&g_geometryCache)->TraceModel(
        (int)m_nLayerId, (const float *)a, (const float *)b,
        (dword *)c, (dword *)d, (dword *)e, (float *)f,
        (char)g, (const dword *)h);
}

void ENGINE_CORE_API::Call40C070(dword a, dword b, dword c)
{
    (void)a;
    ((ENGINE_CONTEXT *)lpContext)->ProjectToScreen(
        (const float *)b, (float *)c);
}

void ENGINE_CORE_API::Call40C110(dword a, dword b, dword c)
{
    (void)a;
    ((ENGINE_CONTEXT *)lpContext)->UnprojectFromScreen(
        (const float *)b, (float *)c);
}

void ENGINE_CORE_API::Call41DF50(dword a)
{
    ((ENGINE_G12_RENDERER *)lpContext)->ApplyTransform(
        (const ENGINE_G12_MATRIX4 *)a);
}

void ENGINE_CORE_API::TransformVector2(const ENGINE_FLOAT3 * a,
                                       const ENGINE_FLOAT3 * b)
{
    ((ENGINE_G12_RENDERER *)lpContext)->UpdateCamera(
        a->x, a->y, a->z, b->x, b->y, b->z);
}

void ENGINE_CORE_API::LayerCall37(dword a)
{
    LAYER * layer = g_server.m_layerPtrs[m_nLayerIndex];
    layer->UpdateEntityTransform((int)a);
}

long ENGINE_CORE_API::ModelCall38()
{
    return (long)((ENGINE_LIGHT_CACHE *)g_77DD20)->AddLight(
        (int)m_nLayerId, 0);
}

void ENGINE_CORE_API::ModelCall39(dword a)
{
    ((ENGINE_LIGHT_CACHE *)g_77DD20)->RemoveLight((int)m_nLayerId, (int)a);
}

long ENGINE_CORE_API::ModelCall40(dword a)
{
    return (long)((ENGINE_LIGHT_CACHE *)g_77DD20)->GetLight(
        (int)m_nLayerId, (int)a);
}

void ENGINE_CORE_API::ModelCall41(dword a, dword b, dword c)
{
    (void)b; (void)c;
    int result = ((ENGINE_SERVER *)&g_server)->GetCoreIndex((int)m_nLayerId);
    if (result < 0)
        return;
    LAYER * layer = g_server.m_layerPtrs[result];
    ENGINE_ENTITY * v = layer->GetEntity((int)a);
    ((ENGINE_LIGHT_CACHE *)g_77DD20)->RealizeNode(
        (G10_LAYER_NODE *)v, 0, (int)m_nLayerId);
}

bool ENGINE_CORE_API::Call40C2A0(dword a, dword b, dword c)
{
    return ((ENGINE_CONTEXT *)lpContext)->SetGlobalParam(
        (int)a, (dword)b, reinterpret_cast<float&>(c));
}

void ENGINE_CORE_API::Call40C2C0(dword a, dword b, dword c)
{
    ((ENGINE_CONTEXT *)lpContext)->SetTextureStageState(
        (dword)a, (dword)b, (dword)c);
}

void ENGINE_CORE_API::Call40C2F0(dword a, dword b, dword c, dword d,
                                 dword e, dword f)
{
    ((ENGINE_CONTEXT *)lpContext)->DrawSpriteQuads(
        (int)a, (int)b, (int)c, (int)d, (int)e,
        (ENGINE_SPRITE_INSTANCE *)f);
}
