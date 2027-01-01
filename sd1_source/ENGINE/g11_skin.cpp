#include <windows.h>
#include <ddraw.h>
#include <d3d.h>
#include "service.h"
#include "g11_skin.h"

static int BindTextureStage(ENGINE *self, int textureIndex, int stage)
{
    return self->BindTexture(textureIndex, stage);
}

ENGINE_SCREEN_VERTEX g_geometryVertexBuffer[ENGINE_GEOMETRY_VERTEX_CAPACITY];
ENGINE_SCREEN_VERTEX g_clippedVertexBuffer[ENGINE_CLIPPED_VERTEX_CAPACITY];
dword g_geometryCullFlag;

static __forceinline dword LerpColor(dword startColor, dword endColor, double blend)
{
    int alpha =
        (int)((double)((int)(endColor >> 24) - (int)(startColor >> 24)) * blend + (double)(int)(startColor >> 24));
    int blue =
        (int)((double)((int)(endColor & 0xFF) - (int)(startColor & 0xFF)) * blend + (double)(int)(startColor & 0xFF));
    int red = (int)((double)((int)(endColor & 0xFF0000) - (int)(startColor & 0xFF0000)) * blend
                    + (double)(int)(startColor & 0xFF0000));
    int green = (int)((double)((int)(endColor & 0xFF00) - (int)(startColor & 0xFF00)) * blend
                      + (double)(int)(startColor & 0xFF00));
    dword blendedColor = 0;
    blendedColor |= (dword)alpha << 24;
    blendedColor |= (dword)blue & 0xFF;
    blendedColor |= (dword)red & 0xFF0000;
    blendedColor |= (dword)green & 0xFF00;
    return blendedColor;
}

#define COPY_CLIP_VERTEX(dst, src)                                                                                     \
    {                                                                                                                  \
        self->m_clipA[dst] = self->m_clipA[src];                                                                       \
        self->m_clipB[dst] = self->m_clipB[src];                                                                       \
        self->m_clipC[dst] = self->m_clipC[src];                                                                       \
        self->m_clipU[dst] = self->m_clipU[src];                                                                       \
        self->m_clipV[dst] = self->m_clipV[src];                                                                       \
        self->m_clipColor0[dst] = self->m_clipColor0[src];                                                             \
        self->m_clipColor1[dst] = self->m_clipColor1[src];                                                             \
    }

#define COMPUTE_INTERSECTION(X, Y, OTHER, SCALE, cur, prev, scratch)                                                   \
    {                                                                                                                  \
        if (self->X[cur] == self->X[prev])                                                                             \
            self->X[cur] = self->X[cur] + 1.0e-10;                                                                     \
        self->X[scratch] =                                                                                             \
            ((self->X[cur] - self->X[prev]) * self->Y[prev] - (self->Y[cur] - self->Y[prev]) * self->X[prev])          \
            / ((double)self->SCALE * (self->X[cur] - self->X[prev]) - (self->Y[cur] - self->Y[prev]));                 \
        self->Y[scratch] = (double)self->SCALE * self->X[scratch];                                                     \
        self->OTHER[scratch] = self->OTHER[prev]                                                                       \
                               + (self->OTHER[cur] - self->OTHER[prev]) * (self->X[scratch] - self->X[prev])           \
                                     / (self->X[cur] - self->X[prev]);                                                 \
        double ratio = (self->X[scratch] - self->X[prev]) / (self->X[cur] - self->X[prev]);                            \
        self->m_clipU[scratch] = (float)(self->m_clipU[prev] + (self->m_clipU[cur] - self->m_clipU[prev]) * ratio);    \
        self->m_clipV[scratch] = (float)(self->m_clipV[prev] + (self->m_clipV[cur] - self->m_clipV[prev]) * ratio);    \
        self->m_clipColor0[scratch] = LerpColor(self->m_clipColor0[prev], self->m_clipColor0[cur], ratio);             \
        self->m_clipColor1[scratch] = LerpColor(self->m_clipColor1[prev], self->m_clipColor1[cur], ratio);             \
    }

