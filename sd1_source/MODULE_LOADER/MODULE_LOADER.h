#ifndef _MODULE_LOADER_H_
#define _MODULE_LOADER_H_

#include "d_types.h"
#include "entity.h"
#include "entity_base.h"
#include "message.h"
#include "vapi.h"

// MODULE_LOADER.dll: the first entity the engine creates. Its Init takes the
// engine interface and asks it for the world object (slot 0x51 -> 0x60); its
// Realize, which runs once, makes the world load sky/sea/sun/shelf/coordinator
// and set up camera_follow, then clears the pending flag. Object size is 0x90:
// the api at +0x84, the world at +0x88 and the slot 0x51 context at +0x8C.
class MODULE_LOADER : public Entity, public ENTITY_BASE_FIELDS
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword, dword, dword);
    virtual long ProcessMessage(LPBYTE pData);

    VAPI *m_api;           // +0x084
    VAPI *m_world;         // +0x088
    dword m_contextIndex;  // +0x08C
};

#endif
