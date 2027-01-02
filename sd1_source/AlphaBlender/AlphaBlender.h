#ifndef _ALPHABLENDER_H_
#define _ALPHABLENDER_H_

#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "g04_track.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "alphablender_item.h"

#define ALPHABLENDER_PLANE_COEFFICIENT_COUNT 4

struct ALPHABLENDER_QUERY
{
    dword m_size;
    byte unk_04[0x60];
    dword m_result;
    byte unk_68[0x14];
};

struct ALPHABLENDER_GEOMETRY;

struct ALPHABLENDER_GEOMETRY_VTABLE
{
    void *unk_slots[22];
    void(__stdcall *QueryGeometry)(ALPHABLENDER_GEOMETRY *self, ALPHABLENDER_QUERY *query);
};

struct ALPHABLENDER_GEOMETRY
{
    ALPHABLENDER_GEOMETRY_VTABLE *m_vtable;
};

struct ALPHABLENDER_MODEL
{
    byte unk_000[0x118];
    ALPHABLENDER_GEOMETRY *m_geometry;
};

struct ALPHABLENDER_INDEX_ENTRY
{
    dword m_vertex0;
    dword m_vertex1;
    dword m_vertex2;
    dword m_recordId;
};

struct ALPHABLENDER_RENDER_INFO
{
    dword m_flags;
    ALPHABLENDER_RECORD_VERTEX *m_vertices;
    ALPHABLENDER_INDEX_ENTRY *m_indices;
    dword m_vertexCount;
    dword m_primitiveCount;
    dword unk_14;
    dword unk_18;
};

struct ALPHABLENDER_DRAW_ITEM
{
    float m_key;
    ALPHABLENDER_RECORD *m_record;
};

class ALPHABLENDER_RENDER_MANAGER
{
public:
    ALPHABLENDER_RENDER_MANAGER();
    ~ALPHABLENDER_RENDER_MANAGER();

    void SetTransform(float *plane);
    void AddRecord(ALPHABLENDER_RECORD *record);
    ALPHABLENDER_RENDER_INFO *BuildRenderList();

    ALPHABLENDER_DRAW_ITEM *m_entries;
    dword m_count;
    dword m_capacity;
    ALPHABLENDER_DRAW_ITEM *m_temp;
    dword m_tempCapacity;
    float *m_transform;
    ALPHABLENDER_RENDER_INFO m_info;
    ALPHABLENDER_INDEX_ENTRY *m_indices;
    ALPHABLENDER_RECORD_VERTEX *m_vertices;
    dword m_indexCapacity;
    GAME_MATRIX *m_cachedA;
    GAME_MATRIX *m_cachedB;
    GAME_MATRIX m_cached;
    float m_plane[ALPHABLENDER_PLANE_COEFFICIENT_COUNT];
};

class AlphaBlender : public GAME_ENTITY
{
public:
    AlphaBlender();

    virtual ~AlphaBlender()
    {
        for (dword i = 0; i < m_itemCount; ++i)
        {
            if (m_items[i])
                delete m_items[i];
        }
        if (m_items)
            operator delete(m_items);
    }

    virtual BOOL Init(void *api);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    __inline dword AllocateId()
    {
        dword id = 1;
        if (m_itemCount > 0)
        {
            dword i;
            do
            {
                id = (m_nextId++ & 0x3FFFFFFF) + 1;
                for (i = 0; i < m_itemCount; ++i)
                {
                    if (id == m_items[i]->m_id)
                        break;
                }
            } while (i < m_itemCount);
        }
        return id;
    }

    __inline bool EnsureItemCapacity(dword needed)
    {
        if (needed > m_itemCapacity)
        {
            dword newCapacity = needed + 32;
            ALPHABLENDER_ITEM **newItems = (ALPHABLENDER_ITEM **)realloc(m_items, sizeof(*m_items) * newCapacity);
            if (!newItems)
            {
                return false;
            }
            m_items = newItems;
            m_itemCapacity = newCapacity;
        }
        else if (m_itemCapacity > 64 && needed < m_itemCapacity - 64)
        {
            dword newCapacity = needed + 32;
            ALPHABLENDER_ITEM **newItems = (ALPHABLENDER_ITEM **)realloc(m_items, sizeof(*m_items) * newCapacity);
            if (newItems)
            {
                m_items = newItems;
                m_itemCapacity = newCapacity;
            }
        }
        return needed <= m_itemCapacity;
    }

    VAPI *m_api;
    SERVICE *m_service;
    ALPHABLENDER_ITEM **m_items;
    dword m_itemCount;
    dword m_itemCapacity;
    ALPHABLENDER_RENDER_MANAGER m_render;
    dword m_nextId;
};

extern SERVICE *g_service;

#endif
