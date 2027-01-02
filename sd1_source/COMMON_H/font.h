#ifndef _FONT_H_
#define _FONT_H_

#include <windows.h>
#include "d_types.h"

#define FONT_FACE_NAME_CAPACITY 256

#define FONT_GLYPH_COUNT 251
#define FONT_WRAP_GLYPH_COUNT 4
#define FONT_SPILL_GLYPH_COUNT 5
#define FONT_CHAR_COUNT (FONT_GLYPH_COUNT + FONT_SPILL_GLYPH_COUNT)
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
        FONT_GLYPH wrap[FONT_SPILL_GLYPH_COUNT];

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

    unsigned int GetSpillGlyphWidth(int spillIndex) const
    {
        return static_cast<unsigned int>(wrap[spillIndex].unk_00);
    }

    void SetSpillGlyphWidth(int spillIndex, unsigned int width)
    {
        wrap[spillIndex].unk_00 = static_cast<int>(width);
    }
};

union FONT_TAIL
{
    FONT_GLYPH wrap[FONT_SPILL_GLYPH_COUNT];

    struct
    {
        FONT_GLYPH m_wrapGlyphs[FONT_WRAP_GLYPH_COUNT];
        int m_lastGlyphWidth;
        int pad_34;
        int m_fontCount;
    };

    unsigned int GetSpillGlyphWidth(int spillIndex) const
    {
        if (spillIndex < FONT_WRAP_GLYPH_COUNT)
        {
            return static_cast<unsigned int>(m_wrapGlyphs[spillIndex].unk_00);
        }
        return static_cast<unsigned int>(m_lastGlyphWidth);
    }

    void SetSpillGlyphWidth(int spillIndex, unsigned int width)
    {
        if (spillIndex < FONT_WRAP_GLYPH_COUNT)
        {
            m_wrapGlyphs[spillIndex].unk_00 = static_cast<int>(width);
        }
        else
        {
            m_lastGlyphWidth = static_cast<int>(width);
        }
    }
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

    unsigned int GetGlyphWidth(int fontIndex, int charCode) const
    {
        if (fontIndex < 0 || fontIndex >= FONT_CAPACITY || charCode < 0 || charCode >= FONT_CHAR_COUNT)
        {
            return 0;
        }
        if (charCode < FONT_GLYPH_COUNT)
        {
            return m_fonts[fontIndex].glyphs[charCode].cx;
        }
        int spillIndex = charCode - FONT_GLYPH_COUNT;
        if (fontIndex + 1 < FONT_CAPACITY)
        {
            return m_fonts[fontIndex + 1].GetSpillGlyphWidth(spillIndex);
        }
        return m_tail.GetSpillGlyphWidth(spillIndex);
    }

    void SetGlyphWidth(int fontIndex, int charCode, unsigned int width)
    {
        if (fontIndex < 0 || fontIndex >= FONT_CAPACITY || charCode < 0 || charCode >= FONT_CHAR_COUNT)
        {
            return;
        }
        if (charCode < FONT_GLYPH_COUNT)
        {
            m_fonts[fontIndex].glyphs[charCode].cx = width;
            return;
        }
        int spillIndex = charCode - FONT_GLYPH_COUNT;
        if (fontIndex + 1 < FONT_CAPACITY)
        {
            m_fonts[fontIndex + 1].SetSpillGlyphWidth(spillIndex, width);
        }
        else
        {
            m_tail.SetSpillGlyphWidth(spillIndex, width);
        }
    }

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
