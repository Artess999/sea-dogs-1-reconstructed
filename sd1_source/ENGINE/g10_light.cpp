#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "g_view.h"
#include "g10_render3d.h"

// ---------------------------------------------------------------------------
// ENGINE_LIGHT_ITEM (0x74 bytes) methods 0x4168A0 .. 0x417800.
// ---------------------------------------------------------------------------

// 0x4168A0: initialise a fresh light item.
ENGINE_LIGHT_ITEM::ENGINE_LIGHT_ITEM()
{
    count = 0;
    groups = 0;
    flags = 0;
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
    unk_18 = 0.0f;
    unk_1C = 1.0f;
    unk_20 = 0.0f;
    r = 1.0f;
    g = 1.0f;
    b = 1.0f;
    scale = 0.0f;
    exponent = 1.0f;
    unk_38 = 0.9999000f;
    unk_3C = 1.0f;
    unk_40 = 1.0f;
    unk_44 = -1.0f;
    unk_48 = 0.9999000f;
    unk_4C = 1.0f;
    unk_50 = 0.0f;
    unk_54 = 0.0f;
    unk_58 = 0.0f;
    unk_5C = 1.0f;
    unk_60 = 1.0f;
    unk_64 = 1.0f;
    unk_68 = 0.0f;
    unk_6C = 1.0f;
    unk_70 = 0.0f;
}

ENGINE_LIGHT_ITEM::~ENGINE_LIGHT_ITEM()
{
}

