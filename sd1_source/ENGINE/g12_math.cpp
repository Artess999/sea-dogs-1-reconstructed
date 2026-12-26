#include <windows.h>
#include "service.h"
#include "g_view.h"
#include <math.h>
#include <string.h>
#include "g12_math.h"
#include "g07_geometry.h"

// Overlay views of the shared engine object for the owner-class methods called
// from G12 (G03/G01 own these implementations).

// ---------------------------------------------------------------------------
// Reference constants (.rdata).
// ---------------------------------------------------------------------------
extern const float g_f_zero = 0.0f;                 // 0x4312A0
extern const double g_d_zero = 0.0;                 // 0x4312A8
extern const double g_d_one = 1.0;                  // 0x4312D0
extern const float g_f_one_1 = 1.0f;                // 0x4312DC
extern const float g_f_half = 0.5f;                 // 0x43130C
extern const float g_f_depthMask = 0.99998999f;     // 0x431B50
extern const double g_d_256 = 256.0;                // 0x431B78
extern const float g_f_minTriangleArea = 48000.0f;  // 0x431B80
extern const float g_f_areaLimit = 960000.0f;       // 0x431B84
extern const float g_f_neg255 = -255.0f;            // 0x431B88

// ---------------------------------------------------------------------------
// Shared renderer globals.  0x4373F8 is owned here (g_invZScale); 0x437404 is
// owned by G04 (g_depthFogScale).
// ---------------------------------------------------------------------------
float g_invZScale = 1.0f;                                // 0x4373F8
byte *g_alphaRamp = 0;                                   // 0x44D710
float g_projScaleCached = 0.0f;                          // 0x44D714
float g_planeScaleACached = 0.0f;                        // 0x44D718
float g_planeScaleBCached = 0.0f;                        // 0x44D71C
float g_activeDepthAlphaScale = 0.0f;                    // 0x44D724
float g_clipTz = 0.0f;                                   // 0x44D728
float g_clipTx = 0.0f;                                   // 0x44D72C
float g_clipTy = 0.0f;                                   // 0x44D730
float g_clipM01 = 0.0f;                                  // 0x44D734
float g_clipM00 = 0.0f;                                  // 0x44D738
float g_clipM02 = 0.0f;                                  // 0x44D73C
float g_clipM11 = 0.0f;                                  // 0x44FF40
float g_clipM10 = 0.0f;                                  // 0x44FF44
float g_clipM12 = 0.0f;                                  // 0x44FF48
float g_clipM21 = 0.0f;                                  // 0x44FF4C
float g_clipM20 = 0.0f;                                  // 0x44FF50
float g_clipM22 = 0.0f;                                  // 0x44FF54
float g_screenCenterX = 0.0f;                            // 0x711F58
float g_screenCenterY = 0.0f;                            // 0x711F5C
ENGINE_CLIP_COUNTS g_clipCounts;                         // 0x711F6C
float g_clipScaleB = 0.0f;                               // 0x711F70
ENGINE_TRANSFORMED_VERTEX g_transformedVertices[32768];  // 0x591F58
ENGINE_G12_VERTEX g_screenVertices[256];                 // 0x44FF58

