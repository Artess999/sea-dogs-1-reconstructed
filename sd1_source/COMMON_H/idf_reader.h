#ifndef _IDF_READER_H_
#define _IDF_READER_H_

#include <windows.h>
#include "idf.h"

enum
{
    IDF_INVALID_RECORD = -1
};

class IDF
{
public:
    IDF();
    virtual ~IDF();
    virtual BOOL Open(const char *filename);

    void Close();
    BOOL ReadHeader();
    BOOL LoadIndex();
    BOOL LoadRecord(int recordIndex);
    int FindRecord(const char *field, const char *fieldValue);
    int FindRecord(const char *name);
    int FindKey(const char *key);
    const char *FindField(int recordIndex, const char *field);
    const char *NextField(int record, const char *fieldName);
    int FindName(const char *name);
    const char *NavParseInt(int *out, const char *text);
    const char *NavParseFloat(float *out, const char *text);
    dword LoadGroups();
    dword LoadGroup(int index);
    int HashLookup(const char *name);
    char *GetValue(int index, const char *key);

    dword m_header0;
    int m_recordCount;
    dword m_header2;
    dword m_fieldCount;
    IDF_FIELD m_fields[IDF_FIELD_COUNT];
    dword m_cacheEnabled;
    int m_cacheCount;
    int m_cacheNext;
    int m_cacheIds[IDF_CACHE_ENTRY_COUNT];
    IDF_CACHE_ENTRY m_cache[IDF_CACHE_ENTRY_COUNT];
    HANDLE m_hFile;
    int m_currentRecord;
    dword unk_221A8;
    char m_filename[MAX_PATH];
    dword *m_offsets;
    dword *m_keys;
    dword m_lastFindRecord;
    int m_lastFieldIndex;
};

#endif
