#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "g_view.h"
#include "g10_render3d.h"

extern const float g_f_zero;
extern const double g_d_zero;
extern const double g_d_one;
extern const float g_f_depthMask;
extern const float g_cameraAngleSpeed;

float g_lightColor2Scale = 0.1f;
float g_lightMinAttenuation = 0.0039215689f;

// ---------------------------------------------------------------------------
// ENGINE_LIGHT_ITEM (0x74 bytes) methods 0x4168A0 .. 0x417800.
// ---------------------------------------------------------------------------

// 0x4168A0: initialise a fresh light item.
ENGINE_LIGHT_ITEM::ENGINE_LIGHT_ITEM()
{
    CVECTOR v;

    unk_40 = 1.0f;
    flags = 0;

    // Snapshot of the light position (oldPos at +0x50, pos at +0x0C).
    v = CVECTOR(0.0f, 0.0f, 0.0f);
    memcpy(&unk_50, &v, 12);
    memcpy(&x, &v, 12);

    // Snapshot of the light colour (colour2 at +0x5C, colour at +0x24).
    v = CVECTOR(1.0f, 1.0f, 1.0f);
    memcpy(&unk_5C, &v, 12);
    memcpy(&r, &v, 12);

    scale = 0.0f;
    exponent = 1.0f;
    unk_44 = -1.0f;

    // Snapshot of the light direction (oldDir at +0x68, dir at +0x18).
    v = CVECTOR(0.0f, 1.0f, 0.0f);
    memcpy(&unk_68, &v, 12);
    memcpy(&unk_18, &v, 12);

    count = 0;
    groups = 0;
    unk_48 = 0.9999000f;
    unk_38 = 0.9999000f;
    unk_4C = 1.0f;
    unk_3C = 1.0f;
}

ENGINE_LIGHT_ITEM::~ENGINE_LIGHT_ITEM()
{
}