// ---------------------------------------------------------------------------
// 0x41B470: set camera position/angles, build the camera rotation matrix and
// derive the four frustum planes.  GeometryVec3::Set and
// GeometryLengthSquared (0x406550 and 0x406600) come from G07.
// ---------------------------------------------------------------------------
void ENGINE_G12_RENDERER::SetupCamera(float posX, float posY, float posZ, float angleX, float angleY, float angleZ)
{
    float cosY = cos(angleY);
    m_posX = posX;
    m_posY = posY;
    m_posZ = posZ;
    m_angleX = angleX;
    m_angleY = angleY;
    m_angleZ = angleZ;
    m_cosY = cosY;
    float sinY = sin(angleY);
    m_sinY = sinY;
    float cosX = cos(angleX);
    m_cosX = cosX;
    float sinX = sin(angleX);
    float cosZ = cos(angleZ);
    m_sinX = sinX;
    m_cosZ = cosZ;
    float sinZ = sin(angleZ);
    m_sinZ = sinZ;

    float sinZSinX = sinZ * sinX;
    m_view[0] = sinY * sinZSinX + cosZ * cosY;
    m_view[1] = sinZ * cosX;
    m_view[2] = cosY * sinZSinX - cosZ * sinY;
    float cosZSinX = cosZ * sinX;
    m_view[3] = sinY * cosZSinX - sinZ * cosY;
    m_view[4] = cosZ * cosX;
    m_view[5] = cosY * cosZSinX + sinZ * sinY;
    m_view[6] = cosX * sinY;
    m_view[7] = -sinX;
    m_view[8] = cosX * cosY;

    float negY = -angleY;
    m_cosNegY = cos(negY);
    m_sinNegY = sin(negY);
    float negX = -angleX;
    m_cosNegX = cos(negX);
    m_sinNegX = sin(negX);
    float negZ = -angleZ;
    m_cosNegZ = cos(negZ);
    m_sinNegZ = sin(negZ);

    float invTan = m_projInvTan;
    float aspect = m_projAspect;
    float negInvTan = -invTan;
    float negAspect = -aspect;
    float savedNegInvTan = negInvTan;
    float savedAspect = aspect;
    float savedNegInvTan2 = negInvTan;
    float frustum0X = negAspect - savedAspect;
    float frustum0Y = negInvTan - negInvTan;
    float frustum0Z = savedAspect * negInvTan - negInvTan * negAspect;
    float frustum0Length = sqrt(frustum0X * frustum0X + frustum0Z * frustum0Z + frustum0Y * frustum0Y);
    GeometryVec3 temp;
    GeometryVec3 *pvec = temp.Set(frustum0X / frustum0Length, frustum0Y / frustum0Length, frustum0Z / frustum0Length);
    m_frustum[0].x = pvec->m_x;
    m_frustum[0].y = pvec->m_y;
    m_frustum[0].z = pvec->m_z;

    float invTan2 = m_projInvTan;
    negInvTan = invTan2;
    float aspect2 = m_projAspect;
    negAspect = aspect2;
    float aspect2Saved = negAspect;
    float invTan2Saved = negInvTan;
    float frustum3X = savedAspect - negAspect;
    float frustum3Y = negInvTan - savedNegInvTan2;
    float frustum3Z = negAspect * savedNegInvTan - savedAspect * negInvTan;
    float frustum3Length = sqrt(frustum3X * frustum3X + frustum3Z * frustum3Z + frustum3Y * frustum3Y);
    pvec = temp.Set(frustum3X / frustum3Length, frustum3Y / frustum3Length, frustum3Z / frustum3Length);
    m_frustum[3].x = pvec->m_x;
    m_frustum[3].y = pvec->m_y;
    m_frustum[3].z = pvec->m_z;

    float invTan3 = m_projInvTan;
    float aspect3 = m_projAspect;
    float negAspect3 = -aspect3;
    float frustum1X = aspect2Saved - negAspect3;
    float frustum1Y = invTan3 - invTan2Saved;
    float frustum1Z = negAspect3 * negInvTan - negAspect * invTan3;
    float frustum1Length = sqrt(frustum1Z * frustum1Z + frustum1Y * frustum1Y + frustum1X * frustum1X);
    pvec = temp.Set(frustum1X / frustum1Length, frustum1Y / frustum1Length, frustum1Z / frustum1Length);
    m_frustum[1].x = pvec->m_x;
    m_frustum[1].y = pvec->m_y;
    m_frustum[1].z = pvec->m_z;

    float negInvTan4 = -m_projInvTan;
    float negAspect4 = -m_projAspect;
    float frustum2X = negAspect3 - negAspect4;
    float frustum2Y = negInvTan4 - invTan3;
    float frustum2Z = negAspect4 * invTan3 - negAspect3 * negInvTan4;
    temp.m_x = frustum2X;
    temp.m_y = frustum2Y;
    temp.m_z = frustum2Z;
    float frustum2Length = (float)sqrt(GeometryLengthSquared(&temp.m_x));
    pvec = temp.Set(frustum2X / frustum2Length, frustum2Y / frustum2Length, frustum2Z / frustum2Length);
    m_frustum[2].x = pvec->m_x;
    m_frustum[2].y = pvec->m_y;
    m_frustum[2].z = pvec->m_z;
}

// ---------------------------------------------------------------------------
// 0x41B870: update the orientation matrix and the combined world-to-clip
// transform from the current position and angles.
// ---------------------------------------------------------------------------
void ENGINE_G12_RENDERER::UpdateCamera(float posX, float posY, float posZ, float angleX, float angleY, float angleZ)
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

    float dx = posX - m_posX;
    float dy = posY - m_posY;
    float dz = posZ - m_posZ;

    float c00 = r00 * m_view[0];
    c00 += r12 * m_view[1];
    c00 += r02 * m_view[2];
    m_cameraRotation[0][0] = c00;
    float c01 = r01 * m_view[0];
    c01 += r22 * m_view[1];
    c01 += r13 * m_view[2];
    m_cameraRotation[0][1] = c01;
    float c02 = r11 * m_view[0];
    c02 += r21 * m_view[1];
    c02 += r23 * m_view[2];
    m_cameraRotation[0][2] = c02;
    float c03 = dy * m_view[1];
    c03 += dx * m_view[0];
    c03 += dz * m_view[2];
    m_cameraPosition[0] = c03;

    float c10 = r12 * m_view[4];
    c10 += r02 * m_view[5];
    c10 += r00 * m_view[3];
    m_cameraRotation[1][0] = c10;
    float c11 = r22 * m_view[4];
    c11 += r13 * m_view[5];
    c11 += r01 * m_view[3];
    m_cameraRotation[1][1] = c11;
    float c12 = r21 * m_view[4];
    c12 += r23 * m_view[5];
    c12 += r11 * m_view[3];
    m_cameraRotation[1][2] = c12;
    float c13 = dy * m_view[4];
    c13 += dz * m_view[5];
    c13 += dx * m_view[3];
    m_cameraPosition[1] = c13;

    float c20 = r02 * m_view[8];
    c20 += r00 * m_view[6];
    c20 += r12 * m_view[7];
    m_cameraRotation[2][0] = c20;
    float c21 = r13 * m_view[8];
    c21 += r01 * m_view[6];
    c21 += r22 * m_view[7];
    m_cameraRotation[2][1] = c21;
    float c22 = r23 * m_view[8];
    c22 += r11 * m_view[6];
    c22 += r21 * m_view[7];
    m_cameraRotation[2][2] = c22;
    float c23 = dz * m_view[8];
    c23 += dx * m_view[6];
    c23 += dy * m_view[7];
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
    g_planeScaleACached = m_projTan;
    g_planeScaleBCached = m_projAspect;
}

