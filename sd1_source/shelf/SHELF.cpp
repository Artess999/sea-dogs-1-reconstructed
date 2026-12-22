#include <windows.h>
#include "face.h"
#include "vec3.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#pragma optimize("a", on)
#include "SHELF.h"
#pragma optimize("a", off)
#include "message_cursor.h"

static void __fastcall GenerateHeights(int xMin, int yMin, int xMax, int yMax);

__declspec(dllexport) Entity *CreateEntity()
{
    return new SHELF;
}

dword SHELF::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_texture = m_service->LoadTextureResource((dword) "shelf.tf");
    m_flags = 0x41;
    return 1;
}

SHELF::SHELF()
{
    unk_10 = -1;
    unk_94 = 0.5f;
    unk_98 = 0.5f;
    m_uvScale = 1.0f;
    unk_A0 = 0;
    m_gridCells = 0x10;
    m_cellSize = 0.5f;
    m_mesh.mode = 0;
    m_mesh.unk_14 = 0;
    m_mesh.unk_18 = 0;
    m_mesh.vertexCount = 357;
    m_mesh.triangleCount = 640;
    m_mesh.vertices = new SHELF_VERTEX[m_mesh.vertexCount];
    m_mesh.triangles = new SHELF_TRIANGLE[m_mesh.triangleCount];

    g_height = new byte[0x10000];
    memset(g_height, 0, 0x10000);
    srand(0x777);
    g_height[0] = 0;
    GenerateHeights(0, 0, 256, 256);

    byte *heightData = g_height;
    for (int y = 0; y < 256; ++y)
    {
        for (int x = 0; x < 256; ++x)
        {
            heightData[(((y) & 0xFF) << 8) + ((x) & 0xFF)] =
                (byte)((heightData[(((y + 1) & 0xFF) << 8) + ((x) & 0xFF)]
                        + heightData[(((y - 1) & 0xFF) << 8) + ((x) & 0xFF)]
                        + heightData[(((y) & 0xFF) << 8) + ((x + 1) & 0xFF)]
                        + heightData[(((y) & 0xFF) << 8) + ((x - 1) & 0xFF)])
                       >> 2);
        }
    }
}

// Module-global zero vector, initialised through an inline helper so the
// compiler emits its dynamic initializer beside the module functions.
inline VEC3 MakeZeroVec()
{
    VEC3 zeroVec;
    zeroVec.x = 0.0f;
    zeroVec.y = 0.0f;
    zeroVec.z = 0.0f;
    return zeroVec;
}

static VEC3 g_zero = MakeZeroVec();

byte *g_height;

static inline VEC3 operator+(const VEC3 &left, const VEC3 &right)
{
    VEC3 sum;
    sum.x = left.x + right.x;
    sum.y = left.y + right.y;
    sum.z = left.z + right.z;
    return sum;
}

static inline VEC3 operator*(const VEC3 &vec, float scale)
{
    VEC3 product;
    product.x = vec.x * scale;
    product.y = vec.y * scale;
    product.z = vec.z * scale;
    return product;
}

static inline void MakeEdgeVertex(SHELF_VERTEX *dstVertex, SHELF_VERTEX *srcVertex, VEC3 cameraPos, SHELF *shelf)
{
    VEC3 sourcePos = srcVertex->pos;
    dstVertex->color = 0;
    dstVertex->color2 = 0xFF000000;
    float deltaX = sourcePos.x - cameraPos.x;
    float deltaY = 0.0f;
    float deltaZ = sourcePos.z - cameraPos.z;
    float distance = (float)sqrt(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);

    VEC3 normal;
    normal.x = deltaX / distance;
    normal.y = deltaY / distance;
    normal.z = deltaZ / distance;

    VEC3 offset;
    offset.x = cameraPos.x;
    offset.y = sourcePos.y;
    offset.z = cameraPos.z;
    VEC3 projectedPos = normal * 1000.0f + offset;
    dstVertex->pos = projectedPos;

    dstVertex->u = shelf->m_uvScale * dstVertex->x;
    dstVertex->v = dstVertex->z * shelf->m_uvScale;
}

