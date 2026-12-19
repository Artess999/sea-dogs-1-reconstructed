#include <math.h>
#include "g_view.h"
#include "g04_common.h"

// ---------------------------------------------------------------------------
// Geometry / animation cache methods (0x410110..0x410AC0).
// ---------------------------------------------------------------------------

void G04_CACHE::DeleteRecord(int index)
{
    if (index < 0 || index >= m_records[0].m_headerMax)
        return;

    ViewAddress<ENGINE_LIGHT_CACHE>(g_77DD20)->RemoveMeshLights(index);
    G04_CACHE_RECORD * record = &m_records[index];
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
    G04_CACHE_RECORD * record = &m_records[index];
    return record->m_frames[record->m_animIndex]->m_count;
}

G04_TRACK * G04_CACHE::GetTrack(void ** outKeyBase, void ** outKeyBase2,
                                int index, int subIndex)
{
    if (index < 0 || index >= m_records[0].m_headerMax)
        return 0;
    if (subIndex < 0)
        return 0;

    G04_CACHE_RECORD * record = &m_records[index];
    G04_ANIM_SET * set = record->m_frames[record->m_animIndex];
    if (subIndex >= set->m_count)
        return 0;

    G04_TRACK * track = set->m_tracks[subIndex];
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
    G04_CACHE_RECORD * record = &m_records[index];
    int result = record->m_count;
    if (newIndex >= 0 && newIndex < result)
        record->m_animIndex = newIndex;
    return result;
}

float G04_CACHE::GetAnimTime(int index)
{
    if (index < 0 || index >= m_records[0].m_headerMax)
        return -1.0f;
    return m_records[index].m_animTime;
}

double G04_CACHE::ComputeAnimation(int index, float time)
{
    if (index < 0 || index >= m_records[0].m_headerMax)
        return -1.0;

    G04_CACHE_RECORD * record = &m_records[index];
    G04_ANIM_SET * set = record->m_frames[record->m_animIndex];
    if (set->m_length < 2)
        return 0.0;

    if (time >= 0.0f && (double)set->m_length > (double)time)
        record->m_animTime = time;

    int trackCount = set->m_count;
    if (trackCount > 0)
    {
        for (int i = 0; i < trackCount; ++i)
        {
            G04_TRACK * track = set->m_tracks[i];
            if (time >= 0.0f && (double)(track->m_count - 2) >= (double)time)
            {
                double frameValue = floor((double)record->m_animTime);
                float blend = (float)((double)record->m_animTime - frameValue);
                int frame = (int)frameValue;
                G04_KEYFRAME * from = track->KeyframeAt(frame);
                G04_KEYFRAME * to = track->KeyframeAt(frame + 1);

                float rx = to->m_rotX - from->m_rotX;
                float ry = to->m_rotY - from->m_rotY;
                float rz = to->m_rotZ - from->m_rotZ;
                float drx = rx;
                float dry = ry;
                if (rx > 3.1415925f)
                    drx = rx - 6.2831855f;
                if (drx < -3.1415925f)
                    drx = drx + 6.283185f;
                if (ry > 3.1415925f)
                    dry = ry - 6.2831855f;
                if (dry < -3.1415925f)
                    dry = dry + 6.283185f;
                if (rz > 3.1415925f)
                    rz = rz - 6.2831855f;
                if (rz < -3.1415925f)
                    rz = rz + 6.283185f;

                float angleX = drx * blend + from->m_rotX;
                float angleY = dry * blend + from->m_rotY;
                float angleZ = rz * blend + from->m_rotZ;

                float cX = (float)cos((double)angleX);
                float sX = (float)sin((double)angleX);
                float cY = (float)cos((double)angleY);
                float sY = (float)sin((double)angleY);
                float cZ = (float)cos((double)angleZ);
                float sZ = (float)sin((double)angleZ);

                float sZsX = sZ * sX;
                float cZsX = cZ * sX;

                track->m_mat00 = -(sZsX * sY + cZ * cY);
                track->m_mat01 = sZ * cX;
                track->m_mat02 = sZsX * cY - cZ * sY;
                track->m_mat10 = sZ * cY - cZsX * sY;
                track->m_mat11 = cZ * cX;
                track->m_mat12 = cZsX * cY + sZ * sY;
                track->m_mat20 = -(cX * sY);
                track->m_mat21 = -sX;
                track->m_mat22 = cX * cY;

                track->m_transX = -from->m_posX - (to->m_posX - from->m_posX) * blend;
                track->m_transY = (to->m_posY - from->m_posY) * blend + from->m_posY;
                track->m_transZ = (to->m_posZ - from->m_posZ) * blend + from->m_posZ;
                dword_44D6D4++;
            }
        }
    }
    return (double)set->m_length;
}

float G04_CACHE::GetBounds(int index, float * outA, float * outB)
{
    if (index < 0 || index >= m_records[0].m_headerMax)
        return 0.0f;

    G04_CACHE_RECORD * record = &m_records[index];
    outA[0] = record->m_unk10;
    outA[1] = record->m_unk14;
    outA[2] = record->m_unk18;
    outB[0] = record->m_unk1C;
    outB[1] = record->m_unk20;
    outB[2] = record->m_unk24;
    return record->m_unk28;
}