// 0x416990: per-vertex diffuse light pass with optional shadow ray test.
void ENGINE_LIGHT_ITEM::ApplyDiffuse(int mode, int layerSlot, G10_LAYER_NODE *node)
{
    float dx = x - node->matrix[3][0];
    float dy = y - node->matrix[3][1];
    float dz = z - node->matrix[3][2];
    float lx = dx * node->matrix[0][0] + dy * node->matrix[0][1] + dz * node->matrix[0][2];
    float ly = dx * node->matrix[1][0] + dy * node->matrix[1][1] + dz * node->matrix[1][2];
    float lz = dx * node->matrix[2][0] + dy * node->matrix[2][1] + dz * node->matrix[2][2];

    float range;
    if (exponent > 0.0f)
        range = (float)pow((double)scale * 32.0, 1.0 / (double)exponent);
    else
        range = 999.9000244140625f;

    float dist = (float)sqrt((double)(lz * lz + ly * ly + lx * lx));
    if (range + node->radius < dist)
        return;

    float baseRed = r * 255.0f;
    float baseGreen = g * 255.0f;
    float baseBlue = b * 255.0f;

    int meshId = node->u.f.meshRef.meshId;
    int submeshTotal = G10_GeomCache()->GetFrameCount(meshId);
    if (submeshTotal <= 0)
        return;

    int groupIndex = -1;
    for (int si = 0; si < submeshTotal; ++si)
    {
        void *keyBase;
        void *keyBase2;
        G04_TRACK *sub = G10_GeomCache()->GetTrack(&keyBase, &keyBase2, meshId, si);
        G10_GEOM_VERTEX *verts = ViewAs<G10_GEOM_VERTEX>(keyBase);
        if (sub->m_flags & 0x10)
            continue;

        float sdx = lx - sub->m_centerX;
        float sdy = ly - sub->m_centerY;
        float sdz = lz - sub->m_centerZ;
        float sd = (float)sqrt((double)(sdz * sdz + sdy * sdy + sdx * sdx));
        if (range + sub->m_radius < sd)
            continue;

        int vertexCount = sub->m_frameBase;
        if (vertexCount <= 0)
            continue;

        for (int vi = 0; vi < vertexCount; ++vi)
        {
            G10_GEOM_VERTEX *vertex = &verts[vi];
            if (vertex->color2 & 0x1000000)
                continue;

            float vx = lx - vertex->x;
            float vy = ly - vertex->y;
            float vz = lz - vertex->z;

            if ((flags & 1) && (mode & 1))
            {
                float nx = vertex->nx;
                float ny = vertex->ny;
                float nz = vertex->nz;
                float ox = vertex->x + nx * 0.001f;
                float oy = vertex->y + ny * 0.001f;
                float oz = vertex->z + nz * 0.001f;
                float world[4];
                world[0] =
                    ox * node->matrix[0][0] + oy * node->matrix[1][0] + oz * node->matrix[2][0] + node->matrix[3][0];
                world[1] =
                    ox * node->matrix[0][1] + oy * node->matrix[1][1] + oz * node->matrix[2][1] + node->matrix[3][1];
                world[2] =
                    ox * node->matrix[0][2] + oy * node->matrix[1][2] + oz * node->matrix[2][2] + node->matrix[3][2];
                world[3] = 0.0f;

                dword refs[3];
                refs[0] = (dword)node->u.f.id;
                refs[1] = 0xFFFFFFFF;
                refs[2] = 0;
                dword scratch[16];
                float outNormal[3];
                float trace = (float)G10_Geometry()->TraceModel(layerSlot, &x, world, &scratch[0], &scratch[0],
                                                                &scratch[0], outNormal, (char)1, refs);
                if (trace < 0.9999899864196777f)
                    continue;
            }

            float dot = vz * vertex->nz + vy * vertex->ny + vx * vertex->nx;
            if (!(dot > 0.0))
                continue;

            float vdist = (float)sqrt((double)(vz * vz + vy * vy + vx * vx));
            float atten =
                (float)(pow((double)vdist, (double)(-exponent)) * (double)scale * (double)dot / (double)vdist);
            if (atten < 0.0039215689f)
                continue;

            if ((flags & 2) || (mode & 2))
            {
                if (groupIndex == -1)
                {
                    int oldCount = count;
                    groupIndex = oldCount;
                    count = oldCount + 1;
                    groups = (G10_LIGHT_GROUP *)realloc(groups, 16 * (oldCount + 1));
                    G10_LIGHT_GROUP *grpNew = &groups[oldCount];
                    grpNew->meshId = meshId;
                    grpNew->selection = G10_GeomCache()->GetAnimIndex(meshId);
                    grpNew->count = 0;
                    grpNew->records = (G10_LIGHT_RECORD *)operator new(0xC00);
                }
                G10_LIGHT_GROUP *grp = &groups[groupIndex];
                int oldRecCount = grp->count;
                int newRecCount = oldRecCount + 1;
                if ((newRecCount & ~0xFF) > (oldRecCount & ~0xFF))
                    grp->records = (G10_LIGHT_RECORD *)realloc(grp->records, 12 * ((newRecCount & ~0xFF) + 256));
                grp->count = newRecCount;
                G10_LIGHT_RECORD *rec = &grp->records[oldRecCount];
                rec->submeshIndex = (word)si;
                rec->vertexIndex = (word)vi;
                rec->color1 = vertex->color1;
                rec->color2 = vertex->color2;
            }

            float litRed = baseRed * atten;
            float litGreen = baseGreen * atten;
            float litBlue = baseBlue * atten;

            dword oldColor1 = vertex->color1;
            dword redOut = (oldColor1 & 0x00FF0000) + (TruncToDword(litRed) << 16);
            if (redOut > 0x00FF0000)
                redOut = 0x00FF0000;
            dword greenOut = (oldColor1 & 0x0000FF00) + (TruncToDword(litGreen) << 8);
            if (greenOut > 0x0000FF00)
                greenOut = 0x0000FF00;
            dword blueOut = (oldColor1 & 0x000000FF) + TruncToDword(litBlue);
            if (blueOut > 0xFF)
                blueOut = 0xFF;
            vertex->color1 = redOut | greenOut | blueOut;

            dword oldColor2 = vertex->color2;
            dword red2 = (oldColor2 & 0x00FF0000) + (TruncToDword(litRed * 0.1f) << 16);
            if (red2 > 0x00FF0000)
                red2 = 0x00FF0000;
            dword green2 = (oldColor2 & 0x0000FF00) + (TruncToDword(litGreen * 0.1f) << 8);
            if (green2 > 0x0000FF00)
                green2 = 0x0000FF00;
            dword blue2 = (oldColor2 & 0x000000FF) + TruncToDword(litBlue * 0.1f);
            if (blue2 > 0xFF)
                blue2 = 0xFF;
            vertex->color2 = red2 | green2 | blue2 | 0x2000000;
            sub->m_flags |= 0x20;
            ++g_lightPassCounterA;
        }
    }
}

