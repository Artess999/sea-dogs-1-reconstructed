#include <windows.h>
#include <stdlib.h>
#include <string.h>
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

dword BLOOD::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)((VAPI *)m_api)->GetService(((VAPI *)m_api)->GetLayerId(), 2);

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

dword BLOOD::Execute(dword delta)
{
    return 0;
}

dword BLOOD::Realize(dword delta, dword)
{

    for (dword itemIndex = 0; itemIndex < m_count; ++itemIndex)
        m_items[itemIndex]->Update(m_service, delta);

    return 0;
}

dword BLOOD::ProcessMessage(LPBYTE pData)
{
    if (((MESSAGE_CURSOR *)pData)->head.type != 0x1000)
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

    m_items = (BLOOD_ITEM **)realloc(m_items, 4 * itemCount + 4);
    BLOOD_ITEM *item = new BLOOD_ITEM;
    m_items[m_count] = item;
    Spawn(m_count++, ((MESSAGE_CURSOR *)pData)->head.command);
    return 1;
}

dword BLOOD::Spawn(dword index, dword targetId)
{
    dword apiResult;
    float *frameScale;
    float frameParam;
    float combinedMatrix[16];
    BLOOD_FRAME *frameRecord;
    BLOOD_NODE *targetNode;
    long modelId;
    long frameCount;
    long frameIndex;

    apiResult = m_api->GetEntity(targetId);
    if (apiResult)
    {
        targetNode = (BLOOD_NODE *)apiResult;
        modelId = (long)targetNode->m_texture;

        if (modelId >= 0)
        {
            frameScale = 0;
            frameParam = 0.0f;
            apiResult = m_service->GetFrameCount(modelId);

            if ((long)apiResult > 0)
            {
                frameCount = (long)apiResult;
                frameIndex = 0;

                for (;;)
                {
                    frameRecord =
                        (BLOOD_FRAME *)m_service->GetTrack((dword)&frameScale, (dword)&frameParam, modelId, frameIndex);
                    if (frameRecord)
                    {
                        if (_strcmpi(frameRecord->name, "sab2") == 0)
                        {
                            // Sequential product evaluation matches the
                            // reference's x87 operand and add order.
                            float sum;
                            float product;
                            product = frameRecord->matrix[3];
                            product = product * targetNode->matrix[12];
                            sum = product;
                            product = frameRecord->matrix[0];
                            product = product * targetNode->matrix[0];
                            sum = sum + product;
                            product = frameRecord->matrix[2];
                            product = product * targetNode->matrix[8];
                            sum = sum + product;
                            product = targetNode->matrix[4];
                            product = product * frameRecord->matrix[1];
                            sum = sum + product;
                            combinedMatrix[0] = sum;
                            product = targetNode->matrix[9];
                            product = product * frameRecord->matrix[2];
                            sum = product;
                            product = targetNode->matrix[13];
                            product = product * frameRecord->matrix[3];
                            sum = sum + product;
                            product = frameRecord->matrix[1];
                            product = product * targetNode->matrix[5];
                            sum = sum + product;
                            product = frameRecord->matrix[0];
                            product = product * targetNode->matrix[1];
                            sum = sum + product;
                            combinedMatrix[1] = sum;
                            product = frameRecord->matrix[3];
                            product = product * targetNode->matrix[14];
                            sum = product;
                            product = targetNode->matrix[10];
                            product = product * frameRecord->matrix[2];
                            sum = sum + product;
                            product = frameRecord->matrix[0];
                            product = product * targetNode->matrix[2];
                            sum = sum + product;
                            product = targetNode->matrix[6];
                            product = product * frameRecord->matrix[1];
                            sum = sum + product;
                            combinedMatrix[2] = sum;
                            combinedMatrix[3] = 0.0f;
                            product = frameRecord->matrix[6];
                            product = product * targetNode->matrix[8];
                            sum = product;
                            product = frameRecord->matrix[5];
                            product = product * targetNode->matrix[4];
                            sum = sum + product;
                            product = frameRecord->matrix[4];
                            product = product * targetNode->matrix[0];
                            sum = sum + product;
                            product = targetNode->matrix[12];
                            product = product * frameRecord->matrix[7];
                            sum = sum + product;
                            combinedMatrix[4] = sum;
                            product = frameRecord->matrix[5];
                            product = product * targetNode->matrix[5];
                            sum = product;
                            product = targetNode->matrix[13];
                            product = product * frameRecord->matrix[7];
                            sum = sum + product;
                            product = targetNode->matrix[9];
                            product = product * frameRecord->matrix[6];
                            sum = sum + product;
                            product = frameRecord->matrix[4];
                            product = product * targetNode->matrix[1];
                            sum = sum + product;
                            combinedMatrix[5] = sum;
                            product = targetNode->matrix[6];
                            product = product * frameRecord->matrix[5];
                            sum = product;
                            product = frameRecord->matrix[4];
                            product = product * targetNode->matrix[2];
                            sum = sum + product;
                            product = targetNode->matrix[14];
                            product = product * frameRecord->matrix[7];
                            sum = sum + product;
                            product = targetNode->matrix[10];
                            product = product * frameRecord->matrix[6];
                            sum = sum + product;
                            combinedMatrix[6] = sum;
                            combinedMatrix[7] = 0.0f;
                            product = frameRecord->matrix[9];
                            product = product * targetNode->matrix[4];
                            sum = product;
                            product = frameRecord->matrix[11];
                            product = product * targetNode->matrix[12];
                            sum = sum + product;
                            product = targetNode->matrix[0];
                            product = product * frameRecord->matrix[8];
                            sum = sum + product;
                            product = frameRecord->matrix[10];
                            product = product * targetNode->matrix[8];
                            sum = sum + product;
                            combinedMatrix[8] = sum;
                            product = targetNode->matrix[13];
                            product = product * frameRecord->matrix[11];
                            sum = product;
                            product = targetNode->matrix[9];
                            product = product * frameRecord->matrix[10];
                            sum = sum + product;
                            product = frameRecord->matrix[9];
                            product = product * targetNode->matrix[5];
                            sum = sum + product;
                            product = targetNode->matrix[1];
                            product = product * frameRecord->matrix[8];
                            sum = sum + product;
                            combinedMatrix[9] = sum;
                            product = frameRecord->matrix[11];
                            product = product * targetNode->matrix[14];
                            sum = product;
                            product = frameRecord->matrix[10];
                            product = product * targetNode->matrix[10];
                            sum = sum + product;
                            product = frameRecord->matrix[9];
                            product = product * targetNode->matrix[6];
                            sum = sum + product;
                            product = frameRecord->matrix[8];
                            product = product * targetNode->matrix[2];
                            sum = sum + product;
                            combinedMatrix[10] = sum;
                            combinedMatrix[11] = 0.0f;
                            product = frameRecord->matrix[13];
                            product = product * targetNode->matrix[4];
                            sum = product;
                            product = targetNode->matrix[0];
                            product = product * frameRecord->matrix[12];
                            sum = sum + product;
                            product = frameRecord->matrix[14];
                            product = product * targetNode->matrix[8];
                            sum = sum + product;
                            sum = sum + targetNode->matrix[12];
                            combinedMatrix[12] = sum;
                            product = frameRecord->matrix[13];
                            product = product * targetNode->matrix[5];
                            sum = product;
                            product = frameRecord->matrix[14];
                            product = product * targetNode->matrix[9];
                            sum = sum + product;
                            product = targetNode->matrix[1];
                            product = product * frameRecord->matrix[12];
                            sum = sum + product;
                            sum = sum + targetNode->matrix[13];
                            combinedMatrix[13] = sum;
                            product = frameRecord->matrix[14];
                            product = product * targetNode->matrix[10];
                            sum = product;
                            product = frameRecord->matrix[13];
                            product = product * targetNode->matrix[6];
                            sum = sum + product;
                            product = frameRecord->matrix[12];
                            product = product * targetNode->matrix[2];
                            sum = sum + product;
                            sum = sum + targetNode->matrix[14];
                            combinedMatrix[14] = sum;
                            combinedMatrix[15] = 1.0f;

                            m_items[index]->Spawn(combinedMatrix, frameScale, frameRecord);
                        }
                    }

                    apiResult = (dword)frameCount;
                    if (++frameIndex >= frameCount)
                        break;
                }
            }
        }
    }

    return apiResult;
}
