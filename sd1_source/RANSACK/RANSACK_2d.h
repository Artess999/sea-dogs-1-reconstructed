#ifndef _RANSACK_2D_H_
#define _RANSACK_2D_H_

#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include "RANSACK.h"
#include "RANSACK_widget.h"

// Global used by 0x1000E160 (background surface Y offset); the other
// 0x10019C08..0x10019C1C globals live in RANSACK.h / 0_globals.cpp.
extern dword dword_10019C10;

// ---------------------------------------------------------------------------
// Engine game info passed by RANSACK_API::v31() (0x1000D5E0).
// ---------------------------------------------------------------------------
struct RANSACK_GAME_INFO
{
    byte unk_00[0x74];      // +0x000 .. +0x073
    char m_name[1];         // +0x074 (localization section name)
};

// ---------------------------------------------------------------------------
// Font manager (0x9FD6C bytes).
//
// The manager header and the first font entry share the first 0x38 bytes:
// 0x1000D5E0 indexes the entry array as this + 3340 * index and reads the
// height at entry + 0x38.  Glyph 251..255 of entry N live in the 0x3C-byte
// header of entry N+1 (and in the tail header after entry 195).
// ---------------------------------------------------------------------------
struct RANSACK_FONT_GLYPH
{
    int cx;                 // +0x00 (advance width)
    int unk_04;             // +0x04
    int unk_08;             // +0x08
};

struct RANSACK_FONT_ENTRY
{
    union
    {
        RANSACK_FONT_GLYPH wrap[5]; // +0x00 .. +0x3B (glyphs 251..255 of previous)
        struct
        {
            byte pad_000[0x38]; // +0x00 .. +0x37
            int  height;        // +0x38
        };
    };
    char faceName[0x100];       // +0x03C .. +0x13B
    int  bold;                  // +0x13C
    HFONT font;                 // +0x140
    int  unk_144;               // +0x144
    RANSACK_FONT_GLYPH glyphs[251]; // +0x148 .. +0xD0B
};

union RANSACK_FONT_TAIL
{
    RANSACK_FONT_GLYPH wrap[5]; // +0x00 .. +0x3B (glyphs 251..255 of entry 195)
    struct
    {
        RANSACK_FONT_GLYPH wrap_251_254[4]; // +0x00 .. +0x2F
        int wrap_255_width;                 // +0x30
        int pad_34;                         // +0x34
        int fontCount;                      // +0x38
    };
};

class RansackFont
{
public:
    RansackFont(RANSACK_API * api, RANSACK_API2D * api2d);
    ~RansackFont();

    int  GetFont(char * faceName, int size);                    // 0x1000D5E0
    int  GetFontId(const char * faceName, int size);            // 0x1000DD00
    int * MeasureFont(int fontId, const char * str,
                      int * outWidth, int * outHeight);         // 0x1000DD20
    int * MeasureText(char * faceName, int size, int a4,
                      const char * chars,
                      int * outWidth, int * outHeight);         // 0x1000DC40
    void BlendSurfaces(int a2, int a3);                         // 0x1000D090
    void ClipBlit(int surface, RECT * a3, RECT * a4);           // 0x1000D330

    union
    {
        struct
        {
            RANSACK_API *   m_api;     // +0x000
            RANSACK_API2D * m_api2d;   // +0x004
            dword m_surface;           // +0x008
            HDC   m_hdc;               // +0x00C
            dword unk_10;              // +0x010
            float m_scale;             // +0x014
            int   m_18;                // +0x018
            int   m_1C;                // +0x01C
            int   m_20;                // +0x020
            int   m_avgR;              // +0x024
            int   m_avgG;              // +0x028
            int   m_avgB;              // +0x02C
            int   m_hasAvg;            // +0x030
            RansackPath * m_path;      // +0x034
        };
        struct
        {
            RANSACK_FONT_ENTRY m_fonts[196]; // +0x00000 .. +0x9FD2F
            RANSACK_FONT_TAIL  m_tail;       // +0x9FD30 .. +0x9FD6B
        };
    };
};

