#ifndef _MESSAGE_TERMINAL_H_
#define _MESSAGE_TERMINAL_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "log.h"


// One vertex of the six-vertex quads the panels draw from: position, texture
// coordinate, colours and the two gradient factors (same shape as the other
// WS modules' WS_FACE).
struct MT_FACE
{
    float x;         // +0x00
    float y;         // +0x04
    float u;         // +0x08
    float v;         // +0x0C
    dword color;     // +0x10
    dword back;      // +0x14
    float a;         // +0x18
    float b;         // +0x1C
};

// One of the four framed panels the terminal is built from. 0xF8 bytes: the
// owner service, six faces (two triangles), the handle and three rectangles.
struct MT_PANEL
{
    SERVICE * m_owner;     // +0x000
    MT_FACE m_face[6];     // +0x004 .. +0x0C3
    long    m_handle;      // +0x0C4
    RECT    m_rectA;       // +0x0C8
    RECT    m_rectB;       // +0x0D8
    RECT    m_rectC;       // +0x0E8

    MT_PANEL();
    ~MT_PANEL() {}

    dword Setup(long handle, RECT rc, SERVICE * owner);
    dword SetupTextured(long texture, RECT rcA, SERVICE * owner, RECT rcB,
                        RECT rcC);
    void SetRect(RECT * rc);
    void Draw();
};

// The key table the engine hands over with the 0xB8 command 0xBD4: 0x60
// entries of 0x14 bytes, found by one key and one of two codes.
struct MT_KEYENTRY
{
    dword m_0;       // +0x00
    dword m_4;       // +0x04
    dword m_8;       // +0x08
    dword m_C;       // +0x0C
    dword m_10;      // +0x10
};

class MT_KEYTABLE
{
public:
    dword Find(dword a, dword b);

    char m_pad[0x104];
    MT_KEYENTRY m_entries[0x60];
};

// The event interface object kept in m_7A0; only its clip state at +0x94 is
// read by f4.
struct MT_WIDGET_STATE
{
    char  pad0[0x94];        // +0x00 .. +0x93
    dword clipState;         // +0x94
};

// The message terminal: four panels at +0x98, the api at +0x84, and the state
// dwords at the tail. Object 0x7AC.
class MESSAGE_TERMINAL : public Entity
{
public:
    virtual ~MESSAGE_TERMINAL();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword delta, dword code);
    virtual dword f5(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(MESSAGE * message);

    dword m_id;              // +0x004
    dword m_08;              // +0x008
    dword m_flags;           // +0x00C
    char  m_pad10[0x40];     // +0x010 .. +0x04F
    dword m_50;              // +0x050
    char  m_pad54[0x30];     // +0x054 .. +0x083
    VAPI * m_api;            // +0x084
    void * m_88;             // +0x088
    void * m_serviceA;       // +0x08C
    void * m_serviceB;       // +0x090
    long  m_94;              // +0x094
    MT_PANEL m_panel0;       // +0x098 .. +0x18F
    MT_PANEL m_panel1;       // +0x190 .. +0x287
    MT_PANEL m_panel2;       // +0x288 .. +0x37F
    MT_PANEL m_panel3;       // +0x380 .. +0x477
    RECT  m_rect;            // +0x478
    RECT  m_rect2;           // +0x488
    char  m_lines[0x300];    // +0x498 .. +0x797  (three 0x100 lines)
    long  m_798;             // +0x798
    long  m_79C;             // +0x79C
    long  m_7A0;             // +0x7A0
    long  m_7A4;             // +0x7A4
    long  m_7A8;             // +0x7A8
};

#endif
