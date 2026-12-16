#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "AlphaBlender.h"

ALPHABLENDER_RENDER_MANAGER::ALPHABLENDER_RENDER_MANAGER()
{
    m_info.m_14 = 0;
    m_info.m_00 = 0;
    m_info.m_18 = 0;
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

static __inline void TransformRecordVertex(ALPHABLENDER_RECORD *record,
                                           int vertex, const float *m)
{
    ALPHABLENDER_RECORD_VERTEX *v = &record->m_vertex[vertex];
    const float *o = &record->m_origin[3 * vertex];
    v->x = o[2] * m[8] + o[1] * m[4] + o[0] * m[0] + m[12];
    v->y = o[2] * m[9] + o[1] * m[5] + o[0] * m[1] + m[13];
    v->z = o[2] * m[10] + o[1] * m[6] + o[0] * m[2] + m[14];
}

static __inline void TransformRecordVertexCached(ALPHABLENDER_RECORD *record,
                                                 int vertex, const float *m)
{
    ALPHABLENDER_RECORD_VERTEX *v = &record->m_vertex[vertex];
    const float *o = &record->m_origin[3 * vertex];
    v->x = o[1] * m[4] + o[2] * m[8] + o[0] * m[0] + m[12];
    v->y = o[1] * m[5] + o[0] * m[1] + o[2] * m[9] + m[13];
    v->z = o[1] * m[6] + o[0] * m[2] + o[2] * m[10] + m[14];
}

void ALPHABLENDER_RENDER_MANAGER::AddRecord(ALPHABLENDER_RECORD *record)
{
    if (m_count == m_capacity)
    {
        m_capacity += 128;
        m_entries = (ALPHABLENDER_DRAW_ITEM *)realloc(
            m_entries, 8 * m_capacity);
        memset(&m_entries[m_count], 0, 0x400);
    }

    ALPHABLENDER_MATRIX *a = record->m_matrixA;
    if (a)
    {
        ALPHABLENDER_MATRIX *b = record->m_matrixB;
        if (!b)
        {
            TransformRecordVertex(record, 0, record->m_matrixA->m);
            TransformRecordVertex(record, 1, record->m_matrixA->m);
            TransformRecordVertex(record, 2, record->m_matrixA->m);
        }
        else
        {
            if (m_cachedA != a || m_cachedB != b)
            {
                float *c = m_cached.m;
                float v15 = a->m[2] * b->m[8];
                float v16 = b->m[4] * a->m[1];

                m_cachedA = a;
                m_cachedB = b;

                c[0] = v15 + v16 + a->m[0] * b->m[0];
                c[1] = b->m[5] * a->m[1] + b->m[1] * a->m[0] +
                       b->m[9] * a->m[2];
                c[2] = a->m[2] * b->m[10] + a->m[1] * b->m[6] +
                       a->m[0] * b->m[2];

                c[4] = a->m[6] * b->m[8] + a->m[4] * b->m[0] +
                       b->m[4] * a->m[5];
                c[5] = a->m[6] * b->m[9] + b->m[1] * a->m[4] +
                       a->m[5] * b->m[5];
                c[6] = a->m[5] * b->m[6] + a->m[6] * b->m[10] +
                       a->m[4] * b->m[2];

                c[8] = a->m[10] * b->m[8] + a->m[8] * b->m[0] +
                       b->m[4] * a->m[9];
                c[9] = b->m[9] * a->m[10] + b->m[1] * a->m[8] +
                       b->m[5] * a->m[9];
                c[10] = a->m[9] * b->m[6] + a->m[10] * b->m[10] +
                        a->m[8] * b->m[2];

                c[12] = a->m[14] * b->m[8] + a->m[12] * b->m[0] +
                        b->m[4] * a->m[13] + b->m[12];
                c[13] = b->m[9] * a->m[14] + b->m[1] * a->m[12] +
                        b->m[5] * a->m[13] + b->m[13];
                c[14] = a->m[13] * b->m[6] + a->m[14] * b->m[10] +
                        a->m[12] * b->m[2] + b->m[14];
            }

            TransformRecordVertexCached(record, 0, m_cached.m);
            TransformRecordVertexCached(record, 1, m_cached.m);
            TransformRecordVertexCached(record, 2, m_cached.m);
        }
    }

    float *v17 = m_transform;
    float v19 = record->m_vertex[0].y + record->m_vertex[1].y;
    float v20 = v19 + record->m_vertex[2].y;
    m_entries[m_count].m_key =
        (v17[2] + v17[1]) * (v20 * (1.0f / 3.0f)) +
        (record->m_vertex[0].x + record->m_vertex[1].x +
         record->m_vertex[2].x) * (1.0f / 3.0f) * v17[0] + v17[3];
    m_entries[m_count].m_record = record;
    m_count++;
}

static void SortEntries(ALPHABLENDER_RENDER_MANAGER *mgr, int start,
                        unsigned int left, unsigned int right)
{
    if (left > 1)
        SortEntries(mgr, start, (left + 1) >> 1, left >> 1);
    if (right > 1)
        SortEntries(mgr, start + left, (right + 1) >> 1, right >> 1);

    int leftPos = start;
    int outCount = 0;
    ALPHABLENDER_DRAW_ITEM *pLeft = &mgr->m_entries[leftPos];
    int rightPos = start + (int)left;
    ALPHABLENDER_DRAW_ITEM *pRight = &mgr->m_entries[rightPos];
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
                    ALPHABLENDER_DRAW_ITEM *dst = &mgr->m_temp[outCount];
                    ALPHABLENDER_DRAW_ITEM *src = &mgr->m_entries[rightPos];
                    outCount += (int)rightRemain;
                    do
                    {
                        *dst++ = *src++;
                    }
                    while (--rightRemain);
                }
                break;
            }
            mgr->m_temp[outCount] = *pLeft;
            pLeft++;
            outCount++;
            leftRemain--;
            leftPos++;
        }
        if (!rightRemain)
            break;
        mgr->m_temp[outCount] = *pRight;
        pRight++;
        outCount++;
        rightPos++;
        rightRemain--;
    }

    if (leftRemain)
    {
        ALPHABLENDER_DRAW_ITEM *dst = &mgr->m_temp[outCount];
        ALPHABLENDER_DRAW_ITEM *src = &mgr->m_entries[leftPos];
        outCount += (int)leftRemain;
        do
        {
            *dst++ = *src++;
        }
        while (--leftRemain);
    }

    if (outCount)
    {
        ALPHABLENDER_DRAW_ITEM *dst = pStart;
        ALPHABLENDER_DRAW_ITEM *src = mgr->m_temp;
        int count = outCount;
        do
        {
            *dst++ = *src++;
        }
        while (--count);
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
        m_indices = (ALPHABLENDER_INDEX_ENTRY *)realloc(
            m_indices, 16 * m_count);
        while (m_indexCapacity < m_count)
        {
            m_indices[m_indexCapacity].m_0C = 0xFFFFFFFF;
            m_indices[m_indexCapacity].m_v0 = 3 * m_indexCapacity;
            m_indices[m_indexCapacity].m_v1 = 3 * m_indexCapacity + 1;
            m_indices[m_indexCapacity].m_v2 = 3 * m_indexCapacity + 2;
            m_indexCapacity++;
        }
        m_vertices = (ALPHABLENDER_RECORD_VERTEX *)realloc(
            m_vertices, 120 * m_indexCapacity);
    }

    if (m_count > 0)
    {
        ALPHABLENDER_DRAW_ITEM *entry = m_entries;
        ALPHABLENDER_INDEX_ENTRY *index = m_indices;
        ALPHABLENDER_RECORD_VERTEX *out = m_vertices;
        dword count = m_count;
        do
        {
            ALPHABLENDER_RECORD *rec = entry->m_record;
            out[0] = rec->m_vertex[0];
            out[1] = rec->m_vertex[1];
            out[2] = rec->m_vertex[2];
            index->m_0C = rec->m_00;
            entry++;
            index++;
            out += 3;
        }
        while (--count);
    }

    m_info.m_primitiveCount = m_count;
    m_info.m_vertices = m_vertices;
    m_info.m_indices = m_indices;
    m_info.m_vertexCount = 3 * m_count;
    return &m_info;
}
