#include <windows.h>
#include "log.h"
#include "SHIP.h"
char g_iniHashDelimiter[4] = "#";

// Module data block 0x1001D040..0x1001D7FF.

// Module BSS / mutable data.
LOG *g_log;
int g_waveOffsetRaw;
char g_defErrorBuffer[256];
char g_defaultEnemyName[4];
char g_defaultEntityName[4];
char g_controlsBuffer[4];
char g_pathLogic[4];
char g_pathSub[4];
char g_avoidRangeNeedsInit = 1;
float g_avoidRangeTable[16];
char g_strIniDefaultValue[12];
char g_strFormatLong[4] = "l";
