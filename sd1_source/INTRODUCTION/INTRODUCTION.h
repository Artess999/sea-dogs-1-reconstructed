#ifndef _INTRODUCTION_H_
#define _INTRODUCTION_H_

#include "data_externs.h"
#include "introduction_types.h"

int __fastcall LoadCachedImage(const char * name, const char * prefix);
void __fastcall ClipScreenRects(RECT * src, RECT * dst);
int __fastcall BlitImage(dword surface, int image, RECT * rect, int dx, int dy, int flag);

#endif
