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

    m_service = (SERVICE *)m_api->v59(m_api->v50(2));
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

    for (int y = 0; y < 256; ++y)
    {
        for (int x = 0; x < 256; ++x)
        {
            g_height[(y << 8) + x] =
                (byte)((g_height[(((y + 1) & 0xFF) << 8) + x] +
                        g_height[(((y - 1) & 0xFF) << 8) + x] +
                        g_height[(y << 8) + ((x + 1) & 0xFF)] +
                        g_height[(y << 8) + ((x - 1) & 0xFF)]) >> 2);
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

static inline void MakeEdgeVertex(SHELF_VERTEX *dst, SHELF_VERTEX *src,
                                  float camX, float camZ, float texScale)
{
    volatile float sx = src->x;
    volatile float sy = src->y;
    volatile float sz = src->z;
    float dx = sx - camX;
    volatile float dy = 0.0f;
    float dz = sz - camZ;
    float len = (float)sqrt(dx * dx + dy * dy + dz * dz);
    float nx = dx / len;
    float ny = dy / len;
    float nz = dz / len;

    dst->x = nx * 1000.0f + camX;
    dst->y = ny * 1000.0f + sy;
    dst->z = nz * 1000.0f + camZ;
    dst->color = 0;
    dst->color2 = 0xFF000000;
    dst->u = dst->x * texScale;
    dst->v = dst->z * texScale;
}

dword SHELF::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    SHELF_VIEW * view = (SHELF_VIEW *)m_api->v75(0);
    float camX = view->x;
    float camY = view->y;
    float camZ = view->z;

    float matrix[16];
    memset(matrix, 0, sizeof(matrix));
    matrix[0] = 1.0f;
    matrix[5] = 1.0f;
    matrix[10] = 1.0f;
    m_service->v35(matrix);

    SHELF_ISLAND * island =
        (SHELF_ISLAND *)m_api->v40(m_api->v42((char *)"ISLAND", 0));

    float radius2 = 0.0f;
    bool quads = (island == 0);
    if (island)
    {
        radius2 = island->rx * island->rx + island->rz * island->rz;
        float dx = camZ - island->z;
        float dz = camX - island->x;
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

        faces[0].x = f0 - f1 + camX;
        faces[0].z = f1 + f0 + camZ;
        faces[0].tw = faces[0].x;
        faces[0].th = faces[0].z;

        float g0 = ca * 1000.0f;
        faces[1].x = g0 - f1 + camX;
        faces[1].z = f0 + (sa * 1000.0f) + camZ;
        faces[1].tw = faces[1].x;
        faces[1].th = faces[1].z;

        float g1 = sa * 1000.0f;
        faces[2].x = g0 - g1 + camX;
        faces[2].z = g1 + camZ + g0;
        faces[2].tw = faces[2].x;
        faces[2].th = faces[2].z;

        m_service->v10((dword)m_texture, &faces[0], 1);

        faces[1] = faces[2];
        faces[2].x = f0 - g1 + camX;
        faces[2].z = f1 + camZ + g0;
        faces[2].y = -5.5f;
        faces[2].tw = faces[2].x;
        faces[2].th = faces[2].z;
        faces[2].color = 0;
        faces[2].back = 0xFF000000;

        m_service->v10((dword)m_texture, &faces[0], 1);
        return 1;
    }

    int half = m_B0 >> 1;
    int startX = (int)(camX / m_AC) - half;
    int startZ = (int)(camZ / m_AC) - half;
    int count = m_B0 + 1;

    SHELF_VERTEX * v = m_mesh.vertices;
    for (int z = startZ; z < startZ + count; ++z)
    {
        int rowBase = (z & 0xFF) << 8;
        float fz = (float)z * m_AC;
        for (int x = startX; x < startX + count; ++x)
        {
            int h = g_height[rowBase + (x & 0xFF)];
            float fx = (float)x * m_AC;

            v->x = fx;
            v->y = (float)(-(h * 0.005 + 0.2));
            v->z = fz;
            v->u = v->x * m_9C;
            v->v = v->z * m_9C;

            float dx = v->x - island->x;
            float dz = v->z - island->z;
            float dist2 = dx * dx + dz * dz;
            if (dist2 >= radius2)
            {
                v->y = (float)(v->y -
                    (1.0 - exp((float)((dist2 - radius2) * -0.001f)))
                        * 10.0);
            }

            float dx2 = v->x - camX;
            float dy2 = v->y - camY;
            float dz2 = v->z - camZ;
            float fog = (float)sqrt(dx2 * dx2 + dy2 * dy2 + dz2 * dz2)
                        * v->y * -0.8f / dy2;
            int c = (int)(exp(fog) * 255.0f);
            v->color = c | (c << 8) | (c << 16);
            v->color2 = 0xFF000000;
            ++v;
        }
    }

    int n = m_B0;
    int stride = m_B0 + 1;
    SHELF_TRIANGLE * tri = m_mesh.triangles;
    for (int i = 0; i < n; ++i)
    {
        int z = startZ + i;
        int rowBase = i * stride;
        for (int j = 0; j < n; ++j)
        {
            int flip = ((startX + j) ^ z) & 1;
            int v0 = rowBase + j + flip;
            int other = rowBase + j - flip;
            int v1 = stride + other + 1;

            tri->v[0] = v0;
            tri->v[1 + flip] = stride + v0;
            tri->v[2 - flip] = v1;
            tri->texture = m_texture;
            tri++;
            tri->v[0] = v1;
            tri->v[1 + flip] = other + 1;
            tri->v[2 - flip] = v0;
            tri->texture = m_texture;
            tri++;
        }
    }

    int edgeBase = stride * stride;
    SHELF_VERTEX * edge = m_mesh.vertices + edgeBase;

    for (int e1 = 0; e1 < stride; ++e1)
        MakeEdgeVertex(&edge[e1], &m_mesh.vertices[e1],
                       camX, camZ, m_9C);

    if (n > 0)
    {
        int k = 1;
        int last = edgeBase - 1;
        for (int t1 = 0; t1 < n; ++t1)
        {
            int v56 = last + k;
            int v55 = k + edgeBase;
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

    for (int e2 = 0; e2 < stride; ++e2)
        MakeEdgeVertex(&edge[stride + e2],
                       &m_mesh.vertices[edgeBase - 1 - e2],
                       camX, camZ, m_9C);

    if (n > 0)
    {
        int v68 = edgeBase + stride;
        int v67 = edgeBase - 1;
        int v120 = edgeBase;
        for (int t2 = 0; t2 < n; ++t2)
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
            ++v68;
            --v67;
            --v120;
        }
    }

    for (int e3 = 0; e3 < stride; ++e3)
        MakeEdgeVertex(&edge[stride * 2 + e3],
                       &m_mesh.vertices[stride - 1 + e3 * stride],
                       camX, camZ, m_9C);

    if (n > 0)
    {
        int skirt = edgeBase + stride * 2;
        int src = stride - 1;
        int srcNext = stride + stride - 1;
        for (int t3 = 0; t3 < n; ++t3)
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

    for (int e4 = 0; e4 < stride; ++e4)
        MakeEdgeVertex(&edge[stride * 3 + e4],
                       &m_mesh.vertices[(stride - 1) * stride - e4 * stride],
                       camX, camZ, m_9C);

    if (n > 0)
    {
        int skirt = edgeBase + stride * 3;
        int src = stride * (stride - 1);
        for (int t4 = 0; t4 < n; ++t4)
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
        m_texture = (long)m_service->v06((char *)&message->argument);

    return 0;
}

static void __fastcall GenerateHeights(int a1, int a2, int a3, int a4)
{
    int v4 = a3;
    int v5 = a1;
    int v15 = a1;
    if (a3 - a1 < 2)
        return;

    a1 = (unsigned char)a1;
    int v16 = (unsigned char)a4 << 8;
    int v26 = (unsigned char)a1;

    while (1)
    {
        int v7 = (v4 + v5) >> 1;
        int v8 = (unsigned char)a2 << 8;
        unsigned char * v9 = g_height;
        int v10 = (a2 + a4) >> 1;

        if (!v9[(unsigned char)v7 + v8])
        {
            unsigned char v19 = v9[v8 + a1];
            unsigned char v18 = v9[v8 + (unsigned char)v4];
            int v11 = ((v19 + v18) >> 1) +
                      ((((v4 - v15) * (rand() - 0x4000)) << 6) >> 15);
            if (v11 < 1)
                v11 = 1;
            else if (v11 > 255)
                v11 = 255;
            v9 = g_height;
            v9[(unsigned char)v7 + v8] = (unsigned char)v11;
        }

        int v17 = (unsigned char)v10 << 8;
        if (!v9[(unsigned char)v4 + v17])
        {
            unsigned char v21 = v9[(unsigned char)v4 + v8];
            unsigned char v20 = v9[(unsigned char)v4 + v16];
            int v12 = ((v21 + v20) >> 1) +
                      ((((v4 - v15) * (rand() - 0x4000)) << 6) >> 15);
            if (v12 < 1)
                v12 = 1;
            else if (v12 > 255)
                v12 = 255;
            v9 = g_height;
            v9[(unsigned char)v4 + v17] = (unsigned char)v12;
        }

        if (!v9[v16 + (unsigned char)v7])
        {
            unsigned char v23 = v9[v16 + v26];
            unsigned char v22 = v9[(unsigned char)v4 + v16];
            int v13 = ((v23 + v22) >> 1) +
                      ((((v4 - v15) * (rand() - 0x4000)) << 6) >> 15);
            if (v13 < 1)
                v13 = 1;
            else if (v13 > 255)
                v13 = 255;
            v9 = g_height;
            v9[v16 + (unsigned char)v7] = (unsigned char)v13;
        }

        if (!v9[v26 + v17])
        {
            unsigned char v25 = v9[v26 + v8];
            unsigned char v24 = v9[v26 + v16];
            int v14 = ((v25 + v24) >> 1) +
                      ((((v4 - v15) * (rand() - 0x4000)) << 6) >> 15);
            if (v14 < 1)
                v14 = 1;
            else if (v14 > 255)
                v14 = 255;
            v9 = g_height;
            v9[v26 + v17] = (unsigned char)v14;
        }

        if (!v9[(unsigned char)v7 + v17])
        {
            v9[(unsigned char)v7 + v17] =
                (unsigned char)(((unsigned char)v9[v8 + v26] +
                                 (unsigned char)v9[v8 + (unsigned char)v4] +
                                 (unsigned char)v9[v26 + v16] +
                                 (unsigned char)v9[v16 + (unsigned char)v4]) >> 2);
        }

        GenerateHeights(v15, a2, v7, v10);
        GenerateHeights(v7, a2, v4, v10);
        GenerateHeights(v7, v10, v4, a4);
        v4 = v7;
        if (v7 - v15 < 2)
            break;
        a2 = v10;
        a1 = v26;
        v5 = v15;
    }
}

