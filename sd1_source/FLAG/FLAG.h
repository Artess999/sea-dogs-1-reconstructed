#ifndef _FLAG_H_
#define _FLAG_H_

#include <windows.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// FLAG.dll: cloth flag entity. The object is 0x1B0 bytes: the shared 0x158
// entity base (render parameters, matrix and 6 values), then the flag mesh,
// wave and wind state.

// Four-double homogeneous vector (x, y, z, w). w is 1 for points and 0 for
// directions; the constructor helpers below are emitted out of line.
struct FLAG_VEC4
{
    double x;               // +0x00
    double y;               // +0x08
    double z;               // +0x10
    double w;               // +0x18

    FLAG_VEC4() {}
    FLAG_VEC4(double dx, double dy, double dz, double dw);
    FLAG_VEC4(const FLAG_VEC4 &other);
    FLAG_VEC4 &operator=(const FLAG_VEC4 &other);
};

// Point (w = 1) and direction (w = 0) constructors.
struct FLAG_POINT : FLAG_VEC4
{
    FLAG_POINT(double dx, double dy, double dz);
};

struct FLAG_DIRECTION : FLAG_VEC4
{
    FLAG_DIRECTION(double dx, double dy, double dz);
};

// out = a + b, w = 1.
FLAG_VEC4 &__fastcall FLAG_AddVectors(FLAG_VEC4 &out, const FLAG_VEC4 &a,
                                      const FLAG_VEC4 &b);

// Inline vector helpers. Returning by value goes through the out-of-line copy
// constructor/operator= (folded to one body by the linker), producing the
// same construct/copy/assign sequence as the reference.
inline FLAG_VEC4 FLAG_ScaleVec(const FLAG_VEC4 & v, double s, double w)
{
    return FLAG_VEC4(v.x * s, v.y * s, v.z * s, w);
}

inline FLAG_VEC4 FLAG_AddVec(const FLAG_VEC4 & a, const FLAG_VEC4 & b,
                             double w)
{
    return FLAG_VEC4(a.x + b.x, a.y + b.y, a.z + b.z, w);
}

inline FLAG_VEC4 FLAG_SubVec(const FLAG_VEC4 & a, const FLAG_VEC4 & b,
                             double w)
{
    return FLAG_VEC4(a.x - b.x, a.y - b.y, a.z - b.z, w);
}

inline FLAG_VEC4 FLAG_NegVec(const FLAG_VEC4 & v)
{
    return FLAG_VEC4(-v.x, -v.y, -v.z, 0.0);
}

inline FLAG_VEC4 FLAG_CrossVec(const FLAG_VEC4 & a, const FLAG_VEC4 & b)
{
    return FLAG_VEC4(a.y * b.z - a.z * b.y,
                     a.z * b.x - a.x * b.z,
                     a.x * b.y - a.y * b.x, 0.0);
}

inline FLAG_POINT FLAG_PointSum(const FLAG_VEC4 & a, const FLAG_VEC4 & b)
{
    return FLAG_POINT(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline FLAG_DIRECTION FLAG_DirScale(const FLAG_VEC4 & v, double s)
{
    return FLAG_DIRECTION(v.x * s, v.y * s, v.z * s);
}

inline FLAG_DIRECTION FLAG_DirCross(const FLAG_VEC4 & a, const FLAG_VEC4 & b)
{
    return FLAG_DIRECTION(a.y * b.z - a.z * b.y,
                          a.z * b.x - a.x * b.z,
                          a.x * b.y - a.y * b.x);
}

inline FLAG_DIRECTION FLAG_DirNeg(const FLAG_VEC4 & v)
{
    return FLAG_DIRECTION(-v.x, -v.y, -v.z);
}

struct FLAG_VEC3
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
};

#pragma pack(push, 1)
struct FLAG_PACKED_MESSAGE
{
    MESSAGE_HEAD head;      // +0x00 .. +0x0F
    byte command;           // +0x10
};
struct FLAG_PACKED_WORD
{
    MESSAGE_HEAD head;      // +0x00 .. +0x0F
    byte command;           // +0x10
    word value;             // +0x11
};
struct FLAG_PACKED_DWORD
{
    MESSAGE_HEAD head;      // +0x00 .. +0x0F
    byte command;           // +0x10
    union
    {
        dword bits;         // +0x11
        float value;        // +0x11
    };
};
#pragma pack(pop)

// Entity fetched by VAPI::v40(unk_20) for the 'Z' message.
struct FLAG_SHIP
{
    byte  pad_000[0x120];   // +0x00 .. +0x11F
    float m_120;            // +0x120
};

extern float g_waveBase;

// The coordinator entity reached through VAPI::v42("coordinator") / v40.
class FLAG_COORD
{
public:
    virtual void c00();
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
    virtual float GetFloat(int index);              // +0x2C
    virtual dword SetFloat(int index, float value); // +0x30
    virtual int GetInt(int index);                  // +0x34
    virtual dword SetInt(int index, dword value);   // +0x38
    virtual dword GetVec3(int index, FLAG_VEC3 * out); // +0x3C
    virtual dword SetVec3(int index, const FLAG_VEC3 * in); // +0x40
};

// Camera/view record returned by VAPI::v75(VAPI::v73(index)).
struct FLAG_VIEW
{
    byte      pad_000[0x18]; // +0x00 .. +0x17
    FLAG_VEC3 pos;           // +0x18 .. +0x20
    byte      pad_024[0x20]; // +0x24 .. +0x43
    float     m_44;          // +0x44
    byte      pad_048[0x0C]; // +0x48 .. +0x53
    int       m_54;          // +0x54
};

// One cloth vertex (0x28 bytes): x/y/z, fixed basis fields, uv, colour.
struct FLAG_VERTEX
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
    float m_0C;             // +0x0C (1.0)
    float m_10;             // +0x10 (0.0)
    float m_14;             // +0x14 (0.0)
    float u;                // +0x18
    float v;                // +0x1C
    dword color;            // +0x20
    dword m_24;             // +0x24 (0)
};

