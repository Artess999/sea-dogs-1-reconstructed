#include <windows.h>
#include "log.h"
#include "SHIP.h"
char *g_months[GAME_MONTH_COUNT] = {"January", "February", "March",     "April",   "May",      "June",
                                    "July",    "August",   "September", "October", "November", "December"};
char g_iniHashDelimiter[2] = "#";

LOG *g_log;
int g_waveOffsetRaw;
char g_defErrorBuffer[SHIP_DEF_ERROR_CAPACITY];
char g_defaultEnemyName[4];
char g_defaultEntityName[4];
char g_controlsBuffer[4];
char g_pathLogic[4];
char g_pathSub[4];
char g_avoidRangeNeedsInit = 1;
float g_avoidRangeTable[SHIP_FIRE_RANGE_TIER_COUNT][SHIP_FIRE_RANGE_TIER_COUNT];
char g_strIniDefaultValue[12];
char g_strFormatLong[2] = "l";
