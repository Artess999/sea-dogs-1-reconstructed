#ifndef _MENU_W_ENTITY_H_
#define _MENU_W_ENTITY_H_

#include "MENU.h"

// ---------------------------------------------------------------------------
// Main menu entity (0x88 bytes, derived vtable 0x1001A1F4, base Entity
// vtable 0x1001A218). Slot 2 (Execute), slot 7 (LoadState) and slot 8
// (CreateState) stay inherited from Entity and resolve to the shared
// ret-4/ret-8 zero stubs.
// ---------------------------------------------------------------------------
class MenuEntity : public Entity
{
public:
    MenuEntity()
    {
    }

    virtual ~MenuEntity();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long viewIndex);
    virtual long ProcessMessage(dword msg, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pData);

    dword m_id;           // +0x04
    byte unk_08[4];       // +0x08 .. +0x0B
    dword m_flags;        // +0x0C
    byte unk_10[0x74];    // +0x10 .. +0x83
    dword m_cursorImage;  // +0x84
};

#endif
