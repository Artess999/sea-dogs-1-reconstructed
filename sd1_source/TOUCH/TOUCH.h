#ifndef _TOUCH_H_
#define _TOUCH_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "game_views.h"

class TOUCH : public Entity
{
public:
    TOUCH()
    {
    }

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword ProcessMessage(LPBYTE pData);

private:
    dword m_field4;      // +0x004
    char m_pad0[0x7C];   // +0x008 .. +0x083
    dword m_items[256];  // +0x084
    long m_count;        // +0x484
    VAPI *m_api;         // +0x488
    SERVICE *m_service;  // +0x48C
};

#endif