// ---------------------------------------------------------------------------
// 0x41BC40: update the camera from an external matrix (useMatrix != 0) or
// consume the matrix as the new camera orientation/position.
// ---------------------------------------------------------------------------
void ENGINE_G12_RENDERER::ApplyCamera(float posX, float posY, float posZ, float angleX, float angleY, float angleZ,
                                      ENGINE_G12_MATRIX4 *matrix, int useMatrix)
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

        matrix->m[1][0] = r01;
        matrix->m[2][0] = r20;
        matrix->m[0][1] = r10;
        matrix->m[0][0] = r00;
        matrix->m[1][1] = r11;
        matrix->m[2][1] = r21;
        matrix->m[2][2] = r23;
        matrix->m[0][2] = r02;
        matrix->m[3][0] = posX;
        matrix->m[1][2] = r13;
        matrix->m[3][1] = posY;
        matrix->m[3][2] = posZ;
        matrix->m[0][3] = 0.0f;
        matrix->m[1][3] = 0.0f;
        matrix->m[2][3] = 0.0f;
        matrix->m[3][3] = 1.0f;
    }
    else
    {
        m_orient[0] = matrix->m[0][0];
        m_orient[1] = matrix->m[1][0];
        m_orient[2] = matrix->m[2][0];
        m_orient[3] = matrix->m[0][1];
        m_orient[4] = matrix->m[1][1];
        m_orient[5] = matrix->m[2][1];
        posX = matrix->m[3][0];
        m_orient[6] = matrix->m[0][2];
        m_orient[7] = matrix->m[1][2];
        m_orient[8] = matrix->m[2][2];
        posY = matrix->m[3][1];
        posZ = matrix->m[3][2];
    }

    float dx = posX - m_posX;
    float dy = posY - m_posY;
    float dz = posZ - m_posZ;

    float orient0 = m_orient[0];
    float orient1 = m_orient[1];
    float orient2 = m_orient[2];
    float orient3 = m_orient[3];
    float orient4 = m_orient[4];
    float orient5 = m_orient[5];
    float orient6 = m_orient[6];
    float orient7 = m_orient[7];
    float orient8 = m_orient[8];

    float c00 = m_view[2] * orient6 + orient0 * m_view[0] + m_view[1] * orient3;
    m_cameraRotation[0][0] = c00;
    float c01 = m_view[1] * orient4 + orient7 * m_view[2] + orient1 * m_view[0];
    m_cameraRotation[0][1] = c01;
    float c02 = orient2 * m_view[0] + orient8 * m_view[2] + m_view[1] * orient5;
    m_cameraRotation[0][2] = c02;
    float c03 = dy * m_view[1] + dz * m_view[2] + dx * m_view[0];
    m_cameraPosition[0] = c03;

    float c10 = orient0 * m_view[3] + m_view[5] * orient6 + m_view[4] * orient3;
    m_cameraRotation[1][0] = c10;
    float c11 = m_view[4] * orient4 + orient7 * m_view[5] + m_view[3] * orient1;
    m_cameraRotation[1][1] = c11;
    float c12 = orient2 * m_view[3] + m_view[5] * orient8 + m_view[4] * orient5;
    m_cameraRotation[1][2] = c12;
    float c13 = dy * m_view[4] + dz * m_view[5] + dx * m_view[3];
    m_cameraPosition[1] = c13;

    float c20 = m_view[8] * orient6 + orient0 * m_view[6] + orient3 * m_view[7];
    m_cameraRotation[2][0] = c20;
    float c21 = m_view[6] * orient1 + m_view[8] * orient7 + m_view[7] * orient4;
    m_cameraRotation[2][1] = c21;
    float c22 = m_view[8] * orient8 + m_view[7] * orient5 + m_view[6] * orient2;
    m_cameraRotation[2][2] = c22;
    float c23 = dx * m_view[6] + dy * m_view[7] + dz * m_view[8];
    m_cameraPosition[2] = c23;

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
    g_screenCenterY = m_centerY;
    g_clipM00 = c00;
    g_screenCenterX = m_centerX;
    g_planeScaleACached = m_projTan;
    g_planeScaleBCached = m_projAspect;
}

// ---------------------------------------------------------------------------
// 0x41CAE0: clip a convex polygon against one plane.  Returns the resulting
// vertex count (stdcall, 4 arguments).
// ---------------------------------------------------------------------------
static __inline dword LerpColor(dword cur, dword prev, double blend)
{
    int alpha = (int)((double)((int)(prev >> 24) - (int)(cur >> 24)) * blend + (double)(int)(cur >> 24));
    int green = (int)((double)((int)(prev & 0xFF00) - (int)(cur & 0xFF00)) * blend + (double)(int)(cur & 0xFF00));
    int blue = (int)((double)((int)(prev & 0xFF) - (int)(cur & 0xFF)) * blend + (double)(int)(cur & 0xFF));
    int red = (int)((double)((int)(prev & 0xFF0000) - (int)(cur & 0xFF0000)) * blend + (double)(int)(cur & 0xFF0000));
    return ((dword)alpha << 24) | ((dword)red & 0xFF0000) | ((dword)green & 0xFF00) | ((dword)blue & 0xFF);
}

