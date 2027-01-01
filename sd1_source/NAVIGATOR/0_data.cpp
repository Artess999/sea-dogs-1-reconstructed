#include <windows.h>
#include "NAVIGATOR.h"
#include "NAVIGATOR_data.h"

char *g_months[GAME_MONTH_COUNT] = {"January", "February", "March",     "April",   "May",      "June",
                                    "July",    "August",   "September", "October", "November", "December"};

float g_minZoomScale = 0.300000012f;
float g_gridStep = 3.0f;
float g_minDistanceToEnemy = 7.0f;
float g_distanceBetweenShips = 5.0f;
float g_fireRangeModifier = 1.0f;
int g_unk_15098[12] = {-1, 4, 3, 6, 8, 7, 5, 4, 3, 2, 1, 0};
char g_ammoItemNames[NAVIGATOR_AMMO_TYPE_COUNT][NAVIGATOR_AMMO_NAME_CAPACITY] = {"Cannonballs", "Grapes", "Knippels",
                                                                                 "Bombs"};
int g_townNationData[NAVIGATOR_TOWN_NATION_DATA_COUNT] = {
    -1, 40, 41, 40, 49, 49, 39, 40, 48, 40, 50, 40, 32, 40, 39, 41, 31, 40, 49, 49, 39, 41, 40, 48, 50, 40, 30,
    50, 40, 32, 48, 40, 39, 38, 41, 31, 40, 49, 58, 48, 29, 50, 33, 39, 41, 56, 60, 40, 30, 50, 60, 40, 32, 48,
    56, 40, 38, 39, 41, 42, 22, 31, 40, 49, 58, 58, 48, 29, 50, 33, 31, 39, 41, 56, 60, 40, 20, 30, 50, 60, 40,
    32, 48, 56, 24, 40, 37, 38, 39, 41, 42, 22, 31, 40, 49, 58, 67, 57, 19, 38, 59, 42, 25, 21, 23, 38, 55, 61,
    42, 40, 20, 30, 50, 60, 70, 40, 32, 48, 56, 24, 64, 40, 37, 38, 39, 41, 42, 43, 13, 22, 31, 40, 49, 58, 67,
    67, 10, 29, 48, 50, 33, 16, 13, 30, 32, 47, 51, 64, 70, 40, 10, 20, 30, 50, 60, 70, 40, 16, 24, 32, 48, 56,
    64, 40, 36, 37, 38, 39, 41, 42, 43, 13, 22, 31, 40, 49, 58, 67, 76, 57, 0,  19, 38, 59, 42, 25, 8,  21, 23,
    38, 55, 72, 80, 61, 42, 40, 10, 20, 30, 50, 60, 70, 80, 40, 16, 24, 32, 48, 56, 64, 72};
char g_ammoItemNameCannonballs[] = "Cannonballs";
char g_ammoItemNameGrapes[] = "Grapes";
char g_ammoItemNameKnippels[] = "Knippels";
char g_ammoItemNameBombs[] = "Bombs";
char g_defaultFieldValue[] = "0";

int g_dirs[NAVIGATOR_RAY_POINT_COUNT][NAVIGATOR_RAY_DIRECTION_COMPONENT_COUNT] = {{-1, -1}, {0, -1}, {1, -1}, {1, 0},
                                                                                  {1, 1},   {0, 1},  {-1, 1}, {-1, 0}};
