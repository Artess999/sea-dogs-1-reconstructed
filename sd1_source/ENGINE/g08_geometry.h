#ifndef _G08_GEOMETRY_H_
#define _G08_GEOMETRY_H_

#ifndef CINTERFACE
#define CINTERFACE
#endif
#include <windows.h>
#include "d_types.h"
#include <objbase.h>
#include <ddraw.h>
#include <d3d.h>
#include <d3dcaps.h>

// ---------------------------------------------------------------------------
// Collision object view (shared global state lives in G01/G02/G07/G09/G12).
// ---------------------------------------------------------------------------
struct CollisionObject
{
    byte  m_unk_00[4];       // +0x00
    dword m_id;              // +0x04
    dword m_filterIdB;       // +0x08
    dword m_flags;           // +0x0C
    int   m_sectorIndex;     // +0x10
    byte  m_unk_14[0x20];    // +0x14 .. +0x33
    dword m_filterIdC;       // +0x34
    byte  m_unk_38[0x4C];    // +0x38 .. +0x83
    float m_rotation[3][4];  // +0x84 .. +0xB3
    float m_position[3];     // +0xB4 .. +0xBF
    byte  m_unk_C0[0x74];    // +0xC0 .. +0x133
    float m_radius;          // +0x134
};

struct CollisionMeshVertex
{
    float x;                  // +0x00
    float y;                  // +0x04
    float z;                  // +0x08
    byte  m_pad[28];          // +0x0C .. +0x27
};

struct CollisionMesh
{
    byte  m_unk_00[8];        // +0x00
    dword m_vertexCount;      // +0x08
    byte  m_unk_0C[0x88];     // +0x0C .. +0x93
    CollisionMeshVertex m_vertices[1]; // +0x94 (trailing vertex/index arrays)

    CollisionMeshVertex * VertexAt(unsigned short index)
    {
        return &m_vertices[index];
    }

    unsigned short * IndexArray()
    {
        return (unsigned short *)(m_vertices + m_vertexCount);
    }
};

struct CollisionMeshTable
{
    byte m_unk_00[0x0C];              // +0x00
    CollisionMesh * m_meshes[0x8000]; // +0x0C
};

struct CollisionNode
{
    CollisionNode * m_left;       // +0x00
    CollisionNode * m_right;      // +0x04
    float m_plane[3];             // +0x08
    float m_planeDist;            // +0x14
    dword m_faces[1024];          // +0x18 (bit 31 marks the last face)
};

struct CollisionSector
{
    byte m_unk_00[0x30];              // +0x00
    CollisionMeshTable * m_meshTable; // +0x30
    byte m_unk_34[0x0C];              // +0x34 .. +0x3F
    CollisionNode * m_rootNode;       // +0x40
    byte m_unk_44[0x13C - 0x44];      // +0x44 .. +0x13B
};

struct CollisionHit
{
    dword m_objectId;         // +0x00
    dword m_faceIndex;        // +0x04
};

// Global collision query workspace, reference 0x439E20 (size 0x20FC).
struct CollisionQueryState
{
    float m_origin[3];                 // +0x000
    byte  m_pad_0C[0x0C];              // +0x00C
    float m_corner0[3];                // +0x018
    byte  m_pad_24[4];                 // +0x024
    float m_corner1[3];                // +0x028
    byte  m_pad_34[4];                 // +0x034
    float m_corner2[3];                // +0x038
    byte  m_pad_44[0x20];              // +0x044
    int   m_scanStart;                 // +0x064
    float m_slabWidth[3];              // +0x068
    byte  m_pad_74[4];                 // +0x074
    float m_planes[3][3];              // +0x078
    int   m_hitCount;                  // +0x09C
    dword m_endMarker;                 // +0x0A0
    dword m_flags;                     // +0x0A4
    CollisionMesh ** m_meshTable;      // +0x0A8
    byte  m_pad_AC[0x0C];              // +0x0AC
    float m_transformedOrigin[3];      // +0x0B8
    float m_tolerance;                 // +0x0C4
    float m_rotRow0[3];                // +0x0C8
    byte  m_pad_D4[4];                 // +0x0D4
    float m_rotRow1[3];                // +0x0D8
    byte  m_pad_E4[4];                 // +0x0E4
    float m_rotRow2[3];                // +0x0E8
    byte  m_pad_F4[4];                 // +0x0F4
    CollisionHit m_hits[0x400];        // +0x0F8 .. +0x20F7
    byte  m_pad_20F8[4];               // +0x20F8
};

extern CollisionQueryState g_collisionQuery;

class CollisionWorld
{
public:
    void * TestObject(CollisionObject * obj);       // 0x4066C0
    void * Query(int layerHandle, float * origin,
                 float * angles, float * extents,
                 int * outCount, int flags, int * handles); // 0x4074D0

    CollisionSector m_sectors[0x400];
};

// ---------------------------------------------------------------------------
// Font glyph-page cache (reference methods 0x4084D0..0x408850).
// Pages are G05 FontTexturePage instances (0x40C850..0x40D580).
// ---------------------------------------------------------------------------
class FontTexturePage;

