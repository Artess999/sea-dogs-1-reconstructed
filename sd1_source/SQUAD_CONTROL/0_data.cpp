// Module data in reference .data declaration order.
#include <windows.h>
#include "SQUAD_CONTROL.h"

char *g_monthNames[12] = {"January", "February", "March",     "April",   "May",      "June",
                          "July",    "August",   "September", "October", "November", "December"};

char *g_actionNames[4] = {"follow_me", "destroy", "capture", "run_away"};
char *g_commandNames[5] = {"sea_map", "land", "boarding", "sail_to", "assault"};
char *g_glassNames[3] = {"Superior Glass", "Fine-crafted Glass", "Good Glass"};

// BSS block: scratch text buffers and module state.
char g_textBuffer[0x104];
char g_iniDefaultString[12];
char g_actionText[4][0x80];
LOG *g_logObject;
char g_commandText[5][0x80];
KEY_TABLE *g_keyTable;
char g_pathPrefix[4];
char g_pathSuffix[0x10];
