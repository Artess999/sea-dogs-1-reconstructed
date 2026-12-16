#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "AlphaBlender.h"

ALPHABLENDER_SERVICE *g_service = 0;

static __inline void CopyRecordVertex(ALPHABLENDER_RECORD_VERTEX *dst,
                                      const ALPHABLENDER_VERTEX_SOURCE *src)
{
    dst->unk_20 = src->unk_14;
    dst->unk_24 = src->unk_18;
    dst->u = src->u;
    dst->v = src->v;
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->nx = src->nx;
    dst->ny = src->ny;
    dst->nz = src->nz;
}

ALPHABLENDER_ITEM::ALPHABLENDER_ITEM(dword id)
{
    m_id = id;
    m_count = 0;
    m_records = 0;
    m_matrix = 0;
    m_handle = 0xFFFFFFFF;
}

int ALPHABLENDER_ITEM::AddFrom(ALPHABLENDER_RECORD_DATA *data, dword count,
                               dword id)
{
    m_records = (ALPHABLENDER_RECORD *)realloc(
        m_records, sizeof(ALPHABLENDER_RECORD) * (m_count + count));

    for (dword i = 0; i < count; ++i)
    {
        m_records[m_count + i].m_vertex[0] = data[i].m_vertex[0];
        m_records[m_count + i].m_vertex[1] = data[i].m_vertex[1];
        m_records[m_count + i].m_vertex[2] = data[i].m_vertex[2];

        memcpy(&m_records[m_count + i].m_origin[0],
               &m_records[m_count + i].m_vertex[0].x, 3 * sizeof(float));
        memcpy(&m_records[m_count + i].m_origin[3],
               &m_records[m_count + i].m_vertex[1].x, 3 * sizeof(float));
        memcpy(&m_records[m_count + i].m_origin[6],
               &m_records[m_count + i].m_vertex[2].x, 3 * sizeof(float));

        m_records[m_count + i].m_00 = id;
        m_records[m_count + i].m_matrixA = m_matrix;
        m_records[m_count + i].m_matrixB = 0;
    }

    int old = m_count;
    m_boundsValid = 0;
    m_count += count;
    return old;
}

int ALPHABLENDER_ITEM::Add(dword geoID, dword index)
{
    AddSegment(geoID, index, 0);
    return m_count;
}

void ALPHABLENDER_ITEM::AddSegment(dword geoID, dword index, char checkGeometry)
{
    void *vertices = 0;
    void *indices = 0;
    ALPHABLENDER_SEGMENT *seg =
        (ALPHABLENDER_SEGMENT *)g_service->s21(&vertices, &indices, geoID,
                                               index);

    if (checkGeometry)
    {
        ALPHABLENDER_MODEL *model =
            (ALPHABLENDER_MODEL *)g_service->s07(seg->m_04);
        if (!model || !model->m_geometry)
            return;

        ALPHABLENDER_QUERY query;
        memset(&query, 0, sizeof(query));
        query.m_size = 0x7C;
        model->m_geometry->m_vtable->m_58(model->m_geometry, &query);
        if (!query.m_result || query.m_result == 0x8000)
            return;

        seg->m_flags |= 2;
        if (seg->m_flags & 0x40)
            return;
    }

    m_records = (ALPHABLENDER_RECORD *)realloc(
        m_records, sizeof(ALPHABLENDER_RECORD) * (m_count + seg->m_0C));

    if (seg->m_0C > 0)
    {
        for (int i = 0; i < seg->m_0C; ++i)
        {
            CopyRecordVertex(
                &m_records[m_count + i].m_vertex[0],
                &((ALPHABLENDER_VERTEX_SOURCE *)vertices)
                     [((word *)indices)[3 * i + 0]]);
            CopyRecordVertex(
                &m_records[m_count + i].m_vertex[1],
                &((ALPHABLENDER_VERTEX_SOURCE *)vertices)
                     [((word *)indices)[3 * i + 1]]);
            CopyRecordVertex(
                &m_records[m_count + i].m_vertex[2],
                &((ALPHABLENDER_VERTEX_SOURCE *)vertices)
                     [((word *)indices)[3 * i + 2]]);

            memcpy(&m_records[m_count + i].m_origin[0],
                   &m_records[m_count + i].m_vertex[0].x,
                   3 * sizeof(float));
            memcpy(&m_records[m_count + i].m_origin[3],
                   &m_records[m_count + i].m_vertex[1].x,
                   3 * sizeof(float));
            memcpy(&m_records[m_count + i].m_origin[6],
                   &m_records[m_count + i].m_vertex[2].x,
                   3 * sizeof(float));

            m_records[m_count + i].m_00 = seg->m_04;
            m_records[m_count + i].m_matrixA = m_matrix;
            m_records[m_count + i].m_matrixB =
                (seg->m_00 > 0) ? &seg->m_matrix : 0;
        }
    }

    m_boundsValid = 0;
    m_count += seg->m_0C;
}

