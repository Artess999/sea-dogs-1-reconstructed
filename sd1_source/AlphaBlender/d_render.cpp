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
        m_capacity += ALPHABLENDER_DRAW_ITEM_CHUNK;
        m_entries = (ALPHABLENDER_DRAW_ITEM *)realloc(m_entries, sizeof(*m_entries) * m_capacity);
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
                const float *b = matrixB->m;
                const float *a = matrixA->m;
                float *out = m_cached.m;
                m_cachedA = matrixA;
                m_cachedB = matrixB;
                out[0] = a[2] * b[8] + a[1] * b[4] + a[0] * b[0];
                out[1] = b[5] * a[1] + b[1] * a[0] + b[9] * a[2];
                out[2] = a[2] * b[10] + a[1] * b[6] + a[0] * b[2];

                out[4] = a[6] * b[8] + a[4] * b[0] + b[4] * a[5];
                out[5] = a[6] * b[9] + b[1] * a[4] + a[5] * b[5];
                out[6] = a[5] * b[6] + a[6] * b[10] + a[4] * b[2];

                out[8] = a[10] * b[8] + a[8] * b[0] + b[4] * a[9];
                out[9] = b[9] * a[10] + b[1] * a[8] + b[5] * a[9];
                out[10] = a[9] * b[6] + a[10] * b[10] + a[8] * b[2];

                out[12] = a[14] * b[8] + a[12] * b[0] + b[4] * a[13] + b[12];
                out[13] = b[9] * a[14] + b[1] * a[12] + b[5] * a[13] + b[13];
                out[14] = a[13] * b[6] + a[14] * b[10] + a[12] * b[2] + b[14];
            }

            TransformRecordVertexCached(record, 0, m_cached.m);
            TransformRecordVertexCached(record, 1, m_cached.m);
            TransformRecordVertexCached(record, 2, m_cached.m);
        }
    }

    float v0[3];
    memcpy(v0, &record->m_vertex[0], sizeof(v0));
    v0[0] += record->m_vertex[1].x;
    v0[1] += record->m_vertex[1].y;
    v0[0] += record->m_vertex[2].x;
    v0[1] += record->m_vertex[2].y;
    v0[0] *= (1.0f / 3.0f);
    v0[1] *= (1.0f / 3.0f);
    m_entries[m_count].m_key = (m_transform[2] + m_transform[1]) * v0[1] + v0[0] * m_transform[0] + m_transform[3];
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
        if (pLeft->m_key > pRight->m_key)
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
            manager->m_temp[outCount] = *pLeft;
            outCount++;
            leftPos++;
            pLeft++;
            left--;
        }
        else
        {
            if (!right)
            {
                if (left)
                {
                    ALPHABLENDER_DRAW_ITEM *dst = &manager->m_temp[outCount];
                    ALPHABLENDER_DRAW_ITEM *src = &manager->m_entries[leftPos];
                    outCount += (int)left;
                    do
                    {
                        *dst++ = *src++;
                    } while (--left);
                }
                break;
            }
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
        m_tempCapacity = m_count;
        m_temp = (ALPHABLENDER_DRAW_ITEM *)realloc(m_temp, sizeof(*m_temp) * m_count);
    }

    if (m_count)
        SortEntries(this, 0, m_count, 0);

    if (m_indexCapacity < m_count)
    {
        m_indices = (ALPHABLENDER_INDEX_ENTRY *)realloc(m_indices, sizeof(*m_indices) * m_count);
        while (m_indexCapacity < m_count)
        {
            m_indices[m_indexCapacity].m_recordId = -1;
            m_indices[m_indexCapacity].m_vertex0 = 3 * m_indexCapacity;
            m_indices[m_indexCapacity].m_vertex1 = 3 * m_indexCapacity + 1;
            m_indices[m_indexCapacity].m_vertex2 = 3 * m_indexCapacity + 2;
            m_indexCapacity++;
        }
        m_vertices = (ALPHABLENDER_RECORD_VERTEX *)realloc(m_vertices, sizeof(*m_vertices) * 3 * m_indexCapacity);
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
