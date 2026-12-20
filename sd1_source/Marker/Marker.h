#ifndef _MARKER_H_
#define _MARKER_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "Marker_Element.h"

// MARKER.dll: sixteen pointer markers that rise from a target and fade out.
// Object 0x50C: the api/service pair at +0x84 and an array of sixteen
// MARKER_ELEMENT objects at +0x8C (stride 0x48, the array ends exactly at the
// end of the object).
class MARKER : public Entity
{
public:
    MARKER();
    virtual ~MARKER();

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword deltaMs, dword mode);
    virtual dword ProcessMessage(LPBYTE pData);

    dword unk_04;                  // +0x004
    dword unk_08;                  // +0x008
    dword m_flags;                 // +0x00C
    char pad_010[0x74];            // +0x010 .. +0x083
    VAPI *m_api;                   // +0x084
    SERVICE *m_service;            // +0x088
    MARKER_ELEMENT m_entries[16];  // +0x08C .. +0x50B
};

#endif
