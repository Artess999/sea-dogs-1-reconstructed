#ifndef _QUEST_EDITOR_H_
#define _QUEST_EDITOR_H_

#include <windows.h>
#include <string.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

struct QUEST_TYPE
{
    char * name;            // +0x00
    char * format;          // +0x04
};

struct QUEST_RESOURCE
{
    char * dir;             // +0x00
    char * filter;          // +0x04
};

// The 0x48-byte island/address block used by quest locations.
struct QUEST_AREA_INFO
{
    char  name[0x40];       // +0x00 .. +0x3F
    dword value;            // +0x40
    dword unk_44;           // +0x44
};

// One record of a binary .ql quest file (0x10C bytes on disk).
struct QUEST_RECORD
{
    dword  unk_00;          // +0x000
    dword  size;            // +0x004, dynamic data length
    void * data;            // +0x008, loaded data pointer
    char   name[0x40];      // +0x00C .. +0x04B
    char   begin[0x40];     // +0x04C .. +0x08B
    char   complete[0x40];  // +0x08C .. +0x0CB
    char   unk_C0[0x40];    // +0x0CC .. +0x10B
};

// Binary IDF field and cached record layout shared by the items/goods reader.
struct QUEST_IDF_FIELD
{
    dword unk_00;           // +0x00
    char  name[0x40];       // +0x04 .. +0x43
    char  value[0x40];      // +0x44 .. +0x83
};

struct QUEST_IDF_CACHE
{
    dword fieldCount;               // +0x00
    QUEST_IDF_FIELD fields[32];     // +0x04 .. +0x1083
};

// The 0x222C0-byte binary IDF reader used for items.idf and goods.idf.
class QUEST_IDF
{
public:
    QUEST_IDF();
    virtual ~QUEST_IDF();
    virtual BOOL Open(const char * filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char * GetField(int record, const char * fieldName);

    dword m_header0;                // +0x0004
    int   m_recordCount;            // +0x0008
    dword m_header2;                // +0x000C
    dword m_fieldCount;             // +0x0010
    QUEST_IDF_FIELD m_fields[32];   // +0x0014 .. +0x1093
    dword m_cacheEnabled;           // +0x1094
    int   m_cacheCount;             // +0x1098
    int   m_cacheNext;              // +0x109C
    dword m_cacheIds[32];           // +0x10A0 .. +0x111F
    QUEST_IDF_CACHE m_cache[32];    // +0x1120 .. +0x2219F
    HANDLE m_hFile;                 // +0x221A0
    dword m_currentRecord;          // +0x221A4
    dword m_221A8;                  // +0x221A8
    char  m_filename[MAX_PATH];     // +0x221AC .. +0x222AF
    dword * m_offsets;              // +0x222B0
    dword * m_keys;                 // +0x222B4
    dword m_222B8;                  // +0x222B8
    int   m_lastFieldIndex;         // +0x222BC
};

// The 0x434-byte binary quest-file reader at the module's global data.
class QUEST_FILE
{
public:
    QUEST_FILE();
    ~QUEST_FILE();

    int SetDirectory(char * dir);
    int Create(char * filename);
    int Open(char * filename);
    int SaveRecord(QUEST_RECORD * record);
    int DeleteRecord(int index);
    int ReplaceRecord(int index, QUEST_RECORD * record);
    int LoadRecord(int index);
    int GetIndex();
    BOOL Load(int index);
    int ReadHeader();
    const char * GetRecordName(int index);

    dword m_header[3];              // +0x000 .. +0x00B
    QUEST_RECORD m_record;          // +0x00C .. +0x117
    int   m_index;                  // +0x118
    char  m_dir[0x104];             // +0x11C .. +0x21F
    char  m_file[0x104];            // +0x220 .. +0x323
    char  m_path[0x104];            // +0x324 .. +0x427
    int   m_opened;                 // +0x428
    void *m_data;                   // +0x42C
    dword m_dataSize;               // +0x430
};

// 0x38D list-selection payload tail: length at message+0x18, text at +0x1C.
struct QUEST_MESSAGE_LIST_TAIL
{
    dword length;                   // +0x00 (message +0x18)
    char  text[1];                  // +0x04 (message +0x1C)
};

// 0x393 edit-field payload: value at message+0x10, text/bytes at +0x14.
struct QUEST_MESSAGE_EDIT
{
    dword value;                    // +0x00 (message +0x10)
    char  text[1];                  // +0x04 (message +0x14)
};

// 0x1F40 payload: value at message+0x10, area block at +0x14.
struct QUEST_MESSAGE_AREA
{
    dword value;                    // +0x00 (message +0x10)
    QUEST_AREA_INFO info;           // +0x04 (message +0x14)
};

union QUEST_MESSAGE_CURSOR
{
    dword * words;
    char * text;
    QUEST_MESSAGE_LIST_TAIL * list;
    QUEST_MESSAGE_EDIT * edit;
    QUEST_MESSAGE_AREA * area;
};

// The exported quest editor entity (0x42C8 bytes).
class QUEST_EDITOR : public Entity
{
public:
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(MESSAGE * message);

    int  BuildMenu();
    long BuildList(long old, RECT_F rect, char * dir, char * filter);

    void AppendDword(dword value)
    {
        memcpy(m_buffer + m_used, &value, sizeof(value));
        m_used += sizeof(value);
    }

    void AppendBytes(const void * data, dword length)
    {
        memcpy(m_buffer + m_used, data, length);
        m_used += length;
    }

    dword ReadDword(dword offset) const
    {
        dword value;
        memcpy(&value, m_buffer + offset, sizeof(value));
        return value;
    }

    int  BuildEdit();
    long BuildContent();
    long LoadContent(int index);
    int  BuildQuestTypes();
    int  BuildObjects();
    char * FormatContent();
    int  BuildWizard();
    void BuildItems();
    void BuildDialogs();
    void BuildGoods();
    long CreateEdit(long old, RECT_F rect);
    void BuildQuests();
    int  BuildRanks();

    dword m_04;                     // +0x004
    dword m_08;                     // +0x008
    dword m_0C;                     // +0x00C
    byte  m_pad10[0x74];            // +0x010 .. +0x083
    VAPI * m_api;                   // +0x084
    void * m_extra;                 // +0x088
    char  m_name[0x104];            // +0x08C .. +0x18F
    RECT_F m_rect0;                 // +0x190 .. +0x19F
    RECT_F m_rect1;                 // +0x1A0 .. +0x1AF
    RECT_F m_rect2;                 // +0x1B0 .. +0x1BF
    RECT_F m_rect3;                 // +0x1C0 .. +0x1CF
    RECT_F m_rect4;                 // +0x1D0 .. +0x1DF
    RECT_F m_rect5;                 // +0x1E0 .. +0x1EF
    char  m_buffer[0x4097];         // +0x1F0 .. +0x4286
    dword m_used;                   // +0x4288
    dword m_building;               // +0x428C
    dword m_selectedType;           // +0x4290
    int   m_fieldIndex;             // +0x4294
    long  m_recordList;             // +0x4298
    long  m_editMode;               // +0x429C
    long  m_42A0;                   // +0x42A0
    long  m_rightList;              // +0x42A4
    long  m_questList;              // +0x42A8
    long  m_hmenu;                  // +0x42AC
    long  m_nameEdit;               // +0x42B0
    long  m_wizardEdit;             // +0x42B4
    long  m_fontHeight;             // +0x42B8
    long  m_rightMode;              // +0x42BC
    long  m_contentList;            // +0x42C0
    float m_lineHeight;             // +0x42C4
};

#include "QUEST_EDITOR_data.h"

#endif
