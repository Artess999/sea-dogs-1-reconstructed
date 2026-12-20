#ifndef _IDF_READER_H_
#define _IDF_READER_H_

#include <windows.h>
#include "idf.h"

// Binary IDF reader shared by MAP and FANTOMS (0x222C0 bytes).
class IDF
{
public:
    IDF();
    virtual ~IDF();
    virtual BOOL Open(const char * filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char * FindField(int record, const char * fieldName);

    union { dword m_header0; dword m_004; };              // +0x0004
    int   m_recordCount;                                  // +0x0008
    dword m_header2;                                      // +0x000C
    dword m_fieldCount;                                   // +0x0010
    IDF_FIELD m_fields[32];                               // +0x0014 .. +0x1093
    dword m_cacheEnabled;                                 // +0x1094
    int   m_cacheCount;                                   // +0x1098
    int   m_cacheNext;                                    // +0x109C
    union { dword m_cacheIds[32]; dword m_cacheKeys[32]; }; // +0x10A0 .. +0x111F
    IDF_CACHE_ENTRY m_cache[32];                          // +0x1120 .. +0x2219F
    HANDLE m_hFile;                                       // +0x221A0
    union { dword m_currentRecord; dword m_currentIndex; }; // +0x221A4
    union { dword unk_221A8; dword m_221A8; };            // +0x221A8
    union
    {
        char m_filename[MAX_PATH];                        // +0x221AC .. +0x222AF
        struct
        {
            char  m_fileName[0x100];                      // +0x221AC .. +0x222AB
            dword m_222AC;                                // +0x222AC
        };
    };
    dword *m_offsets;                                     // +0x222B0
    union { dword *m_sizes; dword *m_keys; };             // +0x222B4
    union { dword unk_222B8; dword m_222B8; };            // +0x222B8
    int   m_lastFieldIndex;                               // +0x222BC
};

#endif
