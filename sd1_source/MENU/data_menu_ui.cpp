#include "MENU_menu.h"

MENU_ICON_SET g_iconSets[32];

MENU_UI_SURFACE_SET g_scrollSurfaceSets[2];

double g_iconPaddingScale = 1.2;

char MenuButtonSuffixes[4][20] = {"-nor", "-hi", "-down", "-dis"};

int g_pendingScreen = -1;
