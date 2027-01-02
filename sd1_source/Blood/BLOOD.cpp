#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "game_entity.h"
#include "BLOOD.h"
#include "message_cursor.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new BLOOD;
}

BLOOD::BLOOD()
{
    m_items = 0;
    m_count = 0;
}

BOOL BLOOD::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);

    if (!m_service)
        return 0;

    m_flags = 1;
    return 1;
}

BLOOD::~BLOOD()
{
    if (m_items)
    {
        for (dword itemIndex = 0; itemIndex < m_count; ++itemIndex)
        {
            if (m_items[itemIndex])
            {
                delete m_items[itemIndex];
                m_items[itemIndex] = 0;
            }
        }
        operator delete(m_items);
    }
}

long BLOOD::Execute(dword delta)
{
    return 0;
}

long BLOOD::Realize(dword delta, long)
{

    for (dword itemIndex = 0; itemIndex < m_count; ++itemIndex)
        m_items[itemIndex]->Update(m_service, delta);

    return 0;
}

long BLOOD::ProcessMessage(LPBYTE pData)
{
    if (!pData)
    {
        return 0;
    }

    if (((MESSAGE_CURSOR *)pData)->head.type != MSG_BLOOD_SPAWN)
        return 1;

    dword itemCount = m_count;
    dword itemIndex;

    for (itemIndex = 0; itemIndex < itemCount; ++itemIndex)
    {
        if (m_items[itemIndex]->m_free)
        {
            Spawn(itemIndex, ((MESSAGE_CURSOR *)pData)->head.command);
            return 1;
        }
    }

    BLOOD_ITEM **grownItems = (BLOOD_ITEM **)realloc(m_items, sizeof(*m_items) * (itemCount + 1));
    if (!grownItems)
    {
        return 0;
    }

    m_items = grownItems;
    BLOOD_ITEM *item = new BLOOD_ITEM;
    if (!item)
    {
        return 0;
    }

    m_items[m_count] = item;
    Spawn(m_count++, ((MESSAGE_CURSOR *)pData)->head.command);
    return 1;
}

