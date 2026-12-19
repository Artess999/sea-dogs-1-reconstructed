#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "SHELF.h"

static void __fastcall GenerateHeights(int x1, int y1, int x2, int y2);

__declspec(dllexport) Entity * CreateEntity()
{
    return new SHELF;
}

dword SHELF::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_service)
        return 0;

    m_texture = (long)m_service->v06((char *)"shelf.tf");
    m_flags = 0x41;
    return 1;
}

SHELF::SHELF()
{
    m_10 = -1;
    m_94 = 0.5f;
    m_98 = 0.5f;
    m_9C = 1.0f;
    m_A0 = 0;
    m_B0 = 0x10;
    m_AC = 0.5f;
    m_mesh.mode = 0;
    m_mesh.m_14 = 0;
    m_mesh.m_18 = 0;
    m_mesh.vertexCount = 357;
    m_mesh.triangleCount = 640;
    m_mesh.vertices = new SHELF_VERTEX[m_mesh.vertexCount];
    m_mesh.triangles = new SHELF_TRIANGLE[m_mesh.triangleCount];

    g_height = new byte[0x10000];
    memset(g_height, 0, 0x10000);
    srand(0x777);
    g_height[0] = 0;
    GenerateHeights(0, 0, 256, 256);

    byte * p = g_height;
    for (int y = 0; y < 256; ++y)
    {
        for (int x = 0; x < 256; ++x)
        {
            p[(((y) & 0xFF) << 8) + ((x) & 0xFF)] =
                (byte)((p[(((y + 1) & 0xFF) << 8) + ((x) & 0xFF)] +
                        p[(((y - 1) & 0xFF) << 8) + ((x) & 0xFF)] +
                        p[(((y) & 0xFF) << 8) + ((x + 1) & 0xFF)] +
                        p[(((y) & 0xFF) << 8) + ((x - 1) & 0xFF)]) >> 2);
        }
    }
}

// Module-global zero vector, initialised through an inline helper so the
// compiler emits its dynamic initializer beside the module functions.
inline SHELF_VEC3 MakeZeroVec()
{
    SHELF_VEC3 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    return v;
}

static SHELF_VEC3 g_zero = MakeZeroVec();

byte * g_height;

