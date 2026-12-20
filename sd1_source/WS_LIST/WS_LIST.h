#ifndef _WS_LIST_H_
#define _WS_LIST_H_

#include <windows.h>
#include "d_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the message payload starting at message->reserved.
union WS_LIST_MESSAGE_CURSOR
{
    dword *words;
    char *text;
    RECT_F *rect;
    void **pointers;
};

class WS_LIST : public Entity
{
public:
    virtual ~WS_LIST()
    {
        if ((long)m_bg > 0)
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, 0x0C, 0, m_bg, 0);
    }

    virtual dword Init(void *api);
    virtual dword Realize(dword delta, dword b);
    virtual dword ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(LPBYTE pData);

    void Draw();
    void UpdateHoverFace(long index);
    void UpdateSelectedFace(long index);
    void LayoutArrows();
    void DrawArrows();

    dword m_id;                       // +0x004
    dword m_unused08;                 // +0x008
    dword m_visible;                  // +0x00C
    char m_pad[0x74];                 // +0x010 .. +0x083
    VAPI *m_api;                      // +0x084
    SERVICE *m_service;               // +0x088
    dword m_texGray;                  // +0x08C
    long m_selected;                  // +0x090
    TEXTURED_FACE m_faceNormal[6];    // +0x094 .. +0x153
    TEXTURED_FACE m_faceSelected[6];  // +0x154 .. +0x213
    dword m_font;                     // +0x214
    dword m_fontDim;                  // +0x218
    long m_count;                     // +0x21C
    long m_hover;                     // +0x220
    long m_visibleRows;               // +0x224
    long m_first;                     // +0x228
    char m_items[0x800][0x40];        // +0x22C .. +0x2022B
    RECT_F m_rowRects[0x800];         // +0x2022C .. +0x2822B
    RECT_F m_rect;                    // +0x2822C .. +0x2823B
    RECT_F m_normRect;                // +0x2823C .. +0x2824B
    float m_rowHeight;                // +0x2824C
    dword m_bg;                       // +0x28250
    dword m_flags;                    // +0x28254
    dword m_texNormal;                // +0x28258
    dword m_unused25C;                // +0x2825C
    dword m_notifyId;                 // +0x28260
    void *m_owner;                    // +0x28264
    long m_dragY;                     // +0x28268
    dword m_dragScroll;               // +0x2826C
    dword m_texArrowUp;               // +0x28270
    dword m_texArrowDn;               // +0x28274
    RECT_F m_upRect;                  // +0x28278 .. +0x28287
    RECT_F m_downRect;                // +0x28288 .. +0x28297
    TEXTURED_FACE m_arrowUpFace[6];   // +0x28298 .. +0x28357
    TEXTURED_FACE m_arrowDnFace[6];   // +0x28358 .. +0x28417
    long m_scrollUpPressed;           // +0x28418
    long m_scrollDnPressed;           // +0x2841C
    long m_repeatCounter;             // +0x28420
    long m_delayCounter;              // +0x28424
    long m_inside;                    // +0x28428
    long m_enabled;                   // +0x2842C
    WIDGET_OBJECT *m_widget;          // +0x28430
};

#endif