inline int RansackGetFontId(RansackFont * font, char * face, int size)
{
    return font->GetFontId(face, size);
}

inline void RansackMeasureText(RansackFont * font, char * face, int size,
                               int a4, const char * chars,
                               int * outWidth, int * outHeight)
{
    font->MeasureText(face, size, a4, chars, outWidth, outHeight);
}

long __cdecl RansackDrawText(RansackFont * font, char * face, int size,
                             int surface, int x, int y, int flags, int flags2,
                             COLORREF color, const char * fmt, ...);

// ---------------------------------------------------------------------------
// Edit box / scroll widget (0x1BC bytes, vtable 0x10017278).
// Layout after the 0x17C-byte RansackControl base.
// ---------------------------------------------------------------------------
class RansackEditBox : public RansackControl
{
public:
    RansackEditBox();                                           // 0x1000DDF0
    int Setup(int a2, RECT * rc, int a4, int a5, int a6);       // 0x1000DE10
    int Reset();                                                // 0x1000DDD0
    int UpdateScrollBar();                                      // 0x1000DEB0
    int SetPageSize(int a2);                                    // 0x1000DFD0
    int SetScrollPos(int a2);                                   // 0x1000DFF0
    int SetScrollRange(int a2, int a3, int a4);                 // 0x1000E070

    virtual void GetCallback();                                 // slot 1 0x1000A7A0
    virtual int Process(POINT * pt, int a3, int a4, int a5);    // slot 2 0x1000E0D0
    virtual int SetActive(int v);                               // slot 4 0x1000DEA0

    int unk_17C;                // +0x17C
    int unk_180;                // +0x180
    int m_scrollPos;            // +0x184
    int m_scrollMin;            // +0x188
    int m_scrollMax;            // +0x18C
    int m_thumbSize;            // +0x190
    int m_thumbPos;             // +0x194
    int m_pageSize;             // +0x198
    RansackButton * m_scrollUp; // +0x19C
    RansackButton * m_scrollDown; // +0x1A0
    int unk_1A4;                // +0x1A4
    int m_visible;              // +0x1A8
    int unk_1AC;                // +0x1AC
    int unk_1B0;                // +0x1B0
    int m_1B4;                  // +0x1B4
    int m_dirty;                // +0x1B8
};

// ---------------------------------------------------------------------------
// Ransack2D manager (0x838 bytes).
// ---------------------------------------------------------------------------
class Ransack2D
{
public:
    Ransack2D(RANSACK_API * api, void * cookie);                // 0x1000C6B0
    ~Ransack2D();                                               // 0x1000C750

    void SetViewport(int x, int y);                             // 0x1000C7B0
    RansackButton * CreateButton(int a2, RECT * rc,
                                 int a4, int a5, int a6, int a7); // 0x1000C7D0
    RansackTextPanel * CreateTextPanel(int a2, RECT * rc,
                                       RansackFont * font,
                                       const char * fontName, int fontSize,
                                       int surface, int callback,
                                       int user);               // 0x1000C870
    RansackEditBox * CreateEditBox(int a2, RECT * rc,
                                   int a4, int a5, int a6);     // 0x1000C910
    void AttachEditBoxButtons(RansackEditBox * edit,
                              RECT * rc1, RECT * rc2,
                              int a5, int a6);                  // 0x1000C9B0
    int Reset();                                                // 0x1000CB30
    int SetModal(int mode);                                     // 0x1000CB90
    int ProcessEvent(POINT * pt, int event, int a4, int a5);    // 0x1000CC50

    RANSACK_API * m_api;            // +0x000
    void * m_owner;                 // +0x004 (passed to controls; not set by ctor)
    int m_closeFlag;                // +0x008
    int m_drawX;                    // +0x00C
    int m_drawY;                    // +0x010
    int m_moveX;                    // +0x014
    int m_moveY;                    // +0x018
    RansackControl * m_widgets[512]; // +0x01C .. +0x81B
    int m_widgetCount;              // +0x81C
    int m_active;                   // +0x820
    int m_viewportX;                // +0x824
    int m_viewportY;                // +0x828
    int m_mouseDown;                // +0x82C
    int m_modal;                    // +0x830
    union
    {
        void * m_cookie;            // +0x834
        void (__fastcall * m_callback)(Ransack2D * self, int arg);
    };
};

