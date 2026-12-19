#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "LIGHTNING.h"

__declspec(dllexport) Entity * CreateEntity()
{
    return new LIGHTNING;
}

LIGHTNING::~LIGHTNING()
{
    if (m_handle >= 0)
        m_service->v39((dword)m_handle);
}

dword LIGHTNING::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_service)
        return 0;

    m_view = (LIGHTNING_VIEW *)m_api->v75(0);
    if (!m_view)
        return 0;

    m_sound = (SERVICE *)m_api->v59(m_api->v50(), 3);
    if (!m_sound)
        return 0;

    m_flags = 9;
    m_texture = (long)m_service->v06((char *)"lightning.tf");
    if (m_texture <= 0)
        return 0;

    m_view = (LIGHTNING_VIEW *)m_api->v75(0);
    if (!m_view)
        return 0;

    memset(m_quad, 0, sizeof(m_quad));
    for (int i = 0; i < 3; ++i)
        m_quad[i][i] = 1.0f;

    m_vertexCursor = 0;
    m_triangleCursor = 0;
    m_progress = 0;
    m_pointCount = 0;
    m_timer = 0;
    m_quadVisible = 0;
    m_thunder = 0;
    m_active = 0;
    m_handle = -1;
    return 1;
}

dword LIGHTNING::Realize(dword delta)
{
    if (!m_active)
    {
        m_timer += delta;
        if (m_timer > (dword)rand() * 3000 / 32767 + 5000)
        {
            srand(GetTickCount());
            memset(m_quad, 0, sizeof(m_quad));
            for (int i = 0; i < 3; ++i)
                m_quad[i][i] = 1.0f;

            m_vertexCursor = 0;
            m_triangleCursor = 0;
            m_progress = 0;
            m_pointCount = 0;
            m_timer = 0;
            m_quadVisible = 0;
            m_thunder = 0;
            m_active = 0;
            m_life = 5;
            GenerateStrike();
            m_active = 1;
        }
    }
    return 0;
}

dword LIGHTNING::f4(dword delta, dword b)
{
    (void)b;

    if (!m_active)
        return (dword)-1;

    if (m_thunder)
    {
        m_timer += delta;
        if (m_timer >= (dword)rand() * 3000 / 32767 + 5000)
        {
            m_sound->v01((char *)"thunder", (float *)0, 0);
            m_quadVisible = 0;
            m_thunder = 0;
            m_active = 0;
            m_timer = 0;
        }
        return 1;
    }

    if (delta)
    {
        m_progress += 2;
        if (m_progress >= m_pointCount)
        {
            int life = m_life - 1;
            m_progress = m_pointCount;
            m_life = life;
            if (life <= 2)
            {
                if (life > 0)
                    DrawThunder(0);
            }
            else
            {
                DrawThunder(1);
            }
            if (m_life <= 0)
            {
                if (m_handle >= 0)
                    m_service->v39((dword)m_handle);
                m_handle = -1;
                m_thunder = 1;
            }
        }
    }

    m_mesh.m_triangleCount = m_progress * 4;
    m_mesh.m_vertexCount = m_progress * 8;

    if (m_handle == -1)
        m_handle = m_service->v38();

    if (m_handle >= 0 && !m_quadVisible)
    {
        LIGHTNING_QUAD * q = (LIGHTNING_QUAD *)m_service->v40((dword)m_handle);
        q->m_08 = 2;
        q->m_34 = 0;
        q->m_30 = 3.0f;
        q->pos = m_points[m_progress + 2];
        LIGHTNING_VEC3 scale;
        scale.x = 1.0f;
        scale.y = 0.8f;
        scale.z = 0.8f;
        q->scale = scale;
        m_quadVisible = 1;
    }

    m_service->v35(m_quad);
    m_service->v27(0x0E, 0);
    m_service->v27(0x0F, 0);
    m_service->v27(0x1B, 0);
    m_service->v13(&m_mesh);
    m_service->v27(0x0E, 1);
    return 0;
}

