#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "AlphaBlender.h"

enum
{
    ALPHABLENDER_DRAW_ITEM_CHUNK = 128
};

ALPHABLENDER_RENDER_MANAGER::ALPHABLENDER_RENDER_MANAGER()
{
    m_info.unk_14 = 0;
    m_info.m_flags = 0;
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

static __inline void TransformRecordVertex(ALPHABLENDER_RECORD_VERTEX *outVertex, const float *origin,
                                           const float *matrix)
{
    outVertex->x = origin[2] * matrix[8] + origin[1] * matrix[4] + origin[0] * matrix[0] + matrix[12];
    outVertex->y = origin[2] * matrix[9] + origin[1] * matrix[5] + origin[0] * matrix[1] + matrix[13];
    outVertex->z = origin[2] * matrix[10] + origin[1] * matrix[6] + origin[0] * matrix[2] + matrix[14];
}

static __inline void TransformRecordVertexCached(ALPHABLENDER_RECORD *record, int vertex, const float *matrix)
{
    ALPHABLENDER_RECORD_VERTEX *outVertex = &record->m_vertex[vertex];
    const float *origin = &record->m_origin[vertex].x;
    outVertex->x = origin[1] * matrix[4] + origin[2] * matrix[8] + origin[0] * matrix[0] + matrix[12];
    outVertex->y = origin[1] * matrix[5] + origin[0] * matrix[1] + origin[2] * matrix[9] + matrix[13];
    outVertex->z = origin[1] * matrix[6] + origin[0] * matrix[2] + origin[2] * matrix[10] + matrix[14];
}

void ALPHABLENDER_RENDER_MANAGER::AddRecord(ALPHABLENDER_RECORD *record)
{
    if (m_count == m_capacity)
    {
        dword newCapacity = m_capacity + ALPHABLENDER_DRAW_ITEM_CHUNK;
        ALPHABLENDER_DRAW_ITEM *newEntries =
            (ALPHABLENDER_DRAW_ITEM *)realloc(m_entries, sizeof(*newEntries) * newCapacity);
        if (!newEntries)
        {
            return;
        }
        m_entries = newEntries;
        m_capacity = newCapacity;
        memset(&m_entries[m_count], 0, sizeof(*m_entries) * ALPHABLENDER_DRAW_ITEM_CHUNK);
    }

    GAME_MATRIX *matrixA = record->m_matrixA;
    if (matrixA)
    {
        GAME_MATRIX *matrixB = record->m_matrixB;
        if (!matrixB)
        {
            TransformRecordVertex(&record->m_vertex[0], record->m_origin[0].v, record->m_matrixA->m);
            TransformRecordVertex(&record->m_vertex[1], record->m_origin[1].v, record->m_matrixA->m);
            TransformRecordVertex(&record->m_vertex[2], record->m_origin[2].v, record->m_matrixA->m);
        }
        else
        {
            if (m_cachedA != matrixA || m_cachedB != matrixB)
            {
                const float *matrixBData = matrixB->m;
                const float *matrixAData = matrixA->m;
                float *out = m_cached.m;
                m_cachedA = matrixA;
                m_cachedB = matrixB;
                out[0] =
                    matrixAData[2] * matrixBData[8] + matrixAData[1] * matrixBData[4] + matrixAData[0] * matrixBData[0];
                out[1] =
                    matrixBData[5] * matrixAData[1] + matrixBData[1] * matrixAData[0] + matrixBData[9] * matrixAData[2];
                out[2] = matrixAData[2] * matrixBData[10] + matrixAData[1] * matrixBData[6]
                         + matrixAData[0] * matrixBData[2];

                out[4] =
                    matrixAData[6] * matrixBData[8] + matrixAData[4] * matrixBData[0] + matrixBData[4] * matrixAData[5];
                out[5] =
                    matrixAData[6] * matrixBData[9] + matrixBData[1] * matrixAData[4] + matrixAData[5] * matrixBData[5];
                out[6] = matrixAData[5] * matrixBData[6] + matrixAData[6] * matrixBData[10]
                         + matrixAData[4] * matrixBData[2];

                out[8] = matrixAData[10] * matrixBData[8] + matrixAData[8] * matrixBData[0]
                         + matrixBData[4] * matrixAData[9];
                out[9] = matrixBData[9] * matrixAData[10] + matrixBData[1] * matrixAData[8]
                         + matrixBData[5] * matrixAData[9];
                out[10] = matrixAData[9] * matrixBData[6] + matrixAData[10] * matrixBData[10]
                          + matrixAData[8] * matrixBData[2];

                out[12] = matrixAData[14] * matrixBData[8] + matrixAData[12] * matrixBData[0]
                          + matrixBData[4] * matrixAData[13] + matrixBData[12];
                out[13] = matrixBData[9] * matrixAData[14] + matrixBData[1] * matrixAData[12]
                          + matrixBData[5] * matrixAData[13] + matrixBData[13];
                out[14] = matrixAData[13] * matrixBData[6] + matrixAData[14] * matrixBData[10]
                          + matrixAData[12] * matrixBData[2] + matrixBData[14];
            }

            TransformRecordVertexCached(record, 0, m_cached.m);
            TransformRecordVertexCached(record, 1, m_cached.m);
            TransformRecordVertexCached(record, 2, m_cached.m);
        }
    }

    float centroid[3];
    memcpy(centroid, &record->m_vertex[0], sizeof(centroid));
    centroid[0] += record->m_vertex[1].x;
    centroid[1] += record->m_vertex[1].y;
    centroid[0] += record->m_vertex[2].x;
    centroid[1] += record->m_vertex[2].y;
    centroid[0] *= (1.0f / 3.0f);
    centroid[1] *= (1.0f / 3.0f);
    m_entries[m_count].m_key =
        (m_transform[2] + m_transform[1]) * centroid[1] + centroid[0] * m_transform[0] + m_transform[3];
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
    int rightPos = start + (int)left;
    unsigned int outCount = 0;
    ALPHABLENDER_DRAW_ITEM *pRight = &manager->m_entries[rightPos];
    ALPHABLENDER_DRAW_ITEM *pLeft = &manager->m_entries[leftPos];
    ALPHABLENDER_DRAW_ITEM *pStart = &manager->m_entries[leftPos];

    for (;;)
    {
        if (!left)
        {
            if (right)
            {
                ALPHABLENDER_DRAW_ITEM *dst = &manager->m_temp[outCount];
                ALPHABLENDER_DRAW_ITEM *src = &manager->m_entries[rightPos];
                outCount += (int)right;
                do
                {
                    *dst++ = *src++;
                } while (--right);
            }
            break;
        }
        if (!right)
        {
            ALPHABLENDER_DRAW_ITEM *dst = &manager->m_temp[outCount];
            ALPHABLENDER_DRAW_ITEM *src = &manager->m_entries[leftPos];
            outCount += (int)left;
            do
            {
                *dst++ = *src++;
            } while (--left);
            break;
        }
        if (pLeft->m_key > pRight->m_key)
        {
            manager->m_temp[outCount] = *pLeft;
            outCount++;
            leftPos++;
            pLeft++;
            left--;
        }
        else
        {
            manager->m_temp[outCount] = *pRight;
            outCount++;
            rightPos++;
            pRight++;
            right--;
        }
    }

    if (outCount > 0)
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
        ALPHABLENDER_DRAW_ITEM *newTemp = (ALPHABLENDER_DRAW_ITEM *)realloc(m_temp, sizeof(*newTemp) * m_count);
        if (!newTemp)
        {
            m_info.m_primitiveCount = 0;
            m_info.m_vertexCount = 0;
            m_info.m_indices = m_indices;
            m_info.m_vertices = m_vertices;
            return &m_info;
        }
        m_temp = newTemp;
        m_tempCapacity = m_count;
    }

    if (m_count)
        SortEntries(this, 0, m_count, 0);

    if (m_indexCapacity < m_count)
    {
        ALPHABLENDER_INDEX_ENTRY *newIndices =
            (ALPHABLENDER_INDEX_ENTRY *)realloc(m_indices, sizeof(*newIndices) * m_count);
        if (!newIndices)
        {
            m_info.m_primitiveCount = 0;
            m_info.m_vertexCount = 0;
            m_info.m_indices = m_indices;
            m_info.m_vertices = m_vertices;
            return &m_info;
        }
        m_indices = newIndices;
        ALPHABLENDER_RECORD_VERTEX *newVertices =
            (ALPHABLENDER_RECORD_VERTEX *)realloc(m_vertices, sizeof(*newVertices) * 3 * m_count);
        if (!newVertices)
        {
            m_info.m_primitiveCount = 0;
            m_info.m_vertexCount = 0;
            m_info.m_indices = m_indices;
            m_info.m_vertices = m_vertices;
            return &m_info;
        }
        m_vertices = newVertices;
        while (m_indexCapacity < m_count)
        {
            m_indices[m_indexCapacity].m_recordId = -1;
            m_indices[m_indexCapacity].m_vertex0 = 3 * m_indexCapacity;
            m_indices[m_indexCapacity].m_vertex1 = 3 * m_indexCapacity + 1;
            m_indices[m_indexCapacity].m_vertex2 = 3 * m_indexCapacity + 2;
            m_indexCapacity++;
        }
    }

    if (m_count > 0)
    {
        for (dword i = 0; i < m_count; ++i)
        {
            m_vertices[3 * i] = m_entries[i].m_record->m_vertex[0];
            m_vertices[3 * i + 1] = m_entries[i].m_record->m_vertex[1];
            m_vertices[3 * i + 2] = m_entries[i].m_record->m_vertex[2];
            m_indices[i].m_recordId = m_entries[i].m_record->m_id;
        }
    }

    m_info.m_primitiveCount = m_count;
    m_info.m_vertexCount = 3 * m_count;
    m_info.m_indices = m_indices;
    m_info.m_vertices = m_vertices;
    return &m_info;
}
