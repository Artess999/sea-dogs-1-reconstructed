#include <windows.h>
#include "SQUAD_CONTROL.h"

char *g_monthNames[GAME_MONTH_COUNT] = {"January", "February", "March",     "April",   "May",      "June",
                                        "July",    "August",   "September", "October", "November", "December"};

char *g_actionNames[SQUAD_ACTION_COUNT] = {"follow_me", "destroy", "capture", "run_away"};
char *g_commandNames[SQUAD_COMMAND_COUNT] = {"sea_map", "land", "boarding", "sail_to", "assault"};
char *g_glassNames[SQUAD_GLASS_COUNT] = {"Superior Glass", "Fine-crafted Glass", "Good Glass"};

char g_textBuffer[SQUAD_CONTROL_MESSAGE_CAPACITY];
char g_iniDefaultString[SQUAD_CONTROL_INI_DEFAULT_VALUE_CAPACITY];
char g_actionText[SQUAD_ACTION_COUNT][SQUAD_TEXT_CAPACITY];
LOG *g_logObject;
char g_commandText[SQUAD_COMMAND_COUNT][SQUAD_TEXT_CAPACITY];
KEY_TABLE *g_keyTable;
char g_pathPrefix[SQUAD_CONTROL_PATH_PREFIX_CAPACITY];
char g_pathSuffix[SQUAD_CONTROL_PATH_SUFFIX_CAPACITY];
