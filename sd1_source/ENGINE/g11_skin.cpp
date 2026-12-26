#include <windows.h>
#include "service.h"
#include "g11_skin.h"

// ---------------------------------------------------------------------------
// Canonical owners of the two reference calls used by this unit:
//   0x4251F0 ENGINE::BindTexture  (G03)
//   0x4101B0 G04_CACHE::GetTrack             (G04)
// ---------------------------------------------------------------------------

static int G11_BindTexture(ENGINE *self, int textureIndex, int stage)
{
    return self->BindTexture(textureIndex, stage);
}

// ---------------------------------------------------------------------------
// Globals owned by this translation unit.
// ---------------------------------------------------------------------------

ENGINE_SCREEN_VERTEX g_geometryVertexBuffer[32768];  // 0x451F58
ENGINE_SCREEN_VERTEX g_clippedVertexBuffer[256];     // 0x44D740
dword g_geometryCullFlag;                            // 0x44D720

// ---------------------------------------------------------------------------
// Internal helpers for the clip-polygon routine.
// ---------------------------------------------------------------------------

static const double ENGINE_CLIP_EPSILON = 1.0e-10;

static dword LerpColor(dword color0, dword color1, double blend)
{
    int alpha0 = (int)(color0 >> 24);
    int alpha1 = (int)(color1 >> 24);
    int blue0 = (int)(color0 & 0x000000FF);
    int blue1 = (int)(color1 & 0x000000FF);
    int red0 = (int)(color0 & 0x00FF0000);
    int red1 = (int)(color1 & 0x00FF0000);
    int green0 = (int)(color0 & 0x0000FF00);
    int green1 = (int)(color1 & 0x0000FF00);

    int alpha = (int)((double)(alpha1 - alpha0) * blend + (double)alpha0);
    int blue = (int)((double)(blue1 - blue0) * blend + (double)blue0);
    int red = (int)((double)(red1 - red0) * blend + (double)red0);
    int green = (int)((double)(green1 - green0) * blend + (double)green0);

    return ((dword)alpha << 24) | ((dword)red & 0x00FF0000) | ((dword)green & 0x0000FF00) | ((dword)blue & 0x000000FF);
}

static void CopyClipVertex(ENGINE *self, int dst, int src)
{
    self->m_clipA[dst] = self->m_clipA[src];
    self->m_clipB[dst] = self->m_clipB[src];
    self->m_clipC[dst] = self->m_clipC[src];
    self->m_clipU[dst] = self->m_clipU[src];
    self->m_clipV[dst] = self->m_clipV[src];
    self->m_clipColor0[dst] = self->m_clipColor0[src];
    self->m_clipColor1[dst] = self->m_clipColor1[src];
}

// Intersect the edge prev -> cur with the plane Y = scale * X and write the
// result to a scratch slot of the polygon arrays.
static void ComputeIntersection(ENGINE *self, double *clipX, double *clipY, double *clipOther, float scale, int cur,
                                int prev, int scratch)
{
    if (clipX[cur] == clipX[prev])
        clipX[cur] = clipX[cur] + ENGINE_CLIP_EPSILON;

    double dx = clipX[cur] - clipX[prev];
    double dy = clipY[cur] - clipY[prev];
    double intersectionX = (dx * clipY[prev] - dy * clipX[prev]) / ((double)scale * dx - dy);

    clipX[scratch] = intersectionX;
    clipY[scratch] = (double)scale * intersectionX;
    clipOther[scratch] = clipOther[prev] + (clipOther[cur] - clipOther[prev]) * (intersectionX - clipX[prev]) / dx;

    double ratio = (intersectionX - clipX[prev]) / dx;
    self->m_clipU[scratch] = (float)(self->m_clipU[prev] + (self->m_clipU[cur] - self->m_clipU[prev]) * ratio);
    self->m_clipV[scratch] = (float)(self->m_clipV[prev] + (self->m_clipV[cur] - self->m_clipV[prev]) * ratio);
    self->m_clipColor0[scratch] = LerpColor(self->m_clipColor0[prev], self->m_clipColor0[cur], ratio);
    self->m_clipColor1[scratch] = LerpColor(self->m_clipColor1[prev], self->m_clipColor1[cur], ratio);
}

