#include <windows.h>
#include "face.h"
#include "cvector.h"
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "LIGHTNING.h"

__declspec(dllexport) Entity *CreateEntity()
{
    return new LIGHTNING;
}

LIGHTNING::~LIGHTNING()
{
    if (m_handle >= 0)
        m_service->RemoveLight((dword)m_handle);
}

dword LIGHTNING::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_view = (LIGHTNING_VIEW *)m_api->GetCamera(0);
    if (!m_view)
        return 0;

    m_sound = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_sound)
        return 0;

    m_flags = 9;
    m_texture = m_service->LoadTextureResource((dword) "lightning.tf");
    if (m_texture <= 0)
        return 0;

    m_view = (LIGHTNING_VIEW *)m_api->GetCamera(0);
    if (!m_view)
        return 0;

    memset(m_matrix, 0, sizeof(m_matrix));
    for (int i = 0; i < 3; ++i)
        m_matrix[i][i] = 1.0f;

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

dword LIGHTNING::Execute(dword delta)
{
    if (!m_active)
    {
        m_timer += delta;
        if (m_timer > (dword)rand() * 3000 / 32767 + 5000)
        {
            srand(GetTickCount());
            memset(m_matrix, 0, sizeof(m_matrix));
            for (int i = 0; i < 3; ++i)
                m_matrix[i][i] = 1.0f;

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

long LIGHTNING::Realize(dword delta, long)
{

    if (!m_active)
        return 0xFFFFFFFF;

    if (m_thunder)
    {
        m_timer += delta;
        if (m_timer >= (dword)rand() * 3000 / 32767 + 5000)
        {
            m_sound->PlaySoundByName("thunder", 0, 0);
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
            m_progress = m_pointCount;
            int remainingLife = --m_life;
            if (remainingLife > 2)
                DrawThunder(1);
            else if (remainingLife > 0)
                DrawThunder(0);
            if (m_life <= 0)
            {
                if (m_handle >= 0)
                    m_service->RemoveLight((dword)m_handle);
                m_handle = -1;
                m_thunder = 1;
            }
        }
    }

    m_mesh.m_triangleCount = m_progress * 4;
    m_mesh.m_vertexCount = m_progress * 8;

    if (m_handle == -1)
        m_handle = m_service->AddLight();

    if (m_handle >= 0 && !m_quadVisible)
    {
        LIGHTNING_QUAD *quad = (LIGHTNING_QUAD *)m_service->GetLight((dword)m_handle);
        quad->unk_08 = 2;
        quad->m_exponent = 0;
        quad->m_scale = 3.0f;
        quad->pos = m_points[m_progress + 2];
        CVECTOR scale;
        scale.x = 1.0f;
        scale.y = 0.8f;
        scale.z = 0.8f;
        quad->scale = scale;
        m_quadVisible = 1;
    }

    m_service->ApplyTransform((dword)m_matrix);
    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    m_service->DrawMesh((dword)&m_mesh);
    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    return 0;
}

void LIGHTNING::GenerateStrike()
{
    CVECTOR currentPoint;
    CVECTOR nextPoint;

    float angle = 0.6f - (float)rand() * 0.000036622212f + m_view->m_yaw;
    float radius = (float)rand() * 0.0045777764f + 50.0f;
    currentPoint.x = (float)sin(angle) * radius + m_view->m_positionX;
    float randomValue = (float)rand() / 32767.0f;
    currentPoint.y = randomValue * 30.0f + 70.0f;
    currentPoint.z = (float)cos(angle) * radius + m_view->m_positionZ;

    do
    {
        randomValue = (float)rand() / 32767.0f;
        nextPoint.y = currentPoint.y - (randomValue + 1.0f) * 6.0f;
        float spread = nextPoint.y * 8.0f;
        spread = spread * 0.01f;
        float negSpreadX = -spread;
        float negSpreadZ = -spread;
        randomValue = (float)rand() / 32767.0f;
        nextPoint.x = randomValue * (spread - negSpreadX) + negSpreadX + currentPoint.x;
        randomValue = (float)rand() / 32767.0f;
        nextPoint.z = randomValue * (spread - negSpreadZ) + negSpreadZ + currentPoint.z;
        AddSegment(currentPoint, nextPoint);
        currentPoint = nextPoint;
    } while (nextPoint.y > 0.06f);

    randomValue = (float)rand() / 32767.0f;
    int outerBranchCount = (int)(randomValue * 4.0f + 2.0f);
    randomValue = (float)rand() / 32767.0f;
    int innerBranchCount = (int)(randomValue * 4.0f + 2.0f);

    if (outerBranchCount > 0)
    {
        int outerCount = outerBranchCount;
        do
        {
            float pointRange = (float)m_pointCount - 2.0f;
            randomValue = (float)rand() / 32767.0f;
            int pointIndex = (int)(randomValue * pointRange);
            currentPoint = m_points[pointIndex];

            if (innerBranchCount > 0)
            {
                int innerCount = innerBranchCount;
                do
                {
                    randomValue = (float)rand() / 32767.0f;
                    nextPoint.y = currentPoint.y - (randomValue + 1.0f) * 6.0f;
                    float spread = nextPoint.y * 8.0f;
                    spread = spread * 0.01f;
                    float negSpreadX = -spread;
                    float negSpreadZ = -spread;
                    randomValue = (float)rand() / 32767.0f;
                    nextPoint.x = randomValue * (spread - negSpreadX) + negSpreadX + currentPoint.x;
                    randomValue = (float)rand() / 32767.0f;
                    nextPoint.z = randomValue * (spread - negSpreadZ) + negSpreadZ + currentPoint.z;
                    AddSegment(currentPoint, nextPoint);
                    currentPoint = nextPoint;
                } while (--innerCount);
            }
        } while (--outerCount);
    }

    m_mesh.unk_14 = 1;
    m_mesh.unk_18 = -1;
    m_mesh.unk_00 = 0;
    m_mesh.m_triangles = m_triangles;
    m_mesh.m_vertices = m_vertices;
}

void LIGHTNING::AddSegment(CVECTOR start, CVECTOR end)
{
    if (m_vertexCursor < 1024 && m_triangleCursor < 512)
    {
        if (end.y < 0.05f)
            end.y = 0.05f;

        m_vertices[m_vertexCursor].color = 0x00555555;
        m_vertices[m_vertexCursor].x = start.x;
        m_vertices[m_vertexCursor].y = start.y;
        m_vertices[m_vertexCursor].z = start.z - 0.35f;
        m_vertices[m_vertexCursor].color2 = 0xFF606060;
        m_vertices[m_vertexCursor].u = 0.0f;
        m_vertices[m_vertexCursor].v = 0.0f;

        m_vertices[m_vertexCursor + 1].color = 0x00555555;
        m_vertices[m_vertexCursor + 1].x = start.x;
        m_vertices[m_vertexCursor + 1].y = start.y;
        m_vertices[m_vertexCursor + 1].z = start.z + 0.35f;
        m_vertices[m_vertexCursor + 1].color2 = 0xFF606060;
        m_vertices[m_vertexCursor + 1].u = 1.0f;
        m_vertices[m_vertexCursor + 1].v = 0.0f;

        m_vertices[m_vertexCursor + 2].color = 0x00555555;
        m_vertices[m_vertexCursor + 2].x = end.x;
        m_vertices[m_vertexCursor + 2].y = end.y;
        m_vertices[m_vertexCursor + 2].z = end.z + 0.35f;
        m_vertices[m_vertexCursor + 2].color2 = 0xFF606060;
        m_vertices[m_vertexCursor + 2].u = 1.0f;
        m_vertices[m_vertexCursor + 2].v = 1.0f;

        m_vertices[m_vertexCursor + 3].color = 0x00555555;
        m_vertices[m_vertexCursor + 3].x = end.x;
        m_vertices[m_vertexCursor + 3].y = end.y;
        m_vertices[m_vertexCursor + 3].z = end.z - 0.35f;
        m_vertices[m_vertexCursor + 3].color2 = 0xFF606060;
        m_vertices[m_vertexCursor + 3].u = 0.0f;
        m_vertices[m_vertexCursor + 3].v = 1.0f;

        m_vertices[m_vertexCursor + 4].color = 0x00555555;
        m_vertices[m_vertexCursor + 4].x = start.x - 0.35f;
        m_vertices[m_vertexCursor + 4].y = start.y;
        m_vertices[m_vertexCursor + 4].z = start.z;
        m_vertices[m_vertexCursor + 4].color2 = 0xFF606060;
        m_vertices[m_vertexCursor + 4].u = 0.0f;
        m_vertices[m_vertexCursor + 4].v = 0.0f;

        m_vertices[m_vertexCursor + 5].color = 0x00555555;
        m_vertices[m_vertexCursor + 5].x = start.x + 0.35f;
        m_vertices[m_vertexCursor + 5].y = start.y;
        m_vertices[m_vertexCursor + 5].z = start.z;
        m_vertices[m_vertexCursor + 5].color2 = 0xFF606060;
        m_vertices[m_vertexCursor + 5].u = 1.0f;
        m_vertices[m_vertexCursor + 5].v = 0.0f;

        m_vertices[m_vertexCursor + 6].color = 0x00555555;
        m_vertices[m_vertexCursor + 6].x = end.x + 0.35f;
        m_vertices[m_vertexCursor + 6].y = end.y;
        m_vertices[m_vertexCursor + 6].z = end.z;
        m_vertices[m_vertexCursor + 6].color2 = 0xFF606060;
        m_vertices[m_vertexCursor + 6].u = 1.0f;
        m_vertices[m_vertexCursor + 6].v = 1.0f;

        m_vertices[m_vertexCursor + 7].color = 0x00555555;
        m_vertices[m_vertexCursor + 7].x = end.x - 0.35f;
        m_vertices[m_vertexCursor + 7].y = end.y;
        m_vertices[m_vertexCursor + 7].z = end.z;
        m_vertices[m_vertexCursor + 7].color2 = 0xFF606060;
        m_vertices[m_vertexCursor + 7].u = 0.0f;
        m_vertices[m_vertexCursor + 7].v = 1.0f;

        int baseVertexIndex = m_vertexCursor;
        m_triangles[m_triangleCursor].texture = m_texture;
        m_triangles[m_triangleCursor].m_vertex0 = baseVertexIndex;
        m_triangles[m_triangleCursor].m_vertex1 = baseVertexIndex + 1;
        m_triangles[m_triangleCursor].m_vertex2 = baseVertexIndex + 2;
        m_triangles[m_triangleCursor + 1].texture = m_texture;
        m_triangles[m_triangleCursor + 1].m_vertex0 = baseVertexIndex;
        m_triangles[m_triangleCursor + 1].m_vertex1 = baseVertexIndex + 2;
        m_triangles[m_triangleCursor + 1].m_vertex2 = baseVertexIndex + 3;
        m_triangles[m_triangleCursor + 2].texture = m_texture;
        m_triangles[m_triangleCursor + 2].m_vertex0 = baseVertexIndex + 4;
        m_triangles[m_triangleCursor + 2].m_vertex1 = baseVertexIndex + 5;
        m_triangles[m_triangleCursor + 2].m_vertex2 = baseVertexIndex + 6;
        m_triangles[m_triangleCursor + 3].texture = m_texture;
        m_triangles[m_triangleCursor + 3].m_vertex0 = baseVertexIndex + 4;
        m_triangles[m_triangleCursor + 3].m_vertex1 = baseVertexIndex + 6;
        m_triangles[m_triangleCursor + 3].m_vertex2 = baseVertexIndex + 7;

        m_vertexCursor += 8;
        m_triangleCursor += 4;

        m_points[m_pointCount] = start;
        m_pointCount++;
    }
}

void LIGHTNING::DrawThunder(dword mode)
{

    m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
    m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);

    D3D_TLVERTEX firstTriangle[3];
    D3D_TLVERTEX secondTriangle[3];

    firstTriangle[0].color = 0x00808080;
    firstTriangle[0].color2 = 0xFF000000;
    firstTriangle[0].x = (float)m_view->m_screenLeft;
    firstTriangle[0].y = (float)m_view->m_screenTop;
    firstTriangle[0].z = 0.001f;
    firstTriangle[0].rhw = 0.5f;
    firstTriangle[0].u = 0.0f;
    firstTriangle[0].v = 0.0f;

    firstTriangle[1].color = 0x00808080;
    firstTriangle[1].color2 = 0xFF000000;
    firstTriangle[1].x = (float)m_view->m_screenRight;
    firstTriangle[1].y = (float)m_view->m_screenTop;
    firstTriangle[1].z = 0.001f;
    firstTriangle[1].rhw = 0.5f;
    firstTriangle[1].u = 0.0f;
    firstTriangle[1].v = 1.0f;

    firstTriangle[2].color = 0x00808080;
    firstTriangle[2].color2 = 0xFF000000;
    firstTriangle[2].x = (float)m_view->m_screenRight;
    firstTriangle[2].y = (float)m_view->m_screenBottom;
    firstTriangle[2].z = 0.001f;
    firstTriangle[2].rhw = 0.5f;
    firstTriangle[2].u = 1.0f;
    firstTriangle[2].v = 1.0f;

    m_service->DrawProjectedTriangles((dword)firstTriangle, (dword)m_texture);

    secondTriangle[0].color = 0x00808080;
    secondTriangle[0].color2 = 0xFF000000;
    secondTriangle[0].x = (float)m_view->m_screenRight;
    secondTriangle[0].y = (float)m_view->m_screenBottom;
    secondTriangle[0].z = 0.001f;
    secondTriangle[0].rhw = 0.5f;
    secondTriangle[0].u = 1.0f;
    secondTriangle[0].v = 1.0f;

    secondTriangle[1].color = 0x00808080;
    secondTriangle[1].color2 = 0xFF000000;
    secondTriangle[1].x = (float)m_view->m_screenLeft;
    secondTriangle[1].y = (float)m_view->m_screenBottom;
    secondTriangle[1].z = 0.001f;
    secondTriangle[1].rhw = 0.5f;
    secondTriangle[1].u = 1.0f;
    secondTriangle[1].v = 0.0f;

    secondTriangle[2].color = 0x00808080;
    secondTriangle[2].color2 = 0xFF000000;
    secondTriangle[2].x = (float)m_view->m_screenTop;
    secondTriangle[2].y = (float)m_view->m_screenLeft;
    secondTriangle[2].z = 0.001f;
    secondTriangle[2].rhw = 0.5f;
    secondTriangle[2].u = 0.0f;
    secondTriangle[2].v = 0.0f;

    m_service->DrawProjectedTriangles((dword)secondTriangle, (dword)m_texture);

    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
}
