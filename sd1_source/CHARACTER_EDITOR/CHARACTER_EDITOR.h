#ifndef _CHARACTER_EDITOR_H_
#define _CHARACTER_EDITOR_H_

#include <windows.h>
#include "d_types.h"
#include "idf.h"
#include "entity.h"
#include "message.h"
#include "service.h"
#include "vapi.h"

// The model instance returned by VAPI::v40: flags at +0x0C, animation handle
// at +0x10, animation outputs at +0x110..+0x150.
struct CHARACTER_MODEL
{
    byte unk_000[0x0C];  // +0x000 .. +0x00B
    dword flags;         // +0x00C
    dword m_010;         // +0x010
    byte unk_014[0xFC];  // +0x014 .. +0x10F
    float m_110[3];      // +0x110 .. +0x11B
    float m_11C[3];      // +0x11C .. +0x127
    float m_128[3];      // +0x128 .. +0x133
    float m_134;         // +0x134
    byte unk_138[8];     // +0x138 .. +0x13F
    float m_140;         // +0x140
    float m_144;         // +0x144
    float m_148;         // +0x148
    float m_14C;         // +0x14C
    float m_150;         // +0x150
    float m_154;         // +0x154
};

// The 0x5C-byte time/value block embedded at +0xB0 of CHARACTER_DATA.
class CHARACTER_TIME
{
public:
    CHARACTER_TIME();

    virtual ~CHARACTER_TIME()
    {
    }

    dword m_04[6];  // +0x04 .. +0x1B
    dword m_1C[6];  // +0x1C .. +0x33
    dword m_34[6];  // +0x34 .. +0x4B
    float m_4C;     // +0x4C
    dword m_50;     // +0x50
    dword m_54;     // +0x54
    dword m_58;     // +0x58
};

// The 0x48-byte island/address block copied from message type 0x1F40.
struct CHARACTER_ISLAND_INFO
{
    char m_name[0x40];  // +0x00 .. +0x3F
    dword m_value;      // +0x40
    dword unk_44;       // +0x44
};

// The 0x338-byte character body block at CHARACTER_DATA +0x178.
struct CHARACTER_DATA_BODY
{
    char m_name[0x20];               // +0x000 .. +0x01F
    char m_file[0x20];               // +0x020 .. +0x03F
    dword m_1B8;                     // +0x040
    dword m_1BC;                     // +0x044
    dword m_1C0;                     // +0x048
    dword m_type;                    // +0x04C
    dword m_nation;                  // +0x050
    int m_class;                     // +0x054
    dword m_exp;                     // +0x058
    dword m_1D4;                     // +0x05C
    byte m_pad1D8[0x1FC];            // +0x060 .. +0x25B
    dword m_relation;                // +0x25C
    byte m_pad260[0x0C];             // +0x260 .. +0x26B
    dword m_flags;                   // +0x26C
    char m_model[0x20];              // +0x270 .. +0x28F
    char m_ship[0x20];               // +0x290 .. +0x2AF
    char m_dialog[0x20];             // +0x2B0 .. +0x2CF
    char m_speech[0x20];             // +0x2D0 .. +0x2EF
    CHARACTER_ISLAND_INFO m_island;  // +0x2F0 .. +0x337
};

// The 0x2F0-byte state block at CHARACTER_DATA +0x4D4.
struct CHARACTER_DATA_STATE
{
    byte pad00[0x4C];   // +0x000 .. +0x04B
    float m_520;        // +0x04C
    byte pad50[0x2A0];  // +0x050 .. +0x2EF
};

// The 0x50-byte block at CHARACTER_DATA +0x7EC.
struct CHARACTER_DATA_BLOCK7EC
{
    byte pad00[0x0C];  // +0x00 .. +0x0B
    float m_7F8;       // +0x0C
    byte pad10[0x40];  // +0x10 .. +0x4F
};

// The 0x200-byte skill block at CHARACTER_DATA +0x83C.
struct CHARACTER_DATA_SKILLS
{
    dword m_values[9];  // +0x00 .. +0x23
    byte pad24[0x1DC];  // +0x24 .. +0x1FF
};

// The 0x1C-byte tail block at CHARACTER_DATA +0xA3C.
struct CHARACTER_DATA_TAIL
{
    dword m_rank;     // +0x00
    dword unk_04[6];  // +0x04 .. +0x1B
};

// The module's static character-data object (0xA60 bytes).
class CHARACTER_DATA : public Entity
{
public:
    CHARACTER_DATA();

    void *Serialize(int *size);
    void *SerializeData(int *size);
    int Deserialize(void *data);
    int DeserializeData(void *data);
    int CalcExperience(int level);

    byte m_pad04[0x80];                  // +0x004 .. +0x083
    dword m_84;                          // +0x084
    dword m_88;                          // +0x088
    byte m_8C[0x20];                     // +0x08C .. +0x0AB
    dword m_AC;                          // +0x0AC
    CHARACTER_TIME m_time;               // +0x0B0 .. +0x10B
    dword m_10C;                         // +0x10C
    dword m_110[6];                      // +0x110 .. +0x127
    dword m_128;                         // +0x128
    dword m_12C[8];                      // +0x12C .. +0x14B
    dword m_14C[8];                      // +0x14C .. +0x16B
    dword m_16C[3];                      // +0x16C .. +0x177
    CHARACTER_DATA_BODY m_body;          // +0x178 .. +0x4AF
    dword m_4B0[9];                      // +0x4B0 .. +0x4D3
    CHARACTER_DATA_STATE m_state;        // +0x4D4 .. +0x7C3
    dword m_7C4[10];                     // +0x7C4 .. +0x7EB
    CHARACTER_DATA_BLOCK7EC m_block7EC;  // +0x7EC .. +0x83B
    CHARACTER_DATA_SKILLS m_skills;      // +0x83C .. +0xA3B
    CHARACTER_DATA_TAIL m_tail;          // +0xA3C .. +0xA57
    dword m_A58;                         // +0xA58
    dword m_A5C;                         // +0xA5C
};

