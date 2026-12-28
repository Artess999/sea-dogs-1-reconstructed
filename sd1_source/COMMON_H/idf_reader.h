#ifndef _IDF_READER_H_
#define _IDF_READER_H_

#include <windows.h>
#include "idf.h"

// Invalid/not-found record index returned by IDF lookups and stored in
// m_currentRecord.
enum
{
    IDF_INVALID_RECORD = -1
};

// Binary IDF reader shared by the modules that parse the engine data files
// (0x222C0 bytes).
class IDF
{
public:
    IDF();
    virtual ~IDF();
    virtual BOOL Open(const char *filename);

    void Close();
    BOOL ReadHeader();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    int FindRecord(const char *field, const char *value);
    int FindRecord(const char *name);
    int FindKey(const char *key);
    const char *FindField(int index, const char *field);
    const char *NextField(int record, const char *fieldName);
    int FindName(const char *name);
    const char *NavParseInt(int *out, const char *text);
    const char *NavParseFloat(float *out, const char *text);
    dword LoadGroups();
    dword LoadGroup(int index);
    int HashLookup(const char *name);
    char *GetValue(int index, const char *key);

    dword m_header0;         // +0x0004
    int m_recordCount;       // +0x0008
    dword m_header2;         // +0x000C
    dword m_fieldCount;      // +0x0010
    IDF_FIELD m_fields[32];  // +0x0014 .. +0x1093
    dword m_cacheEnabled;    // +0x1094
    int m_cacheCount;        // +0x1098
    int m_cacheNext;         // +0x109C
    int m_cacheIds[32];      // +0x10A0 .. +0x111F
    IDF_CACHE_ENTRY m_cache[32];  // +0x1120 .. +0x2219F
    HANDLE m_hFile;               // +0x221A0
    int m_currentRecord;          // +0x221A4
    dword unk_221A8;              // +0x221A8
    char m_filename[MAX_PATH];    // +0x221AC .. +0x222AF
    dword *m_offsets;             // +0x222B0
    dword *m_keys;                // +0x222B4
    dword m_lastFindRecord;       // +0x222B8
    int m_lastFieldIndex;         // +0x222BC
};

#endif
