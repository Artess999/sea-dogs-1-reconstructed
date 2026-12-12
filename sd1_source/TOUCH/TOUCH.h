#ifndef _TOUCH_H_
#define _TOUCH_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// A scene object held in TOUCH's list. Only the fields the module touches are
// named; the object belongs to the engine.
struct SCENE_STATE
{
    dword v[6];
};

class SCENE
{
public:
    virtual dword s00();
    virtual dword s01();
    virtual dword s02();
    virtual dword s03();
    virtual dword s04();
    virtual dword s05();
    virtual dword s06();
    virtual dword s07();
    virtual dword s08();
    virtual dword s09();
    virtual dword s10();
    virtual dword s11(float delta);

    dword id;            // +0x04
    char  pad0[0x138];   // +0x08 .. +0x13F
    dword dst[6];        // +0x140
    char  pad1[0x24];    // +0x158 .. +0x17B
    dword src[6];        // +0x17C
};

class TOUCH : public Entity
{
public:
    TOUCH() {}
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword ProcessMessage(MESSAGE * message);

private:
    dword  m_field4;         // +0x004
    char   m_pad0[0x7C];     // +0x008 .. +0x083
    dword  m_items[256];     // +0x084
    long   m_count;          // +0x484
    VAPI * m_api;            // +0x488
    SERVICE * m_service;     // +0x48C
};

#endif