// Clip the current polygon against one of the four frustum planes:
//   plane 0: A*scaleA > C        plane 1: -A*scaleA > C
//   plane 2: C*scaleB < B        plane 3: -C*scaleB > B
// The scale fields already carry the sign the reference expects.
static int ClipAgainstPlane(ENGINE *self, int plane)
{
    double *clipX;
    double *clipY;
    double *clipOther;
    float scale;
    bool greater;

    if (plane <= 1)
    {
        clipX = self->m_clipA;
        clipY = self->m_clipC;
        clipOther = self->m_clipB;
        scale = self->m_planeScaleA;
        greater = true;
    }
    else
    {
        clipX = self->m_clipC;
        clipY = self->m_clipB;
        clipOther = self->m_clipA;
        scale = self->m_planeScaleB;
        greater = (plane == 3);
    }

    int vertexCount = self->m_clipCount;
    if (vertexCount <= 0)
        return 1;

    int i = 0;
    while (i < vertexCount)
    {
        double lhs = (double)scale * clipX[i];
        bool out = greater ? (lhs > clipY[i]) : (lhs < clipY[i]);
        if (out)
        {
            int prev = (i == 0) ? vertexCount - 1 : i - 1;
            double lhsPrev = (double)scale * clipX[prev];
            bool prevOut = greater ? (lhsPrev > clipY[prev]) : (lhsPrev < clipY[prev]);
            if (!prevOut)
                break;
        }
        ++i;
    }

    if (i >= vertexCount)
        return 1;

    int prev = (i == 0) ? vertexCount - 1 : i - 1;
    ComputeIntersection(self, clipX, clipY, clipOther, scale, i, prev, 7);

    int next = i + 1;
    if (next >= vertexCount)
        next = 0;

    double lhsNext = (double)scale * clipX[next];
    bool nextInside = greater ? (lhsNext < clipY[next]) : (lhsNext > clipY[next]);

    int cur;
    if (nextInside)
    {
        for (int k = vertexCount - 1; k >= next; --k)
            CopyClipVertex(self, k + 1, k);
        ++vertexCount;
        if (i > next)
            ++i;
        cur = next;
    }
    else
    {
        int candidate = next;
        cur = next + 1;
        if (cur >= vertexCount)
            cur = 0;
        for (;;)
        {
            double lhsCur = (double)scale * clipX[cur];
            bool curInside = greater ? (lhsCur < clipY[cur]) : (lhsCur > clipY[cur]);
            if (curInside)
                break;
            int deleted = candidate;
            for (int k = deleted; k < vertexCount - 1; ++k)
                CopyClipVertex(self, k, k + 1);
            --vertexCount;
            if (deleted < i)
                --i;
            if (deleted < cur)
                --cur;
            if (vertexCount <= 2)
            {
                self->m_clipCount = vertexCount;
                return 0;
            }
            candidate = cur;
            ++cur;
            if (cur >= vertexCount)
                cur = 0;
        }
    }

    int prev2 = cur - 1;
    if (prev2 < 0)
        prev2 = vertexCount - 1;
    ComputeIntersection(self, clipX, clipY, clipOther, scale, cur, prev2, 8);

    int dst = i + 1;
    CopyClipVertex(self, dst - 1, 7);
    if (dst >= vertexCount)
        dst = 0;
    CopyClipVertex(self, dst, 8);
    self->m_clipCount = vertexCount;
    return 1;
}

// ---------------------------------------------------------------------------
// 0x418110: draw indexed geometry, or switch to the clipped path when the
// bounding sphere crosses a frustum plane.
// ---------------------------------------------------------------------------

