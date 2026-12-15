#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "EXPLOSION_X.h"

EXPLOSION_X_MANAGER::EXPLOSION_X_MANAGER()
{
    m_count = 0x10;
    m_slots = (EXPLOSION_X_ITEM **)operator new(m_count * sizeof(EXPLOSION_X_ITEM *));
    memset(m_slots, 0, m_count * sizeof(EXPLOSION_X_ITEM *));
    memset(m_matrix, 0, sizeof(m_matrix));
    m_matrix[15] = 1.0f;
    m_matrix[10] = 1.0f;
    m_matrix[5] = 1.0f;
    m_matrix[0] = 1.0f;
}

EXPLOSION_X_MANAGER::~EXPLOSION_X_MANAGER()
{
    for (int i = 0; i < m_count; ++i)
    {
        if (m_slots[i])
            delete m_slots[i];
    }
    operator delete(m_slots);
}

void EXPLOSION_X_MANAGER::Add(VAPI * api, void * parent)
{
    int count = m_count;
    int index = 0;
    for (; index < count; ++index)
    {
        if (m_slots[index] == 0)
            break;
    }
    if (index == count)
    {
        count += 0x10;
        m_count = count;
        m_slots = (EXPLOSION_X_ITEM **)realloc(m_slots,
            count * sizeof(EXPLOSION_X_ITEM *));
        EXPLOSION_X_ITEM ** p = m_slots + index;
        for (int i = 0; i < 0x10; ++i)
            *p++ = 0;
    }

    EXPLOSION_X_ITEM * item = new EXPLOSION_X_ITEM(this);
    m_slots[index] = item;
    item->Init(api, parent);
}

void EXPLOSION_X_MANAGER::Remove(EXPLOSION_X_ITEM * item)
{
    for (int i = 0; i < m_count; ++i)
    {
        if (m_slots[i] == item)
        {
            m_slots[i] = 0;
            return;
        }
    }
}

void EXPLOSION_X_MANAGER::Update(float dt)
{
    for (int i = 0; i < m_count; ++i)
    {
        if (m_slots[i])
            m_slots[i]->Realize(dt);
    }
}

void EXPLOSION_X_MANAGER::Render(SERVICE * service)
{
    service->v35(m_matrix);
    service->v27(0x1B, 1);
    service->v27(0x13, 0x0A);
    service->v27(0x14, 2);
    service->v27(0x0E, 0);
    for (int i = 0; i < m_count; ++i)
    {
        if (m_slots[i])
            m_slots[i]->Draw();
    }
    service->v27(0x0E, 1);
    service->v27(0x1B, 0);
}

void EXPLOSION_X_MANAGER::RemoveByParent(void * parent)
{
    for (int i = 0; i < m_count; ++i)
    {
        if (m_slots[i] && (void *)m_slots[i]->m_parent == parent)
            delete m_slots[i];
    }
}
