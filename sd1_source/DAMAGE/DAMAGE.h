#ifndef _DAMAGE_H_
#define _DAMAGE_H_

#include <windows.h>
#include <stdlib.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "log.h"

// One vertex of the triangle mesh the stain is painted on (0x28 bytes).
struct Vertex3DF
{
    float x;        // +0x00
    float y;        // +0x04
    float z;        // +0x08
    float u;        // +0x0C
    float v;        // +0x10
    float unk_14;   // +0x14
    float unk_18;   // +0x18
    float nx;       // +0x1C
    float ny;       // +0x20
    float nz;       // +0x24
};

// One output vertex of the stain geometry (0x28 bytes).
struct TSET_VERTEX
{
    float x;        // +0x00
    float y;        // +0x04
    float z;        // +0x08
    float nx;       // +0x0C
    float ny;       // +0x10
    float nz;       // +0x14
    float u;        // +0x18
    float v;        // +0x1C
    dword color;    // +0x20
    dword color2;   // +0x24
};

// Three-float helper for the vertex-normal computation. MakeVec3 returns the
// vector by value, matching the reference copy construction.
struct DAMAGE_VEC3
{
    union
    {
        struct { float x, y, z; };
        float v[3];
    };

    DAMAGE_VEC3() {}
    DAMAGE_VEC3(float a) { x = a; y = a; z = a; }
    DAMAGE_VEC3(float _x, float _y, float _z)
    {
        x = _x; y = _y; z = _z;
    }

    inline DAMAGE_VEC3 & operator *= (float f)
    {
        x *= f; y *= f; z *= f;
        return *this;
    }
};

static inline DAMAGE_VEC3 MakeVec3(float x, float y, float z)
{
    return DAMAGE_VEC3(x, y, z);
}

// One entry of the lookup table at +0x904: three vertex indices and the
// texture handle used for that group.
struct DAMAGE_SET
{
    dword m_v0;       // +0x00
    dword m_v1;       // +0x04
    dword m_v2;       // +0x08
    dword m_texture;  // +0x0C
};

// One active stain slot (0x14 bytes) at +0xA08.
struct DAMAGE_STAIN
{
    float m_elapsed;      // +0x00
    float m_duration;     // +0x04
    float m_invDuration;  // +0x08
    dword m_state;        // +0x0C (negative while active)
    dword m_group;        // +0x10 geometry group index
};

// The 0x1C-byte geometry descriptor at +0x168.
struct DAMAGE_RENDER_INFO
{
    dword m_type;            // +0x00 (2)
    TSET_VERTEX *m_vertices; // +0x04
    DAMAGE_SET *m_sets;      // +0x08
    int m_vertexCount;       // +0x0C
    int m_stainCount;        // +0x10
    dword unk_14;            // +0x14
    dword unk_18;            // +0x18
};

// Object behind the service segment lookup: +0x04 is the id passed to the
// model lookup and +0x0C is the number of vertices in the segment.
struct DAMAGE_SEGMENT
{
    dword unk_00;   // +0x00
    dword m_04;     // +0x04
    dword unk_08;   // +0x08
    int   m_0C;     // +0x0C
};

// Object returned by service slot 0x74; its +0x04 field is the ramp table.
struct DAMAGE_RAMP
{
    dword unk_00;   // +0x00
    byte *m_table;  // +0x04
};

// The 0x7C-byte query block passed to the model object at +0x58.
struct DAMAGE_QUERY
{
    dword m_size;      // +0x00 = 0x7C
    dword unk_04[24];  // +0x04 .. +0x63
    dword m_result;    // +0x64
    dword unk_68[5];   // +0x68 .. +0x7B
};

struct DAMAGE_GEOMETRY;

struct DAMAGE_GEOMETRY_VTABLE
{
    void * m_00[22];   // +0x00 .. +0x57
    void (__stdcall *m_58)(DAMAGE_GEOMETRY * self, DAMAGE_QUERY * query);
};

struct DAMAGE_GEOMETRY
{
    DAMAGE_GEOMETRY_VTABLE *m_vtable;  // +0x00
};

struct DAMAGE_MODEL_OBJECT
{
    byte pad0[0x118];                   // +0x000 .. +0x117
    DAMAGE_GEOMETRY *m_geometry;        // +0x118
};

// The entity returned by v40: geometry id at +0x10, synced state at +0x134,
// screen position at +0x140/+0x148.
struct DAMAGE_ENTITY
{
    byte  pad0[0x10];   // +0x000 .. +0x00F
    long  m_10;         // +0x010 geometry id
    byte  pad1[0x120];  // +0x014 .. +0x133
    dword m_134;        // +0x134
    byte  pad2[0x08];   // +0x138 .. +0x13F
    float m_140;        // +0x140
    byte  pad3[0x04];   // +0x144 .. +0x147
    float m_148;        // +0x148
};