#define CLIP_AGAINST_PLANE(X, Y, OTHER, SCALE, OUT_TEST, INSIDE_TEST)                                                  \
    {                                                                                                                  \
        int i = 0;                                                                                                     \
        int prev;                                                                                                      \
        while (i < self->m_clipCount)                                                                                  \
        {                                                                                                              \
            if (self->Y[i] OUT_TEST(double) self->SCALE * self->X[i])                                                  \
            {                                                                                                          \
                prev = i - 1;                                                                                          \
                if (prev < 0)                                                                                          \
                    prev = self->m_clipCount - 1;                                                                      \
                if (!(self->Y[prev] OUT_TEST(double) self->SCALE * self->X[prev]))                                     \
                    break;                                                                                             \
            }                                                                                                          \
            ++i;                                                                                                       \
        }                                                                                                              \
        if (i >= self->m_clipCount)                                                                                    \
            return 1;                                                                                                  \
        COMPUTE_INTERSECTION(X, Y, OTHER, SCALE, i, prev, 7)                                                           \
        int next = i + 1;                                                                                              \
        if (next >= self->m_clipCount)                                                                                 \
            next = 0;                                                                                                  \
        int cur;                                                                                                       \
        if (self->Y[next] INSIDE_TEST(double) self->SCALE * self->X[next])                                             \
        {                                                                                                              \
            for (int k = self->m_clipCount; k > next; --k)                                                             \
                COPY_CLIP_VERTEX(k, k - 1)                                                                             \
            if (i > next)                                                                                              \
                ++i;                                                                                                   \
            ++self->m_clipCount;                                                                                       \
            cur = next;                                                                                                \
        }                                                                                                              \
        else                                                                                                           \
        {                                                                                                              \
            int candidate = next;                                                                                      \
            cur = next + 1;                                                                                            \
            if (cur >= self->m_clipCount)                                                                              \
                cur = 0;                                                                                               \
            for (;;)                                                                                                   \
            {                                                                                                          \
                if (self->Y[cur] INSIDE_TEST(double) self->SCALE * self->X[cur])                                       \
                    break;                                                                                             \
                int deleted = candidate;                                                                               \
                for (int k = deleted; k < self->m_clipCount - 1; ++k)                                                  \
                    COPY_CLIP_VERTEX(k, k + 1)                                                                         \
                --self->m_clipCount;                                                                                   \
                if (deleted < i)                                                                                       \
                    --i;                                                                                               \
                if (deleted < cur)                                                                                     \
                    --cur;                                                                                             \
                if (self->m_clipCount <= 2)                                                                            \
                    return 0;                                                                                          \
                candidate = cur;                                                                                       \
                ++cur;                                                                                                 \
                if (cur >= self->m_clipCount)                                                                          \
                    cur = 0;                                                                                           \
            }                                                                                                          \
        }                                                                                                              \
        int prev2 = cur - 1;                                                                                           \
        if (prev2 < 0)                                                                                                 \
            prev2 = self->m_clipCount - 1;                                                                             \
        COMPUTE_INTERSECTION(X, Y, OTHER, SCALE, cur, prev2, 8)                                                        \
        int dst = i + 1;                                                                                               \
        COPY_CLIP_VERTEX(dst - 1, 7)                                                                                   \
        if (dst >= self->m_clipCount)                                                                                  \
            dst = 0;                                                                                                   \
        COPY_CLIP_VERTEX(dst, 8)                                                                                       \
        return 1;                                                                                                      \
    }

static __forceinline int ClipPlane2(ENGINE *self)
{
    CLIP_AGAINST_PLANE(m_clipC, m_clipB, m_clipA, m_planeScaleB, >, <)
}

static __forceinline int ClipPlane3(ENGINE *self)
{
    CLIP_AGAINST_PLANE(m_clipC, m_clipB, m_clipA, m_planeScaleB, <, >)
}

static __forceinline int ClipPlane0(ENGINE *self)
{
    CLIP_AGAINST_PLANE(m_clipA, m_clipC, m_clipB, m_tanHalfFov, <, >)
}

static __forceinline int ClipPlane1(ENGINE *self)
{
    CLIP_AGAINST_PLANE(m_clipA, m_clipC, m_clipB, m_tanHalfFov, <, >)
}

