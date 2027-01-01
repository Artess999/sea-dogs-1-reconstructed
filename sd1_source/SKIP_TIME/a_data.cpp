#include <windows.h>
#include "SKIP_TIME.h"

char g_defaultFieldValue[2] = "0";

char *g_months[GAME_MONTH_COUNT] = {
    "January", "February", "March",     "April",   "May",      "June",
    "July",    "August",   "September", "October", "November", "December",
};

char g_monthTable[GAME_MONTH_TABLE_ROW_COUNT][GAME_MONTH_NAME_CAPACITY] = {
    "",     "January", "February",  "March",   "April",    "May",     "July",
    "June", "August",  "September", "October", "November", "December"};
