#ifndef _CHARACTER_EDITOR_H_
#define _CHARACTER_EDITOR_H_

#include <windows.h>
#include "d_types.h"
#include "idf_reader.h"
#include "entity.h"
#include "player_types.h"
#include "message.h"
#include "service.h"
#include "vapi.h"
#include "quest_file.h"
#include "game_date.h"

// The model instance returned by VAPI::v40: flags at +0x0C, animation handle
// at +0x10, animation outputs at +0x110..+0x150.
struct CHARACTER_MODEL
{
    byte unk_000[0x0C];  // +0x000 .. +0x00B
    dword flags;         // +0x00C
    dword m_animation;   // +0x010
    byte unk_014[0xFC];  // +0x014 .. +0x10F
    float m_min[3];      // +0x110 .. +0x11B
    float m_max[3];      // +0x11C .. +0x127
    float unk_128[3];    // +0x128 .. +0x133
    float m_radius;      // +0x134
    byte unk_138[8];     // +0x138 .. +0x13F
    float m_posX;        // +0x140
    float m_posY;        // +0x144
    float m_posZ;        // +0x148
    float m_rotX;        // +0x14C
    float m_rotY;        // +0x150
    float m_rotZ;        // +0x154
};

// The 0x48-byte island/address block copied from message type 0x1F40.

// Character data uses the shared 0xA60 PLAYER layout.

// The 0x950-byte on-disk record built by PLAYER::SerializeData.
struct CHARACTER_DATA_RECORD
{
    dword size;                        // +0x000
    dword unk_AC;                      // +0x004
    dword unk_128;                     // +0x008
    dword unk_12C[8];                  // +0x00C .. +0x02B
    dword unk_14C[8];                  // +0x02C .. +0x04B
    dword unk_16C[3];                  // +0x04C .. +0x057
    PLAYER_PROFILE body;               // +0x058 .. +0x38F
    dword unk_4B0[9];                  // +0x390 .. +0x3B3
    PLAYER_SHIP state;                 // +0x3B4 .. +0x6A3
    dword unk_7C4[10];                 // +0x6A4 .. +0x6CB
    PLAYER_RIG_DATA block7EC;          // +0x6CC .. +0x71B
    dword unk_timeData[6];             // +0x71C .. +0x733
    PLAYER_BLOCK skills;               // +0x734 .. +0x933
    dword unk_tail[7];                 // +0x934 .. +0x94F
};

// Binary IDF field and cached record layout shared by the records reader.

// Cursor over the 0x38D payload; text is the NUL-terminated string at +0x1C.
// The exported character editor entity (0x1880 bytes).
class CHARACTER_EDITOR : public Entity
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword a, long b);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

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

    dword m_id;                          // +0x004
    dword unk_08;                        // +0x008
    dword m_flags;                       // +0x00C
    byte pad_010[0x74];                  // +0x010 .. +0x083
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
    AREA_INFO m_islandInfo;              // +0x1838 .. +0x187F
};

#include "CHARACTER_EDITOR_data.h"

#endif
