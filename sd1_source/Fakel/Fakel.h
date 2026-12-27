#ifndef _FAKEL_H_
#define _FAKEL_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the type 0x0E payload starting at message->reserved:
// three floats (x, y, z).
// FAKEL.dll: a flame billboard. Like FIRE, two classes: the default base (the
// nine Entity slots plus the two value setters, object prefix 0x158) and the
// instance the factory returns (overrides Init, Realize, f4 and ProcessMessage,
// object 0x178). The flame is a single textured quad at the base position, the
// frame index stepping through a 4x4 texture grid.

class FAKEL : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    char unk_158;            // +0x158 (byte)
    long m_texture;          // +0x15C texture index, -1 when the load failed
    long m_active;           // +0x160 active flag, set by the 0x0E message
    long m_frame;            // +0x164 texture frame 0..15
    long m_clock;            // +0x168 frame clock, 0..0x64
    float m_verticalOffset;  // +0x16C vertical offset, 0.07
    void *m_api;             // +0x170 the api
    SERVICE *m_service;      // +0x174 the drawing service
};

#endif
