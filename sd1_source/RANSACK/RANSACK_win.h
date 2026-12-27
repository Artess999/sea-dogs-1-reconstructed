#ifndef _RANSACK_WIN_H_
#define _RANSACK_WIN_H_

#include "RANSACK.h"
#include "ui_window.h"

// Typed views of the game fleet/ship objects used by RansackFleetAddShip
// (0x100021C0) and RansackFleetRemoveSlot (0x10002280).
struct RANSACK_FLEET_OVERLAY;

struct RANSACK_FLEET_SHIP_OVERLAY
{
    byte pad_000[0x128];             // +0x000 .. +0x127
    RANSACK_FLEET_OVERLAY *m_fleet;  // +0x128 owning fleet/leader
};

struct RANSACK_FLEET_OVERLAY
{
    byte pad_000[0x12C];                       // +0x000 .. +0x12B
    RANSACK_FLEET_OVERLAY *m_leader;           // +0x12C leader reference copied to ship+0x128
    RANSACK_FLEET_SHIP_OVERLAY *m_ships[7];    // +0x130 .. +0x148 fleet member slots
    byte pad_14C[0xA40 - 0x14C];               // +0x14C .. +0xA3F
    RANSACK_FLEET_SHIP_OVERLAY *m_reserve[6];  // +0xA40 .. +0xA54 reserve/prize slots

    int AddShip(void *shipPtr);     // +0x100021C0
    int RemoveSlot(void *shipPtr);  // +0x10002280
};

int __fastcall RansackWindowButtonNotify(CButton *button, UI_DIALOG_WINDOW *win);
int __fastcall RansackWindowEditNotify(CEdit *edit, UI_DIALOG_WINDOW *win);

#endif
