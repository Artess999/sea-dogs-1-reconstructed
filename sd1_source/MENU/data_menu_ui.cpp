#include "MENU_menu.h"

MENU_ICON_SET g_iconSets[MENU_ICON_SET_COUNT];

MENU_UI_SURFACE_SET g_scrollSurfaceSets[MENU_SCROLL_SURFACE_SET_COUNT];

double g_iconPaddingScale = 1.2;

char MenuButtonSuffixes[UI_BUTTON_SUFFIX_COUNT][UI_BUTTON_SUFFIX_CAPACITY] = {"-nor", "-hi", "-down", "-dis"};

int g_pendingScreen = -1;
