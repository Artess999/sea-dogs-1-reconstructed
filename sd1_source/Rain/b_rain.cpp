#include <windows.h>
#include "engine_views.h"
#include "cvector.h"
#include <stdlib.h>
#include <string.h>
#include "RAIN.h"

#define RAIN_MAX_DROPS 700
#define RAIN_MAX_SPLASHES 1000

static inline CVECTOR operator+(const RAIN_DROP &left, const CVECTOR &right)
{
    return CVECTOR(left.x + right.x, left.y + right.y, left.z + right.z);
}

// The drop mesh is built into a pair of module-local buffers. The reference
// leaves an unreferenced 8-byte slot between the vertices and the triangles;
// keep the slot so the buffers sit at the module's .data offsets.
struct RAIN_DRAW_BUFFER
{
    RAIN_VERTEX vertices[RAIN_MAX_DROPS * 8];  // 700 * 8 * 40 = 0x36B00
    dword unk_36B00[2];                        // +0x36B00 .. +0x36B07, unreferenced slot
    RAIN_TRI triangles[RAIN_MAX_DROPS * 4];    // 700 * 4 * 16 = 0xAF00

    ~RAIN_DRAW_BUFFER()
    {
    }
};

__declspec(dllexport) Entity *CreateEntity()
{
    return new RAIN;
}

dword RAIN::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_flags = 0x51;
    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_sound = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_service)
        return 0;

    m_view = (RAIN_VIEW *)m_api->GetCamera(0);
    if (!m_view)
        return 0;

    long seaId = (long)m_api->FindEntityByName((char *)"sea", 0);
    if (seaId == -1)
        return -1;

    m_sea = (SEA_API *)m_api->GetEntity(seaId);

    m_splashTexture = m_service->LoadTextureResource((dword) "spl_rain.tf");
    if (m_splashTexture < 0)
        return 0;

    m_dropTexture = m_service->LoadTextureResource((dword) "cloud.tf");
    if (m_dropTexture < 0)
        return 0;

    m_dropCount = 100;
    RAIN_DROP originDrop;
    for (int dropIndex = 0; dropIndex < m_dropCount; ++dropIndex)
        m_drops[dropIndex] = originDrop;

    m_handle = m_sound->PlaySoundByName("rain", 0, 1);
    return 1;
}

long RAIN::Realize(dword, long)
{

    DrawDrops();

    m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
    m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);

    for (int splashIndex = 0; splashIndex < m_splashCount; ++splashIndex)
    {
        CVECTOR pos = m_splashes[splashIndex].pos;
        int splashFrame = (m_splashes[splashIndex].timer * 15) / 400;
        if (splashFrame > 15)
            splashFrame = 15;
        m_service->DrawGridSprite(pos.x, pos.y + 0.01, pos.z, 0.015f, (dword)m_splashTexture, 0.0f, 4, 4, splashFrame);
    }

    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    return 1;
}