void ENGINE::RenderGeometry(int geometryIndex, int meshIndex, dword flags)
{
    if (flags & 1)
        g_activeDepthAlphaScale = 0.0f;
    else
        g_activeDepthAlphaScale = g_clipScaleB;

    int savedMeshIndex = meshIndex;
    word *indexStart;
    ENGINE_GEOMETRY_DATA *geometry = reinterpret_cast<ENGINE_GEOMETRY_DATA *>(
        reinterpret_cast<G04_CACHE *>(&g_geometryCache)
            ->GetTrack(reinterpret_cast<void **>(&meshIndex), reinterpret_cast<void **>(&indexStart), geometryIndex,
                       meshIndex));
    ENGINE_GEOMETRY_HEADER &header = geometry->header;

    if ((header.flags & 2) != 0)
        return;

    if (header.submeshCount > 1)
        g_secondTextureScale = header.submeshes[1].scale;

    if (header.enabled > 0)
    {
        g_clipM00 = m_cameraRotation[0][1] * header.transform[0][1] + m_cameraRotation[0][0] * header.transform[0][0]
                    + header.transform[0][2] * m_cameraRotation[0][2];
        g_clipM01 = header.transform[1][2] * m_cameraRotation[0][2] + m_cameraRotation[0][0] * header.transform[1][0]
                    + m_cameraRotation[0][1] * header.transform[1][1];
        g_clipM02 = m_cameraRotation[0][0] * header.transform[2][0] + header.transform[2][2] * m_cameraRotation[0][2]
                    + m_cameraRotation[0][1] * header.transform[2][1];

        g_clipM10 = m_cameraRotation[1][1] * header.transform[0][1] + m_cameraRotation[1][2] * header.transform[0][2]
                    + m_cameraRotation[1][0] * header.transform[0][0];
        g_clipM11 = m_cameraRotation[1][2] * header.transform[1][2] + m_cameraRotation[1][1] * header.transform[1][1]
                    + m_cameraRotation[1][0] * header.transform[1][0];
        g_clipM12 = header.transform[2][0] * m_cameraRotation[1][0] + m_cameraRotation[1][2] * header.transform[2][2]
                    + m_cameraRotation[1][1] * header.transform[2][1];

        g_clipM20 = m_cameraRotation[2][0] * header.transform[0][0] + m_cameraRotation[2][2] * header.transform[0][2]
                    + m_cameraRotation[2][1] * header.transform[0][1];
        g_clipM21 = m_cameraRotation[2][0] * header.transform[1][0] + header.transform[1][1] * m_cameraRotation[2][1]
                    + m_cameraRotation[2][2] * header.transform[1][2];
        g_clipM22 = m_cameraRotation[2][0] * header.transform[2][0] + m_cameraRotation[2][2] * header.transform[2][2]
                    + header.transform[2][1] * m_cameraRotation[2][1];

        g_clipTx = header.transform[3][2] * m_cameraRotation[0][2] + m_cameraRotation[0][0] * header.transform[3][0]
                   + m_cameraRotation[0][1] * header.transform[3][1] + m_cameraPosition[0];
        g_clipTy = m_cameraRotation[1][2] * header.transform[3][2] + m_cameraRotation[1][1] * header.transform[3][1]
                   + m_cameraRotation[1][0] * header.transform[3][0] + m_cameraPosition[1];
        g_clipTz = m_cameraRotation[2][0] * header.transform[3][0] + header.transform[3][1] * m_cameraRotation[2][1]
                   + m_cameraRotation[2][2] * header.transform[3][2] + m_cameraPosition[2];
    }

    float centerClipX = g_clipM02 * header.centerZ + g_clipM01 * header.centerY + g_clipM00 * header.centerX + g_clipTx;
    float centerClipY = g_clipM12 * header.centerZ + g_clipM11 * header.centerY + g_clipM10 * header.centerX + g_clipTy;
    float centerClipZ = g_clipM22 * header.centerZ + g_clipM21 * header.centerY + g_clipM20 * header.centerX + g_clipTz;

    float distPlane0 =
        centerClipZ * m_frustumPlane[0].z + centerClipY * m_frustumPlane[0].y + centerClipX * m_frustumPlane[0].x;
    float distPlane1 =
        centerClipZ * m_frustumPlane[1].z + centerClipY * m_frustumPlane[1].y + centerClipX * m_frustumPlane[1].x;
    float distPlane3 =
        centerClipZ * m_frustumPlane[3].z + centerClipY * m_frustumPlane[3].y + centerClipX * m_frustumPlane[3].x;
    float distPlane2 =
        centerClipZ * m_frustumPlane[2].z + centerClipY * m_frustumPlane[2].y + centerClipX * m_frustumPlane[2].x;

    if (!(distPlane0 <= header.radius && distPlane1 <= header.radius && distPlane3 <= header.radius
          && distPlane2 <= header.radius))
        return;

    if (-distPlane0 < header.radius || -distPlane1 < header.radius || -distPlane3 < header.radius
        || -distPlane2 < header.radius)
    {
        RenderClippedGeometry(geometryIndex, savedMeshIndex, flags);
        return;
    }

    int vertexCount = header.vertexCount;
    float projScale = m_projScale;
    float offX = m_screenOffsetX;
    float offY = m_screenOffsetY;

    const ENGINE_MESH_VERTEX *src = reinterpret_cast<ENGINE_MESH_VERTEX *>(meshIndex);
    ENGINE_SCREEN_VERTEX *dst = g_geometryVertexBuffer;
    do
    {
        float zClip = src->x * g_clipM20 + src->y * g_clipM21 + src->z * g_clipM22 + g_clipTz;
        float xyPart = src->x * g_clipM00 + src->y * g_clipM01;
        int alphaIndex = (int)(g_activeDepthAlphaScale * zClip);
        float invZ = g_invZScale / zClip;

        if (alphaIndex < 0)
            alphaIndex = 0;
        if (alphaIndex > 0xFFFF)
            alphaIndex = 0xFFFF;

        byte alpha = g_alphaRamp[alphaIndex];

        dst->diffuse = src->diffuse;
        dst->specular = (src->specular & 0x00FFFFFF) | ((dword)alpha << 24);
        dst->tex0u = src->texU;
        dst->tex0v = src->texV;

        float zPart = src->z * g_clipM02 + g_clipTx;
        dst->invZ = invZ;
        float yBase = src->x * g_clipM10;
        dst->fog = g_depthFogScale * invZ;
        yBase += g_clipTy;
        float proj = invZ * projScale;
        float yClip = src->y * g_clipM11 + yBase + src->z * g_clipM12;

        dst->screenX = (zPart + xyPart) * proj + offX;
        dst->screenY = offY - proj * yClip;
        dst->tex1u = src->texU * g_secondTextureScale;
        dst->tex1v = src->texV * g_secondTextureScale;
        ++src;
        ++dst;
    } while (--vertexCount);

    g_geometryCullFlag = header.flags & 1;
    if (!g_geometryCullFlag)
        m_renderDeviceInterface->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_CCW);
    else
        m_renderDeviceInterface->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_NONE);

    for (int subIndex = 0; subIndex < header.submeshCount; ++subIndex)
    {
        ENGINE_SUBMESH &sub = header.submeshes[subIndex];
        BindTexture(sub.textureIndex, subIndex);
        m_renderDeviceInterface->SetTextureStageState((dword)subIndex, TEXTURE_STAGE_COLORARG1, sub.stageValue2);
        m_renderDeviceInterface->SetTextureStageState((dword)subIndex, TEXTURE_STAGE_COLORARG2, sub.stageValue3);
        m_renderDeviceInterface->SetTextureStageState((dword)subIndex, TEXTURE_STAGE_COLOROP, sub.stageValue1);
    }

    m_processedTriangles += (dword)header.triangleCount;
    m_renderDeviceInterface->DrawIndexedPrimitive(4, 0x2C4, g_geometryVertexBuffer, (dword)header.vertexCount,
                                                  indexStart, (dword)(3 * header.triangleCount), 28);
    m_renderDeviceInterface->SetTextureStageState(1, TEXTURE_STAGE_COLOROP, RENDER_TOP_DISABLE);
}