long SHELF::Realize(dword, long)
{

    SHELF_VIEW *cameraView = (SHELF_VIEW *)m_api->GetCamera(0);
    VEC3 cameraPos = cameraView->pos;

    float viewMatrix[16];
    memset(viewMatrix, 0, sizeof(viewMatrix));
    viewMatrix[0] = viewMatrix[5] = viewMatrix[10] = 1.0f;
    m_service->ApplyTransform((dword)viewMatrix);

    SHELF_ISLAND *island = (SHELF_ISLAND *)m_api->GetEntity(m_api->FindEntityByName((char *)"ISLAND", 0));

    float islandRadiusSq;
    int useBillboard = (island == 0);
    if (island)
    {
        islandRadiusSq = island->rx * island->rx + island->rz * island->rz;
        float islandDeltaZ = cameraPos.z - island->z;
        float islandDeltaX = cameraPos.x - island->x;
        if (islandDeltaZ * islandDeltaZ + islandDeltaX * islandDeltaX - islandRadiusSq > 250.0f)
            useBillboard = true;
    }

    if (useBillboard)
    {
        TEXTURED_VERTEX3 billboardFaces[3];
        billboardFaces[0].y = -5.5f;
        billboardFaces[0].color = 0;
        billboardFaces[0].back = 0xFF000000;
        billboardFaces[1].y = -5.5f;
        billboardFaces[1].color = 0;
        billboardFaces[1].back = 0xFF000000;
        billboardFaces[2].y = -5.5f;
        billboardFaces[2].color = 0;
        billboardFaces[2].back = 0xFF000000;

        float billboardAngle = -cameraView->yaw;
        float cosAngle = (float)cos(billboardAngle);
        float sinAngle = (float)sin(billboardAngle);
        float negCosOffset = cosAngle * -1000.0f;
        float negSinOffset = sinAngle * -1000.0f;

        billboardFaces[0].x = negCosOffset - negSinOffset + cameraPos.x;
        billboardFaces[0].z = negSinOffset + negCosOffset + cameraPos.z;
        billboardFaces[0].tw = billboardFaces[0].x;
        billboardFaces[0].th = billboardFaces[0].z;

        float posCosOffset = cosAngle * 1000.0f;
        billboardFaces[1].x = posCosOffset - negSinOffset + cameraPos.x;
        billboardFaces[1].tw = billboardFaces[1].x;
        float posSinOffset = sinAngle * 1000.0f;
        billboardFaces[1].z = negCosOffset + posSinOffset + cameraPos.z;
        billboardFaces[1].th = billboardFaces[1].z;
        billboardFaces[2].x = posCosOffset - posSinOffset + cameraPos.x;
        billboardFaces[2].z = posSinOffset + cameraPos.z + posCosOffset;
        billboardFaces[2].tw = billboardFaces[2].x;
        billboardFaces[2].th = billboardFaces[2].z;

        m_service->DrawClippedPolygon((dword)m_texture, (dword)&billboardFaces[0], 1);

        billboardFaces[1] = billboardFaces[2];
        billboardFaces[2].x = negCosOffset - posSinOffset + cameraPos.x;
        billboardFaces[2].z = negSinOffset + cameraPos.z + posCosOffset;
        billboardFaces[2].y = -5.5f;
        billboardFaces[2].tw = billboardFaces[2].x;
        billboardFaces[2].th = billboardFaces[2].z;
        billboardFaces[2].color = 0;
        billboardFaces[2].back = 0xFF000000;

        m_service->DrawClippedPolygon((dword)m_texture, (dword)&billboardFaces[0], 1);
        return 1;
    }

    int vertexStride = m_gridCells + 1;
    int halfCells = m_gridCells >> 1;
    SHELF_VERTEX *vertex = m_mesh.vertices;
    int startX = (int)(cameraPos.x / m_cellSize) - halfCells;
    int startZ = (int)(cameraPos.z / m_cellSize) - halfCells;
    for (int gridZ = startZ; gridZ < startZ + vertexStride; ++gridZ)
    {
        float worldZ = (float)gridZ * m_cellSize;
        for (int gridX = startX; gridX < startX + vertexStride; ++gridX)
        {
            int rowOffset = (gridZ & 0xFF) << 8;
            float worldX = (float)gridX * m_cellSize;
            int height = g_height[rowOffset + (gridX & 0xFF)];

            VEC3 worldPos;
            worldPos.x = worldX;
            worldPos.y = (float)(-(height * 0.005 + 0.2));
            worldPos.z = worldZ;
            vertex->pos = worldPos;
            vertex->u = vertex->x * m_uvScale;
            vertex->v = vertex->z * m_uvScale;

            float islandDeltaX = vertex->x - island->x;
            float islandDeltaZ = vertex->z - island->z;
            float distanceSq = islandDeltaX * islandDeltaX + islandDeltaZ * islandDeltaZ;
            if (distanceSq >= islandRadiusSq)
            {
                float heightExpArg = (float)((distanceSq - islandRadiusSq) * -0.001f);
                vertex->y = (float)(vertex->y - (1.0 - exp(heightExpArg)) * 10.0);
            }

            float cameraDeltaX = vertex->x - cameraPos.x;
            float cameraDeltaY = vertex->y - cameraPos.y;
            float cameraDeltaZ = vertex->z - cameraPos.z;
            float fogExponent =
                (float)sqrt(cameraDeltaX * cameraDeltaX + cameraDeltaY * cameraDeltaY + cameraDeltaZ * cameraDeltaZ)
                * vertex->y * -0.8f / cameraDeltaY;
            float fogFactor = (float)exp(fogExponent);
            int shade = (int)(fogFactor * 255.0f);
            vertex->color = shade | (shade << 8) | (shade << 16);
            vertex->color2 = 0xFF000000;
            ++vertex;
        }
    }

    SHELF_TRIANGLE *triangle = m_mesh.triangles;
    for (int rowIndex = 0; rowIndex < m_gridCells; ++rowIndex)
    {
        int cellZ = startZ + rowIndex;
        int rowBase = rowIndex * vertexStride;
        for (int columnIndex = 0; columnIndex < m_gridCells; ++columnIndex)
        {
            int diagonalFlip = ((startX + columnIndex) ^ cellZ) & 1;
            int vertexIndex = rowBase + columnIndex + diagonalFlip;
            int otherIndex = rowBase + columnIndex - diagonalFlip;

            triangle->v[0] = vertexIndex;
            triangle->v[1 + diagonalFlip] = vertexStride + vertexIndex;
            triangle->v[2 - diagonalFlip] = vertexStride + otherIndex + 1;
            triangle->texture = m_texture;
            triangle++;
            triangle->v[0] = vertexStride + otherIndex + 1;
            triangle->v[1 + diagonalFlip] = otherIndex + 1;
            triangle->v[2 - diagonalFlip] = vertexIndex;
            triangle->texture = m_texture;
            triangle++;
        }
    }

    int skirtBase = vertexStride * vertexStride;
    SHELF_VERTEX *srcVertexPtr;
    SHELF_VERTEX *dstVertexPtr = m_mesh.vertices + skirtBase;

    srcVertexPtr = m_mesh.vertices;
    for (int topEdgeIndex = 0; topEdgeIndex < vertexStride; ++topEdgeIndex)
    {
        MakeEdgeVertex(dstVertexPtr, srcVertexPtr, cameraPos, this);
        dstVertexPtr++;
        srcVertexPtr++;
    }

    {
        int skirtIndex = 1;
        for (int topStripIndex = 0; topStripIndex < m_gridCells; ++topStripIndex)
        {
            int prevSkirtIndex = skirtBase + skirtIndex - 1;
            int currSkirtIndex = skirtBase + skirtIndex;
            triangle->v[0] = prevSkirtIndex;
            triangle->v[1] = skirtIndex;
            triangle->v[2] = currSkirtIndex;
            triangle->texture = m_texture;
            triangle++;
            triangle->v[0] = skirtIndex;
            triangle->v[1] = prevSkirtIndex;
            triangle->v[2] = skirtIndex - 1;
            triangle->texture = m_texture;
            triangle++;
            ++skirtIndex;
        }
    }

    srcVertexPtr = m_mesh.vertices + skirtBase - 1;
    for (int bottomEdgeIndex = 0; bottomEdgeIndex < vertexStride; ++bottomEdgeIndex)
    {
        MakeEdgeVertex(dstVertexPtr, srcVertexPtr, cameraPos, this);
        dstVertexPtr++;
        srcVertexPtr--;
    }

    {
        int outerIndex = skirtBase + vertexStride;
        int innerIndex = skirtBase - 2;
        int trailingIndex = skirtBase - 1;
        for (int bottomStripIndex = 0; bottomStripIndex < m_gridCells; ++bottomStripIndex)
        {
            triangle->v[0] = outerIndex;
            triangle->v[1] = innerIndex;
            triangle->v[2] = outerIndex + 1;
            triangle->texture = m_texture;
            triangle++;
            triangle->v[0] = innerIndex;
            triangle->v[1] = outerIndex;
            triangle->v[2] = trailingIndex;
            triangle->texture = m_texture;
            triangle++;
            --trailingIndex;
            --innerIndex;
            ++outerIndex;
        }
    }

    srcVertexPtr = m_mesh.vertices + vertexStride - 1;
    for (int rightEdgeIndex = 0; rightEdgeIndex < vertexStride; ++rightEdgeIndex)
    {
        MakeEdgeVertex(dstVertexPtr, srcVertexPtr, cameraPos, this);
        dstVertexPtr++;
        srcVertexPtr += vertexStride;
    }

    {
        int skirtVertex = skirtBase + vertexStride * 2;
        int srcIndex = vertexStride - 1;
        int nextRowIndex = vertexStride + vertexStride - 1;
        for (int rightStripIndex = 0; rightStripIndex < m_gridCells; ++rightStripIndex)
        {
            triangle->v[0] = skirtVertex;
            triangle->v[1] = nextRowIndex;
            triangle->v[2] = skirtVertex + 1;
            triangle->texture = m_texture;
            triangle++;
            triangle->v[0] = nextRowIndex;
            triangle->v[1] = skirtVertex;
            triangle->v[2] = srcIndex;
            triangle->texture = m_texture;
            triangle++;
            ++skirtVertex;
            srcIndex += vertexStride;
            nextRowIndex += vertexStride;
        }
    }

    srcVertexPtr = m_mesh.vertices + (vertexStride - 1) * vertexStride;
    for (int leftEdgeIndex = 0; leftEdgeIndex < vertexStride; ++leftEdgeIndex)
    {
        MakeEdgeVertex(dstVertexPtr, srcVertexPtr, cameraPos, this);
        dstVertexPtr++;
        srcVertexPtr -= vertexStride;
    }

    {
        int skirtVertex = skirtBase + vertexStride * 3;
        int srcIndex = vertexStride * (vertexStride - 1);
        for (int leftStripIndex = 0; leftStripIndex < m_gridCells; ++leftStripIndex)
        {
            triangle->v[0] = skirtVertex;
            triangle->v[1] = srcIndex - vertexStride;
            triangle->v[2] = skirtVertex + 1;
            triangle->texture = m_texture;
            triangle++;
            triangle->v[0] = srcIndex - vertexStride;
            triangle->v[1] = skirtVertex;
            triangle->v[2] = srcIndex;
            triangle->texture = m_texture;
            triangle++;
            skirtVertex++;
            srcIndex -= vertexStride;
        }
    }

    m_service->DrawMesh((dword)&m_mesh);
    return 1;
}

