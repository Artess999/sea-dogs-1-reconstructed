// MESSAGE_TERMINAL: first-pass skeleton. The reference links the C++ exception
// runtime (its Init, ProcessMessage and the big handlers are SEH-wrapped and
// throw/catch), so this target builds with /GX (targets.json cflags) while the
// other modules keep /GX-.
#include <windows.h>
#include "entity.h"

static void probe_throw()
{
    throw 1;
}

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;

    try
    {
        probe_throw();
    }
    catch (...)
    {
        return 0;
    }

    return 0;
}
