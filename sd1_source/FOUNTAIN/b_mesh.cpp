#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "FOUNTAIN.h"

FOUNTAIN_TEXGROUP g_tex1[3] = {{1, {0, 0, 0}, 16, {"vsplesk.tf", 0, 0, 0}, {INVALID_TEXTURE, 0, 0, 0}},
                               {1, {0, 0, 0}, 16, {"vsplesk_1.tf", 0, 0, 0}, {INVALID_TEXTURE, 0, 0, 0}},
                               {1, {0, 0, 0}, 16, {"vsplesk_2.tf", 0, 0, 0}, {INVALID_TEXTURE, 0, 0, 0}}};

FOUNTAIN_TEXGROUP g_tex2[3] = {{1, {0, 0, 0}, 16, {"fountan.tf", 0, 0, 0}, {INVALID_TEXTURE, 0, 0, 0}},
                               {1, {0, 0, 0}, 16, {"fountan.tf", 0, 0, 0}, {INVALID_TEXTURE, 0, 0, 0}},
                               {1, {0, 0, 0}, 16, {"fountan.tf", 0, 0, 0}, {INVALID_TEXTURE, 0, 0, 0}}};

FOUNTAIN_MESH::FOUNTAIN_MESH()
{
    srand(GetTickCount() ^ (unsigned int)this);

    double angle = 0.0;
    FOUNTAIN_TRI *tri = m_tri;
    for (int vertexCursor = 2, fanVertexIndex = 0, triPairIndex = 0; vertexCursor < 18;
         vertexCursor += 4, fanVertexIndex++, triPairIndex += 2)
    {
        int vertexBase = vertexCursor - 2;
        float halfCos = (float)(cos(angle) * 0.5);
        float halfSin = (float)(sin(angle) * 0.5);

        m_template[vertexBase + 0].x = halfCos * 0.075f;
        m_template[vertexBase + 0].y = 0.0f;
        m_template[vertexBase + 0].z = halfSin * 0.075f;
        m_template[vertexBase + 0].u = 0.0f;
        m_template[vertexBase + 0].v = 0.25f;

        m_template[vertexBase + 1].x = -m_template[vertexBase + 0].x;
        m_template[vertexBase + 1].y = 0.0f;
        m_template[vertexBase + 1].z = -m_template[vertexBase + 0].z;
        m_template[vertexBase + 1].u = 0.25f;
        m_template[vertexBase + 1].v = 0.25f;

        m_template[vertexBase + 2].x = -m_template[vertexBase + 0].x;
        m_template[vertexBase + 2].y = 0.105f;
        m_template[vertexBase + 2].z = -m_template[vertexBase + 0].z;
        m_template[vertexBase + 2].u = 0.25f;
        m_template[vertexBase + 2].v = 0.005f;

        m_template[vertexBase + 3].x = m_template[vertexBase + 0].x;
        m_template[vertexBase + 3].y = 0.105f;
        m_template[vertexBase + 3].z = m_template[vertexBase + 0].z;
        m_template[vertexBase + 3].u = 0.0f;
        m_template[vertexBase + 3].v = 0.005f;

        m_template[16 + fanVertexIndex].x = m_template[vertexBase + 0].x * 1.2f;
        m_template[16 + fanVertexIndex].y = 0.005f;
        m_template[16 + fanVertexIndex].z = m_template[vertexBase + 0].z * 1.2f;
        m_template[16 + fanVertexIndex].u = (0.5f - halfCos * 1.05f) * 0.25f;
        m_template[16 + fanVertexIndex].v = (0.5f - halfSin * 1.05f) * 0.25f;

        m_template[20 + fanVertexIndex].x = m_template[vertexBase + 1].x * 1.2f;
        m_template[20 + fanVertexIndex].y = 0.005f;
        m_template[20 + fanVertexIndex].z = m_template[vertexBase + 1].z * 1.2f;
        m_template[20 + fanVertexIndex].u = (halfCos * 1.05f + 0.5f) * 0.25f;
        m_template[20 + fanVertexIndex].v = (halfSin * 1.05f + 0.5f) * 0.25f;

        m_tri[triPairIndex].vertex0 = vertexBase;
        m_tri[triPairIndex].vertex1 = vertexBase + 1;
        m_tri[triPairIndex].vertex2 = vertexBase + 2;
        m_tri[triPairIndex].texture = 0;

        m_tri[triPairIndex + 1].vertex0 = vertexBase + 3;
        m_tri[triPairIndex + 1].vertex1 = vertexBase;
        m_tri[triPairIndex + 1].vertex2 = vertexBase + 2;
        m_tri[triPairIndex + 1].texture = 0;

        angle += 0.7853981633974475;
    }

    FOUNTAIN_VERTEX *centerVertex = &m_template[24];
    centerVertex->u = 0.125f;
    centerVertex->v = 0.125f;
    centerVertex->x = 0.0f;
    centerVertex->y = 0.01f;
    centerVertex->z = 0.0f;

    for (int fanTriangleIndex = 0; fanTriangleIndex < 8; fanTriangleIndex++)
    {
        tri[8 + fanTriangleIndex].vertex0 = fanTriangleIndex + 16;
        tri[8 + fanTriangleIndex].vertex1 = 24;
        tri[8 + fanTriangleIndex].vertex2 = ((fanTriangleIndex + 1) % 8) + 16;
        tri[8 + fanTriangleIndex].texture = 0;
    }

    for (int templateIndex = 0; templateIndex < (int)(sizeof(m_template) / sizeof(m_template[0])); templateIndex++)
        m_template[templateIndex].color2 = 0xFF000000;

    m_pTris = m_tri;
    unk_14 = 0;
    m_flags = 0;
    unk_18 = 0;
    m_verts = m_work;
    m_triCount = 16;
    m_vertCount = 25;
}

