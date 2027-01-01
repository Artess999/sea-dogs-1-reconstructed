#include "RANSACK.h"
#include "api2d.h"

char *g_months[GAME_MONTH_COUNT] = {"January", "February", "March",     "April",   "May",      "June",
                                    "July",    "August",   "September", "October", "November", "December"};

char g_strJonhGorynuch[14] = "Jonh Gorynuch";
char g_strUpLine[RANSACK_FRAME_IMAGE_COLUMN_COUNT][RANSACK_FRAME_LINE_NAME_CAPACITY] = {
    "up-line",      "down-line",     "left-line",      "right-line",
    "up-left-ugol", "up-right-ugol", "down-left-ugol", "down-right-ugol"};
char g_strLeft[RANSACK_DECOR_NAME_COUNT][RANSACK_DECOR_NAME_CAPACITY] = {"left", "line", "center", "right",
                                                                         "up",   "down", "vline"};
char g_strMain[5] = "Main";
char g_strZero[2] = "0";
