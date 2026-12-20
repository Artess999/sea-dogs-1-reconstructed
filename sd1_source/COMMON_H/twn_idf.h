#ifndef _TWN_IDF_H_
#define _TWN_IDF_H_

#include <windows.h>
#include "idf.h"

#define TWN_IDF_MAX_FIELDS 32
#define TWN_IDF_FIELD_SIZE 132
#define TWN_IDF_CACHE_SIZE 32

// Binary IDF reader shared by TOWN and twn_fontoms (0x222C0 bytes).
class TWN_IDF
{
public:
    TWN_IDF();
    virtual ~TWN_IDF();
    virtual BOOL Open(const char *filename);

    void Close();
    BOOL ReadHeader();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    int FindRecord(const char *field, const char *value);
    const char *GetField(int index, const char *field);
    const char *FindField(int record, const char *fieldName);

    dword m_header0;                              // +0x0004
    int m_recordCount;                            // +0x0008
    dword m_header2;                              // +0x000C
    dword m_fieldCount;                           // +0x0010
    IDF_FIELD m_fields[TWN_IDF_MAX_FIELDS];       // +0x0014 .. +0x1093
    dword m_cacheEnabled;                         // +0x1094
    int m_cacheCount;                             // +0x1098
    int m_cacheNext;                              // +0x109C
    dword m_cacheIds[TWN_IDF_CACHE_SIZE];         // +0x10A0 .. +0x111F
    IDF_CACHE_ENTRY m_cache[TWN_IDF_CACHE_SIZE];  // +0x1120 .. +0x2219F
    HANDLE m_hFile;                               // +0x221A0
    dword m_currentRecord;                        // +0x221A4
    dword unk_221A8;                              // +0x221A8
    char m_filename[MAX_PATH];                    // +0x221AC .. +0x222AF
    dword *m_offsets;                             // +0x222B0

    union
    {
        dword *m_keys;
        dword *m_sizes;
    };  // +0x222B4

    union
    {
        dword m_lastFindRecord;
        dword unk_222B8;
    };  // +0x222B8

    int m_lastFieldIndex;  // +0x222BC
};

#endif
