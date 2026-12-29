#ifndef _IDF_H_
#define _IDF_H_

#include "d_types.h"

struct IDF_FIELD
{
    union
    {
        dword id;
    };

    char name[0x40];
    char value[0x40];
};

struct IDF_CACHE_ENTRY
{
    union
    {
        dword fieldCount;
    };

    IDF_FIELD fields[32];
};

#endif
