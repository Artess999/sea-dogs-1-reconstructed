#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "RAIN.h"

#define RAIN_MAX_DROPS    700
#define RAIN_MAX_SPLASHES 1000

static inline RAIN_VEC3 MakeVec3(float x, float y, float z)
{
    RAIN_VEC3 r;
    r.x = x;
    r.y = y;
    r.z = z;
    return r;
}

static inline RAIN_VEC3 operator + (const RAIN_VEC3 &a, const RAIN_VEC3 &b)
{
    return MakeVec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline RAIN_VEC3 operator + (const RAIN_DROP &a, const RAIN_VEC3 &b)
{
    return MakeVec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

// The drop mesh is built into a pair of module-local buffers. The reference
// leaves an unreferenced 8-byte slot between the vertices and the triangles;
// keep the slot so the buffers sit at the module's .data offsets.
struct RAIN_DRAW_BUFFER
{
    RAIN_VERTEX vertices[RAIN_MAX_DROPS * 8];   // 700 * 8 * 40 = 0x36B00
    dword unk_36B00[2];                         // +0x36B00 .. +0x36B07, unreferenced slot
    RAIN_TRI triangles[RAIN_MAX_DROPS * 4];     // 700 * 4 * 16 = 0xAF00
    ~RAIN_DRAW_BUFFER() {}
};

__declspec(dllexport) Entity * CreateEntity()
{
    return new RAIN;
}

dword RAIN::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_flags = 0x51;
    m_service = (SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_service)
        return 0;

    m_sound = (SERVICE *)m_api->v59(m_api->v50(), 3);
    if (!m_service)
        return 0;

    m_view = (RAIN_VIEW *)m_api->v75(0);
    if (!m_view)
        return 0;

    long seaId = (long)m_api->v42((char *)"sea", 0);
    if (seaId == -1)
        return -1;

    m_sea = (RAIN_SEA *)m_api->v40(seaId);

    m_texture15C = (long)m_service->v06((char *)"spl_rain.tf");
    if (m_texture15C < 0)
        return 0;

    m_texture158 = (long)m_service->v06((char *)"cloud.tf");
    if (m_texture158 < 0)
        return 0;

    m_dropCount = 100;
    RAIN_DROP origin;
    for (int i = 0; i < m_dropCount; ++i)
        m_drops[i] = origin;

    m_handle = (long)m_sound->v01((char *)"rain", 0, 1);
    return 1;
}

dword RAIN::f4(dword delta, dword b)
{
    (void)delta;
    (void)b;

    DrawDrops();

    m_service->v27(0x0F, 1);
    m_service->v27(0x1B, 1);
    m_service->v27(0x13, 2);
    m_service->v27(0x14, 2);
    m_service->v27(0x0E, 0);

    for (int i = 0; i < m_splashCount; ++i)
    {
        int frame = (m_splashes[i].timer * 15) / 400;
        if (frame > 15)
            frame = 15;
        m_service->v11(m_splashes[i].x, m_splashes[i].y + 0.01, m_splashes[i].z,
                       0.015f, (dword)m_texture15C, 0.0f, 4, 4, frame);
    }

    m_service->v27(0x1B, 0);
    m_service->v27(0x0E, 1);
    return 1;
}

void RAIN::DrawDrops()
{
    static RAIN_DRAW_BUFFER buffer;

    RAIN_VEC3 view = m_view->pos;

    RAIN_VERTEX verts[8];
    RAIN_TRI tris[4];

    int count = m_dropCount;
    if (count > 0)
    {
        int base = 0;
        for (int i = 0; i < count; ++i)
        {
            RAIN_DROP drop = m_drops[i];

            RAIN_VEC3 p0 = drop + view + MakeVec3(0.0f, 0.007f, -0.0003f);
            verts[0].pos = p0;
            verts[0].u = 0.0f;
            verts[0].v = 0.0f;
            verts[0].color = 0x00555555;
            verts[0].color2 = 0xFF000000;

            RAIN_VEC3 p1 = drop + view + MakeVec3(0.0f, 0.007f, 0.0003f);
            verts[1].pos = p1;
            verts[1].u = 1.0f;
            verts[1].v = 0.0f;
            verts[1].color = 0x00555555;
            verts[1].color2 = 0xFF000000;

            RAIN_VEC3 p2 = drop + view + MakeVec3(0.0f, -0.007f, 0.0003f);
            verts[2].pos = p2;
            verts[2].u = 1.0f;
            verts[2].v = 1.0f;
            verts[2].color = 0x00555555;
            verts[2].color2 = 0xFF000000;

            RAIN_VEC3 p3 = drop + view + MakeVec3(0.0f, -0.007f, -0.0003f);
            verts[3].pos = p3;
            verts[3].u = 0.0f;
            verts[3].v = 1.0f;
            verts[3].color = 0x00555555;
            verts[3].color2 = 0xFF000000;

            RAIN_VEC3 p4 = drop + view + MakeVec3(-0.0003f, 0.007f, 0.0f);
            verts[4].pos = p4;
            verts[4].u = 0.0f;
            verts[4].v = 0.0f;
            verts[4].color = 0x00555555;
            verts[4].color2 = 0xFF000000;

            RAIN_VEC3 p5 = drop + view + MakeVec3(0.0003f, 0.007f, 0.0f);
            verts[5].pos = p5;
            verts[5].u = 1.0f;
            verts[5].v = 0.0f;
            verts[5].color = 0x00555555;
            verts[5].color2 = 0xFF000000;

            RAIN_VEC3 p6 = drop + view + MakeVec3(0.0003f, -0.007f, 0.0f);
            verts[6].pos = p6;
            verts[6].u = 1.0f;
            verts[6].v = 1.0f;
            verts[6].color = 0x00555555;
            verts[6].color2 = 0xFF000000;

            RAIN_VEC3 p7 = drop + view + MakeVec3(-0.0003f, -0.007f, 0.0f);
            verts[7].pos = p7;
            verts[7].u = 0.0f;
            verts[7].v = 1.0f;
            verts[7].color = 0x00555555;
            verts[7].color2 = 0xFF000000;

            tris[0].v0 = (dword)base;
            tris[0].v1 = (dword)(base + 1);
            tris[0].v2 = (dword)(base + 2);
            tris[0].texture = (dword)m_texture158;
            tris[1].v0 = (dword)base;
            tris[1].v1 = (dword)(base + 2);
            tris[1].v2 = (dword)(base + 3);
            tris[1].texture = (dword)m_texture158;
            tris[2].v0 = (dword)(base + 4);
            tris[2].v1 = (dword)(base + 5);
            tris[2].v2 = (dword)(base + 6);
            tris[2].texture = (dword)m_texture158;
            tris[3].v0 = (dword)(base + 4);
            tris[3].v1 = (dword)(base + 6);
            tris[3].v2 = (dword)(base + 7);
            tris[3].texture = (dword)m_texture158;

            memcpy(&buffer.vertices[i * 8], verts, sizeof(verts));
            memcpy(&buffer.triangles[i * 4], tris, sizeof(tris));
            base += 8;
        }
    }

    RAIN_MESH mesh;
    mesh.m_00 = 0;
    mesh.m_vertices = buffer.vertices;
    mesh.m_triangles = buffer.triangles;
    mesh.m_vertexCount = m_dropCount * 8;
    mesh.m_triangleCount = m_dropCount * 4;

    m_service->v27(0x0F, 1);
    m_service->v27(0x1B, 1);
    m_service->v27(0x13, 2);
    m_service->v27(0x14, 2);
    m_service->v13(&mesh);
    m_service->v27(0x1B, 0);
    m_service->v27(0x0E, 1);
}

dword RAIN::Realize(dword delta)
{
    RAIN_VEC3 view = m_view->pos;
    float dt = (float)delta * 0.001f;

    for (int i = 0; i < m_splashCount; ++i)
        m_splashes[i].timer += delta;

    for (int add = 0; add < 50; ++add)
    {
        if (m_dropCount < RAIN_MAX_DROPS)
        {
            RAIN_DROP drop;
            float r = (float)rand() / 32767.0f;
            drop.x = r * 0.8f - 0.4f;
            drop.y = 1.5f;
            r = (float)rand() / 32767.0f;
            drop.z = r * 0.8f - 0.4f;
            m_drops[m_dropCount] = drop;
            ++m_dropCount;
        }
    }

    for (int spawn = 0; spawn < 400; ++spawn)
    {
        if (m_splashCount < RAIN_MAX_SPLASHES)
        {
            float r = (float)rand() / 32767.0f;
            float dx = r * 8.0f - 4.0f;
            r = (float)rand() / 32767.0f;
            float dz = r * 8.0f - 4.0f;
            m_splashes[m_splashCount].x = view.x + dx;
            m_splashes[m_splashCount].y = view.y + 2.0f;
            m_splashes[m_splashCount].z = view.z + dz;
            m_splashes[m_splashCount].y = m_sea->GetHeight(
                m_splashes[m_splashCount].x,
                m_splashes[m_splashCount].z);
            m_splashes[m_splashCount].timer = 0;
            ++m_splashCount;
        }
    }

    for (int drop = 0; drop < m_dropCount; ++drop)
    {
        m_drops[drop].y -= dt * 2.0f;
        if (m_drops[drop].y < 0.0f)
        {
            m_drops[drop] = m_drops[m_dropCount - 1];
            --m_dropCount;
        }
    }

    for (int pass = 0; pass < m_splashCount; ++pass)
    {
        if (m_splashes[pass].timer > 400)
        {
            m_splashes[pass] = m_splashes[m_splashCount - 1];
            --m_splashCount;
        }
    }

    return 1;
}