// One cloth triangle (0x10 bytes).
struct FLAG_FACE
{
    dword i0;               // +0x00
    dword i1;               // +0x04
    dword i2;               // +0x08
    dword color;            // +0x0C
};

// Mesh container pointed to by the base +0x10 slot (0x1C bytes).
struct FLAG_MESH
{
    dword      m_00;        // +0x00 (0)
    FLAG_VERTEX *vertices;  // +0x04
    FLAG_FACE *faces;       // +0x08
    int        vertexCount; // +0x0C
    int        faceCount;   // +0x10
    dword      m_14;        // +0x14 (0)
    dword      m_18;        // +0x18 (-1)
};

// The shared 0x158 entity base with SetValue/Set6 virtuals.
class FLAG_BASE : public Entity
{
public:
    FLAG_BASE();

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
    union
    {
        long m_handle;          // +0x010 (base ctor initialises to -1)
        FLAG_MESH *m_mesh;      // +0x010 (FLAG::Init installs the mesh)
    };
    dword m_14;                 // +0x014
    dword m_18;                 // +0x018
    byte  pad_01C[0x04];        // +0x01C .. +0x01F
    dword unk_20;               // +0x020 (entity id for the Z message)
    byte  pad_024[0x60];        // +0x024 .. +0x083
    float m_matrix[16];         // +0x084 .. +0x0C3
    byte  pad_0C4[0x40];        // +0x0C4 .. +0x103
    float m_104[3];             // +0x104 .. +0x10F (m_104[1] is the base angle)
    float m_110[3];             // +0x110 .. +0x11B
    float m_11C[3];             // +0x11C .. +0x127
    float m_128[3];             // +0x128 .. +0x133
    float m_134;                // +0x134
    dword m_138;                // +0x138
    dword m_13C;                // +0x13C
    float m_value[6];           // +0x140 .. +0x157
};

class FLAG : public FLAG_BASE
{
public:
    virtual ~FLAG()
    {
        FLAG_MESH *mesh = m_mesh;
        if (mesh)
        {
            delete mesh->faces;
            delete mesh->vertices;
            delete mesh;
            m_mesh = 0;
        }
    }

    virtual dword Init(void * api);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    void RebuildMesh();
    int Render(dword timeAccum, dword viewIndex);
    void UpdateWave(dword delta);

    SERVICE *m_service;         // +0x158 context 2 service (rendering)
    FLAG_COORD *m_coordinator;  // +0x15C coordinator entity
    int   m_lastCoord;          // +0x160 last coordinator GetInt(1)
    byte  m_ready;              // +0x164 timer expired / LOD enabled
    byte  pad_165[3];           // +0x165 .. +0x167
    int   m_timer;              // +0x168 100-frame warm-up countdown
    dword m_timeAccum;          // +0x16C accumulated delta (f4)
    int   m_countdown;          // +0x170 state-2 skip countdown
    int   m_174;                // +0x174 (-1 after Init, cleared by Render)
    dword m_segments;           // +0x178 segments (10 / 30)
    float m_17C;                // +0x17C width (0.02 / 0.006)
    float m_180;                // +0x180 length (0.05 / 0.15)
    dword m_184;                // +0x184 phase accumulator
    dword m_188;                // +0x188 wave timer
    float m_angleOffset;        // +0x18C coordinator angle offset
    int   m_190;                // +0x190 wave active flag
    float m_194;                // +0x194 wave start value
    float m_198;                // +0x198 wave target value
    float m_19C;                // +0x19C current wave value
    int   m_mode;               // +0x1A0 0 default, 1 ("O"), 2 ("Q")
    int   m_state;              // +0x1A4 LOD state (1/2/3, -1 init)
    byte  m_stopped;            // +0x1A8 stopped flag
    byte  pad_1A9[3];           // +0x1A9 .. +0x1AB
    VAPI *m_api;                // +0x1AC
};

#endif