int __stdcall sub_410920(int modelHandle, int coreItemId)
{
    int idx = ViewAs<ENGINE_SERVER>(&g_server)->GetCoreIndex(modelHandle);
    if (idx < 0)
        return 0;
    G04_TEXTURE_INSTANCE * inst =
        ViewAs<G04_TEXTURE_INSTANCE>(g_server.m_layerPtrs[idx]->GetEntity(coreItemId));
    if (inst == 0)
        return 0;

    ENGINE_CONTEXT * ctx = lpContext;
    float lx = ctx->m_lightDir[0];
    float ly = ctx->m_lightDir[1];
    float lz = ctx->m_lightDir[2];
    float radius = inst->m_radius;

    if (ctx->m_corners[0][0] * lx + ctx->m_corners[0][1] * ly +
        ctx->m_corners[0][2] * lz > radius)
        return 0;
    if (ctx->m_corners[1][0] * lx + ctx->m_corners[1][1] * ly +
        ctx->m_corners[1][2] * lz > radius)
        return 0;
    if (ctx->m_corners[3][0] * lx + ctx->m_corners[3][1] * ly +
        ctx->m_corners[3][2] * lz > radius)
        return 0;
    if (ctx->m_corners[2][0] * lx + ctx->m_corners[2][1] * ly +
        ctx->m_corners[2][2] * lz > radius)
        return 0;
    return 1;
}

int G04_CACHE::DrawInstance(int modelHandle, int coreItemId)
{
    int idx = ViewAs<ENGINE_SERVER>(&g_server)->GetCoreIndex(modelHandle);
    if (idx < 0)
        return 0;

    G04_TEXTURE_INSTANCE * inst =
        ViewAs<G04_TEXTURE_INSTANCE>(g_server.m_layerPtrs[idx]->GetEntity(coreItemId));
    int recordIndex = inst->m_recordIndex;
    if (recordIndex == -1)
        return 0;
    if (!sub_410920(modelHandle, coreItemId))
        return 0;

    ENGINE_CONTEXT * ctx = lpContext;
    dword flags = inst->m_flags;
    float dx = inst->m_posX - ctx->m_camX;
    float dy = inst->m_posY - ctx->m_camY;
    float dz = inst->m_posZ - ctx->m_camZ;
    float dist = (float)sqrt((double)(dx * dx + dy * dy + dz * dz));
    flags |= 0x2000;
    inst->m_flags = flags;
    float ratio = (dist / inst->m_radius) * ctx->m_unk_9C450 * 2.0f;

    if ((flags & 2) == 0)
    {
        if ((flags & 0x40) != 0)
            ViewAs<ENGINE_G12_RENDERER>(lpContext)->DrawMesh(
                reinterpret_cast<ENGINE_G12_MESH *>(recordIndex));
        return 1;
    }

    int drawCount = -1;
    if (recordIndex >= 0 && recordIndex < m_records[0].m_headerMax)
    {
        G04_CACHE_RECORD * record = &m_records[recordIndex];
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
                ViewAddress<ENGINE_LIGHT_CACHE>(g_77DD20)->RealizeNode(
                    ViewAs<G10_LAYER_NODE>(inst), 0, modelHandle);
        }
        G04_ANIM_SET * set = record->m_frames[record->m_animIndex];
        drawCount = set->m_count;
    }

    int flag = (flags & 0x200) != 0 ? 1 : 0;
    if (drawCount > 0)
    {
        for (int i = 0; i < drawCount; ++i)
            ViewAs<ENGINE>(lpContext)->RenderGeometry(recordIndex, i, flag);
    }
    return 1;
}

int G04_CACHE::DrawInstanceSimple(G04_TEXTURE_INSTANCE * instance)
{
    if (instance == 0)
        return 0;
    int recordIndex = instance->m_recordIndex;
    if (recordIndex == -1)
        return 0;

    dword flags = instance->m_flags | 0x2000;
    instance->m_flags = flags;
    if ((flags & 2) == 0)
    {
        if ((flags & 0x40) != 0)
            ViewAs<ENGINE_G12_RENDERER>(lpContext)->DrawMesh(
                reinterpret_cast<ENGINE_G12_MESH *>(recordIndex));
        return 1;
    }

    int drawCount = -1;
    if (recordIndex >= 0 && recordIndex < m_records[0].m_headerMax)
    {
        G04_CACHE_RECORD * record = &m_records[recordIndex];
        if (record->m_count > 0)
            record->m_animIndex = 0;
        G04_ANIM_SET * set = record->m_frames[record->m_animIndex];
        drawCount = set->m_count;
    }

    if (drawCount > 0)
    {
        for (int i = 0; i < drawCount; ++i)
            ViewAs<ENGINE>(lpContext)->RenderGeometry(recordIndex, i, 1);
    }
    return 1;
}

float G04_CACHE::GetInstanceDistance(int modelHandle, int coreItemId)
{
    int idx = ViewAs<ENGINE_SERVER>(&g_server)->GetCoreIndex(modelHandle);
    if (idx < 0)
        return 0.0f;
    G04_TEXTURE_INSTANCE * inst =
        ViewAs<G04_TEXTURE_INSTANCE>(g_server.m_layerPtrs[idx]->GetEntity(coreItemId));
    float radius = inst->m_radius;
    if (radius < 15.0f)
        radius = 15.0f;
    float dz = inst->m_field120 + inst->m_posZ;
    return radius + (float)sqrt((double)(dz * 499.99997f));
}

int G04_CACHE::AnimateInstance(int modelHandle, int index)
{
    int idx = ViewAs<ENGINE_SERVER>(&g_server)->GetCoreIndex(modelHandle);
    if (idx < 0)
        return 0;
    if (index == -1)
        return 0;

    int drawCount = -1;
    if (index >= 0 && index < m_records[0].m_headerMax)
    {
        G04_CACHE_RECORD * record = &m_records[index];
        G04_ANIM_SET * set = record->m_frames[record->m_animIndex];
        drawCount = set->m_count;
    }

    if (drawCount > 0)
    {
        for (int i = 0; i < drawCount; ++i)
            ViewAs<ENGINE>(lpContext)->RenderGeometry(index, i, 0);
    }
    return 1;
}