static inline SHELF_VEC3 operator + (const SHELF_VEC3 & a,
                                     const SHELF_VEC3 & b)
{
    SHELF_VEC3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline SHELF_VEC3 operator * (const SHELF_VEC3 & a, float f)
{
    SHELF_VEC3 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    return r;
}

static inline void MakeEdgeVertex(SHELF_VERTEX *dst, SHELF_VERTEX *src,
                                  SHELF_VEC3 cam, SHELF * self)
{
    SHELF_VEC3 pos = src->pos;
    dst->color = 0;
    dst->color2 = 0xFF000000;
    float dx = pos.x - cam.x;
    float dy = 0.0f;
    float dz = pos.z - cam.z;
    float len = (float)sqrt(dx * dx + dy * dy + dz * dz);

    SHELF_VEC3 norm;
    norm.x = dx / len;
    norm.y = dy / len;
    norm.z = dz / len;

    SHELF_VEC3 off;
    off.x = cam.x;
    off.y = pos.y;
    off.z = cam.z;
    SHELF_VEC3 out = norm * 1000.0f + off;
    dst->pos = out;

    dst->u = self->m_9C * dst->x;
    dst->v = dst->z * self->m_9C;
}

dword SHELF::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    SHELF_VIEW * view = (SHELF_VIEW *)m_api->v75(0);
    SHELF_VEC3 cam = view->pos;

    float matrix[16];
    memset(matrix, 0, sizeof(matrix));
    matrix[0] = matrix[5] = matrix[10] = 1.0f;
    m_service->v35(matrix);

    SHELF_ISLAND * island =
        (SHELF_ISLAND *)m_api->v40(m_api->v42((char *)"ISLAND", 0));

    float radius2;
    int quads = (island == 0);
    if (island)
    {
        radius2 = island->rx * island->rx + island->rz * island->rz;
        float dx = cam.z - island->z;
        float dz = cam.x - island->x;
        if (dx * dx + dz * dz - radius2 > 250.0f)
            quads = true;
    }

    if (quads)
    {
        SHELF_FACE faces[3];
        faces[0].y = -5.5f;
        faces[0].color = 0;
        faces[0].back = 0xFF000000;
        faces[1].y = -5.5f;
        faces[1].color = 0;
        faces[1].back = 0xFF000000;
        faces[2].y = -5.5f;
        faces[2].color = 0;
        faces[2].back = 0xFF000000;

        float angle = -view->angle;
        float ca = (float)cos(angle);
        float sa = (float)sin(angle);
        float f0 = ca * -1000.0f;
        float f1 = sa * -1000.0f;

        faces[0].x = f0 - f1 + cam.x;
        faces[0].z = f1 + f0 + cam.z;
        faces[0].tw = faces[0].x;
        faces[0].th = faces[0].z;

        float g0 = ca * 1000.0f;
        faces[1].x = g0 - f1 + cam.x;
        faces[1].tw = faces[1].x;
        float g1 = sa * 1000.0f;
        faces[1].z = f0 + g1 + cam.z;
        faces[1].th = faces[1].z;
        faces[2].x = g0 - g1 + cam.x;
        faces[2].z = g1 + cam.z + g0;
        faces[2].tw = faces[2].x;
        faces[2].th = faces[2].z;

        m_service->v10((dword)m_texture, &faces[0], 1);

        faces[1] = faces[2];
        faces[2].x = f0 - g1 + cam.x;
        faces[2].z = f1 + cam.z + g0;
        faces[2].y = -5.5f;
        faces[2].tw = faces[2].x;
        faces[2].th = faces[2].z;
        faces[2].color = 0;
        faces[2].back = 0xFF000000;

        m_service->v10((dword)m_texture, &faces[0], 1);
        return 1;
    }

    int stride = m_B0 + 1;
    int half = m_B0 >> 1;
    SHELF_VERTEX * v = m_mesh.vertices;
    int startX = (int)(cam.x / m_AC) - half;
    int startZ = (int)(cam.z / m_AC) - half;
    for (int z = startZ; z < startZ + stride; ++z)
    {
        float fz = (float)z * m_AC;
        for (int x = startX; x < startX + stride; ++x)
        {
            int rowBase = (z & 0xFF) << 8;
            float fx = (float)x * m_AC;
            int h = g_height[rowBase + (x & 0xFF)];

            SHELF_VEC3 pos;
            pos.x = fx;
            pos.y = (float)(-(h * 0.005 + 0.2));
            pos.z = fz;
            v->pos = pos;
            v->u = v->x * m_9C;
            v->v = v->z * m_9C;

            float dx = v->x - island->x;
            float dz = v->z - island->z;
            float dist2 = dx * dx + dz * dz;
            if (dist2 >= radius2)
            {
                float heightFactor = (float)((dist2 - radius2) * -0.001f);
                v->y = (float)(v->y - (1.0 - exp(heightFactor)) * 10.0);
            }

            float dx2 = v->x - cam.x;
            float dy2 = v->y - cam.y;
            float dz2 = v->z - cam.z;
            float fog = (float)sqrt(dx2 * dx2 + dy2 * dy2 + dz2 * dz2)
                        * v->y * -0.8f / dy2;
            float fogScale = (float)exp(fog);
            int c = (int)(fogScale * 255.0f);
            v->color = c | (c << 8) | (c << 16);
            v->color2 = 0xFF000000;
            ++v;
        }
    }

    SHELF_TRIANGLE * tri = m_mesh.triangles;
    for (int i = 0; i < m_B0; ++i)
    {
        int z = startZ + i;
        int rowBase = i * stride;
        for (int j = 0; j < m_B0; ++j)
        {
            int flip = ((startX + j) ^ z) & 1;
            int v0 = rowBase + j + flip;
            int other = rowBase + j - flip;

            tri->v[0] = v0;
            tri->v[1 + flip] = stride + v0;
            tri->v[2 - flip] = stride + other + 1;
            tri->texture = m_texture;
            tri++;
            tri->v[0] = stride + other + 1;
            tri->v[1 + flip] = other + 1;
            tri->v[2 - flip] = v0;
            tri->texture = m_texture;
            tri++;
        }
    }

    int edgeBase = stride * stride;
    SHELF_VERTEX *srcPtr;
    SHELF_VERTEX *dstPtr = m_mesh.vertices + edgeBase;

    srcPtr = m_mesh.vertices;
    for (int e1 = 0; e1 < stride; ++e1)
    {
        MakeEdgeVertex(dstPtr, srcPtr, cam, this);
        dstPtr++;
        srcPtr++;
    }

    {
        int k = 1;
        for (int t1 = 0; t1 < m_B0; ++t1)
        {
            int v56 = edgeBase + k - 1;
            int v55 = edgeBase + k;
            tri->v[0] = v56;
            tri->v[1] = k;
            tri->v[2] = v55;
            tri->texture = m_texture;
            tri++;
            tri->v[0] = k;
            tri->v[1] = v56;
            tri->v[2] = k - 1;
            tri->texture = m_texture;
            tri++;
            ++k;
        }
    }

    srcPtr = m_mesh.vertices + edgeBase - 1;
    for (int e2 = 0; e2 < stride; ++e2)
    {
        MakeEdgeVertex(dstPtr, srcPtr, cam, this);
        dstPtr++;
        srcPtr--;
    }

    {
        int v68 = edgeBase + stride;
        int v67 = edgeBase - 2;
        int v120 = edgeBase - 1;
        for (int t2 = 0; t2 < m_B0; ++t2)
        {
            tri->v[0] = v68;
            tri->v[1] = v67;
            tri->v[2] = v68 + 1;
            tri->texture = m_texture;
            tri++;
            tri->v[0] = v67;
            tri->v[1] = v68;
            tri->v[2] = v120;
            tri->texture = m_texture;
            tri++;
            --v120;
            --v67;
            ++v68;
        }
    }

    srcPtr = m_mesh.vertices + stride - 1;
    for (int e3 = 0; e3 < stride; ++e3)
    {
        MakeEdgeVertex(dstPtr, srcPtr, cam, this);
        dstPtr++;
        srcPtr += stride;
    }

    {
        int skirt = edgeBase + stride * 2;
        int src = stride - 1;
        int srcNext = stride + stride - 1;
        for (int t3 = 0; t3 < m_B0; ++t3)
        {
            tri->v[0] = skirt;
            tri->v[1] = srcNext;
            tri->v[2] = skirt + 1;
            tri->texture = m_texture;
            tri++;
            tri->v[0] = srcNext;
            tri->v[1] = skirt;
            tri->v[2] = src;
            tri->texture = m_texture;
            tri++;
            ++skirt;
            src += stride;
            srcNext += stride;
        }
    }

    srcPtr = m_mesh.vertices + (stride - 1) * stride;
    for (int e4 = 0; e4 < stride; ++e4)
    {
        MakeEdgeVertex(dstPtr, srcPtr, cam, this);
        dstPtr++;
        srcPtr -= stride;
    }

    {
        int skirt = edgeBase + stride * 3;
        int src = stride * (stride - 1);
        for (int t4 = 0; t4 < m_B0; ++t4)
        {
            tri->v[0] = skirt;
            tri->v[1] = src - stride;
            tri->v[2] = skirt + 1;
            tri->texture = m_texture;
            tri++;
            tri->v[0] = src - stride;
            tri->v[1] = skirt;
            tri->v[2] = src;
            tri->texture = m_texture;
            tri++;
            skirt++;
            src -= stride;
        }
    }

    m_service->v13(&m_mesh);
    return 1;
}
dword SHELF::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;
    if (head.type == 0x0D)
    {
        SHELF_MESSAGE_0D * payload =
            (SHELF_MESSAGE_0D *)&message->reserved;
        m_texture = (long)m_service->v06(payload->name);
    }

    return 0;
}