FOUNTAIN_MESH::~FOUNTAIN_MESH()
{
}

void FOUNTAIN_MESH::LoadTextures(SERVICE *renderer)
{
    for (int groupIndex = 0; groupIndex < (int)(sizeof(g_tex1) / sizeof(g_tex1[0])); groupIndex++)
    {
        for (int tex1Variant = 0; tex1Variant < g_tex1[groupIndex].variantCount; tex1Variant++)
            g_tex1[groupIndex].handles[tex1Variant] =
                renderer->LoadTextureResource((dword)g_tex1[groupIndex].names[tex1Variant]);

        for (int tex2Variant = 0; tex2Variant < g_tex2[groupIndex].variantCount; tex2Variant++)
            g_tex2[groupIndex].handles[tex2Variant] =
                renderer->LoadTextureResource((dword)g_tex2[groupIndex].names[tex2Variant]);
    }
}

int FOUNTAIN_MESH::RandType()
{
    return rand() % 3;
}

void FOUNTAIN_MESH::Render(FOUNTAIN_PARTICLE *particle, SEA *sea)
{
    float scaledAge = particle->AgeClamped() * g_tex1[particle->type].frames;
    int sheetIndex = (int)(scaledAge * 0.0625f);
    float framePosition = scaledAge - (float)(16 * sheetIndex);
    int frameIndex = (int)framePosition;
    float uOffset = (float)(frameIndex % 4) * 0.25f;
    float vOffset = (float)(frameIndex / 4) * 0.25f;

    float waterHeight = sea->WaveHeight(particle->x, particle->z);

    memcpy(m_work, m_template, sizeof(m_work));

    for (int splashVertexIndex = 0; splashVertexIndex < 16; splashVertexIndex++)
    {
        m_work[splashVertexIndex].x += particle->x;
        m_work[splashVertexIndex].y += waterHeight;
        m_work[splashVertexIndex].z += particle->z;
        m_work[splashVertexIndex].u += uOffset;
        m_work[splashVertexIndex].v += vOffset;
        m_work[splashVertexIndex].color = particle->color;
    }

    for (int fanVertexIndex = 0; fanVertexIndex < 9; fanVertexIndex++)
    {
        m_work[16 + fanVertexIndex].x += particle->x;
        m_work[16 + fanVertexIndex].y = sea->WaveHeight(particle->x, particle->z) + 0.008f;
        m_work[16 + fanVertexIndex].z += particle->z;
        m_work[16 + fanVertexIndex].u += uOffset;
        m_work[16 + fanVertexIndex].v += vOffset;
        m_work[16 + fanVertexIndex].color = particle->color;
    }

    dword splashHandle = g_tex1[particle->type].handles[sheetIndex];
    for (int splashTriangleIndex = 0; splashTriangleIndex < FOUNTAIN_SPLASH_TRIANGLE_COUNT; splashTriangleIndex++)
        m_tri[splashTriangleIndex].texture = splashHandle;

    dword fanHandle = g_tex2[particle->type].handles[sheetIndex];
    for (int fanTriangleIndex = 8; fanTriangleIndex < (int)(sizeof(m_tri) / sizeof(m_tri[0])); fanTriangleIndex++)
        m_tri[fanTriangleIndex].texture = fanHandle;
}

void FOUNTAIN_MESH::Submit(SERVICE *renderer)
{
    renderer->DrawMesh((dword)this);
}
