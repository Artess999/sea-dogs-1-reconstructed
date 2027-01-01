#ifndef _MENU_PATH_H_
#define _MENU_PATH_H_

#include "path.h"

#include "MENU.h"

extern char g_strDefaultProfileValue[MENU_INI_DEFAULT_VALUE_CAPACITY];

const char *__fastcall FindLayoutToken(const char *str, const char *sub);

#endif