static void __fastcall GenerateHeights(int x1, int y1, int x2, int y2)
{
    if (x2 - x1 < 2)
        return;

    int mx = (x1 + x2) >> 1;
    int my = (y1 + y2) >> 1;

    if (!g_height[(unsigned char)mx + (((unsigned char)y1) << 8)])
    {
        unsigned char a = g_height[(((unsigned char)y1) << 8) + (unsigned char)x1];
        unsigned char b = g_height[(((unsigned char)y1) << 8) + (unsigned char)x2];
        int v = ((a + b) >> 1) + ((((x2 - x1) * (rand() - 0x4000)) << 6) >> 15);
        if (v < 1)
            v = 1;
        else if (v > 255)
            v = 255;
        g_height[(unsigned char)mx + (((unsigned char)y1) << 8)] = v;
    }

    if (!g_height[(unsigned char)x2 + (((unsigned char)my) << 8)])
    {
        unsigned char a = g_height[(unsigned char)x2 + (((unsigned char)y1) << 8)];
        unsigned char b = g_height[(unsigned char)x2 + (((unsigned char)y2) << 8)];
        int v = ((a + b) >> 1) + ((((x2 - x1) * (rand() - 0x4000)) << 6) >> 15);
        if (v < 1)
            v = 1;
        else if (v > 255)
            v = 255;
        g_height[(unsigned char)x2 + (((unsigned char)my) << 8)] = v;
    }

    if (!g_height[(((unsigned char)y2) << 8) + (unsigned char)mx])
    {
        unsigned char a = g_height[(((unsigned char)y2) << 8) + (unsigned char)x1];
        unsigned char b = g_height[(((unsigned char)y2) << 8) + (unsigned char)x2];
        int v = ((a + b) >> 1) + ((((x2 - x1) * (rand() - 0x4000)) << 6) >> 15);
        if (v < 1)
            v = 1;
        else if (v > 255)
            v = 255;
        g_height[(((unsigned char)y2) << 8) + (unsigned char)mx] = v;
    }

    if (!g_height[(((unsigned char)my) << 8) + (unsigned char)x1])
    {
        unsigned char a = g_height[(((unsigned char)y1) << 8) + (unsigned char)x1];
        unsigned char b = g_height[(((unsigned char)y2) << 8) + (unsigned char)x1];
        int v = ((a + b) >> 1) + ((((x2 - x1) * (rand() - 0x4000)) << 6) >> 15);
        if (v < 1)
            v = 1;
        else if (v > 255)
            v = 255;
        g_height[(((unsigned char)my) << 8) + (unsigned char)x1] = v;
    }

    unsigned char * p = &g_height[(((unsigned char)my) << 8) + (unsigned char)mx];
    if (!*p)
    {
        *p = (unsigned char)(((unsigned char)g_height[(((unsigned char)y1) << 8) + (unsigned char)x1] +
                             (unsigned char)g_height[(((unsigned char)y1) << 8) + (unsigned char)x2] +
                             (unsigned char)g_height[(((unsigned char)y2) << 8) + (unsigned char)x1] +
                             (unsigned char)g_height[(((unsigned char)y2) << 8) + (unsigned char)x2]) >> 2);
    }

    GenerateHeights(x1, y1, mx, my);
    GenerateHeights(mx, y1, x2, my);
    GenerateHeights(mx, my, x2, y2);
    GenerateHeights(x1, my, mx, y2);
}
