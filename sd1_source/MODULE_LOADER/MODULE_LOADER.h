#ifndef _MODULE_LOADER_H_
#define _MODULE_LOADER_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

// MODULE_LOADER.dll: the first entity the engine creates. Its Init takes the
// engine interface and asks it for the world object (slot 0x51 -> 0x60); its
// Realize, which runs once, makes the world load sky/sea/sun/shelf/coordinator
// and set up camera_follow, then clears the pending flag. Object size is 0x90:
// the api at +0x84, the world at +0x88 and the slot 0x51 context at +0x8C.
class MODULE_LOADER : public Entity
{
public:
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(dword, dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);

    char pad_004[0x80];    // +0x004 .. +0x083
    VAPI *m_api;           // +0x084
    VAPI *m_world;         // +0x088
    dword m_contextIndex;  // +0x08C
};

#endif
