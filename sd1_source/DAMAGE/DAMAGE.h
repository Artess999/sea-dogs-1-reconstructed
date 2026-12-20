#ifndef _DAMAGE_H_
#define _DAMAGE_H_

#include <windows.h>
#include <stdlib.h>
#include "d_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "log.h"

// One vertex of the triangle mesh the stain is painted on (0x28 bytes).

// One output vertex of the stain geometry (0x28 bytes).
struct TSET_VERTEX
{
    float x;       // +0x00
    float y;       // +0x04
    float z;       // +0x08
    float nx;      // +0x0C
    float ny;      // +0x10
    float nz;      // +0x14
    float u;       // +0x18
    float v;       // +0x1C
    dword color;   // +0x20
    dword color2;  // +0x24
};

// Three-float helper for the vertex-normal computation. MakeVec3 returns the
// vector by value, matching the reference copy construction.
struct DAMAGE_VEC3
{
    union
    {
        struct
        {
            float x, y, z;
        };

        float v[3];
    };

    DAMAGE_VEC3()
    {
    }

    DAMAGE_VEC3(float value)
    {
        x = value;
        y = value;
        z = value;
    }

    DAMAGE_VEC3(float xValue, float yValue, float zValue)
    {
        x = xValue;
        y = yValue;
        z = zValue;
    }

    inline DAMAGE_VEC3 &operator*=(float factor)
    {
        x *= factor;
        y *= factor;
        z *= factor;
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
    dword m_vertex0;  // +0x00
    dword m_vertex1;  // +0x04
    dword m_vertex2;  // +0x08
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
    dword m_type;             // +0x00 (2)
    TSET_VERTEX *m_vertices;  // +0x04
    DAMAGE_SET *m_sets;       // +0x08
    int m_vertexCount;        // +0x0C
    int m_stainCount;         // +0x10
    dword unk_14;             // +0x14
    dword unk_18;             // +0x18
};

// Object behind the service segment lookup: +0x04 is the id passed to the
// model lookup and +0x0C is the number of vertices in the segment.
struct DAMAGE_SEGMENT
{
    dword unk_00;       // +0x00
    dword m_modelId;    // +0x04
    dword unk_08;       // +0x08
    int m_vertexCount;  // +0x0C
};

// Object returned by SERVICE::GetLayerData; its +0x04 field is the ramp table.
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
    void *unk_00[22];  // +0x00 .. +0x57
    void(__stdcall *m_query)(DAMAGE_GEOMETRY *self, DAMAGE_QUERY *query);
};

struct DAMAGE_GEOMETRY
{
    DAMAGE_GEOMETRY_VTABLE *m_vtable;  // +0x00
};

struct DAMAGE_MODEL_OBJECT
{
    byte pad_000[0x118];          // +0x000 .. +0x117
    DAMAGE_GEOMETRY *m_geometry;  // +0x118
};

// The entity returned by v40: geometry id at +0x10, synced state at +0x134,
// screen position at +0x140/+0x148.
struct DAMAGE_ENTITY
{
    byte pad_000[0x10];   // +0x000 .. +0x00F
    long m_geometryId;    // +0x010 geometry id
    byte pad_014[0x120];  // +0x014 .. +0x133
    dword m_syncState;    // +0x134
    byte pad_138[0x08];   // +0x138 .. +0x13F
    float m_screenX;      // +0x140
    byte pad_144[0x04];   // +0x144 .. +0x147
    float m_screenY;      // +0x148
};

// The viewport object returned by v75: screen position at +0x18/+0x20.
struct DAMAGE_VIEW
{
    byte pad_000[0x18];  // +0x00 .. +0x17
    float m_screenX;     // +0x18
    byte pad_01C[0x04];  // +0x1C .. +0x1F
    float m_screenY;     // +0x20
};

