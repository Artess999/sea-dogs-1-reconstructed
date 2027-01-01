#include <windows.h>
#include <d3d.h>
#include "service.h"
#include "g_view.h"
#include <math.h>
#include <string.h>
#include "g12_math.h"
#include "g07_geometry.h"

extern const float g_f_zero = 0.0f;
extern const double g_d_zero = 0.0;
extern const double g_d_one = 1.0;
extern const float g_f_half = 0.5f;
extern const float g_f_depthMask = 0.99998999f;
extern const double g_d_alphaRampScale = 256.0;
extern const float g_f_minTriangleArea = 48000.0f;
extern const float g_f_areaLimit = 960000.0f;
extern const float g_f_neg255 = -255.0f;

float g_invZScale = 1.0f;
byte *g_alphaRamp = 0;
float g_projScaleCached = 0.0f;
float g_planeScaleACached = 0.0f;
float g_planeScaleBCached = 0.0f;
float g_activeDepthAlphaScale = 0.0f;
float g_clipTz = 0.0f;
float g_clipTx = 0.0f;
float g_clipTy = 0.0f;
float g_clipM01 = 0.0f;
float g_clipM00 = 0.0f;
float g_clipM02 = 0.0f;
float g_clipM11 = 0.0f;
float g_clipM10 = 0.0f;
float g_clipM12 = 0.0f;
float g_clipM21 = 0.0f;
float g_clipM20 = 0.0f;
float g_clipM22 = 0.0f;
float g_screenCenterX = 0.0f;
float g_screenCenterY = 0.0f;
ENGINE_CLIP_COUNTS g_clipCounts;
float g_clipScaleB = 0.0f;
ENGINE_TRANSFORMED_VERTEX g_transformedVertices[ENGINE_TRANSFORMED_VERTEX_CAPACITY];
ENGINE_TL_VERTEX g_screenVertices[ENGINE_SCREEN_VERTEX_CAPACITY];

static __inline CVECTOR CrossProduct(const CVECTOR &lhs, const CVECTOR &rhs)
{
    CVECTOR crossProduct;
    crossProduct.x = (lhs.y * rhs.z) - lhs.z * rhs.y;
    crossProduct.y = (lhs.z * rhs.x - lhs.x * rhs.z);
    crossProduct.z = ((lhs.x * rhs.y) - (lhs.y * rhs.x));
    return crossProduct;
}

void ENGINE::SetupCamera(float posX, float posY, float posZ, float angleX, float angleY, float angleZ)
{
    m_cameraX = posX;
    m_cameraY = posY;
    m_cameraZ = posZ;
    m_angleX = angleX;
    m_angleY = angleY;
    m_angleZ = angleZ;
    m_cosY = cos(angleY);
    float sinY = sin(angleY);
    m_sinY = sinY;
    float cosX = cos(angleX);
    m_cosX = cosX;
    float sinX = sin(angleX);
    m_sinX = sinX;
    m_cosZ = cos(angleZ);
    m_sinZ = sin(angleZ);

    float sinZSinX = m_sinZ * m_sinX;
    float view0Term = m_sinY * sinZSinX;
    m_camMatrix[0] = view0Term + m_cosZ * m_cosY;
    m_camMatrix[1] = m_sinZ * m_cosX;
    m_camMatrix[2] = m_cosY * sinZSinX - m_cosZ * m_sinY;
    float cosZSinX = m_cosZ * m_sinX;
    m_camMatrix[3] = m_sinY * cosZSinX - m_sinZ * m_cosY;
    m_camMatrix[4] = m_cosZ * m_cosX;
    float view5Term = m_cosY * cosZSinX;
    m_camMatrix[5] = view5Term + m_sinZ * m_sinY;
    m_camMatrix[6] = m_cosX * m_sinY;
    m_camMatrix[7] = -sinX;
    m_camMatrix[8] = m_cosX * m_cosY;

    float negY = -angleY;
    m_cosNegY = cos(negY);
    m_sinNegY = sin(negY);
    float negX = -angleX;
    m_cosNegX = cos(negX);
    m_sinNegX = sin(negX);
    float negZ = -angleZ;
    m_cosNegZ = cos(negZ);
    m_sinNegZ = sin(negZ);

    CVECTOR frustumCornerA(-m_projInvTan, -m_planeScaleB, 1.0f);
    CVECTOR frustumCornerB(-m_projInvTan, m_planeScaleB, 1.0f);

    {
        CVECTOR plane = CrossProduct(frustumCornerA, frustumCornerB);
        float lengthSq = plane.x * plane.x;
        lengthSq += plane.z * plane.z;
        lengthSq += plane.y * plane.y;
        float length = (float)sqrt(lengthSq);
        GeometryVec3 planeNormal;
        memcpy(&m_frustumPlane[0], planeNormal.Set(plane.x / length, plane.y / length, plane.z / length),
               sizeof(m_frustumPlane[0]));
    }
    {
        frustumCornerA = CVECTOR(m_projInvTan, m_planeScaleB, 1.0f);
        CVECTOR plane = CrossProduct(frustumCornerB, frustumCornerA);
        float lengthSq = plane.x * plane.x;
        lengthSq += plane.z * plane.z;
        lengthSq += plane.y * plane.y;
        float length = (float)sqrt(lengthSq);
        GeometryVec3 planeNormal;
        memcpy(&m_frustumPlane[3], planeNormal.Set(plane.x / length, plane.y / length, plane.z / length),
               sizeof(m_frustumPlane[3]));
    }
    {
        frustumCornerB = CVECTOR(m_projInvTan, -m_planeScaleB, 1.0f);
        CVECTOR plane = CrossProduct(frustumCornerA, frustumCornerB);
        float length = (float)sqrt(plane.x * plane.x + plane.z * plane.z + plane.y * plane.y);
        GeometryVec3 planeNormal;
        memcpy(&m_frustumPlane[1], planeNormal.Set(plane.x / length, plane.y / length, plane.z / length),
               sizeof(m_frustumPlane[1]));
    }
    {
        frustumCornerA = CVECTOR(-m_projInvTan, -m_planeScaleB, 1.0f);
        CVECTOR plane = CrossProduct(frustumCornerB, frustumCornerA);
        float length = (float)sqrt(GeometryLengthSquared(&plane.x));
        GeometryVec3 planeNormal;
        memcpy(&m_frustumPlane[2], planeNormal.Set(plane.x / length, plane.y / length, plane.z / length),
               sizeof(m_frustumPlane[2]));
    }
}