class FontTextureCache
{
public:
    FontTextureCache * Initialize();                         // 0x4084D0
    dword SetDevice(void * device);                          // 0x408520
    void ReleaseAllPages();                                  // 0x408540
    int LoadPage(const char * faceName, int number, int style); // 0x408580
    int SetCurrentPage(int index);                           // 0x4086E0
    void ReleasePage(int index);                             // 0x408710
    dword SetPose(const dword * state);                      // 0x408770
    dword ApplyColor(byte r, byte g, byte b);                // 0x4087B0
    dword SetPageField3C(dword value);                       // 0x4087E0
    dword GetPageField4C();                                  // 0x408800
    dword MeasureCurrentText(byte * text);                   // 0x408820
    dword DrawCurrentPage(int a2, int dy, byte * a4);        // 0x408850

    int     m_initialized;       // +0x000
    int     m_current;           // +0x004
    void *  m_device;            // +0x008
    FontTexturePage * m_pages[0x100]; // +0x00C
    dword   m_state[4];          // +0x40C
    dword   m_hasPose;           // +0x41C
    dword   m_unk_420;           // +0x420
};

// ---------------------------------------------------------------------------
// Direct3D render-device context (reference object accessed at +0x90164...).
// ---------------------------------------------------------------------------
struct EngineTexSlot
{
    void * m_ptr;                // +0x00
    dword  m_pad[3];             // +0x04
};

class EngineRenderDevice
{
public:
    char * InitializeDirect3D(int adapterIndex, int width, int height,
                              int colorDepth, dword flags, HWND hwnd); // 0x4088D0
    char * ResetDirect3D(int width, int height);                       // 0x409470
    void ShutdownDirect3D();                                          // 0x409EF0
    void FlipToGDISurface();                                          // 0x4088B0

    byte  m_pad_00000[0x90164];       // +0x00000
    IDirectDraw4 * m_ddraw;           // +0x90164
    IDirectDrawSurface4 * m_primarySurface; // +0x90168
    IDirectDrawSurface4 * m_renderSurface;  // +0x9016C
    IDirectDrawSurface4 * m_zbufferSurface; // +0x90170
    IDirectDrawGammaControl * m_gamma;      // +0x90174
    EngineTexSlot m_texSlots[0x800];        // +0x90178 .. +0x98177
    void * m_modelPtrs[0x400];              // +0x98178 .. +0x99177
    dword m_modelFlags[0x400];              // +0x99178 .. +0x9A177
    byte  m_pad_9A178[0x2000];              // +0x9A178 .. +0x9C177
    IDirect3D3 * m_d3d;                     // +0x9C178
    IDirect3DDevice3 * m_device;            // +0x9C17C
    IDirect3DViewport3 * m_viewport;        // +0x9C180
    IDirectDrawClipper * m_clipper;         // +0x9C184
    dword m_vidMemCaps10002000Free;         // +0x9C188
    dword m_vidMemCaps1000Free;             // +0x9C18C
    dword m_unk_9C190;                      // +0x9C190
    GUID  m_adapterGuids[16];               // +0x9C194 .. +0x9C293
    byte  m_pad_9C294[0x9C36C - 0x9C294];   // +0x9C294 .. +0x9C36B
    dword m_unk_9C36C;                      // +0x9C36C
    dword m_is565;                          // +0x9C370
    float m_halfWidth;                      // +0x9C374
    float m_halfHeight;                     // +0x9C378
    byte  m_pad_9C37C[0x9C38C - 0x9C37C];   // +0x9C37C .. +0x9C38B
    float m_unk_9C38C;                      // +0x9C38C
    byte  m_pad_9C390[0x9C3F0 - 0x9C390];   // +0x9C390 .. +0x9C3EF
    int   m_width;                          // +0x9C3F0
    int   m_height;                         // +0x9C3F4
    dword m_flags;                          // +0x9C3F8
    HWND  m_hwnd;                           // +0x9C3FC
    byte  m_pad_9C400[0x9C4AC - 0x9C400];   // +0x9C400 .. +0x9C4AB
    float m_unk_9C4AC;                      // +0x9C4AC
};

// Gamma/alpha ramp globals: buffer 0x43D4CC is G08-owned; pointer 0x44D710
// is canonical G12 g_alphaRamp (byte*).
extern unsigned int g_gammaRamp[0x4000];
extern byte * g_alphaRamp;

// Reference GUID constants (module .rdata at 0x431D2C..0x431D7B).
extern const GUID g_guidDirect3DHalDevice;
extern const GUID g_guidDirect3D3;
extern const GUID g_guidDirectDrawGammaControl;
extern const GUID g_guidDirectDraw4;
extern const GUID g_guidDirectDrawClass;

// Error mapping helpers (407A70, 407D20).
char * __fastcall D3DErrorMessage(int errorCode);
char * __fastcall DirectDrawErrorMessage(int errorCode);

#endif
