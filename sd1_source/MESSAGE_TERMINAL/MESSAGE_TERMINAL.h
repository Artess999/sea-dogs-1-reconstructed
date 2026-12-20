#ifndef _MESSAGE_TERMINAL_H_
#define _MESSAGE_TERMINAL_H_

#include "d_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "log.h"

// One vertex of the six-vertex quads the panels draw from: position, texture
// coordinate, colours and the two gradient factors (same shape as the other
// WS modules' WS_FACE).
// owner service, six faces (two triangles), the handle and three rectangles.
struct MT_PANEL
{
    SERVICE *m_owner;         // +0x000
    TEXTURED_FACE m_face[6];  // +0x004 .. +0x0C3
    long m_handle;            // +0x0C4
    RECT m_screenRect;        // +0x0C8
    RECT m_textureRect;       // +0x0D8
    RECT m_uvRect;            // +0x0E8

    MT_PANEL();

    ~MT_PANEL()
    {
    }

    dword Setup(long handle, RECT screenRect, SERVICE *owner);
    dword SetupTextured(long texture, RECT screenRect, SERVICE *owner, RECT textureRect, RECT uvRect);
    void SetRect(RECT *screenRect);
    void Draw();
};

// The key table the engine hands over with the 0xB8 command 0xBD4: 0x60
// entries of 0x14 bytes, found by one key and one of two codes.
struct MT_KEYENTRY
{
    dword m_key;    // +0x00
    dword unk_04;   // +0x04
    dword unk_08;   // +0x08
    dword m_code1;  // +0x0C
    dword m_code2;  // +0x10
};

class MT_KEYTABLE
{
public:
    dword Find(dword key, dword code);

    char pad_000[0x104];
    MT_KEYENTRY m_entries[0x60];
};

// The widget state object kept in m_widgetState; only its clip state at +0x94
// is read by f4.
struct MT_WIDGET_STATE
{
    char pad_000[0x94];  // +0x00 .. +0x93
    dword clipState;     // +0x94
};

// The message terminal: four panels at +0x98, the api at +0x84, and the state
// dwords at the tail. Object 0x7AC.
class MESSAGE_TERMINAL : public Entity
{
public:
    virtual ~MESSAGE_TERMINAL();

    virtual dword Init(void *_API);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword DeltaTime, dword viewport_code);
    virtual dword ProcessMessage(dword iMsg, dword wParam, dword lParam);
    virtual dword ProcessMessage(LPBYTE pMData);

    dword m_id;                // +0x004
    dword unk_08;              // +0x008
    dword m_flags;             // +0x00C
    char pad_010[0x40];        // +0x010 .. +0x04F
    dword m_widgetHandle;      // +0x050
    char pad_054[0x30];        // +0x054 .. +0x083
    VAPI *m_api;               // +0x084
    void *m_event;             // +0x088
    SERVICE *m_renderService;  // +0x08C
    SOUND_API *m_secondaryService;  // +0x090
    long m_font;               // +0x094
    MT_PANEL m_panel0;         // +0x098 .. +0x18F
    MT_PANEL m_panel1;         // +0x190 .. +0x287
    MT_PANEL m_panel2;         // +0x288 .. +0x37F
    MT_PANEL m_panel3;         // +0x380 .. +0x477
    RECT m_mainRect;           // +0x478
    RECT m_extensionRect;      // +0x488
    char m_textLines[0x300];   // +0x498 .. +0x797  (three 0x100 lines)
    long m_lineCount;          // +0x798
    long m_visible;            // +0x79C
    long m_widgetState;        // +0x7A0
    long m_keyDown;            // +0x7A4
    long m_textHeight;         // +0x7A8
};

#endif
