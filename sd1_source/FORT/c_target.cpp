#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "FORT.h"

extern char g_lLFffFf[];

void FORT::FindTarget(float shellPosX, float shellPosY, float shellPosZ, float dirYawSin, float dirYawCosine)
{
    int slot;
    for (slot = 0; slot < 16; ++slot)
    {
        if (m_records[slot].id < 0)
            break;
    }
    if (slot >= 16)
        return;

    float dx = shellPosX - m_matrix[12];
    float dy = shellPosY - m_matrix[13];
    float dz = shellPosZ - m_matrix[14];

    float tx = dx * m_matrix[0] + dy * m_matrix[1] + dz * m_matrix[2];
    float ty = dx * m_matrix[4] + dy * m_matrix[5] + dz * m_matrix[6];
    float tz = dx * m_matrix[8] + dy * m_matrix[9] + dz * m_matrix[10];

    int total = 0;
    int best = -1;
    int groups = (int)m_meshService->GetFrameCount(m_handle);
    float bestDist = 1000000.0f;
    float bestX;
    float bestY;
    float bestZ;
    FORT_POINT *points = 0;
    void *other = 0;

    for (int gi = 0; gi < groups; ++gi)
    {
        FORT_TARGET_GROUP *obj =
            (FORT_TARGET_GROUP *)m_meshService->GetTrack((dword)&points, (dword)&other, m_handle, gi);
        if (!obj || !points || !other)
            return;

        int count = obj->count;
        if (count > 0)
        {
            FORT_POINT *p = points;
            int left = count;
            do
            {
                float ex = p->x - tx;
                float ey = p->y - ty;
                float ez = p->z - tz;
                float dist = ex * ex + ey * ey + ez * ez;
                if (dist <= bestDist)
                {
                    bestX = p->x;
                    best = total;
                    bestDist = dist;
                    bestY = p->y;
                    bestZ = p->z;
                }
                ++p;
                ++total;
                --left;
            } while (left);
        }
    }

    if (best < 0)
        return;

    m_records[slot].id = best;

    dword key;
    if (m_systemData)
    {
        FORT_EVENT_DATA *eventData =
            (FORT_EVENT_DATA *)((VAPI *)m_api->GetCoreInterface(-1))->Send_Message(0xBC5, 0, (dword)-1, 0);
        key = ((eventData->day + 31 * eventData->month + 365 * eventData->year) % 0xFFFE) + 1;
    }
    else
    {
        key = (dword)-1;
    }
    m_records[slot].key = key;

    CollectTargets(slot, bestX, bestY, bestZ);

    if (m_smokeHandle != -1)
    {
        m_api->Send_Message(0x0E, (dword)m_smokeHandle, m_id, g_lLFffFf, 300, 0x0F0700, shellPosX, shellPosY, shellPosZ,
                            dirYawSin, dirYawCosine);
    }

    ReleaseTargets(slot);

    if (m_systemData)
    {
        if (m_records[slot].id >= 0)
        {
            FORT_EVENT_DATA *eventData =
                (FORT_EVENT_DATA *)((VAPI *)m_api->GetCoreInterface(-1))->Send_Message(0xBC5, 0, (dword)-1, 0);
            dword currentKey = ((eventData->day + 31 * eventData->month + 365 * eventData->year) % 0xFFFE) + 1;
            if (m_records[slot].key == currentKey)
                m_systemData->targets[slot] = (m_records[slot].key << 16) | ((dword)m_records[slot].id & 0xFFFF);
            else
                m_systemData->targets[slot] = 0;
        }
        else
        {
            m_systemData->targets[slot] = 0;
        }
    }
}

char FORT::UpdateTarget(dword packedTarget, int index)
{
    m_records[index].id = -1;

    if (!packedTarget)
        return 0;

    int currentKey;
    if (!m_systemData)
    {
        currentKey = -1;
    }
    else
    {
        FORT_EVENT_DATA *eventData =
            (FORT_EVENT_DATA *)((VAPI *)m_api->GetCoreInterface(-1))->Send_Message(0xBC5, 0, (dword)-1, 0);
        currentKey = (int)(((eventData->day + 31 * eventData->month + 365 * eventData->year) % 0xFFFE) + 1);
    }

    dword targetKey = packedTarget >> 16;
    if (abs((short)targetKey - (short)currentKey) <= 6)
    {
        int groups = (int)m_meshService->GetFrameCount(m_handle);
        int total = 0;
        FORT_POINT *points = 0;
        void *other = 0;
        for (int gi = 0; gi < groups; ++gi)
        {
            FORT_TARGET_GROUP *obj =
                (FORT_TARGET_GROUP *)m_meshService->GetTrack((dword)&points, (dword)&other, m_handle, gi);
            if (!obj || !points || !other)
                return 0;

            int pi = 0;
            int count = obj->count;
            if (count > 0)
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
                } while (pi < count);
            }
        }
    }

    return 0;
}

void FORT::CollectTargets(int index, float x, float y, float z)
{
    int groups = (int)m_meshService->GetFrameCount(m_handle);
    FORT_POINT *points = 0;
    void *other = 0;
    m_records[index].count = 0;

    float dists[128];

    if (groups <= 0)
        return;

    for (int gi = 0; gi < groups; ++gi)
    {
        FORT_TARGET_GROUP *obj =
            (FORT_TARGET_GROUP *)m_meshService->GetTrack((dword)&points, (dword)&other, m_handle, gi);
        if (!obj || !points || !other)
            return;

        int count = obj->count;
        int pi = 0;
        if (count > 0)
        {
            FORT_POINT *p = points;
            do
            {
                float dx = p->x - x;
                float dy = p->y - y;
                float dz = p->z - z;
                float dist = (dy * dy + dx * dx) + dz * dz;
                if (dist <= 0.09f)
                {
                    if (m_records[index].count < 128)
                    {
                        dists[m_records[index].count] = dist;
                        m_records[index].hits[m_records[index].count].group = gi;
                        m_records[index].hits[m_records[index].count].point = pi;
                        ++m_records[index].count;
                    }
                    else
                    {
                        int at = 0;
                        while (at < 128)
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
                ++p;
            } while (pi < count);
        }
    }
}

void FORT::ReleaseTargets(int index)
{
    if (m_records[index].id < 0)
        return;
    if (m_records[index].count <= 0)
        return;

    int prevGroup = -1;
    FORT_POINT *points = 0;
    void *other = 0;
    FORT_HIT *hit = &m_records[index].hits[0];
    int i = 0;
    do
    {
        if (hit->group != prevGroup)
        {
            FORT_TARGET_GROUP *obj =
                (FORT_TARGET_GROUP *)m_meshService->GetTrack((dword)&points, (dword)&other, m_handle, hit->group);
            prevGroup = hit->group;
            if (!obj || !points || !other)
                break;
        }

        int point = hit->point;
        points[point].unk_14 = 0;
        points[point].unk_18 = 0;
        ++hit;
        ++i;
    } while (i < m_records[index].count);
}
