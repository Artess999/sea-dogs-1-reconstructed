#ifndef _XWINDOWS_H_
#define _XWINDOWS_H_

#include <windows.h>
#include "d_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the message payload starting at message->reserved.
union XWINDOWS_MESSAGE_CURSOR
{
    dword *words;
    char *text;
    RECT_F *rect;
    void **pointers;
};

#define WS_BACKGROUND_HAS_CTOR
#include "ws_background_types.h"
#undef WS_BACKGROUND_HAS_CTOR

// The list widget (object 0x5430 bytes, vtable 0x100090EC) with 0x100 rows
// and an owned background child at +0x542C.
class WS_LIST : public XW_WIDGET
{
public:
    WS_LIST();

    virtual ~WS_LIST()
    {
        delete m_bgChild;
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
    char m_items[0x100][0x40];        // +0x22C .. +0x422B
    RECT_F m_rowRects[0x100];         // +0x422C .. +0x522B
    RECT_F m_rect;                    // +0x522C .. +0x523B
    RECT_F m_normRect;                // +0x523C .. +0x524B
    float m_rowHeight;                // +0x524C
    dword m_bg;                       // +0x5250
    dword m_flags;                    // +0x5254
    dword m_texNormal;                // +0x5258
    dword m_unused25C;                // +0x525C
    dword m_notifyId;                 // +0x5260
    void *m_owner;                    // +0x5264
    dword m_texArrowUp;               // +0x5268
    dword m_texArrowDn;               // +0x526C
    RECT_F m_upRect;                  // +0x5270 .. +0x527F
    RECT_F m_downRect;                // +0x5280 .. +0x528F
    TEXTURED_FACE m_arrowUpFace[6];   // +0x5290 .. +0x534F
    TEXTURED_FACE m_arrowDnFace[6];   // +0x5350 .. +0x540F
    long m_scrollUpPressed;           // +0x5410
    long m_scrollDnPressed;           // +0x5414
    long m_repeatCounter;             // +0x5418
    long m_delayCounter;              // +0x541C
    long m_inside;                    // +0x5420
    long m_enabled;                   // +0x5424
    WIDGET_OBJECT *m_widget;          // +0x5428
    WS_BACKGROUND *m_bgChild;         // +0x542C
};

// The exported XWINDOWS manager (object 0x890 bytes, vtable 0x10009128):
// a 0x100-entry id map and widget array plus a count.
class XWINDOWS : public XW_WIDGET
{
public:
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword a, dword b);
    virtual dword ProcessMessage(dword a, dword b, dword c);
    virtual dword ProcessMessage(LPBYTE pData);

    dword RemoveItem(long id);
    dword MoveItem(long id);
    XW_WIDGET *CreateWidget(const char *name);

    char m_pad[0x74];           // +0x010 .. +0x083
    VAPI *m_api;                // +0x084
    int m_map[0x100];           // +0x088 .. +0x487
    XW_WIDGET *m_items[0x100];  // +0x488 .. +0x887
    long m_count;               // +0x888
    long m_unknown88C;          // +0x88C
};

#endif
