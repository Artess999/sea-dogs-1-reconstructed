#include <math.h>
#include "cvector.h"
#include "g_view.h"
#include "g04_common.h"

static inline GeometryKeyframe *GeomKeyframes(GeometryTriangleIndices *triangles, int triangleCount)
{
    return reinterpret_cast<GeometryKeyframe *>(triangles + triangleCount);
}

void GEOMETRY::DeleteRecord(int index)
{
    if (index < 0 || index >= m_cacheLimit)
        return;

    ViewAddress<ENGINE_LIGHT_CACHE>(g_lightCache)->RemoveMeshLights(index);
    if (m_records[index].m_lodCount != 0)
        operator delete(m_records[index].m_lods[0]);
    if (m_records[index].m_bsp.m_root != 0)
        operator delete(m_records[index].m_bsp.m_root);
    m_records[index].m_lodCount = 0;
}

int GEOMETRY::GetFrameCount(int index)
{
    if (index < 0 || index >= m_cacheLimit)
        return -1;
    return (int)m_records[index].m_lods[m_records[index].m_animIndex]->m_submeshCount;
}

GeometryGroup *GEOMETRY::GetTrack(void **outVertices, void **outTriangles, int index, int subIndex)
{
    if (index < 0 || index >= m_cacheLimit)
        return 0;
    if (subIndex < 0)
        return 0;

    ENGINE_GEOM_LOD *lod = m_records[index].m_lods[m_records[index].m_animIndex];
    if (subIndex >= (int)lod->m_submeshCount)
        return 0;

    GeometryGroup *group = reinterpret_cast<GeometryGroup *>(lod->m_submeshes[subIndex]);
    *outVertices = (void *)&group->m_vertices[0];
    *outTriangles = (void *)group->GetTriangles();
    return group;
}

int GEOMETRY::GetAnimIndex(int index)
{
    if (index < 0 || index >= m_cacheLimit)
        return -1;
    return m_records[index].m_animIndex;
}

int GEOMETRY::SetAnimIndex(int index, int newIndex)
{
    if (index < 0 || index >= m_cacheLimit)
        return -1;
    int lodCount = m_records[index].m_lodCount;
    if (newIndex >= 0 && newIndex < lodCount)
        m_records[index].m_animIndex = newIndex;
    return lodCount;
}

float GEOMETRY::GetAnimTime(int index)
{
    if (index < 0 || index >= m_cacheLimit)
        return g_f_negOne;
    return m_records[index].m_animTime;
}

#pragma optimize("aw", off)

double GEOMETRY::ComputeAnimation(int index, float time)
{
    if (index < 0 || index >= m_cacheLimit)
        return g_f_negOne;

    ENGINE_GEOM_LOD *anim = m_records[index].m_lods[m_records[index].m_animIndex];
    if ((int)anim->m_maxAnimationKeyCount < 2)
        return g_f_zero;

    if (time >= g_d_zero && (int)anim->m_maxAnimationKeyCount > time)
        m_records[index].m_animTime = time;

    for (int i = 0; i < (int)m_records[index].m_lods[m_records[index].m_animIndex]->m_submeshCount; ++i)
    {
        GeometryGroup *group =
            reinterpret_cast<GeometryGroup *>(m_records[index].m_lods[m_records[index].m_animIndex]->m_submeshes[i]);
        if (time >= g_d_zero && group->m_count - 2 >= time)
        {
            GeometryTriangleIndices *triangleBase = group->GetTriangles();
            double frameValue = floor(m_records[index].m_animTime);
            float blend = m_records[index].m_animTime - frameValue;
            int frame = (int)frameValue;
            GeometryKeyframe *key = GeomKeyframes(triangleBase, group->m_triangleCount) + frame;

            CVECTOR rot;
            CVECTOR drot;
            CVECTOR blended;
            CVECTOR ang;
            rot.x = key[1].m_rot.x - key[0].m_rot.x;
            rot.y = key[1].m_rot.y - key[0].m_rot.y;
            rot.z = key[1].m_rot.z - key[0].m_rot.z;
            drot = rot;
            if (rot.x > 3.1415925f)
                drot.x = rot.x - 6.2831855f;
            if (drot.x < -3.1415925f)
                drot.x = drot.x + 6.283185f;
            if (drot.y > 3.1415925f)
                drot.y -= 6.2831855f;
            if (drot.y < -3.1415925f)
                drot.y += 6.283185f;
            if (drot.z > 3.1415925f)
                drot.z -= 6.2831855f;
            if (drot.z < -3.1415925f)
                drot.z += 6.283185f;

            blended.x = drot.x * blend;
            blended.y = drot.y * blend;
            blended.z = drot.z * blend;
            ang.x = blended.x + key[0].m_rot.x;
            ang.y = blended.y + key[0].m_rot.y;
            ang.z = blended.z + key[0].m_rot.z;

            float cY = (float)cos((double)ang.y);
            float sY = (float)sin((double)ang.y);
            float cX = (float)cos((double)ang.x);
            float sX = (float)sin((double)ang.x);
            float cZ = (float)cos((double)ang.z);
            float sZ = (float)sin((double)ang.z);

            float sZsX = sZ * sX;

            group->m_matrix.m00 = -(sZsX * sY + cZ * cY);
            float cZsX = cZ * sX;
            group->m_matrix.m10 = sZ * cY - cZsX * sY;
            group->m_matrix.m20 = -(cX * sY);
            group->m_matrix.m01 = sZ * cX;
            group->m_matrix.m11 = cZ * cX;
            group->m_matrix.m21 = -sX;
            group->m_matrix.m02 = sZsX * cY - cZ * sY;
            g_animationUpdateCount++;
            group->m_matrix.m12 = cZsX * cY + sZ * sY;
            group->m_matrix.m22 = cX * cY;

            group->m_matrix.m30 = -key[0].m_pos.x - (key[1].m_pos.x - key[0].m_pos.x) * blend;
            group->m_matrix.m31 = (key[1].m_pos.y - key[0].m_pos.y) * blend + key[0].m_pos.y;
            group->m_matrix.m32 = (key[1].m_pos.z - key[0].m_pos.z) * blend + key[0].m_pos.z;
        }
    }
    int keyCount = (int)anim->m_maxAnimationKeyCount;
    return (double)keyCount;
}