// ---------------------------------------------------------------------------
// 0x418770: transform and clip a complete geometry mesh, then submit the
// accumulated triangle batches.
// ---------------------------------------------------------------------------

extern const double g_d_zero;
extern const float g_f_one_1;

void ENGINE::RenderClippedGeometry(int geometryIndex, int meshIndex, dword)
{
    ENGINE_MESH_VERTEX *vertexStart;
    word *indexStart;
    ENGINE_GEOMETRY_DATA *geometry = reinterpret_cast<ENGINE_GEOMETRY_DATA *>(
        reinterpret_cast<G04_CACHE *>(&g_geometryCache)
            ->GetTrack(reinterpret_cast<void **>(&vertexStart), reinterpret_cast<void **>(&indexStart), geometryIndex,
                       meshIndex));
    ENGINE_GEOMETRY_HEADER &header = geometry->header;

    int vertexCount = header.vertexCount;
    if (vertexCount > 0)
    {
        const ENGINE_MESH_VERTEX *src = vertexStart;
        ENGINE_TRANSFORMED_VERTEX *dst = g_transformedVertices;
        do
        {
            float sx = src->x;
            float sy = src->y;
            float sz = src->z;

            float xClip = (dst->clipX = g_clipM02 * sz + g_clipM01 * sy + g_clipM00 * sx + g_clipTx);
            float yClip = (dst->clipY = g_clipM12 * sz + g_clipM11 * sy + g_clipM10 * sx + g_clipTy);
            float zClip = (dst->clipZ = g_clipM22 * sz + g_clipM21 * sy + g_clipM20 * sx + g_clipTz);

            float ax = xClip * m_planeScaleA;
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

            dst->diffuse = src->diffuse;
            dst->color = src->specular & 0x00FFFFFF;
            dst->texU = src->texU;
            dst->texV = src->texV;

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
                dst->screenX = proj * xClip + m_screenOffsetX;
                dst->screenY = m_screenOffsetY - proj * yClip;
            }
            ++src;
            ++dst;
        } while (--vertexCount);
    }

    m_renderDeviceInterface->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_NONE);

    int outputVertexCount = 0;
    int triIndex = 0;
    if (header.triangleCount > 0)
    {
        do
        {
            if (outputVertexCount > 63)
            {
                for (int s = 0; s < header.submeshCount; ++s)
                {
                    G11_BindTexture(this, header.submeshes[s].textureIndex, s);
                    m_renderDeviceInterface->SetTextureStageState((dword)s, TEXTURE_STAGE_COLORARG1,
                                                                  header.submeshes[s].stageValue2);
                    m_renderDeviceInterface->SetTextureStageState((dword)s, TEXTURE_STAGE_COLORARG2,
                                                                  header.submeshes[s].stageValue3);
                    m_renderDeviceInterface->SetTextureStageState((dword)s, TEXTURE_STAGE_COLOROP,
                                                                  header.submeshes[s].stageValue1);
                }
                m_processedTriangles += (dword)(outputVertexCount / 3);
                m_renderDeviceInterface->DrawPrimitive(4, 0x2C4, g_clippedVertexBuffer, (dword)outputVertexCount, 28);
                outputVertexCount = 0;
            }

            const word *tri = indexStart + triIndex * 3;
            int index0 = tri[0];
            int index1 = tri[1];
            int index2 = tri[2];

            g_clipCounts.plane1 = g_transformedVertices[index0].clipFlags[1]
                                  + g_transformedVertices[index1].clipFlags[1]
                                  + g_transformedVertices[index2].clipFlags[1];
            g_clipCounts.plane0 = g_transformedVertices[index0].clipFlags[0]
                                  + g_transformedVertices[index1].clipFlags[0]
                                  + g_transformedVertices[index2].clipFlags[0];
            g_clipCounts.plane3 = g_transformedVertices[index0].clipFlags[3]
                                  + g_transformedVertices[index1].clipFlags[3]
                                  + g_transformedVertices[index2].clipFlags[3];
            g_clipCounts.plane2 = g_transformedVertices[index0].clipFlags[2]
                                  + g_transformedVertices[index1].clipFlags[2]
                                  + g_transformedVertices[index2].clipFlags[2];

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

                if ((header.flags & 1) == 0)
                {
                    double det = ((m_clipA[1] - m_clipA[0]) * (m_clipB[2] - m_clipB[0])
                                  - (m_clipA[2] - m_clipA[0]) * (m_clipB[1] - m_clipB[0]))
                                     * m_clipC[0]
                                 + ((m_clipC[1] - m_clipC[0]) * (m_clipA[2] - m_clipA[0])
                                    - (m_clipC[2] - m_clipC[0]) * (m_clipA[1] - m_clipA[0]))
                                       * m_clipB[0]
                                 + ((m_clipC[2] - m_clipC[0]) * (m_clipB[1] - m_clipB[0])
                                    - (m_clipC[1] - m_clipC[0]) * (m_clipB[2] - m_clipB[0]))
                                       * m_clipA[0];
                    if (!(det < g_d_zero))
                        continue;
                }

                m_clipCount = 3;
                if (!ClipPolygon())
                    continue;

                int clipN = m_clipCount;
                int kept = 3;
                int valid = 0;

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
                    if (out.fog >= g_f_one_1)
                        out.fog = 1.0f;

                    double proj = invZ * m_projScale;
                    out.screenX = (float)(proj * m_clipA[valid] + m_screenOffsetX);
                    out.screenY = (float)(m_screenOffsetY - proj * m_clipB[valid]);

                    if (!(out.screenX < m_clipRight && out.screenX >= m_clipLeft && out.screenY < m_clipBottom
                          && out.screenY >= m_clipTop))
                        break;
                    ++valid;
                }

                if (valid <= 1)
                    continue;
                if (valid < 3)
                    kept = 0;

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
                        if (g_clippedVertexBuffer[dstIdx + 2].fog >= g_f_one_1)
                            g_clippedVertexBuffer[dstIdx + 2].fog = 1.0f;

                        double proj = invZ * m_projScale;
                        g_clippedVertexBuffer[dstIdx + 2].screenX = (float)(proj * m_clipA[k] + m_screenOffsetX);
                        g_clippedVertexBuffer[dstIdx + 2].screenY = (float)(m_screenOffsetY - proj * m_clipB[k]);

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
                if ((header.flags & 1) != 0
                    || (g_transformedVertices[index1].screenX - g_transformedVertices[index0].screenX)
                               * (g_transformedVertices[index2].screenY - g_transformedVertices[index0].screenY)
                           >= (g_transformedVertices[index1].screenY - g_transformedVertices[index0].screenY)
                                  * (g_transformedVertices[index2].screenX - g_transformedVertices[index0].screenX))
                {
                    for (int k = 0; k < 3; ++k)
                    {
                        const ENGINE_TRANSFORMED_VERTEX *tv = &g_transformedVertices[tri[k]];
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
        } while (++triIndex < header.triangleCount);
    }

    if (outputVertexCount != 0)
    {
        for (int s = 0; s < header.submeshCount; ++s)
        {
            G11_BindTexture(this, header.submeshes[s].textureIndex, s);
            m_renderDeviceInterface->SetTextureStageState((dword)s, TEXTURE_STAGE_COLORARG1,
                                                          header.submeshes[s].stageValue2);
            m_renderDeviceInterface->SetTextureStageState((dword)s, TEXTURE_STAGE_COLORARG2,
                                                          header.submeshes[s].stageValue3);
            m_renderDeviceInterface->SetTextureStageState((dword)s, TEXTURE_STAGE_COLOROP,
                                                          header.submeshes[s].stageValue1);
        }
        m_processedTriangles += (dword)(outputVertexCount / 3);
        m_renderDeviceInterface->DrawPrimitive(4, 0x2C4, g_clippedVertexBuffer, (dword)outputVertexCount, 28);
    }

    m_renderDeviceInterface->SetTextureStageState(1, TEXTURE_STAGE_COLOROP, RENDER_TOP_DISABLE);
}