int ENGINE_G12_RENDERER::ClipPolygonVertices(ENGINE_G12_VERTEX *verts, const float *plane, float distance, int count)
{
    int negativeCount = 0;
    for (int i = 0; i < count; ++i)
    {
        float vertexDistance = verts[i].x * plane[0] + verts[i].z * plane[2] + plane[1] * verts[i].y - distance;
        if (vertexDistance < g_d_zero)
            ++negativeCount;
    }
    if (negativeCount == count || negativeCount == 0)
        return negativeCount;

    int firstIndex = 0;
    float curDist;
    float prevDist;
    int prevIndex;
    if (count > 0)
    {
        for (;;)
        {
            if (firstIndex >= count)
                return count;
            curDist = verts[firstIndex].x * plane[0] + verts[firstIndex].z * plane[2] + plane[1] * verts[firstIndex].y
                      - distance;
            if (curDist > g_d_zero)
            {
                prevIndex = firstIndex - 1;
                if (firstIndex < 1)
                    prevIndex = count - 1;
                prevDist = verts[prevIndex].x * plane[0] + verts[prevIndex].z * plane[2] + plane[1] * verts[prevIndex].y
                           - distance;
                if (prevDist <= g_d_zero)
                    break;
            }
            ++firstIndex;
        }

        double blend = curDist / (curDist - prevDist);
        ENGINE_G12_VERTEX intersectionA;
        intersectionA.x = (verts[prevIndex].x - verts[firstIndex].x) * blend + verts[firstIndex].x;
        intersectionA.y = (verts[prevIndex].y - verts[firstIndex].y) * blend + verts[firstIndex].y;
        intersectionA.z = (verts[prevIndex].z - verts[firstIndex].z) * blend + verts[firstIndex].z;
        intersectionA.u = (verts[prevIndex].u - verts[firstIndex].u) * blend + verts[firstIndex].u;
        intersectionA.v = (verts[prevIndex].v - verts[firstIndex].v) * blend + verts[firstIndex].v;
        intersectionA.color0 = LerpColor(verts[firstIndex].color0, verts[prevIndex].color0, blend);
        intersectionA.color1 = LerpColor(verts[firstIndex].color1, verts[prevIndex].color1, blend);
        intersectionA.rhw = 0.5f;

        int next = firstIndex + 1;
        if (next >= count)
            next = 0;
        float nextDist = verts[next].x * plane[0] + verts[next].z * plane[2] + plane[1] * verts[next].y - distance;

        if (nextDist <= g_d_zero)
        {
            if (count > next)
            {
                for (int destIndex = count; destIndex > next; --destIndex)
                    verts[destIndex] = verts[destIndex - 1];
            }
            if (firstIndex > next)
                firstIndex = firstIndex + 1;
            ++count;
        }
        else
        {
            for (int j = count - 1;;)
            {
                int removed = next;
                ++next;
                if (next >= count)
                    next = 0;
                nextDist = verts[next].x * plane[0] + verts[next].z * plane[2] + plane[1] * verts[next].y - distance;
                if (nextDist <= g_f_zero)
                    break;
                if (removed < j)
                {
                    for (int destIndex = removed; destIndex < j; ++destIndex)
                        verts[destIndex] = verts[destIndex + 1];
                }
                --count;
                --j;
                if (removed < firstIndex)
                    --firstIndex;
                if (removed < next)
                    --next;
            }
        }

        int secondPrevIndex = next - 1;
        if (secondPrevIndex < 0)
            secondPrevIndex = count - 1;
        float nextDistance = verts[next].x * plane[0] + verts[next].z * plane[2] + verts[next].y * plane[1] - distance;
        float secondPrevDistance = verts[secondPrevIndex].x * plane[0] + verts[secondPrevIndex].z * plane[2]
                                   + verts[secondPrevIndex].y * plane[1] - distance;
        double blend2 = nextDistance / (nextDistance - secondPrevDistance);
        ENGINE_G12_VERTEX intersectionB;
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
        if (secondIndex >= count)
            secondIndex = 0;
        verts[secondIndex] = intersectionB;
    }
    return count;
}