void ENGINE::UpdateCamera(float posX, float posY, float posZ, float angleX, float angleY, float angleZ)
{
    float cosY = cos(angleY);
    float sinY = sin(angleY);
    float cosX = cos(angleX);
    float sinX = sin(angleX);
    float cosZ = cos(angleZ);
    float sinZ = sin(angleZ);

    float sinZSinX = sinZ * sinX;
    float r00 = sinZSinX * sinY + cosZ * cosY;
    m_orient[0] = r00;
    float r10 = cosZ * sinX;
    float r01 = r10 * sinY - sinZ * cosY;
    m_orient[1] = r01;
    float r11 = cosX * sinY;
    m_orient[2] = r11;
    float r12 = sinZ * cosX;
    m_orient[3] = r12;
    float r22 = cosZ * cosX;
    m_orient[4] = r22;
    float r21 = -sinX;
    m_orient[5] = r21;
    float r02 = sinZSinX * cosY - cosZ * sinY;
    m_orient[6] = r02;
    float r13 = r10 * cosY + sinZ * sinY;
    m_orient[7] = r13;
    float r23 = cosY * cosX;
    m_orient[8] = r23;

    float dx = posX - m_cameraX;
    float dy = posY - m_cameraY;
    float dz = posZ - m_cameraZ;

    float c00 = r00 * m_camMatrix[0];
    c00 += r12 * m_camMatrix[1] + r02 * m_camMatrix[2];
    m_cameraRotation[0][0] = c00;
    float c01 = r01 * m_camMatrix[0];
    c01 += r22 * m_camMatrix[1] + r13 * m_camMatrix[2];
    m_cameraRotation[0][1] = c01;
    float c02 = r11 * m_camMatrix[0];
    c02 += r21 * m_camMatrix[1] + r23 * m_camMatrix[2];
    m_cameraRotation[0][2] = c02;
    float c03 = dy * m_camMatrix[1];
    c03 += dx * m_camMatrix[0];
    c03 += dz * m_camMatrix[2];
    m_cameraPosition[0] = c03;

    float c10 = r12 * m_camMatrix[4];
    c10 += r02 * m_camMatrix[5] + r00 * m_camMatrix[3];
    m_cameraRotation[1][0] = c10;
    float c11 = r22 * m_camMatrix[4];
    c11 += r13 * m_camMatrix[5] + r01 * m_camMatrix[3];
    m_cameraRotation[1][1] = c11;
    float c12 = r21 * m_camMatrix[4];
    c12 += r23 * m_camMatrix[5] + r11 * m_camMatrix[3];
    m_cameraRotation[1][2] = c12;
    float c13 = dy * m_camMatrix[4];
    c13 += dz * m_camMatrix[5];
    c13 += dx * m_camMatrix[3];
    m_cameraPosition[1] = c13;

    float c20 = r02 * m_camMatrix[8] + r00 * m_camMatrix[6];
    c20 += r12 * m_camMatrix[7];
    m_cameraRotation[2][0] = c20;
    float c21 = r13 * m_camMatrix[8] + r01 * m_camMatrix[6];
    c21 += r22 * m_camMatrix[7];
    m_cameraRotation[2][1] = c21;
    float c22 = r23 * m_camMatrix[8];
    c22 += r11 * m_camMatrix[6];
    c22 += r21 * m_camMatrix[7];
    m_cameraRotation[2][2] = c22;
    float c23 = dz * m_camMatrix[8] + dx * m_camMatrix[6];
    c23 += dy * m_camMatrix[7];
    m_cameraPosition[2] = c23;
    g_clipM00 = c00;
    g_clipM20 = c20;
    g_clipM21 = c21;
    g_clipM01 = c01;
    g_clipM02 = c02;
    g_clipTx = c03;
    g_clipM10 = c10;
    g_clipM11 = c11;
    g_clipM12 = c12;
    g_clipTy = c13;
    g_clipM22 = c22;
    g_clipTz = c23;
    g_projScaleCached = m_projScale;
    g_screenCenterX = m_centerX;
    g_screenCenterY = m_centerY;
    g_planeScaleACached = m_tanHalfFov;
    g_planeScaleBCached = m_planeScaleB;
}