dword BLOOD::Spawn(dword index, dword targetId)
{
    dword apiResult;
    float *vertexData;
    void *triangleData;
    float combinedMatrix[16];
    GeometryGroup *group;
    GAME_ENTITY *targetNode;
    long modelId;
    long frameIndex;

    apiResult = m_api->GetEntity(targetId);
    targetNode = (GAME_ENTITY *)apiResult;
    if (targetNode)
    {
        modelId = targetNode->m_handle;

        if (modelId >= 0)
        {
            vertexData = 0;
            triangleData = 0;
            apiResult = m_service->GetFrameCount(modelId);

            if ((long)apiResult > 0)
            {
                frameIndex = 0;

                for (;;)
                {
                    group = (GeometryGroup *)m_service->GetTrack((dword)&vertexData, (dword)&triangleData, modelId,
                                                                 frameIndex);
                    if (group)
                    {
                        if (_strnicmp(group->m_name, "sab2", sizeof(group->m_name)) == 0)
                        {
                            float sum;
                            float product;
                            product = group->m_matrix.m[3];
                            sum = product * targetNode->m_matrix.m[12];
                            product = group->m_matrix.m[0];
                            sum = sum + product * targetNode->m_matrix.m[0];
                            product = group->m_matrix.m[2];
                            sum = sum + product * targetNode->m_matrix.m[8];
                            product = targetNode->m_matrix.m[4];
                            sum = sum + product * group->m_matrix.m[1];
                            combinedMatrix[0] = sum;
                            product = targetNode->m_matrix.m[9];
                            sum = product * group->m_matrix.m[2];
                            product = targetNode->m_matrix.m[13];
                            sum = sum + product * group->m_matrix.m[3];
                            product = group->m_matrix.m[1];
                            sum = sum + product * targetNode->m_matrix.m[5];
                            product = group->m_matrix.m[0];
                            sum = sum + product * targetNode->m_matrix.m[1];
                            combinedMatrix[1] = sum;
                            product = group->m_matrix.m[3];
                            sum = product * targetNode->m_matrix.m[14];
                            product = targetNode->m_matrix.m[10];
                            sum = sum + product * group->m_matrix.m[2];
                            product = group->m_matrix.m[0];
                            sum = sum + product * targetNode->m_matrix.m[2];
                            product = targetNode->m_matrix.m[6];
                            sum = sum + product * group->m_matrix.m[1];
                            combinedMatrix[2] = sum;
                            combinedMatrix[3] = 0.0f;
                            product = group->m_matrix.m[6];
                            sum = product * targetNode->m_matrix.m[8];
                            product = group->m_matrix.m[5];
                            sum = sum + product * targetNode->m_matrix.m[4];
                            product = group->m_matrix.m[4];
                            sum = sum + product * targetNode->m_matrix.m[0];
                            product = targetNode->m_matrix.m[12];
                            sum = sum + product * group->m_matrix.m[7];
                            combinedMatrix[4] = sum;
                            product = group->m_matrix.m[5];
                            sum = product * targetNode->m_matrix.m[5];
                            product = targetNode->m_matrix.m[13];
                            sum = sum + product * group->m_matrix.m[7];
                            product = targetNode->m_matrix.m[9];
                            sum = sum + product * group->m_matrix.m[6];
                            product = group->m_matrix.m[4];
                            sum = sum + product * targetNode->m_matrix.m[1];
                            combinedMatrix[5] = sum;
                            product = targetNode->m_matrix.m[6];
                            sum = product * group->m_matrix.m[5];
                            product = group->m_matrix.m[4];
                            sum = sum + product * targetNode->m_matrix.m[2];
                            product = targetNode->m_matrix.m[14];
                            sum = sum + product * group->m_matrix.m[7];
                            product = targetNode->m_matrix.m[10];
                            sum = sum + product * group->m_matrix.m[6];
                            combinedMatrix[6] = sum;
                            combinedMatrix[7] = 0.0f;
                            product = group->m_matrix.m[9];
                            sum = product * targetNode->m_matrix.m[4];
                            product = group->m_matrix.m[11];
                            sum = sum + product * targetNode->m_matrix.m[12];
                            product = targetNode->m_matrix.m[0];
                            sum = sum + product * group->m_matrix.m[8];
                            product = group->m_matrix.m[10];
                            sum = sum + product * targetNode->m_matrix.m[8];
                            combinedMatrix[8] = sum;
                            product = targetNode->m_matrix.m[13];
                            sum = product * group->m_matrix.m[11];
                            product = targetNode->m_matrix.m[9];
                            sum = sum + product * group->m_matrix.m[10];
                            product = group->m_matrix.m[9];
                            sum = sum + product * targetNode->m_matrix.m[5];
                            product = targetNode->m_matrix.m[1];
                            sum = sum + product * group->m_matrix.m[8];
                            combinedMatrix[9] = sum;
                            product = group->m_matrix.m[11];
                            sum = product * targetNode->m_matrix.m[14];
                            product = group->m_matrix.m[10];
                            sum = sum + product * targetNode->m_matrix.m[10];
                            product = group->m_matrix.m[9];
                            sum = sum + product * targetNode->m_matrix.m[6];
                            product = group->m_matrix.m[8];
                            sum = sum + product * targetNode->m_matrix.m[2];
                            combinedMatrix[10] = sum;
                            combinedMatrix[11] = 0.0f;
                            product = group->m_matrix.m[13];
                            sum = product * targetNode->m_matrix.m[4];
                            product = targetNode->m_matrix.m[0];
                            sum = sum + product * group->m_matrix.m[12];
                            product = group->m_matrix.m[14];
                            sum = sum + product * targetNode->m_matrix.m[8];
                            sum = sum + targetNode->m_matrix.m[12];
                            combinedMatrix[12] = sum;
                            product = group->m_matrix.m[13];
                            sum = product * targetNode->m_matrix.m[5];
                            product = group->m_matrix.m[14];
                            sum = sum + product * targetNode->m_matrix.m[9];
                            product = targetNode->m_matrix.m[1];
                            sum = sum + product * group->m_matrix.m[12];
                            sum = sum + targetNode->m_matrix.m[13];
                            combinedMatrix[13] = sum;
                            product = group->m_matrix.m[14];
                            sum = product * targetNode->m_matrix.m[10];
                            product = group->m_matrix.m[13];
                            sum = sum + product * targetNode->m_matrix.m[6];
                            product = group->m_matrix.m[12];
                            sum = sum + product * targetNode->m_matrix.m[2];
                            sum = sum + targetNode->m_matrix.m[14];
                            combinedMatrix[14] = sum;
                            combinedMatrix[15] = 1.0f;
                            m_items[index]->Spawn(combinedMatrix, vertexData, group);
                        }
                    }

                    if (++frameIndex >= (long)apiResult)
                        return apiResult;
                }
            }
        }
    }
    return 0;
}
