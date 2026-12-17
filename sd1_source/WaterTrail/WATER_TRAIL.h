#ifndef _WATER_TRAIL_H_
#define _WATER_TRAIL_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "log.h"

// ---- engine interfaces used by the module -------------------------------

// The engine interface object. Same slot layout as VAPI; only the slots this
// module calls carry real signatures. Slot 86 is the entity-lookup helper.
class WATER_TRAIL_API
{
public:
    virtual ~WATER_TRAIL_API();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual dword v40(dword argument);
    virtual void v41();
    virtual dword v42(char * name, char * a);
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void *v50(dword kind);
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void *v59(void * source);
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual dword v73(dword a);
    virtual void v74();
    virtual dword v75(dword a);
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual dword v86(dword id);
    virtual void v87();
    virtual void v88();
    virtual void v89();
};

// The coordinator entity returned by v40("coordinator","coordinator"): the
// three methods called here are at slots 11, 13 and 15.
class WATER_TRAIL_COORDINATOR
{
public:
    virtual ~WATER_TRAIL_COORDINATOR();
    virtual void c01();
    virtual void c02();
    virtual void c03();
    virtual void c04();
    virtual void c05();
    virtual void c06();
    virtual void c07();
    virtual void c08();
    virtual void c09();
    virtual void c10();
    virtual float GetValue(dword id);
    virtual void c12();
    virtual void SetValue(dword id);
    virtual void c14();
    virtual void GetColor(dword id, float * color);
};

// The sea entity returned by v40("sea",0): WaveHeight is at slot 11
// (vtable offset 0x2C). Its mesh description pointer is at +0x10.
class TRAIL_SEA
{
public:
    virtual ~TRAIL_SEA();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual float WaveHeight(float x, float z);

    byte pad_04[0x0C];          // +0x04 .. +0x0F
    void *m_mesh;               // +0x10
};

struct TRAIL_MESH_VERTEX
{
    float x;                    // +0x00
    float y;                    // +0x04
    float z;                    // +0x08
    byte  unk_0C[0x0C];         // +0x0C .. +0x17
    float u;                    // +0x18
    float v;                    // +0x1C
    dword diffuse;              // +0x20
    dword specular;             // +0x24
};

struct TRAIL_FACE
{
    int v0;                     // +0x00
    int v1;                     // +0x04
    int v2;                     // +0x08
    int pad;                    // +0x0C
};

struct TRAIL_SEA_MESH
{
    byte pad_00[4];             // +0x00
    TRAIL_MESH_VERTEX *vertices;// +0x04
    TRAIL_FACE *faces;          // +0x08
    byte pad_0C[4];             // +0x0C
    int faceCount;              // +0x10
};

struct TRAIL_PARTICLES_MESH
{
    byte pad_00[0x10];          // +0x00 .. +0x0F
    TRAIL_SEA_MESH *mesh;       // +0x10
};

struct TRAIL_WORLD_SYSTEM
{
    byte pad_000[0x51C];       // +0x000 .. +0x51B
    dword state;                // +0x51C
};

struct TRAIL_WORLD_ENTITY
{
    byte  pad_00[0x0C];         // +0x000 .. +0x00B
    dword flags;                // +0x00C
    byte  pad_10[0x40];         // +0x010 .. +0x04F
    void *system;               // +0x050
    byte  pad_54[0x30];         // +0x054 .. +0x083
    float matrix[16];           // +0x084 .. +0x0C3
    byte  pad_C4[0x54];         // +0x0C4 .. +0x117
    float f118;                 // +0x118
    float f11C;                 // +0x11C
    float f120;                 // +0x120
    float f124;                 // +0x124
    byte  pad_128[0x18];        // +0x128 .. +0x13F
    float x;                    // +0x140
    float pad_144;              // +0x144
    float z;                    // +0x148
    float pad_14C;              // +0x14C
    float angle;                // +0x150
    byte  pad_154[0x48];        // +0x154 .. +0x19B
    float speed;                // +0x19C
};

struct TRAIL_VIEW
{
    byte  pad_00[0x18];         // +0x000 .. +0x017
    float x;                    // +0x018
    byte  pad_1C[0x04];         // +0x01C .. +0x01F
    float z;                    // +0x020
    byte  pad_24[0x20];         // +0x024 .. +0x043
    float f44;                  // +0x044
    byte  pad_48[0x0C];         // +0x048 .. +0x053
    int   i54;                  // +0x054
};

// ---- object layouts ------------------------------------------------------

class TRAIL_CORE_VERTEX
{
public:
    dword m_00;                 // +0x00
    float x;                    // +0x04
    float y;                    // +0x08
    float z;                    // +0x0C
    float m_10;                 // +0x10
    float m_14;                 // +0x14
    dword diffuse;              // +0x18
    dword m_1C;                 // +0x1C
};

class TRAIL_CLIP_VERTEX
{
public:
    float x;                    // +0x00
    float y;                    // +0x04
    float z;                    // +0x08
    float dist;                 // +0x0C
    byte  flag;                 // +0x10
    byte  pad[3];               // +0x11 .. +0x13

