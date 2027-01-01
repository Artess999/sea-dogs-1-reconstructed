#include <windows.h>
#include "CANNON.h"

char g_cannonballs[CANNON_AMMO_TYPE_COUNT][CANNON_AMMO_NAME_CAPACITY] = {"Cannonballs", "Grapes", "Knippels", "Bombs"};
char *g_months[GAME_MONTH_COUNT] = {"January", "February", "March",     "April",   "May",      "June",
                                    "July",    "August",   "September", "October", "November", "December"};
char g_strDefaultValue[2] = "0";
