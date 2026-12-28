#ifndef _RANSACK_ENTITY_H_
#define _RANSACK_ENTITY_H_

#include "RANSACK.h"
#include "sound_api.h"

// The engine interfaces in RANSACK.h carry the reference slot layout:
// SOUND_API::PlayMusic is slot 4 and SetMasterVolume is slot 9; VAPI::v73 takes
// one dword argument at slot 73 (+0x124).  No overlay views are needed.

// ---------------------------------------------------------------------------
// RansackTransfer flag touched by ProcessMessage type 23 (+0xE890).
struct RANSACK_TRANSFER_OVERLAY
{
    byte pad_0000[0xE890];  // +0x0000 .. +0xE88F
    dword m_showFoundFlag;  // +0xE890
};

// ---------------------------------------------------------------------------
// Ransack screen entity (0x8C bytes, vtable 0x10017164).
// ---------------------------------------------------------------------------
class RansackEntity : public Entity
{
public:
    virtual ~RansackEntity();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long viewIndex);
    virtual long ProcessMessage(dword event, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pData);

    dword m_id;              // +0x04
    dword m_serviceId;       // +0x08
    dword m_flags;           // +0x0C
    byte pad_010[0x40];      // +0x10 .. +0x4F
    PLAYER *m_ship;          // +0x50 game player/ship object
    byte pad_054[0x30];      // +0x54 .. +0x83
    int m_cursorImage;       // +0x84
    dword m_viewId;          // +0x88 camera slot released via RemoveCamera
};

// 0x10002B70: switch the active UI screen.
int __fastcall RansackSwitchScreen(int index);

#endif
