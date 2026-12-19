#include <windows.h>
#include "g11_skin.h"

// ---------------------------------------------------------------------------
// Canonical owners of the two reference calls used by this unit:
//   0x4251F0 ENGINE_CONTEXT::BindTexture  (G03)
//   0x4101B0 G04_CACHE::GetTrack             (G04)
// ---------------------------------------------------------------------------

class ENGINE_CONTEXT
{
public:
    int BindTexture(int texIndex, int stage);
};

struct G04_TRACK;

class G04_CACHE
{
public:
    G04_TRACK * GetTrack(void ** outKeyBase, void ** outKeyBase2,
                         int index, int subIndex);
};

static int G11_BindTexture(ENGINE *self, int textureIndex, int stage)
{
    return reinterpret_cast<ENGINE_CONTEXT *>(self)->BindTexture(textureIndex,
                                                                   stage);
}

static ENGINE_GEOMETRY_DATA *G11_FindGeometry(ENGINE_CACHE *cache,
    ENGINE_MESH_VERTEX **vertexStart, const word **indexStart,
    int geometryIndex, int meshIndex)
{
    void *base = 0;
    void *indices = 0;
    G04_TRACK *track = reinterpret_cast<G04_CACHE *>(cache)->GetTrack(&base,
        &indices, geometryIndex, meshIndex);
    *vertexStart = static_cast<ENGINE_MESH_VERTEX *>(base);
    *indexStart = static_cast<const word *>(indices);
    return reinterpret_cast<ENGINE_GEOMETRY_DATA *>(track);
}

// ---------------------------------------------------------------------------
// Globals owned by this translation unit.
// ---------------------------------------------------------------------------

ENGINE_SCREEN_VERTEX g_geometryVertexBuffer[32768]; // 0x451F58
ENGINE_SCREEN_VERTEX g_clippedVertexBuffer[256];    // 0x44D740
dword g_geometryCullFlag;                           // 0x44D720

// ---------------------------------------------------------------------------
// Internal helpers for the clip-polygon routine.
// ---------------------------------------------------------------------------

static const double ENGINE_CLIP_EPSILON = 1.0e-10;