void ENGINE::ApplyCamera(float posX, float posY, float posZ, float angleX, float angleY, float angleZ,
                         GAME_MATRIX *matrix, int useMatrix)
{
    float cosY = cos(angleY);
    float sinY = sin(angleY);
    float cosX = cos(angleX);
    float sinX = sin(angleX);
    float cosZ = cos(angleZ);
    float sinZ = sin(angleZ);

    float sinZSinX = sinZ * sinX;
    float r00 = sinZSinX * sinY + cosZ * cosY;
    m_orient[0] = r00;
    float r10 = sinZ * cosX;
    m_orient[1] = r10;
    float r02 = sinZSinX * cosY - cosZ * sinY;
    m_orient[2] = r02;
    float cosZSinX = cosZ * sinX;
    float r01 = cosZSinX * sinY - sinZ * cosY;
    m_orient[3] = r01;
    float r11 = cosZ * cosX;
    m_orient[4] = r11;
    float r13 = cosZSinX * cosY + sinZ * sinY;
    m_orient[5] = r13;
    float r20 = sinY * cosX;
    m_orient[6] = r20;
    float r21 = -sinX;
    m_orient[7] = r21;
    float r23 = cosY * cosX;
    m_orient[8] = r23;

    if (useMatrix)
    {
        m_orient[0] = r00;
        m_orient[1] = r01;
        m_orient[2] = r20;
        m_orient[3] = r10;
        m_orient[4] = r11;
        m_orient[5] = r21;
        m_orient[6] = r02;
        m_orient[7] = r13;
        m_orient[8] = r23;

        matrix->m4[0][0] = r00;
        matrix->m4[1][0] = r01;
        matrix->m4[2][0] = r20;
        matrix->m4[0][1] = r10;
        matrix->m4[1][1] = r11;
        matrix->m4[2][1] = r21;
        matrix->m4[2][2] = r23;
        matrix->m4[0][2] = r02;
        matrix->m4[3][0] = posX;
        matrix->m4[1][2] = r13;
        matrix->m4[3][1] = posY;
        matrix->m4[3][2] = posZ;
        matrix->m4[0][3] = 0.0f;
        matrix->m4[1][3] = 0.0f;
        matrix->m4[2][3] = 0.0f;
        matrix->m4[3][3] = 1.0f;
    }
    else
    {
        m_orient[0] = matrix->m4[0][0];
        m_orient[1] = matrix->m4[1][0];
        m_orient[2] = matrix->m4[2][0];
        m_orient[3] = matrix->m4[0][1];
        m_orient[4] = matrix->m4[1][1];
        m_orient[5] = matrix->m4[2][1];
        posX = matrix->m4[3][0];
        m_orient[6] = matrix->m4[0][2];
        m_orient[7] = matrix->m4[1][2];
        m_orient[8] = matrix->m4[2][2];
        posY = matrix->m4[3][1];
        posZ = matrix->m4[3][2];
    }

    float dx = posX - m_cameraX;
    float dy = posY - m_cameraY;
    float dz = posZ - m_cameraZ;

    float c00 = m_camMatrix[2] * m_orient[6];
    c00 += m_orient[0] * m_camMatrix[0];
    c00 += m_camMatrix[1] * m_orient[3];
    m_cameraRotation[0][0] = c00;
    float c01 = m_camMatrix[1] * m_orient[4];
    c01 += m_orient[7] * m_camMatrix[2];
    c01 += m_orient[1] * m_camMatrix[0];
    m_cameraRotation[0][1] = c01;
    float c02 = m_orient[2] * m_camMatrix[0];
    c02 += m_orient[8] * m_camMatrix[2];
    c02 += m_camMatrix[1] * m_orient[5];
    m_cameraRotation[0][2] = c02;
    float c03 = dy * m_camMatrix[1];
    c03 += dz * m_camMatrix[2];
    c03 += dx * m_camMatrix[0];
    m_cameraPosition[0] = c03;

    float c10 = m_orient[0] * m_camMatrix[3] + m_camMatrix[5] * m_orient[6] + m_camMatrix[4] * m_orient[3];
    m_cameraRotation[1][0] = c10;
    float c11 = m_camMatrix[4] * m_orient[4] + m_orient[7] * m_camMatrix[5] + m_camMatrix[3] * m_orient[1];
    m_cameraRotation[1][1] = c11;
    float c12 = m_orient[2] * m_camMatrix[3] + m_camMatrix[5] * m_orient[8] + m_camMatrix[4] * m_orient[5];
    m_cameraRotation[1][2] = c12;
    float c13 = dy * m_camMatrix[4] + dz * m_camMatrix[5] + dx * m_camMatrix[3];
    m_cameraPosition[1] = c13;

    float c20 = m_camMatrix[8] * m_orient[6] + m_camMatrix[6] * m_orient[0] + m_orient[3] * m_camMatrix[7];
    m_cameraRotation[2][0] = c20;
    float c21 = m_camMatrix[6] * m_orient[1] + m_camMatrix[8] * m_orient[7] + m_camMatrix[7] * m_orient[4];
    m_cameraRotation[2][1] = c21;
    float c22 = m_camMatrix[8] * m_orient[8] + m_orient[5] * m_camMatrix[7] + m_camMatrix[6] * m_orient[2];
    m_cameraRotation[2][2] = c22;
    float c23 = dz * m_camMatrix[8] + dx * m_camMatrix[6] + dy * m_camMatrix[7];
    m_cameraPosition[2] = c23;

    g_clipM00 = c00;
    g_clipM01 = c01;
    g_clipM02 = c02;
    g_clipTx = c03;
    g_clipM10 = c10;
    g_clipM11 = c11;
    g_clipM12 = c12;
    g_clipTy = c13;
    g_clipM20 = c20;
    g_clipM21 = c21;
    g_clipM22 = c22;
    g_clipTz = c23;
    g_projScaleCached = m_projScale;
    g_screenCenterX = m_centerX;
    g_screenCenterY = m_centerY;
    g_planeScaleACached = m_tanHalfFov;
    g_planeScaleBCached = m_planeScaleB;
}

static __inline dword LerpColor(dword cur, dword prev, double blend)
{
    int alpha = (int)(((int)(prev >> 24) - (int)(cur >> 24)) * blend + (int)(cur >> 24));
    int green = (int)(((int)(prev & 0xFF00) - (int)(cur & 0xFF00)) * blend + (int)(cur & 0xFF00));
    int blue = (int)(((int)(prev & 0xFF) - (int)(cur & 0xFF)) * blend + (int)(cur & 0xFF));
    int red = (int)(((int)(prev & 0xFF0000) - (int)(cur & 0xFF0000)) * blend + (int)(cur & 0xFF0000));
    return ((dword)alpha << 24) | ((dword)red & 0xFF0000) | ((dword)green & 0xFF00) | ((dword)blue & 0xFF);
}

