#include <windows.h>
#include "face.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "AlphaBlender.h"

SERVICE *g_service = 0;

static __inline void CopyRecordVertex(const Vertex3DF *src, ALPHABLENDER_RECORD_VERTEX *dst)
{
    dst->diffuse = src->diffuse;
    dst->specular = src->specular;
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
    m_geoId = -1;
    m_boundsValid = 0;
    m_centerX = 0.0f;
    m_centerY = 0.0f;
    m_centerZ = 0.0f;
    m_radius = 0.0f;
}

int ALPHABLENDER_ITEM::AddFrom(ALPHABLENDER_RECORD_DATA *sourceRecords, dword recordCount, dword id)
{
    int oldCount = m_count;
    if (!recordCount)
    {
        return oldCount;
    }

    ALPHABLENDER_RECORD *records =
        (ALPHABLENDER_RECORD *)realloc(m_records, sizeof(ALPHABLENDER_RECORD) * (m_count + recordCount));
    if (!records)
    {
        return -1;
    }
    m_records = records;

    for (dword i = 0; i < recordCount; ++i)
    {
        m_records[m_count + i].m_vertex[0] = sourceRecords[i].m_vertex[0];
        m_records[m_count + i].m_vertex[1] = sourceRecords[i].m_vertex[1];
        m_records[m_count + i].m_vertex[2] = sourceRecords[i].m_vertex[2];

        memcpy(&m_records[m_count + i].m_origin[0].x, &m_records[m_count + i].m_vertex[0].x,
               sizeof(m_records[0].m_origin[0]));
        memcpy(&m_records[m_count + i].m_origin[1].x, &m_records[m_count + i].m_vertex[1].x,
               sizeof(m_records[0].m_origin[1]));
        memcpy(&m_records[m_count + i].m_origin[2].x, &m_records[m_count + i].m_vertex[2].x,
               sizeof(m_records[0].m_origin[2]));

        m_records[m_count + i].m_id = id;
        m_records[m_count + i].m_matrixA = m_matrix;
        m_records[m_count + i].m_matrixB = 0;
    }

    m_boundsValid = 0;
    m_count += recordCount;
    return oldCount;
}

int ALPHABLENDER_ITEM::Add(dword geoID, dword index)
{
    AddSegment(geoID, index, 0);
    return m_count;
}

void ALPHABLENDER_ITEM::AddSegment(dword geoID, dword index, char checkGeometry)
{
    if (!g_service)
    {
        return;
    }

    void *vertices = 0;
    void *indices = 0;
    GeometryGroup *segment = (GeometryGroup *)g_service->GetTrack((dword)&vertices, (dword)&indices, geoID, index);
    if (!segment)
    {
        return;
    }

    if (checkGeometry)
    {
        ALPHABLENDER_MODEL *model = (ALPHABLENDER_MODEL *)g_service->GetContextSlot(segment->m_unk_04);
        if (!model || !model->m_geometry || !model->m_geometry->m_vtable)
        {
            return;
        }

        ALPHABLENDER_QUERY query;
        memset(&query, 0, sizeof(query));
        query.m_size = 0x7C;
        model->m_geometry->m_vtable->QueryGeometry(model->m_geometry, &query);
        if (!query.m_result || query.m_result == 0x8000)
            return;

        segment->m_flags |= 2;
        if (segment->m_flags & 0x40)
            return;
    }

    dword addedCount = segment->m_triangleCount;
    ALPHABLENDER_RECORD *records =
        (ALPHABLENDER_RECORD *)realloc(m_records, sizeof(ALPHABLENDER_RECORD) * (m_count + addedCount));
    if (!records)
    {
        return;
    }
    m_records = records;

    for (int i = 0; i < segment->m_triangleCount; ++i)
    {
        CopyRecordVertex(&((Vertex3DF *)vertices)[((word *)indices)[3 * i + 0]], &m_records[m_count + i].m_vertex[0]);
        CopyRecordVertex(&((Vertex3DF *)vertices)[((word *)indices)[3 * i + 1]], &m_records[m_count + i].m_vertex[1]);
        CopyRecordVertex(&((Vertex3DF *)vertices)[((word *)indices)[3 * i + 2]], &m_records[m_count + i].m_vertex[2]);

        memcpy(&m_records[m_count + i].m_origin[0].x, &m_records[m_count + i].m_vertex[0].x,
               sizeof(m_records[0].m_origin[0]));
        memcpy(&m_records[m_count + i].m_origin[1].x, &m_records[m_count + i].m_vertex[1].x,
               sizeof(m_records[0].m_origin[1]));
        memcpy(&m_records[m_count + i].m_origin[2].x, &m_records[m_count + i].m_vertex[2].x,
               sizeof(m_records[0].m_origin[2]));

        m_records[m_count + i].m_id = segment->m_unk_04;
        m_records[m_count + i].m_matrixA = m_matrix;
        m_records[m_count + i].m_matrixB = (segment->m_count > 0) ? &segment->m_matrix : 0;
    }

    m_boundsValid = 0;
    m_count += segment->m_triangleCount;
}