// 0x417040: squared-distance specular light pass for geometry with per-submesh
// transforms.
void ENGINE_LIGHT_ITEM::ApplySpecular(int layerSlot, G10_LAYER_NODE *node)
{
    float dx = x - node->matrix[3][0];
    float dy = y - node->matrix[3][1];
    float dz = z - node->matrix[3][2];
    float lx = dx * node->matrix[0][0] + dy * node->matrix[0][1] + dz * node->matrix[0][2];
    float ly = dx * node->matrix[1][0] + dy * node->matrix[1][1] + dz * node->matrix[1][2];
    float lz = dx * node->matrix[2][0] + dy * node->matrix[2][1] + dz * node->matrix[2][2];

    float range = (float)pow((double)scale * 32.0, 1.0 / (double)exponent);
    float dist = (float)sqrt((double)(lz * lz + ly * ly + lx * lx));
    if (range + node->radius < dist)
        return;

    double expHalf = ((double)exponent + 1.0) * -0.5;
    float baseRed = r * 255.0f;
    float baseGreen = g * 255.0f;
    float baseBlue = b * 255.0f;

    int meshId = node->u.f.meshRef.meshId;
    int submeshTotal = G10_GeomCache()->GetFrameCount(meshId);
    if (submeshTotal <= 0)
        return;

    int groupIndex = -1;
    for (int si = 0; si < submeshTotal; ++si)
    {
        void *keyBase;
        void *keyBase2;
        G04_TRACK *sub = G10_GeomCache()->GetTrack(&keyBase, &keyBase2, meshId, si);
        G10_GEOM_VERTEX *verts = ViewAs<G10_GEOM_VERTEX>(keyBase);
        if (sub->m_flags & 0x10)
            continue;

        float sdx = lx - sub->m_matrix[12];
        float sdy = ly - sub->m_matrix[13];
        float sdz = lz - sub->m_matrix[14];
        float sd = (float)sqrt((double)(sdz * sdz + sdy * sdy + sdx * sdx));
        if (range + sub->m_radius < sd)
            continue;

        float localX = sdx * sub->m_matrix[0] + sdy * sub->m_matrix[1] + sdz * sub->m_matrix[2];
        float localY = sdx * sub->m_matrix[4] + sdy * sub->m_matrix[5] + sdz * sub->m_matrix[6];
        float localZ = sdx * sub->m_matrix[8] + sdy * sub->m_matrix[9] + sdz * sub->m_matrix[10];

        int vertexCount = sub->m_frameBase;
        if (vertexCount <= 0)
            continue;

        for (int vi = 0; vi < vertexCount; ++vi)
        {
            G10_GEOM_VERTEX *vertex = &verts[vi];
            if (vertex->color2 & 0x1000000)
                continue;

            float vx = vertex->x - localX;
            float vy = vertex->y - localY;
            float vz = vertex->z - localZ;
            float dot = vz * vertex->nz + vy * vertex->ny + vx * vertex->nx;
            if (!(dot > 0.0))
                continue;

            float squaredDistance = vz * vz + vy * vy + vx * vx;
            float power = (float)pow((double)squaredDistance, expHalf);
            float atten = power * scale * dot;
            if (atten < 0.0039215689f)
                continue;

            if (groupIndex == -1)
            {
                int oldCount = count;
                groupIndex = oldCount;
                count = oldCount + 1;
                groups = (G10_LIGHT_GROUP *)realloc(groups, 16 * (oldCount + 1));
                G10_LIGHT_GROUP *grpNew = &groups[oldCount];
                grpNew->meshId = meshId;
                grpNew->count = 0;
                grpNew->records = (G10_LIGHT_RECORD *)operator new(0xC00);
            }
            G10_LIGHT_GROUP *grp = &groups[groupIndex];
            int oldRecCount = grp->count;
            int newRecCount = oldRecCount + 1;
            if ((newRecCount & ~0xFF) > (oldRecCount & ~0xFF))
                grp->records = (G10_LIGHT_RECORD *)realloc(grp->records, 12 * ((newRecCount & ~0xFF) + 256));
            grp->count = newRecCount;
            G10_LIGHT_RECORD *rec = &grp->records[oldRecCount];
            rec->submeshIndex = (word)si;
            rec->vertexIndex = (word)vi;
            rec->color1 = vertex->color1;
            rec->color2 = vertex->color2;

            dword oldColor1 = vertex->color1;
            dword redOut = (oldColor1 & 0x00FF0000) + (TruncToDword(baseRed * atten) << 16);
            if (redOut > 0x00FF0000)
                redOut = 0x00FF0000;
            dword greenOut = (oldColor1 & 0x0000FF00) + (TruncToDword(baseGreen * atten) << 8);
            if (greenOut > 0x0000FF00)
                greenOut = 0x0000FF00;
            dword blueOut = (oldColor1 & 0x000000FF) + TruncToDword(baseBlue * atten);
            if (blueOut > 0xFF)
                blueOut = 0xFF;
            vertex->color1 = redOut | greenOut | blueOut;

            float atten2 = atten * 0.1f;
            dword oldColor2 = vertex->color2;
            dword red2 = (oldColor2 & 0x00FF0000) + (TruncToDword(baseRed * atten2) << 16);
            if (red2 > 0x00FF0000)
                red2 = 0x00FF0000;
            dword green2 = (oldColor2 & 0x0000FF00) + (TruncToDword(baseGreen * atten2) << 8);
            if (green2 > 0x0000FF00)
                green2 = 0x0000FF00;
            dword blue2 = (oldColor2 & 0x000000FF) + TruncToDword(baseBlue * atten2);
            if (blue2 > 0xFF)
                blue2 = 0xFF;
            vertex->color2 = red2 | green2 | blue2 | 0x2000000;
            sub->m_flags |= 0x20;
            ++g_lightPassCounterB;
        }
    }
}

