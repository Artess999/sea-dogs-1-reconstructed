#ifndef _QUEST_FILE_H_
#define _QUEST_FILE_H_

#include <windows.h>
#include "d_types.h"

struct QUEST_TYPE
{
    char *name;
    char *format;
};

struct QUEST_RESOURCE
{
    char *dir;
    char *filter;
};

struct AREA_INFO
{
    char name[0x40];
    dword value;
    dword spare;
};

struct QUEST_RECORD
{
    dword unk_00;
    int size;
    void *data;
    char name[0x40];
    char begin[0x40];
    char complete[0x40];
    char unk_C0[0x40];
};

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

    dword m_header[3];
    QUEST_RECORD m_record;
    int m_index;
    char m_dir[MAX_PATH];
    char m_file[MAX_PATH];
    char m_path[MAX_PATH];
    int m_opened;
    void *m_data;
    int m_dataSize;
};

#endif
