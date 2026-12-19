#include <windows.h>
#include "CORE.h"

CORE_CONTROLS g_controls;
CORE_ACTION g_action;

// Typed API slot helpers.  The interface slots at +0x0A8 and +0x108 receive
// their receiver in ECX and use caller-cleaned stack arguments; the SEH frame
// keeps the stack balanced after the underlying slot returns.

int CORE_ApiS66_2(CORE_API * api, int a, int b)
{
    CORE_API_VTABLE * table = CORE_ApiTable(api);
    __try
    {
        return table->s66.f2(api, a, a, b);
    }
    __except(0)
    {
        return 0;
    }
}

int CORE_ApiS66_3(CORE_API * api, int a, const char * b, int c)
{
    CORE_API_VTABLE * table = CORE_ApiTable(api);
    __try
    {
        return table->s66.f3(api, a, a, b, c);
    }
    __except(0)
    {
        return 0;
    }
}

int CORE_ApiS66_3P(CORE_API * api, int a, const char * b, CORE_PLAYER * c)
{
    CORE_API_VTABLE * table = CORE_ApiTable(api);
    __try
    {
        return table->s66.f3p(api, a, a, b, c);
    }
    __except(0)
    {
        return 0;
    }
}

int CORE_ApiS66_4(CORE_API * api, int a, const char * b, int c, void * d)
{
    CORE_API_VTABLE * table = CORE_ApiTable(api);
    __try
    {
        return table->s66.f4(api, a, a, b, c, d);
    }
    __except(0)
    {
        return 0;
    }
}

int CORE_ApiS66_7(CORE_API * api, int a, const char * b, int c, int d,
                  void * e, int f, void * g)
{
    CORE_API_VTABLE * table = CORE_ApiTable(api);
    __try
    {
        return table->s66.f7(api, a, a, b, c, d, e, f, g);
    }
    __except(0)
    {
        return 0;
    }
}

int CORE_ApiS42_6(CORE_API * api, const char * a, int b, int c,
                  const char * d, int e, const char * f)
{
    CORE_API_VTABLE * table = CORE_ApiTable(api);
    __try
    {
        return table->s42.f6(api, a, a, b, c, d, e, f);
    }
    __except(0)
    {
        return 0;
    }
}

void __cdecl CORE_Trace(void * self, const char * fmt, ...)
{
}
