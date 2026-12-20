#ifndef _RANSACK_ENTITY_H_
#define _RANSACK_ENTITY_H_

#include "RANSACK.h"
#include "sound_api.h"

// The engine interfaces in RANSACK.h carry the reference slot layout:
// SOUND_API::PlayMusic is slot 4 and SetMasterVolume is slot 9; VAPI::v73 takes
// one dword argument at slot 73 (+0x124).  No overlay views are needed.

// ---------------------------------------------------------------------------
// Game player/ship object reached through the entity's +0x50 field
// (reference layout matches the shared CORE_PLAYER object).
// ---------------------------------------------------------------------------
struct RANSACK_PLAYER_PROFILE
{
    char title[0x20];             // +0x000 (object +0x178)
    char name[0x20];              // +0x020 (object +0x198)
    dword unk_040;                // +0x040 (object +0x1B8)
    int nodeHandle;               // +0x044 (object +0x1BC)
    dword unk_048;                // +0x048 (object +0x1C0)
    int isPlayer;                 // +0x04C (object +0x1C4)
    int unk_050;                  // +0x050 (object +0x1C8)
    int rankNum;                  // +0x054 (object +0x1CC) rank number
    int experience;               // +0x058 (object +0x1D0) experience points
    int items[128];               // +0x05C .. +0x25B (object +0x1D4 .. +0x3D3)
    byte pad_25C[0x338 - 0x25C];  // +0x25C .. +0x337 (object +0x3D4 .. +0x4AF)
};

struct RANSACK_SHIP_DATA
{
    byte pad_000[0x24];           // +0x000 .. +0x023 (object +0x4D4 .. +0x4F7)
    char filename[0x20];          // +0x024 .. +0x043 (object +0x4F8 .. +0x517)
    int hullMax;                  // +0x044 (object +0x518)
    int hullCur;                  // +0x048 (object +0x51C)
    float hullRatio;              // +0x04C (object +0x520)
    int crewMax;                  // +0x050 (object +0x524)
    int unk_054;                  // +0x054 (object +0x528)
    int crewCur;                  // +0x058 (object +0x52C)
    float crewRatio;              // +0x05C (object +0x530)
    byte pad_060[0x8C - 0x60];    // +0x060 .. +0x08B (object +0x534 .. +0x55F)
    int goods[128];               // +0x08C .. +0x28B (object +0x560 .. +0x75F)
    byte pad_28C[0x2F0 - 0x28C];  // +0x28C .. +0x2EF (object +0x760 .. +0x7C3)
};

struct RANSACK_PLAYER
{
    byte pad_000[0xAC];                // +0x000 .. +0x0AB
    dword m_state;                     // +0x0AC
    byte pad_0B0[0xC8];                // +0x0B0 .. +0x177
    RANSACK_PLAYER_PROFILE m_profile;  // +0x178 .. +0x4AF
    byte pad_4B0[0x24];                // +0x4B0 .. +0x4D3
    RANSACK_SHIP_DATA m_ship;          // +0x4D4 .. +0x7C3
};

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
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta, dword viewIndex);
    virtual dword ProcessMessage(dword event, dword wParam, dword lParam);
    virtual dword ProcessMessage(LPBYTE pData);

    dword m_id;              // +0x04
    dword unk_08;            // +0x08
    dword m_flags;           // +0x0C
    byte pad_010[0x40];      // +0x10 .. +0x4F
    RANSACK_PLAYER *m_ship;  // +0x50 game player/ship object
    byte pad_054[0x30];      // +0x54 .. +0x83
    dword m_cursorImage;     // +0x84
    dword unk_88;            // +0x88 passed to API v69 on destruction
};

// 0x10002B70: switch the active UI screen.
int __fastcall RansackSwitchScreen(int index);

#endif
