#ifndef _XWINDOWS_H_
#define _XWINDOWS_H_

#include <windows.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// One textured face of a background/list box. Same layout as the standalone
// WS_BACKGROUND/WS_LIST versions: the colour loop writes u/v/color/back, the
// layout helpers write x/y and the face expansion writes a/b.
struct XW_FACE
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

// One band quad: x/y are the live corners written by QuadBand, x2/y2 the
// initial texture corners written by QuadInit.
struct XW_QUAD
{
    float x;         // +0x00
    float y;         // +0x04
    float u;         // +0x08
    float v;         // +0x0C
    dword color;     // +0x10
    dword back;      // +0x14
    float x2;        // +0x18
    float y2;        // +0x1C
};

// Common widget prefix: the id/counter fields the manager uses to identify
// and order the window objects. No new virtuals, so the v1 nine-slot table is
// unchanged.
class XW_WIDGET : public Entity
{
public:
    dword m_id;              // +0x004
    dword m_unused08;        // +0x008
    dword m_visible;         // +0x00C
};

// The background widget (object 0xA18 bytes, vtable 0x10009098). The layout
// matches WS_BACKGROUND's object.
class WS_BACKGROUND : public XW_WIDGET
{
public:
    WS_BACKGROUND();

    virtual dword Init(void * api);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    void DrawBorders();
    void DrawFrame();
    void Faces(dword a, dword b);
    void QuadInit();
    void QuadBand();
    void DrawQuads();

    char  m_pad[0x0C];       // +0x010 .. +0x01B
    long  m_level;           // +0x01C
    char  m_pad2[0x64];      // +0x020 .. +0x083
    VAPI * m_api;            // +0x084
    SERVICE * m_service;     // +0x088
    long  m_width;           // +0x08C
    long  m_height;          // +0x090
    dword m_texture0;        // +0x094
    dword m_texture1;        // +0x098
    dword m_texture2;        // +0x09C
    RECT_F m_area;           // +0x0A0
    XW_FACE m_face[6];       // +0x0B0 .. +0x16F
    XW_FACE m_face2[6];      // +0x170 .. +0x22F
    XW_FACE m_face3[6];      // +0x230 .. +0x2EF
    dword m_font;            // +0x2F0
    char  m_text[0x104];     // +0x2F4 .. +0x3F7
    dword m_border;          // +0x3F8
    XW_QUAD m_quad[48];      // +0x3FC .. +0x9FB
    float m_k;               // +0x9FC
    long  m_textOn;          // +0xA00
    dword m_flags;           // +0xA04
    long  m_altTexture;      // +0xA08
    long  m_current;         // +0xA0C
    long  m_enabled;         // +0xA10
    WIDGET_OBJECT * m_widget; // +0xA14
};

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

    virtual dword Init(void * api);
    virtual dword f4(dword delta, dword b);
    virtual dword f5(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(MESSAGE * message);

    void Draw();
    void UpdateHoverFace(long index);
    void UpdateSelectedFace(long index);
    void LayoutArrows();
    void DrawArrows();

    char  m_pad[0x74];          // +0x010 .. +0x083
    VAPI * m_api;               // +0x084
    SERVICE * m_service;        // +0x088
    dword m_texGray;            // +0x08C
    long  m_selected;           // +0x090
    XW_FACE m_faceNormal[6];    // +0x094 .. +0x153
    XW_FACE m_faceSelected[6];  // +0x154 .. +0x213
    dword m_font;               // +0x214
    dword m_fontDim;            // +0x218
    long  m_count;              // +0x21C
    long  m_hover;              // +0x220
    long  m_visibleRows;        // +0x224
    long  m_first;              // +0x228
    char  m_items[0x100][0x40]; // +0x22C .. +0x422B
    RECT_F m_rowRects[0x100];   // +0x422C .. +0x522B
    RECT_F m_rect;              // +0x522C .. +0x523B
    RECT_F m_normRect;          // +0x523C .. +0x524B
    float m_rowHeight;          // +0x524C
    dword m_bg;                 // +0x5250
    dword m_flags;              // +0x5254
    dword m_texNormal;          // +0x5258
    dword m_unused25C;          // +0x525C
    dword m_notifyId;           // +0x5260
    void * m_owner;             // +0x5264
    dword m_texArrowUp;         // +0x5268
    dword m_texArrowDn;         // +0x526C
    RECT_F m_upRect;            // +0x5270 .. +0x527F
    RECT_F m_downRect;          // +0x5280 .. +0x528F
    XW_FACE m_arrowUpFace[6];   // +0x5290 .. +0x534F
    XW_FACE m_arrowDnFace[6];   // +0x5350 .. +0x540F
    long  m_scrollUpPressed;    // +0x5410
    long  m_scrollDnPressed;    // +0x5414
    long  m_repeatCounter;      // +0x5418
    long  m_delayCounter;       // +0x541C
    long  m_inside;             // +0x5420
    long  m_enabled;            // +0x5424
    WIDGET_OBJECT * m_widget;   // +0x5428
    WS_BACKGROUND * m_bgChild;  // +0x542C
};

// The exported XWINDOWS manager (object 0x890 bytes, vtable 0x10009128):
// a 0x100-entry id map and widget array plus a count.
class XWINDOWS : public XW_WIDGET
{
public:
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    dword RemoveItem(long id);
    dword MoveItem(long id);
    XW_WIDGET * CreateWidget(const char * name);

    char  m_pad[0x74];          // +0x010 .. +0x083
    VAPI * m_api;               // +0x084
    int   m_map[0x100];         // +0x088 .. +0x487
    XW_WIDGET * m_items[0x100]; // +0x488 .. +0x887
    long  m_count;              // +0x888
    long  m_unknown88C;         // +0x88C
};

#endif
