#ifndef _SHELF_H_
#define _SHELF_H_

#include "d_types.h"
#include "camera.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define SHELF_TRIANGLE_VERTEX_COUNT 3
struct SHELF_SET_PARAMETER_MESSAGE
{
    dword length;
    char textureName[1];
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
    int indices[SHELF_TRIANGLE_VERTEX_COUNT];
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

enum SHELF_GRID
{
    SHELF_GRID_SIZE = 256,
    SHELF_HEIGHTMAP_BYTES = SHELF_GRID_SIZE * SHELF_GRID_SIZE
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