// 0x416990: per-vertex diffuse light pass with optional shadow ray test.
void ENGINE_LIGHT_ITEM::ApplyDiffuse(int mode, int layerSlot, G10_LAYER_NODE *node)
{
    float dx, dy, dz;
    CVECTOR lightLocal;
    float range, dist;
    int meshId, submeshTotal, groupIndex;
    float sdx, sdy, sdz, sd;
    int si, vi;
    void *keyBase, *keyBase2;
    G04_TRACK *sub;
    CVECTOR toLight;
    dword refs[2];
    dword scratch;
    float outNormal[3];
    float dot, vdist, atten;
    int oldCount;
    G10_LIGHT_RECORD *rec;
    dword oldColor1, oldColor2, red, green, blue;

    dx = x - node->matrix.m4[3][0];
    dy = y - node->matrix.m4[3][1];
    dz = z - node->matrix.m4[3][2];
    lightLocal.x = dx * node->matrix.m4[0][0];
    lightLocal.x += dy * node->matrix.m4[0][1];
    lightLocal.x += dz * node->matrix.m4[0][2];
    lightLocal.y = dy * node->matrix.m4[1][1];
    lightLocal.y += dz * node->matrix.m4[1][2];
    lightLocal.y += dx * node->matrix.m4[1][0];
    lightLocal.z = dx * node->matrix.m4[2][0];
    lightLocal.z += dy * node->matrix.m4[2][1];
    lightLocal.z += dz * node->matrix.m4[2][2];

    if (!(exponent > g_f_zero))
        range = 999.9000244140625f;
    else
        range = (float)pow((double)scale * 32.0, g_d_one / (double)exponent);

    dist =
        (float)sqrt((double)(lightLocal.z * lightLocal.z + lightLocal.y * lightLocal.y + lightLocal.x * lightLocal.x));
    if (dist > range + node->radius)
        return;

    CVECTOR baseColor(r * 255.0f, g * 255.0f, b * 255.0f);

    groupIndex = -1;
    meshId = node->u.f.meshRef.meshId;
    submeshTotal = G10_GeomCache()->GetFrameCount(meshId);

    for (si = 0; si < submeshTotal; ++si)
    {
        sub = G10_GeomCache()->GetTrack(&keyBase, &keyBase2, meshId, si);
        if (sub->m_flags & 0x10)
            continue;

        sdx = lightLocal.x - sub->m_centerX;
        sdy = lightLocal.y - sub->m_centerY;
        sdz = lightLocal.z - sub->m_centerZ;
        sd = (float)sqrt((double)(sdz * sdz + sdy * sdy + sdx * sdx));
        if (sd > range + sub->m_radius)
            continue;

        for (vi = 0; vi < sub->m_frameBase; ++vi)
        {
            if (ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].color2 & 0x1000000)
                continue;

            toLight.x = lightLocal.x - ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].x;
            toLight.y = lightLocal.y - ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].y;
            toLight.z = lightLocal.z - ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].z;

            if ((flags & 1) && (mode & 1))
            {
                refs[0] = (dword)node->u.f.id;
                refs[1] = 0xFFFFFFFF;
                CVECTOR normal =
                    CVECTOR(ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].nx, ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].ny,
                            ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].nz);
                CVECTOR offset;
                offset.x = normal.x * g_cameraAngleSpeed;
                offset.y = normal.y * g_cameraAngleSpeed;
                offset.z = normal.z * g_cameraAngleSpeed;
                CVECTOR origin = CVECTOR(ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].x, ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].y,
                                         ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].z)
                                 + offset;
                CVECTOR world;
                world.x = origin.y * node->matrix.m4[1][0] + origin.z * node->matrix.m4[2][0]
                          + origin.x * node->matrix.m4[0][0] + node->matrix.m4[3][0];
                world.y = origin.z * node->matrix.m4[2][1] + origin.x * node->matrix.m4[0][1]
                          + origin.y * node->matrix.m4[1][1] + node->matrix.m4[3][1];
                world.z = origin.z * node->matrix.m4[2][2] + origin.x * node->matrix.m4[0][2]
                          + origin.y * node->matrix.m4[1][2] + node->matrix.m4[3][2];

                if ((float)G10_Geometry()->TraceModel(layerSlot, &x, &world.x, &scratch, &scratch, &scratch, outNormal,
                                                      1, refs)
                    < g_f_depthMask)
                    continue;
            }

            dot = toLight.z * ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].nz
                  + toLight.y * ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].ny
                  + toLight.x * ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].nx;
            if (!(dot > g_d_zero))
                continue;

            vdist = (float)sqrt((double)(toLight.z * toLight.z + toLight.y * toLight.y + toLight.x * toLight.x));
            atten = (float)pow((double)vdist, (double)(-exponent));
            atten = atten * scale;
            atten = atten * dot;
            atten = atten / vdist;
            if (atten < 0.0039215689f)
                continue;

            if ((flags & 2) || (mode & 2))
            {
                if (groupIndex == -1)
                {
                    oldCount = count;
                    groupIndex = oldCount;
                    count = oldCount + 1;
                    groups = (G10_LIGHT_GROUP *)realloc(groups, 16 * (oldCount + 1));
                    groups[oldCount].meshId = meshId;
                    groups[oldCount].selection = G10_GeomCache()->GetAnimIndex(meshId);
                    groups[oldCount].count = 0;
                    groups[oldCount].records = (G10_LIGHT_RECORD *)operator new(0xC00);
                }
                if (((groups[groupIndex].count + 1) & ~0xFF) > (groups[groupIndex].count & ~0xFF))
                    groups[groupIndex].records = (G10_LIGHT_RECORD *)realloc(
                        groups[groupIndex].records, 12 * (((groups[groupIndex].count + 1) & ~0xFF) + 256));
                rec = &groups[groupIndex].records[groups[groupIndex].count];
                groups[groupIndex].count = groups[groupIndex].count + 1;
                rec->submeshIndex = (word)si;
                rec->vertexIndex = (word)vi;
                rec->color1 = ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].color1;
                rec->color2 = ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].color2;
            }

            oldColor1 = ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].color1;

            CVECTOR lit = baseColor * atten;
            red = (oldColor1 & 0x00FF0000) + (TruncToDword(lit.x) << 16);
            if (red > 0x00FF0000)
                red = 0x00FF0000;
            green = (oldColor1 & 0x0000FF00) + (TruncToDword(lit.y) << 8);
            if (green > 0x0000FF00)
                green = 0x0000FF00;
            blue = (oldColor1 & 0x000000FF) + TruncToDword(lit.z);
            if (blue > 0xFF)
                blue = 0xFF;
            ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].color1 = red | green | blue;

            oldColor2 = ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].color2;
            red = (oldColor2 & 0x00FF0000) + (TruncToDword(lit.x * g_lightColor2Scale) << 16);
            if (red > 0x00FF0000)
                red = 0x00FF0000;
            green = (oldColor2 & 0x0000FF00) + (TruncToDword(lit.y * g_lightColor2Scale) << 8);
            if (green > 0x0000FF00)
                green = 0x0000FF00;
            blue = (oldColor2 & 0x000000FF) + TruncToDword(lit.z * g_lightColor2Scale);
            if (blue > 0xFF)
                blue = 0xFF;
            ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].color2 = red | green | blue;
            ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].color2 |= 0x2000000;
            sub->m_flags |= 0x20;
            ++g_lightPassCounterA;
        }
    }
}