// ---------------------------------------------------------------------------
// 0x41C170: project and render a clipped screen polygon.
// ---------------------------------------------------------------------------
void ENGINE_G12_RENDERER::DrawClippedPolygon(int textureId, const ENGINE_G12_VERTEX *verts, int mode)
{
    int i;
    m_device->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_NONE);
    g_clipCounts.plane0 = 0;
    g_clipCounts.plane1 = 0;
    g_clipCounts.plane2 = 0;
    g_clipCounts.plane3 = 0;
    m_polyCount = 3;

    for (i = 0; i < 3; ++i)
    {
        const ENGINE_G12_VERTEX *p = &verts[i];
        float dx = p->x - m_posX;
        float dy = p->y - m_posY;
        float dz = p->z - m_posZ;
        m_clipX[i] = dx * m_view[0] + dz * m_view[2] + dy * m_view[1];
        m_clipY[i] = dx * m_view[3] + dz * m_view[5] + dy * m_view[4];
        double clipZ = dx * m_view[6];
        clipZ += dz * m_view[8];
        clipZ += dy * m_view[7];
        m_clipZ[i] = clipZ;

        double clipXLimit = m_projTan * m_clipX[i];
        if (m_clipZ[i] < clipXLimit)
            ++g_clipCounts.plane0;
        if (m_clipZ[i] < -clipXLimit)
            ++g_clipCounts.plane1;
        double aspectClipZ = m_clipZ[i] * m_projAspect;
        if (aspectClipZ < m_clipY[i])
            ++g_clipCounts.plane2;
        if (-aspectClipZ > m_clipY[i])
            ++g_clipCounts.plane3;

        m_polyU[i] = p->u;
        m_polyV[i] = p->v;
        m_polyColor0[i] = p->color0;
        dword color1 = p->color1;
        m_polyColor1[i] = color1;

        if (mode == 1)
        {
            double scaledZ = m_clipZ[i];
            int alphaIndex = (int)(scaledZ * g_d_256);
            if (alphaIndex < 0)
                alphaIndex = 0;
            else if (alphaIndex > 0xFFFF)
                alphaIndex = 0xFFFF;
            m_polyColor1[i] = color1 | ((dword)g_alphaRamp[alphaIndex] << 24);
        }
    }

    int result = m_polyCount;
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
        for (i = 0; i < m_polyCount; ++i)
        {
            if (m_polyCount > 3 && i >= 3)
            {
                int base = i + inserted;
                g_screenVertices[base] = g_screenVertices[0];
                g_screenVertices[base + 1] = g_screenVertices[base - 1];
                float invZ = (float)(g_d_one / m_clipZ[i]);
                g_screenVertices[base + 2].x = (float)(m_projScale * m_clipX[i] * invZ + m_centerX);
                g_screenVertices[base + 2].y = (float)(m_centerY - m_projScale * m_clipY[i] * invZ);
                g_screenVertices[base + 2].z = (float)(g_depthFogScale / m_clipZ[i]);
                g_screenVertices[base + 2].rhw = (float)invZ;
                g_screenVertices[base + 2].u = m_polyU[i];
                g_screenVertices[base + 2].v = m_polyV[i];
                g_screenVertices[base + 2].color0 = m_polyColor0[i];
                g_screenVertices[base + 2].color1 = m_polyColor1[i];
                if (g_screenVertices[base + 2].x >= m_clipRight || g_screenVertices[base + 2].x < m_clipLeft
                    || g_screenVertices[base + 2].y >= m_clipBottom || g_screenVertices[base + 2].y < m_clipTop)
                {
                    ++rejectCount;
                }
                inserted += 2;
            }
            else
            {
                float invZ = (float)(g_d_one / m_clipZ[i]);
                g_screenVertices[i].x = (float)(m_projScale * m_clipX[i] * invZ + m_centerX);
                g_screenVertices[i].y = (float)(m_centerY - m_projScale * m_clipY[i] * invZ);
                g_screenVertices[i].z = (float)(g_depthFogScale / m_clipZ[i]);
                g_screenVertices[i].rhw = (float)invZ;
                g_screenVertices[i].u = m_polyU[i];
                g_screenVertices[i].v = m_polyV[i];
                g_screenVertices[i].color0 = m_polyColor0[i];
                g_screenVertices[i].color1 = m_polyColor1[i];
                if (g_screenVertices[i].x >= m_clipRight || g_screenVertices[i].x < m_clipLeft
                    || g_screenVertices[i].y >= m_clipBottom || g_screenVertices[i].y < m_clipTop)
                {
                    ++rejectCount;
                }
            }
        }
        if (rejectCount != 0)
            return;
        int drawCount = 3 * m_polyCount - 6;
        m_statVertices += drawCount / 3;
        ViewAs<ENGINE>(this)->BindTexture(textureId, 0);
        m_device->DrawPrimitive(4, 452, g_screenVertices, drawCount, 28);
    }
}

// ---------------------------------------------------------------------------
// 0x41C600: render a textured, alpha-blended screen quad from a sprite grid.
// ---------------------------------------------------------------------------
void ENGINE_G12_RENDERER::DrawGridSprite(float x, float y, float z, float size, int layer, float alpha, int columns,
                                         int rows, int frame)
{
    int cell = frame % (rows * columns);
    float invColumns = g_f_one_1 / columns;
    int sheet = frame / (rows * columns);
    float invRows = g_f_one_1 / rows;
    layer += sheet;
    float texU0 = (float)(cell % columns) * invColumns;
    float texV0 = (float)(cell / columns) * invRows;
    float texU1 = texU0 + invColumns;
    float texV1 = texV0 + invRows;

    m_device->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_NONE);

    float dz = z - m_posZ;
    float dy = y - m_posY;
    float dx = x - m_posX;
    float tx = dx * m_view[0] + dy * m_view[1] + dz * m_view[2];
    float ty = dx * m_view[3] + dy * m_view[4] + dz * m_view[5];
    float tz = dx * m_view[6] + dy * m_view[7] + dz * m_view[8];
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
    g_screenVertices[0].rhw = g_f_one_1 / tz;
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
            m_statVertices += 2;
            ViewAs<ENGINE>(this)->BindTexture(layer, 0);
            m_device->DrawPrimitive(4, 452, g_screenVertices, 6, 28);
            g_accumulatedArea += area;
        }
        else if (area < g_f_minTriangleArea)
        {
            m_statVertices += 2;
            ViewAs<ENGINE>(this)->BindTexture(layer, 0);
            m_device->DrawPrimitive(4, 452, g_screenVertices, 6, 28);
            g_accumulatedArea += area;
        }
    }
}

