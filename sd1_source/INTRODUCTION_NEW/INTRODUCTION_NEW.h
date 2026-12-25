#ifndef _INTRODUCTION_NEW_H_
#define _INTRODUCTION_NEW_H_

#include "data_externs.h"
#include "introduction_types.h"

long __cdecl IntroDrawText(INTRO_FONT *font, char *face, int size, int surface, int x, int y, int flags, int flags2,
                           COLORREF color, char *fmt, ...);
extern "C" void __fastcall IgnoreTextNotify(void *widget, dword user);

#endif