void LIGHTNING::GenerateStrike()
{
    LIGHTNING_VEC3 p0;
    LIGHTNING_VEC3 p1;

    float angle = 0.6f - (float)rand() * 0.000036622212f + m_view->m_28;
    float radius = (float)rand() * 0.0045777764f + 50.0f;
    p0.x = (float)sin(angle) * radius + m_view->m_18;
    float r = (float)rand() / 32767.0f;
    p0.y = r * 30.0f + 70.0f;
    p0.z = (float)cos(angle) * radius + m_view->m_20;

    do
    {
        r = (float)rand() / 32767.0f;
        p1.y = p0.y - (r + 1.0f) * 6.0f;
        float half = p1.y * 8.0f;
        half = half * 0.01f;
        float neg = -half;
        float neg2 = -half;
        r = (float)rand() / 32767.0f;
        p1.x = r * (half - neg) + neg + p0.x;
        r = (float)rand() / 32767.0f;
        p1.z = r * (half - neg2) + neg2 + p0.z;
        AddSegment(p0, p1);
        p0 = p1;
    }
    while (p1.y > 0.06f);

    r = (float)rand() / 32767.0f;
    int outer = (int)(r * 4.0f + 2.0f);
    r = (float)rand() / 32767.0f;
    int inner = (int)(r * 4.0f + 2.0f);

    if (outer > 0)
    {
        int outerCount = outer;
        do
        {
            float range = (float)m_pointCount - 2.0f;
            r = (float)rand() / 32767.0f;
            int idx = (int)(r * range);
            p0 = m_points[idx];

            if (inner > 0)
            {
                int innerCount = inner;
                do
                {
                    r = (float)rand() / 32767.0f;
                    p1.y = p0.y - (r + 1.0f) * 6.0f;
                    float half = p1.y * 8.0f;
                    half = half * 0.01f;
                    float neg = -half;
                    float neg2 = -half;
                    r = (float)rand() / 32767.0f;
                    p1.x = r * (half - neg) + neg + p0.x;
                    r = (float)rand() / 32767.0f;
                    p1.z = r * (half - neg2) + neg2 + p0.z;
                    AddSegment(p0, p1);
                    p0 = p1;
                }
                while (--innerCount);
            }
        }
        while (--outerCount);
    }

    m_mesh.m_14 = 1;
    m_mesh.m_18 = -1;
    m_mesh.m_00 = 0;
    m_mesh.m_triangles = m_triangles;
    m_mesh.m_vertices = m_vertices;
}

void LIGHTNING::AddSegment(LIGHTNING_VEC3 a, LIGHTNING_VEC3 b)
{
    if (m_vertexCursor < 1024 && m_triangleCursor < 512)
    {
        if (b.y < 0.05f)
            b.y = 0.05f;

        m_vertices[m_vertexCursor].color = 0x00555555;
        m_vertices[m_vertexCursor].x = a.x;
        m_vertices[m_vertexCursor].y = a.y;
        m_vertices[m_vertexCursor].z = a.z - 0.35f;
        m_vertices[m_vertexCursor].color2 = 0xFF606060;
        m_vertices[m_vertexCursor].u = 0.0f;
        m_vertices[m_vertexCursor].v = 0.0f;

        m_vertices[m_vertexCursor + 1].color = 0x00555555;
        m_vertices[m_vertexCursor + 1].x = a.x;
        m_vertices[m_vertexCursor + 1].y = a.y;
        m_vertices[m_vertexCursor + 1].z = a.z + 0.35f;
        m_vertices[m_vertexCursor + 1].color2 = 0xFF606060;
        m_vertices[m_vertexCursor + 1].u = 1.0f;
        m_vertices[m_vertexCursor + 1].v = 0.0f;

        m_vertices[m_vertexCursor + 2].color = 0x00555555;
        m_vertices[m_vertexCursor + 2].x = b.x;
        m_vertices[m_vertexCursor + 2].y = b.y;
        m_vertices[m_vertexCursor + 2].z = b.z + 0.35f;
        m_vertices[m_vertexCursor + 2].color2 = 0xFF606060;
        m_vertices[m_vertexCursor + 2].u = 1.0f;
        m_vertices[m_vertexCursor + 2].v = 1.0f;

        m_vertices[m_vertexCursor + 3].color = 0x00555555;
        m_vertices[m_vertexCursor + 3].x = b.x;
        m_vertices[m_vertexCursor + 3].y = b.y;
        m_vertices[m_vertexCursor + 3].z = b.z - 0.35f;
        m_vertices[m_vertexCursor + 3].color2 = 0xFF606060;
        m_vertices[m_vertexCursor + 3].u = 0.0f;
        m_vertices[m_vertexCursor + 3].v = 1.0f;

        m_vertices[m_vertexCursor + 4].color = 0x00555555;
        m_vertices[m_vertexCursor + 4].x = a.x - 0.35f;
        m_vertices[m_vertexCursor + 4].y = a.y;
        m_vertices[m_vertexCursor + 4].z = a.z;
        m_vertices[m_vertexCursor + 4].color2 = 0xFF606060;
        m_vertices[m_vertexCursor + 4].u = 0.0f;
        m_vertices[m_vertexCursor + 4].v = 0.0f;

        m_vertices[m_vertexCursor + 5].color = 0x00555555;
        m_vertices[m_vertexCursor + 5].x = a.x + 0.35f;
        m_vertices[m_vertexCursor + 5].y = a.y;
        m_vertices[m_vertexCursor + 5].z = a.z;
        m_vertices[m_vertexCursor + 5].color2 = 0xFF606060;
        m_vertices[m_vertexCursor + 5].u = 1.0f;
        m_vertices[m_vertexCursor + 5].v = 0.0f;

        m_vertices[m_vertexCursor + 6].color = 0x00555555;
        m_vertices[m_vertexCursor + 6].x = b.x + 0.35f;
        m_vertices[m_vertexCursor + 6].y = b.y;
        m_vertices[m_vertexCursor + 6].z = b.z;
        m_vertices[m_vertexCursor + 6].color2 = 0xFF606060;
        m_vertices[m_vertexCursor + 6].u = 1.0f;
        m_vertices[m_vertexCursor + 6].v = 1.0f;

        m_vertices[m_vertexCursor + 7].color = 0x00555555;
        m_vertices[m_vertexCursor + 7].x = b.x - 0.35f;
        m_vertices[m_vertexCursor + 7].y = b.y;
        m_vertices[m_vertexCursor + 7].z = b.z;
        m_vertices[m_vertexCursor + 7].color2 = 0xFF606060;
        m_vertices[m_vertexCursor + 7].u = 0.0f;
        m_vertices[m_vertexCursor + 7].v = 1.0f;

        int base = m_vertexCursor;
        m_triangles[m_triangleCursor].texture = m_texture;
        m_triangles[m_triangleCursor].v0 = base;
        m_triangles[m_triangleCursor].v1 = base + 1;
        m_triangles[m_triangleCursor].v2 = base + 2;
        m_triangles[m_triangleCursor + 1].texture = m_texture;
        m_triangles[m_triangleCursor + 1].v0 = base;
        m_triangles[m_triangleCursor + 1].v1 = base + 2;
        m_triangles[m_triangleCursor + 1].v2 = base + 3;
        m_triangles[m_triangleCursor + 2].texture = m_texture;
        m_triangles[m_triangleCursor + 2].v0 = base + 4;
        m_triangles[m_triangleCursor + 2].v1 = base + 5;
        m_triangles[m_triangleCursor + 2].v2 = base + 6;
        m_triangles[m_triangleCursor + 3].texture = m_texture;
        m_triangles[m_triangleCursor + 3].v0 = base + 4;
        m_triangles[m_triangleCursor + 3].v1 = base + 6;
        m_triangles[m_triangleCursor + 3].v2 = base + 7;

        m_vertexCursor += 8;
        m_triangleCursor += 4;

        m_points[m_pointCount] = a;
        m_pointCount++;
    }
}

