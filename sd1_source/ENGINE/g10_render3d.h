#ifndef _ENGINE_RENDER3D_H_
#define _ENGINE_RENDER3D_H_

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

#define ENGINE_LAYER_NODE_FIELD_COUNT 32

#define ENGINE_LIGHT_CLUSTER_COUNT 64
#define ENGINE_LIGHT_CLUSTER_ITEM_CAPACITY 64

struct GeometryGroup;
struct ENGINE_LAYER_NODE;
class PLAYER;
class ENGINE_LIGHT_ITEM;
class ENGINE_LIGHT_CACHE;
class LAYER;
class SERVER;
class LOG_OBJECT;

struct ENGINE_LIGHT_MESH_VERTEX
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

struct ENGINE_LIGHT_MESH
{
    dword flags;
    ENGINE_LIGHT_MESH_VERTEX *vertices;
    dword unk_08;
    int count;
};

struct ENGINE_LAYER_NODE_FIELDS
{
    int id;
    dword m_serviceId;
    dword flags;

    union
    {
        int meshId;
        ENGINE_LIGHT_MESH *mesh;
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

typedef char ENGINE_LAYER_NODE_FIELDS_WORD_SIZE_CHECK
    [(sizeof(ENGINE_LAYER_NODE_FIELDS) == ENGINE_LAYER_NODE_FIELD_COUNT * sizeof(dword)) ? 1 : -1];

struct ENGINE_LAYER_NODE
{
    void *m_vtable;

    union
    {
        ENGINE_LAYER_NODE_FIELDS m_fields;
        dword fields[ENGINE_LAYER_NODE_FIELD_COUNT];
    };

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

struct ENGINE_LIGHT_RECORD
{
    word submeshIndex;
    word vertexIndex;
    dword color1;
    dword color2;
};

struct ENGINE_LIGHT_GROUP
{
    int meshId;
    int selection;
    int count;
    ENGINE_LIGHT_RECORD *records;
};

class ENGINE_LIGHT_ITEM
{
public:
    ENGINE_LIGHT_ITEM();
    ~ENGINE_LIGHT_ITEM();
    void ApplyDiffuse(int mode, int layerSlot, ENGINE_LAYER_NODE *node);
    void ApplySpecular(int layerSlot, ENGINE_LAYER_NODE *node);
    void ApplyMesh(int, int layerSlot, ENGINE_LAYER_NODE *node);
    void RemoveMesh(int meshId);
    void FreeData();

    int count;
    ENGINE_LIGHT_GROUP *groups;
    dword flags;
    float x;
    float y;
    float z;
    float m_dirX;
    float m_dirY;
    float m_dirZ;
    float m_red;
    float m_green;
    float m_blue;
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

struct ENGINE_LIGHT_CLUSTER
{
    int count;
    int ids[ENGINE_LIGHT_CLUSTER_COUNT];
    ENGINE_LIGHT_ITEM *items[ENGINE_LIGHT_CLUSTER_ITEM_CAPACITY];
};

class ENGINE_LIGHT_CACHE
{
public:
    ENGINE_LIGHT_CACHE(void *context, GEOMETRY *cache);
    ~ENGINE_LIGHT_CACHE();
    void ResetLayer(int layerSlot);
    void RealizeNode(ENGINE_LAYER_NODE *node, int, int layerSlot);
    void RealizeLayer(int layerSlot, int, int);
    int AddLight(int layerSlot, int);
    void RemoveLight(long Layer_code, long id);
    ENGINE_LIGHT_ITEM *GetLight(int layerSlot, int slot);
    void RemoveMeshLights(int meshId);
    void InitLight(ENGINE_LAYER_NODE *node, int layerSlot);

    void *context;
    GEOMETRY *cache;
    dword color;
    ENGINE_LIGHT_CLUSTER clusters[ENGINE_LIGHT_CLUSTER_COUNT];
};

extern SERVER g_server;
extern LAYER *g_layerList[ENGINE_LAYER_LIST_CAPACITY];
extern LOG_OBJECT *g_logPointer;
extern GEOMETRY g_geometryCache;

extern int g_lightPassCounterA;
extern int g_lightPassCounterB;

#endif
