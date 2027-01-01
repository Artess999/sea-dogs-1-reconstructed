#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "camera.h"
#include "AlphaBlender.h"
#include "message_cursor.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new AlphaBlender;
}

AlphaBlender::AlphaBlender()
{
    m_itemCapacity = 0;
    m_itemCount = 0;
    m_items = 0;
    m_api = 0;
    m_service = 0;
    m_nextId = 1;
    memset(&m_matrix, 0, sizeof(m_matrix));
    m_radius = 10000000.0f;
    m_matrix.m[15] = 1.0f;
    m_matrix.m[10] = 1.0f;
    m_matrix.m[5] = 1.0f;
    m_matrix.m[0] = 1.0f;
}

BOOL AlphaBlender::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!m_api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    g_service = m_service;
    m_flags = 0x41;
    return 1;
}

long AlphaBlender::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_CURSOR *message = (MESSAGE_CURSOR *)pData;
    MESSAGE_HEAD head = message->head;
    ALPHABLENDER_ITEM *item;
    switch (head.type)
    {
        case MSG_ALPHABLENDER_ALLOCATE_ID:
        {
            return AllocateId();
        }
        case MSG_ALPHABLENDER_CREATE_ITEM:
        {
            dword newCount = m_itemCount + 1;
            EnsureItemCapacity(newCount);
            dword id = message->payload.word.firstWord;
            if (!id)
                id = AllocateId();
            item = new ALPHABLENDER_ITEM(id);
            break;
        }
        case MSG_ALPHABLENDER_FIND_ITEM:
        {
            for (dword i = 0; i < m_itemCount; ++i)
            {
                ALPHABLENDER_ITEM *found = m_items[i];
                if (message->payload.word.firstWord == found->m_id && found->m_count == 0)
                    return (dword)m_items[i];
            }

            dword newCount = m_itemCount + 1;
            if (newCount > m_itemCapacity)
            {
                ALPHABLENDER_ITEM **oldItems = m_items;
                m_itemCapacity = newCount + 32;
                m_items = (ALPHABLENDER_ITEM **)realloc(oldItems, sizeof(*oldItems) * m_itemCapacity);
            }
            if (newCount < m_itemCapacity - 64)
            {
                ALPHABLENDER_ITEM **oldItems = m_items;
                m_itemCapacity = newCount + 32;
                m_items = (ALPHABLENDER_ITEM **)realloc(oldItems, sizeof(*oldItems) * m_itemCapacity);
            }
            dword key = message->payload.word.firstWord;
            if (!key)
                key = AllocateId();
            item = new ALPHABLENDER_ITEM(key);
            break;
        }
        case MSG_ALPHABLENDER_DESTROY_ITEM:
        {
            for (dword i = 0; i < m_itemCount; ++i)
            {
                if ((dword)m_items[i] == message->payload.word.firstWord)
                {
                    if (m_items[i])
                        delete m_items[i];
                    m_items[i] = m_items[m_itemCount - 1];
                    m_itemCount--;
                    return 1;
                }
            }
        }
        case MSG_ALPHABLENDER_DELETE_ITEM_BY_ID:
        {
            for (dword i = 0; i < m_itemCount;)
            {
                ALPHABLENDER_ITEM *found = m_items[i];
                if (message->payload.word.firstWord == found->m_id)
                {
                    if (found)
                        delete found;
                    m_items[i] = m_items[m_itemCount - 1];
                    m_itemCount--;
                }
                else
                    ++i;
            }
            return 1;
        }
        case MSG_ALPHABLENDER_DELETE_ITEM_BY_GEO:
        {
            for (dword i = 0; i < m_itemCount;)
            {
                ALPHABLENDER_ITEM *found = m_items[i];
                if (message->payload.word.firstWord == found->m_geoId)
                {
                    if (found)
                        delete found;
                    m_items[i] = m_items[m_itemCount - 1];
                    m_itemCount--;
                }
                else
                    ++i;
            }
            return 1;
        }
        case MSG_ALPHABLENDER_DELETE_UNUSED_ITEM:
        {
            for (dword i = 0; i < m_itemCount;)
            {
                ALPHABLENDER_ITEM *found = m_items[i];
                if (message->payload.word.firstWord == found->m_id && found->m_count == 0)
                {
                    if (found)
                        delete found;
                    m_items[i] = m_items[m_itemCount - 1];
                    m_itemCount--;
                }
                else
                    ++i;
            }
            return 1;
        }
        default:
            return 0;
    }

    m_items[m_itemCount] = item;
    m_itemCount++;
    return (dword)item;
}

long AlphaBlender::Realize(dword, long viewportIndex)
{
    ENGINE_CAMERA_RECORD *view = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(m_api->GetCameraSlotByIndex(viewportIndex));

    float cosPitch = (float)cos(view->m_vecB.x);
    float *plane = m_render.m_plane;
    float normalX = (float)sin(view->m_vecB.y) * cosPitch;
    plane[0] = normalX;
    float normalY = -(float)sin(view->m_vecB.x);
    plane[1] = normalY;
    float normalZ = cosPitch * (float)cos(view->m_vecB.y);
    plane[2] = normalZ;
    plane[3] = -(normalZ * view->m_vecA.z + normalY * view->m_vecA.y + normalX * view->m_vecA.x);
    m_render.SetTransform(plane);

    for (dword i = 0; i < m_itemCount; ++i)
    {
        ALPHABLENDER_ITEM *item = m_items[i];
        if (!item->m_boundsValid || !item->m_matrix
            || ((item->m_matrix->m[6] * item->m_centerY + item->m_matrix->m[2] * item->m_centerX
                 + item->m_matrix->m[10] * item->m_centerZ + item->m_matrix->m[14])
                    * plane[2]
                + (item->m_matrix->m[5] * item->m_centerY + item->m_matrix->m[1] * item->m_centerX
                   + item->m_matrix->m[9] * item->m_centerZ + item->m_matrix->m[13])
                      * plane[1]
                + (item->m_matrix->m[4] * item->m_centerY + item->m_matrix->m[8] * item->m_centerZ
                   + item->m_centerX * item->m_matrix->m[0] + item->m_matrix->m[12])
                      * plane[0]
                + plane[3])
                   > -item->m_radius)
        {
            for (dword j = 0; j < m_items[i]->m_count; ++j)
                m_render.AddRecord(&m_items[i]->m_records[j]);
        }
    }

    ALPHABLENDER_RENDER_INFO *info = m_render.BuildRenderList();
    if (info->m_primitiveCount)
    {
        m_handle = (long)info;
        m_service->RealizeLightNode(m_id, 0, 0);
        m_service->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_NONE);
        m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
        m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
        m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_INVSRCALPHA);
        m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_SRCALPHA);
        m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);
        m_service->ApplyTransform((dword)&m_matrix);
        m_service->DrawMesh((dword)info);
        m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
        m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
        m_service->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_CCW);
    }
    return 0;
}