int ALPHABLENDER_ITEM::Load(dword geoID)
{
    int oldCount = m_count;
    if (!g_service)
    {
        return oldCount;
    }

    g_service->SetAnimIndex(geoID, 0);
    int count = (int)g_service->GetFrameCount(geoID);
    for (int i = 0; i < count; ++i)
        AddSegment(geoID, (dword)i, 1);

    int levelTotal = (int)g_service->SetAnimIndex(geoID, -1);
    int currentLevel = 1;
    if (levelTotal > 1)
    {
        do
        {
            g_service->SetAnimIndex(geoID, (dword)currentLevel);
            int levelSegmentCount = (int)g_service->GetFrameCount(geoID);
            for (int j = 0; j < levelSegmentCount; ++j)
            {
                void *vertices = 0;
                void *indices = 0;
                ALPHABLENDER_QUERY query;
                GeometryGroup *segment =
                    (GeometryGroup *)g_service->GetTrack((dword)&vertices, (dword)&indices, geoID, (dword)j);
                if (!segment)
                {
                    continue;
                }
                ALPHABLENDER_MODEL *model = (ALPHABLENDER_MODEL *)g_service->GetContextSlot(segment->m_unk_04);
                if (model && model->m_geometry && model->m_geometry->m_vtable)
                {
                    memset(&query, 0, sizeof(query));
                    query.m_size = 0x7C;
                    model->m_geometry->m_vtable->QueryGeometry(model->m_geometry, &query);
                    if (query.m_result && query.m_result != 0x8000)
                        segment->m_flags |= 2;
                }
            }
            currentLevel++;
        } while (currentLevel < levelTotal);
    }
    g_service->SetAnimIndex(geoID, 0);
    m_geoId = geoID;
    return oldCount;
}

void ALPHABLENDER_ITEM::Remove(dword index)
{
    dword oldCount = m_count;
    memcpy(&m_records[index], &m_records[index + 1], sizeof(ALPHABLENDER_RECORD) * (oldCount - index - 1));
    m_count = oldCount - 1;
    ALPHABLENDER_RECORD *records = (ALPHABLENDER_RECORD *)realloc(m_records, m_count * sizeof(ALPHABLENDER_RECORD));
    if (records || m_count == 0)
    {
        m_records = records;
    }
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

void ALPHABLENDER_ITEM::SetMatrix(GAME_MATRIX *matrix)
{
    m_matrix = matrix;
    for (dword i = 0; i < m_count; ++i)
        m_records[i].m_matrixA = matrix;
}

void ALPHABLENDER_ITEM::ComputeBounds()
{
    if (!m_records || m_count == 0)
    {
        m_boundsValid = 0;
        m_centerX = 0.0f;
        m_centerY = 0.0f;
        m_centerZ = 0.0f;
        m_radius = 0.0f;
        return;
    }

    float minX = m_records[0].m_origin[0].x;
    float maxX = m_records[0].m_origin[0].x;
    float minY = m_records[0].m_origin[0].y;
    float maxY = m_records[0].m_origin[0].y;
    float minZ = m_records[0].m_origin[0].z;
    float maxZ = m_records[0].m_origin[0].z;

    for (dword i = 0; i < m_count; ++i)
    {
        if (minX > m_records[i].m_origin[0].x)
            minX = m_records[i].m_origin[0].x;
        if (minX > m_records[i].m_origin[1].x)
            minX = m_records[i].m_origin[1].x;
        if (minX > m_records[i].m_origin[2].x)
            minX = m_records[i].m_origin[2].x;
        if (maxX < m_records[i].m_origin[0].x)
            maxX = m_records[i].m_origin[0].x;
        if (maxX < m_records[i].m_origin[1].x)
            maxX = m_records[i].m_origin[1].x;
        if (maxX < m_records[i].m_origin[2].x)
            maxX = m_records[i].m_origin[2].x;

        if (minY > m_records[i].m_origin[0].y)
            minY = m_records[i].m_origin[0].y;
        if (minY > m_records[i].m_origin[1].y)
            minY = m_records[i].m_origin[1].y;
        if (minY > m_records[i].m_origin[2].y)
            minY = m_records[i].m_origin[2].y;
        if (maxY < m_records[i].m_origin[0].y)
            maxY = m_records[i].m_origin[0].y;
        if (maxY < m_records[i].m_origin[1].y)
            maxY = m_records[i].m_origin[1].y;
        if (maxY < m_records[i].m_origin[2].y)
            maxY = m_records[i].m_origin[2].y;

        if (minZ > m_records[i].m_origin[0].z)
            minZ = m_records[i].m_origin[0].z;
        if (minZ > m_records[i].m_origin[1].z)
            minZ = m_records[i].m_origin[1].z;
        if (minZ > m_records[i].m_origin[2].z)
            minZ = m_records[i].m_origin[2].z;
        if (maxZ < m_records[i].m_origin[0].z)
            maxZ = m_records[i].m_origin[0].z;
        if (maxZ < m_records[i].m_origin[1].z)
            maxZ = m_records[i].m_origin[1].z;
        if (maxZ < m_records[i].m_origin[2].z)
            maxZ = m_records[i].m_origin[2].z;
    }

    m_boundsValid = 1;
    m_centerX = (maxX + minX) * 0.5f;
    m_centerY = (maxY + minY) * 0.5f;
    m_centerZ = (maxZ + minZ) * 0.5f;
    m_radius =
        (float)sqrt((maxX - minX) * (maxX - minX) + (maxY - minY) * (maxY - minY) + (maxZ - minZ) * (maxZ - minZ))
        * 0.5f;
}

void ALPHABLENDER_ITEM::Invalidate()
{
    m_boundsValid = 0;
}

dword ALPHABLENDER_ITEM::GetId()
{
    return m_id;
}
