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

struct G04_TRACK;
struct G04_ANIM_SET;
struct G10_LAYER_NODE;
class ENGINE_LAYER;
class ENGINE_LIGHT_ITEM;
class ENGINE_LIGHT_CACHE;
class LAYER;
class SERVER;
class ENGINE_SERVER;
class LOG_OBJECT;
class EngineGeometry;

// ---------------------------------------------------------------------------
// Geometry cache records (global object at 0x7C9388, viewed with its real
// layout; the reconstructed ENGINE_CACHE declaration predates this layout).
// ---------------------------------------------------------------------------

// One cached geometry vertex (0x28 bytes).  Light passes at 0x416990 and
// 0x417040 accumulate colour into +0x14/+0x18; the normal is at +0x1C..0x24.
struct G10_GEOM_VERTEX
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
    float unk_0C;           // +0x0C
    float unk_10;           // +0x10
    dword color1;           // +0x14
    dword color2;           // +0x18 (bit 0x1000000 = already lit)
    float nx;               // +0x1C
    float ny;               // +0x20
    float nz;               // +0x24
};

// One record in a pre-rendered mesh vertex buffer (0x28 bytes), used by the
// 0x415E10/0x416740/0x417800 path.  Its colours live at +0x20/+0x24.
struct G10_MESH_VERTEX
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
    float nx;               // +0x0C
    float ny;               // +0x10
    float nz;               // +0x14
    float unk_18;           // +0x18
    float unk_1C;           // +0x1C
    dword color1;           // +0x20
    dword color2;           // +0x24 (bit 0x1000000 = already lit)
};

struct G10_MESH
{
    dword flags;            // +0x00 (bit 0x10: skip lighting)
    G10_MESH_VERTEX* vertices; // +0x04
    dword unk_08;           // +0x08
    int count;              // +0x0C
};

// ---------------------------------------------------------------------------
// G04 geometry animation cache (canonical owner symbols).
// ---------------------------------------------------------------------------

// One cached track; the light passes at 0x416990/0x417040 treat its +0x10,
// +0x14..0x1C, +0x20 and +0x54.. blocks as bounding/transform data and its
// +0x94 block as 40-byte vertices.

// G07 collision/geometry trace owner (0x404D00).

// ---------------------------------------------------------------------------
// LAYER tree records and the per-world LAYER object (0x7C55DC[] entries).
// ---------------------------------------------------------------------------

// The 32 dwords starting at node + 0x04; SetChainField (0x415AB0) addresses
// them by index.
struct G10_LAYER_NODE_FIELDS
{
    int id;                 // +0x04
    dword unk_08;           // +0x08
    dword flags;            // +0x0C
    union
    {
        int meshId;         // +0x10 when flags bit 0x40 is clear
        G10_MESH* mesh;     // +0x10 when flags bit 0x40 is set
    } meshRef;
    dword unk_14;           // +0x14
    dword unk_18;           // +0x18
    dword unk_1C;           // +0x1C
    int parentId;           // +0x20
    dword unk_24;           // +0x24
    int group;              // +0x28
    dword unk_2C;           // +0x2C
    dword unk_30;           // +0x30
    dword unk_34[4];        // +0x34 .. +0x43
    int firstChild;         // +0x44
    int prevSibling;        // +0x48
    int nextSibling;        // +0x4C
    dword unk_50[13];       // +0x50 .. +0x83
};

struct G10_LAYER_NODE
{
    dword unk_00;           // +0x00
    union
    {
        G10_LAYER_NODE_FIELDS f;
        dword fields[32];   // +0x04 .. +0x83
    } u;
    float matrix[4][4];     // +0x84 .. +0xC3 (row-major)
    float oldMatrix[4][4];  // +0xC4 .. +0x103 (snapshot of matrix)
    dword unk_104[12];      // +0x104 .. +0x133
    float radius;           // +0x134
    byte  unk_138[8];       // +0x138 .. +0x13F
};

struct G10_LAYER_GROUP_STATE
{
    int active;             // +0x00
    int low;                // +0x04
    int high;               // +0x08
};

class ENGINE_LAYER : public LAYER
{
public:
    // LAYER methods reconstructed in g10_layer.cpp.
    int Link(long childId, long parentId);                       // 0x415120
    int Unlink(long childId);                                    // 0x415390
    int BuildChainList(long rootId);                             // 0x4155A0
    int FindRoot(long childId);                                  // 0x415640
    int AddChainNode(long rootId);                               // 0x415820
    int ExecuteChain(long rootId);                               // 0x415A30
    int SetChainField(long rootId, int field, dword value, int mode); // 0x415AB0
    int MoveInOrder(long id, int down);                          // 0x415B60
    int MoveToEdge(long id, int down);                           // 0x415CD0

};

