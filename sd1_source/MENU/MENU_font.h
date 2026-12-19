#ifndef _MENU_FONT_H_
#define _MENU_FONT_H_

#include "MENU.h"
#include "api2d.h"
#include "MENU_path.h"

struct MENU_FONT_GLYPH
{
    int cx;                 // +0x00
    int unk_04;             // +0x04
    int unk_08;             // +0x08
};

struct MENU_FONT_ENTRY
{
    union
    {
        MENU_FONT_GLYPH wrap[5]; // +0x00 .. +0x3B
        struct
        {
            byte pad_000[0x38];  // +0x00 .. +0x37
            int  height;         // +0x38
        };
    };
    char faceName[0x100];       // +0x03C
    int  bold;                  // +0x13C
    HFONT font;                 // +0x140
    int  unk_144;               // +0x144
    MENU_FONT_GLYPH glyphs[251]; // +0x148 .. +0xD0B
};

union MENU_FONT_TAIL
{
    MENU_FONT_GLYPH wrap[5];
    struct
    {
        MENU_FONT_GLYPH wrap_251_254[4];
        int wrap_255_width;
        int pad_34;
        int fontCount;
    };
};

class MenuFont
{
public:
    MenuFont(VAPI * api, API2D * api2d);              // 0x10BE0
    ~MenuFont();                                             // 0x10CD0

    int GetFont(char * faceName, int size);                  // 0x10D50
    int GetFontId(const char * faceName, int size);          // 0x11470
    int * MeasureFont(int fontId, const char * str, int * outWidth, int * outHeight); // 0x11490
    int * MeasureText(char * faceName, int size, int a4, const char * chars,
                      int * outWidth, int * outHeight);      // 0x113B0
    void BlendSurfaces(int a2, int a3);                      // 0x10800
    void ClipBlit(int surface, RECT * a3, RECT * a4);        // 0x10AA0

    union
    {
        struct
        {
            VAPI *   m_api;     // +0x000
            API2D * m_api2d;   // +0x004
            dword m_surface;       // +0x008
            HDC   m_hdc;           // +0x00C
            dword unk_10;          // +0x010
            float m_scale;         // +0x014
            int   m_18;            // +0x018
            int   m_1C;            // +0x01C
            int   m_20;            // +0x020
            int   m_avgR;          // +0x024
            int   m_avgG;          // +0x028
            int   m_avgB;          // +0x02C
            int   m_hasAvg;        // +0x030
            MenuPath * m_path;     // +0x034
        };
        struct
        {
            MENU_FONT_ENTRY m_fonts[196]; // +0x00000 .. +0x9FD2F
            MENU_FONT_TAIL  m_tail;       // +0x9FD30 .. +0x9FD6B
        };
    };
};

LONG __cdecl MenuDrawText(MenuFont * font, char * face, int size,
                          int surface, int x, int y, int flags, int flags2,
                          COLORREF color, const char * fmt, ...); // 0x10FB0

#endif
