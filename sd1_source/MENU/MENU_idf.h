#ifndef _MENU_IDF_H_
#define _MENU_IDF_H_

#include "MENU.h"

struct MENU_FIELD
{
    dword unk_00;           // +0x00
    char  name[0x40];       // +0x04
    char  value[0x40];      // +0x44
};

struct MENU_CACHE_ENTRY
{
    dword fieldCount;
    MENU_FIELD fields[32];
};

// IDF binary reader: 0x222C0 bytes, also the base of MenuWorld.
class MenuIdf
{
public:
    MenuIdf();
    virtual ~MenuIdf();
    virtual int Open(const char * filename);

    void  Close();
    int   LoadIndex();
    int   LoadRecord(int index);
    int   FindRecord(const char * field, const char * value);
    const char * GetField(int index, const char * field);

    dword m_header0;                 // +0x004
    int   m_recordCount;             // +0x008
    dword m_header2;                 // +0x00C
    dword m_fieldCount;              // +0x010
    MENU_FIELD m_fields[32];         // +0x014 .. +0x1093
    dword m_cacheEnabled;            // +0x1094
    int   m_cacheCount;              // +0x1098
    int   m_cacheNext;               // +0x109C
    dword m_cacheIds[32];            // +0x10A0 .. +0x111F
    MENU_CACHE_ENTRY m_cache[32];    // +0x1120 .. +0x2219F
    HANDLE m_hFile;                  // +0x221A0
    dword m_currentRecord;           // +0x221A4
    dword unk_221A8;                 // +0x221A8
    char  m_filename[MAX_PATH];      // +0x221AC .. +0x222AF
    dword *m_offsets;                // +0x222B0
    dword *m_keys;                   // +0x222B4
    dword m_lastFindRecord;          // +0x222B8
    int   m_lastFieldIndex;          // +0x222BC
};

#endif
