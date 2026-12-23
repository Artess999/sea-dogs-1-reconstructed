#include <windows.h>
#include "CORE.h"

CORE_CONTROLS g_controls;
CORE_ACTION g_action;

// BSS layout: g_loadingTextures (0_data.cpp) is immediately followed by
// NewFileName as in the reference; g_defaultIniValue follows in the same
// bucket-ordered group.
char NewFileName[260];
char g_defaultIniValue[16];

void __cdecl CORE_Trace(void *self, const char *fmt, ...)
{
}
