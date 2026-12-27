#ifndef _SPYGLASS_H_
#define _SPYGLASS_H_

#include "d_types.h"
#include "face.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// The engine face record the draw call (SERVICE::DrawProjectedTriangles) reads: position,
// the texture corners, the colour pair and two trailing values.
// +0x08, flag at +0x0C, scale at +0x10, the integer rect at +0x30..+0x3F and
// a byte flag at +0x5C.
struct SPYGLASS_DESC
{
    dword mode;          // +0x00
    dword pad_004[1];    // +0x04
    dword handle;        // +0x08
    dword flag;          // +0x0C
    float scale;         // +0x10
    char pad_014[0x1C];  // +0x14 .. +0x2F
    long left;           // +0x30
    long top;            // +0x34
    long right;          // +0x38
    long bottom;         // +0x3C
    char pad_040[0x1C];  // +0x40 .. +0x5B
    byte enabled;        // +0x5C set while the spyglass overlay is active
    char pad_05D[7];     // +0x5D .. +0x63
};

// The camera object VAPI::v75 returns: integer centre/size at +0x4C..+0x54.
struct SPYGLASS_CAMERA
{
    char pad_000[0x4C];  // +0x00 .. +0x4B
    long x;              // +0x4C
    long y;              // +0x50
    long size;           // +0x54
};

// Shared base class in the first translation unit (BASE.cpp), the same shape
// as the other entity bases: six value slots and a six-float value array.

// SPYGLASS.dll: the spyglass overlay entity. Init takes the engine interface and
// renderer, builds the two screen triangles and the 32-segment circular ocean
// fan, loads "opocean2.tf" and creates the view descriptor. f5 handles the A/D
// zoom keys and the G toggle; f4 draws the ocean while the camera is active.
// Object size 0xE40.
class SPYGLASS : public GAME_ENTITY
{
public:
    virtual ~SPYGLASS()
    {
        m_api->SetWatcher(0, m_id, 0);
        if (m_viewId >= 0)
            m_api->RemoveCamera((dword)m_viewId);
    }

    virtual BOOL Init(void *api);
    virtual long Realize(dword, long viewIndex);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    void BuildOcean(float centerX, float centerY, float radius);

    VAPI *m_api;                            // +0x158
    SERVICE *m_service;                     // +0x15C
    long m_viewId;                          // +0x160
    dword m_cameraId;                       // +0x164
    dword m_oceanTexture;                   // +0x168
    dword m_active;                         // +0x16C
    dword m_skipFrame;                      // +0x170 skip the first frame after enabling
    float m_zoom;                           // +0x174
    float m_minZoom;                        // +0x178
    float m_maxZoom;                        // +0x17C
    TEXTURED_SPRITE_FACE m_screenFaces[6];  // +0x180 .. +0x23F
    TEXTURED_SPRITE_FACE m_ocean[32][3];    // +0x240 .. +0xE3F
};

#endif
