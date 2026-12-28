#include <math.h>
#include "cvector.h"
#include "g_view.h"
#include "g04_common.h"

struct G04_CACHE_BOUNDS
{
    CVECTOR m_boundsA;  // +0x00
    CVECTOR m_boundsB;  // +0x0C
    float m_radius;     // +0x18
};

// ---------------------------------------------------------------------------
// Geometry / animation cache methods (0x410110..0x410AC0).
// ---------------------------------------------------------------------------

void G04_CACHE::DeleteRecord(int index)
{
    if (index < 0 || index >= m_records[0].m_headerMax)
        return;

    ViewAddress<ENGINE_LIGHT_CACHE>(g_lightCache)->RemoveMeshLights(index);
    G04_CACHE_RECORD *record = &m_records[index];
    if (record->m_count != 0)
        operator delete(record->m_frames[0]);
    if (record->m_extra != 0)
        operator delete(record->m_extra);
    record->m_count = 0;
}

int G04_CACHE::GetFrameCount(int index)
{
    if (index < 0 || index >= m_records[0].m_headerMax)
        return -1;
    return m_records[index].m_frames[m_records[index].m_animIndex]->m_count;
}

G04_TRACK *G04_CACHE::GetTrack(void **outKeyBase, void **outKeyBase2, int index, int subIndex)
{
    if (index < 0 || index >= m_records[0].m_headerMax)
        return 0;
    if (subIndex < 0)
        return 0;

    G04_ANIM_SET *set = m_records[index].m_frames[m_records[index].m_animIndex];
    if (subIndex >= set->m_count)
        return 0;

    G04_TRACK *track = set->m_tracks[subIndex];
    *outKeyBase = (void *)&track->m_keyData[0];
    *outKeyBase2 = (void *)&track->m_keyData[40 * track->m_frameBase];
    return track;
}

int G04_CACHE::GetAnimIndex(int index)
{
    if (index < 0 || index >= m_records[0].m_headerMax)
        return -1;
    return m_records[index].m_animIndex;
}

int G04_CACHE::SetAnimIndex(int index, int newIndex)
{
    if (index < 0 || index >= m_records[0].m_headerMax)
        return -1;
    G04_CACHE_RECORD *record = &m_records[index];
    int result = record->m_count;
    if (newIndex >= 0 && newIndex < result)
        record->m_animIndex = newIndex;
    return result;
}

float G04_CACHE::GetAnimTime(int index)
{
    if (index < 0 || index >= m_records[0].m_headerMax)
        return g_f_negOne;
    return m_records[index].m_animTime;
}

// The reference schedule keeps the animation counter as a load/inc/store split
// around the matrix math; it needs the non-aliasing/no-Oa model of this TU.
#pragma optimize("aw", off)
double G04_CACHE::ComputeAnimation(int index, float time)
{
    if (index < 0 || index >= m_records[0].m_headerMax)
        return g_f_negOne;

    G04_CACHE_RECORD *record = &m_records[index];
    G04_ANIM_SET *anim = m_records[index].m_frames[m_records[index].m_animIndex];
    if (anim->m_length < 2)
        return g_f_zero;

    if (time >= g_d_zero && anim->m_length > time)
        record->m_animTime = time;

    for (int i = 0; i < m_records[index].m_frames[m_records[index].m_animIndex]->m_count; ++i)
    {
        G04_TRACK *track = m_records[index].m_frames[m_records[index].m_animIndex]->m_tracks[i];
        if (time >= g_d_zero && track->m_count - 2 >= time)
        {
            byte *frameBase = track->m_keyData + 40 * track->m_frameBase;
            double frameValue = floor(record->m_animTime);
            float blend = record->m_animTime - frameValue;
            int frame = (int)frameValue;
            G04_KEYFRAME *key = reinterpret_cast<G04_KEYFRAME *>(
                frameBase + 6 * track->m_keyOffset) + frame;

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

            track->m_matrix.m00 = -(sZsX * sY + cZ * cY);
            float cZsX = cZ * sX;
            track->m_matrix.m10 = sZ * cY - cZsX * sY;
            track->m_matrix.m20 = -(cX * sY);
            track->m_matrix.m01 = sZ * cX;
            track->m_matrix.m11 = cZ * cX;
            track->m_matrix.m21 = -sX;
            track->m_matrix.m02 = sZsX * cY - cZ * sY;
            g_animationUpdateCount++;
            track->m_matrix.m12 = cZsX * cY + sZ * sY;
            track->m_matrix.m22 = cX * cY;

            track->m_matrix.m30 = -key[0].m_pos.x - (key[1].m_pos.x - key[0].m_pos.x) * blend;
            track->m_matrix.m31 = (key[1].m_pos.y - key[0].m_pos.y) * blend + key[0].m_pos.y;
            track->m_matrix.m32 = (key[1].m_pos.z - key[0].m_pos.z) * blend + key[0].m_pos.z;
        }
    }
    return (double)anim->m_length;
}