// ---------------------------------------------------------------------------
// Per-slot lights: ENGINE_LIGHT_ITEM and the render cache holding 64 clusters.
// ---------------------------------------------------------------------------

struct G10_LIGHT_RECORD
{
    word submeshIndex;      // +0x00
    word vertexIndex;       // +0x02
    dword color1;           // +0x04
    dword color2;           // +0x08
};

struct G10_LIGHT_GROUP
{
    int meshId;             // +0x00
    int selection;          // +0x04
    int count;              // +0x08
    G10_LIGHT_RECORD* records; // +0x0C
};

class ENGINE_LIGHT_ITEM
{
public:
    ENGINE_LIGHT_ITEM();                                         // 0x4168A0
    ~ENGINE_LIGHT_ITEM();                                        // empty dtor
    void ApplyDiffuse(int mode, int layerSlot, G10_LAYER_NODE* node); // 0x416990
    void ApplySpecular(int layerSlot, G10_LAYER_NODE* node);     // 0x417040
    void ApplyMesh(int unused, int layerSlot, G10_LAYER_NODE* node); // 0x417800
    void RemoveMesh(int meshId);                                 // 0x417540
    void FreeData();                                             // 0x4176D0

    int count;              // +0x00
    G10_LIGHT_GROUP* groups;// +0x04
    dword flags;            // +0x08
    float x;                // +0x0C
    float y;                // +0x10
    float z;                // +0x14
    float unk_18;           // +0x18
    float unk_1C;           // +0x1C
    float unk_20;           // +0x20
    float r;                // +0x24
    float g;                // +0x28
    float b;                // +0x2C
    float scale;            // +0x30
    float exponent;         // +0x34
    float unk_38;           // +0x38
    float unk_3C;           // +0x3C
    float unk_40;           // +0x40
    float unk_44;           // +0x44
    float unk_48;           // +0x48
    float unk_4C;           // +0x4C
    float unk_50;           // +0x50
    float unk_54;           // +0x54
    float unk_58;           // +0x58
    float unk_5C;           // +0x5C
    float unk_60;           // +0x60
    float unk_64;           // +0x64
    float unk_68;           // +0x68
    float unk_6C;           // +0x6C
    float unk_70;           // +0x70
};

struct G10_RENDER_CLUSTER
{
    int count;                      // +0x00
    int ids[64];                    // +0x04
    ENGINE_LIGHT_ITEM* items[64];   // +0x104
};

class ENGINE_LIGHT_CACHE
{
public:
    ENGINE_LIGHT_CACHE(void* context, void* cache);              // 0x415D00
    void ResetLayer(int layerSlot);                              // 0x415D40
    void RealizeNode(G10_LAYER_NODE* node, int unused, int layerSlot); // 0x415E10
    void RealizeLayer(int layerSlot, int, int);                  // 0x415FC0
    int AddLight(int layerSlot, int unused);                     // 0x416480
    int RemoveLight(int layerSlot, int slot);                    // 0x416530
    ENGINE_LIGHT_ITEM* GetLight(int layerSlot, int slot);        // 0x4166B0
    void RemoveMeshLights(int meshId);                           // 0x4166E0
    void InitLight(G10_LAYER_NODE* node, int layerSlot);         // 0x416740

    void* context;                  // +0x00
    G04_CACHE* cache;               // +0x04
    dword color;                    // +0x08
    G10_RENDER_CLUSTER clusters[64]; // +0x0C .. +0x810B
};

// ---------------------------------------------------------------------------
// Canonical owner views and shared engine globals.
// ---------------------------------------------------------------------------

// G01 SERVER object at 0x77DD28 and G02 ENGINE_SERVER method 0x421D90.

// G09 LAYER methods at 0x412590 / 0x412610.

// G01 LOG_OBJECT at 0x9A2C68, pointed to by 0x77DD24.

extern SERVER g_server;                 // 0x77DD28 (defined by G01)
extern LAYER* g_layerList[0x400];       // 0x7C55DC (defined by G01)
extern LOG_OBJECT* g_logPointer;        // 0x77DD24 (defined by G01)
extern ENGINE_CACHE g_geometryCache;    // 0x7C9388 (defined by z_entry.cpp)

// Unique light-pass work counters (0x44D6EC, 0x44D6F0).
extern int g_lightPassCounterA;
extern int g_lightPassCounterB;

inline G04_CACHE * G10_GeomCache()
{
    return reinterpret_cast<G04_CACHE *>(&g_geometryCache);
}

inline EngineGeometry * G10_Geometry()
{
    return reinterpret_cast<EngineGeometry *>(&g_geometryCache);
}

inline ENGINE_SERVER * G10_Server()
{
    return reinterpret_cast<ENGINE_SERVER *>(&g_server);
}

inline LAYER * G10_Layer(ENGINE_LAYER * layer)
{
    return reinterpret_cast<LAYER *>(layer);
}

#endif