#pragma optimize("", on)

float GEOMETRY::GetBounds(int index, float *outA, float *outB)
{
    if (index < 0 || index >= m_cacheLimit)
        return g_f_zero;

    ENGINE_GEOM_BOUNDS &bounds = m_records[index].m_bounds;
    memcpy(outA, &bounds.m_extent, sizeof(CVECTOR));
    memcpy(outB, &bounds.m_min, sizeof(CVECTOR));
    return bounds.m_radius;
}

int GEOMETRY::IsInstanceVisible(int modelHandle, int coreItemId)
{
    int coreLayerIndex = g_server.GetCoreIndex(modelHandle);
    if (coreLayerIndex < 0)
        return 0;
    ENGINE_GEOM_INSTANCE *inst =
        ViewAs<ENGINE_GEOM_INSTANCE>(g_server.m_layerPtrs[coreLayerIndex]->GetEntity(coreItemId));
    if (inst == 0)
        return 0;

    ENGINE *ctx = lpContext;

    if (ctx->m_frustumPlane[0].v[2] * ctx->m_cameraPosition[2] + ctx->m_frustumPlane[0].v[0] * ctx->m_cameraPosition[0]
            + ctx->m_frustumPlane[0].v[1] * ctx->m_cameraPosition[1]
        > inst->m_radius)
        return 0;
    if (ctx->m_frustumPlane[1].v[0] * ctx->m_cameraPosition[0] + ctx->m_frustumPlane[1].v[2] * ctx->m_cameraPosition[2]
            + ctx->m_frustumPlane[1].v[1] * ctx->m_cameraPosition[1]
        > inst->m_radius)
        return 0;
    if (ctx->m_frustumPlane[3].v[2] * ctx->m_cameraPosition[2] + ctx->m_frustumPlane[3].v[0] * ctx->m_cameraPosition[0]
            + ctx->m_frustumPlane[3].v[1] * ctx->m_cameraPosition[1]
        > inst->m_radius)
        return 0;
    if (ctx->m_frustumPlane[2].v[0] * ctx->m_cameraPosition[0] + ctx->m_frustumPlane[2].v[2] * ctx->m_cameraPosition[2]
            + ctx->m_frustumPlane[2].v[1] * ctx->m_cameraPosition[1]
        > inst->m_radius)
        return 0;
    return 1;
}

