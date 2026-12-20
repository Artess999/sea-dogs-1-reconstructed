#ifndef _WS_EDITSTRING_H_
#define _WS_EDITSTRING_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the message payload starting at message->reserved.
union WS_EDITSTRING_MESSAGE_CURSOR
{
    dword *words;
    float *floats;
    char *text;
    void **pointers;
    MESSAGE_PAYLOAD_RECT *rectPayload;
};

// The vapi release entry (slot 0xB4): cdecl, api as its first stack argument.

// A single-line text edit control. Object 0x1100: the 0x1000-byte caption at
// +0x8c, the scroll/caret pair at +0x108c/+0x1090, the flags and the two
// rectangles at +0x10b0..+0x10f0, and the background/target/handle tail.
class WS_EDITSTRING : public Entity
{
public:
    // The background object is released through the cdecl 0xB4 entry.
    virtual ~WS_EDITSTRING()
    {
        if (m_bg > 0)
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, 0x0C, 0, (dword)m_bg, 0);
    }

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(LPBYTE pData);

    void Layout();
    void AdjustScroll();
    void InsertChar(dword ch);
    void KeyPress(dword key);

    dword m_id;           // +0x004
    dword m_unused08;     // +0x008
    dword m_visible;      // +0x00C
    char pad_010[0x18];   // +0x010 .. +0x027
    dword unk_28;         // +0x028
    char pad_02C[0x58];   // +0x02C .. +0x083
    VAPI *m_api;          // +0x084
    SERVICE *m_service;   // +0x088
    char m_text[0x1000];  // +0x08C .. +0x108B
    long m_scroll;        // +0x108C
    long m_cursor;        // +0x1090
    dword m_font;         // +0x1094
    long m_inputMode;     // +0x1098
    long m_limit;         // +0x109C
    long m_caretOn;       // +0x10A0
    long m_active;        // +0x10A4
    long m_allSelected;   // +0x10A8
    long m_inside;        // +0x10AC
    dword m_flags;        // +0x10B0
    RECT_F m_clip;        // +0x10B4
    float m_scale;        // +0x10C4
    long m_enabled;       // +0x10C8
    long unk_10CC;        // +0x10CC
    long m_ready;         // +0x10D0
    long m_size[2];       // +0x10D4
    long unk_10DC;        // +0x10DC
    RECT_F m_rect;        // +0x10E0
    long unk_10F0;        // +0x10F0
    dword m_target;       // +0x10F4
    long m_bg;            // +0x10F8
    void *m_handle;       // +0x10FC
};

#endif