// The viewport object returned by v75: screen position at +0x18/+0x20.
struct DAMAGE_VIEW
{
    byte  pad0[0x18];   // +0x00 .. +0x17
    float m_18;         // +0x18
    byte  pad1[0x04];   // +0x1C .. +0x1F
    float m_20;         // +0x20
};

// The owner entity at +0x50 carries the 16 synced stain states at +0x780.
struct DAMAGE_OWNER
{
    byte  pad0[0x780];      // +0x000 .. +0x77F
    dword m_states[16];     // +0x780 .. +0x7BF
};

// Typed cursor over the type 25 payload, which starts at message+0x10.
union DAMAGE_MESSAGE_CURSOR
{
    dword *words;
    float *floats;
    byte *bytes;
};

// Service interface (engine context returned by v59(v50(n))).
class DAMAGE_SERVICE
{
public:
    virtual void s00();                 // +0x00
    virtual void s01();                 // +0x04
    virtual void s02();                 // +0x08
    virtual void s03();                 // +0x0C
    virtual void s04();                 // +0x10
    virtual void s05();                 // +0x14
    virtual dword s06(char * name);     // +0x18
    virtual DAMAGE_MODEL_OBJECT * s07(dword id); // +0x1C
    virtual void s08();                 // +0x20
    virtual void s09();                 // +0x24
    virtual void s10();                 // +0x28
    virtual void s11();                 // +0x2C
    virtual void s12();                 // +0x30
    virtual void s13(void * data);      // +0x34
    virtual void s14();                 // +0x38
    virtual void s15();                 // +0x3C
    virtual void s16();                 // +0x40
    virtual void s17();                 // +0x44
    virtual void s18();                 // +0x48
    virtual void s19();                 // +0x4C
    virtual void s20();                 // +0x50
    virtual DAMAGE_SEGMENT * s21(Vertex3DF ** vertices, word ** indices,
                                 long geoID, dword index); // +0x54
    virtual void s22();                 // +0x58
    virtual void s23();                 // +0x5C
    virtual void s24();                 // +0x60
    virtual void s25();                 // +0x64
    virtual void s26();                 // +0x68
    virtual dword s27(dword a, dword b); // +0x6C
    virtual void s28();                 // +0x70
    virtual DAMAGE_RAMP * s29();        // +0x74
    virtual void s30();                 // +0x78
    virtual void s31();                 // +0x7C
    virtual void s32();                 // +0x80
    virtual void s33();                 // +0x84
    virtual void s34();                 // +0x88
    virtual void s35(void * data);      // +0x8C
};