// ---------------------------------------------------------------------------
// 2D / file helpers.
// ---------------------------------------------------------------------------
int   __fastcall RansackRegisterApi2D(RANSACK_API2D * api2d);   // 0x1000E0E0
void  __fastcall RansackSetCurrentSurface(dword surface);       // 0x1000E100
void  __stdcall  RansackSetScale(float sx, float sy);           // 0x1000E110
int   __fastcall RansackFileExists(const char * name);          // 0x1000E130
void  RansackBlitBackground();                                  // 0x1000E160
void  __fastcall RansackScaleRect(RECT * rc);                   // 0x1000E1F0
BOOL  __fastcall RansackGetCursor(POINT * pt);                  // 0x1000E240
int   __fastcall RansackLoadImageVariant(const char * name,
                                         const char * suffix,
                                         const char * prefix);  // 0x1000E250
void  RansackReleaseSurfaces();                                 // 0x1000E2F0
int   __fastcall RansackCreateSurface(RECT * rc);               // 0x1000E350
int   __fastcall RansackCreateImage(const char * name,
                                    const char * prefix);       // 0x1000E380
int   __fastcall RansackLoadImage(const char * name,
                                  const char * prefix);         // 0x1000E430
FILE * __fastcall RansackReadFile(const char * name, void * buf,
                                  size_t size);                 // 0x1000E580
const char * __fastcall RansackSplitToken(const char * s, char * out,
                                          const char * delim);  // 0x1000E5D0
void  __fastcall RansackClipScreenRects(RECT * src, RECT * dst); // 0x1000E630
void  __fastcall RansackClipRects(RECT * src, RECT * dst,
                                  RECT * bounds);               // 0x1000E780
int   __fastcall RansackBlit(int surface, int x, int y, int flag); // 0x1000E900
int   __fastcall RansackBlitImage(int surface, int image, int x, int y,
                                  int flag);                    // 0x1000E990
int   __fastcall RansackBlitRect(int surface, int image, RECT * rect,
                                 int flag);                     // 0x1000EA20
int   __fastcall RansackBlitRectOffset(int surface, int image, RECT * rect,
                                       int dx, int dy, int flag); // 0x1000EA80
int   __fastcall RansackBlitScaled(int surface, int image, RECT * rect,
                                   int a4, int a5, int flag);   // 0x1000EAF0
int   __fastcall RansackBlitRects(int surface, int image,
                                  RECT * dst, RECT * src,
                                  int flag);                    // 0x1000EB90

// ---------------------------------------------------------------------------
// UI manager (global unk_1001A840) helpers.  The managed objects are
// RansackWindow instances (see RANSACK_win.h); they are kept as void* here
// because RANSACK_UI_MANAGER::widgets is void*[16].
// ---------------------------------------------------------------------------
void __fastcall RansackUiAdd(RANSACK_UI_MANAGER * ui, void * widget); // 0x1000EBF0
int  __fastcall RansackUiRemove(RANSACK_UI_MANAGER * ui, void * widget); // 0x1000EC70
int  __fastcall RansackUiUpdate(RANSACK_UI_MANAGER * ui);       // 0x1000ECF0
int  __fastcall RansackUiMouseMove(RANSACK_UI_MANAGER * ui, int a2); // 0x1000EDD0
int  __fastcall RansackUiNotify(RANSACK_UI_MANAGER * ui, int a2); // 0x1000EEA0
void __fastcall RansackUiBringToFront(RANSACK_UI_MANAGER * ui, int index); // 0x1000EEE0
int  __fastcall RansackUiDispatch(RANSACK_UI_MANAGER * ui, int event,
                                  int a3, int a4);              // 0x1000EF50

#endif
