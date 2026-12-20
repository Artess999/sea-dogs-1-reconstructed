#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "AlphaBlender.h"

ALPHABLENDER_RENDER_MANAGER::ALPHABLENDER_RENDER_MANAGER()
{
    m_info.unk_14 = 0;
    m_info.unk_00 = 0;
    m_info.unk_18 = 0;
    m_entries = 0;
    m_count = 0;
    m_capacity = 0;
    m_temp = 0;
    m_tempCapacity = 0;
    m_transform = 0;
    m_indices = 0;
    m_vertices = 0;
    m_indexCapacity = 0;
    m_cachedA = 0;
    m_cachedB = 0;
}

ALPHABLENDER_RENDER_MANAGER::~ALPHABLENDER_RENDER_MANAGER()
{
    if (m_indices)
        free(m_indices);
    if (m_vertices)
        free(m_vertices);
    if (m_entries)
        free(m_entries);
    if (m_temp)
        free(m_temp);
}

void ALPHABLENDER_RENDER_MANAGER::SetTransform(float *plane)
{
    m_transform = plane;
    m_count = 0;
    m_cachedA = 0;
    m_cachedB = 0;
}

static __inline void TransformRecordVertex(ALPHABLENDER_RECORD *record, int vertex, const float *matrix)
{
    ALPHABLENDER_RECORD_VERTEX *outVertex = &record->m_vertex[vertex];
    const float *origin = &record->m_origin[3 * vertex];
    outVertex->x = origin[2] * matrix[8] + origin[1] * matrix[4] + origin[0] * matrix[0] + matrix[12];
    outVertex->y = origin[2] * matrix[9] + origin[1] * matrix[5] + origin[0] * matrix[1] + matrix[13];
    outVertex->z = origin[2] * matrix[10] + origin[1] * matrix[6] + origin[0] * matrix[2] + matrix[14];
}

static __inline void TransformRecordVertexCached(ALPHABLENDER_RECORD *record, int vertex, const float *matrix)
{
    ALPHABLENDER_RECORD_VERTEX *outVertex = &record->m_vertex[vertex];
    const float *origin = &record->m_origin[3 * vertex];
    outVertex->x = origin[1] * matrix[4] + origin[2] * matrix[8] + origin[0] * matrix[0] + matrix[12];
    outVertex->y = origin[1] * matrix[5] + origin[0] * matrix[1] + origin[2] * matrix[9] + matrix[13];
    outVertex->z = origin[1] * matrix[6] + origin[0] * matrix[2] + origin[2] * matrix[10] + matrix[14];
}

void ALPHABLENDER_RENDER_MANAGER::AddRecord(ALPHABLENDER_RECORD *record)
{
    if (m_count == m_capacity)
    {
        m_capacity += 128;
        m_entries = (ALPHABLENDER_DRAW_ITEM *)realloc(m_entries, 8 * m_capacity);
        memset(&m_entries[m_count], 0, 0x400);
    }

    ALPHABLENDER_MATRIX *matrixA = record->m_matrixA;
    if (matrixA)
    {
        ALPHABLENDER_MATRIX *matrixB = record->m_matrixB;
        if (!matrixB)
        {
            TransformRecordVertex(record, 0, record->m_matrixA->m);
            TransformRecordVertex(record, 1, record->m_matrixA->m);
            TransformRecordVertex(record, 2, record->m_matrixA->m);
        }
        else
        {
            if (m_cachedA != matrixA || m_cachedB != matrixB)
            {
                float *cachedMatrix = m_cached.m;
                float productA = matrixA->m[2] * matrixB->m[8];
                float productB = matrixB->m[4] * matrixA->m[1];

                m_cachedA = matrixA;
                m_cachedB = matrixB;

                cachedMatrix[0] = productA + productB + matrixA->m[0] * matrixB->m[0];
                cachedMatrix[1] =
                    matrixB->m[5] * matrixA->m[1] + matrixB->m[1] * matrixA->m[0] + matrixB->m[9] * matrixA->m[2];
                cachedMatrix[2] =
                    matrixA->m[2] * matrixB->m[10] + matrixA->m[1] * matrixB->m[6] + matrixA->m[0] * matrixB->m[2];

                cachedMatrix[4] =
                    matrixA->m[6] * matrixB->m[8] + matrixA->m[4] * matrixB->m[0] + matrixB->m[4] * matrixA->m[5];
                cachedMatrix[5] =
                    matrixA->m[6] * matrixB->m[9] + matrixB->m[1] * matrixA->m[4] + matrixA->m[5] * matrixB->m[5];
                cachedMatrix[6] =
                    matrixA->m[5] * matrixB->m[6] + matrixA->m[6] * matrixB->m[10] + matrixA->m[4] * matrixB->m[2];

                cachedMatrix[8] =
                    matrixA->m[10] * matrixB->m[8] + matrixA->m[8] * matrixB->m[0] + matrixB->m[4] * matrixA->m[9];
                cachedMatrix[9] =
                    matrixB->m[9] * matrixA->m[10] + matrixB->m[1] * matrixA->m[8] + matrixB->m[5] * matrixA->m[9];
                cachedMatrix[10] =
                    matrixA->m[9] * matrixB->m[6] + matrixA->m[10] * matrixB->m[10] + matrixA->m[8] * matrixB->m[2];

                cachedMatrix[12] = matrixA->m[14] * matrixB->m[8] + matrixA->m[12] * matrixB->m[0]
                                   + matrixB->m[4] * matrixA->m[13] + matrixB->m[12];
                cachedMatrix[13] = matrixB->m[9] * matrixA->m[14] + matrixB->m[1] * matrixA->m[12]
                                   + matrixB->m[5] * matrixA->m[13] + matrixB->m[13];
                cachedMatrix[14] = matrixA->m[13] * matrixB->m[6] + matrixA->m[14] * matrixB->m[10]
                                   + matrixA->m[12] * matrixB->m[2] + matrixB->m[14];
            }

            TransformRecordVertexCached(record, 0, m_cached.m);
            TransformRecordVertexCached(record, 1, m_cached.m);
            TransformRecordVertexCached(record, 2, m_cached.m);
        }
    }

    float *transform = m_transform;
    float sumVertexY = record->m_vertex[0].y + record->m_vertex[1].y;
    float totalVertexY = sumVertexY + record->m_vertex[2].y;
    m_entries[m_count].m_key =
        (transform[2] + transform[1]) * (totalVertexY * (1.0f / 3.0f))
        + (record->m_vertex[0].x + record->m_vertex[1].x + record->m_vertex[2].x) * (1.0f / 3.0f) * transform[0]
        + transform[3];
    m_entries[m_count].m_record = record;
    m_count++;
}

