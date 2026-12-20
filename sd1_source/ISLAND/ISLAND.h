#ifndef _ISLAND_H_
#define _ISLAND_H_

#include <windows.h>
#include <stdlib.h>
#include "d_types.h"
#include "idf.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

class ISLAND_FORT_TIME;
class ISLAND_FORT_DATA;

// The localized INI path helper: current-directory path, scratch key buffer,
// localized interface.ini path and the language token. 0x700 bytes.
class ISLAND_PATH
{
public:
    ISLAND_PATH(const char *file, const char *dir, const char *lang);
    ~ISLAND_PATH();

    int ResolveIni(char *source);
    char *GetKey(const char *key);

    char m_dir[0x100];       // +0x000 .. +0x0FF
    char m_key[0x400];       // +0x100 .. +0x4FF
    char m_ini[0x100];       // +0x500 .. +0x5FF
    char m_language[0x100];  // +0x600 .. +0x6FF
};

// The shared entity base: one 0x158-byte block, identical layout to the other
// v1 entity bases.
class ISLAND_BASE : public Entity
{
public:
    ISLAND_BASE();

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5);

    dword m_id;              // +0x004
    dword unk_08;            // +0x008
    dword m_flags;           // +0x00C
    long m_handle;           // +0x010
    dword unk_14;            // +0x014
    dword unk_18;            // +0x018
    char pad_01C[0x0C];      // +0x01C .. +0x027
    dword unk_28;            // +0x028
    char pad_02C[0x08];      // +0x02C .. +0x033
    dword unk_34;            // +0x034
    char pad_038[0x08];      // +0x038 .. +0x03F
    dword unk_40;            // +0x040
    char pad_044[0x0C];      // +0x044 .. +0x04F
    ISLAND_FORT_DATA *m_fort;  // +0x050
    char pad_054[0x30];        // +0x054 .. +0x083
    float m_matrix[16];      // +0x084 .. +0x0C3
    char pad_0C4[0x40];      // +0x0C4 .. +0x103
    dword unk_104[3];        // +0x104 .. +0x10F
    char pad_110[0x0C];      // +0x110 .. +0x11B
    dword unk_11C;           // +0x11C
    dword unk_120;           // +0x120
    dword unk_124;           // +0x124
    char pad_128[0x18];      // +0x128 .. +0x13F
    float m_value[6];        // +0x140 .. +0x157
};

