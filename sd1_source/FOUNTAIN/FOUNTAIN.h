#ifndef _FOUNTAIN_H_
#define _FOUNTAIN_H_

#include <string.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Type 0x0E payload (message +0x10): the two fountain spawn coordinates.
struct FOUNTAIN_MESSAGE_0E
{
    float x;                // +0x00 (= message +0x10)
    float z;                // +0x04 (= message +0x14)
};

// FOUNTAIN.dll: a sea fountain particle emitter. One entity (0xE0 bytes)
// spawns 44-byte particle records on message type 0x0E and draws them as
// two textured meshes (8 splash triangles + 8 fan triangles) through a
// module-global geometry object.

struct FOUNTAIN_VEC3
{
    union
    {
        struct { float x; float y; float z; };
        float f[3];
        dword bits[3];
    };
};

// The coordinator entity interface, as reached through VAPI v42/v40:
// +0x2C GetFloat(index), +0x34 GetInt(index), +0x3C GetVec3(index, out).
class FOUNTAIN_COORD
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
    virtual void c12();
    virtual int GetInt(int index);                  // +0x34
    virtual void c14();
    virtual void GetVec3(int index, FOUNTAIN_VEC3 * out); // +0x3C
};

// The "sea" interface, as reached through VAPI v42/v40: +0x2C returns the
// water height at (x, y).
class FOUNTAIN_SEA
{
public:
    virtual void s00();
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
    virtual float GetHeight(float x, float y);      // +0x2C
};

// One particle record in the pool (44 bytes).
struct FOUNTAIN_PARTICLE
{
    byte  active;       // +0x00
    char  pad[3];       // +0x01
    float x;            // +0x04
    float y;            // +0x08
    dword color;        // +0x0C packed 0x00RRGGBB
    int   type;         // +0x10 0..2
    float age;          // +0x14 0..1
    float field18;      // +0x18 coordinator float 3 (speed/scale)
    float field1C;      // +0x1C coordinator int 0 / 255 (fade cap)
    union
    {
        struct
        {
            float r;    // +0x20
            float g;    // +0x24
            float b;    // +0x28
        };
        FOUNTAIN_VEC3 colour; // +0x20 .. +0x2B
    };

    void Setup(float px, float py, int ptype, FOUNTAIN_COORD * coord);
    void Update(float delta, float camX, float camZ);
    float AgeClamped();
};

// One mesh vertex (40 bytes).
struct FOUNTAIN_VERTEX
{
    float x;            // +0x00
    float y;            // +0x04
    float z;            // +0x08
    float pad0;         // +0x0C
    float pad1;         // +0x10
    float pad2;         // +0x14
    float u;            // +0x18
    float v;            // +0x1C
    dword color;        // +0x20
    dword color2;       // +0x24
};

// One triangle index record (16 bytes).
struct FOUNTAIN_TRI
{
    dword i0;           // +0x00
    dword i1;           // +0x04
    dword i2;           // +0x08
    dword texture;      // +0x0C
};

// One texture group descriptor (40 bytes): the count/name/handle arrays
// are sized for four variants of one atlas, frames is the frame count.
struct FOUNTAIN_TEXGROUP
{
    char  count;        // +0x00
    char  pad0[3];      // +0x01
    int   frames;       // +0x04
    char *names[4];     // +0x08
    dword handles[4];   // +0x18
};

// The module-global geometry object (0x8EC bytes).
class FOUNTAIN_MESH
{
public:
    FOUNTAIN_MESH();
    ~FOUNTAIN_MESH();

    void LoadTextures(SERVICE * renderer);
    int RandType();
    void Render(FOUNTAIN_PARTICLE * particle, FOUNTAIN_SEA * sea);
    void Submit(SERVICE * renderer);

    dword m_00;                     // +0x000
    FOUNTAIN_VERTEX * m_verts;      // +0x004 points at m_work
    FOUNTAIN_TRI * m_pTris;         // +0x008 points at m_tri
    int m_vertCount;                // +0x00C 25
    int m_triCount;                 // +0x010 16
    dword m_14;                     // +0x014
    dword m_18;                     // +0x018
    FOUNTAIN_TRI m_tri[16];         // +0x01C .. +0x11B
    FOUNTAIN_VERTEX m_template[25]; // +0x11C .. +0x503
    FOUNTAIN_VERTEX m_work[25];     // +0x504 .. +0x8EB
};

class FOUNTAIN : public Entity
{
public:
    FOUNTAIN()
    {
        m_particles = 0;
        m_count = 64;
        m_particles = new FOUNTAIN_PARTICLE[64];
        memset(m_particles, 0, sizeof(FOUNTAIN_PARTICLE) * m_count);
    }

    virtual ~FOUNTAIN()
    {
        if (m_particles)
            delete[] m_particles;
    }

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword delta, dword viewIndex);
    virtual dword ProcessMessage(MESSAGE * message);

    void Spawn(float x, float y);

    dword m_04;                     // +0x004
    dword m_08;                     // +0x008
    dword m_0C;                     // +0x00C
    char  m_pad10[0x74];            // +0x010 .. +0x083
    VAPI * m_api;                   // +0x084
    SERVICE * m_service3;           // +0x088 context 3
    SERVICE * m_renderer;           // +0x08C context 2
    FOUNTAIN_COORD * m_coord;       // +0x090
    FOUNTAIN_SEA * m_sea;           // +0x094
    FOUNTAIN_PARTICLE * m_particles; // +0x098
    int m_count;                    // +0x09C
    float m_matrix[16];             // +0x0A0 .. +0x0DF
};

extern FOUNTAIN_TEXGROUP g_tex1[3];
extern FOUNTAIN_TEXGROUP g_tex2[3];

#endif
