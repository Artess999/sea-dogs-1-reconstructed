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
#include "entity_base.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "TOOLS_SHIPEDITOR_strings.h"
#include "game_date.h"

#include "world_data.h"
#include "ui_globals.h"
#include "math_constants.h"

#define SHIPEDITOR_GOOD_COUNT 256
#define SHIPEDITOR_GOOD_NAME_CAPACITY 636

#define SHIPEDITOR_NATION_COUNT 16
#define SHIPEDITOR_NATION_NAME_CAPACITY 64
#define SHIPEDITOR_CURRENT_SHIP_NAME_CAPACITY 256

#define SHIPEDITOR_EMPTY_NAME_CAPACITY 4
#define SHIPEDITOR_EMPTY_INFO_CAPACITY 16

inline const char *WORLD_DATA::GetField(int recordIndex, const char *name)
{
    strcpy(m_scratch, g_strZero);
    const char *fieldValue = m_idf.FindField(recordIndex, name);
    if (!fieldValue)
        return m_scratch;
    return fieldValue;
}

class SHIP_EDITOR_WORLD_DATA : public WORLD_DATA
{
public:
    byte m_pad_33884[4];
};

struct SHIP_EDITOR_GOOD
{
    char m_name[SHIPEDITOR_GOOD_NAME_CAPACITY];
    int m_weight;
    int m_type;
    dword pad;
};

class SHIP_EDITOR : public Entity, public ENTITY_BASE_FIELDS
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
    void OnControlChanged(dword control, dword value, dword notifyArg);
    void SaveShip();
    void LoadShip(const char *name);

    VAPI *m_api;
    int m_dirty;
    long m_list;
    long m_nameEdit;
    long m_shipTypeSpin;
    long m_crewSpin;
    long m_infoEdit;
    long m_playerSkillSpin;
    long m_rigSpin;
    long m_hullSpin;
    long m_cannon12Spin;
    long m_cannon16Spin;
    long m_cannon24Spin;
    long m_cannoneerSpin;
    long m_soldierSpin;
    long m_sailorSpin;
    dword unk_0C4;
    long m_ammoSpin1;
    long m_ammoSpin2;
    long m_ammoSpin3;
    long m_ammoSpin4;
    byte m_pad_D8[0x0C];
    long m_menu;
    long m_weaponSpin;
    char m_currentShipName[SHIPEDITOR_CURRENT_SHIP_NAME_CAPACITY];
    int m_selectedWorldShip;
    int m_nationCount;
    dword unk_1F4;
    int m_selectedShipIndex;
    char m_nations[SHIPEDITOR_NATION_COUNT][SHIPEDITOR_NATION_NAME_CAPACITY];
    SHIP_EDITOR_GOOD m_goods[SHIPEDITOR_GOOD_COUNT];
    int m_goodsCount;
    byte m_pad28E00[0x18];
};

extern int g_eventOwner;
extern SHIP_EDITOR_WORLD_DATA g_world;
extern PLAYER g_shipEditorState;
extern char g_goods[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
extern char g_items[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
extern char g_emptyText1[SHIPEDITOR_EMPTY_NAME_CAPACITY];
extern char g_emptyText2[SHIPEDITOR_EMPTY_INFO_CAPACITY];

void __fastcall SetWidgetContext(VAPI *api, dword owner);
int __fastcall CreateEditControl(int id, float x, float y, float width, float height, const char *text, int flags);
int __fastcall CreateBackgroundControl(int id, float x, float y, float width, float height, int style);
int __fastcall CreateSpinControl(dword *out, int initialValue, int low, int high, int id, float x, float y, float width,
                                 float height, int flags);
int __fastcall CreateMenuControl(dword *out, int id, float x, float y, float width, float height, int flags);
int __fastcall CreateListControl(dword *out, int id, float x, float y, float width, float height, const char *title,
                                 int rows);

#endif
