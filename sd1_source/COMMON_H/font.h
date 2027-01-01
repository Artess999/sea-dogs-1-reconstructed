#ifndef _FONT_H_
#define _FONT_H_

#include <windows.h>
#include "d_types.h"

#define FONT_FACE_NAME_CAPACITY 256

#define FONT_GLYPH_COUNT 251
#define FONT_WRAP_GLYPH_COUNT 4
#define FONT_CAPACITY 196
class VAPI;
class API2D;

struct FONT_GLYPH
{
    int unk_00;
    unsigned int cx;
    int unk_08;
};

struct FONT_ENTRY
{
    union
    {
        FONT_GLYPH wrap[5];

        struct
        {
            byte pad_000[0x38];
            int height;
        };
    };

    char faceName[FONT_FACE_NAME_CAPACITY];
    int bold;
    HFONT font;
    FONT_GLYPH glyphs[FONT_GLYPH_COUNT];
    int unk_D08;
};

union FONT_TAIL
{
    FONT_GLYPH wrap[5];

    struct
    {
        FONT_GLYPH m_wrapGlyphs[FONT_WRAP_GLYPH_COUNT];
        int m_lastGlyphWidth;
        int pad_34;
        int m_fontCount;
    };
};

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
            VAPI *m_api;
            API2D *m_api2d;
            int m_surface;
            HDC m_hdc;
            dword unk_10;
            float m_scale;
            int unk_18;
            int unk_1C;
            int unk_20;
            int m_avgR;
            int m_avgG;
            dword m_avgB;
            int m_hasAvg;
            void *m_path;
        };

        struct
        {
            FONT_ENTRY m_fonts[FONT_CAPACITY];
            FONT_TAIL m_tail;
        };
    };
};

#endif