// ---------------------------------------------------------------------------
// 0x41D160: draw a textured screen triangle (clipping it when any vertex
// falls outside the screen).
// ---------------------------------------------------------------------------
void ENGINE_G12_RENDERER::DrawProjectedTriangles(const ENGINE_G12_VERTEX *verts, int textureId)
{
    m_device->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_NONE);
    ENGINE_G12_VERTEX buf[8];
    memcpy(&buf[0], &verts[0], sizeof(ENGINE_G12_VERTEX));
    memcpy(&buf[1], &verts[1], sizeof(ENGINE_G12_VERTEX));
    memcpy(&buf[2], &verts[2], sizeof(ENGINE_G12_VERTEX));

    if (verts[0].x < g_f_zero || verts[0].x > (float)m_screenWidth || verts[1].x < g_f_zero
        || verts[1].x > (float)m_screenWidth || verts[2].x < g_f_zero || verts[2].x > (float)m_screenWidth
        || verts[0].y < g_f_zero || verts[0].y > (float)m_screenHeight || verts[1].y < g_f_zero
        || verts[1].y > (float)m_screenHeight || verts[2].y < g_f_zero || verts[2].y > (float)m_screenHeight)
    {
        float width = (float)m_screenWidth;
        ENGINE_G12_VERTEX clipped[3];
        CVECTOR plane = CVECTOR(1.0f, 0.0f, 0.0f);
        int count = ClipPolygonVertices(buf, plane.v, width, 3);
        if (count)
        {
            plane = CVECTOR(-1.0f, 0.0f, 0.0f);
            count = ClipPolygonVertices(buf, plane.v, 0.0f, count);
        }
        if (count)
        {
            float height = (float)m_screenHeight;
            plane = CVECTOR(0.0f, 1.0f, 0.0f);
            count = ClipPolygonVertices(buf, plane.v, height, count);
        }
        if (count)
        {
            plane = CVECTOR(0.0f, -1.0f, 0.0f);
            count = ClipPolygonVertices(buf, plane.v, 0.0f, count);
        }

        if (count)
        {
            for (int k = 0; k < 3; ++k)
            {
                clipped[k] = buf[k];
                clipped[k].z = g_f_depthMask - buf[k].z;
            }
            ++m_statVertices;
            ViewAs<ENGINE>(this)->BindTexture(textureId, 0);
            m_device->DrawPrimitive(4, 452, clipped, 3, 28);
            if (count > 3)
            {
                for (int k = 0; count > 3; ++k, --count)
                {
                    clipped[1] = buf[k + 2];
                    clipped[1].z = g_f_depthMask - buf[k + 2].z;
                    clipped[2] = buf[k + 3];
                    clipped[2].z = g_f_depthMask - buf[k + 3].z;
                    ++m_statVertices;
                    ViewAs<ENGINE>(this)->BindTexture(textureId, 0);
                    m_device->DrawPrimitive(4, 452, clipped, 3, 28);
                }
            }
        }
    }
    else
    {
        buf[0].z = g_f_depthMask - buf[0].z;
        buf[1].z = g_f_depthMask - buf[1].z;
        buf[2].z = g_f_depthMask - buf[2].z;
        ++m_statVertices;
        ViewAs<ENGINE>(this)->BindTexture(textureId, 0);
        m_device->DrawPrimitive(4, 452, buf, 3, 28);
    }
}