// 0x417040: squared-distance specular light pass for geometry with per-submesh
// transforms.
void ENGINE_LIGHT_ITEM::ApplySpecular(int layerSlot, G10_LAYER_NODE *node)
{
    float dx, dy, dz;
    CVECTOR lightLocal;
    float range, dist, sd;
    double expHalf;
    CVECTOR baseColor;
    int meshId, submeshTotal;
    int groupIndex;
    CVECTOR localPos;
    int si, vi;
    void *keyBase, *keyBase2;
    G04_TRACK *sub;
    float vx, vy, vz, dot;
    float squaredDistance, power, atten;
    G10_LIGHT_RECORD *rec;
    int converted;

    dx = x - node->matrix.m4[3][0];
    dy = y - node->matrix.m4[3][1];
    dz = z - node->matrix.m4[3][2];
    lightLocal.x = dz * node->matrix.m4[0][2] + dy * node->matrix.m4[0][1] + dx * node->matrix.m4[0][0];
    lightLocal.y = dz * node->matrix.m4[1][2] + dy * node->matrix.m4[1][1] + dx * node->matrix.m4[1][0];
    lightLocal.z = dz * node->matrix.m4[2][2] + dy * node->matrix.m4[2][1] + dx * node->matrix.m4[2][0];

    range = (float)pow((double)scale * 32.0, g_d_one / (double)exponent);
    dist =
        (float)sqrt((double)(lightLocal.z * lightLocal.z + lightLocal.y * lightLocal.y + lightLocal.x * lightLocal.x));
    if (dist > range + node->radius)
        return;

    expHalf = ((double)exponent + g_d_one) * -0.5;
    baseColor = CVECTOR(r * 255.0f, g * 255.0f, b * 255.0f);
    groupIndex = -1;
    meshId = node->u.f.meshRef.meshId;
    submeshTotal = G10_GeomCache()->GetFrameCount(meshId);

    for (si = 0; si < submeshTotal; ++si)
    {
        sub = G10_GeomCache()->GetTrack(&keyBase, &keyBase2, meshId, si);
        if (sub->m_flags & 0x10)
            continue;

        CVECTOR subDelta = lightLocal - CVECTOR(sub->m_matrix.m[12], sub->m_matrix.m[13], sub->m_matrix.m[14]);
        sd = (float)sqrt((double)(subDelta.z * subDelta.z + subDelta.y * subDelta.y + subDelta.x * subDelta.x));
        if (sd > range + sub->m_radius)
            continue;

        CVECTOR localDelta = lightLocal - CVECTOR(sub->m_matrix.m[12], sub->m_matrix.m[13], sub->m_matrix.m[14]);
        localPos.x =
            localDelta.z * sub->m_matrix.m[2] + localDelta.y * sub->m_matrix.m[1] + localDelta.x * sub->m_matrix.m[0];
        localPos.y =
            localDelta.z * sub->m_matrix.m[6] + localDelta.y * sub->m_matrix.m[5] + localDelta.x * sub->m_matrix.m[4];
        localPos.z =
            localDelta.z * sub->m_matrix.m[10] + localDelta.y * sub->m_matrix.m[9] + localDelta.x * sub->m_matrix.m[8];

        for (vi = 0; vi < sub->m_frameBase; ++vi)
        {
            if (ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].color2 & 0x1000000)
                continue;

            vx = ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].x - localPos.x;
            vy = ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].y - localPos.y;
            vz = ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].z - localPos.z;
            dot = vz * ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].nz + vy * ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].ny
                  + vx * ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].nx;
            if (!(dot > g_d_zero))
                continue;

            squaredDistance = vz * vz + vy * vy + vx * vx;
            __asm
                {
                fld qword ptr [expHalf]
                fld dword ptr [squaredDistance]
                fyl2x
                fld st(0)
                frndint
                fsubr st(1), st
                fxch st(1)
                fchs
                f2xm1
                fld1
                faddp st(1), st
                fscale
                fstp st(1)
                fstp dword ptr [power]
                }
            atten = power * scale * dot;
            if (atten < g_lightMinAttenuation)
                continue;

            if (groupIndex == -1)
            {
                groupIndex = count++;
                groups = (G10_LIGHT_GROUP *)realloc(groups, 16 * count);
                groups[groupIndex].meshId = meshId;
                groups[groupIndex].count = 0;
                groups[groupIndex].records = (G10_LIGHT_RECORD *)operator new(0xC00);
            }
            if (((groups[groupIndex].count + 1) & ~0xFF) > (groups[groupIndex].count & ~0xFF))
                groups[groupIndex].records = (G10_LIGHT_RECORD *)realloc(
                    groups[groupIndex].records, 12 * (((groups[groupIndex].count + 1) & ~0xFF) + 256));
            rec = &groups[groupIndex].records[groups[groupIndex].count++];
            rec->submeshIndex = (word)si;
            rec->vertexIndex = (word)vi;
            rec->color1 = ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].color1;
            rec->color2 = ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].color2;

            // Reference colour accumulation: one x87 block with six direct
            // 32-bit fistp conversions (user-approved inline asm exception).
            __asm
                {
                mov esi, vi
                imul esi, esi, 28h
                add esi, keyBase
                mov ebx, dword ptr [esi + 14h]
                and ebx, 0FF0000h
                fld atten
                fld dword ptr [baseColor]
                fmul st, st(1)
                fistp dword ptr converted
                mov edx, dword ptr converted
                shl edx, 10h
                add ebx, edx
                cmp ebx, 0FF0000h
                jb spec_red1_ok
                mov ebx, 0FF0000h
            spec_red1_ok:
                mov eax, dword ptr [esi + 14h]
                and eax, 0FF00h
                fld dword ptr [baseColor + 4]
                fmul st, st(1)
                fistp dword ptr converted
                mov edx, dword ptr converted
                shl edx, 8
                add eax, edx
                cmp eax, 0FF00h
                jb spec_green1_ok
                mov eax, 0FF00h
            spec_green1_ok:
                or ebx, eax
                mov eax, dword ptr [esi + 14h]
                and eax, 0FFh
                fld dword ptr [baseColor + 8]
                fmul st, st(1)
                fistp dword ptr converted
                mov edx, dword ptr converted
                add eax, edx
                cmp eax, 0FFh
                jb spec_blue1_ok
                mov eax, 0FFh
            spec_blue1_ok:
                or ebx, eax
                mov dword ptr [esi + 14h], ebx
                fmul dword ptr [g_lightColor2Scale]
                mov ebx, dword ptr [esi + 18h]
                and ebx, 0FF0000h
                fld dword ptr [baseColor]
                fmul st, st(1)
                fistp dword ptr converted
                mov edx, dword ptr converted
                shl edx, 10h
                add ebx, edx
                cmp ebx, 0FF0000h
                jb spec_red2_ok
                mov ebx, 0FF0000h
            spec_red2_ok:
                mov eax, dword ptr [esi + 18h]
                and eax, 0FF00h
                fld dword ptr [baseColor + 4]
                fmul st, st(1)
                fistp dword ptr converted
                mov edx, dword ptr converted
                shl edx, 8
                add eax, edx
                cmp eax, 0FF00h
                jl spec_green2_ok
                mov eax, 0FF00h
            spec_green2_ok:
                or ebx, eax
                mov eax, dword ptr [esi + 18h]
                and eax, 0FFh
                fmul dword ptr [baseColor + 8]
                fistp dword ptr converted
                mov edx, dword ptr converted
                add eax, edx
                cmp eax, 0FFh
                jl spec_blue2_ok
                mov eax, 0FFh
            spec_blue2_ok:
                or ebx, eax
                mov dword ptr [esi + 18h], ebx
                }
            ViewAs<G10_GEOM_VERTEX>(keyBase)[vi].color2 |= 0x2000000;
            sub->m_flags |= 0x20;
            ++g_lightPassCounterB;
        }
    }
}