    void CopyXYZ(const TRAIL_CLIP_VERTEX & src);
};

struct TRAIL_LINE
{
    float nx;                   // +0x00
    float nz;                   // +0x04
    float d;                    // +0x08

    float Eval(const TRAIL_CLIP_VERTEX & v) const;
    float Eval(float x, float z) const;
};

struct TRAIL_TRIANGLE_RECORD
{
    TRAIL_MESH_VERTEX v[3];     // +0x00 .. +0x77
};

struct TRAIL_INDEX
{
    dword i0;                   // +0x00
    dword i1;                   // +0x04
    dword i2;                   // +0x08
    dword texture;              // +0x0C
};

struct TRAIL_RENDER_DESC
{
    dword m_00;                 // +0x00
    TRAIL_MESH_VERTEX *vertices;// +0x04
    TRAIL_INDEX *indices;       // +0x08
    dword m_0C;                 // +0x0C
    dword m_10;                 // +0x10
    dword m_14;                 // +0x14
    dword m_18;                 // +0x18
    dword m_candidateCount;     // +0x1C
    float matrix[16];           // +0x20 .. +0x5F
};

class WATER_TRAIL;
class TRAIL_POINT;
class TRAIL_PARTICLE;

class TRAIL_POINT
{
public:
    TRAIL_POINT();
    virtual ~TRAIL_POINT();

    int  Reset(int slot, float x, float z, float power, float sinv,
               float cosv, float size, float pAx, float pAz);
    void Update(float delta);
    void Append(TRAIL_CORE_VERTEX * buffer, int * count, float alpha,
                float * color);

    float x;                    // +0x04
    float y;                    // +0x08
    float z;                    // +0x0C
    float vx;                   // +0x10
    float vz;                   // +0x14
    float life;                 // +0x18
    float age;                  // +0x1C
    float invLife;              // +0x20
    float m_24;                 // +0x24
    float m_28;                 // +0x28
    float m_2C;                 // +0x2C
    float m_30;                 // +0x30
    float m_34;                 // +0x34
    float m_38;                 // +0x38
    byte  active;               // +0x3C
    byte  m_3D;                 // +0x3D
    byte  pad_3E[2];            // +0x3E .. +0x3F
};

class WATER_TRAIL_CORE
{
public:
    WATER_TRAIL_CORE();
    virtual ~WATER_TRAIL_CORE();

    void Update(dword delta, float * pA, float * pB, float sinv,
                float cosv, float power);
    int  Spawn(int trailIndex, float x, float z, float power, float sinv,
               float cosv, float size, float pAx, float pAz);
    void Render(SERVICE * renderer, float alpha, float * color);
    void SetField34(float value);
    void SetField28(float value);

    dword m_counts[64];         // +0x004 .. +0x103
    TRAIL_POINT m_points[128];  // +0x104 .. +0x2103
    TRAIL_CORE_VERTEX m_vertices[256]; // +0x2104 .. +0x4103
    dword m_4104;               // +0x4104
    float m_4108;               // +0x4108
    byte  m_410C;               // +0x410C
    byte  pad_410D[3];          // +0x410D .. +0x410F
    float m_4110;               // +0x4110
    float m_4114;               // +0x4114
    dword m_4118;               // +0x4118
};

class TRAIL_PARTICLE
{
public:
    TRAIL_PARTICLE();
    virtual ~TRAIL_PARTICLE();

    void Update(int delta);
    void Render(SERVICE * renderer, float alpha, float * color);

    float x;                    // +0x04
    float z;                    // +0x08
    float dirSin;               // +0x0C
    float dirCos;               // +0x10
    float m_14;                 // +0x14
    float x1;                   // +0x18
    float z1;                   // +0x1C
    float x2;                   // +0x20
    float z2;                   // +0x24
    float m_28;                 // +0x28
    float m_2C;                 // +0x2C
    int   age;                  // +0x30
    float life;                 // +0x34
    float m_38;                 // +0x38
    float m_3C;                 // +0x3C
    float m_40;                 // +0x40
    float m_44;                 // +0x44
    TRAIL_PARTICLE *next;       // +0x48
    TRAIL_PARTICLE *prev;       // +0x4C
};

class WATER_TRAIL_BASE : public Entity
{
public:
    WATER_TRAIL_BASE();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5);

    dword m_id;                 // +0x004
    dword m_08;                 // +0x008
    dword m_flags;              // +0x00C
    long  m_handle;             // +0x010
    dword m_14;                 // +0x014
    dword m_18;                 // +0x018
    dword m_1C;                 // +0x01C
    dword m_20;                 // +0x020
    dword m_24;                 // +0x024
    dword m_28;                 // +0x028
    byte  pad_2C[0x08];         // +0x02C .. +0x033
    dword m_34;                 // +0x034
    byte  pad_38[0x08];         // +0x038 .. +0x03F
    dword m_40;                 // +0x040
    byte  pad_44[0x0C];         // +0x044 .. +0x04F
    void *m_50;                 // +0x050
    byte  pad_54[0x30];         // +0x054 .. +0x083
    float m_matrix[16];         // +0x084 .. +0x0C3
    byte  pad_C4[0x40];         // +0x0C4 .. +0x103
    dword m_104[3];             // +0x104 .. +0x10F
    byte  pad_110[0x24];        // +0x110 .. +0x133
    float m_134;                // +0x134
    byte  pad_138[0x08];        // +0x138 .. +0x13F
    float m_value[6];           // +0x140 .. +0x157
};

