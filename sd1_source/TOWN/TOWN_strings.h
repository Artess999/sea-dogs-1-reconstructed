#ifndef _TOWN_STRINGS_H_
#define _TOWN_STRINGS_H_

#include "ui_types.h"

#define TOWN_FRAME_IMAGE_COUNT 32
#define TOWN_FRAME_IMAGE_COLUMN_COUNT 8
#define TOWN_FRAME_LINE_NAME_COUNT 8
#define TOWN_DECOR_IMAGE_COUNT 10
#define TOWN_DECOR_IMAGE_COLUMN_COUNT 8
#define TOWN_DECOR_NAME_COUNT 7
#define TOWN_FRAME_LINE_NAME_CAPACITY 16
#define TOWN_DECOR_NAME_CAPACITY 16
extern char g_strButtonImageSuffixes[UI_BUTTON_SUFFIX_COUNT][UI_BUTTON_SUFFIX_CAPACITY];
extern char g_strJonhGorynuch[14];
extern char g_frameLineNames[TOWN_FRAME_LINE_NAME_COUNT][TOWN_FRAME_LINE_NAME_CAPACITY];
extern char g_strDecorNames[TOWN_DECOR_NAME_COUNT][TOWN_DECOR_NAME_CAPACITY];
extern char g_strResourceIniTownIni[22];

extern char g_strZero[2];
#endif
