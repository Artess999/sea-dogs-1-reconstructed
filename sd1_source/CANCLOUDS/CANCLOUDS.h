#ifndef _CANCLOUDS_H_
#define _CANCLOUDS_H_

#include <math.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// CANCLOUDS.dll: a 20-particle smoke cloud ("smoke.tf" billboards). The object
// is 0x47C bytes: the wind offsets at +0x84/+0x88, the spawn direction at
// +0x98..+0xA3, the lifetime budget at +0xA8, twenty 0x30-byte particles at
// +0xB0, then the api, renderer service and coordinator node at +0x470.
typedef dword (__cdecl * API_CMD)(void * api, dword cmd, dword a, dword b,
                                  void * data);
#define API_CMD_OF(iface) (((API_CMD *)*(void **)(iface))[0xB4 / 4])

// The coordinator node: only slot 0x2C is called (twice, with 0 and 1).
struct CANCLOUDS_NODE
{
    virtual void n00();
    virtual void n01();
    virtual void n02();
    virtual void n03();
    virtual void n04();
    virtual void n05();
    virtual void n06();
    virtual void n07();
    virtual void n08();
    virtual void n09();
    virtual void n0A();
    virtual float n0B(dword index);    // vtable slot 11, offset 0x2C
};

// One particle (0x30 bytes).
struct CANCLOUDS_PARTICLE
{
    float x;          // +0x00
    float y;          // +0x04
    float z;          // +0x08
    long  limit;      // +0x0C
    dword counter;    // +0x10
    float vx;         // +0x14
    float vy;         // +0x18
    float vz;         // +0x1C
    dword flags;      // +0x20
    float scale;      // +0x24 (v11's fourth argument)
    float grow;       // +0x28
    float ratio;      // +0x2C
};

// The payload of message type 0x0E.
struct CANCLOUDS_MSG
{
    MESSAGE_HEAD head;    // +0x00
    float x;              // +0x10
    float y;              // +0x14
    float z;              // +0x18
    float radius;         // +0x1C
    float angle;          // +0x20
};

class CANCLOUDS : public Entity
{
public:
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    dword m_04;                            // +0x004
    dword m_08;                            // +0x008
    dword m_0C;                            // +0x00C
    char  m_pad[0x74];                     // +0x010 .. +0x083
    float m_84;                            // +0x084 wind x
    float m_88;                            // +0x088 wind z
    float m_8C;                            // +0x08C offset x
    float m_90;                            // +0x090 offset y
    float m_94;                            // +0x094 offset z
    float m_98;                            // +0x098 direction x
    float m_9C;                            // +0x09C direction y
    float m_A0;                            // +0x0A0 direction z
    float m_A4;                            // +0x0A4
    long  m_A8;                            // +0x0A8 lifetime budget
    float m_AC;                            // +0x0AC spawn accumulator
    CANCLOUDS_PARTICLE m_particle[20];     // +0x0B0 .. +0x46F
    VAPI  *m_api;                          // +0x470
    SERVICE *m_renderer;                   // +0x474
    CANCLOUDS_NODE *m_node;                // +0x478
};

#endif
