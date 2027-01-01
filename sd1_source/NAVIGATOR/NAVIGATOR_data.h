#ifndef _NAVIGATOR_DATA_H_
#define _NAVIGATOR_DATA_H_

#include "game_date.h"
#include "NAVIGATOR.h"

extern int g_dirs[NAVIGATOR_RAY_POINT_COUNT][NAVIGATOR_RAY_DIRECTION_COMPONENT_COUNT];
extern float g_minZoomScale;
extern float g_gridStep;
extern float g_minDistanceToEnemy;
extern float g_distanceBetweenShips;
extern float g_fireRangeModifier;
extern int g_unk_15098[12];
extern char g_ammoItemNames[NAVIGATOR_AMMO_TYPE_COUNT][NAVIGATOR_AMMO_NAME_CAPACITY];
extern int g_townNationData[NAVIGATOR_TOWN_NATION_DATA_COUNT];
extern char g_ammoItemNameCannonballs[];
extern char g_ammoItemNameGrapes[];
extern char g_ammoItemNameKnippels[];
extern char g_ammoItemNameBombs[];
extern char *g_months[GAME_MONTH_COUNT];
extern char g_defaultFieldValue[];

#endif
