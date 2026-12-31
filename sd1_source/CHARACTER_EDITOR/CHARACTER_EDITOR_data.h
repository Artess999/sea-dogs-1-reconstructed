#ifndef _CHARACTER_EDITOR_DATA_H_
#define _CHARACTER_EDITOR_DATA_H_

#include "player_types.h"

extern char *g_menuStrings[3];
extern char *g_fieldLabels[CHARACTER_EDITOR_FIELD_COUNT];
extern byte g_fieldFlags[CHARACTER_EDITOR_FIELD_COUNT];
extern char *g_ranks[7];
extern char *g_months[12];
extern char g_textBuffer[CHARACTER_EDITOR_TEXT_CAPACITY];
extern PLAYER g_characterData;

#endif
