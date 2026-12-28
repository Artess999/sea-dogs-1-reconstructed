#ifndef _FONT_H_
#define _FONT_H_

#include <windows.h>
#include "d_types.h"

class VAPI;
class API2D;

struct FONT_GLYPH
{
    int unk_00;       // +0x00
    unsigned int cx;  // +0x04 (advance width)
    int unk_08;       // +0x08
};

// The manager header and the first font entry share the first 0x38 bytes:
// entry N begins at N * 0xD0C and stores height at +0x38, so glyph 251..255
// of entry N live in the first 0x3C bytes of entry N+1 (and in the tail).
struct FONT_ENTRY
{
    union
    {
        FONT_GLYPH wrap[5];  // +0x00 .. +0x3B

        struct
        {
            byte pad_000[0x38];  // +0x00 .. +0x37
            int height;          // +0x38
        };
    };

    char faceName[0x100];    // +0x03C
    int bold;                // +0x13C
    HFONT font;              // +0x140
    FONT_GLYPH glyphs[251];  // +0x144 .. +0xD07
    int unk_D08;             // +0xD08 .. +0xD0B
};  // size 0xD0C

union FONT_TAIL
{
    FONT_GLYPH wrap[5];  // +0x00 .. +0x3B

    struct
    {
        FONT_GLYPH wrap_251_254[4];  // +0x00 .. +0x2F
        int wrap_255_width;          // +0x30
        int pad_34;                  // +0x34
        int m_fontCount;             // +0x38
    };
};  // size 0x3C

class FONT
{
public:
    FONT(VAPI *api, API2D *api2d);
    ~FONT();

    int FitFont(char *faceName, int size);
    int GetFont(char *faceName, int size);
    int GetFontId(const char *faceName, int size);
    int *MeasureFont(int fontId, const char *str, int *outWidth, int *outHeight);
    int *MeasureText(char *faceName, int size, int flags, const char *chars, int *outWidth, int *outHeight);
    void BlendSurfaces(int destSurface, int sourceSurface);
    void ClipBlit(int surface, RECT *srcRect, RECT *dstRect);

    union
    {
        struct
        {
            VAPI *m_api;      // +0x000
            API2D *m_api2d;   // +0x004
            int m_surface;    // +0x008
            HDC m_hdc;        // +0x00C
            dword unk_10;     // +0x010
            float m_scale;    // +0x014
            int unk_18;       // +0x018
            int unk_1C;       // +0x01C
            int unk_20;       // +0x020
            int m_avgR;       // +0x024
            int m_avgG;       // +0x028
            dword m_avgB;     // +0x02C
            int m_hasAvg;     // +0x030
            void *m_path;     // +0x034 (LOCALIZED_PATH or RansackPath)
        };

        struct
        {
            FONT_ENTRY m_fonts[196];  // +0x00000 .. +0x9FD2F
            FONT_TAIL m_tail;         // +0x9FD30 .. +0x9FD6B
        };
    };
};

#endif
