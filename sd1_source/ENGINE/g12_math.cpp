#include <windows.h>
#include "g_view.h"
#include <math.h>
#include <string.h>
#include "g12_math.h"
#include "g07_geometry.h"

// Overlay views of the shared engine object for the owner-class methods called
// from G12 (G03/G01 own these implementations).
class ENGINE_CONTEXT
{
public:
    int BindTexture(int texIndex, int stage);
    dword SendEntityCommand(dword a2, int a3, dword a4);
};

// ---------------------------------------------------------------------------
// Reference constants (.rdata).
// ---------------------------------------------------------------------------
extern const float  g_f_zero = 0.0f;            // 0x4312A0
extern const double g_d_zero = 0.0;             // 0x4312A8
extern const double g_d_one = 1.0;              // 0x4312D0
extern const float  g_f_one_1 = 1.0f;           // 0x4312DC
extern const float  g_f_half = 0.5f;            // 0x43130C
extern const float  g_f_depthMask = 0.99998999f; // 0x431B50
extern const double g_d_256 = 256.0;            // 0x431B78
extern const float  g_f_minTriangleArea = 48000.0f; // 0x431B80
extern const float  g_f_areaLimit = 960000.0f;  // 0x431B84
extern const float  g_f_neg255 = -255.0f;       // 0x431B88

// ---------------------------------------------------------------------------
// Shared renderer globals.  0x4373F8 is owned here (g_invZScale); 0x437404 is
// owned by G04 (flt_437404).
// ---------------------------------------------------------------------------
float g_invZScale = 1.0f;                       // 0x4373F8
byte * g_alphaRamp = 0;                        // 0x44D710
float g_projScaleCached = 0.0f;                 // 0x44D714
float g_planeScaleACached = 0.0f;                   // 0x44D718
float g_planeScaleBCached = 0.0f;                // 0x44D71C
float g_activeDepthAlphaScale = 0.0f;                // 0x44D724
float g_clipTz = 0.0f;                             // 0x44D728
float g_clipTx = 0.0f;                             // 0x44D72C
float g_clipTy = 0.0f;                             // 0x44D730
float g_clipM01 = 0.0f;                             // 0x44D734
float g_clipM00 = 0.0f;                             // 0x44D738
float g_clipM02 = 0.0f;                             // 0x44D73C
float g_clipM11 = 0.0f;                             // 0x44FF40
float g_clipM10 = 0.0f;                             // 0x44FF44
float g_clipM12 = 0.0f;                             // 0x44FF48
float g_clipM21 = 0.0f;                             // 0x44FF4C
float g_clipM20 = 0.0f;                             // 0x44FF50
float g_clipM22 = 0.0f;                             // 0x44FF54
float g_screenCenterX = 0.0f;                   // 0x711F58
float g_screenCenterY = 0.0f;                   // 0x711F5C
ENGINE_CLIP_COUNTS g_clipCounts;               // 0x711F6C
float g_clipScaleB = 0.0f;                     // 0x711F70
ENGINE_TRANSFORMED_VERTEX g_transformedVertices[32768]; // 0x591F58
ENGINE_G12_VERTEX g_screenVertices[256];        // 0x44FF58

// ---------------------------------------------------------------------------
// 0x41B470: set camera position/angles, build the camera rotation matrix and
// derive the four frustum planes.  GeometryVec3::Set and
// GeometryLengthSquared (0x406550 and 0x406600) come from G07.
// ---------------------------------------------------------------------------
void ENGINE_G12_RENDERER::SetupCamera(float posX, float posY, float posZ,
                                      float angleX, float angleY, float angleZ)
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

    float v11 = sinZ * sinX;
    m_view[0] = sinY * v11 + cosZ * cosY;
    m_view[1] = sinZ * cosX;
    m_view[2] = cosY * v11 - cosZ * sinY;
    float v48 = cosZ * sinX;
    m_view[3] = sinY * v48 - sinZ * cosY;
    m_view[4] = cosZ * cosX;
    m_view[5] = cosY * v48 + sinZ * sinY;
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

    float z = m_projInvTan;
    float b = m_projAspect;
    float v53 = -z;
    float v54 = -b;
    float v49 = v53;
    float v51 = b;
    float v67 = v53;
    float v15 = v54 - v51;
    float v16 = v53 - v53;
    float v17 = v51 * v53 - v53 * v54;
    float norm = sqrt(v15 * v15 + v17 * v17 + v16 * v16);
    GeometryVec3 temp;
    GeometryVec3 * pvec = temp.Set(v15 / norm, v16 / norm, v17 / norm);
    m_frustum[0].x = pvec->m_x;
    m_frustum[0].y = pvec->m_y;
    m_frustum[0].z = pvec->m_z;

    float v19 = m_projInvTan;
    v53 = v19;
    float v21 = m_projAspect;
    v54 = v21;
    float v60 = v54;
    float v63 = v53;
    float v22 = v51 - v54;
    float v23 = v53 - v67;
    float v24 = v54 * v49 - v51 * v53;
    float norm2 = sqrt(v22 * v22 + v24 * v24 + v23 * v23);
    pvec = temp.Set(v22 / norm2, v23 / norm2, v24 / norm2);
    m_frustum[3].x = pvec->m_x;
    m_frustum[3].y = pvec->m_y;
    m_frustum[3].z = pvec->m_z;

    float v50 = m_projInvTan;
    float v26 = m_projAspect;
    float v52 = -v26;
    float v27 = v60 - v52;
    float v28 = v50 - v63;
    float v29 = v52 * v53 - v54 * v50;
    float norm3 = sqrt(v29 * v29 + v28 * v28 + v27 * v27);
    pvec = temp.Set(v27 / norm3, v28 / norm3, v29 / norm3);
    m_frustum[1].x = pvec->m_x;
    m_frustum[1].y = pvec->m_y;
    m_frustum[1].z = pvec->m_z;

    float v31 = -m_projInvTan;
    float v32 = -m_projAspect;
    float v56 = v52 - v32;
    float v57 = v31 - v50;
    float v58 = v32 * v50 - v52 * v31;
    temp.m_x = v56;
    temp.m_y = v57;
    temp.m_z = v58;
    float norm4 = (float)sqrt(GeometryLengthSquared(&temp.m_x));
    pvec = temp.Set(v56 / norm4, v57 / norm4, v58 / norm4);
    m_frustum[2].x = pvec->m_x;
    m_frustum[2].y = pvec->m_y;
    m_frustum[2].z = pvec->m_z;
}