#pragma optimize("", on)

float G04_CACHE::GetBounds(int index, float *outA, float *outB)
{
    if (index < 0 || index >= m_records[0].m_headerMax)
        return g_f_zero;

    G04_CACHE_BOUNDS *bounds = reinterpret_cast<G04_CACHE_BOUNDS *>(&m_records[index].m_boundsAX);
    *reinterpret_cast<CVECTOR *>(outA) = bounds->m_boundsA;
    *reinterpret_cast<CVECTOR *>(outB) = bounds->m_boundsB;
    return bounds->m_radius;
}

int G04_CACHE::IsInstanceVisible(int modelHandle, int coreItemId)
{
    int idx = ViewAs<ENGINE_SERVER>(&g_server)->GetCoreIndex(modelHandle);
    if (idx < 0)
        return 0;
    G04_TEXTURE_INSTANCE *inst = ViewAs<G04_TEXTURE_INSTANCE>(g_server.m_layerPtrs[idx]->GetEntity(coreItemId));
    if (inst == 0)
        return 0;

    ENGINE *ctx = lpContext;

    if (ctx->m_frustumPlane[0].v[2] * ctx->m_lightDir[2] + ctx->m_frustumPlane[0].v[0] * ctx->m_lightDir[0]
            + ctx->m_frustumPlane[0].v[1] * ctx->m_lightDir[1]
        > inst->m_radius)
        return 0;
    if (ctx->m_frustumPlane[1].v[0] * ctx->m_lightDir[0] + ctx->m_frustumPlane[1].v[2] * ctx->m_lightDir[2]
            + ctx->m_frustumPlane[1].v[1] * ctx->m_lightDir[1]
        > inst->m_radius)
        return 0;
    if (ctx->m_frustumPlane[3].v[2] * ctx->m_lightDir[2] + ctx->m_frustumPlane[3].v[0] * ctx->m_lightDir[0]
            + ctx->m_frustumPlane[3].v[1] * ctx->m_lightDir[1]
        > inst->m_radius)
        return 0;
    if (ctx->m_frustumPlane[2].v[0] * ctx->m_lightDir[0] + ctx->m_frustumPlane[2].v[2] * ctx->m_lightDir[2]
            + ctx->m_frustumPlane[2].v[1] * ctx->m_lightDir[1]
        > inst->m_radius)
        return 0;
    return 1;
}

