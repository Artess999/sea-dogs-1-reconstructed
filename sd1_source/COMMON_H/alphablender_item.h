#ifndef _ALPHABLENDER_ITEM_H_
#define _ALPHABLENDER_ITEM_H_

#include <windows.h>
#include "d_types.h"
#include "game_vector.h"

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
    GAME_MATRIX *m_matrixA;                  // +0x04
    GAME_MATRIX *m_matrixB;                  // +0x08
    ALPHABLENDER_RECORD_VERTEX m_vertex[3];  // +0x0C .. +0x83
    GAME_VECTOR m_origin[3];                 // +0x84 .. +0xA7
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
    virtual void SetMatrix(GAME_MATRIX *m);          // slot 7  +0x1C
    virtual void ComputeBounds();                    // slot 8  +0x20
    virtual void Invalidate();                       // slot 9  +0x24
    virtual dword GetId();                           // slot 10 +0x28

    virtual ~ALPHABLENDER_ITEM()  // slot 11 +0x2C
    {
        if (m_records)
            operator delete(m_records);
    }

    void AddSegment(dword geoID, dword index, char checkGeometry);

    GAME_MATRIX *m_matrix;           // +0x04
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

#endif
