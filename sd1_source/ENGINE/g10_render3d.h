#ifndef _G10_RENDER3D_H_
#define _G10_RENDER3D_H_

#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "d_types.h"
#include "ENGINE.h"
#include "ENGINE_strings.h"
#include "log.h"
#include "vapi.h"
#include "g09_layer.h"

struct GeometryGroup;
struct G04_ANIM_SET;
struct G10_LAYER_NODE;
class PLAYER;
class ENGINE_LIGHT_ITEM;
class ENGINE_LIGHT_CACHE;
class LAYER;
class SERVER;
class ENGINE_SERVER;
class LOG_OBJECT;
class EngineGeometry;

struct G10_GEOM_VERTEX
{
    float x;
    float y;
    float z;
    float u;
    float v;
    dword color1;
    dword color2;
    float nx;
    float ny;
    float nz;
};

struct G10_MESH_VERTEX
{
    float x;
    float y;
    float z;
    float nx;
    float ny;
    float nz;
    float unk_18;
    float unk_1C;
    dword color1;
    dword color2;
};

struct G10_MESH
{
    dword flags;
    G10_MESH_VERTEX *vertices;
    dword unk_08;
    int count;
};

struct G10_LAYER_NODE_FIELDS
{
    int id;
    dword m_serviceId;
    dword flags;

    union
    {
        int meshId;
        G10_MESH *mesh;
    } meshRef;

    dword unk_14;
    dword m_active;
    dword unk_1C;
    int parentId;
    dword unk_24;
    int group;
    dword unk_2C;
    dword unk_30;
    long m_linkId;
    byte pad_038[0x08];
    dword m_categoryFlags;
    int firstChild;
    int prevSibling;
    int nextSibling;
    PLAYER *m_owner;
    byte pad_054[0x28];
    dword unk_7C;
    byte pad_080[0x04];
};

struct G10_LAYER_NODE
{
    void *m_vtable;

    union
    {
        G10_LAYER_NODE_FIELDS f;
        dword fields[32];
    } u;

    GAME_MATRIX matrix;
    GAME_MATRIX oldMatrix;
    GAME_VECTOR m_angles;
    CVECTOR m_boundsA;
    CVECTOR m_boundsB;
    CVECTOR unk_128;
    float radius;
    dword unk_138;
    dword unk_13C;
};

struct G10_LIGHT_RECORD
{
    word submeshIndex;
    word vertexIndex;
    dword color1;
    dword color2;
};

struct G10_LIGHT_GROUP
{
    int meshId;
    int selection;
    int count;
    G10_LIGHT_RECORD *records;
};

class ENGINE_LIGHT_ITEM
{
public:
    ENGINE_LIGHT_ITEM();
    ~ENGINE_LIGHT_ITEM();
    void ApplyDiffuse(int mode, int layerSlot, G10_LAYER_NODE *node);
    void ApplySpecular(int layerSlot, G10_LAYER_NODE *node);
    void ApplyMesh(int, int layerSlot, G10_LAYER_NODE *node);
    void RemoveMesh(int meshId);
    void FreeData();

    int count;
    G10_LIGHT_GROUP *groups;
    dword flags;
    float x;
    float y;
    float z;
    float m_dirX;
    float m_dirY;
    float m_dirZ;
    float r;
    float g;
    float b;
    float scale;
    float exponent;
    float unk_38;
    float unk_3C;
    float unk_40;
    float m_oldScale;
    float unk_48;
    float unk_4C;
    float m_oldX;
    float m_oldY;
    float m_oldZ;
    float m_oldR;
    float m_oldG;
    float m_oldB;
    float m_oldDirX;
    float m_oldDirY;
    float m_oldDirZ;
};

struct G10_RENDER_CLUSTER
{
    int count;
    int ids[64];
    ENGINE_LIGHT_ITEM *items[64];
};

class ENGINE_LIGHT_CACHE
{
public:
    ENGINE_LIGHT_CACHE(void *context, void *cache);
    ~ENGINE_LIGHT_CACHE();
    void ResetLayer(int layerSlot);
    void RealizeNode(G10_LAYER_NODE *node, int, int layerSlot);
    void RealizeLayer(int layerSlot, int, int);
    int AddLight(int layerSlot, int);
    void RemoveLight(long Layer_code, long id);
    ENGINE_LIGHT_ITEM *GetLight(int layerSlot, int slot);
    void RemoveMeshLights(int meshId);
    void InitLight(G10_LAYER_NODE *node, int layerSlot);

    void *context;
    G04_CACHE *cache;
    dword color;
    G10_RENDER_CLUSTER clusters[64];
};

extern SERVER g_server;
extern LAYER *g_layerList[0x400];
extern LOG_OBJECT *g_logPointer;
extern GEOMETRY g_geometryCache;

extern int g_lightPassCounterA;
extern int g_lightPassCounterB;

inline G04_CACHE *G10_GeomCache()
{
    return reinterpret_cast<G04_CACHE *>(&g_geometryCache);
}

inline EngineGeometry *G10_Geometry()
{
    return reinterpret_cast<EngineGeometry *>(&g_geometryCache);
}

inline ENGINE_SERVER *G10_Server()
{
    return reinterpret_cast<ENGINE_SERVER *>(&g_server);
}

#endif