int ALPHABLENDER_ITEM::Load(dword geoID)
{
    int oldCount = m_count;

    g_service->s25(geoID, 0);
    int count = g_service->s20(geoID);
    for (int i = 0; i < count; ++i)
        AddSegment(geoID, (dword)i, 1);

    int levels = g_service->s25(geoID, -1);
    int level = 1;
    if (levels > 1)
    {
        do
        {
            g_service->s25(geoID, level);
            int levelCount = g_service->s20(geoID);
            for (int j = 0; j < levelCount; ++j)
            {
                void *vertices = 0;
                void *indices = 0;
                ALPHABLENDER_SEGMENT *seg =
                    (ALPHABLENDER_SEGMENT *)g_service->s21(
                        &vertices, &indices, geoID, (dword)j);
                ALPHABLENDER_MODEL *model =
                    (ALPHABLENDER_MODEL *)g_service->s07(seg->m_04);
                if (model)
                {
                    ALPHABLENDER_QUERY query;
                    memset(&query, 0, sizeof(query));
                    query.m_size = 0x7C;
                    ALPHABLENDER_GEOMETRY *geometry = model->m_geometry;
                    geometry->m_vtable->m_58(geometry, &query);
                    if (query.m_result && query.m_result != 0x8000)
                        seg->m_flags |= 2;
                }
            }
            level++;
        }
        while (level < levels);
    }
    g_service->s25(geoID, 0);
    m_handle = geoID;
    return oldCount;
}

void ALPHABLENDER_ITEM::Remove(dword index)
{
    dword n = m_count;
    memcpy(&m_records[index], &m_records[index + 1],
           sizeof(ALPHABLENDER_RECORD) * (n - index - 1));
    m_count = n - 1;
    m_records = (ALPHABLENDER_RECORD *)realloc(
        m_records, m_count * 3 * sizeof(ALPHABLENDER_RECORD));
}

void ALPHABLENDER_ITEM::Clear()
{
    if (m_records)
        operator delete(m_records);
    m_records = 0;
    m_count = 0;
    m_boundsValid = 0;
}

int ALPHABLENDER_ITEM::GetCount()
{
    return m_count;
}

void *ALPHABLENDER_ITEM::GetRecord(dword index)
{
    return &m_records[index].m_vertex[0];
}

void ALPHABLENDER_ITEM::SetMatrix(ALPHABLENDER_MATRIX *matrix)
{
    m_matrix = matrix;
    if (m_count > 0)
    {
        ALPHABLENDER_RECORD *rec = m_records;
        for (dword i = m_count; i > 0; --i)
        {
            rec->m_matrixA = matrix;
            rec++;
        }
    }
}

void ALPHABLENDER_ITEM::ComputeBounds()
{
    float minX = m_records[0].m_origin[0];
    float maxX = m_records[0].m_origin[0];
    float minY = m_records[0].m_origin[1];
    float maxY = m_records[0].m_origin[1];
    float minZ = m_records[0].m_origin[2];
    float maxZ = m_records[0].m_origin[2];

    for (dword i = 0; i < m_count; ++i)
    {
        if (minX > m_records[i].m_origin[0]) minX = m_records[i].m_origin[0];
        if (minX > m_records[i].m_origin[3]) minX = m_records[i].m_origin[3];
        if (minX > m_records[i].m_origin[6]) minX = m_records[i].m_origin[6];
        if (maxX < m_records[i].m_origin[0]) maxX = m_records[i].m_origin[0];
        if (maxX < m_records[i].m_origin[3]) maxX = m_records[i].m_origin[3];
        if (maxX < m_records[i].m_origin[6]) maxX = m_records[i].m_origin[6];

        if (minY > m_records[i].m_origin[1]) minY = m_records[i].m_origin[1];
        if (minY > m_records[i].m_origin[4]) minY = m_records[i].m_origin[4];
        if (minY > m_records[i].m_origin[7]) minY = m_records[i].m_origin[7];
        if (maxY < m_records[i].m_origin[1]) maxY = m_records[i].m_origin[1];
        if (maxY < m_records[i].m_origin[4]) maxY = m_records[i].m_origin[4];
        if (maxY < m_records[i].m_origin[7]) maxY = m_records[i].m_origin[7];

        if (minZ > m_records[i].m_origin[2]) minZ = m_records[i].m_origin[2];
        if (minZ > m_records[i].m_origin[5]) minZ = m_records[i].m_origin[5];
        if (minZ > m_records[i].m_origin[8]) minZ = m_records[i].m_origin[8];
        if (maxZ < m_records[i].m_origin[2]) maxZ = m_records[i].m_origin[2];
        if (maxZ < m_records[i].m_origin[5]) maxZ = m_records[i].m_origin[5];
        if (maxZ < m_records[i].m_origin[8]) maxZ = m_records[i].m_origin[8];
    }

    m_boundsValid = 1;
    m_centerX = (maxX + minX) * 0.5f;
    m_centerY = (maxY + minY) * 0.5f;
    m_centerZ = (maxZ + minZ) * 0.5f;
    m_radius = (float)sqrt((maxX - minX) * (maxX - minX) +
                           (maxY - minY) * (maxY - minY) +
                           (maxZ - minZ) * (maxZ - minZ)) * 0.5f;
}

void ALPHABLENDER_ITEM::Invalidate()
{
    m_boundsValid = 0;
}

dword ALPHABLENDER_ITEM::GetId()
{
    return m_id;
}
