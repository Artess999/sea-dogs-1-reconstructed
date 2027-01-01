#ifndef _IDF_H_
#define _IDF_H_

#include "d_types.h"

#define IDF_FIELD_COUNT 32
#define IDF_CACHE_ENTRY_COUNT 32
#define IDF_FIELD_NAME_CAPACITY 64
#define IDF_FIELD_VALUE_CAPACITY 64

struct IDF_FIELD
{
    union
    {
        dword id;
    };

    char name[IDF_FIELD_NAME_CAPACITY];
    char value[IDF_FIELD_VALUE_CAPACITY];
};

struct IDF_CACHE_ENTRY
{
    union
    {
        dword fieldCount;
    };

    IDF_FIELD fields[IDF_FIELD_COUNT];
};

#endif
