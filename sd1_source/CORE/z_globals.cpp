#include <windows.h>
#include "CORE.h"

CORE_CONTROLS g_controls;
CORE_ACTION g_action;

#pragma optimize("", off)
int CORE_API_CALL::S66_2(int a, int b)
{
    return ((CORE_S66_2 *)(void *)this)->s66(a, b);
}
int CORE_API_CALL::S66_3(int a, const char * b, int c)
{
    return ((CORE_S66_3 *)(void *)this)->s66(a, b, c);
}
int CORE_API_CALL::S66_3P(int a, const char * b, CORE_PLAYER * c)
{
    return ((CORE_S66_3P *)(void *)this)->s66(a, b, c);
}
int CORE_API_CALL::S66_4(int a, const char * b, int c, void * d)
{
    return ((CORE_S66_4 *)(void *)this)->s66(a, b, c, d);
}
int CORE_API_CALL::S66_7(int a, const char * b, int c, int d, void * e, int f, void * g)
{
    return ((CORE_S66_7 *)(void *)this)->s66(a, b, c, d, e, f, g);
}
int CORE_API_CALL::S42_6(const char * a, int b, int c, const char * d, int e, const char * f)
{
    return ((CORE_S42_6 *)(void *)this)->s42(a, b, c, d, e, f);
}
#pragma optimize("", on)

void __cdecl CORE_Trace(void * self, const char * fmt, ...)
{
}
