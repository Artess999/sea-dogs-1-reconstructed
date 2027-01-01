#ifndef _ALPHABLENDER_ITEM_H_
#define _ALPHABLENDER_ITEM_H_

#include <windows.h>
#include "d_types.h"
#include "game_vector.h"

struct ALPHABLENDER_RECORD_VERTEX
{
    float x;
    float y;
    float z;
    float nx;
    float ny;
    float nz;
    float u;
    float v;
    dword diffuse;
    dword specular;
};

struct ALPHABLENDER_RECORD_DATA
{
    ALPHABLENDER_RECORD_VERTEX m_vertex[3];
};

struct ALPHABLENDER_RECORD
{
    dword m_id;
    GAME_MATRIX *m_matrixA;
    GAME_MATRIX *m_matrixB;
    ALPHABLENDER_RECORD_VERTEX m_vertex[3];
    GAME_VECTOR m_origin[3];
};

class ALPHABLENDER_ITEM
{
public:
    ALPHABLENDER_ITEM(dword id);

    virtual int Load(dword geoID);
    virtual int Add(dword geoID, dword index);
    virtual int AddFrom(ALPHABLENDER_RECORD_DATA *sourceRecords, dword recordCount, dword id);
    virtual void Remove(dword index);
    virtual void Clear();
    virtual int GetCount();
    virtual void *GetRecord(dword index);
    virtual void SetMatrix(GAME_MATRIX *matrix);
    virtual void ComputeBounds();
    virtual void Invalidate();
    virtual dword GetId();

    virtual ~ALPHABLENDER_ITEM()
    {
        if (m_records)
            operator delete(m_records);
    }

    void AddSegment(dword geoID, dword index, char checkGeometry);

    GAME_MATRIX *m_matrix;
    dword m_count;
    ALPHABLENDER_RECORD *m_records;
    dword m_id;
    dword m_geoId;
    byte m_boundsValid;
    byte unk_19[3];
    float m_centerX;
    float m_centerY;
    float m_centerZ;
    float m_radius;
};

#endif
