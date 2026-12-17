#ifndef _ACTION_EDITOR_H_
#define _ACTION_EDITOR_H_

#include <windows.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

struct ACTION_TYPE
{
    char * name;            // +0x00
    char * format;          // +0x04
};

struct ACTION_RESOURCE
{
    char * dir;             // +0x00
    char * filter;          // +0x04
};

// The 0x48-byte island/address block used by the Location ('a') parameter.
struct ACTION_AREA_INFO
{
    char  name[0x40];       // +0x00 .. +0x3F
    dword value;            // +0x40
    dword unk_44;           // +0x44
};

// 0x38D payload: the selected item index at +0x10, then length/text at
// +0x18/+0x1C for ws_list string notifications.
struct ACTION_MESSAGE_STRING
{
    MESSAGE_HEAD head;      // +0x00 .. +0x0F
    dword index;            // +0x10
    dword unk_14;           // +0x14
    dword length;           // +0x18
    char  text[1];          // +0x1C
};

// 0x393 edit-string payload: length at +0x10 and text at +0x14.
struct ACTION_MESSAGE_EDIT
{
    MESSAGE_HEAD head;      // +0x00 .. +0x0F
    dword length;           // +0x10
    char  text[1];          // +0x14
};

// 0x1F40 payload: a dword followed by the 0x48-byte area block at +0x14.
struct ACTION_MESSAGE_AREA
{
    MESSAGE_HEAD head;      // +0x00 .. +0x0F
    dword value;            // +0x10
    ACTION_AREA_INFO info;  // +0x14 .. +0x5B
};

// One record of a binary .ql quest file. The record header is 0x10C bytes;
// the name string follows the three header dwords.
struct ACTION_QUEST_RECORD
{
    dword unk_00;           // +0x000
    dword size;             // +0x004, dynamic data length
    void * data;            // +0x008, loaded data pointer
    char  name[0x100];      // +0x00C
};

// Embedded quest-file reader at ACTION_EDITOR +0x08C (0x434 bytes).
class ACTION_QUEST_FILE
{
public:
    ACTION_QUEST_FILE();
    ~ACTION_QUEST_FILE();

    int SetDirectory(char * dir);
    int Open(char * filename);
    int LoadRecord(int index);
    int ReadHeader();
    const char * GetRecordName(int index);

    dword m_header[3];              // +0x000 .. +0x00B
    ACTION_QUEST_RECORD m_record;   // +0x00C .. +0x117
    int   m_index;                  // +0x118
    char  m_dir[0x104];             // +0x11C .. +0x21F
    char  m_file[0x104];            // +0x220 .. +0x323
    char  m_path[0x104];            // +0x324 .. +0x427
    int   m_opened;                 // +0x428
    void *m_data;                   // +0x42C
    dword m_dataSize;               // +0x430
};

// Binary IDF field and cached record layout shared by the items/goods reader.
struct ACTION_IDF_FIELD
{
    dword unk_00;                   // +0x00
    char  name[0x40];               // +0x04 .. +0x43
    char  value[0x40];              // +0x44 .. +0x83
};

struct ACTION_IDF_CACHE
{
    dword fieldCount;               // +0x00
    ACTION_IDF_FIELD fields[32];    // +0x04 .. +0x1083
};

// 0x222C0-byte binary IDF reader used for items.idf and goods.idf.
class ACTION_IDF
{
public:
    ACTION_IDF();
    virtual ~ACTION_IDF();
    virtual BOOL Open(const char * filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char * GetField(int record, const char * fieldName);

    dword m_header0;                // +0x004
    int   m_recordCount;            // +0x008
    dword m_header2;                // +0x00C
    dword m_fieldCount;             // +0x010
    ACTION_IDF_FIELD m_fields[32];  // +0x014 .. +0x1093
    dword m_cacheEnabled;           // +0x1094
    int   m_cacheCount;             // +0x1098
    int   m_cacheNext;              // +0x109C
    dword m_cacheIds[32];           // +0x10A0 .. +0x111F
    ACTION_IDF_CACHE m_cache[32];   // +0x1120 .. +0x2219F
    HANDLE m_hFile;                 // +0x221A0
    dword m_currentRecord;          // +0x221A4
    dword m_221A8;                  // +0x221A8
    char  m_filename[MAX_PATH];     // +0x221AC .. +0x222AF
    dword * m_offsets;              // +0x222B0
    dword * m_keys;                 // +0x222B4
    dword m_222B8;                  // +0x222B8
    int   m_lastFieldIndex;         // +0x222BC
};

// The exported action editor entity (0x46E0 bytes).
class ACTION_EDITOR : public Entity
{
public:
    virtual ~ACTION_EDITOR() {}
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(MESSAGE * message);

    int  BuildMenu();
    long BuildActionList(long old, RECT_F rect, char * dir, char * filter);
    int  BuildEdit();
    long BuildActionContent(char * name);
    void LoadActionRecord(char * name, int index);
    int  BuildWizard();
    int  BuildCommands();
    int  BuildObjects();
    char * FormatAction();
    int  BuildStates();
    void BuildItems();
    void BuildDialogs();
    void BuildQuests();
    void BuildDialogNodes();
    void BuildDialogLinks();
    void BuildGoods();
    int  SaveAction();
    int  DeleteActionRecord(int index);
    long CreateEdit(long old, RECT_F rect);
    int  FindFieldOffset(byte * buffer, int len, byte target);

    dword m_04;                     // +0x004
    dword m_08;                     // +0x008
    dword m_0C;                     // +0x00C
    byte  m_pad10[0x74];            // +0x010 .. +0x083
    VAPI * m_api;                   // +0x084
    void * m_extra;                 // +0x088
    ACTION_QUEST_FILE m_quest;      // +0x08C .. +0x4BF
    long  m_hmenu;                  // +0x4C0
    long  m_actionList;             // +0x4C4
    long  m_nameEdit;               // +0x4C8
    long  m_contentList;            // +0x4CC
    long  m_rightList;              // +0x4D0
    long  m_wizardEdit;             // +0x4D4
    char  m_name[0x104];            // +0x4D8 .. +0x5DB
    RECT_F m_rect0;                 // +0x5DC
    RECT_F m_rect1;                 // +0x5EC
    RECT_F m_rect2;                 // +0x5FC
    RECT_F m_rect3;                 // +0x60C
    long  m_fontHeight;             // +0x61C
    float m_lineHeight;             // +0x620
    long  m_624;                    // +0x624
    long  m_628;                    // +0x628
    long  m_mode;                   // +0x62C
    long  m_630;                    // +0x630
    long  m_634;                    // +0x634
    byte  m_buffer[0x4094];         // +0x638 .. +0x46CB
    word  m_46CC;                   // +0x46CC
    byte  m_46CE;                   // +0x46CE
    byte  m_pad46CF;                // +0x46CF
    dword m_used;                   // +0x46D0
    dword m_building;               // +0x46D4
    dword m_selectedType;           // +0x46D8
    dword m_fieldIndex;             // +0x46DC
};

#include "ACTION_EDITOR_data.h"

#endif
