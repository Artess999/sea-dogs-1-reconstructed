#ifndef _ISLAND_H_
#define _ISLAND_H_

#include <windows.h>
#include <stdlib.h>
#include "d_types.h"
#include "path.h"
#include "idf_reader.h"
#include "entity.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "game_date.h"

// The localized INI path helper: current-directory path, scratch key buffer,
// localized interface.ini path and the language token. 0x700 bytes.

// The shared entity base: one 0x158-byte block, identical layout to the other
// v1 entity bases.
class ISLAND_BASE : public Entity
{
public:
    ISLAND_BASE();

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);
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
    PLAYER *m_fort;          // +0x050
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

// Fort data objects use the shared 0xA60 PLAYER layout.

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
    PLAYER *m_fort;          // +0x50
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
    int parent;        // +0x124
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

// Cursor over the message payload words starting at message->reserved
// (message +0x10). Message 512 carries a raw float word followed by the
// remaining dwords; the union keeps the float-bit view explicit.
union ISLAND_MESSAGE_FLOAT
{
    dword bits;
    float value;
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

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(dword, dword, dword);
    virtual long ProcessMessage(LPBYTE pData);

    int LoadModels();
    void LoadContext(char *name);
    void FortYouCanEnter();
    void FortAssault();

    VAPI *m_api;                   // +0x158
    SERVICE *m_renderService;      // +0x15C
    SOUND_API *m_soundService;     // +0x160
    dword unk_164;                 // +0x164
    long m_islandId;               // +0x168
    LOCALIZED_PATH *m_path;        // +0x16C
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
    PLAYER *m_worldFort;           // +0x394
    PLAYER *m_fortData;            // +0x398
    int m_fortIndex;               // +0x39C
};

#endif
