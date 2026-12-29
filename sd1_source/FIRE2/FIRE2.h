#ifndef _FIRE2_H_
#define _FIRE2_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the type 0x0E payload starting at message->reserved:
// three floats (x, y, z).
// Fire2.dll: the candle flame. Object 0x184 - the same 0x158 base prefix FIRE
// uses (position at +0x140, direction at +0x14C), then the two flame textures,
// the frame counters and the api/service pair at +0x17C/+0x180. The factory
// takes no argument here too: the export is ?CreateEntity@@YAPAVEntity@@XZ.
// The frame record: the message pass looks for "up" at +0x24.
struct FIRE2_FRAME
{
    int m_count;      // +0x00
    int m_unk_04;     // +0x04
    int m_frameBase;  // +0x08
    int m_keyOffset;  // +0x0C
    float m_radius;   // +0x10
    float m_centerX;  // +0x14
    float height;     // +0x18
    float m_centerZ;  // +0x1C
    dword m_flags;    // +0x20
    char name[4];     // +0x24
};

class FIRE2 : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    byte m_textureSelector;  // +0x158 (texture selector)
    char pad_159[3];         // +0x159 .. +0x15B
    long m_texture[2];       // +0x15C fire3.tf, +0x160 fire4.tf
    dword unk_164;           // +0x164
    long m_ready;            // +0x168 (set by the message pass, gates both passes)
    long m_frame;            // +0x16C (frame, 0..15, the draw's last argument)
    long m_generation;       // +0x170 (generation, 0..15)
    long m_clock;            // +0x174 (millisecond accumulator)
    float m_height;          // +0x178 (height above m_pos, 0.07f until "up" is read)
    VAPI *m_api;             // +0x17C
    SERVICE *m_service;      // +0x180
};

#endif
