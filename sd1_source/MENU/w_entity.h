#ifndef _MENU_W_ENTITY_H_
#define _MENU_W_ENTITY_H_

#include "MENU.h"

// Engine-owned player object returned by event 3013. Only the profile fields
// touched by MenuEntity::Realize are named; the profile starts at +0x178 of
// the engine object (layout shared with the other v1 modules).
struct MENU_PLAYER_PROFILE
{
    char  title[0x20];            // +0x000 (object +0x178)
    char  name[0x20];             // +0x020 (object +0x198)
    dword unk_040;                // +0x040 (object +0x1B8)
    dword nodeHandle;             // +0x044 (object +0x1BC)
    dword unk_048;                // +0x048 (object +0x1C0)
    int   isPlayer;               // +0x04C (object +0x1C4)
    int   field_1C8;              // +0x050 (object +0x1C8)
    int   monthCount;             // +0x054 (object +0x1CC)
    int   timeAccum;              // +0x058 (object +0x1D0)
    int   items[128];             // +0x05C (object +0x1D4)
};

struct MENU_PLAYER
{
    byte pad_000[0x178];          // +0x000 .. +0x177
    MENU_PLAYER_PROFILE m_profile; // +0x178
};

// ---------------------------------------------------------------------------
// Main menu entity (0x88 bytes, derived vtable 0x1001A1F4, base Entity
// vtable 0x1001A218). Slot 2 (Execute), slot 7 (LoadState) and slot 8
// (CreateState) stay inherited from Entity and resolve to the shared
// ret-4/ret-8 zero stubs.
// ---------------------------------------------------------------------------
class MenuEntity : public Entity
{
public:
    MenuEntity() {}
    virtual ~MenuEntity();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    dword m_id;                   // +0x04
    byte  unk_08[4];              // +0x08 .. +0x0B
    dword m_flags;                // +0x0C
    byte  unk_10[0x74];           // +0x10 .. +0x83
    dword m_cursorImage;          // +0x84
};

#endif