// The 0x950-byte on-disk record built by CHARACTER_DATA::SerializeData.
struct CHARACTER_DATA_RECORD
{
    dword size;                        // +0x000
    dword m_AC;                        // +0x004
    dword m_128;                       // +0x008
    dword m_12C[8];                    // +0x00C .. +0x02B
    dword m_14C[8];                    // +0x02C .. +0x04B
    dword m_16C[3];                    // +0x04C .. +0x057
    CHARACTER_DATA_BODY body;          // +0x058 .. +0x38F
    dword m_4B0[9];                    // +0x390 .. +0x3B3
    CHARACTER_DATA_STATE state;        // +0x3B4 .. +0x6A3
    dword m_7C4[10];                   // +0x6A4 .. +0x6CB
    CHARACTER_DATA_BLOCK7EC block7EC;  // +0x6CC .. +0x71B
    dword m_time34[6];                 // +0x71C .. +0x733
    CHARACTER_DATA_SKILLS skills;      // +0x734 .. +0x933
    dword m_tail[7];                   // +0x934 .. +0x94F
};

// Binary IDF field and cached record layout shared by the records reader.
class CHARACTER_IDF
{
public:
    CHARACTER_IDF();
    virtual ~CHARACTER_IDF();
    virtual BOOL Open(const char *filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    int FindRecord(const char *fieldName, const char *fieldValue);
    const char *GetField(int record, const char *fieldName);

    dword m_header0;              // +0x0004
    int m_recordCount;            // +0x0008
    dword m_header2;              // +0x000C
    dword m_fieldCount;           // +0x0010
    IDF_FIELD m_fields[32];       // +0x0014 .. +0x1093
    dword m_cacheEnabled;         // +0x1094
    int m_cacheCount;             // +0x1098
    int m_cacheNext;              // +0x109C
    dword m_cacheIds[32];         // +0x10A0 .. +0x111F
    IDF_CACHE_ENTRY m_cache[32];  // +0x1120 .. +0x2219F
    HANDLE m_hFile;               // +0x221A0
    dword m_currentRecord;        // +0x221A4
    dword unk_221A8;              // +0x221A8
    char m_filename[MAX_PATH];    // +0x221AC .. +0x222AF
    dword *m_offsets;             // +0x222B0
    dword *m_keys;                // +0x222B4
    dword unk_222B8;              // +0x222B8
    int m_lastFieldIndex;         // +0x222BC
};

// The message whose payload at +0x14 carries the 0x48-byte island block.
struct CHARACTER_ISLAND_MESSAGE
{
    MESSAGE_HEAD head;           // +0x00
    dword reserved;              // +0x10
    CHARACTER_ISLAND_INFO data;  // +0x14 .. +0x5B
};

// Cursor over the 0x38D payload; text is the NUL-terminated string at +0x1C.
union CHARACTER_MESSAGE_CURSOR
{
    dword *words;
    char *text;
};

// The exported character editor entity (0x1880 bytes).
class CHARACTER_EDITOR : public Entity
{
public:
    virtual dword Init(void *api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(MESSAGE *message);

    int BuildMenu();
    int BuildCharacterList();
    int BuildFields(int update);
    dword DestroyControls();
    int BuildResourceList(const char *group, const char *filter);
    int BuildDialogList(const char *group, const char *filter);
    int ShowNations();
    int ShowRelations();
    dword SaveCharacter();
    dword LoadCharacter(const char *name);
    int ShowTypes();
    int ShowRanks();

    dword m_04;                          // +0x004
    dword m_08;                          // +0x008
    dword m_0C;                          // +0x00C
    byte m_pad10[0x74];                  // +0x010 .. +0x083
    VAPI *m_api;                         // +0x084
    void *m_extra;                       // +0x088
    SERVICE *m_world;                    // +0x08C
    char m_name[0x104];                  // +0x090 .. +0x193
    long m_hmenu;                        // +0x194
    long m_charList;                     // +0x198
    long m_model;                        // +0x19C
    long m_labelHandles[21];             // +0x1A0 .. +0x1F3
    long m_valueHandles[21];             // +0x1F4 .. +0x247
    long m_buttonHandles[21];            // +0x248 .. +0x29B
    char m_values[21][0x104];            // +0x29C .. +0x17EF
    long m_rightList;                    // +0x17F0
    long m_bg;                           // +0x17F4
    long m_page;                         // +0x17F8
    long m_timer;                        // +0x17FC
    float m_angle;                       // +0x1800
    RECT_F m_rectList;                   // +0x1804 .. +0x1813
    RECT_F m_rectBg;                     // +0x1814 .. +0x1823
    RECT_F m_rectRight;                  // +0x1824 .. +0x1833
    long m_addressHandle;                // +0x1834
    CHARACTER_ISLAND_INFO m_islandInfo;  // +0x1838 .. +0x187F
};

#include "CHARACTER_EDITOR_data.h"

#endif
