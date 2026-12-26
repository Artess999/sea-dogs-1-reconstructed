#include <windows.h>
#include "CORE.h"

// BSS layout: g_loadingTextures (0_data.cpp) is immediately followed by
// NewFileName as in the reference; plain char arrays keep this TU's .bss
// 4-byte aligned so no padding is inserted between the two objects.
char NewFileName[260];
char g_defaultIniValue[16];

void __cdecl CORE_Trace(void *self, const char *fmt, ...)
{
}