// ---------------------------------------------------------------------------
// 0x4191A0: clip the current clip-space polygon against the four frustum
// planes.  The four plane counts are maintained in g_clipCounts.
// ---------------------------------------------------------------------------

int ENGINE::ClipPolygon()
{
    if (g_clipCounts.plane2 != 0 && m_clipCount > 0)
    {
        if (!ClipAgainstPlane(this, 2))
            return 0;
    }

    m_planeScaleB = -m_planeScaleB;

    if (g_clipCounts.plane3 != 0 && m_clipCount > 0)
    {
        if (!ClipAgainstPlane(this, 3))
            return 0;
    }

    m_planeScaleB = -m_planeScaleB;

    int vertexCount = m_clipCount;
    int outsideCount = 0;
    if (vertexCount > 0)
    {
        for (int i = 0; i < vertexCount; ++i)
        {
            if (m_planeScaleA * m_clipA[i] > m_clipC[i])
                ++outsideCount;
        }
    }
    g_clipCounts.plane0 = (byte)outsideCount;
    if (outsideCount == vertexCount)
        return 0;
    if (outsideCount != 0)
    {
        if (!ClipAgainstPlane(this, 0))
            return 0;
    }

    vertexCount = m_clipCount;
    outsideCount = 0;
    if (vertexCount > 0)
    {
        for (int i = 0; i < vertexCount; ++i)
        {
            if (-(m_planeScaleA * m_clipA[i]) > m_clipC[i])
                ++outsideCount;
        }
    }
    g_clipCounts.plane1 = (byte)outsideCount;
    if (outsideCount == vertexCount)
        return 0;

    m_planeScaleA = -m_planeScaleA;
    if (outsideCount != 0)
    {
        if (!ClipAgainstPlane(this, 1))
            return 0;
    }
    m_planeScaleA = -m_planeScaleA;
    return 1;
}
