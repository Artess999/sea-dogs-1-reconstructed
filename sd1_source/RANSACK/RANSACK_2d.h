#ifndef _RANSACK_2D_H_
#define _RANSACK_2D_H_

#include "font.h"

#include <windows.h>
#include "api2d.h"
#include <stdio.h>
#include <stdarg.h>
#include "RANSACK.h"
#include "RANSACK_widget.h"

// Global used by 0x1000E160 (background surface Y offset); the other
// 0x10019C08..0x10019C1C globals live in RANSACK.h / 0_globals.cpp.
extern dword g_backgroundOffsetY;

// ---------------------------------------------------------------------------
// Font manager (0x9FD6C bytes).
//
// The manager header and the first font entry share the first 0x38 bytes:
// 0x1000D5E0 indexes the entry array as this + 3340 * index and reads the
// height at entry + 0x38.  Glyph 251..255 of entry N live in the 0x3C-byte
// header of entry N+1 (and in the tail header after entry 195).
// ---------------------------------------------------------------------------

inline int RansackGetFontId(FONT *font, char *face, int size)
{
    return font->GetFontId(face, size);
}

inline void RansackMeasureText(FONT *font, char *face, int size, int flags, const char *chars, int *outWidth,
                               int *outHeight)
{
    font->MeasureText(face, size, flags, chars, outWidth, outHeight);
}

long __cdecl RansackDrawText(FONT *font, char *face, int size, int surface, int x, int y, int flags, int flags2,
                             COLORREF color, const char *fmt, ...);

// ---------------------------------------------------------------------------
// UI_2D manager (0x838 bytes).
// ---------------------------------------------------------------------------
#include "ui_2d.h"

// ---------------------------------------------------------------------------
// 2D / file helpers.
// ---------------------------------------------------------------------------
void __fastcall RansackNoopCallback(void *);              // 0x1000A7A0
int __fastcall RansackRegisterApi2D(API2D *api2d);        // 0x1000E0E0
void __fastcall RansackSetCurrentSurface(dword surface);  // 0x1000E100
void __stdcall RansackSetScale(float sx, float sy);       // 0x1000E110
int __fastcall RansackFileExists(const char *name);       // 0x1000E130
void RansackBlitBackground();                             // 0x1000E160
void __fastcall RansackScaleRect(RECT *rc);               // 0x1000E1F0
BOOL __fastcall RansackGetCursor(POINT *pt);              // 0x1000E240
int __fastcall RansackLoadImageVariant(const char *name, const char *suffix,
                                       const char *prefix);  // 0x1000E250
void RansackReleaseSurfaces();                               // 0x1000E2F0
int __fastcall RansackCreateSurface(RECT *rc);               // 0x1000E350
int __fastcall RansackCreateImage(const char *name,
                                  const char *prefix);  // 0x1000E380
int __fastcall RansackLoadImage(const char *name,
                                const char *prefix);  // 0x1000E430
void __fastcall RansackReadFile(const char *name, void *buf,
                                size_t size);  // 0x1000E580
const char *__fastcall RansackSplitToken(const char *s, char *out,
                                         const char *delim);   // 0x1000E5D0
void __fastcall RansackClipScreenRects(RECT *src, RECT *dst);  // 0x1000E630
void __fastcall RansackClipRects(RECT *src, RECT *dst,
                                 RECT *bounds);                    // 0x1000E780
void __fastcall RansackBlit(int surface, int x, int y, int flag);  // 0x1000E900
void __fastcall RansackBlitImage(int surface, int image, int x, int y,
                                 int flag);  // 0x1000E990
void __fastcall RansackBlitRect(int surface, int image, RECT *rect,
                                int flag);                                                            // 0x1000EA20
void __fastcall RansackBlitRectOffset(int surface, int image, RECT *rect, int dx, int dy, int flag);  // 0x1000EA80
void __fastcall RansackBlitScaled(int surface, int image, RECT *rect, int, int, int flag);            // 0x1000EAF0
void __fastcall RansackBlitRects(int surface, int image, RECT *dst, RECT *src,
                                 int flag);  // 0x1000EB90

#endif