// ---------------------------------------------------------------------------
// 0x41B870: update the orientation matrix and the combined world-to-clip
// transform from the current position and angles.
// ---------------------------------------------------------------------------
void ENGINE_G12_RENDERER::UpdateCamera(float posX, float posY, float posZ,
                                       float angleX, float angleY, float angleZ)
{
    float cY = cos(angleY);
    float sY = sin(angleY);
    float cX = cos(angleX);
    float sX = sin(angleX);
    float cZ = cos(angleZ);
    float sZ = sin(angleZ);

    float t1 = sZ * sX;
    float r00 = t1 * sY + cZ * cY;
    m_orient[0] = r00;
    float r10 = cZ * sX;
    float r01 = r10 * sY - sZ * cY;
    m_orient[1] = r01;
    float r11 = cX * sY;
    m_orient[2] = r11;
    float r12 = sZ * cX;
    m_orient[3] = r12;
    float r22 = cZ * cX;
    m_orient[4] = r22;
    float r21 = -sX;
    m_orient[5] = r21;
    float r02 = t1 * cY - cZ * sY;
    m_orient[6] = r02;
    float r13 = r10 * cY + sZ * sY;
    m_orient[7] = r13;
    float r23 = cY * cX;
    m_orient[8] = r23;

    float dx = posX - m_posX;
    float dy = posY - m_posY;
    float dz = posZ - m_posZ;

    float c00 = r00 * m_view[0] + r12 * m_view[1] + r02 * m_view[2];
    m_cameraRotation[0][0] = c00;
    float c01 = r01 * m_view[0] + r22 * m_view[1] + r13 * m_view[2];
    m_cameraRotation[0][1] = c01;
    float c02 = r11 * m_view[0] + r21 * m_view[1] + r23 * m_view[2];
    m_cameraRotation[0][2] = c02;
    float c03 = dy * m_view[1] + dx * m_view[0] + dz * m_view[2];
    m_cameraPosition[0] = c03;

    float c10 = r12 * m_view[3] + r02 * m_view[4] + r00 * m_view[5];
    m_cameraRotation[1][0] = c10;
    float c11 = r22 * m_view[3] + r13 * m_view[4] + r01 * m_view[5];
    m_cameraRotation[1][1] = c11;
    float c12 = r21 * m_view[3] + r23 * m_view[4] + r11 * m_view[5];
    m_cameraRotation[1][2] = c12;
    float c13 = dy * m_view[3] + dz * m_view[4] + dx * m_view[5];
    m_cameraPosition[1] = c13;

    float c20 = r02 * m_view[8] + r00 * m_view[6] + r12 * m_view[7];
    m_cameraRotation[2][0] = c20;
    float c21 = r13 * m_view[8] + r01 * m_view[6] + r22 * m_view[7];
    m_cameraRotation[2][1] = c21;
    float c22 = r23 * m_view[8] + r11 * m_view[6] + r21 * m_view[7];
    m_cameraRotation[2][2] = c22;
    float c23 = dz * m_view[8] + dx * m_view[6] + dy * m_view[7];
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
// 0x41BC40: update the camera from an external matrix (useMatrix != 0) or
// consume the matrix as the new camera orientation/position.
// ---------------------------------------------------------------------------
void ENGINE_G12_RENDERER::ApplyCamera(float posX, float posY, float posZ,
                                      float angleX, float angleY, float angleZ,
                                      ENGINE_G12_MATRIX4 * matrix, int useMatrix)
{
    float cY = cos(angleY);
    float sY = sin(angleY);
    float cX = cos(angleX);
    float sX = sin(angleX);
    float cZ = cos(angleZ);
    float sZ = sin(angleZ);

    float v13 = sZ * sX;
    float r00 = v13 * sY + cZ * cY;
    m_orient[0] = r00;
    float r10 = sZ * cX;
    m_orient[1] = r10;
    float r02 = v13 * cY - cZ * sY;
    m_orient[2] = r02;
    float v14 = cZ * sX;
    float r01 = v14 * sY - sZ * cY;
    m_orient[3] = r01;
    float r11 = cZ * cX;
    m_orient[4] = r11;
    float r13 = v14 * cY + sZ * sY;
    m_orient[5] = r13;
    float r20 = sY * cX;
    m_orient[6] = r20;
    float r21 = -sX;
    m_orient[7] = r21;
    float r23 = cY * cX;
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

    float O0 = m_orient[0];
    float O1 = m_orient[1];
    float O2 = m_orient[2];
    float O3 = m_orient[3];
    float O4 = m_orient[4];
    float O5 = m_orient[5];
    float O6 = m_orient[6];
    float O7 = m_orient[7];
    float O8 = m_orient[8];

    float c00 = m_view[2] * O6 + O0 * m_view[0] + m_view[1] * O3;
    m_cameraRotation[0][0] = c00;
    float c01 = m_view[1] * O4 + O7 * m_view[2] + O1 * m_view[0];
    m_cameraRotation[0][1] = c01;
    float c02 = O2 * m_view[0] + O8 * m_view[2] + m_view[1] * O5;
    m_cameraRotation[0][2] = c02;
    float c03 = dy * m_view[1] + dz * m_view[2] + dx * m_view[0];
    m_cameraPosition[0] = c03;

    float c10 = O0 * m_view[3] + m_view[5] * O6 + m_view[4] * O3;
    m_cameraRotation[1][0] = c10;
    float c11 = m_view[4] * O4 + O7 * m_view[5] + m_view[3] * O1;
    m_cameraRotation[1][1] = c11;
    float c12 = O2 * m_view[3] + m_view[5] * O8 + m_view[4] * O5;
    m_cameraRotation[1][2] = c12;
    float c13 = dy * m_view[4] + dz * m_view[5] + dx * m_view[3];
    m_cameraPosition[1] = c13;

    float c20 = m_view[8] * O6 + O0 * m_view[6] + O3 * m_view[7];
    m_cameraRotation[2][0] = c20;
    float c21 = m_view[6] * O1 + m_view[8] * O7 + m_view[7] * O4;
    m_cameraRotation[2][1] = c21;
    float c22 = m_view[8] * O8 + m_view[7] * O5 + m_view[6] * O2;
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
static dword LerpColor(dword prev, dword cur, double t)
{
    int a = (int)((double)((int)(prev >> 24) - (int)(cur >> 24)) * t
                  + (double)(int)(cur >> 24));
    int g = (int)((double)((int)(prev & 0xFF00) - (int)(cur & 0xFF00)) * t
                  + (double)(int)(cur & 0xFF00));
    int b = (int)((double)((int)(prev & 0xFF) - (int)(cur & 0xFF)) * t
                  + (double)(int)(cur & 0xFF));
    int r = (int)((double)((int)(prev & 0xFF0000) - (int)(cur & 0xFF0000)) * t
                  + (double)(int)(cur & 0xFF0000));
    return ((dword)a << 24) | ((dword)r & 0xFF0000) |
           ((dword)g & 0xFF00) | ((dword)b & 0xFF);
}

int __stdcall ClipPolygonVertices(ENGINE_G12_VERTEX * verts,
                                  const float * plane, float distance,
                                  int count)
{
    int negativeCount = 0;
    for (int i = 0; i < count; ++i)
    {
        float v = verts[i].x * plane[0] + verts[i].z * plane[2] +
                  plane[1] * verts[i].y - distance;
        if (v < g_d_zero)
            ++negativeCount;
    }
    if (negativeCount == count || negativeCount == 0)
        return negativeCount;

    int current = 0;
    float curDist = 0.0f;
    float prevDist = 0.0f;
    int prevIndex = 0;
    for (;;)
    {
        curDist = verts[current].x * plane[0] + verts[current].z * plane[2] +
                  plane[1] * verts[current].y - distance;
        if (curDist > g_d_zero)
        {
            prevIndex = current - 1;
            if (current < 1)
                prevIndex = count - 1;
            prevDist = verts[prevIndex].x * plane[0] +
                       verts[prevIndex].z * plane[2] +
                       plane[1] * verts[prevIndex].y - distance;
            if (prevDist <= g_d_zero)
                break;
        }
        if (++current >= count)
            return count;
    }

    int firstIndex = current;
    float t = curDist / (curDist - prevDist);
    ENGINE_G12_VERTEX * prev = &verts[prevIndex];
    ENGINE_G12_VERTEX * cur = &verts[current];
    ENGINE_G12_VERTEX outA;
    outA.x = (prev->x - cur->x) * t + cur->x;
    outA.y = (prev->y - cur->y) * t + cur->y;
    outA.z = (prev->z - cur->z) * t + cur->z;
    outA.u = (prev->u - cur->u) * t + cur->u;
    outA.v = (prev->v - cur->v) * t + cur->v;
    outA.rhw = 0.5f;
    outA.color0 = LerpColor(prev->color0, cur->color0, t);
    outA.color1 = LerpColor(prev->color1, cur->color1, t);

    int nextUnwrapped = current + 1;
    int nextIndex = nextUnwrapped;
    if (nextIndex >= count)
        nextIndex = 0;
    int remaining = count;
    int next = nextIndex;
    float nextDist = verts[next].x * plane[0] + verts[next].z * plane[2] +
                     plane[1] * verts[next].y - distance;

    if (nextDist > g_d_zero)
    {
        for (int j = remaining - 1; ; --j)
        {
            int removed = next;
            ++next;
            if (next >= remaining)
                next = 0;
            nextDist = verts[next].x * plane[0] + verts[next].z * plane[2] +
                       plane[1] * verts[next].y - distance;
            if (nextDist <= g_f_zero)
                break;
            if (removed < j)
            {
                int dst = removed;
                int n = j - removed;
                do
                {
                    verts[dst] = verts[dst + 1];
                    ++dst;
                    --n;
                }
                while (n);
            }
            --remaining;
            if (removed < firstIndex)
                --firstIndex;
            if (removed < next)
                --next;
        }
    }
    else
    {
        if (remaining > next)
        {
            int dst = remaining;
            int n = remaining - next;
            do
            {
                verts[dst] = verts[dst - 1];
                --dst;
                --n;
            }
            while (n);
        }
        if (firstIndex > next)
            firstIndex = nextUnwrapped;
        ++remaining;
    }

    int secondPrev = next - 1;
    if (secondPrev < 0)
        secondPrev = remaining - 1;
    ENGINE_G12_VERTEX * va = &verts[next];
    ENGINE_G12_VERTEX * vb = &verts[secondPrev];
    float da = va->x * plane[0] + va->z * plane[2] + plane[1] * va->y - distance;
    float db = vb->x * plane[0] + vb->z * plane[2] + plane[1] * vb->y - distance;
    float t2 = da / (da - db);
    ENGINE_G12_VERTEX outB;
    outB.x = (vb->x - va->x) * t2 + va->x;
    outB.y = (vb->y - va->y) * t2 + va->y;
    outB.z = (vb->z - va->z) * t2 + va->z;
    outB.u = (vb->u - va->u) * t2 + va->u;
    outB.v = (vb->v - va->v) * t2 + va->v;
    outB.rhw = 0.5f;
    outB.color0 = LerpColor(vb->color0, va->color0, t2);
    outB.color1 = LerpColor(vb->color1, va->color1, t2);

    verts[firstIndex] = outA;
    int secondIndex = firstIndex + 1;
    if (secondIndex >= remaining)
        secondIndex = 0;
    verts[secondIndex] = outB;
    return remaining;
}

// ---------------------------------------------------------------------------
// 0x41C170: project and render a clipped screen polygon.
// ---------------------------------------------------------------------------
void ENGINE_G12_RENDERER::DrawClippedPolygon(int textureId,
                                             const ENGINE_G12_VERTEX * verts,
                                             int mode)
{
    m_device->SetRenderState(22, 1);
    g_clipCounts.plane0 = 0;
    g_clipCounts.plane1 = 0;
    g_clipCounts.plane2 = 0;
    g_clipCounts.plane3 = 0;
    m_polyCount = 3;

    for (int i = 0; i < 3; ++i)
    {
        const ENGINE_G12_VERTEX * p = &verts[i];
        float dx = p->x - m_posX;
        float dy = p->y - m_posY;
        float dz = p->z - m_posZ;
        m_clipX[i] = dx * m_view[0] + dz * m_view[2] + dy * m_view[1];
        m_clipY[i] = dx * m_view[3] + dz * m_view[5] + dy * m_view[4];
        float v11 = dx * m_view[6] + dz * m_view[8] + dy * m_view[7];
        m_clipZ[i] = v11;

        double v12 = m_projTan * m_clipX[i];
        if (v11 < v12)
            ++g_clipCounts.plane0;
        if (v11 < -v12)
            ++g_clipCounts.plane1;
        double v13 = v11 * m_projAspect;
        if (v13 < m_clipY[i])
            ++g_clipCounts.plane2;
        if (-v13 > m_clipY[i])
            ++g_clipCounts.plane3;

        m_polyU[i] = p->u;
        m_polyV[i] = p->v;
        m_polyColor0[i] = p->color0;
        dword color1 = p->color1;
        m_polyColor1[i] = color1;

        if (mode == 1)
        {
            __int64 idx = (__int64)(m_clipZ[i] * g_d_256);
            int alphaIndex;
            if ((int)idx >= 0)
            {
                alphaIndex = (int)idx;
                if (alphaIndex > 0xFFFF)
                    alphaIndex = 0xFFFF;
            }
            else
            {
                alphaIndex = 0;
            }
            m_polyColor1[i] = color1 | ((dword)g_alphaRamp[alphaIndex] << 24);
        }
    }

    int result = m_polyCount;
    if (g_clipCounts.plane0 != result &&
        g_clipCounts.plane1 != result &&
        g_clipCounts.plane2 != result &&
        g_clipCounts.plane3 != result)
    {
        int allZero = (g_clipCounts.plane0 == 0 &&
                       g_clipCounts.plane1 == 0 &&
                       g_clipCounts.plane2 == 0 &&
                       g_clipCounts.plane3 == 0);
        if (!allZero)
        {
            if (!ViewAs<ENGINE>(this)->ClipPolygon())
                return;
        }

        result = m_polyCount;
        int inserted = 0;
        int rejectCount = 0;
        if (result > 0)
        {
            for (int i = 0; i < result; ++i)
            {
                if (result <= 3 || i < 3)
                {
                    double invZ = g_d_one / m_clipZ[i];
                    ENGINE_G12_VERTEX * out = &g_screenVertices[i];
                    out->x = (float)(m_projScale * m_clipX[i] * invZ + m_centerX);
                    out->y = (float)(m_centerY - m_projScale * invZ * m_clipY[i]);
                    out->z = (float)(flt_437404 / m_clipZ[i]);
                    out->rhw = (float)invZ;
                    out->u = m_polyU[i];
                    out->v = m_polyV[i];
                    out->color0 = m_polyColor0[i];
                    out->color1 = m_polyColor1[i];
                    if (out->x >= m_clipRight || out->x < m_clipLeft ||
                        out->y >= m_clipBottom || out->y < m_clipTop)
                    {
                        ++rejectCount;
                    }
                }
                else
                {
                    int base = i + inserted;
                    g_screenVertices[base] = g_screenVertices[0];
                    g_screenVertices[base + 1] = g_screenVertices[base - 1];
                    double invZ = g_d_one / m_clipZ[i];
                    ENGINE_G12_VERTEX * out = &g_screenVertices[base + 2];
                    out->x = (float)(m_projScale * m_clipX[i] * invZ + m_centerX);
                    out->y = (float)(m_centerY - m_projScale * invZ * m_clipY[i]);
                    out->z = (float)(flt_437404 / m_clipZ[i]);
                    out->rhw = (float)invZ;
                    out->u = m_polyU[i];
                    out->v = m_polyV[i];
                    out->color0 = m_polyColor0[i];
                    out->color1 = m_polyColor1[i];
                    if (out->x >= m_clipRight || out->x < m_clipLeft ||
                        out->y >= m_clipBottom || out->y < m_clipTop)
                    {
                        ++rejectCount;
                    }
                    inserted += 2;
                }
                result = m_polyCount;
            }
            if (rejectCount != 0)
                return;
        }
        int drawCount = 3 * result - 6;
        m_statVertices += drawCount / 3;
        ViewAs<ENGINE_CONTEXT>(this)->BindTexture(textureId, 0);
        m_device->DrawPrimitive(4, 452, g_screenVertices, drawCount, 28);
    }
}

// ---------------------------------------------------------------------------
// 0x41C600: render a textured, alpha-blended screen quad from a sprite grid.
// ---------------------------------------------------------------------------
void ENGINE_G12_RENDERER::DrawGridSprite(float x, float y, float z,
                                         float size, int layer, float alpha,
                                         int columns, int rows, int frame)
{
    int cell = frame % (rows * columns);
    float invColumns = g_f_one_1 / columns;
    int sheet = frame / (rows * columns);
    float invRows = g_f_one_1 / rows;
    int sheetLayer = sheet + layer;
    float u0 = (float)(cell % columns) * invColumns;
    float v0 = (float)(cell / columns) * invRows;

    m_device->SetRenderState(22, 1);

    float dz = z - m_posZ;
    float dy = y - m_posY;
    float dx = x - m_posX;
    float tx = dx * m_view[0] + dy * m_view[1] + dz * m_view[2];
    float ty = dx * m_view[3] + dy * m_view[4] + dz * m_view[5];
    float tz = dx * m_view[6] + dy * m_view[7] + dz * m_view[8];
    if (tz >= g_f_zero)
    {
        float halfSize = size * m_projScale;
        g_screenVertices[0].u = u0;
        g_screenVertices[0].v = v0;
        float halfWidth = halfSize * g_f_half / tz;
        float cx = tx * m_projScale / tz + m_centerX;
        float cy = m_centerY - ty * m_projScale / tz;
        g_screenVertices[0].x = cx - halfWidth;
        g_screenVertices[0].y = cy - halfWidth;
        g_screenVertices[0].z = flt_437404 / tz;
        g_screenVertices[0].rhw = g_f_one_1 / tz;
        g_screenVertices[0].color0 =
            (dword)0xFFFFFF - ((dword)(int)(alpha * g_f_neg255) << 24);
        g_screenVertices[0].color1 = 0xFF000000;

        g_screenVertices[2] = g_screenVertices[0];
        g_screenVertices[2].x = cx + halfWidth;
        g_screenVertices[2].y = cy + halfWidth;
        g_screenVertices[2].v = v0 + invRows;
        g_screenVertices[2].u = u0 + invColumns;

        float width = (float)m_screenWidth;
        if (width > g_screenVertices[0].x &&
            g_screenVertices[2].x >= g_f_zero &&
            g_screenVertices[0].y < m_clipBottom &&
            g_screenVertices[2].y >= m_clipTop)
        {
            if (g_screenVertices[0].x < m_clipLeft)
            {
                float newX = m_clipLeft + g_f_half;
                g_screenVertices[0].u =
                    (newX - g_screenVertices[0].x) * invColumns * g_f_half /
                    halfWidth + u0;
                g_screenVertices[0].x = newX;
            }
            if (g_screenVertices[0].y < m_clipTop)
            {
                float newY = m_clipTop + g_f_half;
                g_screenVertices[0].v =
                    (newY - g_screenVertices[0].y) * invRows * g_f_half /
                    halfWidth + v0;
                g_screenVertices[0].y = newY;
            }

            for (int i = 1; i < 6; ++i)
            {
                if (i != 2)
                    g_screenVertices[i] = g_screenVertices[0];
            }

            if (g_screenVertices[2].x > m_clipRight)
            {
                float uRight = u0 + invColumns;
                g_screenVertices[2].u =
                    uRight - (g_screenVertices[2].x - m_clipRight + g_f_half) *
                    invColumns * g_f_half / halfWidth;
                g_screenVertices[2].x = m_clipRight - g_f_half;
            }
            if (g_screenVertices[2].y > m_clipBottom)
            {
                float vBottom = v0 + invRows;
                g_screenVertices[2].v =
                    vBottom - (g_screenVertices[2].y - m_clipBottom + g_f_half) *
                    invRows * g_f_half / halfWidth;
                g_screenVertices[2].y = m_clipBottom - g_f_half;
            }

            g_screenVertices[1].x = g_screenVertices[2].x;
            g_screenVertices[1].u = g_screenVertices[2].u;
            g_screenVertices[4] = g_screenVertices[2];
            g_screenVertices[5].y = g_screenVertices[2].y;
            g_screenVertices[5].v = g_screenVertices[2].v;

            float area = (g_screenVertices[2].y - g_screenVertices[0].y) *
                         (g_screenVertices[2].x - g_screenVertices[0].x) -
                         (g_screenVertices[1].y - g_screenVertices[0].y) *
                         (g_screenVertices[2].x - g_screenVertices[0].x);
            if (dword_44D5CC < g_f_areaLimit ||
                area < g_f_minTriangleArea)
            {
                m_statVertices += 2;
                ViewAs<ENGINE_CONTEXT>(this)->BindTexture(sheetLayer, 0);
                m_device->DrawPrimitive(4, 452, g_screenVertices, 6, 28);
                dword_44D5CC += area;
            }
        }
    }
}

// ---------------------------------------------------------------------------
// 0x41D160: draw a textured screen triangle (clipping it when any vertex
// falls outside the screen).
// ---------------------------------------------------------------------------
void ENGINE_G12_RENDERER::DrawProjectedTriangles(const ENGINE_G12_VERTEX * verts,
                                                 int textureId)
{
    m_device->SetRenderState(22, 1);
    ENGINE_G12_VERTEX buf[8];
    memcpy(&buf[0], &verts[0], sizeof(ENGINE_G12_VERTEX));
    memcpy(&buf[1], &verts[1], sizeof(ENGINE_G12_VERTEX));
    memcpy(&buf[2], &verts[2], sizeof(ENGINE_G12_VERTEX));

    float width = (float)m_screenWidth;
    float height = (float)m_screenHeight;
    if (buf[0].x < g_f_zero || buf[0].x > width ||
        buf[1].x < g_f_zero || buf[1].x > width ||
        buf[2].x < g_f_zero || buf[2].x > width ||
        buf[0].y < g_f_zero || buf[0].y > height ||
        buf[1].y < g_f_zero || buf[1].y > height ||
        buf[2].y < g_f_zero || buf[2].y > height)
    {
        ENGINE_G12_VERTEX clipped[3];
        float plane[3];
        plane[0] = 1.0f;
        plane[1] = 0.0f;
        plane[2] = 0.0f;
        int count = ClipPolygonVertices(buf, plane, (float)m_screenWidth, 3);
        if (count)
        {
            plane[0] = -1.0f;
            plane[1] = 0.0f;
            plane[2] = 0.0f;
            count = ClipPolygonVertices(buf, plane, 0.0f, count);
        }
        if (count)
        {
            plane[0] = 0.0f;
            plane[1] = 1.0f;
            plane[2] = 0.0f;
            count = ClipPolygonVertices(buf, plane, (float)m_screenHeight, count);
        }
        if (count)
        {
            plane[0] = 0.0f;
            plane[1] = -1.0f;
            plane[2] = 0.0f;
            count = ClipPolygonVertices(buf, plane, 0.0f, count);
        }

        if (count)
        {
            for (int k = 0; k < 3; ++k)
            {
                clipped[k] = buf[k];
                clipped[k].z = g_f_depthMask - clipped[k].z;
            }
            ++m_statVertices;
            ViewAs<ENGINE_CONTEXT>(this)->BindTexture(textureId, 0);
            m_device->DrawPrimitive(4, 452, clipped, 3, 28);
            if (count > 3)
            {
                int extra = count - 3;
                for (int k = 0; k < extra; ++k)
                {
                    clipped[1] = buf[k + 2];
                    clipped[1].z = g_f_depthMask - clipped[1].z;
                    clipped[2] = buf[k + 3];
                    clipped[2].z = g_f_depthMask - clipped[2].z;
                    ++m_statVertices;
                    ViewAs<ENGINE_CONTEXT>(this)->BindTexture(textureId, 0);
                    m_device->DrawPrimitive(4, 452, clipped, 3, 28);
                }
            }
        }
    }
    else
    {
        for (int k = 0; k < 3; ++k)
            buf[k].z = g_f_depthMask - buf[k].z;
        ++m_statVertices;
        ViewAs<ENGINE_CONTEXT>(this)->BindTexture(textureId, 0);
        m_device->DrawPrimitive(4, 452, buf, 3, 28);
    }
}

// ---------------------------------------------------------------------------
// 0x41D5A0: project and clip a triangle mesh, batching triangles by group.
// ---------------------------------------------------------------------------
void ENGINE_G12_RENDERER::DrawMesh(ENGINE_G12_MESH * mesh)
{
    if (mesh->triCount <= 0 || mesh->vertCount < 3)
        return;

    g_activeDepthAlphaScale = g_clipScaleB;
    int backface = (int)(mesh->flags & 1);
    int vertCount = mesh->vertCount;
    ENGINE_G12_MODEL_VERTEX * v = mesh->verts;
    ENGINE_TRANSFORMED_VERTEX * pv = g_transformedVertices;

    int vi = 0;
    do
    {
        float v8 = v->x * g_clipM00 + v->y * g_clipM01 + v->z * g_clipM02 + g_clipTx;
        float v6 = v->y * g_clipM11 + g_clipTy + v->x * g_clipM10 + v->z * g_clipM12;
        float v7 = v->z * g_clipM22 + v->x * g_clipM20;
        float v9 = v->y * g_clipM21 + g_clipTz;
        pv->clipX = v8;
        float v13 = v7 + v9;
        pv->clipZ = v13;
        pv->clipY = v6;
        float v15 = g_planeScaleACached * v8;
        pv->clipFlags[0] = (v15 > v13);
        pv->clipFlags[1] = (-v15 > v13);
        float v16 = g_planeScaleBCached * v13;
        pv->clipFlags[2] = (v16 < v6);
        pv->clipFlags[3] = (-v16 > v6);
        float invZ = g_invZScale / v13;
        int alphaIndex = (int)(g_activeDepthAlphaScale * v13);
        if (alphaIndex < 0)
            alphaIndex = 0;
        if (alphaIndex > 0xFFFF)
            alphaIndex = 0xFFFF;
        dword alpha = g_alphaRamp[alphaIndex];
        pv->color = v->color1 | (alpha << 24);
        pv->diffuse = v->color0;
        pv->texU = v->u;
        pv->texV = v->v;
        pv->invZ = invZ;
        pv->fog = flt_437404 * invZ;
        float scale = invZ * g_projScaleCached;
        pv->screenY = g_screenCenterY - v6 * scale;
        pv->screenX = v8 * scale + g_screenCenterX;
        ++v;
        ++pv;
    }
    while (++vi < vertCount);

    int outCount = 0;
    int triangleIndex = 0;
    int triCount = mesh->triCount;
    while (triangleIndex < triCount)
    {
        int group = mesh->tris[triangleIndex].group;
        while (outCount < 200 && triangleIndex < triCount &&
               mesh->tris[triangleIndex].group == group)
        {
            m_polyCount = 3;
            ENGINE_G12_TRIANGLE * tri = &mesh->tris[triangleIndex];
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
                    const ENGINE_TRANSFORMED_VERTEX * p = &g_transformedVertices[idx];
                    dword clipFlags;
                    memcpy(&clipFlags, &p->clipFlags[0], sizeof(clipFlags));
                    clipSum += clipFlags;
                    ENGINE_G12_VERTEX * out = &g_screenVertices[outCount + vi];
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
                            ENGINE_G12_MODEL_VERTEX * mv = &mesh->verts[idx];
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
                                    ENGINE_G12_VERTEX * out = &g_screenVertices[baseIndex + 2];
                                    out->x = (float)(m_projScale * m_clipX[k] * invZ + m_centerX);
                                    out->y = (float)(m_centerY - m_projScale * m_clipY[k] * invZ);
                                    out->z = (float)(flt_437404 / m_clipZ[k]);
                                    out->rhw = (float)invZ;
                                    out->u = m_polyU[k];
                                    out->v = m_polyV[k];
                                    out->color0 = m_polyColor0[k];
                                    out->color1 = m_polyColor1[k];
                                    if (out->x >= m_clipRight ||
                                        out->x < m_clipLeft ||
                                        out->y >= m_clipBottom ||
                                        out->y < m_clipTop)
                                    {
                                        ++rejectCount;
                                    }
                                    inserted += 2;
                                }
                                else
                                {
                                    double invZ = g_d_one / m_clipZ[k];
                                    ENGINE_G12_VERTEX * out = &g_screenVertices[outCount + k];
                                    out->x = (float)(m_projScale * m_clipX[k] * invZ + m_centerX);
                                    out->y = (float)(m_centerY - m_projScale * m_clipY[k] * invZ);
                                    out->z = (float)(flt_437404 / m_clipZ[k]);
                                    out->rhw = (float)invZ;
                                    out->u = m_polyU[k];
                                    out->v = m_polyV[k];
                                    out->color0 = m_polyColor0[k];
                                    out->color1 = m_polyColor1[k];
                                    if (out->x >= m_clipRight ||
                                        out->x < m_clipLeft ||
                                        out->y >= m_clipBottom ||
                                        out->y < m_clipTop)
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
            ViewAs<ENGINE_CONTEXT>(this)->SendEntityCommand((dword)g_screenVertices, outCount, group);
            outCount = 0;
        }
    }
}

// ---------------------------------------------------------------------------
// 0x41DF50: compose the stored view matrix with an external transform.
// ---------------------------------------------------------------------------
void ENGINE_G12_RENDERER::ApplyTransform(const ENGINE_G12_MATRIX4 * matrix)
{
    float v32 = matrix->m[3][0] - m_posX;
    float v21 = matrix->m[3][1] - m_posY;
    float v20 = matrix->m[3][2] - m_posZ;
    float v3 = matrix->m[0][1] * m_view[1] +
               matrix->m[0][0] * m_view[0] +
               matrix->m[0][2] * m_view[2];
    m_cameraRotation[0][0] = v3;
    float v22 = m_view[2] * matrix->m[1][2] +
                matrix->m[1][0] * m_view[0] +
                matrix->m[1][1] * m_view[1];
    m_cameraRotation[0][1] = v22;
    float v23 = m_view[2] * matrix->m[2][2] +
                matrix->m[2][0] * m_view[0] +
                matrix->m[2][1] * m_view[1];
    m_cameraRotation[0][2] = v23;
    float v24 = v20 * m_view[2] + v21 * m_view[1] + v32 * m_view[0];
    m_cameraPosition[0] = v24;

    float v25 = m_view[3] * matrix->m[0][0] +
                matrix->m[0][2] * m_view[5] +
                matrix->m[0][1] * m_view[4];
    m_cameraRotation[1][0] = v25;
    float v26 = matrix->m[1][2] * m_view[5] +
                matrix->m[1][1] * m_view[4] +
                matrix->m[1][0] * m_view[3];
    m_cameraRotation[1][1] = v26;
    float v27 = matrix->m[2][2] * m_view[5] +
                matrix->m[2][1] * m_view[4] +
                matrix->m[2][0] * m_view[3];
    m_cameraRotation[1][2] = v27;
    float v4 = v32 * m_view[3];
    float v5 = v20 * m_view[5];
    float v6 = v4 + v5;
    float v7 = v21 * m_view[4];
    float v28 = v6 + v7;
    m_cameraPosition[1] = v28;

    float v29 = m_view[7] * matrix->m[0][1] +
                matrix->m[0][2] * m_view[8] +
                m_view[6] * matrix->m[0][0];
    m_cameraRotation[2][0] = v29;
    float v30 = matrix->m[1][1] * m_view[7] +
                matrix->m[1][2] * m_view[8] +
                matrix->m[1][0] * m_view[6];
    m_cameraRotation[2][1] = v30;
    float v31 = matrix->m[2][1] * m_view[7] +
                matrix->m[2][2] * m_view[8] +
                matrix->m[2][0] * m_view[6];
    m_cameraRotation[2][2] = v31;
    float v12 = v32 * m_view[6];
    float v13 = v20 * m_view[8];
    float v14 = v12 + v13;
    float v15 = v21 * m_view[7];
    float v33 = v14 + v15;
    m_cameraPosition[2] = v33;

    g_clipM02 = v23;
    g_clipM10 = v25;
    g_clipM12 = v27;
    g_clipM20 = v29;
    g_clipM01 = v22;
    g_clipTx = v24;
    g_clipM11 = v26;
    g_clipTy = v28;
    g_clipM22 = v31;
    g_clipM21 = v30;
    g_projScaleCached = m_projScale;
    g_screenCenterY = m_centerY;
    g_clipTz = v33;
    g_clipM00 = v3;
    g_screenCenterX = m_centerX;
    g_planeScaleACached = m_projTan;
    g_planeScaleBCached = m_projAspect;
}
