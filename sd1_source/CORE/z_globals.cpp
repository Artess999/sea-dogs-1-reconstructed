#include <windows.h>
#include "CORE.h"

char NewFileName[MAX_PATH];
char g_defaultIniValue[CORE_INI_DEFAULT_VALUE_CAPACITY];

void __cdecl CORE_Trace(void *self, const char *fmt, ...)
{
}

char *g_eventNames[CORE_EVENT_NAME_COUNT] = {
    "level_up",         "game_saved",     "game_paused",   "game_unpaused", "exp_points", "journal",
    "got_item",         "lost_item",      "got_gold",      "lost_gold",     "got_goods",  "lost_goods",
    "island_opened",    "officer_joined", "officer_leave", "joined",        "leave",      "reputations_up",
    "reputations_down", "got_ship",       "open_sea",      "street",        "tavern",     "store",
    "shipyard",         "townhall",       "fort"};