// 0x417800: light pass over a pre-rendered mesh vertex buffer.  The reference
// walks a vertex pointer while x is read through the indexed base pointer.
void ENGINE_LIGHT_ITEM::ApplyMesh(int, int layerSlot, G10_LAYER_NODE *node)
{
    float dx, dy, dz;
    CVECTOR lightLocal;
    float range, dist;
    CVECTOR baseColor;
    G10_MESH *mesh;
    int count;
    G10_MESH_VERTEX *verts;
    G10_MESH_VERTEX *vertex;
    float vx, vy, vz;
    float dot, vdist, atten;
    dword color2;
    dword oldColor1;
    CVECTOR litColor;
    dx = x - node->matrix.m4[3][0];
    dy = y - node->matrix.m4[3][1];
    dz = z - node->matrix.m4[3][2];
    lightLocal.x = dy * node->matrix.m4[0][1];
    lightLocal.x += dz * node->matrix.m4[0][2];
    lightLocal.x += dx * node->matrix.m4[0][0];
    lightLocal.y = dy * node->matrix.m4[1][1];
    lightLocal.y += dz * node->matrix.m4[1][2];
    lightLocal.y += dx * node->matrix.m4[1][0];
    lightLocal.z = dy * node->matrix.m4[2][1];
    lightLocal.z += dz * node->matrix.m4[2][2];
    lightLocal.z += dx * node->matrix.m4[2][0];

    if (!(exponent > g_f_zero))
        range = 999.9000244140625f;
    else
        range = (float)pow((double)scale * 32.0, g_d_one / (double)exponent);

    dist =
        (float)sqrt((double)(lightLocal.z * lightLocal.z + lightLocal.y * lightLocal.y + lightLocal.x * lightLocal.x));
    if (dist > range + node->radius)
        return;

    baseColor = CVECTOR(r * 255.0f, g * 255.0f, b * 255.0f);

    mesh = node->u.f.meshRef.mesh;
    if (mesh->flags & 0x10)
        return;
    count = mesh->count;
    if (count <= 0)
        return;

    verts = mesh->vertices;
    vertex = mesh->vertices;
    for (int i = 0; i < count; ++i, ++vertex)
    {
        color2 = vertex->color2;
        if (color2 & 0x1000000)
            continue;
        vx = lightLocal.x - verts[i].x;
        vy = lightLocal.y - vertex->y;
        vz = lightLocal.z - vertex->z;
        dot = vz * vertex->nz;
        dot += vx * vertex->nx;
        dot += vy * vertex->ny;
        if (!(dot > g_d_zero))
            continue;
        vdist = (float)sqrt((double)(vz * vz + vy * vy + vx * vx));
        atten = (float)pow((double)vdist, (double)(-exponent));
        atten = atten * scale;
        atten = atten * dot;
        atten = atten / vdist;
        if (atten < 0.0039215689f)
            continue;

        litColor = CVECTOR(baseColor.x * atten, baseColor.y * atten, baseColor.z * atten);

        oldColor1 = vertex->color1;
        dword redOut = (oldColor1 & 0x00FF0000) + (TruncToDword(litColor.x) << 16);
        if (redOut > 0x00FF0000)
            redOut = 0x00FF0000;
        dword greenOut = (oldColor1 & 0x0000FF00) + (TruncToDword(litColor.y) << 8);
        if (greenOut > 0x0000FF00)
            greenOut = 0x0000FF00;
        dword blueOut = (oldColor1 & 0x000000FF) + TruncToDword(litColor.z);
        if (blueOut > 0xFF)
            blueOut = 0xFF;
        vertex->color1 = redOut | greenOut | blueOut;

        dword red2 = (color2 & 0x00FF0000) + (TruncToDword(litColor.x * g_lightColor2Scale) << 16);
        if (red2 > 0x00FF0000)
            red2 = 0x00FF0000;
        dword green2 = (color2 & 0x0000FF00) + (TruncToDword(litColor.y * g_lightColor2Scale) << 8);
        if (green2 > 0x0000FF00)
            green2 = 0x0000FF00;
        dword blue2 = (color2 & 0x000000FF) + TruncToDword(litColor.z * g_lightColor2Scale);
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
        if (meshId != groups[found].meshId)
            continue;

        int saved = G10_GeomCache()->GetAnimIndex(groups[found].meshId);
        G10_GeomCache()->SetAnimIndex(groups[found].meshId, groups[found].selection);
        for (int j = 0; j < groups[found].count; ++j)
        {
            void *keyBase;
            void *keyBase2;
            G10_GeomCache()->GetTrack(&keyBase, &keyBase2, groups[found].meshId, groups[found].records[j].submeshIndex);
            ViewAs<G10_GEOM_VERTEX>(keyBase)[groups[found].records[j].vertexIndex].color1 =
                groups[found].records[j].color1;
            ViewAs<G10_GEOM_VERTEX>(keyBase)[groups[found].records[j].vertexIndex].color2 =
                groups[found].records[j].color2;
        }
        operator delete(groups[found].records);
        G10_GeomCache()->SetAnimIndex(groups[found].meshId, saved);
        break;
    }

    if (found != count)
    {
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
}

// 0x4176D0: release all per-mesh bindings of the light and restore colours.
void ENGINE_LIGHT_ITEM::FreeData()
{
    if (count == 0)
        return;

    for (int i = 0; i < count; ++i)
    {
        int saved = G10_GeomCache()->GetAnimIndex(groups[i].meshId);
        G10_GeomCache()->SetAnimIndex(groups[i].meshId, groups[i].selection);
        for (int j = 0; j < groups[i].count; ++j)
        {
            void *keyBase;
            void *keyBase2;
            G10_GeomCache()->GetTrack(&keyBase, &keyBase2, groups[i].meshId, groups[i].records[j].submeshIndex);
            ViewAs<G10_GEOM_VERTEX>(keyBase)[groups[i].records[j].vertexIndex].color1 = groups[i].records[j].color1;
            ViewAs<G10_GEOM_VERTEX>(keyBase)[groups[i].records[j].vertexIndex].color2 = groups[i].records[j].color2;
        }
        operator delete(groups[i].records);
        G10_GeomCache()->SetAnimIndex(groups[i].meshId, saved);
    }
    operator delete(groups);
    groups = 0;
    count = 0;
}