// ---------------------------------------------------------------------------
// 0x41D5A0: project and clip a triangle mesh, batching triangles by group.
// ---------------------------------------------------------------------------
void ENGINE_G12_RENDERER::DrawMesh(ENGINE_G12_MESH *mesh)
{
    if (mesh->triCount <= 0 || mesh->vertCount < 3)
        return;

    g_activeDepthAlphaScale = g_clipScaleB;
    int backface = (int)(mesh->flags & 1);
    int vertCount = mesh->vertCount;
    ENGINE_G12_MODEL_VERTEX *modelVertex = mesh->verts;
    ENGINE_TRANSFORMED_VERTEX *transformedVertex = g_transformedVertices;

    int vi = 0;
    do
    {
        float clipX = modelVertex->x * g_clipM00 + modelVertex->y * g_clipM01 + modelVertex->z * g_clipM02 + g_clipTx;
        float clipY = modelVertex->y * g_clipM11 + g_clipTy + modelVertex->x * g_clipM10 + modelVertex->z * g_clipM12;
        float clipZPartial = modelVertex->z * g_clipM22 + modelVertex->x * g_clipM20;
        float clipZOffset = modelVertex->y * g_clipM21 + g_clipTz;
        transformedVertex->clipX = clipX;
        float clipZ = clipZPartial + clipZOffset;
        transformedVertex->clipZ = clipZ;
        transformedVertex->clipY = clipY;
        float scaledClipX = g_planeScaleACached * clipX;
        transformedVertex->clipFlags[0] = (scaledClipX > clipZ);
        transformedVertex->clipFlags[1] = (-scaledClipX > clipZ);
        float scaledClipZ = g_planeScaleBCached * clipZ;
        transformedVertex->clipFlags[2] = (scaledClipZ < clipY);
        transformedVertex->clipFlags[3] = (-scaledClipZ > clipY);
        float invZ = g_invZScale / clipZ;
        int alphaIndex = (int)(g_activeDepthAlphaScale * clipZ);
        if (alphaIndex < 0)
            alphaIndex = 0;
        if (alphaIndex > 0xFFFF)
            alphaIndex = 0xFFFF;
        dword alpha = g_alphaRamp[alphaIndex];
        transformedVertex->color = modelVertex->color1 | (alpha << 24);
        transformedVertex->diffuse = modelVertex->color0;
        transformedVertex->texU = modelVertex->u;
        transformedVertex->texV = modelVertex->v;
        transformedVertex->invZ = invZ;
        transformedVertex->fog = g_depthFogScale * invZ;
        float scale = invZ * g_projScaleCached;
        transformedVertex->screenY = g_screenCenterY - clipY * scale;
        transformedVertex->screenX = clipX * scale + g_screenCenterX;
        ++modelVertex;
        ++transformedVertex;
    } while (++vi < vertCount);

    int outCount = 0;
    int triangleIndex = 0;
    int triCount = mesh->triCount;
    while (triangleIndex < triCount)
    {
        int group = mesh->tris[triangleIndex].group;
        while (outCount < 200 && triangleIndex < triCount && mesh->tris[triangleIndex].group == group)
        {
            m_polyCount = 3;
            ENGINE_G12_TRIANGLE *tri = &mesh->tris[triangleIndex];
            float area = 0.0f;
            bool visible = true;
            if (backface)
            {
                float ax = g_transformedVertices[tri->index[0]].clipX;
                float ay = g_transformedVertices[tri->index[0]].clipY;
                float az = g_transformedVertices[tri->index[0]].clipZ;
                float bx = g_transformedVertices[tri->index[1]].clipX;
                float by = g_transformedVertices[tri->index[1]].clipY;
                float bz = g_transformedVertices[tri->index[1]].clipZ;
                float cx = g_transformedVertices[tri->index[2]].clipX;
                float cy = g_transformedVertices[tri->index[2]].clipY;
                float cz = g_transformedVertices[tri->index[2]].clipZ;
                float termX = ((bx - ax) * (cy - ay) - (cx - ax) * (by - ay)) * az;
                float termY = ((by - ay) * (cz - az) - (cy - ay) * (bz - az)) * ax;
                float termZ = ((bz - az) * (cx - ax) - (cz - az) * (bx - ax)) * ay;
                area = termX + termY + termZ;
                if (!(area > 0.0f))
                    visible = false;
            }
            if (visible)
            {
                dword clipSum = 0;
                for (int vi = 0; vi < 3; ++vi)
                {
                    int idx = tri->index[vi];
                    const ENGINE_TRANSFORMED_VERTEX *p = &g_transformedVertices[idx];
                    dword clipFlags;
                    memcpy(&clipFlags, &p->clipFlags[0], sizeof(clipFlags));
                    clipSum += clipFlags;
                    ENGINE_G12_VERTEX *out = &g_screenVertices[outCount + vi];
                    out->x = p->screenX;
                    out->y = p->screenY;
                    out->z = p->fog;
                    out->rhw = p->invZ;
                    out->color0 = p->diffuse;
                    out->color1 = p->color;
                    out->u = p->texU;
                    out->v = p->texV;
                }
                memcpy(&g_clipCounts, &clipSum, sizeof(clipSum));
                if ((clipSum & (clipSum >> 1)) == 0)
                {
                    if (clipSum)
                    {
                        for (int j = 0; j < 3; ++j)
                        {
                            int idx = tri->index[j];
                            ENGINE_G12_MODEL_VERTEX *mv = &mesh->verts[idx];
                            m_clipX[j] = g_transformedVertices[idx].clipX;
                            m_clipY[j] = g_transformedVertices[idx].clipY;
                            m_clipZ[j] = g_transformedVertices[idx].clipZ;
                            m_polyColor0[j] = g_transformedVertices[idx].diffuse;
                            m_polyColor1[j] = g_transformedVertices[idx].color;
                            m_polyU[j] = mv->u;
                            m_polyV[j] = mv->v;
                        }
                        if (ViewAs<ENGINE>(this)->ClipPolygon())
                        {
                            int inserted = 0;
                            int rejectCount = 0;
                            for (int k = 0; k < m_polyCount; ++k)
                            {
                                if (k >= 3)
                                {
                                    int baseIndex = outCount + k + inserted;
                                    g_screenVertices[baseIndex] = g_screenVertices[outCount];
                                    g_screenVertices[baseIndex + 1] = g_screenVertices[baseIndex - 1];
                                    double invZ = g_d_one / m_clipZ[k];
                                    ENGINE_G12_VERTEX *out = &g_screenVertices[baseIndex + 2];
                                    out->x = (float)(m_projScale * m_clipX[k] * invZ + m_centerX);
                                    out->y = (float)(m_centerY - m_projScale * m_clipY[k] * invZ);
                                    out->z = (float)(g_depthFogScale / m_clipZ[k]);
                                    out->rhw = (float)invZ;
                                    out->u = m_polyU[k];
                                    out->v = m_polyV[k];
                                    out->color0 = m_polyColor0[k];
                                    out->color1 = m_polyColor1[k];
                                    if (out->x >= m_clipRight || out->x < m_clipLeft || out->y >= m_clipBottom
                                        || out->y < m_clipTop)
                                    {
                                        ++rejectCount;
                                    }
                                    inserted += 2;
                                }
                                else
                                {
                                    double invZ = g_d_one / m_clipZ[k];
                                    ENGINE_G12_VERTEX *out = &g_screenVertices[outCount + k];
                                    out->x = (float)(m_projScale * m_clipX[k] * invZ + m_centerX);
                                    out->y = (float)(m_centerY - m_projScale * m_clipY[k] * invZ);
                                    out->z = (float)(g_depthFogScale / m_clipZ[k]);
                                    out->rhw = (float)invZ;
                                    out->u = m_polyU[k];
                                    out->v = m_polyV[k];
                                    out->color0 = m_polyColor0[k];
                                    out->color1 = m_polyColor1[k];
                                    if (out->x >= m_clipRight || out->x < m_clipLeft || out->y >= m_clipBottom
                                        || out->y < m_clipTop)
                                    {
                                        ++rejectCount;
                                    }
                                }
                            }
                            if (!rejectCount)
                                outCount += 3 * (m_polyCount - 2);
                        }
                    }
                    else
                    {
                        outCount += 3;
                    }
                }
            }
            ++triangleIndex;
        }
        if (outCount > 0)
        {
            ViewAs<ENGINE>(this)->SendEntityCommand((dword)g_screenVertices, outCount, group);
            outCount = 0;
        }
    }
}

