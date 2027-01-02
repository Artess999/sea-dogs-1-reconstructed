#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "EXPLOSION_X.h"

enum
{
    EXPLOSION_X_SLOT_CHUNK = 16
};

EXPLOSION_X_MANAGER::EXPLOSION_X_MANAGER()
{
    m_capacity = EXPLOSION_X_SLOT_CHUNK;
    m_slots = (EXPLOSION_X_ITEM **)malloc(m_capacity * sizeof(EXPLOSION_X_ITEM *));
    if (m_slots)
    {
        memset(m_slots, 0, m_capacity * sizeof(EXPLOSION_X_ITEM *));
    }
    else
    {
        m_capacity = 0;
    }
    memset(m_matrix, 0, sizeof(m_matrix));
    m_matrix[15] = 1.0f;
    m_matrix[10] = 1.0f;
    m_matrix[5] = 1.0f;
    m_matrix[0] = 1.0f;
}

EXPLOSION_X_MANAGER::~EXPLOSION_X_MANAGER()
{
    for (int i = 0; i < m_capacity; ++i)
    {
        if (m_slots[i])
            delete m_slots[i];
    }
    free(m_slots);
}

void EXPLOSION_X_MANAGER::Add(VAPI *api, void *sparkState)
{
    int index = 0;
    for (; index < m_capacity; ++index)
    {
        if (m_slots[index] == 0)
            break;
    }
    if (index >= m_capacity)
    {
        int grownCapacity = m_capacity + EXPLOSION_X_SLOT_CHUNK;
        EXPLOSION_X_ITEM **grown = (EXPLOSION_X_ITEM **)realloc(m_slots, grownCapacity * sizeof(EXPLOSION_X_ITEM *));
        if (!grown)
        {
            return;
        }
        m_slots = grown;
        memset(&m_slots[m_capacity], 0, EXPLOSION_X_SLOT_CHUNK * sizeof(EXPLOSION_X_ITEM *));
        m_capacity = grownCapacity;
    }

    EXPLOSION_X_ITEM *item = new EXPLOSION_X_ITEM(this);
    if (!item)
    {
        return;
    }
    m_slots[index] = item;
    if (!item->Init(api, sparkState))
    {
        m_slots[index] = 0;
        delete item;
    }
}

void EXPLOSION_X_MANAGER::Remove(EXPLOSION_X_ITEM *item)
{
    for (int i = 0; i < m_capacity; ++i)
    {
        if (item == m_slots[i])
        {
            m_slots[i] = 0;
            return;
        }
    }
}

void EXPLOSION_X_MANAGER::Update(float dt)
{
    for (int i = 0; i < m_capacity; ++i)
    {
        if (m_slots[i])
            m_slots[i]->Realize(dt);
    }
}

void EXPLOSION_X_MANAGER::Render(SERVICE *service)
{
    service->ApplyTransform((dword)m_matrix);
    service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_INVDESTCOLOR);
    service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);
    for (int i = 0; i < m_capacity; ++i)
    {
        if (m_slots[i])
            m_slots[i]->Draw();
    }
    service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
}

void EXPLOSION_X_MANAGER::RemoveByParent(void *sparkState)
{
    for (int i = 0; i < m_capacity; ++i)
    {
        if (m_slots[i] && (void *)m_slots[i]->m_sparkState == sparkState)
            delete m_slots[i];
    }
}
