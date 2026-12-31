#include <windows.h>
#include "SQUAD_CONTROL.h"

char *g_monthNames[12] = {"January", "February", "March",     "April",   "May",      "June",
                          "July",    "August",   "September", "October", "November", "December"};

char *g_actionNames[4] = {"follow_me", "destroy", "capture", "run_away"};
char *g_commandNames[5] = {"sea_map", "land", "boarding", "sail_to", "assault"};
char *g_glassNames[3] = {"Superior Glass", "Fine-crafted Glass", "Good Glass"};

char g_textBuffer[SQUAD_CONTROL_MESSAGE_CAPACITY];
char g_iniDefaultString[12];
char g_actionText[SQUAD_ACTION_COUNT][SQUAD_TEXT_CAPACITY];
LOG *g_logObject;
char g_commandText[SQUAD_COMMAND_COUNT][SQUAD_TEXT_CAPACITY];
KEY_TABLE *g_keyTable;
char g_pathPrefix[4];
char g_pathSuffix[0x10];
