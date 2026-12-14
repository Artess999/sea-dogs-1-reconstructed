#ifndef _BLOOD_H_
#define _BLOOD_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "BLOOD_ITEM.h"

// Blood.dll: up to 32 dynamic blood splats sampled from a "blood.tf" model.
// Object 0x94: the api/service pair at +0x84/+0x88, the dynamically grown
// pointer array at +0x8C and its count at +0x90.
class BLOOD : public Entity
{
public:
    BLOOD();
    virtual ~BLOOD();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    dword m_04;                 // +0x004
    dword m_08;                 // +0x008
    dword m_flags;              // +0x00C
    char  m_pad10[0x74];        // +0x010 .. +0x083
    VAPI * m_api;               // +0x084
    SERVICE * m_service;        // +0x088
    BLOOD_ITEM ** m_items;      // +0x08C
    dword m_count;              // +0x090

private:
    dword Spawn(dword index, dword target);
};

#endif