int GEOMETRY::DrawInstance(int modelHandle, int coreItemId)
{
    int coreLayerIndex = g_server.GetCoreIndex(modelHandle);
    if (coreLayerIndex < 0)
        return 0;

    ENGINE_GEOM_INSTANCE *inst =
        ViewAs<ENGINE_GEOM_INSTANCE>(g_server.m_layerPtrs[coreLayerIndex]->GetEntity(coreItemId));
    int recordIndex = inst->m_recordIndex;
    if (recordIndex == -1)
        return 0;
    if (!IsInstanceVisible(modelHandle, coreItemId))
        return 0;

    ENGINE *ctx = lpContext;
    const float &ratio = ((float)sqrt((double)((inst->m_posX - ctx->m_cameraX) * (inst->m_posX - ctx->m_cameraX)
                                               + (inst->m_posY - ctx->m_cameraY) * (inst->m_posY - ctx->m_cameraY)
                                               + (inst->m_posZ - ctx->m_cameraZ) * (inst->m_posZ - ctx->m_cameraZ)))
                          / inst->m_radius)
                         * ctx->m_projInvTan * 2.0f;
    inst->m_flags |= 0x2000;

    if (inst->m_flags & 2)
    {
        if (recordIndex >= 0 && recordIndex < m_cacheLimit)
        {
            int lodCount = m_records[recordIndex].m_lodCount;
            if (lodCount > 1)
            {
                int frame = -1 - (int)(ratio * -0.2f);
                if (frame < 0)
                    frame = 0;
                if (frame >= lodCount)
                    frame = lodCount - 1;
                int oldFrame = m_records[recordIndex].m_animIndex;
                if (frame >= 0 && frame < lodCount)
                    m_records[recordIndex].m_animIndex = frame;
                if (frame != oldFrame)
                    ViewAddress<ENGINE_LIGHT_CACHE>(g_lightCache)
                        ->RealizeNode(ViewAs<ENGINE_LAYER_NODE>(inst), 0, modelHandle);
            }
        }

        int drawCount = GetFrameCount(recordIndex);
        int renderFlags = 0;
        if (inst->m_flags & 0x200)
            renderFlags = 1;
        for (int i = 0; i < drawCount; ++i)
            lpContext->RenderGeometry(recordIndex, i, renderFlags);
        return 1;
    }

    if (inst->m_flags & 0x40)
        ViewAs<ENGINE_3D_RENDERER>(lpContext)->DrawMesh(reinterpret_cast<ENGINE_MESH *>(recordIndex));
    return 1;
}

int GEOMETRY::DrawInstanceSimple(ENGINE_GEOM_INSTANCE *instance)
{
    if (instance == 0)
        return 0;
    int recordIndex = instance->m_recordIndex;
    if (recordIndex == -1)
        return 0;

    instance->m_flags |= 0x2000;
    if (instance->m_flags & 2)
    {
        if (recordIndex >= 0 && recordIndex < m_cacheLimit)
        {
            if (m_records[recordIndex].m_lodCount > 0)
                m_records[recordIndex].m_animIndex = 0;
        }

        int drawCount = GetFrameCount(recordIndex);
        for (int i = 0; i < drawCount; ++i)
            lpContext->RenderGeometry(recordIndex, i, 1);
    }
    else if (instance->m_flags & 0x40)
    {
        ViewAs<ENGINE_3D_RENDERER>(lpContext)->DrawMesh(reinterpret_cast<ENGINE_MESH *>(recordIndex));
    }
    return 1;
}

float GEOMETRY::GetInstanceDistance(int modelHandle, int coreItemId)
{
    int coreLayerIndex = g_server.GetCoreIndex(modelHandle);
    if (coreLayerIndex < 0)
        return g_f_zero;
    ENGINE_GEOM_INSTANCE *inst =
        ViewAs<ENGINE_GEOM_INSTANCE>(g_server.m_layerPtrs[coreLayerIndex]->GetEntity(coreItemId));
    float radius = inst->m_radius;
    if (radius < 15.0f)
        radius = 15.0f;
    float dz = inst->m_zOffset + inst->m_posZ;
    return radius + (float)sqrt((double)(dz * 499.99997f));
}

int GEOMETRY::AnimateInstance(int modelHandle, int index)
{
    int coreLayerIndex = g_server.GetCoreIndex(modelHandle);
    if (coreLayerIndex < 0)
        return 0;
    if (index == -1)
        return 0;

    int drawCount = index >= 0 && index < m_cacheLimit
                        ? (int)m_records[index].m_lods[m_records[index].m_animIndex]->m_submeshCount
                        : -1;

    for (int i = 0; i < drawCount; ++i)
        lpContext->RenderGeometry(index, i, 0);
    return 1;
}