void ENGINE::RenderGeometry(int geometryIndex, int meshIndex, dword flags)
{
    if (flags & 1)
        g_activeDepthAlphaScale = 0.0f;
    else
        g_activeDepthAlphaScale = g_clipScaleB;

    GeometryVertex *vertexStart;
    word *indexStart;
    GeometryGroup *geometry = g_geometryCache.GetTrack(
        reinterpret_cast<void **>(&vertexStart), reinterpret_cast<void **>(&indexStart), geometryIndex, meshIndex);

    if ((geometry->m_flags & 2) != 0)
        return;

    if (geometry->m_material.m_subRecordCount > 1)
        g_secondTextureScale = geometry->m_subRecords[1].scale;

    if (geometry->m_count > 0)
    {
        g_clipM00 = m_cameraRotation[0][1] * geometry->m_matrix.m4[0][1]
                    + m_cameraRotation[0][0] * geometry->m_matrix.m4[0][0]
                    + geometry->m_matrix.m4[0][2] * m_cameraRotation[0][2];
        g_clipM01 = geometry->m_matrix.m4[1][2] * m_cameraRotation[0][2]
                    + m_cameraRotation[0][0] * geometry->m_matrix.m4[1][0]
                    + m_cameraRotation[0][1] * geometry->m_matrix.m4[1][1];
        g_clipM02 = m_cameraRotation[0][0] * geometry->m_matrix.m4[2][0]
                    + geometry->m_matrix.m4[2][2] * m_cameraRotation[0][2]
                    + m_cameraRotation[0][1] * geometry->m_matrix.m4[2][1];

        g_clipM10 = m_cameraRotation[1][1] * geometry->m_matrix.m4[0][1]
                    + m_cameraRotation[1][2] * geometry->m_matrix.m4[0][2]
                    + m_cameraRotation[1][0] * geometry->m_matrix.m4[0][0];
        g_clipM11 = m_cameraRotation[1][2] * geometry->m_matrix.m4[1][2]
                    + m_cameraRotation[1][1] * geometry->m_matrix.m4[1][1]
                    + m_cameraRotation[1][0] * geometry->m_matrix.m4[1][0];
        g_clipM12 = geometry->m_matrix.m4[2][0] * m_cameraRotation[1][0]
                    + m_cameraRotation[1][2] * geometry->m_matrix.m4[2][2]
                    + m_cameraRotation[1][1] * geometry->m_matrix.m4[2][1];

        g_clipM20 = m_cameraRotation[2][0] * geometry->m_matrix.m4[0][0]
                    + m_cameraRotation[2][2] * geometry->m_matrix.m4[0][2]
                    + m_cameraRotation[2][1] * geometry->m_matrix.m4[0][1];
        g_clipM21 = m_cameraRotation[2][0] * geometry->m_matrix.m4[1][0]
                    + geometry->m_matrix.m4[1][1] * m_cameraRotation[2][1]
                    + m_cameraRotation[2][2] * geometry->m_matrix.m4[1][2];
        g_clipM22 = m_cameraRotation[2][0] * geometry->m_matrix.m4[2][0]
                    + m_cameraRotation[2][2] * geometry->m_matrix.m4[2][2]
                    + geometry->m_matrix.m4[2][1] * m_cameraRotation[2][1];

        g_clipTx = geometry->m_matrix.m4[3][2] * m_cameraRotation[0][2]
                   + m_cameraRotation[0][0] * geometry->m_matrix.m4[3][0]
                   + m_cameraRotation[0][1] * geometry->m_matrix.m4[3][1] + m_cameraPosition[0];
        g_clipTy = m_cameraRotation[1][2] * geometry->m_matrix.m4[3][2]
                   + m_cameraRotation[1][1] * geometry->m_matrix.m4[3][1]
                   + m_cameraRotation[1][0] * geometry->m_matrix.m4[3][0] + m_cameraPosition[1];
        g_clipTz = m_cameraRotation[2][0] * geometry->m_matrix.m4[3][0]
                   + geometry->m_matrix.m4[3][1] * m_cameraRotation[2][1]
                   + m_cameraRotation[2][2] * geometry->m_matrix.m4[3][2] + m_cameraPosition[2];
    }

    float centerClipX = g_clipM02 * geometry->m_center.z + g_clipM01 * geometry->m_center.y
                        + g_clipM00 * geometry->m_center.x + g_clipTx;
    float centerClipY = g_clipM12 * geometry->m_center.z + g_clipM11 * geometry->m_center.y
                        + g_clipM10 * geometry->m_center.x + g_clipTy;
    float centerClipZ = g_clipM22 * geometry->m_center.z + g_clipM21 * geometry->m_center.y
                        + g_clipM20 * geometry->m_center.x + g_clipTz;

    float distPlane0 =
        centerClipZ * m_frustumPlane[0].z + centerClipY * m_frustumPlane[0].y + centerClipX * m_frustumPlane[0].x;
    float distPlane1 =
        centerClipZ * m_frustumPlane[1].z + centerClipY * m_frustumPlane[1].y + centerClipX * m_frustumPlane[1].x;
    float distPlane3 =
        centerClipZ * m_frustumPlane[3].z + centerClipY * m_frustumPlane[3].y + centerClipX * m_frustumPlane[3].x;
    float distPlane2 =
        centerClipZ * m_frustumPlane[2].z + centerClipY * m_frustumPlane[2].y + centerClipX * m_frustumPlane[2].x;

    if (!(distPlane0 <= geometry->m_radius && distPlane1 <= geometry->m_radius && distPlane3 <= geometry->m_radius
          && distPlane2 <= geometry->m_radius))
        return;

    if (-distPlane0 < geometry->m_radius || -distPlane1 < geometry->m_radius || -distPlane3 < geometry->m_radius
        || -distPlane2 < geometry->m_radius)
    {
        RenderClippedGeometry(geometryIndex, meshIndex, flags);
        return;
    }

    int alphaIndex;
    int vertexCount = geometry->m_vertexCount;
    float projScale = m_projScale;
    float offX = m_centerX;
    float offY = m_centerY;
    word fpuCw;

    __asm
        {
        fnstcw fpuCw
        and fpuCw, 0FCFFh
        fldcw fpuCw
        mov esi, vertexStart
        mov edi, offset g_geometryVertexBuffer
        mov ecx, vertexCount
    render_geometry_loop:
        fld dword ptr [esi]
        fmul dword ptr [g_clipM20]
        fld dword ptr [esi + 4]
        fmul dword ptr [g_clipM21]
        fld dword ptr [esi + 8]
        fmul dword ptr [g_clipM22]
        fxch st(1)
        faddp st(2), st
        fadd dword ptr [g_clipTz]
        fld dword ptr [esi]
        fmul dword ptr [g_clipM00]
        fxch st(1)
        faddp st(2), st
        fld dword ptr [esi + 4]
        fmul dword ptr [g_clipM01]
        fld dword ptr [g_activeDepthAlphaScale]
        fmul st, st(3)
        fxch st(1)
        faddp st(2), st
        fistp dword ptr [alphaIndex]
        fld dword ptr [g_invZScale]
        fdivrp st(2), st
        mov eax, alphaIndex
        mov edx, dword ptr [esi + 14h]
        test eax, eax
        jge render_geometry_alpha_hi
        xor eax, eax
    render_geometry_alpha_hi:
        cmp eax, 0FFFFh
        jle render_geometry_alpha_ok
        mov eax, 0FFFFh
    render_geometry_alpha_ok:
        add eax, dword ptr [g_alphaRamp]
        mov al, byte ptr [eax]
        mov dword ptr [edi + 10h], edx
        shl eax, 18h
        mov edx, dword ptr [esi + 18h]
        and edx, 0FFFFFFh
        or eax, edx
        mov dword ptr [edi + 14h], eax
        mov eax, dword ptr [esi + 0Ch]
        mov dword ptr [edi + 18h], eax
        mov edx, dword ptr [esi + 10h]
        mov dword ptr [edi + 1Ch], edx
        fld dword ptr [esi + 8]
        fmul dword ptr [g_clipM02]
        fxch st(2)
        fld dword ptr [g_clipTx]
        faddp st(3), st
        fst dword ptr [edi + 0Ch]
        fld dword ptr [g_depthFogScale]
        fmul st, st(1)
        fld dword ptr [esi]
        fmul dword ptr [g_clipM10]
        fxch st(1)
        fstp dword ptr [edi + 8]
        fadd dword ptr [g_clipTy]
        fld dword ptr [esi + 4]
        fmul dword ptr [g_clipM11]
        fxch st(3)
        faddp st(4), st
        fxch st(1)
        fmul dword ptr [projScale]
        fld dword ptr [esi + 8]
        fmul dword ptr [g_clipM12]
        fxch st(2)
        faddp st(3), st
        fmul st(3), st
        fxch st(1)
        faddp st(2), st
        fxch st(2)
        fadd dword ptr [offX]
        fxch st(1)
        fmulp st(2), st
        fstp dword ptr [edi]
        fsubr dword ptr [offY]
        fstp dword ptr [edi + 4]
        fld dword ptr [esi + 0Ch]
        fmul dword ptr [g_secondTextureScale]
        fstp dword ptr [edi + 20h]
        fld dword ptr [esi + 10h]
        fmul dword ptr [g_secondTextureScale]
        fstp dword ptr [edi + 24h]
        add esi, 28h
        add edi, 28h
        dec ecx
        jnz render_geometry_loop
        or fpuCw, 300h
        fldcw fpuCw
        }

    g_geometryCullFlag = geometry->m_flags & 1;
    if (!g_geometryCullFlag)
        m_device->SetRenderState((D3DRENDERSTATETYPE)RENDER_STATE_CULLMODE, RENDER_CULL_CCW);
    else
        m_device->SetRenderState((D3DRENDERSTATETYPE)RENDER_STATE_CULLMODE, RENDER_CULL_NONE);

    for (int subIndex = 0; subIndex < geometry->m_material.m_subRecordCount; ++subIndex)
    {
        BindTexture(geometry->m_subRecords[subIndex].textureIndex, subIndex);
        m_device->SetTextureStageState((dword)subIndex, (D3DTEXTURESTAGESTATETYPE)TEXTURE_STAGE_COLORARG1,
                                       geometry->m_subRecords[subIndex].stageValue2);
        m_device->SetTextureStageState((dword)subIndex, (D3DTEXTURESTAGESTATETYPE)TEXTURE_STAGE_COLORARG2,
                                       geometry->m_subRecords[subIndex].stageValue3);
        m_device->SetTextureStageState((dword)subIndex, (D3DTEXTURESTAGESTATETYPE)TEXTURE_STAGE_COLOROP,
                                       geometry->m_subRecords[subIndex].stageValue1);
    }

    m_processedTriangles += (dword)geometry->m_triangleCount;
    m_device->DrawIndexedPrimitive((D3DPRIMITIVETYPE)4, 0x2C4, g_geometryVertexBuffer, (dword)geometry->m_vertexCount,
                                   indexStart, (dword)(3 * geometry->m_triangleCount), 28);
    m_device->SetTextureStageState(1, (D3DTEXTURESTAGESTATETYPE)TEXTURE_STAGE_COLOROP, RENDER_TOP_DISABLE);
}

