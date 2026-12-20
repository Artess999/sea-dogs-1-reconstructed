#ifndef _ALPHABLENDER_H_
#define _ALPHABLENDER_H_

#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

// Engine service returned by VAPI::v59(v50(2)). Only the virtual slots the
// module calls carry a useful signature; the rest keep the slot offsets.
class ALPHABLENDER_SERVICE
{
public:
    virtual ~ALPHABLENDER_SERVICE();                                               // +0x00
    virtual void s01();                                                            // +0x04
    virtual void s02();                                                            // +0x08
    virtual void s03();                                                            // +0x0C
    virtual void s04();                                                            // +0x10
    virtual void s05();                                                            // +0x14
    virtual void s06();                                                            // +0x18
    virtual void *s07(dword modelId);                                              // +0x1C model object
    virtual void s08();                                                            // +0x20
    virtual void s09();                                                            // +0x24
    virtual void s10();                                                            // +0x28
    virtual void s11();                                                            // +0x2C
    virtual void s12();                                                            // +0x30
    virtual void s13(void *renderInfo);                                            // +0x34 submit render info
    virtual void s14();                                                            // +0x38
    virtual void s15();                                                            // +0x3C
    virtual void s16();                                                            // +0x40
    virtual void s17();                                                            // +0x44
    virtual void s18();                                                            // +0x48
    virtual void s19();                                                            // +0x4C
    virtual int s20(dword geoID);                                                  // +0x50 segment count
    virtual void *s21(void **vertices, void **indices, dword geoID, dword index);  // +0x54 segment lookup
    virtual void s22();                                                            // +0x58
    virtual void s23();                                                            // +0x5C
    virtual void s24();                                                            // +0x60
    virtual int s25(dword geoID, int level);                                       // +0x64 group/level select
    virtual void s26();                                                            // +0x68
    virtual void s27(dword state, dword value);                                    // +0x6C render state
    virtual void s28();                                                            // +0x70
    virtual void s29();                                                            // +0x74
    virtual void s30();                                                            // +0x78
    virtual void s31();                                                            // +0x7C
    virtual void s32();                                                            // +0x80
    virtual void s33();                                                            // +0x84
    virtual void s34();                                                            // +0x88
    virtual void s35(void *matrix);                                                // +0x8C
    virtual void s36();                                                            // +0x90
    virtual void s37();                                                            // +0x94
    virtual void s38();                                                            // +0x98
    virtual void s39();                                                            // +0x9C
    virtual void s40();                                                            // +0xA0
    virtual void s41(dword id, dword reserved, dword flags);                       // +0xA4
};

// 4x4 affine matrix, row-vector convention. The fourth column is implicit
// and not stored; rows use a 4-float stride (m[0..2], m[4..6], m[8..10],
// m[12..14]).
struct ALPHABLENDER_MATRIX
{
    float m[16];
};

// Vertex layout supplied by the engine geometry service (0x28 bytes).

// Internal record vertex layout (0x28 bytes): position, normal, uv, colors.
struct ALPHABLENDER_RECORD_VERTEX
{
    float x;         // +0x00
    float y;         // +0x04
    float z;         // +0x08
    float nx;        // +0x0C
    float ny;        // +0x10
    float nz;        // +0x14
    float u;         // +0x18
    float v;         // +0x1C
    dword diffuse;   // +0x20
    dword specular;  // +0x24
};

// Three consecutive record vertices (0x78 bytes), the layout accepted by
// ALPHABLENDER_ITEM::AddFrom.
struct ALPHABLENDER_RECORD_DATA
{
    ALPHABLENDER_RECORD_VERTEX m_vertex[3];
};