int ENGINE::ClipPolygonVertices(ENGINE_TL_VERTEX *verts, const float *plane, float distance, int vertexCount)
{
    int negativeCount = 0;
    for (int i = 0; i < vertexCount; ++i)
    {
        float vertexDistance = verts[i].x * plane[0] + verts[i].z * plane[2] + plane[1] * verts[i].y - distance;
        if (vertexDistance < g_d_zero)
            ++negativeCount;
    }
    if (negativeCount == vertexCount || negativeCount == 0)
        return negativeCount;

    int firstIndex = 0;
    float curDist;
    float prevDist;
    int prevIndex;
    if (vertexCount > 0)
    {
        for (;;)
        {
            if (firstIndex >= vertexCount)
                return vertexCount;
            curDist = verts[firstIndex].x * plane[0] + verts[firstIndex].z * plane[2] + plane[1] * verts[firstIndex].y
                      - distance;
            if (curDist > g_d_zero)
            {
                prevIndex = firstIndex - 1;
                if (firstIndex < 1)
                    prevIndex = vertexCount - 1;
                prevDist = verts[prevIndex].x * plane[0] + verts[prevIndex].z * plane[2] + plane[1] * verts[prevIndex].y
                           - distance;
                if (prevDist <= g_d_zero)
                    break;
            }
            ++firstIndex;
        }

        double blend = curDist / (curDist - prevDist);
        ENGINE_TL_VERTEX intersectionA;
        intersectionA.x = (verts[prevIndex].x - verts[firstIndex].x) * blend + verts[firstIndex].x;
        intersectionA.y = (verts[prevIndex].y - verts[firstIndex].y) * blend + verts[firstIndex].y;
        intersectionA.z = (verts[prevIndex].z - verts[firstIndex].z) * blend + verts[firstIndex].z;
        intersectionA.u = (verts[prevIndex].u - verts[firstIndex].u) * blend + verts[firstIndex].u;
        intersectionA.v = (verts[prevIndex].v - verts[firstIndex].v) * blend + verts[firstIndex].v;
        intersectionA.color0 = LerpColor(verts[firstIndex].color0, verts[prevIndex].color0, blend);
        intersectionA.color1 = LerpColor(verts[firstIndex].color1, verts[prevIndex].color1, blend);
        intersectionA.rhw = 0.5f;

        int next = firstIndex + 1;
        if (next >= vertexCount)
            next = 0;
        float nextDist = verts[next].x * plane[0] + verts[next].z * plane[2] + plane[1] * verts[next].y - distance;

        if (nextDist <= g_d_zero)
        {
            if (vertexCount > next)
            {
                for (int destIndex = vertexCount; destIndex > next; --destIndex)
                    verts[destIndex] = verts[destIndex - 1];
            }
            if (firstIndex > next)
                firstIndex = firstIndex + 1;
            ++vertexCount;
        }
        else
        {
            for (int j = vertexCount - 1;;)
            {
                int removed = next;
                ++next;
                if (next >= vertexCount)
                    next = 0;
                nextDist = verts[next].x * plane[0] + verts[next].z * plane[2] + plane[1] * verts[next].y - distance;
                if (nextDist <= g_f_zero)
                    break;
                if (removed < j)
                {
                    for (int destIndex = removed; destIndex < j; ++destIndex)
                        verts[destIndex] = verts[destIndex + 1];
                }
                --vertexCount;
                --j;
                if (removed < firstIndex)
                    --firstIndex;
                if (removed < next)
                    --next;
            }
        }

        int secondPrevIndex = next - 1;
        if (secondPrevIndex < 0)
            secondPrevIndex = vertexCount - 1;
        float nextDistance = verts[next].x * plane[0] + verts[next].z * plane[2] + verts[next].y * plane[1] - distance;
        float secondPrevDistance = verts[secondPrevIndex].x * plane[0] + verts[secondPrevIndex].z * plane[2]
                                   + verts[secondPrevIndex].y * plane[1] - distance;
        double blend2 = nextDistance / (nextDistance - secondPrevDistance);
        ENGINE_TL_VERTEX intersectionB;
        intersectionB.x = (verts[secondPrevIndex].x - verts[next].x) * blend2 + verts[next].x;
        intersectionB.y = (verts[secondPrevIndex].y - verts[next].y) * blend2 + verts[next].y;
        intersectionB.z = (verts[secondPrevIndex].z - verts[next].z) * blend2 + verts[next].z;
        intersectionB.u = (verts[secondPrevIndex].u - verts[next].u) * blend2 + verts[next].u;
        intersectionB.v = (verts[secondPrevIndex].v - verts[next].v) * blend2 + verts[next].v;
        intersectionB.color0 = LerpColor(verts[next].color0, verts[secondPrevIndex].color0, blend2);
        intersectionB.color1 = LerpColor(verts[next].color1, verts[secondPrevIndex].color1, blend2);
        intersectionB.rhw = 0.5f;

        verts[firstIndex] = intersectionA;
        int secondIndex = firstIndex + 1;
        if (secondIndex >= vertexCount)
            secondIndex = 0;
        verts[secondIndex] = intersectionB;
    }
    return vertexCount;
}

void ENGINE::DrawClippedPolygon(int textureId, const ENGINE_TL_VERTEX *verts, int mode)
{
    int i;
    m_device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(RENDER_STATE_CULLMODE), RENDER_CULL_NONE);
    g_clipCounts.plane0 = 0;
    g_clipCounts.plane1 = 0;
    g_clipCounts.plane2 = 0;
    g_clipCounts.plane3 = 0;
    m_clipCount = 3;

    for (i = 0; i < 3; ++i)
    {
        const ENGINE_TL_VERTEX *vertex = &verts[i];
        float dx = vertex->x - m_cameraX;
        float dy = vertex->y - m_cameraY;
        float dz = vertex->z - m_cameraZ;
        m_clipA[i] = dx * m_camMatrix[0] + dz * m_camMatrix[2] + dy * m_camMatrix[1];
        m_clipB[i] = dx * m_camMatrix[3] + dz * m_camMatrix[5] + dy * m_camMatrix[4];
        double clipZ = dx * m_camMatrix[6];
        clipZ += dz * m_camMatrix[8];
        clipZ += dy * m_camMatrix[7];
        m_clipC[i] = clipZ;

        double clipXLimit = m_tanHalfFov * m_clipA[i];
        if (m_clipC[i] < clipXLimit)
            ++g_clipCounts.plane0;
        if (m_clipC[i] < -clipXLimit)
            ++g_clipCounts.plane1;
        double aspectClipZ = m_clipC[i] * m_planeScaleB;
        if (aspectClipZ < m_clipB[i])
            ++g_clipCounts.plane2;
        if (-aspectClipZ > m_clipB[i])
            ++g_clipCounts.plane3;

        m_clipU[i] = vertex->u;
        m_clipV[i] = vertex->v;
        m_clipColor0[i] = vertex->color0;
        dword secondaryColor = vertex->color1;
        m_clipColor1[i] = secondaryColor;

        if (mode == 1)
        {
            double scaledZ = m_clipC[i];
            int alphaIndex = (int)(scaledZ * g_d_alphaRampScale);
            if (alphaIndex < 0)
                alphaIndex = 0;
            else if (alphaIndex > 0xFFFF)
                alphaIndex = 0xFFFF;
            m_clipColor1[i] = secondaryColor | ((dword)g_alphaRamp[alphaIndex] << 24);
        }
    }

    int result = m_clipCount;
    if (g_clipCounts.plane0 != result && g_clipCounts.plane1 != result && g_clipCounts.plane2 != result
        && g_clipCounts.plane3 != result)
    {
        int allZero = (g_clipCounts.plane0 == 0 && g_clipCounts.plane1 == 0 && g_clipCounts.plane2 == 0
                       && g_clipCounts.plane3 == 0);
        if (!allZero)
        {
            if (!ViewAs<ENGINE>(this)->ClipPolygon())
                return;
        }

        int inserted = 0;
        int rejectCount = 0;
        for (i = 0; i < m_clipCount; ++i)
        {
            if (m_clipCount > 3 && i >= 3)
            {
                int base = i + inserted;
                g_screenVertices[base] = g_screenVertices[0];
                g_screenVertices[base + 1] = g_screenVertices[base - 1];
                float invZ = (float)(g_d_one / m_clipC[i]);
                g_screenVertices[base + 2].x = (float)(m_projScale * m_clipA[i] * invZ + m_centerX);
                g_screenVertices[base + 2].y = (float)(m_centerY - m_projScale * m_clipB[i] * invZ);
                g_screenVertices[base + 2].z = (float)(g_depthFogScale / m_clipC[i]);
                g_screenVertices[base + 2].rhw = (float)invZ;
                g_screenVertices[base + 2].u = m_clipU[i];
                g_screenVertices[base + 2].v = m_clipV[i];
                g_screenVertices[base + 2].color0 = m_clipColor0[i];
                g_screenVertices[base + 2].color1 = m_clipColor1[i];
                if (g_screenVertices[base + 2].x >= m_clipRight || g_screenVertices[base + 2].x < m_clipLeft
                    || g_screenVertices[base + 2].y >= m_clipBottom || g_screenVertices[base + 2].y < m_clipTop)
                {
                    ++rejectCount;
                }
                inserted += 2;
            }
            else
            {
                float invZ = (float)(g_d_one / m_clipC[i]);
                g_screenVertices[i].x = (float)(m_projScale * m_clipA[i] * invZ + m_centerX);
                g_screenVertices[i].y = (float)(m_centerY - m_projScale * m_clipB[i] * invZ);
                g_screenVertices[i].z = (float)(g_depthFogScale / m_clipC[i]);
                g_screenVertices[i].rhw = (float)invZ;
                g_screenVertices[i].u = m_clipU[i];
                g_screenVertices[i].v = m_clipV[i];
                g_screenVertices[i].color0 = m_clipColor0[i];
                g_screenVertices[i].color1 = m_clipColor1[i];
                if (g_screenVertices[i].x >= m_clipRight || g_screenVertices[i].x < m_clipLeft
                    || g_screenVertices[i].y >= m_clipBottom || g_screenVertices[i].y < m_clipTop)
                {
                    ++rejectCount;
                }
            }
        }
        if (rejectCount != 0)
            return;
        int drawCount = 3 * m_clipCount - 6;
        m_processedTriangles += drawCount / 3;
        ViewAs<ENGINE>(this)->BindTexture(textureId, 0);
        m_device->DrawPrimitive(static_cast<D3DPRIMITIVETYPE>(4), 452, g_screenVertices, drawCount, 28);
    }
}

