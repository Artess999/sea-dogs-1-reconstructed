#ifndef _TOOLS_LAUNCHER_H_
#define _TOOLS_LAUNCHER_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

// The descriptor interface slot 0x80 consumes: 0xE4 bytes with the module name
// at +0x2C, a mode dword at +0x6C and a flag at +0xA0. Init fills a fresh one
// and pushes it with the flag 0; the "core" branch of ProcessMessage takes the
// current descriptor (slot 0x7C), renames it and pushes it with the flag 1.
struct LAUNCHER_DESC
{
    dword pad_000[0x2C / 4];  // +0x000 .. +0x02B
    char name[0x40];          // +0x02C
    dword mode;               // +0x06C
    dword pad_070[0x30 / 4];  // +0x070 .. +0x09F
    dword flag;               // +0x0A0
    dword pad_0A4[0x40 / 4];  // +0x0A4 .. +0x0E3
};

// The 0x64-byte view descriptor interface slot 0x110 takes (the shape
// MODULE_LOADER uses as well): a mode dword, then an integer rectangle at
// +0x30.
struct LAUNCHER_VIEW
{
    dword mode;         // +0x00
    dword pad_004[11];  // +0x04 .. +0x2F
    long left;          // +0x30
    long top;           // +0x34
    long right;         // +0x38
    long bottom;        // +0x3C
    dword pad_040[9];   // +0x40 .. +0x63
};

// One engine context the module can own: the interface slot 0x51 handle (a
// 32-bit value, -2 before the first request, -1 after the last release) and
// the view object slot 0x60 returned for it. Init marks both entries -2;
// BuildMenu and Load use entry 0 only.
struct LAUNCHER_SCREEN
{
    dword index;  // +0x00
    void *view;   // +0x04
};

// TOOLS_LAUNCHER.dll: the tools menu. Init asks the engine for a view, creates
// a ws_vmenu control in it and fills the nine tool entries; a selection is
// reported back through ProcessMessage, which stores the row in +0x9C, and the
// next Realize loads that tool module. "Game" renames the interface descriptor
// to "core" and pushes it back, "Exit" posts the quit event, and a 0x391
// message rebuilds the menu. Object size is 0xBC.
class TOOLS_LAUNCHER : public Entity
{
public:
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(dword, dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);

    dword BuildMenu();
    void *Load(char *name);

    dword unk_04[2];              // +0x004
    dword m_flags;                // +0x00C, set to 1 by Init
    char pad_010[0x74];           // +0x010 .. +0x083
    VAPI *m_api;                  // +0x084
    LAUNCHER_SCREEN m_screen[2];  // +0x088
    dword unk_98;                 // +0x098, set to -1 by Init
    long m_page;                  // +0x09C, selected menu row / 0xFF = rebuild
    void *m_menu;                 // +0x0A0
    void *m_handle[6];            // +0x0A4 .. +0x0BB
};

#endif
