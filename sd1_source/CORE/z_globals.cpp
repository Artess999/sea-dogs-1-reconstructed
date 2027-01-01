#include <windows.h>
#include "CORE.h"

char NewFileName[MAX_PATH];
char g_defaultIniValue[CORE_INI_DEFAULT_VALUE_CAPACITY];

void __cdecl CORE_Trace(void *self, const char *fmt, ...)
{
}