extern const double g_d_zero;

void ENGINE::RenderClippedGeometry(int geometryIndex, int meshIndex, dword)
{
    GeometryVertex *vertexStart;
    word *indexStart;
    GeometryGroup *geometry = g_geometryCache.GetTrack(
        reinterpret_cast<void **>(&vertexStart), reinterpret_cast<void **>(&indexStart), geometryIndex, meshIndex);

    int vertexCount = geometry->m_vertexCount;
    if (vertexCount > 0)
    {
        const GeometryVertex *src = vertexStart;
        ENGINE_TRANSFORMED_VERTEX *dst = g_transformedVertices;
        do
        {
            float sx = src->m_x;
            float sy = src->m_y;
            float sz = src->m_z;

            float xClip = (dst->clipX = g_clipM02 * sz + g_clipM01 * sy + g_clipM00 * sx + g_clipTx);
            float yClip = (dst->clipY = g_clipM12 * sz + g_clipM11 * sy + g_clipM10 * sx + g_clipTy);
            float zClip = (dst->clipZ = g_clipM22 * sz + g_clipM21 * sy + g_clipM20 * sx + g_clipTz);

            float ax = xClip * m_tanHalfFov;
            if (ax > dst->clipZ)
                dst->clipFlags[0] = 1;
            else
                dst->clipFlags[0] = 0;
            if (-ax > zClip)
                dst->clipFlags[1] = 1;
            else
                dst->clipFlags[1] = 0;
            float by = yClip * m_planeInvB;
            if (by > zClip)
                dst->clipFlags[2] = 1;
            else
                dst->clipFlags[2] = 0;
            if (by < -zClip)
                dst->clipFlags[3] = 1;
            else
                dst->clipFlags[3] = 0;

            dst->diffuse = src->m_color;
            dst->color = src->m_specular & 0x00FFFFFF;
            dst->texU = src->m_u;
            dst->texV = src->m_v;

            if (!(dst->clipFlags[0] + dst->clipFlags[1] + dst->clipFlags[2] + dst->clipFlags[3]))
            {
                float invZ = g_invZScale / zClip;
                dst->invZ = invZ;

                int alphaIndex = (int)(g_activeDepthAlphaScale * zClip);
                if (alphaIndex < 0)
                    alphaIndex = 0;
                else if (alphaIndex > 0xFFFF)
                    alphaIndex = 0xFFFF;
                dst->color |= (dword)g_alphaRamp[alphaIndex] << 24;

                dst->fog = g_depthFogScale * invZ;
                float proj = invZ * m_projScale;
                dst->screenX = proj * xClip + m_centerX;
                dst->screenY = m_centerY - proj * yClip;
            }
            ++src;
            ++dst;
        } while (--vertexCount);
    }

    m_device->SetRenderState((D3DRENDERSTATETYPE)RENDER_STATE_CULLMODE, RENDER_CULL_NONE);

    int outputVertexCount = 0;
    int triIndex = 0;
    if (geometry->m_triangleCount > 0)
    {
        do
        {
            if (outputVertexCount > 63)
            {
                for (int s = 0; s < geometry->m_material.m_subRecordCount; ++s)
                {
                    BindTextureStage(this, geometry->m_subRecords[s].textureIndex, s);
                    m_device->SetTextureStageState((dword)s, (D3DTEXTURESTAGESTATETYPE)TEXTURE_STAGE_COLORARG1,
                                                   geometry->m_subRecords[s].stageValue2);
                    m_device->SetTextureStageState((dword)s, (D3DTEXTURESTAGESTATETYPE)TEXTURE_STAGE_COLORARG2,
                                                   geometry->m_subRecords[s].stageValue3);
                    m_device->SetTextureStageState((dword)s, (D3DTEXTURESTAGESTATETYPE)TEXTURE_STAGE_COLOROP,
                                                   geometry->m_subRecords[s].stageValue1);
                }
                m_processedTriangles += (dword)(outputVertexCount / 3);
                m_device->DrawPrimitive((D3DPRIMITIVETYPE)4, 0x2C4, g_clippedVertexBuffer, (dword)outputVertexCount,
                                        28);
                outputVertexCount = 0;
            }

            const word *tri = indexStart + triIndex * 3;
            int vertexIndex0 = tri[0];
            int vertexIndex1 = tri[1];
            int vertexIndex2 = tri[2];

            g_clipCounts.plane1 = g_transformedVertices[vertexIndex0].clipFlags[1]
                                  + g_transformedVertices[vertexIndex1].clipFlags[1]
                                  + g_transformedVertices[vertexIndex2].clipFlags[1];
            g_clipCounts.plane0 = g_transformedVertices[vertexIndex0].clipFlags[0]
                                  + g_transformedVertices[vertexIndex1].clipFlags[0]
                                  + g_transformedVertices[vertexIndex2].clipFlags[0];
            g_clipCounts.plane3 = g_transformedVertices[vertexIndex0].clipFlags[3]
                                  + g_transformedVertices[vertexIndex1].clipFlags[3]
                                  + g_transformedVertices[vertexIndex2].clipFlags[3];
            g_clipCounts.plane2 = g_transformedVertices[vertexIndex0].clipFlags[2]
                                  + g_transformedVertices[vertexIndex1].clipFlags[2]
                                  + g_transformedVertices[vertexIndex2].clipFlags[2];

            if (g_clipCounts.plane1 == 3 || g_clipCounts.plane3 == 3 || g_clipCounts.plane0 == 3
                || g_clipCounts.plane2 == 3)
                continue;

            if (g_clipCounts.plane2 + g_clipCounts.plane3 + g_clipCounts.plane0 + g_clipCounts.plane1 != 0)
            {
                const word *triPtr = tri;
                for (int j = 0; j < 3; ++j)
                {
                    const ENGINE_TRANSFORMED_VERTEX *tv = &g_transformedVertices[*triPtr++];
                    m_clipA[j] = tv->clipX;
                    m_clipB[j] = tv->clipY;
                    m_clipC[j] = tv->clipZ;
                    m_clipColor0[j] = tv->diffuse;
                    m_clipColor1[j] = tv->color;
                    m_clipU[j] = tv->texU;
                    m_clipV[j] = tv->texV;
                }

                if ((geometry->m_flags & 1) == 0)
                {
                    double b2Delta = m_clipB[2] - m_clipB[0];
                    double a1Delta = m_clipA[1] - m_clipA[0];
                    double b1Delta = m_clipB[1] - m_clipB[0];
                    double a2Delta = m_clipA[2] - m_clipA[0];
                    double c2Delta = m_clipC[2] - m_clipC[0];
                    double c1Delta = m_clipC[1] - m_clipC[0];
                    double det = (a1Delta * b2Delta - a2Delta * b1Delta) * m_clipC[0];
                    det += (c1Delta * a2Delta - c2Delta * a1Delta) * m_clipB[0];
                    det += (c2Delta * b1Delta - c1Delta * b2Delta) * m_clipA[0];
                    if (!(det < g_d_zero))
                        continue;
                }

                m_clipCount = 3;
                if (!ClipPolygon())
                    continue;

                int clipN = m_clipCount;
                int kept = 3;
                int valid = 0;
                bool reject = false;

                while (valid < 3)
                {
                    ENGINE_SCREEN_VERTEX &out = g_clippedVertexBuffer[outputVertexCount + valid];
                    double invZ = (double)g_invZScale / m_clipC[valid];
                    out.invZ = (float)invZ;

                    int alphaIndex = (int)(g_activeDepthAlphaScale * m_clipC[valid]);
                    if (alphaIndex < 0)
                        alphaIndex = 0;
                    else if (alphaIndex > 0xFFFF)
                        alphaIndex = 0xFFFF;
                    byte alpha = g_alphaRamp[alphaIndex];

                    out.tex0u = m_clipU[valid];
                    out.tex0v = m_clipV[valid];
                    out.tex1u = g_secondTextureScale * m_clipU[valid];
                    out.tex1v = g_secondTextureScale * m_clipV[valid];
                    out.diffuse = m_clipColor0[valid];
                    out.specular = (m_clipColor1[valid] & 0x00FFFFFF) | ((dword)alpha << 24);

                    out.fog = g_depthFogScale * invZ;
                    if (out.fog >= 1.0f)
                        out.fog = 1.0f;

                    double proj = invZ * m_projScale;
                    out.screenX = (float)(proj * m_clipA[valid] + m_centerX);
                    out.screenY = m_centerY - (float)(proj * m_clipB[valid]);

                    if (!(out.screenX < m_clipRight && out.screenX >= m_clipLeft && out.screenY < m_clipBottom
                          && out.screenY >= m_clipTop))
                    {
                        if (valid <= 1)
                            reject = true;
                        else
                            kept = 0;
                        break;
                    }
                    ++valid;
                }

                if (reject)
                    continue;

                if (clipN > 3)
                {
                    for (int k = 3; k < clipN; ++k)
                    {
                        int dstIdx = outputVertexCount + kept;
                        g_clippedVertexBuffer[dstIdx] = g_clippedVertexBuffer[outputVertexCount];
                        g_clippedVertexBuffer[dstIdx + 1] = g_clippedVertexBuffer[dstIdx - 1];

                        double invZ = (double)g_invZScale / m_clipC[k];
                        g_clippedVertexBuffer[dstIdx + 2].invZ = (float)invZ;

                        int alphaIndex = (int)(g_activeDepthAlphaScale * m_clipC[k]);
                        if (alphaIndex < 0)
                            alphaIndex = 0;
                        else if (alphaIndex > 0xFFFF)
                            alphaIndex = 0xFFFF;
                        byte alpha = g_alphaRamp[alphaIndex];

                        g_clippedVertexBuffer[dstIdx + 2].tex0u = m_clipU[k];
                        g_clippedVertexBuffer[dstIdx + 2].tex0v = m_clipV[k];
                        g_clippedVertexBuffer[dstIdx + 2].tex1u = g_secondTextureScale * m_clipU[k];
                        g_clippedVertexBuffer[dstIdx + 2].tex1v = g_secondTextureScale * m_clipV[k];
                        g_clippedVertexBuffer[dstIdx + 2].diffuse = m_clipColor0[k];
                        g_clippedVertexBuffer[dstIdx + 2].specular =
                            (m_clipColor1[k] & 0x00FFFFFF) | ((dword)alpha << 24);

                        g_clippedVertexBuffer[dstIdx + 2].fog = g_depthFogScale * invZ;
                        if (g_clippedVertexBuffer[dstIdx + 2].fog >= 1.0f)
                            g_clippedVertexBuffer[dstIdx + 2].fog = 1.0f;

                        double proj = invZ * m_projScale;
                        g_clippedVertexBuffer[dstIdx + 2].screenX = (float)(proj * m_clipA[k] + m_centerX);
                        g_clippedVertexBuffer[dstIdx + 2].screenY = m_centerY - (float)(proj * m_clipB[k]);

                        if (g_clippedVertexBuffer[dstIdx + 2].screenX < m_clipRight
                            && g_clippedVertexBuffer[dstIdx + 2].screenX >= m_clipLeft
                            && g_clippedVertexBuffer[dstIdx + 2].screenY < m_clipBottom
                            && g_clippedVertexBuffer[dstIdx + 2].screenY >= m_clipTop)
                            kept += 3;
                    }
                }

                outputVertexCount += kept;
            }
            else
            {
                if ((geometry->m_flags & 1) != 0
                    || (g_transformedVertices[vertexIndex1].screenX - g_transformedVertices[vertexIndex0].screenX)
                               * (g_transformedVertices[vertexIndex2].screenY
                                  - g_transformedVertices[vertexIndex0].screenY)
                           >= (g_transformedVertices[vertexIndex1].screenY
                               - g_transformedVertices[vertexIndex0].screenY)
                                  * (g_transformedVertices[vertexIndex2].screenX
                                     - g_transformedVertices[vertexIndex0].screenX))
                {
                    for (int k = 0; k < 3; ++k)
                    {
                        const ENGINE_TRANSFORMED_VERTEX *tv = &g_transformedVertices[indexStart[triIndex * 3 + k]];
                        ENGINE_SCREEN_VERTEX &out = g_clippedVertexBuffer[outputVertexCount + k];
                        out.screenX = tv->screenX;
                        out.screenY = tv->screenY;
                        out.fog = tv->fog;
                        out.invZ = tv->invZ;
                        out.diffuse = tv->diffuse;
                        out.specular = tv->color;
                        out.tex0u = tv->texU;
                        out.tex0v = tv->texV;
                        out.tex1u = tv->texU * g_secondTextureScale;
                        out.tex1v = tv->texV * g_secondTextureScale;
                    }
                    outputVertexCount += 3;
                }
            }
        } while (++triIndex < geometry->m_triangleCount);
    }

    if (outputVertexCount != 0)
    {
        for (int s = 0; s < geometry->m_material.m_subRecordCount; ++s)
        {
            BindTextureStage(this, geometry->m_subRecords[s].textureIndex, s);
            m_device->SetTextureStageState((dword)s, (D3DTEXTURESTAGESTATETYPE)TEXTURE_STAGE_COLORARG1,
                                           geometry->m_subRecords[s].stageValue2);
            m_device->SetTextureStageState((dword)s, (D3DTEXTURESTAGESTATETYPE)TEXTURE_STAGE_COLORARG2,
                                           geometry->m_subRecords[s].stageValue3);
            m_device->SetTextureStageState((dword)s, (D3DTEXTURESTAGESTATETYPE)TEXTURE_STAGE_COLOROP,
                                           geometry->m_subRecords[s].stageValue1);
        }
        m_processedTriangles += (dword)(outputVertexCount / 3);
        m_device->DrawPrimitive((D3DPRIMITIVETYPE)4, 0x2C4, g_clippedVertexBuffer, (dword)outputVertexCount, 28);
    }

    m_device->SetTextureStageState(1, (D3DTEXTURESTAGESTATETYPE)TEXTURE_STAGE_COLOROP, RENDER_TOP_DISABLE);
}

