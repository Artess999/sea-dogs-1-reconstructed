#ifndef _IDF_H_
#define _IDF_H_

#include "d_types.h"

// One field of an IDF record. The original game uses a single field layout
// for all IDF files; the module-local names are kept as aliases where needed.
struct IDF_FIELD
{
    union
    {
        dword id;       // key at +0x00
        dword unk_00;   // earlier module-local spelling
    };
    char name[0x40];    // +0x04 .. +0x43
    char value[0x40];   // +0x44 .. +0x83
};

// Cached parsed record of an IDF file.
struct IDF_CACHE_ENTRY
{
    union
    {
        dword fieldCount;
        dword count;
    };
    IDF_FIELD fields[32]; // +0x04 .. +0x1083
};

#endif
