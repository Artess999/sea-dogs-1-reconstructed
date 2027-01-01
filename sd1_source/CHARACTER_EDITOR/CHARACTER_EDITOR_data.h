#ifndef _CHARACTER_EDITOR_DATA_H_
#define _CHARACTER_EDITOR_DATA_H_

#include "player_types.h"

extern char *g_menuStrings[CHARACTER_EDITOR_MENU_COUNT];
extern char *g_fieldLabels[CHARACTER_EDITOR_FIELD_COUNT];
extern byte g_fieldFlags[CHARACTER_EDITOR_FIELD_COUNT];
extern char *g_ranks[CHARACTER_EDITOR_RANK_COUNT];
extern char *g_months[GAME_MONTH_COUNT];
extern char g_textBuffer[CHARACTER_EDITOR_TEXT_CAPACITY];
extern PLAYER g_characterData;

#endif