static dword LerpColor(dword c0, dword c1, double t)
{
    int a0 = (int)(c0 >> 24);
    int a1 = (int)(c1 >> 24);
    int b0 = (int)(c0 & 0x000000FF);
    int b1 = (int)(c1 & 0x000000FF);
    int r0 = (int)(c0 & 0x00FF0000);
    int r1 = (int)(c1 & 0x00FF0000);
    int g0 = (int)(c0 & 0x0000FF00);
    int g1 = (int)(c1 & 0x0000FF00);

    int a = (int)((double)(a1 - a0) * t + (double)a0);
    int b = (int)((double)(b1 - b0) * t + (double)b0);
    int r = (int)((double)(r1 - r0) * t + (double)r0);
    int g = (int)((double)(g1 - g0) * t + (double)g0);

    return ((dword)a << 24) |
           ((dword)r & 0x00FF0000) |
           ((dword)g & 0x0000FF00) |
           ((dword)b & 0x000000FF);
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
static void ComputeIntersection(ENGINE *self, double *clipX, double *clipY,
    double *clipOther, float scale, int cur, int prev, int scratch)
{
    if (clipX[cur] == clipX[prev])
        clipX[cur] = clipX[cur] + ENGINE_CLIP_EPSILON;

    double dx = clipX[cur] - clipX[prev];
    double dy = clipY[cur] - clipY[prev];
    double t = (dx * clipY[prev] - dy * clipX[prev]) /
               ((double)scale * dx - dy);

    clipX[scratch] = t;
    clipY[scratch] = (double)scale * t;
    clipOther[scratch] = clipOther[prev] +
        (clipOther[cur] - clipOther[prev]) * (t - clipX[prev]) / dx;

    double ratio = (t - clipX[prev]) / dx;
    self->m_clipU[scratch] = (float)(self->m_clipU[prev] +
        (self->m_clipU[cur] - self->m_clipU[prev]) * ratio);
    self->m_clipV[scratch] = (float)(self->m_clipV[prev] +
        (self->m_clipV[cur] - self->m_clipV[prev]) * ratio);
    self->m_clipColor0[scratch] = LerpColor(self->m_clipColor0[prev],
        self->m_clipColor0[cur], ratio);
    self->m_clipColor1[scratch] = LerpColor(self->m_clipColor1[prev],
        self->m_clipColor1[cur], ratio);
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

    if (plane <= 1) {
        clipX = self->m_clipA;
        clipY = self->m_clipC;
        clipOther = self->m_clipB;
        scale = self->m_planeScaleA;
        greater = true;
    } else {
        clipX = self->m_clipC;
        clipY = self->m_clipB;
        clipOther = self->m_clipA;
        scale = self->m_planeScaleB;
        greater = (plane == 3);
    }

    int n = self->m_clipCount;
    if (n <= 0)
        return 1;

    int i = 0;
    while (i < n) {
        double lhs = (double)scale * clipX[i];
        bool out = greater ? (lhs > clipY[i]) : (lhs < clipY[i]);
        if (out) {
            int prev = (i == 0) ? n - 1 : i - 1;
            double lhsPrev = (double)scale * clipX[prev];
            bool prevOut = greater ? (lhsPrev > clipY[prev])
                                   : (lhsPrev < clipY[prev]);
            if (!prevOut)
                break;
        }
        ++i;
    }

    if (i >= n)
        return 1;

    int prev = (i == 0) ? n - 1 : i - 1;
    ComputeIntersection(self, clipX, clipY, clipOther, scale, i, prev, 7);

    int next = i + 1;
    if (next >= n)
        next = 0;

    double lhsNext = (double)scale * clipX[next];
    bool nextInside = greater ? (lhsNext < clipY[next])
                              : (lhsNext > clipY[next]);

    int cur;
    if (nextInside) {
        for (int k = n - 1; k >= next; --k)
            CopyClipVertex(self, k + 1, k);
        ++n;
        if (i > next)
            ++i;
        cur = next;
    } else {
        int candidate = next;
        cur = next + 1;
        if (cur >= n)
            cur = 0;
        for (;;) {
            double lhsCur = (double)scale * clipX[cur];
            bool curInside = greater ? (lhsCur < clipY[cur])
                                     : (lhsCur > clipY[cur]);
            if (curInside)
                break;
            int deleted = candidate;
            for (int k = deleted; k < n - 1; ++k)
                CopyClipVertex(self, k, k + 1);
            --n;
            if (deleted < i)
                --i;
            if (deleted < cur)
                --cur;
            if (n <= 2) {
                self->m_clipCount = n;
                return 0;
            }
            candidate = cur;
            ++cur;
            if (cur >= n)
                cur = 0;
        }
    }

    int prev2 = cur - 1;
    if (prev2 < 0)
        prev2 = n - 1;
    ComputeIntersection(self, clipX, clipY, clipOther, scale, cur, prev2, 8);

    int dst = i + 1;
    CopyClipVertex(self, dst - 1, 7);
    if (dst >= n)
        dst = 0;
    CopyClipVertex(self, dst, 8);
    self->m_clipCount = n;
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
    ENGINE_MESH_VERTEX *vertexStart = 0;
    const word *indexStart = 0;
    ENGINE_GEOMETRY_DATA *geometry = G11_FindGeometry(&g_geometryCache,
        &vertexStart, &indexStart, geometryIndex, meshIndex);
    ENGINE_GEOMETRY_HEADER &header = geometry->header;

    if ((header.flags & 2) != 0)
        return;

    if (header.submeshCount > 1)
        dword_4373F4 = header.submeshes[1].scale;

    if (header.enabled > 0) {
        float a0 = m_cameraRotation[0][0];
        float a1 = m_cameraRotation[0][1];
        float a2 = m_cameraRotation[0][2];
        float b0 = m_cameraRotation[1][0];
        float b1 = m_cameraRotation[1][1];
        float b2 = m_cameraRotation[1][2];
        float c0 = m_cameraRotation[2][0];
        float c1 = m_cameraRotation[2][1];
        float c2 = m_cameraRotation[2][2];
        float (*m)[4] = header.transform;

        g_clipM00 = a1 * m[0][1] + a0 * m[0][0] + a2 * m[0][2];
        g_clipM01 = a2 * m[1][2] + a0 * m[1][0] + a1 * m[1][1];
        g_clipM02 = a0 * m[2][0] + a2 * m[2][2] + a1 * m[2][1];

        g_clipM10 = b1 * m[0][1] + b2 * m[0][2] + b0 * m[0][0];
        g_clipM11 = b2 * m[1][2] + b1 * m[1][1] + b0 * m[1][0];
        g_clipM12 = b0 * m[2][0] + b2 * m[2][2] + b1 * m[2][1];

        g_clipM20 = c0 * m[0][0] + c2 * m[0][2] + c1 * m[0][1];
        g_clipM21 = c0 * m[1][0] + m[1][1] * c1 + c2 * m[1][2];
        g_clipM22 = c0 * m[2][0] + c2 * m[2][2] + m[2][1] * c1;

        g_clipTx = m[3][2] * a2 + a0 * m[3][0] + a1 * m[3][1] +
            m_cameraPosition[0];
        g_clipTy = b2 * m[3][2] + b1 * m[3][1] + b0 * m[3][0] +
            m_cameraPosition[1];
        g_clipTz = c0 * m[3][0] + m[3][1] * c1 + c2 * m[3][2] +
            m_cameraPosition[2];
    }

    float v8 = g_clipM02 * header.centerZ + g_clipM01 * header.centerY +
        g_clipM00 * header.centerX + g_clipTx;
    float v9 = g_clipM12 * header.centerZ + g_clipM11 * header.centerY +
        g_clipM10 * header.centerX + g_clipTy;
    float v10 = g_clipM22 * header.centerZ + g_clipM21 * header.centerY +
        g_clipM20 * header.centerX + g_clipTz;

    float v35 = v10 * m_frustumPlane[0].z + v9 * m_frustumPlane[0].y +
        v8 * m_frustumPlane[0].x;
    float v33 = v10 * m_frustumPlane[1].z + v9 * m_frustumPlane[1].y +
        v8 * m_frustumPlane[1].x;
    float v31 = v10 * m_frustumPlane[3].z + v9 * m_frustumPlane[3].y +
        v8 * m_frustumPlane[3].x;
    float v29 = v10 * m_frustumPlane[2].z + v9 * m_frustumPlane[2].y +
        v8 * m_frustumPlane[2].x;

    float radius = header.radius;
    if (!(v35 <= radius && v33 <= radius && v31 <= radius && v29 <= radius))
        return;

    if (-v35 < radius || -v33 < radius || -v31 < radius || -v29 < radius) {
        RenderClippedGeometry(geometryIndex, savedMeshIndex, flags);
        return;
    }

    int vertexCount = header.vertexCount;
    float projScale = m_projScale;
    float offX = m_screenOffsetX;
    float offY = m_screenOffsetY;

    for (int i = 0; i < vertexCount; ++i) {
        const ENGINE_MESH_VERTEX &src = vertexStart[i];
        ENGINE_SCREEN_VERTEX &dst = g_geometryVertexBuffer[i];

        float zClip = src.x * g_clipM20 + src.y * g_clipM21 +
            src.z * g_clipM22 + g_clipTz;
        float xyPart = src.x * g_clipM00 + src.y * g_clipM01;
        int alphaIndex = (int)(g_activeDepthAlphaScale * zClip);
        float invZ = g_invZScale / zClip;

        if (alphaIndex < 0)
            alphaIndex = 0;
        else if (alphaIndex > 0xFFFF)
            alphaIndex = 0xFFFF;

        byte alpha = g_alphaRamp[alphaIndex];

        dst.diffuse = src.diffuse;
        dst.specular = (src.specular & 0x00FFFFFF) | ((dword)alpha << 24);
        dst.tex0u = src.texU;
        dst.tex0v = src.texV;

        float zPart = src.z * g_clipM02 + g_clipTx;
        float yBase = src.x * g_clipM10 + g_clipTy;
        float yClip = src.y * g_clipM11 + yBase + src.z * g_clipM12;

        dst.invZ = invZ;
        dst.fog = flt_437404 * invZ;

        float proj = invZ * projScale;
        dst.screenX = (zPart + xyPart) * proj + offX;
        dst.screenY = offY - proj * yClip;
        dst.tex1u = src.texU * dword_4373F4;
        dst.tex1v = src.texV * dword_4373F4;
    }

    g_geometryCullFlag = header.flags & 1;
    if (g_geometryCullFlag)
        m_device->SetRenderState(22, 1);
    else
        m_device->SetRenderState(22, 3);

    for (int subIndex = 0; subIndex < header.submeshCount; ++subIndex) {
        ENGINE_SUBMESH &sub = header.submeshes[subIndex];
        G11_BindTexture(this, sub.textureIndex, subIndex);
        m_device->SetTextureStageState((dword)subIndex, 2, sub.arg2);
        m_device->SetTextureStageState((dword)subIndex, 3, sub.arg3);
        m_device->SetTextureStageState((dword)subIndex, 1, sub.arg1);
    }

    m_processedTriangles += (dword)header.triangleCount;
    m_device->DrawIndexedPrimitive(4, 0x2C4, g_geometryVertexBuffer,
        (dword)header.vertexCount, indexStart,
        (dword)(3 * header.triangleCount), 28);
    m_device->SetTextureStageState(1, 1, 1);
}

// ---------------------------------------------------------------------------
// 0x418770: transform and clip a complete geometry mesh, then submit the
// accumulated triangle batches.
// ---------------------------------------------------------------------------

void ENGINE::RenderClippedGeometry(int geometryIndex, int meshIndex, dword flags)
{
    (void)flags;
    ENGINE_MESH_VERTEX *vertexStart = 0;
    const word *indexStart = 0;
    ENGINE_GEOMETRY_DATA *geometry = G11_FindGeometry(&g_geometryCache,
        &vertexStart, &indexStart, geometryIndex, meshIndex);
    ENGINE_GEOMETRY_HEADER &header = geometry->header;

    if (header.vertexCount > 0) {
        for (int i = 0; i < header.vertexCount; ++i) {
            const ENGINE_MESH_VERTEX &src = vertexStart[i];
            ENGINE_TRANSFORMED_VERTEX &dst = g_transformedVertices[i];

            float xClip = g_clipM02 * src.z + g_clipM01 * src.y +
                g_clipM00 * src.x + g_clipTx;
            float yClip = g_clipM12 * src.z + g_clipM11 * src.y +
                g_clipM10 * src.x + g_clipTy;
            float zClip = g_clipM22 * src.z + g_clipM21 * src.y +
                g_clipM20 * src.x + g_clipTz;

            dst.clipX = xClip;
            dst.clipY = yClip;
            dst.clipZ = zClip;

            float ax = xClip * m_planeScaleA;
            float by = yClip * m_planeInvB;
            dst.clipFlags[0] = (byte)(ax > zClip);
            dst.clipFlags[1] = (byte)(-ax > zClip);
            dst.clipFlags[2] = (byte)(by > zClip);
            dst.clipFlags[3] = (byte)(by < -zClip);

            dst.diffuse = src.diffuse;
            dst.color = src.specular & 0x00FFFFFF;
            dst.texU = src.texU;
            dst.texV = src.texV;

            if (!(dst.clipFlags[0] || dst.clipFlags[1] ||
                  dst.clipFlags[2] || dst.clipFlags[3])) {
                float invZ = g_invZScale / zClip;
                dst.invZ = invZ;

                int alphaIndex = (int)(g_activeDepthAlphaScale * zClip);
                if (alphaIndex < 0)
                    alphaIndex = 0;
                else if (alphaIndex > 0xFFFF)
                    alphaIndex = 0xFFFF;
                dst.color |= (dword)g_alphaRamp[alphaIndex] << 24;

                dst.fog = flt_437404 * invZ;
                float proj = invZ * m_projScale;
                dst.screenX = proj * xClip + m_screenOffsetX;
                dst.screenY = m_screenOffsetY - proj * yClip;
            }
        }
    }

    m_device->SetRenderState(22, 1);

    int v83 = 0;
    for (int triIndex = 0; triIndex < header.triangleCount; ++triIndex) {
        if (v83 > 63) {
            for (int s = 0; s < header.submeshCount; ++s) {
                ENGINE_SUBMESH &sub = header.submeshes[s];
                G11_BindTexture(this, sub.textureIndex, s);
                m_device->SetTextureStageState((dword)s, 2, sub.arg2);
                m_device->SetTextureStageState((dword)s, 3, sub.arg3);
                m_device->SetTextureStageState((dword)s, 1, sub.arg1);
            }
            m_processedTriangles += (dword)(v83 / 3);
            m_device->DrawPrimitive(4, 0x2C4, g_clippedVertexBuffer,
                (dword)v83, 28);
            v83 = 0;
        }

        const word *tri = indexStart + triIndex * 3;
        int i0 = tri[0];
        int i1 = tri[1];
        int i2 = tri[2];
        ENGINE_TRANSFORMED_VERTEX &v0 = g_transformedVertices[i0];
        ENGINE_TRANSFORMED_VERTEX &v1 = g_transformedVertices[i1];
        ENGINE_TRANSFORMED_VERTEX &v2 = g_transformedVertices[i2];

        int c0 = v0.clipFlags[0] + v1.clipFlags[0] + v2.clipFlags[0];
        int c1 = v0.clipFlags[1] + v1.clipFlags[1] + v2.clipFlags[1];
        int c2 = v0.clipFlags[2] + v1.clipFlags[2] + v2.clipFlags[2];
        int c3 = v0.clipFlags[3] + v1.clipFlags[3] + v2.clipFlags[3];
        g_clipCounts.plane0 = (byte)c0;
        g_clipCounts.plane1 = (byte)c1;
        g_clipCounts.plane2 = (byte)c2;
        g_clipCounts.plane3 = (byte)c3;

        if (c0 == 3 || c1 == 3 || c2 == 3 || c3 == 3)
            continue;

        if (c0 + c1 + c2 + c3 == 0) {
            bool skipTriangle = false;
            if ((header.flags & 1) == 0) {
                float d1x = v1.screenX - v0.screenX;
                float d1y = v1.screenY - v0.screenY;
                float d2x = v2.screenX - v0.screenX;
                float d2y = v2.screenY - v0.screenY;
                if (d1y * d2x > d2y * d1x)
                    skipTriangle = true;
            }
            if (skipTriangle)
                continue;

            const ENGINE_TRANSFORMED_VERTEX *triVerts[3] = { &v0, &v1, &v2 };
            for (int k = 0; k < 3; ++k) {
                const ENGINE_TRANSFORMED_VERTEX &tv = *triVerts[k];
                ENGINE_SCREEN_VERTEX &out = g_clippedVertexBuffer[v83 + k];
                out.screenX = tv.screenX;
                out.screenY = tv.screenY;
                out.fog = tv.fog;
                out.invZ = tv.invZ;
                out.diffuse = tv.diffuse;
                out.specular = tv.color;
                out.tex0u = tv.texU;
                out.tex0v = tv.texV;
                out.tex1u = tv.texU * dword_4373F4;
                out.tex1v = tv.texV * dword_4373F4;
            }
            v83 += 3;
            continue;
        }

        const ENGINE_TRANSFORMED_VERTEX *triVerts[3] = { &v0, &v1, &v2 };
        for (int j = 0; j < 3; ++j) {
            const ENGINE_TRANSFORMED_VERTEX &tv = *triVerts[j];
            m_clipA[j] = tv.clipX;
            m_clipB[j] = tv.clipY;
            m_clipC[j] = tv.clipZ;
            m_clipU[j] = tv.texU;
            m_clipV[j] = tv.texV;
            m_clipColor0[j] = tv.diffuse;
            m_clipColor1[j] = tv.color;
        }

        bool keepTriangle = true;
        if ((header.flags & 1) == 0) {
            double dA1 = m_clipA[1] - m_clipA[0];
            double dA2 = m_clipA[2] - m_clipA[0];
            double dB1 = m_clipB[1] - m_clipB[0];
            double dB2 = m_clipB[2] - m_clipB[0];
            double dC1 = m_clipC[1] - m_clipC[0];
            double dC2 = m_clipC[2] - m_clipC[0];
            double det = (dA1 * dB2 - dA2 * dB1) * m_clipC[0] +
                (dC1 * dA2 - dC2 * dA1) * m_clipB[0] +
                (dC2 * dB1 - dC1 * dB2) * m_clipA[0];
            if (!(det < 0.0))
                keepTriangle = false;
        }
        if (!keepTriangle)
            continue;

        m_clipCount = 3;
        if (!ClipPolygon())
            continue;

        int clipN = m_clipCount;
        int kept = 3;
        int valid = 0;

        while (valid < 3) {
            ENGINE_SCREEN_VERTEX &out = g_clippedVertexBuffer[v83 + valid];
            double invZ = (double)g_invZScale / m_clipC[valid];
            out.invZ = (float)invZ;

            int alphaIndex = (int)(g_activeDepthAlphaScale * m_clipC[valid]);
            if (alphaIndex < 0)
                alphaIndex = 0;
            else if (alphaIndex > 0xFFFF)
                alphaIndex = 0xFFFF;
            byte alpha = g_alphaRamp[alphaIndex];

            out.tex1u = dword_4373F4 * m_clipU[valid];
            out.tex1v = dword_4373F4 * m_clipV[valid];
            out.tex0u = m_clipU[valid];
            out.tex0v = m_clipV[valid];
            out.diffuse = m_clipColor0[valid];
            out.specular = (m_clipColor1[valid] & 0x00FFFFFF) |
                ((dword)alpha << 24);

            double fog = flt_437404 * invZ;
            if (fog >= 1.0)
                fog = 1.0;
            out.fog = (float)fog;

            double proj = invZ * m_projScale;
            out.screenX = (float)(proj * m_clipA[valid] + m_screenOffsetX);
            out.screenY = (float)(m_screenOffsetY - proj * m_clipB[valid]);

            if (!(out.screenX < m_clipRight &&
                  out.screenX >= m_clipLeft &&
                  out.screenY < m_clipBottom &&
                  out.screenY >= m_clipTop))
                break;
            ++valid;
        }

        if (valid <= 1)
            continue;
        if (valid < 3)
            kept = 0;

        for (int k = 3; k < clipN; ++k) {
            int dstIdx = v83 + kept;
            g_clippedVertexBuffer[dstIdx] = g_clippedVertexBuffer[v83];
            g_clippedVertexBuffer[dstIdx + 1] =
                g_clippedVertexBuffer[dstIdx - 1];

            ENGINE_SCREEN_VERTEX &out = g_clippedVertexBuffer[dstIdx + 2];
            double invZ = (double)g_invZScale / m_clipC[k];
            out.invZ = (float)invZ;

            int alphaIndex = (int)(g_activeDepthAlphaScale * m_clipC[k]);
            if (alphaIndex < 0)
                alphaIndex = 0;
            else if (alphaIndex > 0xFFFF)
                alphaIndex = 0xFFFF;
            byte alpha = g_alphaRamp[alphaIndex];

            out.tex0u = m_clipU[k];
            out.tex0v = m_clipV[k];
            out.diffuse = m_clipColor0[k];
            out.specular = (m_clipColor1[k] & 0x00FFFFFF) |
                ((dword)alpha << 24);
            out.tex1u = dword_4373F4 * m_clipU[k];
            out.tex1v = dword_4373F4 * m_clipV[k];

            double fog = flt_437404 * invZ;
            if (fog >= 1.0)
                fog = 1.0;
            out.fog = (float)fog;

            double proj = invZ * m_projScale;
            out.screenX = (float)(proj * m_clipA[k] + m_screenOffsetX);
            out.screenY = (float)(m_screenOffsetY - proj * m_clipB[k]);

            if (out.screenX < m_clipRight &&
                out.screenX >= m_clipLeft &&
                out.screenY < m_clipBottom &&
                out.screenY >= m_clipTop)
                kept += 3;
        }

        v83 += kept;
    }

    if (v83 != 0) {
        for (int s = 0; s < header.submeshCount; ++s) {
            ENGINE_SUBMESH &sub = header.submeshes[s];
            G11_BindTexture(this, sub.textureIndex, s);
            m_device->SetTextureStageState((dword)s, 2, sub.arg2);
            m_device->SetTextureStageState((dword)s, 3, sub.arg3);
            m_device->SetTextureStageState((dword)s, 1, sub.arg1);
        }
        m_processedTriangles += (dword)(v83 / 3);
        m_device->DrawPrimitive(4, 0x2C4, g_clippedVertexBuffer,
            (dword)v83, 28);
    }

    m_device->SetTextureStageState(1, 1, 1);
}

// ---------------------------------------------------------------------------
// 0x4191A0: clip the current clip-space polygon against the four frustum
// planes.  The four plane counts are maintained in g_clipCounts.
// ---------------------------------------------------------------------------

int ENGINE::ClipPolygon()
{
    if (g_clipCounts.plane2 != 0 && m_clipCount > 0) {
        if (!ClipAgainstPlane(this, 2))
            return 0;
    }

    m_planeScaleB = -m_planeScaleB;

    if (g_clipCounts.plane3 != 0 && m_clipCount > 0) {
        if (!ClipAgainstPlane(this, 3))
            return 0;
    }

    m_planeScaleB = -m_planeScaleB;

    int n = m_clipCount;
    int count = 0;
    if (n > 0) {
        for (int i = 0; i < n; ++i) {
            if (m_planeScaleA * m_clipA[i] > m_clipC[i])
                ++count;
        }
    }
    g_clipCounts.plane0 = (byte)count;
    if (count == n)
        return 0;
    if (count != 0) {
        if (!ClipAgainstPlane(this, 0))
            return 0;
    }

    n = m_clipCount;
    count = 0;
    if (n > 0) {
        for (int i = 0; i < n; ++i) {
            if (-(m_planeScaleA * m_clipA[i]) > m_clipC[i])
                ++count;
        }
    }
    g_clipCounts.plane1 = (byte)count;
    if (count == n)
        return 0;

    m_planeScaleA = -m_planeScaleA;
    if (count != 0) {
        if (!ClipAgainstPlane(this, 1))
            return 0;
    }
    m_planeScaleA = -m_planeScaleA;
    return 1;
}
