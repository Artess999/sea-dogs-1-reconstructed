#ifndef _QUEST_FILE_H_
#define _QUEST_FILE_H_

#include <windows.h>
#include "d_types.h"

// Shared editor descriptor records for quest/action type and resource tables.
struct QUEST_TYPE
{
    char *name;    // +0x00
    char *format;  // +0x04
};

struct QUEST_RESOURCE
{
    char *dir;     // +0x00
    char *filter;  // +0x04
};

// The 0x48-byte island/address block used by location and address messages.
struct AREA_INFO
{
    char name[0x40];  // +0x00 .. +0x3F
    dword value;      // +0x40
    dword spare;      // +0x44
};

// One record of a binary .ql quest file (0x10C bytes on disk).
struct QUEST_RECORD
{
    dword unk_00;         // +0x000
    int size;             // +0x004, dynamic data length
    void *data;           // +0x008, loaded data pointer
    char name[0x40];      // +0x00C .. +0x04B
    char begin[0x40];     // +0x04C .. +0x08B
    char complete[0x40];  // +0x08C .. +0x0CB
    char unk_C0[0x40];    // +0x0CC .. +0x10B
};

// The 0x434-byte binary quest-file reader shared by ACTION_EDITOR and
// QUEST_EDITOR.
class QUEST_FILE
{
public:
    QUEST_FILE();
    ~QUEST_FILE();

    int SetDirectory(char *directory);
    int Create(char *fileName);
    int Open(char *fileName);
    int SaveRecord(QUEST_RECORD *record);
    int DeleteRecord(int recordIndex);
    int ReplaceRecord(int recordIndex, QUEST_RECORD *record);
    int LoadRecord(int recordIndex);
    int GetIndex();
    BOOL Load(int recordIndex);
    int ReadHeader();
    const char *GetRecordName(int recordIndex);

    dword m_header[3];      // +0x000 .. +0x00B
    QUEST_RECORD m_record;  // +0x00C .. +0x117
    int m_index;            // +0x118
    char m_dir[0x104];      // +0x11C .. +0x21F
    char m_file[0x104];     // +0x220 .. +0x323
    char m_path[0x104];     // +0x324 .. +0x427
    int m_opened;           // +0x428
    void *m_data;           // +0x42C
    int m_dataSize;         // +0x430
};

#endif