// One field of a binary IDF record (132 bytes).
class ISLAND_IDF
{
public:
    ISLAND_IDF();
    virtual ~ISLAND_IDF();
    virtual BOOL Open(const char *filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char *FindField(int record, const char *fieldName);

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

// Time/calendar block embedded at +0xB0 of ISLAND_FORT_DATA. 0x5C bytes.
class ISLAND_FORT_TIME
{
public:
    ISLAND_FORT_TIME();

    virtual ~ISLAND_FORT_TIME()
    {
    }

    dword unk_04[6];  // +0x04 .. +0x1B
    dword unk_1C[6];  // +0x1C .. +0x33
    dword unk_34[6];  // +0x34 .. +0x4B (elements 3..5 = +0x40..+0x48)
    float unk_4C;     // +0x4C
    dword unk_50;     // +0x50
    dword unk_54;     // +0x54
    dword unk_58;     // +0x58
};

struct ISLAND_FORT_PTRS
{
    byte unk_00[0x04];  // +0x8C .. +0x8F
    int *m_teamFlags;   // +0x90
    dword m_statusFlags;  // +0x94
    byte unk_08[0x04];  // +0x98 .. +0x9B
    void *m_scriptList;  // +0x9C
    byte unk_14[0x0C];  // +0xA0 .. +0xAB
};

struct ISLAND_FORT_STATE
{
    byte unk_00[0x24];  // +0x4D4 .. +0x4F7
    char name[0x20];    // +0x4F8 .. +0x517
    dword unk_518;      // +0x518
    dword unk_51C;      // +0x51C
    float unk_520;      // +0x520
    int m_maxStrength;  // +0x524
    dword unk_528;      // +0x528
    int m_strength;     // +0x52C
    byte unk_530[0x250];  // +0x530 .. +0x77F
    byte unk_780[0x40];   // +0x780 .. +0x7BF
    dword unk_7C0;        // +0x7C0
};

struct ISLAND_FORT_STATE2
{
    dword m_flags;       // +0x7EC
    byte unk_7F0[0x0C];  // +0x7F0 .. +0x7FB
    byte unk_7FC[0x40];  // +0x7FC .. +0x83B
};

struct ISLAND_FORT_VALUES
{
    dword m_skills[9];    // +0x83C .. +0x85F
    dword m_penalty;      // +0x860
    byte unk_864[0x1D8];  // +0x864 .. +0xA3B
};

struct ISLAND_FORT_LINKS
{
    dword unk_A3C;           // +0xA3C
    void *m_linkedForts[6];  // +0xA40 .. +0xA57
};

struct ISLAND_FORT_REGION1
{
    byte unk_178[0x20];   // +0x178 .. +0x197
    char name[0x30];      // +0x198 .. +0x1C7
    int m_fortIndex;      // +0x1C8
    int unk_1CC;          // +0x1CC
    byte unk_1D0[0x298];  // +0x1D0 .. +0x467
    dword m_params[18];   // +0x468 .. +0x4AF
};

// The 0xA60-byte fort object: base entity vptr followed by the time block,
// state arrays and six sub-object links.
class ISLAND_FORT_DATA : public Entity
{
public:
    ISLAND_FORT_DATA();

    dword GetValue(int index);

    byte unk_04[0x80];            // +0x004 .. +0x083
    dword unk_84;                 // +0x084
    dword unk_88;                 // +0x088
    ISLAND_FORT_PTRS m_ptrs;      // +0x08C .. +0x0AB
    dword unk_AC;                 // +0x0AC
    ISLAND_FORT_TIME m_time;      // +0x0B0 .. +0x10B
    dword unk_10C;                // +0x10C
    dword unk_110[6];             // +0x110 .. +0x127
    dword unk_128;                // +0x128
    byte unk_12C[0x20];           // +0x12C .. +0x14B
    byte unk_14C[0x20];           // +0x14C .. +0x16B
    byte unk_16C[0x0C];           // +0x16C .. +0x177
    ISLAND_FORT_REGION1 m_region;  // +0x178 .. +0x4AF
    byte unk_4B0[0x24];            // +0x4B0 .. +0x4D3
    ISLAND_FORT_STATE m_state;    // +0x4D4 .. +0x7C3
    byte unk_7C4[0x28];           // +0x7C4 .. +0x7EB
    ISLAND_FORT_STATE2 m_extraState;  // +0x7EC .. +0x83B
    ISLAND_FORT_VALUES m_stats;       // +0x83C .. +0xA3B
    ISLAND_FORT_LINKS m_links;    // +0xA3C .. +0xA57
    dword unk_A58;                // +0xA58
    dword unk_A5C;                // +0xA5C
};

// Model/entity object returned by the engine API. Only the fields this module
// touches are named.
struct ISLAND_ENTITY
{
    dword unk_00;            // +0x00
    dword m_id;              // +0x04
    dword unk_08;            // +0x08
    dword m_flags;           // +0x0C
    dword m_texHandle;       // +0x10
    dword unk_14;            // +0x14
    dword unk_18;            // +0x18
    dword unk_1C;            // +0x1C
    byte unk_20[0x14];       // +0x20 .. +0x33
    dword m_ownerId;         // +0x34
    byte unk_38[0x18];       // +0x38 .. +0x4F
    ISLAND_FORT_DATA *m_fort;  // +0x50
    byte unk_54[0xBC];         // +0x54 .. +0x10F
    float m_boundsA[3];        // +0x110 .. +0x11B
    float m_boundsB[3];        // +0x11C .. +0x127
    dword unk_128;             // +0x128
    dword unk_12C;             // +0x12C
    dword unk_130;             // +0x130
    float m_radius;            // +0x134
    byte unk_138[0x08];        // +0x138 .. +0x13F
    dword m_placement[6];      // +0x140 .. +0x157
};

// The engine information object returned by VAPI::v31; the language name
// starts at +0x74.

// One 296-byte record of an island .def file.
struct ISLAND_DEF_RECORD
{
    dword unk_00;      // +0x000
    dword type;        // +0x004
    dword subtype;     // +0x008
    char name[0x100];  // +0x00C .. +0x10B
    dword posAX;       // +0x10C
    dword posAY;       // +0x110
    dword posAZ;       // +0x114
    dword posBX;       // +0x118
    dword posBY;       // +0x11C
    dword posBZ;       // +0x120
    dword parent;      // +0x124
};

// One runtime model entry (20 bytes) built from a .def record.
struct ISLAND_MODEL
{
    int id;           // +0x00
    int parentIndex;  // +0x04
    int depth;        // +0x08
    dword type;       // +0x0C
    dword subtype;    // +0x10
};

// One entry of the 0x9C array: 0x314 bytes with a name and a dword at +0x40.
struct ISLAND_SCRIPT_RECORD
{
    char name[0x40];    // +0x00 .. +0x3F
    dword m_fortIndex;  // +0x40
    byte pad44[0x2D0];  // +0x44 .. +0x313
};

struct ISLAND_SCRIPT_LIST
{
    int count;                        // +0x00
    ISLAND_SCRIPT_RECORD records[1];  // +0x04
};

// Typed message views for the three payload shapes ProcessMessage handles.
struct ISLAND_MESSAGE_200
{
    MESSAGE_HEAD head;  // +0x00
    float m_floatValue;  // +0x10
    dword m_intValue;    // +0x14
    dword m_block[3];    // +0x18 .. +0x23
    dword m_valueA;      // +0x24
    dword m_valueB;      // +0x28
};

struct ISLAND_MESSAGE_19
{
    MESSAGE_HEAD head;  // +0x00
    dword unk_10;       // +0x10
    dword m_blockA0;    // +0x14
    dword m_blockA1;    // +0x18
    dword m_blockA2;    // +0x1C
    dword unk_20;       // +0x20
    dword unk_24;       // +0x24
    dword unk_28;       // +0x28
    dword m_blockB0;    // +0x2C
    dword m_blockB1;    // +0x30
    dword m_blockB2;    // +0x34
};

// The island entity. 0x3A0 bytes.
class ISLAND : public ISLAND_BASE
{
public:
    ISLAND()
    {
        m_models = 0;
        m_islandId = -1;
        m_fortData = 0;
        m_path = 0;
    }

    virtual ~ISLAND()
    {
        if (m_models)
            free(m_models);
        m_models = 0;
        if (m_fortData)
            delete m_fortData;
        if (m_path)
            delete m_path;
    }

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword ProcessMessage(dword, dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);

    int LoadModels();
    void LoadContext(char *name);
    void FortYouCanEnter();
    void FortAssault();

    VAPI *m_api;                   // +0x158
    SERVICE *m_service2;           // +0x15C
    SOUND_API *m_service3;         // +0x160
    dword unk_164;                 // +0x164
    long m_islandId;               // +0x168
    ISLAND_PATH *m_path;           // +0x16C
    char m_modelsDir[0x100];       // +0x170 .. +0x26F
    char m_modelsID[0x104];        // +0x270 .. +0x373
    ISLAND_MODEL *m_models;        // +0x374
    int m_modelCount;              // +0x378
    int m_mainModelId;             // +0x37C
    dword unk_380;                 // +0x380
    dword m_notifyDataA;           // +0x384
    dword m_notifyDataB;           // +0x388
    dword m_notifyDataC;           // +0x38C
    int m_notifyOnLoad;            // +0x390
    ISLAND_FORT_DATA *m_worldFort;  // +0x394
    ISLAND_FORT_DATA *m_fortData;  // +0x398
    int m_fortIndex;               // +0x39C
};

#endif