void ENGINE::DrawGridSprite(float x, float y, float z, float size, int layer, float alpha, int columns, int rows,
                            int frame)
{
    int cell = frame % (rows * columns);
    float invColumns = 1.0f / columns;
    int sheet = frame / (rows * columns);
    float invRows = 1.0f / rows;
    layer += sheet;
    float texU0 = (float)(cell % columns) * invColumns;
    float texV0 = (float)(cell / columns) * invRows;
    float texU1 = texU0 + invColumns;
    float texV1 = texV0 + invRows;

    m_device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(RENDER_STATE_CULLMODE), RENDER_CULL_NONE);

    float dz = z - m_cameraZ;
    float dy = y - m_cameraY;
    float dx = x - m_cameraX;
    float tx = dx * m_camMatrix[0] + dy * m_camMatrix[1] + dz * m_camMatrix[2];
    float ty = dx * m_camMatrix[3] + dy * m_camMatrix[4] + dz * m_camMatrix[5];
    float tz = dx * m_camMatrix[6] + dy * m_camMatrix[7] + dz * m_camMatrix[8];
    if (tz < g_f_zero)
        return;

    float halfWidth = size;
    halfWidth *= m_projScale;
    halfWidth *= g_f_half;
    halfWidth /= tz;
    g_screenVertices[0].u = texU0;
    g_screenVertices[0].v = texV0;
    g_screenVertices[0].x = tx * m_projScale / tz + m_centerX - halfWidth;
    g_screenVertices[0].y = m_centerY - ty * m_projScale / tz - halfWidth;
    g_screenVertices[0].z = g_depthFogScale / tz;
    g_screenVertices[0].rhw = 1.0f / tz;
    float scaledAlpha = alpha;
    scaledAlpha *= g_f_neg255;
    g_screenVertices[0].color0 = (dword)0xFFFFFF - (TruncToDword(scaledAlpha) << 24);
    g_screenVertices[0].color1 = 0xFF000000;

    g_screenVertices[2] = g_screenVertices[0];
    g_screenVertices[2].x = tx * m_projScale / tz + m_centerX + halfWidth;
    g_screenVertices[2].y = m_centerY - ty * m_projScale / tz + halfWidth;
    g_screenVertices[2].u = texU1;
    g_screenVertices[2].v = texV1;

    if ((float)m_screenWidth > g_screenVertices[0].x && g_screenVertices[2].x >= g_f_zero
        && g_screenVertices[0].y < m_clipBottom && g_screenVertices[2].y >= m_clipTop)
    {
        if (g_screenVertices[0].x < m_clipLeft)
        {
            float newX = m_clipLeft;
            newX += g_f_half;
            float newU = newX - g_screenVertices[0].x;
            newU *= invColumns;
            newU *= g_f_half;
            newU /= halfWidth;
            newU += texU0;
            g_screenVertices[0].u = newU;
            g_screenVertices[0].x = newX;
        }
        if (g_screenVertices[0].y < m_clipTop)
        {
            float newY = m_clipTop;
            newY += g_f_half;
            float newV = newY - g_screenVertices[0].y;
            newV *= invRows;
            newV *= g_f_half;
            newV /= halfWidth;
            newV += texV0;
            g_screenVertices[0].v = newV;
            g_screenVertices[0].y = newY;
        }

        for (int i = 1; i < 6; ++i)
        {
            if (i != 2)
                g_screenVertices[i] = g_screenVertices[0];
        }

        if (g_screenVertices[2].x > m_clipRight)
        {
            float newU = g_screenVertices[2].x - m_clipRight;
            newU += g_f_half;
            newU *= invColumns;
            newU *= g_f_half;
            newU /= halfWidth;
            g_screenVertices[2].u = texU1 - newU;
            g_screenVertices[2].x = m_clipRight - g_f_half;
        }
        if (g_screenVertices[2].y > m_clipBottom)
        {
            float newV = g_screenVertices[2].y - m_clipBottom;
            newV += g_f_half;
            newV *= invRows;
            newV *= g_f_half;
            newV /= halfWidth;
            g_screenVertices[2].v = texV1 - newV;
            g_screenVertices[2].y = m_clipBottom - g_f_half;
        }

        g_screenVertices[1].x = g_screenVertices[2].x;
        g_screenVertices[1].u = g_screenVertices[2].u;
        g_screenVertices[4] = g_screenVertices[2];
        g_screenVertices[5].y = g_screenVertices[2].y;
        g_screenVertices[5].v = g_screenVertices[2].v;

        float area =
            (g_screenVertices[2].y - g_screenVertices[0].y) * (g_screenVertices[2].x - g_screenVertices[0].x)
            - (g_screenVertices[1].y - g_screenVertices[0].y) * (g_screenVertices[2].x - g_screenVertices[0].x);
        if (g_accumulatedArea < g_f_areaLimit)
        {
            m_processedTriangles += 2;
            ViewAs<ENGINE>(this)->BindTexture(layer, 0);
            m_device->DrawPrimitive(static_cast<D3DPRIMITIVETYPE>(4), 452, g_screenVertices, 6, 28);
            g_accumulatedArea += area;
        }
        else if (area < g_f_minTriangleArea)
        {
            m_processedTriangles += 2;
            ViewAs<ENGINE>(this)->BindTexture(layer, 0);
            m_device->DrawPrimitive(static_cast<D3DPRIMITIVETYPE>(4), 452, g_screenVertices, 6, 28);
            g_accumulatedArea += area;
        }
    }
}

