#include <windows.h>
#include "SQUAD_CONTROL.h"

dword SQC_SHIP_OBJECT::GetByNameA(const char * name)
{
    int index = FindNameA(name);
    if (index < 0)
        return 0;
    return GetB(index);
}

dword SQC_SHIP_OBJECT::GetByNameB(const char * name)
{
    int index = FindNameB(name);
    if (index < 0)
        return 0;
    return GetA(index);
}