// One triangle record (0xA8 bytes). The first 12 bytes are its header, the
// three vertices follow, and the final 36 bytes cache each vertex position.
struct ALPHABLENDER_RECORD
{
    dword m_id;                              // +0x00
    ALPHABLENDER_MATRIX *m_matrixA;          // +0x04
    ALPHABLENDER_MATRIX *m_matrixB;          // +0x08
    ALPHABLENDER_RECORD_VERTEX m_vertex[3];  // +0x0C .. +0x83
    float m_origin[9];                       // +0x84 .. +0xA7
};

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

// Segment descriptor returned by ALPHABLENDER_SERVICE::s21.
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

// One entry of the item's record array. 12 methods are virtual, the deleting
// destructor is declared last so it occupies vtable slot 11 (+0x2C).
class ALPHABLENDER_ITEM
{
public:
    ALPHABLENDER_ITEM(dword id);

    virtual int Load(dword geoID);              // slot 0  +0x00
    virtual int Add(dword geoID, dword index);  // slot 1  +0x04
    virtual int AddFrom(ALPHABLENDER_RECORD_DATA *data, dword count,
                        dword id);                   // slot 2  +0x08
    virtual void Remove(dword index);                // slot 3  +0x0C
    virtual void Clear();                            // slot 4  +0x10
    virtual int GetCount();                          // slot 5  +0x14
    virtual void *GetRecord(dword index);            // slot 6  +0x18
    virtual void SetMatrix(ALPHABLENDER_MATRIX *m);  // slot 7  +0x1C
    virtual void ComputeBounds();                    // slot 8  +0x20
    virtual void Invalidate();                       // slot 9  +0x24
    virtual dword GetId();                           // slot 10 +0x28

    virtual ~ALPHABLENDER_ITEM()  // slot 11 +0x2C
    {
        if (m_records)
            operator delete(m_records);
    }

    void AddSegment(dword geoID, dword index, char checkGeometry);

    ALPHABLENDER_MATRIX *m_matrix;   // +0x04
    dword m_count;                   // +0x08
    ALPHABLENDER_RECORD *m_records;  // +0x0C
    dword m_id;                      // +0x10
    dword m_geoId;                   // +0x14
    byte m_boundsValid;              // +0x18
    byte unk_19[3];                  // +0x19 .. +0x1B
    float m_centerX;                 // +0x1C
    float m_centerY;                 // +0x20
    float m_centerZ;                 // +0x24
    float m_radius;                  // +0x28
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
class ALPHABLENDER_BASE : public Entity
{
public:
    ALPHABLENDER_BASE();

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5);

    dword m_id;          // +0x004
    dword unk_08;        // +0x008
    dword m_flags;       // +0x00C
    long m_handle;       // +0x010
    dword unk_14;        // +0x014
    dword unk_18;        // +0x018
    char pad_01C[0x68];  // +0x01C .. +0x083
    float m_matrix[16];  // +0x084 .. +0x0C3
    char pad_0C4[0x40];  // +0x0C4 .. +0x103
    dword unk_104[3];    // +0x104 .. +0x10F
    char pad_110[0x24];  // +0x110 .. +0x133
    float unk_134;       // +0x134
    char pad_138[0x08];  // +0x138 .. +0x13F
    float m_value[6];    // +0x140 .. +0x157
};

// The alpha-blended geometry entity (0x208 bytes).
class AlphaBlender : public ALPHABLENDER_BASE
{
public:
    AlphaBlender()
    {
        m_itemCapacity = 0;
        m_itemCount = 0;
        m_items = 0;
        m_api = 0;
        m_service = 0;
        m_nextId = 1;
        memset(m_matrix, 0, sizeof(m_matrix));
        unk_134 = 10000000.0f;
        m_matrix[15] = 1.0f;
        m_matrix[10] = 1.0f;
        m_matrix[5] = 1.0f;
        m_matrix[0] = 1.0f;
    }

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

    virtual dword Init(void *api);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);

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
    ALPHABLENDER_SERVICE *m_service;       // +0x15C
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

extern ALPHABLENDER_SERVICE *g_service;

#endif
