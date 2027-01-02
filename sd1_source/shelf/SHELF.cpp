#include <windows.h>
#include "face.h"
#include "cvector.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "SHELF.h"
#include "message_cursor.h"

static void __fastcall GenerateHeights(int xMin, int yMin, int xMax, int yMax);
static int g_heightRefCount = 0;

__declspec(dllexport) Entity *CreateEntity()
{
    return new SHELF;
}

BOOL SHELF::Init(void *api)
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
    m_handle = -1;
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

    if (!g_height)
    {
        g_height = new byte[SHELF_HEIGHTMAP_BYTES];
        if (g_height)
        {
            memset(g_height, 0, SHELF_HEIGHTMAP_BYTES);
            srand(0x777);
            g_height[0] = 0;
            GenerateHeights(0, 0, 256, 256);

            byte *heightData = g_height;
            for (int y = 0; y < SHELF_GRID_SIZE; ++y)
            {
                for (int x = 0; x < SHELF_GRID_SIZE; ++x)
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
    }
    ++g_heightRefCount;
}

SHELF::~SHELF()
{
    if (g_heightRefCount > 0)
    {
        --g_heightRefCount;
    }
    if (g_heightRefCount == 0 && g_height)
    {
        delete[] g_height;
        g_height = 0;
    }
    delete[] m_mesh.vertices;
    delete[] m_mesh.triangles;
}

inline CVECTOR MakeZeroVec()
{
    CVECTOR zeroVec;
    zeroVec.x = 0.0f;
    zeroVec.y = 0.0f;
    zeroVec.z = 0.0f;
    return zeroVec;
}

static CVECTOR g_zero = MakeZeroVec();

byte *g_height;

static inline void MakeEdgeVertex(SHELF_VERTEX *dstVertex, SHELF_VERTEX *srcVertex, GAME_VECTOR cameraPos, SHELF *shelf)
{
    CVECTOR sourcePos = srcVertex->pos;
    dstVertex->color = 0;
    dstVertex->color2 = 0xFF000000;
    float deltaX = sourcePos.x - cameraPos.x;
    float deltaY = 0.0f;
    float deltaZ = sourcePos.z - cameraPos.z;
    float distance = (float)sqrt(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);

    CVECTOR normal;
    if (distance > 0.0f)
    {
        normal.x = deltaX / distance;
        normal.y = deltaY / distance;
        normal.z = deltaZ / distance;
    }
    else
    {
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 0.0f;
    }

    CVECTOR offset;
    offset.x = cameraPos.x;
    offset.y = sourcePos.y;
    offset.z = cameraPos.z;
    CVECTOR projectedPos;
    projectedPos.z = normal.z * 1000.0f + offset.z;
    projectedPos.y = normal.y * 1000.0f + offset.y;
    projectedPos.x = normal.x * 1000.0f + offset.x;
    dstVertex->pos = projectedPos;

    dstVertex->u = shelf->m_uvScale * dstVertex->pos.x;
    dstVertex->v = dstVertex->pos.z * shelf->m_uvScale;
}

long SHELF::Realize(dword, long)
{

    ENGINE_CAMERA_RECORD *cameraView = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(0);
    if (!cameraView)
    {
        return 0;
    }
    GAME_VECTOR cameraPos = cameraView->m_vecA;

    float viewMatrix[16];
    memset(viewMatrix, 0, sizeof(viewMatrix));
    viewMatrix[0] = viewMatrix[5] = viewMatrix[10] = 1.0f;
    m_service->ApplyTransform((dword)viewMatrix);

    GAME_ENTITY *island = (GAME_ENTITY *)m_api->GetEntity(m_api->FindEntityByName((char *)"ISLAND", 0));

    float islandRadiusSq;
    int useBillboard = (island == 0);
    if (island)
    {
        islandRadiusSq = island->m_boundsB.x * island->m_boundsB.x + island->m_boundsB.z * island->m_boundsB.z;
        float islandDeltaZ = cameraPos.z - island->m_boundsA.z;
        float islandDeltaX = cameraPos.x - island->m_boundsA.x;
        if (islandDeltaZ * islandDeltaZ + islandDeltaX * islandDeltaX - islandRadiusSq > 250.0f)
            useBillboard = true;
    }

    if (useBillboard)
    {
        TEXTURED_VERTEX3 billboardFaces[3];
        float billboardAngle = -cameraView->m_vecB.y;
        float cosAngle = (float)cos(billboardAngle);
        float sinAngle = (float)sin(billboardAngle);
        billboardFaces[0].y = -5.5f;
        billboardFaces[0].color = 0;
        billboardFaces[0].back = 0xFF000000;
        billboardFaces[1].y = -5.5f;
        billboardFaces[1].color = 0;
        billboardFaces[1].back = 0xFF000000;
        billboardFaces[2].y = -5.5f;
        billboardFaces[2].color = 0;
        billboardFaces[2].back = 0xFF000000;
        float negCosOffset = cosAngle * -1000.0f;
        float negSinOffset = sinAngle * -1000.0f;
        float posCosOffset = cosAngle * 1000.0f;
        float posSinOffset = sinAngle * 1000.0f;

        billboardFaces[0].x = negCosOffset - negSinOffset + cameraPos.x;
        billboardFaces[0].z = negSinOffset + negCosOffset + cameraPos.z;
        billboardFaces[0].tw = billboardFaces[0].x;
        billboardFaces[0].th = billboardFaces[0].z;

        billboardFaces[1].x = posCosOffset - negSinOffset + cameraPos.x;
        billboardFaces[1].tw = billboardFaces[1].x;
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

    int halfCells = m_gridCells >> 1;
    int vertexStride = m_gridCells + 1;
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

            CVECTOR worldPos(worldX, (float)(-(height * 0.005 + 0.2)), worldZ);
            vertex->pos = worldPos;
            vertex->u = vertex->pos.x * m_uvScale;
            vertex->v = vertex->pos.z * m_uvScale;

            float islandDeltaX = vertex->pos.x - island->m_boundsA.x;
            float islandDeltaZ = vertex->pos.z - island->m_boundsA.z;
            float distanceSq = islandDeltaX * islandDeltaX + islandDeltaZ * islandDeltaZ;
            if (distanceSq >= islandRadiusSq)
            {
                float heightExpArg = (float)((distanceSq - islandRadiusSq) * -0.001f);
                vertex->pos.y = (float)(vertex->pos.y - (1.0 - exp(heightExpArg)) * 10.0);
            }

            float cameraDeltaX = vertex->pos.x - cameraPos.x;
            float cameraDeltaY = vertex->pos.y - cameraPos.y;
            float cameraDeltaZ = vertex->pos.z - cameraPos.z;
            float fogExponent = 0.0f;
            if (cameraDeltaY != 0.0f)
            {
                fogExponent =
                    (float)sqrt(cameraDeltaX * cameraDeltaX + cameraDeltaY * cameraDeltaY + cameraDeltaZ * cameraDeltaZ)
                    * vertex->pos.y * -0.8f / cameraDeltaY;
            }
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

            triangle->indices[0] = vertexIndex;
            triangle->indices[1 + diagonalFlip] = vertexStride + vertexIndex;
            triangle->indices[2 - diagonalFlip] = vertexStride + otherIndex + 1;
            triangle->texture = m_texture;
            triangle++;
            triangle->indices[0] = vertexStride + otherIndex + 1;
            triangle->indices[1 + diagonalFlip] = otherIndex + 1;
            triangle->indices[2 - diagonalFlip] = vertexIndex;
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
            triangle->indices[0] = prevSkirtIndex;
            triangle->indices[1] = skirtIndex;
            triangle->indices[2] = currSkirtIndex;
            triangle->texture = m_texture;
            triangle++;
            triangle->indices[0] = skirtIndex;
            triangle->indices[1] = prevSkirtIndex;
            triangle->indices[2] = skirtIndex - 1;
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
        int innerIndex = skirtBase - 2;
        int outerIndex = skirtBase + vertexStride;
        int trailingIndex = skirtBase - 1;
        for (int bottomStripIndex = 0; bottomStripIndex < m_gridCells; ++bottomStripIndex)
        {
            triangle->indices[0] = outerIndex;
            triangle->indices[1] = innerIndex;
            triangle->indices[2] = outerIndex + 1;
            triangle->texture = m_texture;
            triangle++;
            triangle->indices[0] = innerIndex;
            triangle->indices[1] = outerIndex;
            triangle->indices[2] = trailingIndex;
            triangle->texture = m_texture;
            triangle++;
            --trailingIndex;
            --innerIndex;
            ++outerIndex;
        }
    }

    srcVertexPtr = &m_mesh.vertices[vertexStride - 1];
    for (int rightEdgeIndex = 0; rightEdgeIndex < vertexStride; ++rightEdgeIndex)
    {
        MakeEdgeVertex(dstVertexPtr, srcVertexPtr, cameraPos, this);
        dstVertexPtr++;
        srcVertexPtr += vertexStride;
    }

    {
        int skirtVertex = skirtBase + 2 * vertexStride;
        int srcIndex = vertexStride - 1;
        int nextRowIndex = 2 * vertexStride - 1;
        for (int rightStripIndex = 0; rightStripIndex < m_gridCells; ++rightStripIndex)
        {
            triangle->indices[0] = skirtVertex;
            triangle->indices[1] = nextRowIndex;
            triangle->indices[2] = skirtVertex + 1;
            triangle->texture = m_texture;
            triangle++;
            triangle->indices[0] = nextRowIndex;
            triangle->indices[1] = skirtVertex;
            triangle->indices[2] = srcIndex;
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
        int skirtVertex = skirtBase + 3 * vertexStride;
        int srcIndex = vertexStride * (vertexStride - 1);
        for (int leftStripIndex = 0; leftStripIndex < m_gridCells; ++leftStripIndex)
        {
            triangle->indices[0] = skirtVertex;
            triangle->indices[1] = srcIndex - vertexStride;
            triangle->indices[2] = skirtVertex + 1;
            triangle->texture = m_texture;
            triangle++;
            triangle->indices[0] = srcIndex - vertexStride;
            triangle->indices[1] = skirtVertex;
            triangle->indices[2] = srcIndex;
            triangle->texture = m_texture;
            triangle++;
            skirtVertex++;
            srcIndex -= vertexStride;
        }
    }

    m_service->DrawMesh((dword)&m_mesh);
    return 1;
}

long SHELF::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD messageHead = ((MESSAGE_CURSOR *)pData)->head;
    if (messageHead.type == MSG_ENGINE_SET_PARAMETER)
    {
        SHELF_SET_PARAMETER_MESSAGE *payload =
            (SHELF_SET_PARAMETER_MESSAGE *)&((MESSAGE_CURSOR *)pData)->payload.word.firstWord;
        m_texture = m_service->LoadTextureResource((dword)payload->textureName);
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