int ENGINE::ClipPolygon()
{
    if (g_clipCounts.plane2 != 0)
    {
        if (!ClipPlane2(this))
            return 0;
    }

    m_planeScaleB = -m_planeScaleB;

    if (g_clipCounts.plane3 != 0)
    {
        if (!ClipPlane3(this))
            return 0;
    }

    m_planeScaleB = -m_planeScaleB;

    int vertexCount = m_clipCount;
    g_clipCounts.plane0 = 0;
    if (vertexCount > 0)
    {
        for (int i = 0; i < vertexCount; ++i)
        {
            if (m_clipC[i] < m_tanHalfFov * m_clipA[i])
                ++g_clipCounts.plane0;
        }
    }
    if (g_clipCounts.plane0 == vertexCount)
        return 0;
    if (g_clipCounts.plane0 != 0)
    {
        if (!ClipPlane0(this))
            return 0;
    }

    vertexCount = m_clipCount;
    g_clipCounts.plane1 = 0;
    if (vertexCount > 0)
    {
        for (int i = 0; i < vertexCount; ++i)
        {
            if (m_clipC[i] < -(m_tanHalfFov * m_clipA[i]))
                ++g_clipCounts.plane1;
        }
    }
    if (g_clipCounts.plane1 == vertexCount)
        return 0;

    m_tanHalfFov = -m_tanHalfFov;
    if (g_clipCounts.plane1 != 0)
    {
        if (!ClipPlane1(this))
            return 0;
    }
    m_tanHalfFov = -m_tanHalfFov;
    return 1;
}
