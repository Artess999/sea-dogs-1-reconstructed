#ifndef _WS_SPIN_H_
#define _WS_SPIN_H_

#include <windows.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

typedef dword (__cdecl * API_CMD)(void * api, dword cmd, dword a, dword b, dword c);
#define API_CMD_OF(iface) (((API_CMD *)*(void **)(iface))[0xB4 / 4])

// The vapi event entry (slot 0xB8): cdecl, api as its first stack argument.
typedef dword (__cdecl * API_EVENT)(void * api, dword cmd, dword target,
                                    dword id, char * fmt, ...);
#define API_EVENT_OF(iface) (((API_EVENT *)*(void **)(iface))[0xB8 / 4])

// The v1 spin widget: a value with min/max, two arrow buttons and a lazily
// created edit-string child. Object is 0x104 bytes.
class WS_SPIN : public Entity
{
public:
    // Slot 0 releases the three child handles through vapi 0xB4 in the
    // reference order: +0xFC, +0x98, +0x9C.
    virtual ~WS_SPIN()
    {
        if ((long)m_FC2 > 0)
            (API_CMD_OF(m_api))(m_api, 0x0C, 0, m_FC2, 0);
        if ((long)m_btnLeft > 0)
            (API_CMD_OF(m_api))(m_api, 0x0C, 0, m_btnLeft, 0);
        if ((long)m_btnRight > 0)
            (API_CMD_OF(m_api))(m_api, 0x0C, 0, m_btnRight, 0);
    }

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    void Layout();

    dword m_id;              // +0x004
    dword m_unused08;        // +0x008
    dword m_visible;         // +0x00C
    char  m_pad[0x74];       // +0x010 .. +0x083
    VAPI * m_api;            // +0x084
    SERVICE * m_service;     // +0x088
    long  m_value;           // +0x08C
    long  m_min;             // +0x090
    long  m_max;             // +0x094
    dword m_btnLeft;         // +0x098
    dword m_btnRight;        // +0x09C
    long  m_edit;            // +0x0A0
    char  m_pad2[0x14];      // +0x0A4 .. +0x0B7
    dword m_flags;           // +0x0B8
    RECT_F m_rect;           // +0x0BC .. +0x0CB
    dword m_CC;              // +0x0CC
    dword m_D0;              // +0x0D0
    dword m_ready;           // +0x0D4
    long  m_screenW;         // +0x0D8
    long  m_screenH;         // +0x0DC
    dword m_texture;         // +0x0E0
    RECT_F m_screenRect;     // +0x0E4 .. +0x0F3
    dword m_F4;              // +0x0F4
    dword m_FC;              // +0x0F8
    dword m_FC2;             // +0x0FC (never assigned by the module)
    void * m_owner;          // +0x100
};

#endif
