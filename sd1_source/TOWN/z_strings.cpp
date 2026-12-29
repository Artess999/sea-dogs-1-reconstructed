#include <windows.h>
#include "api2d.h"
#include "TOWN.h"
char *g_months[12] = {"January", "February", "March",     "April",   "May",      "June",
                      "July",    "August",   "September", "October", "November", "December"};
char g_strZero[2] = "0";

char g_strButtonImageSuffixes[4][20] = {"-nor", "-hi", "-down", "-dis"};
int g_requestedScreen = -1;
int g_faceImage = -1;
int g_shipIndex = 1;
char g_strJonhGorynuch[14] = "Jonh Gorynuch";
char g_frameLineNames[8][16] = {"up-line",      "down-line",     "left-line",      "right-line",
                                "up-left-ugol", "up-right-ugol", "down-left-ugol", "down-right-ugol"};
char g_strDecorNames[7][16] = {"left", "line", "center", "right", "up", "down", "vline"};
char g_strResourceIniTownIni[22] = "RESOURCE\\INI\\town.ini";
