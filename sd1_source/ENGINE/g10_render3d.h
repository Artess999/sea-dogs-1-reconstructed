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
struct G04_TRACK
{
    int m_count;            // +0x00
    int m_unk04;            // +0x04
    int m_frameBase;        // +0x08 (also vertex count for the light passes)
    int m_keyOffset;        // +0x0C
    float m_radius;         // +0x10
    float m_centerX;        // +0x14
    float m_centerY;        // +0x18
    float m_centerZ;        // +0x1C
    dword m_flags;          // +0x20 (bit 0x10: skip lighting)
    byte  m_pad24[0x30];    // +0x24 .. +0x53
    float m_matrix[16];     // +0x54 .. +0x93 (translation at [12..14])
    byte  m_keyData[1];     // +0x94 (variable-size data follows)
};

struct G04_ANIM_SET
{
    int m_count;            // +0x00
    int m_length;           // +0x04
    int m_unk08;            // +0x08
};

struct G04_CACHE_RECORD
{
    int m_headerCount;      // +0x00
    int m_headerMax;        // +0x04
    int m_animIndex;        // +0x08
    float m_animTime;       // +0x0C
    float m_unk10;          // +0x10
    float m_unk14;          // +0x14
    float m_unk18;          // +0x18
    float m_unk1C;          // +0x1C
    float m_unk20;          // +0x20
    float m_unk24;          // +0x24
    float m_unk28;          // +0x28
    int m_count;            // +0x2C
    G04_ANIM_SET* m_frames[4]; // +0x30 .. +0x3F
    void* m_extra;          // +0x40
    byte  m_pad44[0x13C - 0x44]; // +0x44 .. +0x13B
};

class G04_CACHE
{
public:
    void DeleteRecord(int index);                    // 0x410110
    int GetFrameCount(int index);                    // 0x410170
    G04_TRACK* GetTrack(void** outKeyBase, void** outKeyBase2,
                        int index, int subIndex);    // 0x4101B0
    int GetAnimIndex(int index);                     // 0x410220
    int SetAnimIndex(int index, int newIndex);       // 0x410250
    float GetAnimTime(int index);                    // 0x410290
    double ComputeAnimation(int index, float time);  // 0x4102C0
    float GetBounds(int index, float* outA, float* outB); // 0x410650

    G04_CACHE_RECORD m_records[0x1000]; // +0x0000
};

// G07 collision/geometry trace owner (0x404D00).
class EngineGeometry
{
public:
    double TraceModel(int model, const float* start, const float* end,
                      dword* objectIdOut, dword* groupOut, dword* triangleOut,
                      float* normalOut, char flags, const dword* idList);
};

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

class ENGINE_LAYER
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

    dword unk_0000[3];                  // +0x0000 .. +0x000B
    VAPI_DISPATCH_OBJECT m_dispatch;    // +0x000C
    dword unk_0010[11];                 // +0x0010 .. +0x003B
    G10_LAYER_GROUP_STATE m_groups[512]; // +0x003C .. +0x183B
    int m_specialActive;                // +0x183C
    int m_specialLow;                   // +0x1840
    int m_specialHigh;                  // +0x1844
    int m_maxGroup;                     // +0x1848
    byte unk_184C[0x14BC];              // +0x184C .. +0x2D07
    float m_lightScale;                 // +0x2D08
    float m_lightR;                     // +0x2D0C
    float m_lightG;                     // +0x2D10
    float m_lightB;                     // +0x2D14
    dword m_unk_2D18;                   // +0x2D18
    byte unk_2D1C[0x1004];              // +0x2D1C .. +0x3D1F
    int chainCount;                     // +0x3D20
    void* m_unk_3D24;                   // +0x3D24
    G10_LAYER_NODE** nodes;             // +0x3D28
    int nodeCount;                      // +0x3D2C
    int* idMap;                         // +0x3D30
    dword unk_3D34[2];                  // +0x3D34 .. +0x3D3B
    dword layerSlot;                    // +0x3D3C
    int fieldCount;                     // +0x3D40
    int state;                          // +0x3D44
    byte unk_3D48[0x4004];              // +0x3D48 .. +0x7D4B
    int chain[0x400];                   // +0x7D4C .. +0x8D4B
    byte unk_8D4C[0x304C];              // +0x8D4C .. +0xBD97
    byte flagsBD98;                     // +0xBD98
    byte unk_BD99[7];                   // +0xBD99 .. +0xBD9F
    dword unk_BDA0;                     // +0xBDA0
    int currentId;                      // +0xBDAC
    dword unk_BDB0;                     // +0xBDB0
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
class SERVER
{
public:
    byte m_unk_0000[0x478B4];
    LAYER *m_layerPtrs[0x400];
};

class ENGINE_SERVER
{
public:
    int GetCoreIndex(int handle);   // 0x421D90 (G02)
};

// G09 LAYER methods at 0x412590 / 0x412610.
class LAYER
{
public:
    int GetHandleSlot(int handle);          // 0x412590
    int DeleteEntity(int handle, int flag); // 0x412610
};

// G01 LOG_OBJECT at 0x9A2C68, pointed to by 0x77DD24.
class LOG_OBJECT
{
public:
    virtual ~LOG_OBJECT();
    virtual void v01(const char* text);     // vtable slot 1 (0x4267C0)
};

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