// The engine v1 interface. Slot N sits at N*4 in the vtable; only the slots
// called here carry a signature.
class DAMAGE_API
{
public:
    virtual void v00();                 // +0x000
    virtual void v01();                 // +0x004
    virtual void v02();                 // +0x008
    virtual void v03();                 // +0x00C
    virtual void v04();                 // +0x010
    virtual void v05();                 // +0x014
    virtual void v06();                 // +0x018
    virtual void v07();                 // +0x01C
    virtual void v08();                 // +0x020
    virtual void v09();                 // +0x024
    virtual void v10();                 // +0x028
    virtual void v11();                 // +0x02C
    virtual void * v12();               // +0x030 log object
    virtual void v13();                 // +0x034
    virtual void v14();                 // +0x038
    virtual void v15();                 // +0x03C
    virtual void v16();                 // +0x040
    virtual void v17();                 // +0x044
    virtual void v18();                 // +0x048
    virtual void v19();                 // +0x04C
    virtual void v20();                 // +0x050
    virtual void v21();                 // +0x054
    virtual void v22();                 // +0x058
    virtual void v23();                 // +0x05C
    virtual void v24();                 // +0x060
    virtual void v25();                 // +0x064
    virtual void v26();                 // +0x068
    virtual void v27();                 // +0x06C
    virtual void v28();                 // +0x070
    virtual void v29();                 // +0x074
    virtual void v30();                 // +0x078
    virtual void v31();                 // +0x07C
    virtual void v32();                 // +0x080
    virtual void v33();                 // +0x084
    virtual void v34();                 // +0x088
    virtual void v35();                 // +0x08C
    virtual void v36();                 // +0x090
    virtual void v37();                 // +0x094
    virtual void v38();                 // +0x098
    virtual void v39();                 // +0x09C
    virtual void * v40(dword argument);// +0x0A0 entity lookup
    virtual void v41();                 // +0x0A4
    virtual void v42();                 // +0x0A8
    virtual void v43();                 // +0x0AC
    virtual void v44();                 // +0x0B0
    virtual void v45();                 // +0x0B4
    virtual void v46();                 // +0x0B8
    virtual void v47();                 // +0x0BC
    virtual void v48();                 // +0x0C0
    virtual void v49();                 // +0x0C4
    virtual void * v50(dword kind);     // +0x0C8 service context id
    virtual void v51();                 // +0x0CC
    virtual void v52();                 // +0x0D0
    virtual void v53();                 // +0x0D4
    virtual void v54();                 // +0x0D8
    virtual void v55();                 // +0x0DC
    virtual void v56();                 // +0x0E0
    virtual void v57();                 // +0x0E4
    virtual void v58();                 // +0x0E8
    virtual void * v59(void * source);// +0x0EC service lookup
    virtual void v60();                 // +0x0F0
    virtual void v61();                 // +0x0F4
    virtual void v62();                 // +0x0F8
    virtual void v63();                 // +0x0FC
    virtual void v64();                 // +0x100
    virtual void v65();                 // +0x104
    virtual void v66();                 // +0x108
    virtual void v67();                 // +0x10C
    virtual void v68();                 // +0x110
    virtual void v69();                 // +0x114
    virtual void v70();                 // +0x118
    virtual void v71();                 // +0x11C
    virtual void v72();                 // +0x120
    virtual void * v73(dword a);        // +0x124 viewport argument
    virtual void v74();                 // +0x128
    virtual void * v75(dword a);        // +0x12C viewport object
    virtual void v76();                 // +0x130
    virtual void v77();                 // +0x134
    virtual void v78();                 // +0x138
    virtual void v79();                 // +0x13C
    virtual void v80();                 // +0x140
    virtual void v81();                 // +0x144
    virtual void v82();                 // +0x148
    virtual void v83();                 // +0x14C
    virtual void v84();                 // +0x150
    virtual void v85();                 // +0x154
    virtual dword v86(dword a);         // +0x158 entity handle
};

// The shared v1 entity base (0x158 bytes).
class DAMAGE_BASE : public Entity
{
public:
    DAMAGE_BASE();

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
    char  pad0[0x28];           // +0x028 .. +0x04F
    DAMAGE_OWNER *m_50;         // +0x050
    char  pad1[0x30];           // +0x054 .. +0x083
    float m_matrix[16];         // +0x084 .. +0x0C3
    char  pad2[0x40];           // +0x0C4 .. +0x103
    dword m_104[3];             // +0x104 .. +0x10F
    char  pad3[0x24];           // +0x110 .. +0x133
    dword m_134;                // +0x134
    char  pad4[0x08];           // +0x138 .. +0x13F
    float m_value[6];           // +0x140 .. +0x157
};

// The damage/stain entity (0xB48 bytes).
class DAMAGE : public DAMAGE_BASE
{
public:
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword delta, dword vp_ind);
    virtual dword ProcessMessage(MESSAGE * message);

    void SetStain(long geoID, long sobj, long trg, float x, float y, float z);
    void FreeStain(UINT i);
    int  FindFreeStain();
    void RestoreStain(long geoID, dword state);
    void MoveByNormal(UINT iTrg);
    void CopyVertex(TSET_VERTEX & vd, Vertex3DF & vs);

    static dword __fastcall CodeDamageState(int trg, float tx, float ty);
    static bool __fastcall DecodeDamageState(dword data, int & trg, float & tx,
                                             float & ty);

    DAMAGE_API *m_api;            // +0x158
    DAMAGE_SERVICE *m_service;    // +0x15C
    DAMAGE_SERVICE *m_service2;   // +0x160
    DAMAGE_ENTITY *m_164;         // +0x164
    DAMAGE_RENDER_INFO m_render;  // +0x168 .. +0x183
    TSET_VERTEX m_vertices[48];   // +0x184 .. +0x903
    DAMAGE_SET m_sets[16];        // +0x904 .. +0xA03
    byte *m_colorRamp;            // +0xA04
    DAMAGE_STAIN m_stains[16];    // +0xA08 .. +0xB47
};

extern const char g_funcInit[];
extern const char g_funcProcess[];
extern const char g_funcExecute[];
extern const char g_funcRealize[];
extern const char g_funcCode[];
extern const char g_funcDecode[];
extern const char g_funcSetStain[];
extern const char g_funcFreeStain[];
extern const char g_funcFindFree[];
extern const char g_funcRestore[];
extern const char g_funcMoveByNormal[];
extern const char g_funcCopyVertex[];
extern char g_holeTf[];

#endif