dword SHELF::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD messageHead = ((MESSAGE_CURSOR *)pData)->head;
    if (messageHead.type == 0x0D)
    {
        SHELF_MESSAGE_0D *payload = (SHELF_MESSAGE_0D *)&((MESSAGE_CURSOR *)pData)->payload.word.word0;
        m_texture = m_service->LoadTextureResource((dword)payload->name);
    }

    return 0;
}

static void __fastcall GenerateHeights(int xMin, int yMin, int xMax, int yMax)
{
    if (xMax - xMin < 2)
        return;

    int midX = (xMin + xMax) >> 1;
    int midY = (yMin + yMax) >> 1;

    if (!g_height[(unsigned char)midX + (((unsigned char)yMin) << 8)])
    {
        unsigned char leftHeight = g_height[(((unsigned char)yMin) << 8) + (unsigned char)xMin];
        unsigned char rightHeight = g_height[(((unsigned char)yMin) << 8) + (unsigned char)xMax];
        int midpointHeight = ((leftHeight + rightHeight) >> 1) + ((((xMax - xMin) * (rand() - 0x4000)) << 6) >> 15);
        if (midpointHeight < 1)
            midpointHeight = 1;
        else if (midpointHeight > 255)
            midpointHeight = 255;
        g_height[(unsigned char)midX + (((unsigned char)yMin) << 8)] = midpointHeight;
    }

    if (!g_height[(unsigned char)xMax + (((unsigned char)midY) << 8)])
    {
        unsigned char topHeight = g_height[(unsigned char)xMax + (((unsigned char)yMin) << 8)];
        unsigned char bottomHeight = g_height[(unsigned char)xMax + (((unsigned char)yMax) << 8)];
        int midpointHeight = ((topHeight + bottomHeight) >> 1) + ((((xMax - xMin) * (rand() - 0x4000)) << 6) >> 15);
        if (midpointHeight < 1)
            midpointHeight = 1;
        else if (midpointHeight > 255)
            midpointHeight = 255;
        g_height[(unsigned char)xMax + (((unsigned char)midY) << 8)] = midpointHeight;
    }

    if (!g_height[(((unsigned char)yMax) << 8) + (unsigned char)midX])
    {
        unsigned char leftHeight = g_height[(((unsigned char)yMax) << 8) + (unsigned char)xMin];
        unsigned char rightHeight = g_height[(((unsigned char)yMax) << 8) + (unsigned char)xMax];
        int midpointHeight = ((leftHeight + rightHeight) >> 1) + ((((xMax - xMin) * (rand() - 0x4000)) << 6) >> 15);
        if (midpointHeight < 1)
            midpointHeight = 1;
        else if (midpointHeight > 255)
            midpointHeight = 255;
        g_height[(((unsigned char)yMax) << 8) + (unsigned char)midX] = midpointHeight;
    }

    if (!g_height[(((unsigned char)midY) << 8) + (unsigned char)xMin])
    {
        unsigned char topHeight = g_height[(((unsigned char)yMin) << 8) + (unsigned char)xMin];
        unsigned char bottomHeight = g_height[(((unsigned char)yMax) << 8) + (unsigned char)xMin];
        int midpointHeight = ((topHeight + bottomHeight) >> 1) + ((((xMax - xMin) * (rand() - 0x4000)) << 6) >> 15);
        if (midpointHeight < 1)
            midpointHeight = 1;
        else if (midpointHeight > 255)
            midpointHeight = 255;
        g_height[(((unsigned char)midY) << 8) + (unsigned char)xMin] = midpointHeight;
    }

    unsigned char *centerCellPtr = &g_height[(((unsigned char)midY) << 8) + (unsigned char)midX];
    if (!*centerCellPtr)
    {
        *centerCellPtr = (unsigned char)(((unsigned char)g_height[(((unsigned char)yMin) << 8) + (unsigned char)xMin]
                                          + (unsigned char)g_height[(((unsigned char)yMin) << 8) + (unsigned char)xMax]
                                          + (unsigned char)g_height[(((unsigned char)yMax) << 8) + (unsigned char)xMin]
                                          + (unsigned char)g_height[(((unsigned char)yMax) << 8) + (unsigned char)xMax])
                                         >> 2);
    }

    GenerateHeights(xMin, yMin, midX, midY);
    GenerateHeights(midX, yMin, xMax, midY);
    GenerateHeights(midX, midY, xMax, yMax);
    GenerateHeights(xMin, midY, midX, yMax);
}
