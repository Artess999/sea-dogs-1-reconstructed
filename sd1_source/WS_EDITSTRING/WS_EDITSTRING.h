#ifndef _WS_EDITSTRING_H_
#define _WS_EDITSTRING_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

class PLAYER;

// Typed cursor over the message payload starting at message->reserved.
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

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    void Layout();
    void AdjustScroll();
    void InsertChar(dword ch);
    void KeyPress(dword key);

    dword m_id;           // +0x004
    dword m_unused08;     // +0x008
    dword m_visible;      // +0x00C
    long m_handle;        // +0x010 model/light/context handle
    dword m_configId;     // +0x014
    dword m_active;       // +0x018 active flag
    dword unk_1C;         // +0x01C
    dword m_refId;        // +0x020 related entity id
    dword unk_24;         // +0x024
    dword m_type;         // +0x028 engine entity type (background type is m_type - 1)
    byte pad_02C[0x08];   // +0x02C .. +0x033
    long m_linkId;        // +0x034 linked entity id
    byte pad_038[0x08];   // +0x038 .. +0x03F
    dword m_categoryFlags;  // +0x040 entity category/state word
    byte pad_044[0x0C];     // +0x044 .. +0x04F
    PLAYER *m_owner;        // +0x050 owning game object / player state pointer
    byte pad_054[0x28];     // +0x054 .. +0x07B
    dword unk_7C;           // +0x07C
    byte pad_080[0x04];     // +0x080 .. +0x083
    VAPI *m_api;          // +0x084
    SERVICE *m_service;   // +0x088
    char m_text[0x1000];  // +0x08C .. +0x108B
    long m_scroll;        // +0x108C
    long m_cursor;        // +0x1090
    long m_font;          // +0x1094
    long m_inputMode;     // +0x1098
    long m_limit;         // +0x109C
    long m_caretOn;       // +0x10A0
    long m_editActive;    // +0x10A4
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
    void *m_notifyHandle;  // +0x10FC
};

#endif
