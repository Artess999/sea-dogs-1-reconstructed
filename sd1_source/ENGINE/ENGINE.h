#ifndef _ENGINE_H_
#define _ENGINE_H_

#include <windows.h>
#include <stdlib.h>
#include "d_types.h"

// Indexed data file reader used by the engine core (same format as the
// module-local IDF readers).
struct ENGINE_IDF_FIELD
{
    dword id;               // +0x00
    char  name[64];         // +0x04
    char  value[64];        // +0x44
};

struct ENGINE_IDF_CACHE_ENTRY
{
    dword count;            // +0x00
    ENGINE_IDF_FIELD fields[32]; // +0x04
};

class ENGINE_IDF
{
public:
    ENGINE_IDF();
    virtual ~ENGINE_IDF();
    virtual int Open(const char * fileName);

    int LoadIndex();
    int LoadRecord(int index);

    dword m_header04;                 // +0x0004
    dword m_recordCount;              // +0x0008
    dword m_header0C;                 // +0x000C
    dword m_fieldCount;               // +0x0010
    ENGINE_IDF_FIELD m_fields[32];    // +0x0014 .. +0x1093
    int m_cacheEnabled;               // +0x1094
    int m_cacheCount;                 // +0x1098
    int m_cacheNext;                  // +0x109C
    dword m_cacheIndices[32];         // +0x10A0 .. +0x111F
    ENGINE_IDF_CACHE_ENTRY m_cache[32]; // +0x1120 .. +0x2219F
    HANDLE m_file;                    // +0x221A0
    int m_cachedRecord;               // +0x221A4
    dword m_unk_221A8;                // +0x221A8
    char m_fileName[260];             // +0x221AC .. +0x222AF
    dword * m_recordOffsets;          // +0x222B0
    dword * m_recordKeys;             // +0x222B4
};

#endif
