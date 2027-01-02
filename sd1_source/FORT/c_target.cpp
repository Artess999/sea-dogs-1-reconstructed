#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "FORT.h"

#define FORT_TARGET_DISTANCE_COUNT 128

void FORT::FindTarget(float x, float y, float z, float dirYawSin, float dirYawCosine)
{
    int slot;
    FORT_RECORD *rec = m_records;
    for (slot = 0; slot < FORT_RECORD_CAPACITY; ++slot, ++rec)
    {
        if (rec->id < 0)
            break;
    }
    if (slot > FORT_RECORD_CAPACITY - 1)
        return;

    float shellPosX = x;
    float shellPosY = y;
    float shellPosZ = z;
    FORT_POINT *points = 0;
    void *triangleData = 0;
    x = x - m_matrix.m[12];
    y = y - m_matrix.m[13];
    z = z - m_matrix.m[14];

    float tx = x * m_matrix.m[0] + y * m_matrix.m[1] + z * m_matrix.m[2];
    float ty = x * m_matrix.m[4] + y * m_matrix.m[5] + z * m_matrix.m[6];
    float tz = x * m_matrix.m[8] + y * m_matrix.m[9] + z * m_matrix.m[10];

    int groups = (int)m_meshService->GetFrameCount(m_handle);
    int total = 0;
    int best = -1;
    float bestDist = 1000000.0f;

    for (int gi = 0; gi < groups; ++gi)
    {
        GeometryGroup *obj =
            (GeometryGroup *)m_meshService->GetTrack((dword)&points, (dword)&triangleData, m_handle, gi);
        if (!obj || !points || !triangleData)
            return;

        int vertexCount = obj->m_vertexCount;
        if (vertexCount > 0)
        {
            FORT_POINT *point = points;
            int left = vertexCount;
            while (left > 0)
            {
                float ez = point->z - tz;
                float ey = point->y - ty;
                float ex = point->x - tx;
                float dist = ex * ex + ey * ey + ez * ez;
                if (dist <= bestDist)
                {
                    x = point->x;
                    best = total;
                    bestDist = dist;
                    y = point->y;
                    z = point->z;
                }
                ++point;
                ++total;
                --left;
            }
        }
    }

    if (best < 0)
        return;

    m_records[slot].id = best;

    dword key;
    if (!m_owner)
    {
        key = -1;
    }
    else
    {
        VAPI *coreApi = (VAPI *)m_api->GetCoreInterface(-1);
        PLAYER *eventData =
            coreApi ? reinterpret_cast<PLAYER *>(coreApi->Send_Message(MSG_CORE_GET_PLAYER, 0, -1, 0)) : 0;
        if (!eventData)
        {
            key = -1;
        }
        else
        {
            key = ((eventData->m_date.m_time.m_day + 31 * eventData->m_date.m_time.m_month
                    + 365 * eventData->m_date.m_time.m_year)
                   % 0xFFFE)
                  + 1;
        }
    }
    m_records[slot].key = key;

    CollectTargets(slot, x, y, z);

    if (m_smokeHandle != -1)
    {
        m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)m_smokeHandle, m_id, "l_l_fff_ff", 300, 0x0F0700, shellPosX,
                            shellPosY, shellPosZ, dirYawSin, dirYawCosine);
    }

    ReleaseTargets(slot);

    if (m_owner)
    {
        if (m_records[slot].id >= 0)
        {
            VAPI *coreApi = (VAPI *)m_api->GetCoreInterface(-1);
            PLAYER *eventData =
                coreApi ? reinterpret_cast<PLAYER *>(coreApi->Send_Message(MSG_CORE_GET_PLAYER, 0, -1, 0)) : 0;
            if (eventData)
            {
                dword currentKey = ((eventData->m_date.m_time.m_day + 31 * eventData->m_date.m_time.m_month
                                     + 365 * eventData->m_date.m_time.m_year)
                                    % 0xFFFE)
                                   + 1;
                if (m_records[slot].key == currentKey)
                {
                    m_owner->m_rig.m_rigDamage[slot] =
                        (m_records[slot].key << 16) | ((dword)m_records[slot].id & 0xFFFF);
                    return;
                }
            }
        }
        m_owner->m_rig.m_rigDamage[slot] = 0;
    }
}

