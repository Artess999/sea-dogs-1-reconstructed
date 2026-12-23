// Glue data owned by menu_ui.cpp (reference 0x1001A248, 0x1001B760,
// 0x1001F324 and 0x1001F354).
#include "MENU_menu.h"

// Reference 0x1001F324..: icon surface records, stride 0x20.
MENU_ICON_SET g_iconSets[32];

// Reference 0x1001F354..0x1001F393: two 0x20-byte scroll/edit surface sets.
// Record 0: 0x1001F354/358/35C; record 1: 0x1001F374/378/37C.
MENU_UI_SURFACE_SET g_scrollSurfaceSets[2];

// Reference 0x1001A248: 1.2000000000000000 (0x3ff3333333333333).
double g_iconPaddingScale = 1.2;

// Reference 0x1001B760..0x1001B7AF: four 20-byte button state suffixes.
char MenuButtonSuffixes[4][20] = {"-nor", "-hi", "-down", "-dis"};

// Reference 0x1001B7B0: pending screen id, stored after the suffix block.
dword g_pendingScreen = 0xFFFFFFFF;