void ENGINE::DrawProjectedTriangles(const ENGINE_TL_VERTEX *verts, int textureId)
{
    m_device->SetRenderState(static_cast<D3DRENDERSTATETYPE>(RENDER_STATE_CULLMODE), RENDER_CULL_NONE);
    ENGINE_TL_VERTEX clipVertices[8];
    memcpy(&clipVertices[0], &verts[0], sizeof(ENGINE_TL_VERTEX));
    memcpy(&clipVertices[1], &verts[1], sizeof(ENGINE_TL_VERTEX));
    memcpy(&clipVertices[2], &verts[2], sizeof(ENGINE_TL_VERTEX));

    if (verts[0].x < g_f_zero || verts[0].x > (float)m_screenWidth || verts[1].x < g_f_zero
        || verts[1].x > (float)m_screenWidth || verts[2].x < g_f_zero || verts[2].x > (float)m_screenWidth
        || verts[0].y < g_f_zero || verts[0].y > (float)m_screenHeight || verts[1].y < g_f_zero
        || verts[1].y > (float)m_screenHeight || verts[2].y < g_f_zero || verts[2].y > (float)m_screenHeight)
    {
        float width = (float)m_screenWidth;
        ENGINE_TL_VERTEX clipped[3];
        CVECTOR plane = CVECTOR(1.0f, 0.0f, 0.0f);
        int count = ClipPolygonVertices(clipVertices, plane.v, width, 3);
        if (count)
        {
            plane = CVECTOR(-1.0f, 0.0f, 0.0f);
            count = ClipPolygonVertices(clipVertices, plane.v, 0.0f, count);
        }
        if (count)
        {
            float height = (float)m_screenHeight;
            plane = CVECTOR(0.0f, 1.0f, 0.0f);
            count = ClipPolygonVertices(clipVertices, plane.v, height, count);
        }
        if (count)
        {
            plane = CVECTOR(0.0f, -1.0f, 0.0f);
            count = ClipPolygonVertices(clipVertices, plane.v, 0.0f, count);
        }

        if (count)
        {
            for (int k = 0; k < ENGINE_TRIANGLE_VERTEX_COUNT; ++k)
            {
                clipped[k] = clipVertices[k];
                clipped[k].z = g_f_depthMask - clipVertices[k].z;
            }
            ++m_processedTriangles;
            ViewAs<ENGINE>(this)->BindTexture(textureId, 0);
            m_device->DrawPrimitive(static_cast<D3DPRIMITIVETYPE>(4), 452, clipped, 3, 28);
            if (count > ENGINE_TRIANGLE_VERTEX_COUNT)
            {
                for (int k = 0; count > ENGINE_TRIANGLE_VERTEX_COUNT; ++k, --count)
                {
                    clipped[1] = clipVertices[k + 2];
                    clipped[1].z = g_f_depthMask - clipVertices[k + 2].z;
                    clipped[2] = clipVertices[k + 3];
                    clipped[2].z = g_f_depthMask - clipVertices[k + 3].z;
                    ++m_processedTriangles;
                    ViewAs<ENGINE>(this)->BindTexture(textureId, 0);
                    m_device->DrawPrimitive(static_cast<D3DPRIMITIVETYPE>(4), 452, clipped, 3, 28);
                }
            }
        }
    }
    else
    {
        clipVertices[0].z = g_f_depthMask - clipVertices[0].z;
        clipVertices[1].z = g_f_depthMask - clipVertices[1].z;
        clipVertices[2].z = g_f_depthMask - clipVertices[2].z;
        ++m_processedTriangles;
        ViewAs<ENGINE>(this)->BindTexture(textureId, 0);
        m_device->DrawPrimitive(static_cast<D3DPRIMITIVETYPE>(4), 452, clipVertices, 3, 28);
    }
}

static __inline dword LoadTransformedClipFlags(const ENGINE_TRANSFORMED_VERTEX *vertex)
{
    dword flags;
    memcpy(&flags, vertex->clipFlags, sizeof(flags));
    return flags;
}