// 0x417800: light pass over a pre-rendered mesh vertex buffer.
void ENGINE_LIGHT_ITEM::ApplyMesh(int, int layerSlot, G10_LAYER_NODE *node)
{
    float dx = x - node->matrix[3][0];
    float dy = y - node->matrix[3][1];
    float dz = z - node->matrix[3][2];
    float lx = dx * node->matrix[0][0] + dy * node->matrix[0][1] + dz * node->matrix[0][2];
    float ly = dx * node->matrix[1][0] + dy * node->matrix[1][1] + dz * node->matrix[1][2];
    float lz = dx * node->matrix[2][0] + dy * node->matrix[2][1] + dz * node->matrix[2][2];

    float range;
    if (!(exponent > 0.0f))
        range = 999.9000244140625f;
    else
        range = (float)pow((double)scale * 32.0, 1.0 / (double)exponent);

    float dist = (float)sqrt((double)(lz * lz + ly * ly + lx * lx));
    if (dist > range + node->radius)
        return;

    float baseRed = r * 255.0f;
    float baseGreen = g * 255.0f;
    float baseBlue = b * 255.0f;

    G10_MESH *mesh = node->u.f.meshRef.mesh;
    if (mesh->flags & 0x10)
        return;
    int count = mesh->count;
    if (count <= 0)
        return;
    int redScaled, greenScaled, blueScaled;
    G10_MESH_VERTEX *verts = mesh->vertices;
    for (int i = 0; i < count; ++i)
    {
        G10_MESH_VERTEX *vertex = &verts[i];
        if (vertex->color2 & 0x1000000)
            continue;

        float vx = lx - vertex->x;
        float vy = ly - vertex->y;
        float vz = lz - vertex->z;
        float dot = vz * vertex->nz + vx * vertex->nx + vy * vertex->ny;
        if (!(dot > 0.0))
            continue;

        float vdist = (float)sqrt((double)(vz * vz + vy * vy + vx * vx));
        float atten = (float)(pow((double)vdist, (double)(-exponent)) * (double)scale * (double)dot / (double)vdist);
        if (atten < 0.0039215689f)
            continue;

        float litRed = baseRed * atten;
        float litGreen = baseGreen * atten;
        float litBlue = baseBlue * atten;

        dword oldColor1 = vertex->color1;
        dword redOut = (oldColor1 & 0x00FF0000) + (TruncToDword(litRed) << 16);
        if (redOut > 0x00FF0000)
            redOut = 0x00FF0000;
        dword greenOut = (oldColor1 & 0x0000FF00) + (TruncToDword(litGreen) << 8);
        if (greenOut > 0x0000FF00)
            greenOut = 0x0000FF00;
        dword blueOut = (oldColor1 & 0x000000FF) + TruncToDword(litBlue);
        if (blueOut > 0xFF)
            blueOut = 0xFF;
        vertex->color1 = redOut | greenOut | blueOut;

        redScaled = FloatToInt(litRed * 0.1f);
        greenScaled = FloatToInt(litGreen * 0.1f);
        blueScaled = FloatToInt(litBlue * 0.1f);
        dword oldColor2 = vertex->color2;
        dword red2 = (oldColor2 & 0x00FF0000) + ((dword)redScaled << 16);
        if (red2 > 0x00FF0000)
            red2 = 0x00FF0000;
        dword green2 = (oldColor2 & 0x0000FF00) + ((dword)greenScaled << 8);
        if (green2 > 0x0000FF00)
            green2 = 0x0000FF00;
        dword blue2 = (oldColor2 & 0x000000FF) + (dword)blueScaled;
        if (blue2 > 0xFF)
            blue2 = 0xFF;
        vertex->color2 = red2 | green2 | blue2;
        ++g_lightPassCounterA;
    }
}

