#ifndef _INTRODUCTION_H_
#define _INTRODUCTION_H_

#include "data_externs.h"
#include "introduction_types.h"

#define INTRODUCTION_LINEBREAK_PAIR_LENGTH 2

long __cdecl IntroDrawText(FONT *font, char *face, int size, int surface, int x, int y, int flags, int flags2,
                           COLORREF color, char *fmt, ...);
int __fastcall LoadCachedImage(const char *name, const char *prefix);
void __fastcall ClipScreenRects(RECT *src, RECT *dst);
int __fastcall BlitImage(dword surface, int image, RECT *rect, int dx, int dy, int blendFlags);

extern "C" void __fastcall IgnoreTextNotify(void *widget, dword user);

#endif
