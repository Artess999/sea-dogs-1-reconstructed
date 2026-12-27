#ifndef _MENU_PATH_H_
#define _MENU_PATH_H_

#include "path.h"

#include "MENU.h"

// Reference global at 0x1001F7F8 (zero-initialized default value used by
// ResolveTemplate).
extern char g_strDefaultProfileValue[4];

// 0x1000EE30 free helper (implemented in ui_controls.cpp): find a token in a
// string and return the character after it, skipping spaces.
const char *__fastcall FindLayoutToken(const char *str, const char *sub);


#endif
