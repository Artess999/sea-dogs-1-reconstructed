#ifndef _FOUNTAIN_H_
#define _FOUNTAIN_H_

#include <windows.h>
#include <string.h>
#include "d_types.h"
#include "vec3.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "engine_views.h"

// Typed cursor over the 0x0E payload starting at message->reserved.
union FOUNTAIN_MESSAGE_CURSOR
{
    dword *words;
    float *floats;
};

// FOUNTAIN.dll: a sea fountain particle emitter. One entity (0xE0 bytes)
// spawns 44-byte particle records on message type 0x0E and draws them as
// two textured meshes (8 splash triangles + 8 fan triangles) through a
// module-global geometry object.
// One particle record in the pool (44 bytes).
struct FOUNTAIN_PARTICLE
{
    byte active;       // +0x00
    char pad_01[3];    // +0x01
    float x;           // +0x04
    float y;           // +0x08
    dword color;       // +0x0C packed 0x00RRGGBB
    int type;          // +0x10 0..2
    float age;         // +0x14 0..1
    float speedScale;  // +0x18 coordinator float 3 (speed/scale)
    float fadeCap;     // +0x1C coordinator int 0 / 255 (fade cap)

    union
    {
        struct
        {
            float r;  // +0x20
            float g;  // +0x24
            float b;  // +0x28
        };

        VEC3_UNION colour;  // +0x20 .. +0x2B
    };

    void Setup(float positionX, float positionY, int particleType, COORDINATOR_API *coordinator);
    void Update(float delta, float camX, float camZ);
    float AgeClamped();
};

// One mesh vertex (40 bytes).
struct FOUNTAIN_VERTEX
{
    float x;       // +0x00
    float y;       // +0x04
    float z;       // +0x08
    float pad_0C;  // +0x0C
    float pad_10;  // +0x10
    float pad_14;  // +0x14
    float u;       // +0x18
    float v;       // +0x1C
    dword color;   // +0x20
    dword color2;  // +0x24
};

// One triangle index record (16 bytes).
struct FOUNTAIN_TRI
{
    dword vertex0;  // +0x00
    dword vertex1;  // +0x04
    dword vertex2;  // +0x08
    dword texture;  // +0x0C
};

// One texture group descriptor (40 bytes): the count/name/handle arrays
// are sized for four variants of one atlas, frames is the frame count.
struct FOUNTAIN_TEXGROUP
{
    char variantCount;  // +0x00
    char pad_01[3];     // +0x01
    int frames;         // +0x04
    char *names[4];     // +0x08
    dword handles[4];   // +0x18
};

// The module-global geometry object (0x8EC bytes).
class FOUNTAIN_MESH
{
public:
    FOUNTAIN_MESH();
    ~FOUNTAIN_MESH();

    void LoadTextures(SERVICE *renderer);
    int RandType();
    void Render(FOUNTAIN_PARTICLE *particle, SEA_API *sea);
    void Submit(SERVICE *renderer);

    dword unk_00;                    // +0x000
    FOUNTAIN_VERTEX *m_verts;        // +0x004 points at m_work
    FOUNTAIN_TRI *m_pTris;           // +0x008 points at m_tri
    int m_vertCount;                 // +0x00C 25
    int m_triCount;                  // +0x010 16
    dword unk_14;                    // +0x014
    dword unk_18;                    // +0x018
    FOUNTAIN_TRI m_tri[16];          // +0x01C .. +0x11B
    FOUNTAIN_VERTEX m_template[25];  // +0x11C .. +0x503
    FOUNTAIN_VERTEX m_work[25];      // +0x504 .. +0x8EB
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

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta, dword viewIndex);
    virtual dword ProcessMessage(LPBYTE pData);

    void Spawn(float x, float y);

    dword unk_04;                    // +0x004
    dword unk_08;                    // +0x008
    dword m_flags;                   // +0x00C
    char pad_010[0x74];              // +0x010 .. +0x083
    VAPI *m_api;                     // +0x084
    SOUND_API *m_soundService;       // +0x088 context 3
    SERVICE *m_renderer;             // +0x08C context 2
    COORDINATOR_API *m_coordinator;  // +0x090
    SEA_API *m_sea;                  // +0x094
    FOUNTAIN_PARTICLE *m_particles;  // +0x098
    int m_count;                     // +0x09C
    float m_matrix[16];              // +0x0A0 .. +0x0DF
};

extern FOUNTAIN_TEXGROUP g_tex1[3];
extern FOUNTAIN_TEXGROUP g_tex2[3];

#endif