static void SortEntries(ALPHABLENDER_RENDER_MANAGER *manager, int start, unsigned int left, unsigned int right)
{
    if (left > 1)
        SortEntries(manager, start, (left + 1) >> 1, left >> 1);
    if (right > 1)
        SortEntries(manager, start + left, (right + 1) >> 1, right >> 1);

    int leftPos = start;
    int outCount = 0;
    ALPHABLENDER_DRAW_ITEM *pLeft = &manager->m_entries[leftPos];
    int rightPos = start + (int)left;
    ALPHABLENDER_DRAW_ITEM *pRight = &manager->m_entries[rightPos];
    ALPHABLENDER_DRAW_ITEM *pStart = pLeft;
    unsigned int leftRemain = left;
    unsigned int rightRemain = right;

    for (;;)
    {
        while (pLeft->m_key > pRight->m_key)
        {
            if (!leftRemain)
            {
                if (rightRemain)
                {
                    ALPHABLENDER_DRAW_ITEM *dst = &manager->m_temp[outCount];
                    ALPHABLENDER_DRAW_ITEM *src = &manager->m_entries[rightPos];
                    outCount += (int)rightRemain;
                    do
                    {
                        *dst++ = *src++;
                    } while (--rightRemain);
                }
                break;
            }
            manager->m_temp[outCount] = *pLeft;
            pLeft++;
            outCount++;
            leftRemain--;
            leftPos++;
        }
        if (!rightRemain)
            break;
        manager->m_temp[outCount] = *pRight;
        pRight++;
        outCount++;
        rightPos++;
        rightRemain--;
    }

    if (leftRemain)
    {
        ALPHABLENDER_DRAW_ITEM *dst = &manager->m_temp[outCount];
        ALPHABLENDER_DRAW_ITEM *src = &manager->m_entries[leftPos];
        outCount += (int)leftRemain;
        do
        {
            *dst++ = *src++;
        } while (--leftRemain);
    }

    if (outCount)
    {
        ALPHABLENDER_DRAW_ITEM *dst = pStart;
        ALPHABLENDER_DRAW_ITEM *src = manager->m_temp;
        int entryCount = outCount;
        do
        {
            *dst++ = *src++;
        } while (--entryCount);
    }
}

ALPHABLENDER_RENDER_INFO *ALPHABLENDER_RENDER_MANAGER::BuildRenderList()
{
    if (m_tempCapacity < m_count)
    {
        m_tempCapacity = m_count;
        m_temp = (ALPHABLENDER_DRAW_ITEM *)realloc(m_temp, 8 * m_count);
    }

    if (m_count)
        SortEntries(this, 0, m_count, 0);

    if (m_indexCapacity < m_count)
    {
        m_indices = (ALPHABLENDER_INDEX_ENTRY *)realloc(m_indices, 16 * m_count);
        while (m_indexCapacity < m_count)
        {
            m_indices[m_indexCapacity].m_recordId = 0xFFFFFFFF;
            m_indices[m_indexCapacity].m_vertex0 = 3 * m_indexCapacity;
            m_indices[m_indexCapacity].m_vertex1 = 3 * m_indexCapacity + 1;
            m_indices[m_indexCapacity].m_vertex2 = 3 * m_indexCapacity + 2;
            m_indexCapacity++;
        }
        m_vertices = (ALPHABLENDER_RECORD_VERTEX *)realloc(m_vertices, 120 * m_indexCapacity);
    }

    if (m_count > 0)
    {
        ALPHABLENDER_DRAW_ITEM *drawEntry = m_entries;
        ALPHABLENDER_INDEX_ENTRY *indexEntry = m_indices;
        ALPHABLENDER_RECORD_VERTEX *outVertices = m_vertices;
        dword remaining = m_count;
        do
        {
            ALPHABLENDER_RECORD *record = drawEntry->m_record;
            outVertices[0] = record->m_vertex[0];
            outVertices[1] = record->m_vertex[1];
            outVertices[2] = record->m_vertex[2];
            indexEntry->m_recordId = record->m_id;
            drawEntry++;
            indexEntry++;
            outVertices += 3;
        } while (--remaining);
    }

    m_info.m_primitiveCount = m_count;
    m_info.m_vertices = m_vertices;
    m_info.m_indices = m_indices;
    m_info.m_vertexCount = 3 * m_count;
    return &m_info;
}
