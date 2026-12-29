#ifndef _QUEST_EDITOR_DATA_H_
#define _QUEST_EDITOR_DATA_H_

struct ENGINE_FONT_DATA;

extern char *g_commands[13];
extern dword unk_A064;
extern QUEST_TYPE g_types[26];
extern QUEST_RESOURCE g_resources[26];
extern char *g_questTypes[5];
extern char *g_ranks[7];
extern char *g_menuStrings[4];
extern char g_questTypeNoCondition[13];

extern QUEST_RECORD g_record;
extern ENGINE_FONT_DATA *g_widget;
extern char g_textBuffer[0x104];
extern QUEST_FILE g_questFile;

#endif