// The owner entity at +0x50 carries the 16 synced stain states at +0x780.
struct DAMAGE_OWNER
{
    byte pad_000[0x780];  // +0x000 .. +0x77F
    dword m_states[16];  // +0x780 .. +0x7BF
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
    virtual void s00();                                                                            // +0x00
    virtual void s01();                                                                            // +0x04
    virtual void s02();                                                                            // +0x08
    virtual void s03();                                                                            // +0x0C
    virtual void s04();                                                                            // +0x10
    virtual void s05();                                                                            // +0x14
    virtual dword s06(char *name);                                                                 // +0x18
    virtual DAMAGE_MODEL_OBJECT *s07(dword id);                                                    // +0x1C
    virtual void s08();                                                                            // +0x20
    virtual void s09();                                                                            // +0x24
    virtual void s10();                                                                            // +0x28
    virtual void s11();                                                                            // +0x2C
    virtual void s12();                                                                            // +0x30
    virtual void s13(void *data);                                                                  // +0x34
    virtual void s14();                                                                            // +0x38
    virtual void s15();                                                                            // +0x3C
    virtual void s16();                                                                            // +0x40
    virtual void s17();                                                                            // +0x44
    virtual void s18();                                                                            // +0x48
    virtual void s19();                                                                            // +0x4C
    virtual void s20();                                                                            // +0x50
    virtual DAMAGE_SEGMENT *s21(MESH_VERTEX **vertices, word **indices, long geoID, dword index);  // +0x54
    virtual void s22();                                                                            // +0x58
    virtual void s23();                                                                            // +0x5C
    virtual void s24();                                                                            // +0x60
    virtual void s25();                                                                            // +0x64
    virtual void s26();                                                                            // +0x68
    virtual dword s27(dword mode, dword value);                                                    // +0x6C
    virtual void s28();                                                                            // +0x70
    virtual DAMAGE_RAMP *s29();                                                                    // +0x74
    virtual void s30();                                                                            // +0x78
    virtual void s31();                                                                            // +0x7C
    virtual void s32();                                                                            // +0x80
    virtual void s33();                                                                            // +0x84
    virtual void s34();                                                                            // +0x88
    virtual void s35(void *data);                                                                  // +0x8C
};

// The shared v1 entity base (0x158 bytes).
class DAMAGE_BASE : public Entity
{
public:
    DAMAGE_BASE();

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5);

    dword m_id;          // +0x004
    dword unk_08;        // +0x008
    dword m_flags;       // +0x00C
    long m_handle;       // +0x010
    dword unk_14;        // +0x014
    dword m_active;      // +0x018
    dword unk_1C;        // +0x01C
    dword m_ownerId;     // +0x020
    dword unk_24;        // +0x024
    char pad_028[0x28];  // +0x028 .. +0x04F
    DAMAGE_OWNER *m_owner;  // +0x050
    char pad_054[0x30];     // +0x054 .. +0x083
    float m_matrix[16];  // +0x084 .. +0x0C3
    char pad_0C4[0x40];  // +0x0C4 .. +0x103
    dword unk_104[3];    // +0x104 .. +0x10F
    char pad_110[0x24];  // +0x110 .. +0x133
    dword m_syncState;   // +0x134
    char pad_138[0x08];  // +0x138 .. +0x13F
    float m_value[6];    // +0x140 .. +0x157
};

// The damage/stain entity (0xB48 bytes).
class DAMAGE : public DAMAGE_BASE
{
public:
    virtual dword Init(void *api);
    virtual dword Execute(dword DeltaTime);
    virtual dword Realize(dword DeltaTime, dword vp_ind);
    virtual dword ProcessMessage(BYTE *pData);

    void SetStain(long geoID, long subObjectIndex, long targetIndex, float x, float y, float z);
    void FreeStain(UINT i);
    int FindFreeStain();
    void RestoreStain(long geoID, dword state);
    void MoveByNormal(UINT groupIndex);
    void CopyVertex(TSET_VERTEX &destination, MESH_VERTEX &source);

    static dword __fastcall CodeDamageState(int targetIndex, float tx, float ty);
    static bool __fastcall DecodeDamageState(dword data, int &targetIndex, float &tx, float &ty);

    VAPI *m_api;                  // +0x158
    DAMAGE_SERVICE *m_service;    // +0x15C
    DAMAGE_SERVICE *m_service2;   // +0x160
    DAMAGE_ENTITY *m_entity;      // +0x164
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
