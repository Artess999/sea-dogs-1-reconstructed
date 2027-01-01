#include "QUEST_EDITOR.h"

extern char *g_commands[QUEST_EDITOR_COMMAND_COUNT];
dword unk_A064 = 0;

char *g_commands[QUEST_EDITOR_COMMAND_COUNT] = {"CLOSE",   "ADD",         "DELETE", "SET FOR", "COMPLETE",
                                                "DESTROY", "PLAY",        "LAUNCH", "CHECK",   "ADVANCE",
                                                "OPEN",    "MESSAGE BOX", "SET"};
QUEST_TYPE g_types[QUEST_EDITOR_QUEST_TYPE_COUNT] = {
    {"Person", "s"},          {"Game", "s"},   {"Ship", "s"},      {"Item", "sl"},      {"Goods", "sl"},
    {"Record", "s"},          {"Quest", "s"},  {"Location", "a"},  {"Expirience", "l"}, {"Module", "s"},
    {"Characteristics", "s"}, {"File", "s"},   {"Rank", "l"},      {"Dialog", "s"},     {"DLink", "s"},
    {"Story line", "s"},      {"String", "s"}, {"Interface", "s"}, {"Playside", "s"},   {"Model", "s"},
    {"Reputation", "l"},      {"DNode", "s"},  {"State", "l"},     {"Officer", "s"},    {"Officer Rank", "l"},
    {"Engine movie", "s"}};
QUEST_RESOURCE g_resources[QUEST_EDITOR_QUEST_TYPE_COUNT] = {{"RESOURCE\\CHARACTERS", "*.mtx"},
                                                             {"null", "*.*"},
                                                             {"RESOURCE\\SHIPS", "*.shp"},
                                                             {"null", "*.*"},
                                                             {"null", "*.*"},
                                                             {"RESOURCE\\DIALOGS\\RECORDS", "*.rcd"},
                                                             {"null", "*.*"},
                                                             {"null", "*.*"},
                                                             {"null", "*.*"},
                                                             {"MODULES", "*.dll"},
                                                             {"null", "*.*"},
                                                             {"null", "*.*"},
                                                             {"null", "*.*"},
                                                             {"RESOURCE\\DIALOGS", "*.dlg"},
                                                             {"null", "*.*"},
                                                             {"RESOURCE\\QUESTS\\", "*.ql"},
                                                             {"null", "*.*"},
                                                             {"MODULES", "*.dll"},
                                                             {"null", "*.*"},
                                                             {"RESOURCE\\MODELS\\CHARACTERS", "*.cff"},
                                                             {"null", "*.*"},
                                                             {"null", "*.*"},
                                                             {"null", "*.*"},
                                                             {"RESOURCE\\CHARACTERS", "*.mtx"},
                                                             {"null", "*.*"},
                                                             {"RESOURCE\\DESC", "*.ani"}};

QUEST_RECORD g_record;
ENGINE_FONT_DATA *g_widget = 0;
char g_textBuffer[QUEST_EDITOR_TEXT_CAPACITY] = "";
QUEST_FILE g_questFile;