void ENGINE::DrawMesh(ENGINE_MESH *mesh)
{
    if (mesh->triCount <= 0 || mesh->vertCount < 3)
        return;

    g_activeDepthAlphaScale = g_clipScaleB;
    int backface = mesh->flags & 1;
    int vertexCount = mesh->vertCount;
    ENGINE_MODEL_VERTEX *verts = mesh->verts;
    word fpuCw;
    int alphaIndex;

    __asm
    {
        fnstcw fpuCw
        and fpuCw, 0FCFFh
        fldcw fpuCw
        mov esi, verts
        mov ecx, vertexCount
        mov edi, offset g_transformedVertices
    render_drawmesh_loop:
        fld dword ptr [esi]
        fmul dword ptr [g_clipM00]
        fld dword ptr [esi + 4]
        fmul dword ptr [g_clipM01]
        fld dword ptr [esi + 8]
        fmul dword ptr [g_clipM02]
        fxch st(1)
        faddp st(2), st
        fld dword ptr [esi]
        fmul dword ptr [g_clipM10]
        fld dword ptr [esi + 4]
        fmul dword ptr [g_clipM11]
        fxch st(2)
        faddp st(3), st
        fld dword ptr [esi + 8]
        fmul dword ptr [g_clipM12]
        fld dword ptr [esi]
        fmul dword ptr [g_clipM20]
        fld dword ptr [g_clipTx]
        faddp st(5), st
        fxch st(1)
        faddp st(2), st
        fld dword ptr [g_clipTy]
        faddp st(3), st
        fld dword ptr [esi + 4]
        fmul dword ptr [g_clipM21]
        fld dword ptr [esi + 8]
        fmul dword ptr [g_clipM22]
        fxch st(3)
        faddp st(4), st
        fadd dword ptr [g_clipTz]
        fxch st(1)
        faddp st(2), st
        fxch st(3)
        fst dword ptr [edi]
        fxch st(3)
        faddp st(1), st
        fst dword ptr [edi + 8]
        fxch st(1)
        fst dword ptr [edi + 4]
        fxch st(1)
        fld dword ptr [g_planeScaleACached]
        fmul st, st(3)
        fcom st(1)
        fstsw ax
        sahf
        setnbe byte ptr [edi + 0Ch]
        fchs
        fcomp st(1)
        fstsw ax
        sahf
        setnbe byte ptr [edi + 0Dh]
        fld dword ptr [g_planeScaleBCached]
        fmul st, st(1)
        fcom st(2)
        fstsw ax
        sahf
        setb byte ptr [edi + 0Eh]
        fchs
        fcomp st(2)
        fstsw ax
        sahf
        setnbe byte ptr [edi + 0Fh]
        fld dword ptr [g_activeDepthAlphaScale]
        fmul st, st(1)
        fistp dword ptr [alphaIndex]
        fld dword ptr [g_invZScale]
        fdivrp st(1), st
        mov eax, dword ptr [alphaIndex]
        test eax, eax
        jge render_drawmesh_alpha_low
        xor eax, eax
    render_drawmesh_alpha_low:
        cmp eax, 0FFFFh
        jle render_drawmesh_alpha_high
        mov eax, 0FFFFh
    render_drawmesh_alpha_high:
        add eax, dword ptr [g_alphaRamp]
        mov al, byte ptr [eax]
        shl eax, 18h
        mov edx, dword ptr [esi + 24h]
        or eax, edx
        mov dword ptr [edi + 24h], eax
        mov eax, dword ptr [esi + 20h]
        mov dword ptr [edi + 20h], eax
        mov eax, dword ptr [esi + 18h]
        mov dword ptr [edi + 28h], eax
        mov eax, dword ptr [esi + 1Ch]
        mov dword ptr [edi + 2Ch], eax
        fst dword ptr [edi + 1Ch]
        fld dword ptr [g_depthFogScale]
        fmul st, st(1)
        fstp dword ptr [edi + 18h]
        fmul dword ptr [g_projScaleCached]
        fmul st(1), st
        fmulp st(2), st
        fsubr dword ptr [g_screenCenterY]
        fstp dword ptr [edi + 14h]
        fadd dword ptr [g_screenCenterX]
        fstp dword ptr [edi + 10h]
        add esi, 28h
        add edi, 30h
        dec ecx
        jnz render_drawmesh_loop
        or fpuCw, 300h
        fldcw fpuCw
    }

    int outCount = 0;
    int group = mesh->tris[0].group;
    int triangleIndex = 0;
    int triCount = mesh->triCount;
    ENGINE_MESH_TRIANGLE *triangles = mesh->tris;
    ENGINE_MESH_TRIANGLE *tri;
    ENGINE_MODEL_VERTEX *mv;
    int triVertex;
    int i;
    int k;

    for (;;)
    {
        while (outCount < 200 && group == triangles[triangleIndex].group)
        {
            m_clipCount = 3;
            tri = &triangles[triangleIndex];
            if (backface)
            {
                float area =
                    ((g_transformedVertices[tri->index[1]].clipY - g_transformedVertices[tri->index[0]].clipY)
                         * (g_transformedVertices[tri->index[2]].clipZ - g_transformedVertices[tri->index[0]].clipZ)
                     - (g_transformedVertices[tri->index[2]].clipY - g_transformedVertices[tri->index[0]].clipY)
                           * (g_transformedVertices[tri->index[1]].clipZ - g_transformedVertices[tri->index[0]].clipZ))
                        * g_transformedVertices[tri->index[0]].clipX
                    + ((g_transformedVertices[tri->index[2]].clipX - g_transformedVertices[tri->index[0]].clipX)
                           * (g_transformedVertices[tri->index[1]].clipZ - g_transformedVertices[tri->index[0]].clipZ)
                       - (g_transformedVertices[tri->index[1]].clipX - g_transformedVertices[tri->index[0]].clipX)
                             * (g_transformedVertices[tri->index[2]].clipZ
                                - g_transformedVertices[tri->index[0]].clipZ))
                          * g_transformedVertices[tri->index[0]].clipY
                    + ((g_transformedVertices[tri->index[2]].clipY - g_transformedVertices[tri->index[0]].clipY)
                           * (g_transformedVertices[tri->index[1]].clipX - g_transformedVertices[tri->index[0]].clipX)
                       - (g_transformedVertices[tri->index[1]].clipY - g_transformedVertices[tri->index[0]].clipY)
                             * (g_transformedVertices[tri->index[2]].clipX
                                - g_transformedVertices[tri->index[0]].clipX))
                          * g_transformedVertices[tri->index[0]].clipZ;
                if (!(area > 0.0f))
                {
                    if (++triangleIndex == triCount)
                        break;
                    continue;
                }
            }

            dword clipSum = 0;
            for (i = 0; i < ENGINE_TRIANGLE_VERTEX_COUNT; ++i)
            {
                const ENGINE_TRANSFORMED_VERTEX *src = &g_transformedVertices[tri->index[i]];
                ENGINE_TL_VERTEX *dst = &g_screenVertices[outCount + i];
                clipSum += LoadTransformedClipFlags(src);
                dst->x = src->screenX;
                dst->y = src->screenY;
                dst->z = src->fog;
                dst->rhw = src->invZ;
                dst->color0 = src->diffuse;
                dst->color1 = src->color;
                dst->u = src->texU;
                dst->v = src->texV;
            }
            memcpy(&g_clipCounts, &clipSum, sizeof(clipSum));
            if ((clipSum & (clipSum >> 1)) == 0)
            {
                if (!clipSum)
                {
                    outCount += 3;
                }
                else
                {
                    tri = &triangles[triangleIndex];
                    for (k = 0; k < ENGINE_TRIANGLE_VERTEX_COUNT; ++k)
                    {
                        triVertex = tri->index[k];
                        m_clipA[k] = g_transformedVertices[triVertex].clipX;
                        m_clipB[k] = g_transformedVertices[triVertex].clipY;
                        m_clipC[k] = g_transformedVertices[triVertex].clipZ;
                        m_clipColor0[k] = g_transformedVertices[triVertex].diffuse;
                        m_clipColor1[k] = g_transformedVertices[triVertex].color;
                        mv = &mesh->verts[triVertex];
                        m_clipU[k] = mv->u;
                        m_clipV[k] = mv->v;
                    }
                    if (!ViewAs<ENGINE>(this)->ClipPolygon())
                    {
                        if (++triangleIndex == triCount)
                            break;
                        continue;
                    }
                    int inserted = 0;
                    int rejectCount = 0;
                    for (k = 0; k < m_clipCount; ++k)
                    {
                        if (k < 3)
                        {
                            float invZ = (float)(g_d_one / m_clipC[k]);
                            float x = m_centerX + m_projScale * m_clipA[k] * invZ;
                            g_screenVertices[outCount + k].x = x;
                            float y = m_centerY - m_projScale * m_clipB[k] * invZ;
                            g_screenVertices[outCount + k].y = y;
                            float z = (float)(g_depthFogScale / m_clipC[k]);
                            g_screenVertices[outCount + k].z = z;
                            g_screenVertices[outCount + k].rhw = invZ;
                            g_screenVertices[outCount + k].u = m_clipU[k];
                            g_screenVertices[outCount + k].v = m_clipV[k];
                            g_screenVertices[outCount + k].color0 = m_clipColor0[k];
                            g_screenVertices[outCount + k].color1 = m_clipColor1[k];
                            if (g_screenVertices[outCount + k].x >= m_clipRight
                                || g_screenVertices[outCount + k].x < m_clipLeft
                                || g_screenVertices[outCount + k].y >= m_clipBottom
                                || g_screenVertices[outCount + k].y < m_clipTop)
                            {
                                ++rejectCount;
                            }
                        }
                        else
                        {
                            g_screenVertices[outCount + k + inserted] = g_screenVertices[outCount];
                            g_screenVertices[outCount + k + inserted + 1] =
                                g_screenVertices[outCount + k + inserted - 1];
                            float invZ = (float)(g_d_one / m_clipC[k]);
                            float x = m_centerX + m_projScale * m_clipA[k] * invZ;
                            g_screenVertices[outCount + k + inserted + 2].x = x;
                            float y = m_centerY - m_projScale * m_clipB[k] * invZ;
                            g_screenVertices[outCount + k + inserted + 2].y = y;
                            float z = (float)(g_depthFogScale / m_clipC[k]);
                            g_screenVertices[outCount + k + inserted + 2].z = z;
                            g_screenVertices[outCount + k + inserted + 2].rhw = invZ;
                            g_screenVertices[outCount + k + inserted + 2].u = m_clipU[k];
                            g_screenVertices[outCount + k + inserted + 2].v = m_clipV[k];
                            g_screenVertices[outCount + k + inserted + 2].color0 = m_clipColor0[k];
                            g_screenVertices[outCount + k + inserted + 2].color1 = m_clipColor1[k];
                            if (g_screenVertices[outCount + k + inserted + 2].x >= m_clipRight
                                || g_screenVertices[outCount + k + inserted + 2].x < m_clipLeft
                                || g_screenVertices[outCount + k + inserted + 2].y >= m_clipBottom
                                || g_screenVertices[outCount + k + inserted + 2].y < m_clipTop)
                            {
                                ++rejectCount;
                            }
                            inserted += 2;
                        }
                    }
                    if (rejectCount != 0)
                    {
                        if (++triangleIndex == triCount)
                            break;
                        continue;
                    }
                    outCount += 3 * (m_clipCount - 2);
                    if (++triangleIndex >= triCount)
                        break;
                    continue;
                }
            }
            if (++triangleIndex == triCount)
                break;
        }
        if (outCount > 0)
        {
            ViewAs<ENGINE>(this)->SendEntityCommand((dword)g_screenVertices, outCount, group);
            outCount = 0;
        }
        if (triangleIndex < mesh->triCount)
        {
            group = triangles[triangleIndex].group;
            continue;
        }
        break;
    }
}

