#ifndef _NAVIGATOR_DATA_H_
#define _NAVIGATOR_DATA_H_

#include "game_date.h"
#include "NAVIGATOR.h"

extern int g_dirs[NAVIGATOR_RAY_POINT_COUNT][2];
extern float g_minZoomScale;
extern float g_gridStep;
extern float g_minDistanceToEnemy;
extern float g_distanceBetweenShips;
extern float g_fireRangeModifier;
extern int g_unk_15098[12];
extern char g_ammoItemNames[NAVIGATOR_AMMO_TYPE_COUNT][NAVIGATOR_AMMO_NAME_CAPACITY];
extern int g_townNationData[NAVIGATOR_TOWN_NATION_DATA_COUNT];
extern char g_ammoItemNameCannonballs[12];
extern char g_ammoItemNameGrapes[7];
extern char g_ammoItemNameKnippels[9];
extern char g_ammoItemNameBombs[6];
extern char *g_months[GAME_MONTH_COUNT];
extern char g_defaultFieldValue[2];

#endif
