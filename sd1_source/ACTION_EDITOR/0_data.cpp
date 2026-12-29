// ACTION_EDITOR module static data in reference address order.
#include "ACTION_EDITOR.h"

char *g_commands[13] = {"CLOSE",  "ADD",   "DELETE",  "SET FOR", "COMPLETE",    "DESTROY", "PLAY",
                        "LAUNCH", "CHECK", "ADVANCE", "OPEN",    "MESSAGE BOX", "SET"};
QUEST_TYPE g_types[26] = {
    {"Person", "s"},          {"Game", "s"},   {"Ship", "s"},      {"Item", "sl"},      {"Goods", "sl"},
    {"Record", "s"},          {"Quest", "s"},  {"Location", "a"},  {"Expirience", "l"}, {"Module", "s"},
    {"Characteristics", "s"}, {"File", "s"},   {"Rank", "l"},      {"Dialog", "s"},     {"DLink", "s"},
    {"Story line", "s"},      {"String", "s"}, {"Interface", "s"}, {"Playside", "s"},   {"Model", "s"},
    {"Reputation", "l"},      {"DNode", "s"},  {"State", "l"},     {"Officer", "s"},    {"Officer Rank", "l"},
    {"Engine movie", "s"}};
QUEST_RESOURCE g_resources[26] = {{"RESOURCE\\CHARACTERS", "*.mtx"},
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
char *g_menuStrings[4] = {g_menuDeleteLabel, " Save ", " New ", " Exit "};
char g_menuDeleteLabel[9] = " Delete ";
