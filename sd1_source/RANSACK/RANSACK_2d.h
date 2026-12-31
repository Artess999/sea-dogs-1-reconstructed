#ifndef _RANSACK_2D_H_
#define _RANSACK_2D_H_

#include "font.h"

#include <windows.h>
#include "api2d.h"
#include <stdio.h>
#include <stdarg.h>
#include "RANSACK.h"
#include "RANSACK_widget.h"

extern dword g_backgroundOffsetY;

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

#include "ui_2d.h"

void __fastcall RansackNoopCallback(void *);
int __fastcall RansackRegisterApi2D(API2D *api2d);
void __fastcall RansackSetCurrentSurface(dword surface);
void __stdcall RansackSetScale(float sx, float sy);
int __fastcall RansackFileExists(const char *name);
void RansackBlitBackground();
void __fastcall RansackScaleRect(RECT *rect);
BOOL __fastcall RansackGetCursor(POINT *point);
int __fastcall RansackLoadImageVariant(const char *name, const char *suffix, const char *prefix);
void RansackReleaseSurfaces();
int __fastcall RansackCreateSurface(RECT *rect);
int __fastcall RansackCreateImage(const char *name, const char *prefix);
int __fastcall RansackLoadImage(const char *name, const char *prefix);
void __fastcall RansackReadFile(const char *name, void *destinationBuffer, size_t size);
const char *__fastcall RansackSplitToken(const char *source, char *out, const char *delim);
void __fastcall RansackClipScreenRects(RECT *src, RECT *dst);
void __fastcall RansackClipRects(RECT *src, RECT *dst, RECT *bounds);
void __fastcall RansackBlit(int surface, int x, int y, int blendFlags);
void __fastcall RansackBlitImage(int surface, int image, int x, int y, int blendFlags);
void __fastcall RansackBlitRect(int surface, int image, RECT *rect, int blendFlags);
void __fastcall RansackBlitRectOffset(int surface, int image, RECT *rect, int dx, int dy, int blendFlags);
void __fastcall RansackBlitScaled(int surface, int image, RECT *rect, int, int, int blendFlags);
void __fastcall RansackBlitRects(int surface, int image, RECT *dst, RECT *src, int blendFlags);

#endif