int G04_CACHE::DrawInstance(int modelHandle, int coreItemId)
{
    int idx = ViewAs<ENGINE_SERVER>(&g_server)->GetCoreIndex(modelHandle);
    if (idx < 0)
        return 0;

    G04_TEXTURE_INSTANCE *inst = ViewAs<G04_TEXTURE_INSTANCE>(g_server.m_layerPtrs[idx]->GetEntity(coreItemId));
    int recordIndex = inst->m_recordIndex;
    if (recordIndex == -1)
        return 0;
    if (!IsInstanceVisible(modelHandle, coreItemId))
        return 0;

    ENGINE *ctx = lpContext;
    const float &ratio = ((float)sqrt((double)((inst->m_posX - ctx->m_camX) * (inst->m_posX - ctx->m_camX)
                                               + (inst->m_posY - ctx->m_camY) * (inst->m_posY - ctx->m_camY)
                                               + (inst->m_posZ - ctx->m_camZ) * (inst->m_posZ - ctx->m_camZ)))
                          / inst->m_radius)
                         * ctx->m_projInvTan * 2.0f;
    inst->m_flags |= 0x2000;

    if (inst->m_flags & 2)
    {
        if (recordIndex >= 0 && recordIndex < m_records[0].m_headerMax)
        {
            G04_CACHE_RECORD *record = &m_records[recordIndex];
            int frameCount = record->m_count;
            if (frameCount > 1)
            {
                int frame = -1 - (int)(ratio * -0.2f);
                if (frame < 0)
                    frame = 0;
                if (frame >= frameCount)
                    frame = frameCount - 1;
                int oldFrame = record->m_animIndex;
                if (frame >= 0 && frame < frameCount)
                    record->m_animIndex = frame;
                if (frame != oldFrame)
                    ViewAddress<ENGINE_LIGHT_CACHE>(g_lightCache)
                        ->RealizeNode(ViewAs<G10_LAYER_NODE>(inst), 0, modelHandle);
            }
        }

        int drawCount = GetFrameCount(recordIndex);
        int flag = 0;
        if (inst->m_flags & 0x200)
            flag = 1;
        for (int i = 0; i < drawCount; ++i)
            ViewAs<ENGINE>(lpContext)->RenderGeometry(recordIndex, i, flag);
        return 1;
    }

    if (inst->m_flags & 0x40)
        ViewAs<ENGINE_G12_RENDERER>(lpContext)->DrawMesh(reinterpret_cast<ENGINE_G12_MESH *>(recordIndex));
    return 1;
}

int G04_CACHE::DrawInstanceSimple(G04_TEXTURE_INSTANCE *instance)
{
    if (instance == 0)
        return 0;
    int recordIndex = instance->m_recordIndex;
    if (recordIndex == -1)
        return 0;

    instance->m_flags |= 0x2000;
    if (instance->m_flags & 2)
    {
        if (recordIndex >= 0 && recordIndex < m_records[0].m_headerMax)
        {
            if (m_records[recordIndex].m_count > 0)
                m_records[recordIndex].m_animIndex = 0;
        }

        int drawCount = GetFrameCount(recordIndex);
        for (int i = 0; i < drawCount; ++i)
            ViewAs<ENGINE>(lpContext)->RenderGeometry(recordIndex, i, 1);
    }
    else if (instance->m_flags & 0x40)
    {
        ViewAs<ENGINE_G12_RENDERER>(lpContext)->DrawMesh(reinterpret_cast<ENGINE_G12_MESH *>(recordIndex));
    }
    return 1;
}

float G04_CACHE::GetInstanceDistance(int modelHandle, int coreItemId)
{
    int idx = ViewAs<ENGINE_SERVER>(&g_server)->GetCoreIndex(modelHandle);
    if (idx < 0)
        return g_f_zero;
    G04_TEXTURE_INSTANCE *inst = ViewAs<G04_TEXTURE_INSTANCE>(g_server.m_layerPtrs[idx]->GetEntity(coreItemId));
    float radius = inst->m_radius;
    if (radius < 15.0f)
        radius = 15.0f;
    float dz = inst->m_zOffset + inst->m_posZ;
    return radius + (float)sqrt((double)(dz * 499.99997f));
}

int G04_CACHE::AnimateInstance(int modelHandle, int index)
{
    int idx = ViewAs<ENGINE_SERVER>(&g_server)->GetCoreIndex(modelHandle);
    if (idx < 0)
        return 0;
    if (index == -1)
        return 0;

    int drawCount = index >= 0 && index < m_records[0].m_headerMax
                        ? m_records[index].m_frames[m_records[index].m_animIndex]->m_count
                        : -1;

    for (int i = 0; i < drawCount; ++i)
        ViewAs<ENGINE>(lpContext)->RenderGeometry(index, i, 0);
    return 1;
}
