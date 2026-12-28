#ifndef _ALPHABLENDER_H_
#define _ALPHABLENDER_H_

#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "alphablender_item.h"

// Query block passed to ALPHABLENDER_GEOMETRY_VTABLE::QueryGeometry (0x7C bytes).
struct ALPHABLENDER_QUERY
{
    dword m_size;       // +0x00 = 0x7C
    byte unk_04[0x60];  // +0x04 .. +0x63
    dword m_result;     // +0x64
    byte unk_68[0x14];  // +0x68 .. +0x7B
};

struct ALPHABLENDER_GEOMETRY;

struct ALPHABLENDER_GEOMETRY_VTABLE
{
    void *unk_slots[22];  // +0x00 .. +0x57
    void(__stdcall *QueryGeometry)(ALPHABLENDER_GEOMETRY *self, ALPHABLENDER_QUERY *query);
};

struct ALPHABLENDER_GEOMETRY
{
    ALPHABLENDER_GEOMETRY_VTABLE *m_vtable;  // +0x00
};

struct ALPHABLENDER_MODEL
{
    byte unk_000[0x118];                // +0x000 .. +0x117
    ALPHABLENDER_GEOMETRY *m_geometry;  // +0x118
};

// Segment descriptor returned by SERVICE::GetTrack.
struct ALPHABLENDER_SEGMENT
{
    int m_matrixValid;             // +0x00 (>0 means matrix at +0x54 is valid)
    dword m_modelId;               // +0x04 model id
    byte unk_08[0x04];             // +0x08 .. +0x0B
    int m_triangleCount;           // +0x0C triangle count
    byte unk_10[0x10];             // +0x10 .. +0x1F
    dword m_flags;                 // +0x20
    byte unk_24[0x30];             // +0x24 .. +0x53
    ALPHABLENDER_MATRIX m_matrix;  // +0x54
};

// One index entry in the render list (0x10 bytes).
struct ALPHABLENDER_INDEX_ENTRY
{
    dword m_vertex0;   // +0x00
    dword m_vertex1;   // +0x04
    dword m_vertex2;   // +0x08
    dword m_recordId;  // +0x0C (record id)
};

// Render descriptor submitted through SERVICE::DrawMesh.
struct ALPHABLENDER_RENDER_INFO
{
    dword unk_00;                            // +0x00
    ALPHABLENDER_RECORD_VERTEX *m_vertices;  // +0x04
    ALPHABLENDER_INDEX_ENTRY *m_indices;     // +0x08
    dword m_vertexCount;                     // +0x0C
    dword m_primitiveCount;                  // +0x10
    dword unk_14;                            // +0x14
    dword unk_18;                            // +0x18
};

struct ALPHABLENDER_DRAW_ITEM
{
    float m_key;                    // +0x00
    ALPHABLENDER_RECORD *m_record;  // +0x04
};

// Per-entity render queue (0x98 bytes at AlphaBlender+0x16C).
class ALPHABLENDER_RENDER_MANAGER
{
public:
    ALPHABLENDER_RENDER_MANAGER();
    ~ALPHABLENDER_RENDER_MANAGER();

    void SetTransform(float *plane);
    void AddRecord(ALPHABLENDER_RECORD *record);
    ALPHABLENDER_RENDER_INFO *BuildRenderList();

    ALPHABLENDER_DRAW_ITEM *m_entries;       // +0x00
    dword m_count;                           // +0x04
    dword m_capacity;                        // +0x08
    ALPHABLENDER_DRAW_ITEM *m_temp;          // +0x0C
    dword m_tempCapacity;                    // +0x10
    float *m_transform;                      // +0x14
    ALPHABLENDER_RENDER_INFO m_info;         // +0x18 .. +0x33
    ALPHABLENDER_INDEX_ENTRY *m_indices;     // +0x34
    ALPHABLENDER_RECORD_VERTEX *m_vertices;  // +0x38
    dword m_indexCapacity;                   // +0x3C
    ALPHABLENDER_MATRIX *m_cachedA;          // +0x40
    ALPHABLENDER_MATRIX *m_cachedB;          // +0x44
    ALPHABLENDER_MATRIX m_cached;            // +0x48 .. +0x87
    float m_plane[4];                        // +0x88 .. +0x97
};

// The shared v1 entity base (0x158 bytes) with SetValue/Set6 virtuals.

// The alpha-blended geometry entity (0x208 bytes).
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

    __inline void EnsureItemCapacity(dword needed)
    {
        if (needed > m_itemCapacity)
        {
            m_itemCapacity = needed + 32;
            m_items = (ALPHABLENDER_ITEM **)realloc(m_items, 4 * m_itemCapacity);
        }
        if (needed < m_itemCapacity - 64)
        {
            m_itemCapacity = needed + 32;
            m_items = (ALPHABLENDER_ITEM **)realloc(m_items, 4 * m_itemCapacity);
        }
    }

    VAPI *m_api;                           // +0x158
    SERVICE *m_service;                    // +0x15C
    ALPHABLENDER_ITEM **m_items;           // +0x160
    dword m_itemCount;                     // +0x164
    dword m_itemCapacity;                  // +0x168
    ALPHABLENDER_RENDER_MANAGER m_render;  // +0x16C .. +0x203
    dword m_nextId;                        // +0x204
};

// Field layout of the depth vector kept in AlphaBlender::m_render.m_plane and
// fed to the render manager through SetTransform.
struct ALPHABLENDER_VIEW
{
    byte pad_00[0x18];  // +0x00 .. +0x17
    float m_positionX;  // +0x18
    float m_positionY;  // +0x1C
    float m_positionZ;  // +0x20
    float m_pitch;      // +0x24 angle
    float m_yaw;        // +0x28 angle
};

extern SERVICE *g_service;

#endif
