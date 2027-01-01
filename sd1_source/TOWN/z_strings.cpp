#include <windows.h>
#include "api2d.h"
#include "TOWN.h"
char *g_months[GAME_MONTH_COUNT] = {"January", "February", "March",     "April",   "May",      "June",
                                    "July",    "August",   "September", "October", "November", "December"};
char g_strZero[2] = "0";

char g_strButtonImageSuffixes[UI_BUTTON_SUFFIX_COUNT][UI_BUTTON_SUFFIX_CAPACITY] = {"-nor", "-hi", "-down", "-dis"};
int g_requestedScreen = -1;
int g_faceImage = -1;
int g_shipIndex = 1;
char g_strJonhGorynuch[14] = "Jonh Gorynuch";
char g_frameLineNames[TOWN_FRAME_LINE_NAME_COUNT][TOWN_FRAME_LINE_NAME_CAPACITY] = {
    "up-line",      "down-line",     "left-line",      "right-line",
    "up-left-ugol", "up-right-ugol", "down-left-ugol", "down-right-ugol"};
char g_strDecorNames[TOWN_DECOR_NAME_COUNT][TOWN_DECOR_NAME_CAPACITY] = {"left", "line", "center", "right",
                                                                         "up",   "down", "vline"};
char g_strResourceIniTownIni[22] = "RESOURCE\\INI\\town.ini";
