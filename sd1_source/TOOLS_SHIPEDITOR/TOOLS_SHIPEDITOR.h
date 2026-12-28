#ifndef _TOOLS_SHIPEDITOR_H_
#define _TOOLS_SHIPEDITOR_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "d_types.h"
#include "game_data.h"
#include "idf.h"
#include "entity.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "TOOLS_SHIPEDITOR_strings.h"
#include "game_date.h"

// ---------------------------------------------------------------------------
// Binary IDF reader (0x222C0 bytes).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// World data tables.
// ---------------------------------------------------------------------------
#include "world_data.h"
#include "ui_globals.h"
#include "math_constants.h"

inline const char *WORLD_DATA::GetField(int index, const char *name)
{
    strcpy(m_scratch, g_strZero);
    const char *value = m_idf.FindField(index, name);
    if (!value)
        return m_scratch;
    return value;
}

// World table with the module's trailing 4-byte scratch extension.
class SHIP_EDITOR_WORLD_DATA : public WORLD_DATA
{
public:
    byte m_pad_33884[4];  // +0x33884 .. +0x33887
};

// Editor state uses the shared 0xA60 PLAYER layout.

// ---------------------------------------------------------------------------
// Main ship editor entity (0x28E18 bytes).
// ---------------------------------------------------------------------------
struct SHIP_EDITOR_GOOD
{
    char m_name[0x27C];  // +0x000 .. +0x27B
    int m_weight;        // +0x27C
    int m_type;          // +0x280
    dword pad;           // +0x284
};

// Cursor over the payload starting at MESSAGE::reserved (+0x10).
class SHIP_EDITOR : public Entity
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword eventType, dword eventCode, dword);
    virtual long ProcessMessage(LPBYTE pData);

    int LoadNameTables();
    void LoadGoods();
    int BuildUI();
    void UpdateFromControls();
    void OnControlChanged(dword control, dword value, dword arg);
    void SaveShip();
    void LoadShip(const char *name);

    dword m_id;                     // +0x004
    dword m_serviceId;              // +0x008
    dword m_flags;                  // +0x00C
    byte m_pad10[0x74];             // +0x010 .. +0x083
    VAPI *m_api;                    // +0x084 engine entity API interface slot
    int m_dirty;                    // +0x088
    long m_list;                    // +0x08C
    long m_nameEdit;                // +0x090
    long m_shipTypeSpin;            // +0x094
    long m_crewSpin;                // +0x098
    long m_infoEdit;                // +0x09C
    long m_playerSkillSpin;         // +0x0A0
    long m_rigSpin;                 // +0x0A4
    long m_hullSpin;                // +0x0A8
    long m_cannon12Spin;            // +0x0AC
    long m_cannon16Spin;            // +0x0B0
    long m_cannon24Spin;            // +0x0B4
    long m_cannoneerSpin;           // +0x0B8
    long m_soldierSpin;             // +0x0BC
    long m_sailorSpin;              // +0x0C0
    dword unk_0C4;                  // +0x0C4
    long m_ammoSpin1;               // +0x0C8
    long m_ammoSpin2;               // +0x0CC
    long m_ammoSpin3;               // +0x0D0
    long m_ammoSpin4;               // +0x0D4
    byte m_padD8[0x0C];             // +0x0D8 .. +0x0E3
    long m_menu;                    // +0x0E4
    long m_weaponSpin;              // +0x0E8
    char m_currentShipName[0x100];  // +0x0EC .. +0x1EB
    int m_selectedWorldShip;        // +0x1EC
    int m_nationCount;              // +0x1F0
    dword unk_1F4;                  // +0x1F4
    int m_selectedShipIndex;        // +0x1F8
    char m_nations[16][0x40];       // +0x1FC .. +0x5FB
    SHIP_EDITOR_GOOD m_goods[256];  // +0x5FC .. +0x28DFB
    int m_goodsCount;               // +0x28DFC
    byte m_pad28E00[0x18];          // +0x28E00 .. +0x28E17
};

// ---------------------------------------------------------------------------
// Globals and widget helpers.
// ---------------------------------------------------------------------------

extern int g_eventOwner;
extern SHIP_EDITOR_WORLD_DATA g_world;
extern PLAYER g_shipEditorState;
extern char g_goods[128][0x20];
extern char g_items[128][0x20];
extern char g_emptyText1[4];
extern char g_emptyText2[16];

void __fastcall SetWidgetContext(VAPI *api, dword owner);
int __fastcall CreateEditControl(int id, float x, float y, float w, float h, const char *text, int param);
int __fastcall CreateBackgroundControl(int id, float x, float y, float w, float h, int style);
int __fastcall CreateSpinControl(dword *out, int value, int low, int high, int id, float x, float y, float w, float h,
                                 int param);
int __fastcall CreateMenuControl(dword *out, int id, float x, float y, float w, float h, int param);
int __fastcall CreateListControl(dword *out, int id, float x, float y, float w, float h, const char *title, int rows);

#endif