char FORT::UpdateTarget(dword packedTarget, int index)
{
    m_records[index].id = -1;

    if (!packedTarget)
        return 0;

    int currentKey;
    if (!m_owner)
    {
        currentKey = -1;
    }
    else
    {
        VAPI *coreApi = (VAPI *)m_api->GetCoreInterface(-1);
        PLAYER *eventData =
            coreApi ? reinterpret_cast<PLAYER *>(coreApi->Send_Message(MSG_CORE_GET_PLAYER, 0, -1, 0)) : 0;
        if (!eventData)
        {
            return 0;
        }
        currentKey = (int)(((eventData->m_date.m_time.m_day + 31 * eventData->m_date.m_time.m_month
                             + 365 * eventData->m_date.m_time.m_year)
                            % 0xFFFE)
                           + 1);
    }

    dword targetKey = packedTarget >> 16;
    int currentKey16 = (short)currentKey;
    int targetKey16 = (short)targetKey;
    if (abs(targetKey16 - currentKey16) <= 6)
    {
        int groups = (int)m_meshService->GetFrameCount(m_handle);
        int total = 0;
        FORT_POINT *points = 0;
        void *triangleData = 0;
        for (int gi = 0; gi < groups; ++gi)
        {
            GeometryGroup *obj =
                (GeometryGroup *)m_meshService->GetTrack((dword)&points, (dword)&triangleData, m_handle, gi);
            if (!obj || !points || !triangleData)
                return 0;

            int pi = 0;
            int vertexCount = obj->m_vertexCount;
            if (vertexCount > 0)
            {
                do
                {
                    if (total == (int)(packedTarget & 0xFFFF))
                    {
                        m_records[index].key = targetKey;
                        m_records[index].id = (int)(packedTarget & 0xFFFF);
                        CollectTargets(index, points[pi].x, points[pi].y, points[pi].z);
                        ReleaseTargets(index);
                        return 1;
                    }
                    ++pi;
                    ++total;
                } while (pi < vertexCount);
            }
        }
    }

    return 0;
}

void FORT::CollectTargets(int index, float x, float y, float z)
{
    int groups = (int)m_meshService->GetFrameCount(m_handle);
    FORT_POINT *points = 0;
    void *triangleData = 0;
    m_records[index].count = 0;

    float dists[FORT_TARGET_DISTANCE_COUNT];

    if (groups <= 0)
        return;

    for (int gi = 0; gi < groups; ++gi)
    {
        GeometryGroup *obj =
            (GeometryGroup *)m_meshService->GetTrack((dword)&points, (dword)&triangleData, m_handle, gi);
        if (!obj || !points || !triangleData)
            return;

        int vertexCount = obj->m_vertexCount;
        int pi = 0;
        if (vertexCount > 0)
        {
            FORT_POINT *point = points;
            do
            {
                float dx = point->x - x;
                float dy = point->y - y;
                float dz = point->z - z;
                float dist = (dy * dy + dx * dx) + dz * dz;
                if (dist <= 0.09f)
                {
                    if (m_records[index].count < FORT_TARGET_HIT_CAPACITY)
                    {
                        dists[m_records[index].count] = dist;
                        m_records[index].hits[m_records[index].count].group = gi;
                        m_records[index].hits[m_records[index].count].point = pi;
                        ++m_records[index].count;
                    }
                    else
                    {
                        int at = 0;
                        while (at < (int)(FORT_TARGET_DISTANCE_COUNT))
                        {
                            if (dist < dists[at])
                            {
                                dists[at] = dist;
                                m_records[index].hits[at].group = gi;
                                m_records[index].hits[at].point = pi;
                                break;
                            }
                            ++at;
                        }
                    }
                }
                ++pi;
                ++point;
            } while (pi < vertexCount);
        }
    }
}

void FORT::ReleaseTargets(int index)
{
    if (m_records[index].id < 0)
        return;

    int prevGroup = -1;
    FORT_POINT *points = 0;
    void *triangleData = 0;
    for (int i = 0; i < m_records[index].count; ++i)
    {
        FORT_HIT *hit = &m_records[index].hits[i];
        if (prevGroup != hit->group)
        {
            GeometryGroup *obj =
                (GeometryGroup *)m_meshService->GetTrack((dword)&points, (dword)&triangleData, m_handle, hit->group);
            prevGroup = hit->group;
            if (!obj || !points || !triangleData)
                break;
        }

        if (!points)
        {
            continue;
        }
        int point = hit->point;
        points[point].unk_14 = 0;
        points[point].unk_18 = 0;
    }
}