dword LIGHTNING::DrawThunder(dword mode)
{
    (void)mode;

    m_service->v27(0x0F, 0);
    m_service->v27(0x1B, 1);
    m_service->v27(0x13, 2);
    m_service->v27(0x14, 2);

    LIGHTNING_FLASH_VERTEX t1[3];
    LIGHTNING_FLASH_VERTEX t2[3];

    t1[0].x = (float)m_view->m_30;
    t1[0].y = (float)m_view->m_34;
    t1[0].z = 0.001f;
    t1[0].rhw = 0.5f;
    t1[0].color = 0x00808080;
    t1[0].color2 = 0xFF000000;
    t1[0].u = 0.0f;
    t1[0].v = 0.0f;

    t1[1].x = (float)m_view->m_38;
    t1[1].y = (float)m_view->m_34;
    t1[1].z = 0.001f;
    t1[1].rhw = 0.5f;
    t1[1].color = 0x00808080;
    t1[1].color2 = 0xFF000000;
    t1[1].u = 0.0f;
    t1[1].v = 1.0f;

    t1[2].x = (float)m_view->m_38;
    t1[2].y = (float)m_view->m_3C;
    t1[2].z = 0.001f;
    t1[2].rhw = 0.5f;
    t1[2].color = 0x00808080;
    t1[2].color2 = 0xFF000000;
    t1[2].u = 1.0f;
    t1[2].v = 1.0f;

    m_service->v12(t1, (dword)m_texture);

    t2[0].x = (float)m_view->m_38;
    t2[0].y = (float)m_view->m_3C;
    t2[0].z = 0.001f;
    t2[0].rhw = 0.5f;
    t2[0].color = 0x00808080;
    t2[0].color2 = 0xFF000000;
    t2[0].u = 1.0f;
    t2[0].v = 1.0f;

    t2[1].x = (float)m_view->m_30;
    t2[1].y = (float)m_view->m_3C;
    t2[1].z = 0.001f;
    t2[1].rhw = 0.5f;
    t2[1].color = 0x00808080;
    t2[1].color2 = 0xFF000000;
    t2[1].u = 1.0f;
    t2[1].v = 0.0f;

    t2[2].x = (float)m_view->m_34;
    t2[2].y = (float)m_view->m_30;
    t2[2].z = 0.001f;
    t2[2].rhw = 0.5f;
    t2[2].color = 0x00808080;
    t2[2].color2 = 0xFF000000;
    t2[2].u = 0.0f;
    t2[2].v = 0.0f;

    m_service->v12(t2, (dword)m_texture);

    m_service->v27(0x0E, 1);
    return m_service->v27(0x1B, 0);
}
