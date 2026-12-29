#ifndef _SHELF_H_
#define _SHELF_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

struct SHELF_MESSAGE_0D
{
    dword reserved;
    char name[1];
};

struct SHELF_VIEW
{
    char pad0[0x18];
    CVECTOR pos;
    char pad1[0x04];
    float yaw;
};

struct SHELF_ISLAND
{
    char pad0[0x110];
    float x;
    char pad1[0x04];
    float z;
    float rx;
    char pad2[0x04];
    float rz;
};

struct SHELF_VERTEX
{
    CVECTOR pos;

    float pad[3];
    float u;
    float v;
    dword color;
    dword color2;
};

struct SHELF_TRIANGLE
{
    int v[3];
    long texture;
};

struct SHELF_MESH
{
    dword mode;
    SHELF_VERTEX *vertices;
    SHELF_TRIANGLE *triangles;
    int vertexCount;
    int triangleCount;
    int unk_14;
    int unk_18;
};

extern byte *g_height;

class SHELF : public Entity
{
public:
    SHELF();

    virtual ~SHELF()
    {
        delete[] g_height;
        delete[] m_mesh.vertices;
        delete[] m_mesh.triangles;
    }

    virtual BOOL Init(void *api);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    dword m_id;
    dword m_serviceId;
    dword m_flags;
    long m_handle;
    char pad0[0x70];
    VAPI *m_api;
    SERVICE *m_service;
    dword unk_8C;
    dword unk_90;
    float unk_94;
    float unk_98;
    float m_uvScale;
    dword unk_A0;
    dword unk_A4;
    long m_texture;
    float m_cellSize;
    int m_gridCells;
    SHELF_MESH m_mesh;
};

#endif