void RAIN::DrawDrops()
{
    static RAIN_DRAW_BUFFER buffer;

    CVECTOR viewPos = m_view->pos;

    RAIN_VERTEX vertices[8];
    RAIN_TRI triangles[4];

    int dropCount = m_dropCount;
    if (dropCount > 0)
    {
        int vertexBase = 0;
        for (int dropIndex = 0; dropIndex < dropCount; ++dropIndex)
        {
            RAIN_DROP drop = m_drops[dropIndex];

            CVECTOR yzTopBack = drop + viewPos + CVECTOR(0.0f, 0.007f, -0.0003f);
            vertices[0].pos = yzTopBack;
            vertices[0].u = 0.0f;
            vertices[0].v = 0.0f;
            vertices[0].color = 0x00555555;
            vertices[0].color2 = 0xFF000000;

            CVECTOR yzTopFront = drop + viewPos + CVECTOR(0.0f, 0.007f, 0.0003f);
            vertices[1].pos = yzTopFront;
            vertices[1].u = 1.0f;
            vertices[1].v = 0.0f;
            vertices[1].color = 0x00555555;
            vertices[1].color2 = 0xFF000000;

            CVECTOR yzBottomFront = drop + viewPos + CVECTOR(0.0f, -0.007f, 0.0003f);
            vertices[2].pos = yzBottomFront;
            vertices[2].u = 1.0f;
            vertices[2].v = 1.0f;
            vertices[2].color = 0x00555555;
            vertices[2].color2 = 0xFF000000;

            CVECTOR yzBottomBack = drop + viewPos + CVECTOR(0.0f, -0.007f, -0.0003f);
            vertices[3].pos = yzBottomBack;
            vertices[3].u = 0.0f;
            vertices[3].v = 1.0f;
            vertices[3].color = 0x00555555;
            vertices[3].color2 = 0xFF000000;

            CVECTOR xyTopLeft = drop + viewPos + CVECTOR(-0.0003f, 0.007f, 0.0f);
            vertices[4].pos = xyTopLeft;
            vertices[4].u = 0.0f;
            vertices[4].v = 0.0f;
            vertices[4].color = 0x00555555;
            vertices[4].color2 = 0xFF000000;

            CVECTOR xyTopRight = drop + viewPos + CVECTOR(0.0003f, 0.007f, 0.0f);
            vertices[5].pos = xyTopRight;
            vertices[5].u = 1.0f;
            vertices[5].v = 0.0f;
            vertices[5].color = 0x00555555;
            vertices[5].color2 = 0xFF000000;

            CVECTOR xyBottomRight = drop + viewPos + CVECTOR(0.0003f, -0.007f, 0.0f);
            vertices[6].pos = xyBottomRight;
            vertices[6].u = 1.0f;
            vertices[6].v = 1.0f;
            vertices[6].color = 0x00555555;
            vertices[6].color2 = 0xFF000000;

            CVECTOR xyBottomLeft = drop + viewPos + CVECTOR(-0.0003f, -0.007f, 0.0f);
            vertices[7].pos = xyBottomLeft;
            vertices[7].u = 0.0f;
            vertices[7].v = 1.0f;
            vertices[7].color = 0x00555555;
            vertices[7].color2 = 0xFF000000;

            triangles[0].vertex0 = (dword)vertexBase;
            triangles[0].vertex1 = (dword)(vertexBase + 1);
            triangles[0].vertex2 = (dword)(vertexBase + 2);
            triangles[0].texture = (dword)m_dropTexture;
            triangles[1].vertex0 = (dword)vertexBase;
            triangles[1].vertex1 = (dword)(vertexBase + 2);
            triangles[1].vertex2 = (dword)(vertexBase + 3);
            triangles[1].texture = (dword)m_dropTexture;
            triangles[2].vertex0 = (dword)(vertexBase + 4);
            triangles[2].vertex1 = (dword)(vertexBase + 5);
            triangles[2].vertex2 = (dword)(vertexBase + 6);
            triangles[2].texture = (dword)m_dropTexture;
            triangles[3].vertex0 = (dword)(vertexBase + 4);
            triangles[3].vertex1 = (dword)(vertexBase + 6);
            triangles[3].vertex2 = (dword)(vertexBase + 7);
            triangles[3].texture = (dword)m_dropTexture;

            memcpy(&buffer.vertices[dropIndex * 8], vertices, sizeof(vertices));
            memcpy(&buffer.triangles[dropIndex * 4], triangles, sizeof(triangles));
            vertexBase += 8;
        }
    }

    RAIN_MESH mesh;
    mesh.unk_00 = 0;
    mesh.m_vertices = buffer.vertices;
    mesh.m_triangles = buffer.triangles;
    mesh.m_vertexCount = m_dropCount * 8;
    mesh.m_triangleCount = m_dropCount * 4;

    m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
    m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    m_service->DrawMesh((dword)&mesh);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
}

dword RAIN::Execute(dword delta)
{
    float deltaSeconds = (float)delta * 0.001f;
    CVECTOR viewPos = m_view->pos;

    for (int splashTimerIndex = 0; splashTimerIndex < m_splashCount; ++splashTimerIndex)
        m_splashes[splashTimerIndex].timer += delta;

    for (int dropSpawnAttempt = 0; dropSpawnAttempt < 50; ++dropSpawnAttempt)
    {
        if (m_dropCount < RAIN_MAX_DROPS)
        {
            RAIN_DROP drop;
            float randomValue = (float)rand() / 32767.0f;
            drop.x = randomValue * 0.8f - 0.4f;
            drop.y = 1.5f;
            randomValue = (float)rand() / 32767.0f;
            drop.z = randomValue * 0.8f - 0.4f;
            m_drops[m_dropCount] = drop;
            ++m_dropCount;
        }
    }

    for (int splashSpawnAttempt = 0; splashSpawnAttempt < 400; ++splashSpawnAttempt)
    {
        if (m_splashCount < RAIN_MAX_SPLASHES)
        {
            CVECTOR offset;
            float randomValue = (float)rand() / 32767.0f;
            offset.x = randomValue * 8.0f - 4.0f;
            randomValue = (float)rand() / 32767.0f;
            offset.z = randomValue * 8.0f - 4.0f;
            CVECTOR pos;
            pos.x = viewPos.x + offset.x;
            pos.y = viewPos.y + 2.0f;
            pos.z = viewPos.z + offset.z;
            m_splashes[m_splashCount].pos = pos;
            m_splashes[m_splashCount].pos.y =
                m_sea->WaveHeight(m_splashes[m_splashCount].pos.x, m_splashes[m_splashCount].pos.z);
            m_splashes[m_splashCount].timer = 0;
            ++m_splashCount;
        }
    }

    for (int dropIndex = 0; dropIndex < m_dropCount; ++dropIndex)
    {
        m_drops[dropIndex].y -= deltaSeconds * 2.0f;
        if (m_drops[dropIndex].y < 0.0f)
        {
            m_drops[dropIndex] = m_drops[m_dropCount - 1];
            --m_dropCount;
        }
    }

    for (int splashIndex = 0; splashIndex < m_splashCount; ++splashIndex)
    {
        if (m_splashes[splashIndex].timer > 400)
        {
            m_splashes[splashIndex] = m_splashes[m_splashCount - 1];
            --m_splashCount;
        }
    }

    return 1;
}