void ENGINE::ApplyTransform(const GAME_MATRIX *matrix)
{
    float deltaX = matrix->m4[3][0] - m_cameraX;
    float deltaY = matrix->m4[3][1] - m_cameraY;
    float deltaZ = matrix->m4[3][2] - m_cameraZ;
    float camRot00 =
        matrix->m4[0][1] * m_camMatrix[1] + matrix->m4[0][0] * m_camMatrix[0] + matrix->m4[0][2] * m_camMatrix[2];
    m_cameraRotation[0][0] = camRot00;
    float camRot01 =
        m_camMatrix[2] * matrix->m4[1][2] + matrix->m4[1][0] * m_camMatrix[0] + matrix->m4[1][1] * m_camMatrix[1];
    m_cameraRotation[0][1] = camRot01;
    float camRot02 =
        m_camMatrix[2] * matrix->m4[2][2] + matrix->m4[2][0] * m_camMatrix[0] + matrix->m4[2][1] * m_camMatrix[1];
    m_cameraRotation[0][2] = camRot02;
    float camPos0 = deltaZ * m_camMatrix[2] + deltaY * m_camMatrix[1] + deltaX * m_camMatrix[0];
    m_cameraPosition[0] = camPos0;

    float camRot10 =
        m_camMatrix[3] * matrix->m4[0][0] + matrix->m4[0][2] * m_camMatrix[5] + matrix->m4[0][1] * m_camMatrix[4];
    m_cameraRotation[1][0] = camRot10;
    float camRot11 =
        matrix->m4[1][2] * m_camMatrix[5] + matrix->m4[1][1] * m_camMatrix[4] + matrix->m4[1][0] * m_camMatrix[3];
    m_cameraRotation[1][1] = camRot11;
    float camRot12 =
        matrix->m4[2][2] * m_camMatrix[5] + matrix->m4[2][1] * m_camMatrix[4] + matrix->m4[2][0] * m_camMatrix[3];
    m_cameraRotation[1][2] = camRot12;
    float camPos1 = deltaX * m_camMatrix[3] + deltaZ * m_camMatrix[5] + deltaY * m_camMatrix[4];
    m_cameraPosition[1] = camPos1;

    float camRot20 =
        m_camMatrix[7] * matrix->m4[0][1] + matrix->m4[0][2] * m_camMatrix[8] + m_camMatrix[6] * matrix->m4[0][0];
    m_cameraRotation[2][0] = camRot20;
    float camRot21 =
        matrix->m4[1][1] * m_camMatrix[7] + matrix->m4[1][2] * m_camMatrix[8] + matrix->m4[1][0] * m_camMatrix[6];
    m_cameraRotation[2][1] = camRot21;
    float camRot22 =
        matrix->m4[2][1] * m_camMatrix[7] + matrix->m4[2][2] * m_camMatrix[8] + matrix->m4[2][0] * m_camMatrix[6];
    m_cameraRotation[2][2] = camRot22;
    float camPos2 = deltaX * m_camMatrix[6] + deltaZ * m_camMatrix[8] + deltaY * m_camMatrix[7];
    m_cameraPosition[2] = camPos2;

    g_clipM00 = camRot00;
    g_clipM01 = camRot01;
    g_clipM02 = camRot02;
    g_clipTx = camPos0;
    g_clipM10 = camRot10;
    g_clipM11 = camRot11;
    g_clipM12 = camRot12;
    g_clipTy = camPos1;
    g_clipM20 = camRot20;
    g_clipM21 = camRot21;
    g_clipM22 = camRot22;
    g_clipTz = camPos2;
    g_projScaleCached = m_projScale;
    g_screenCenterX = m_centerX;
    g_screenCenterY = m_centerY;
    g_planeScaleACached = m_tanHalfFov;
    g_planeScaleBCached = m_planeScaleB;
}
