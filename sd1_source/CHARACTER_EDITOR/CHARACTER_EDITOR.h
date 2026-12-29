#ifndef _CHARACTER_EDITOR_H_
#define _CHARACTER_EDITOR_H_

#include <windows.h>
#include "d_types.h"
#include "idf_reader.h"
#include "entity.h"
#include "entity_base.h"
#include "game_entity.h"
#include "player_types.h"
#include "message.h"
#include "service.h"
#include "vapi.h"
#include "quest_file.h"
#include "game_date.h"

// The 0x48-byte island/address block copied from message type 0x1F40.

// Character data uses the shared 0xA60 PLAYER layout. The 0x950-byte on-disk
// record built by PLAYER::SerializeData is PLAYER_SAVE (player_types.h).

// Binary IDF field and cached record layout shared by the records reader.

// Cursor over the 0x38D payload; text is the NUL-terminated string at +0x1C.
// The exported character editor entity (0x1880 bytes).
class CHARACTER_EDITOR : public Entity, public ENTITY_BASE_FIELDS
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
