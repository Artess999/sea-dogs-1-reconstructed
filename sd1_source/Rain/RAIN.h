#ifndef _RAIN_H_
#define _RAIN_H_

#include "d_types.h"
#include "engine_views.h"
#include "sea_entity.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

// Rain.dll: falling rain drops with a splash ring on the sea surface.
// The object is 0x60D4 bytes: the standard 0x158 entity base, the two texture
// handles, the drop and splash pools, and the view/service pointers.
struct RAIN_SPLASH
{
    CVECTOR pos;  // +0x00
    dword timer;  // +0x0C
};

// One billboard vertex submitted through the mesh descriptor.
struct RAIN_VERTEX
{
    CVECTOR pos;   // +0x00 .. +0x08
    float pad0;    // +0x0C
    float pad1;    // +0x10
    float pad2;    // +0x14
    float u;       // +0x18
    float v;       // +0x1C
    dword color;   // +0x20 (0x00555555)
    dword color2;  // +0x24 (0xFF000000)
};

// One indexed triangle of the drop mesh.
struct RAIN_TRI
{
    dword vertex0;  // +0x00
    dword vertex1;  // +0x04
    dword vertex2;  // +0x08
    long texture;   // +0x0C
};

// Descriptor passed to SERVICE::DrawMesh.
struct RAIN_MESH
{
    dword m_flags;            // +0x00
    RAIN_VERTEX *m_vertices;  // +0x04
    RAIN_TRI *m_triangles;    // +0x08
    int m_vertexCount;        // +0x0C
    int m_triangleCount;      // +0x10
    dword unk_14;             // +0x14
    dword unk_18;             // +0x18
};

// The "sea" interface reached through VAPI v40(v42("sea", 0)): slot 0x2C
// returns the water height at (x, z).

// View/camera descriptor returned by VAPI v75(0): camera position at +0x18.
struct RAIN_VIEW
{
    char pad[0x18];  // +0x00 .. +0x17
    CVECTOR pos;     // +0x18 .. +0x23
};

// The 0x158 base prefix shared with the other effect entities.

class RAIN : public GAME_ENTITY
{
public:
    RAIN()
    {
        m_dropCount = 0;
        m_splashCount = 0;
        unk_60C0 = 1.0f;
        m_handle = -1;
    }

    virtual ~RAIN()
    {
        if (m_handle != -1)
            m_sound->ControlSound((dword)m_handle, 0);
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);

    void DrawDrops();

    long m_dropTexture;            // +0x158 (cloud.tf)
    long m_splashTexture;          // +0x15C (spl_rain.tf)
    CVECTOR m_drops[700];          // +0x160 .. +0x222F
    int m_dropCount;               // +0x2230
    RAIN_SPLASH m_splashes[1000];  // +0x2234 .. +0x60B3
    int m_splashCount;             // +0x60B4
    RAIN_VIEW *m_view;             // +0x60B8
    long m_handle;                 // +0x60BC (sound handle, ctor -1)
    float unk_60C0;                // +0x60C0 (ctor 1.0f)
    SEA *m_sea;                    // +0x60C4
    VAPI *m_api;                   // +0x60C8
    SERVICE *m_service;            // +0x60CC (context 2)
    SOUND_API *m_sound;            // +0x60D0 (context 3)
};

#endif