// 0x417540: remove one mesh's cached vertex bindings from the light and
// restore the snapshot colours.
void ENGINE_LIGHT_ITEM::RemoveMesh(int meshId)
{
    if (count == 0)
        return;

    int found = 0;
    for (; found < count; ++found)
    {
        if (groups[found].meshId == meshId)
            break;
    }
    if (found == count)
        return;

    G10_LIGHT_GROUP *grp = &groups[found];
    int saved = G10_GeomCache()->GetAnimIndex(grp->meshId);
    G10_GeomCache()->SetAnimIndex(grp->meshId, grp->selection);

    int recCount = grp->count;
    for (int j = 0; j < recCount; ++j)
    {
        G10_LIGHT_RECORD *rec = &grp->records[j];
        void *keyBase;
        void *keyBase2;
        G10_GeomCache()->GetTrack(&keyBase, &keyBase2, grp->meshId, rec->submeshIndex);
        G10_GEOM_VERTEX *verts = ViewAs<G10_GEOM_VERTEX>(keyBase);
        verts[rec->vertexIndex].color1 = rec->color1;
        verts[rec->vertexIndex].color2 = rec->color2;
    }
    operator delete(grp->records);
    G10_GeomCache()->SetAnimIndex(grp->meshId, saved);

    int newCount = count - 1;
    count = newCount;
    if (newCount == 0)
    {
        operator delete(groups);
        groups = 0;
        count = 0;
        return;
    }
    groups[found] = groups[newCount];
    groups = (G10_LIGHT_GROUP *)realloc(groups, 16 * newCount);
}

// 0x4176D0: release all per-mesh bindings of the light and restore colours.
void ENGINE_LIGHT_ITEM::FreeData()
{
    if (count == 0)
        return;

    for (int gi = 0; gi < count; ++gi)
    {
        G10_LIGHT_GROUP *grp = &groups[gi];
        int meshId = grp->meshId;
        int saved = G10_GeomCache()->GetAnimIndex(grp->meshId);
        G10_GeomCache()->SetAnimIndex(meshId, grp->selection);

        int recCount = grp->count;
        for (int j = 0; j < recCount; ++j)
        {
            G10_LIGHT_RECORD *rec = &grp->records[j];
            void *keyBase;
            void *keyBase2;
            G10_GeomCache()->GetTrack(&keyBase, &keyBase2, meshId, rec->submeshIndex);
            G10_GEOM_VERTEX *verts = ViewAs<G10_GEOM_VERTEX>(keyBase);
            verts[rec->vertexIndex].color1 = rec->color1;
            verts[rec->vertexIndex].color2 = rec->color2;
        }
        operator delete(grp->records);
        G10_GeomCache()->SetAnimIndex(meshId, saved);
    }
    operator delete(groups);
    groups = 0;
    count = 0;
}