class WATER_TRAIL : public WATER_TRAIL_BASE
{
public:
    virtual ~WATER_TRAIL() {}

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    void  UpdateTrail(dword delta);
    void  ResetTrail();

    WATER_TRAIL_API *m_api;         // +0x158
    SERVICE *m_service2;            // +0x15C
    WATER_TRAIL_COORDINATOR *m_service3; // +0x160
    WATER_TRAIL_CORE m_core;        // +0x164 .. +0x427F
    TRAIL_PARTICLE m_particles[32]; // +0x4280 .. +0x4C7F
    TRAIL_WORLD_ENTITY *m_4C80;     // +0x4C80
    TRAIL_WORLD_ENTITY *m_4C84;     // +0x4C84
    dword m_4C88;                   // +0x4C88
    dword m_4C8C;                   // +0x4C8C
    dword m_4C90;                   // +0x4C90
    float m_4C94;                   // +0x4C94
    float m_4C98;                   // +0x4C98
    float m_4C9C;                   // +0x4C9C
    float m_4CA0;                   // +0x4CA0
    byte  m_4CA4;                   // +0x4CA4
    byte  pad_4CA5[3];              // +0x4CA5 .. +0x4CA7
    float m_4CA8;                   // +0x4CA8
    float m_4CAC;                   // +0x4CAC
    float m_4CB0;                   // +0x4CB0
    float m_4CB4;                   // +0x4CB4
    float m_4CB8;                   // +0x4CB8
    float m_4CBC;                   // +0x4CBC
    dword m_4CC0;                   // +0x4CC0
    float m_4CC4;                   // +0x4CC4
    float m_4CC8;                   // +0x4CC8

    WATER_TRAIL()
    {
        m_4C80 = 0;
        m_4C84 = 0;
        m_4C88 = 0;
        m_4C9C = 0.0f;
        m_4CA4 = 0;
        m_4CA0 = 1.0f;
        m_4CC4 = 1.0f;
        m_4CC8 = 1.0f;
        m_4C8C = 100;
        m_4CC0 = 200;
    }
};

// ---- module data ---------------------------------------------------------

extern int g_frothTexture;
extern char g_frothTextureName[];
extern int g_trailTexture;
extern TRAIL_CLIP_VERTEX *g_polyCur;
extern TRAIL_CLIP_VERTEX *g_polyOut;
extern char g_trailTextureName[];
extern char g_coordinatorType[];
extern char g_coordinatorClass[];
extern char g_seaName[];

extern TRAIL_SEA *g_sea;
extern dword g_bb24;
extern TRAIL_LINE g_lineB;
extern dword g_polyCount;
extern TRAIL_TRIANGLE_RECORD g_renderTriangles[2048];
extern TRAIL_LINE g_edge2Line;
extern dword g_47B44;
extern TRAIL_INDEX g_indices[2048];
extern TRAIL_LINE g_edge1Line;
extern int g_candidates[8096];
extern float g_579D4;
extern float g_579D8;
extern dword g_579DC;
extern float g_579E0;
extern dword g_579E4;
extern TRAIL_CLIP_VERTEX g_polyBufferA[16];
extern TRAIL_CLIP_VERTEX g_polyBufferB[16];
extern float g_centerX;
extern float g_centerZ;
extern TRAIL_LINE g_lineA;
extern dword g_57C7C;
extern TRAIL_RENDER_DESC g_renderDesc;
extern TRAIL_SEA *g_seaObject;
extern float *g_colorPtr;
extern byte g_dead_57CE8[0x204];
extern byte g_dropCandidate;

// ---- helpers -------------------------------------------------------------

void __fastcall IntersectClipVertices(const TRAIL_CLIP_VERTEX * a,
                                      const TRAIL_CLIP_VERTEX * b,
                                      TRAIL_CLIP_VERTEX * out);
void __fastcall ProjectVertexD10(const TRAIL_MESH_VERTEX * vertex,
                                 float * outAx, float * outAz,
                                 float * outBx, float * outBz,
                                 const TRAIL_LINE * lineA,
                                 const TRAIL_LINE * lineB);
void __fastcall ProjectVertexE00(TRAIL_MESH_VERTEX * vertex,
                                 TRAIL_PARTICLE * ref,
                                 TRAIL_PARTICLE * unused);
void __fastcall FinishVertexFA0(TRAIL_MESH_VERTEX * vertex,
                                TRAIL_PARTICLE * a, TRAIL_PARTICLE * b);
byte __fastcall ClipPolygon(TRAIL_LINE * line);
int __fastcall BuildStrip(TRAIL_PARTICLE * a1, TRAIL_PARTICLE * a2,
                          TRAIL_MESH_VERTEX * vertices, TRAIL_FACE * faces,
                          float heightOffset);

#endif
