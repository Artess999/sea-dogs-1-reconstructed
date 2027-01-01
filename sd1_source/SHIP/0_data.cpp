#include <windows.h>
#include "log.h"
#include "SHIP.h"
char *g_months[GAME_MONTH_COUNT] = {"January", "February", "March",     "April",   "May",      "June",
                                    "July",    "August",   "September", "October", "November", "December"};
char g_iniHashDelimiter[] = "#";

LOG *g_log;
int g_waveOffsetRaw;
char g_defErrorBuffer[SHIP_DEF_ERROR_CAPACITY];
char g_defaultEnemyName[SHIP_DEFAULT_NAME_CAPACITY];
char g_defaultEntityName[SHIP_DEFAULT_NAME_CAPACITY];
char g_controlsBuffer[SHIP_CONTROLS_BUFFER_CAPACITY];
char g_pathLogic[SHIP_PATH_PART_CAPACITY];
char g_pathSub[SHIP_PATH_PART_CAPACITY];
char g_avoidRangeNeedsInit = 1;
float g_avoidRangeTable[SHIP_FIRE_RANGE_TIER_COUNT][SHIP_FIRE_RANGE_TIER_COUNT];
char g_strIniDefaultValue[SHIP_INI_DEFAULT_VALUE_CAPACITY];
char g_strFormatLong[] = "l";