// ---------------------------------------------------------------------------
// 0x41DF50: compose the stored view matrix with an external transform.
// ---------------------------------------------------------------------------
void ENGINE_G12_RENDERER::ApplyTransform(const ENGINE_G12_MATRIX4 *matrix)
{
    float deltaX = matrix->m[3][0] - m_posX;
    float deltaY = matrix->m[3][1] - m_posY;
    float deltaZ = matrix->m[3][2] - m_posZ;
    float camRot00 = matrix->m[0][1] * m_view[1] + matrix->m[0][0] * m_view[0] + matrix->m[0][2] * m_view[2];
    m_cameraRotation[0][0] = camRot00;
    float camRot01 = m_view[2] * matrix->m[1][2] + matrix->m[1][0] * m_view[0] + matrix->m[1][1] * m_view[1];
    m_cameraRotation[0][1] = camRot01;
    float camRot02 = m_view[2] * matrix->m[2][2] + matrix->m[2][0] * m_view[0] + matrix->m[2][1] * m_view[1];
    m_cameraRotation[0][2] = camRot02;
    float camPos0 = deltaZ * m_view[2] + deltaY * m_view[1] + deltaX * m_view[0];
    m_cameraPosition[0] = camPos0;

    float camRot10 = m_view[3] * matrix->m[0][0] + matrix->m[0][2] * m_view[5] + matrix->m[0][1] * m_view[4];
    m_cameraRotation[1][0] = camRot10;
    float camRot11 = matrix->m[1][2] * m_view[5] + matrix->m[1][1] * m_view[4] + matrix->m[1][0] * m_view[3];
    m_cameraRotation[1][1] = camRot11;
    float camRot12 = matrix->m[2][2] * m_view[5] + matrix->m[2][1] * m_view[4] + matrix->m[2][0] * m_view[3];
    m_cameraRotation[1][2] = camRot12;
    float camPos1 = deltaX * m_view[3] + deltaZ * m_view[5] + deltaY * m_view[4];
    m_cameraPosition[1] = camPos1;

    float camRot20 = m_view[7] * matrix->m[0][1] + matrix->m[0][2] * m_view[8] + m_view[6] * matrix->m[0][0];
    m_cameraRotation[2][0] = camRot20;
    float camRot21 = matrix->m[1][1] * m_view[7] + matrix->m[1][2] * m_view[8] + matrix->m[1][0] * m_view[6];
    m_cameraRotation[2][1] = camRot21;
    float camRot22 = matrix->m[2][1] * m_view[7] + matrix->m[2][2] * m_view[8] + matrix->m[2][0] * m_view[6];
    m_cameraRotation[2][2] = camRot22;
    float camPos2 = deltaX * m_view[6] + deltaZ * m_view[8] + deltaY * m_view[7];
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
    g_planeScaleACached = m_projTan;
    g_planeScaleBCached = m_projAspect;
}
