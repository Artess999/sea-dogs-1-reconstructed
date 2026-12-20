#include <windows.h>
#include "SQUAD_CONTROL.h"

dword SQC_SHIP_OBJECT::GetGoodCountByName(const char *name)
{
    int index = FindGoodIndex(name);
    if (index < 0)
        return 0;
    return GetGoodCount(index);
}

dword SQC_SHIP_OBJECT::GetItemCountByName(const char *name)
{
    int index = FindItemIndex(name);
    if (index < 0)
        return 0;
    return GetItemCount(index);
}
