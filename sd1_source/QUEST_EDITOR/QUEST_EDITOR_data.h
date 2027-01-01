#ifndef _QUEST_EDITOR_DATA_H_
#define _QUEST_EDITOR_DATA_H_

#define QUEST_EDITOR_TEXT_CAPACITY 260
struct ENGINE_FONT_DATA;

extern char *g_commands[QUEST_EDITOR_COMMAND_COUNT];
extern dword unk_A064;
extern QUEST_TYPE g_types[QUEST_EDITOR_QUEST_TYPE_COUNT];
extern QUEST_RESOURCE g_resources[QUEST_EDITOR_QUEST_TYPE_COUNT];
extern char g_questPathFormatCreate[6];
extern char g_questPathFormatOpen[6];
extern char g_questPathFormatHeaderRead[6];
extern char g_questPathFormatHeaderWrite[6];
extern char *g_questTypes[QUEST_EDITOR_CONDITION_COUNT];
extern char *g_ranks[QUEST_EDITOR_RANK_COUNT];
extern char *g_menuStrings[QUEST_EDITOR_MENU_COUNT];

extern QUEST_RECORD g_record;
extern ENGINE_FONT_DATA *g_widget;
extern char g_textBuffer[QUEST_EDITOR_TEXT_CAPACITY];
extern QUEST_FILE g_questFile;

#endif
