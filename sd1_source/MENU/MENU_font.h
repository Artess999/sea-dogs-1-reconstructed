#ifndef _MENU_FONT_H_
#define _MENU_FONT_H_

#include "font.h"

#include "MENU.h"
#include "api2d.h"
#include "MENU_path.h"

LONG __cdecl MenuDrawText(FONT *font, char *face, int size, int surface, int x, int y, int flags, int flags2,
                          COLORREF color, const char *fmt, ...);  // 0x10FB0

#endif
