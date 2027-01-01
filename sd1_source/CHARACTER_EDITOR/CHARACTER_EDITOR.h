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

#define CHARACTER_EDITOR_FIELD_COUNT 21
#define CHARACTER_EDITOR_FIELD_TEXT_CAPACITY 260
#define CHARACTER_EDITOR_TEXT_CAPACITY 260

class CHARACTER_EDITOR : public Entity, public ENTITY_BASE_FIELDS
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long viewportCode);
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

    VAPI *m_api;
    void *m_extra;
    SERVICE *m_world;
    char m_name[MAX_PATH];
    long m_hmenu;
    long m_charList;
    long m_model;
    long m_labelHandles[CHARACTER_EDITOR_FIELD_COUNT];
    long m_valueHandles[CHARACTER_EDITOR_FIELD_COUNT];
    long m_buttonHandles[CHARACTER_EDITOR_FIELD_COUNT];
    char m_values[CHARACTER_EDITOR_FIELD_COUNT][CHARACTER_EDITOR_FIELD_TEXT_CAPACITY];
    long m_rightList;
    long m_bg;
    long m_page;
    long m_timer;
    float m_angle;
    RECT_F m_rectList;
    RECT_F m_rectBg;
    RECT_F m_rectRight;
    long m_addressHandle;
    AREA_INFO m_islandInfo;
};

#define CHARACTER_EDITOR_MENU_COUNT 3

#define CHARACTER_EDITOR_RANK_COUNT 7

#include "CHARACTER_EDITOR_data.h"

#endif
