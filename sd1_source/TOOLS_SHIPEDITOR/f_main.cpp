#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "TOOLS_SHIPEDITOR.h"
#include "message_cursor.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new SHIP_EDITOR;
}

static void CopyTextBounded(char *destination, int capacity, const char *source)
{
    if (capacity <= 0)
    {
        return;
    }
    if (!source)
    {
        source = "";
    }
    strncpy(destination, source, capacity - 1);
    destination[capacity - 1] = 0;
}

static int ReadFileBlock(FILE *file, void *buffer, int size)
{
    memset(buffer, 0, size);
    return fread(buffer, size, 1, file) == 1;
}

int SHIP_EDITOR::LoadNameTables()
{
    IDF idf;
    if (!idf.Open("resource\\worlds\\goods.idf"))
        return 0;

    int recordCount = idf.m_recordCount;
    {
        for (int goodsIndex = 0; goodsIndex < recordCount && goodsIndex < PLAYER_GOODS_CAPACITY; ++goodsIndex)
        {
            const char *name = idf.FindField(goodsIndex, "name");
            if (name)
                CopyTextBounded(g_goods[goodsIndex], PLAYER_GOODS_NAME_CAPACITY, name);
        }
    }
    idf.Close();

    if (!idf.Open("resource\\worlds\\items.idf"))
        return 0;

    recordCount = idf.m_recordCount;
    {
        for (int itemIndex = 0; itemIndex < recordCount && itemIndex < PLAYER_GOODS_CAPACITY; ++itemIndex)
        {
            const char *name = idf.FindField(itemIndex, "name");
            if (name)
                CopyTextBounded(g_items[itemIndex], PLAYER_GOODS_NAME_CAPACITY, name);
        }
    }
    idf.Close();
    return 1;
}

void SHIP_EDITOR::LoadGoods()
{
    IDF idf;
    char imageListPath[256];
    char goodsIconPath[256];

    if (!idf.Open("RESOURCE\\WORLDS\\goods.idf"))
        return;

    m_goodsCount = 0;
    for (int goodIndex = 0; goodIndex < (int)(SHIPEDITOR_GOOD_COUNT); ++goodIndex)
    {
        const char *name = idf.FindField(goodIndex, "name");
        if (!name)
            break;

        CopyTextBounded(m_goods[goodIndex].m_name, SHIPEDITOR_GOOD_NAME_CAPACITY, name);
        const char *filename = idf.FindField(goodIndex, "filename");
        if (filename)
        {
            _snprintf(imageListPath, sizeof(imageListPath), "RESOURCE\\IMAGES\\GOODS\\%s.txt", filename);
            imageListPath[sizeof(imageListPath) - 1] = 0;
            _snprintf(goodsIconPath, sizeof(goodsIconPath), "GOODS\\%s64.tga", filename);
            goodsIconPath[sizeof(goodsIconPath) - 1] = 0;
        }
        else
        {
            imageListPath[0] = 0;
            goodsIconPath[0] = 0;
        }
        m_goods[goodIndex].m_type = 0;
        m_goods[goodIndex].m_weight = 0;
        const char *typeField = idf.FindField(goodIndex, "type");
        if (typeField)
        {
            sscanf(typeField, "%d", &m_goods[goodIndex].m_type);
        }
        const char *weightField = idf.FindField(goodIndex, "weight");
        if (weightField)
        {
            sscanf(weightField, "%d", &m_goods[goodIndex].m_weight);
        }
        ++m_goodsCount;
    }
    idf.Close();
}

BOOL SHIP_EDITOR::Init(void *api)
{
    g_api = (VAPI *)api;
    if (!api)
        return 0;

    m_flags = 1;
    g_extraApi = (VAPI *)g_api->GetCoreInterface(-1);

    m_nationCount = 0;
    m_currentShipName[0] = 0;

    memset(&g_shipEditorState.m_profile, 0, sizeof(g_shipEditorState.m_profile));
    memset(&g_shipEditorState.m_ship, 0, sizeof(g_shipEditorState.m_ship));
    memset(&g_shipEditorState.m_shipSkills, 0, sizeof(g_shipEditorState.m_shipSkills));

    LoadNameTables();
    g_shipEditorState.SetTables((void *)g_goods, (void *)g_items);
    BuildUI();
    return 1;
}

static inline int LoadNationsInto(SHIP_EDITOR *self)
{
    IDF idf;
    if (!idf.Open("RESOURCE\\WORLDS\\nations.idf"))
        return 0;
    memset(self->m_nations, 0, sizeof(self->m_nations));
    int nationIndex = 0;
    while (nationIndex < SHIPEDITOR_NATION_COUNT)
    {
        const char *name = idf.FindField(nationIndex, "name");
        if (!name)
            break;
        CopyTextBounded(self->m_nations[nationIndex], SHIPEDITOR_NATION_NAME_CAPACITY, name);
        ++nationIndex;
    }
    idf.Close();
    return nationIndex;
}

int SHIP_EDITOR::BuildUI()
{
    m_dirty = 1;
    g_world.CheckAll();
    LoadGoods();
    SetWidgetContext(g_api, m_id);

    int nationCount = LoadNationsInto(this);
    m_nationCount = nationCount;

    CreateListControl((dword *)&m_list, -1, 0.0f, 30.0f, 175.0f, 540.0f, "Ship List", 7);
    WIN32_FIND_DATAA findData;
    HANDLE findHandle = FindFirstFileA(g_strShipFilePattern, &findData);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_CLEAR_LIST, m_list, -1, 0);
    if (findHandle != INVALID_HANDLE_VALUE)
    {
        do
        {
            (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_list, -1, g_strFormatS,
                                          strlen(findData.cFileName) + 1, findData.cFileName);
        } while (FindNextFileA(findHandle, &findData));
        FindClose(findHandle);
    }

    CreateBackgroundControl(0x40, 180.0f, 30.0f, 619.0f, 540.0f, 3);

    CreateMenuControl((dword *)&m_menu, -1, 0.0f, 0.0f, 799.0f, 25.0f, 3);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_menu, -1, "s", strlen("New Ship") + 1, "New Ship");
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_menu, -1, "s", strlen("Exit ") + 1, "Exit ");

    CreateEditControl(-1, 390.0f, 50.0f, 200.0f, 0.0f, "S H I P   E D I T O R", 0x2080);
    CreateEditControl(-1, 190.0f, 90.0f, 0.0f, 0.0f, "Profile name:", 0x180);
    m_nameEdit = CreateEditControl(-1, 295.0f, 85.0f, 210.0f, 30.0f, g_emptyText1, 0x882);
    CreateEditControl(-1, 190.0f, 150.0f, 0.0f, 0.0f, "Crew number:", 0x180);

    CreateSpinControl((dword *)&m_crewSpin, 0, 0, 200, -1, 295.0f, 145.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 190.0f, 120.0f, 0.0f, 0.0f, "Ship type:", 0x180);
    CreateEditControl(-1, 190.0f, 200.0f, 0.0f, 0.0f, "Player skill:", 0x180);

    CreateSpinControl((dword *)&m_playerSkillSpin, 3, 1, 12, -1, 295.0f, 195.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 190.0f, 240.0f, 0.0f, 0.0f, "Rig HP:", 0x180);
    CreateSpinControl((dword *)&m_rigSpin, 0, 0, 18, -1, 295.0f, 235.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 190.0f, 270.0f, 0.0f, 0.0f, "Hull HP:", 0x180);
    CreateSpinControl((dword *)&m_hullSpin, 0, 0, 18, -1, 295.0f, 265.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 190.0f, 300.0f, 0.0f, 0.0f, "Weapon type:", 0x180);
    CreateSpinControl((dword *)&m_weaponSpin, 0, 0, 18, -1, 295.0f, 295.0f, 140.0f, 22.0f, 0x7282);

    CreateEditControl(-1, 510.0f, 90.0f, 0.0f, 0.0f, "Cannoneer Skill:", 0x180);
    CreateSpinControl((dword *)&m_cannoneerSpin, 0, 1, 12, -1, 630.0f, 85.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 510.0f, 120.0f, 0.0f, 0.0f, "Soldier Skill:", 0x180);
    CreateSpinControl((dword *)&m_soldierSpin, 0, 1, 12, -1, 630.0f, 115.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 510.0f, 150.0f, 0.0f, 0.0f, "Sailor Skill:", 0x180);
    CreateSpinControl((dword *)&m_sailorSpin, 0, 1, 12, -1, 630.0f, 145.0f, 140.0f, 22.0f, 0x7282);

    CreateEditControl(-1, 510.0f, 200.0f, 0.0f, 0.0f, "Cannons 12 lbs:", 0x180);
    CreateSpinControl((dword *)&m_cannon12Spin, 10, 0, 100, -1, 630.0f, 195.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 510.0f, 230.0f, 0.0f, 0.0f, "Cannons 16 lbs:", 0x180);
    CreateSpinControl((dword *)&m_cannon16Spin, 0, 0, 100, -1, 630.0f, 225.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 510.0f, 260.0f, 0.0f, 0.0f, "Cannons 24 lbs:", 0x180);
    CreateSpinControl((dword *)&m_cannon24Spin, 0, 0, 100, -1, 630.0f, 255.0f, 140.0f, 22.0f, 0x7282);

    CreateEditControl(-1, 510.0f, 320.0f, 0.0f, 0.0f, "Cannonballs:", 0x180);
    CreateSpinControl((dword *)&m_ammoSpin1, 0x5DC, 0, 3000, -1, 630.0f, 315.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 510.0f, 350.0f, 0.0f, 0.0f, "Knippels:", 0x180);
    CreateSpinControl((dword *)&m_ammoSpin2, 0x5DC, 0, 3000, -1, 630.0f, 345.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 510.0f, 380.0f, 0.0f, 0.0f, "Grapes:", 0x180);
    CreateSpinControl((dword *)&m_ammoSpin3, 0x5DC, 0, 3000, -1, 630.0f, 375.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 510.0f, 410.0f, 0.0f, 0.0f, "Bombs:", 0x180);
    CreateSpinControl((dword *)&m_ammoSpin4, 0x5DC, 0, 3000, -1, 630.0f, 405.0f, 140.0f, 22.0f, 0x7282);

    m_infoEdit = CreateEditControl(-1, 190.0f, 465.0f, 400.0f, 30.0f, g_emptyText2, 0x980);
    CreateSpinControl((dword *)&m_shipTypeSpin, 0, 0, g_world.m_shipCount - 1, -1, 295.0f, 115.0f, 210.0f, 22.0f,
                      0x7282);
    return 1;
}

long SHIP_EDITOR::Realize(dword, long)
{
    return 0;
}

long SHIP_EDITOR::ProcessMessage(dword eventType, dword eventCode, dword)
{
    if (eventType == WM_KEYDOWN && eventCode == VK_ESCAPE)
    {
        if (g_extraApi)
            (VAPI_SEND_MESSAGE_OF(g_extraApi))(g_extraApi, MSG_TOOLS_RETURN_TO_MENU, 3, m_id, 0);
    }
    return 0;
}

long SHIP_EDITOR::Execute(dword delta)
{
    UpdateFromControls();

    int totalWeight = 0;
    if (m_goodsCount > 0)
    {
        SHIP_EDITOR_GOOD *good = m_goods;
        int *itemCount = g_shipEditorState.m_ship.m_goods;
        for (int remainingGoods = m_goodsCount; remainingGoods > 0; --remainingGoods)
        {
            if (good->m_type != 1)
                totalWeight += good->m_weight * *itemCount;
            else
                totalWeight = (int)((float)*itemCount * good->m_weight * 0.05f + totalWeight);
            ++good;
            ++itemCount;
        }
    }

    if (m_selectedWorldShip >= 0)
    {
        char statusText[256];
        int capacity = g_world.m_ships[m_selectedWorldShip].m_capacity;
        sprintf(statusText, "Total weight: %d cwt,        Maximum capacity: %d cwt", totalWeight, capacity);
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_infoEdit, -1, "s", strlen(statusText) + 1,
                                      statusText);
    }
    return 0;
}

void SHIP_EDITOR::OnControlChanged(dword control, dword value, dword notifyArg)
{
    char textBuffer[256];
    textBuffer[0] = 0;

    if (control == (dword)m_shipTypeSpin)
    {
        if (value < (dword)g_world.m_shipCount)
        {
            m_selectedShipIndex = (int)value;
            GAME_SHIP *ship = &g_world.m_ships[value];
            sprintf(textBuffer, "%s", ship->m_type);
            (VAPI_SEND_MESSAGE_OF(
                g_api))(g_api, MSG_XWINDOWS_SET_STRING, control, -1, "s", strlen(textBuffer) + 1, textBuffer);
            (VAPI_SEND_MESSAGE_OF(g_api))(
                g_api,
                MSG_ENGINE_SET_PARAMETER,
                m_crewSpin,
                -1,
                "lll",
                ship->m_maxcrew,
                ship->m_mincrew,
                ship->m_maxcrew);
            (VAPI_SEND_MESSAGE_OF(
                g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_hullSpin, -1, "lll", ship->m_hitpoint, 0, ship->m_hitpoint);

            dword flags = (dword)ship->m_weaponType;
            int mode = 0;
            if (flags & 1)
            {
                mode = 0;
            }
            if (flags & 2)
            {
                mode = 1;
            }
            if (flags & 4)
            {
                mode = 2;
            }
            if (flags & 8)
            {
                mode = 3;
            }
            (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_weaponSpin, -1, "lll", flags, 0, mode);
            (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_rigSpin, -1, "lll", 1000, 0, 1000);
        }
    }

    if (control == (dword)m_crewSpin)
    {
        sprintf(textBuffer, "%d", value);
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, control, -1, "s", strlen(textBuffer) + 1,
                                      textBuffer);
    }

    if (control == (dword)m_ammoSpin1 || control == (dword)m_ammoSpin2 || control == (dword)m_ammoSpin3
        || control == (dword)m_ammoSpin4)
    {
        sprintf(textBuffer, "%d", value);
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, control, -1, "s", strlen(textBuffer) + 1,
                                      textBuffer);
    }

    if (control == (dword)m_ammoSpin1 || control == (dword)m_ammoSpin2 || control == (dword)m_ammoSpin3
        || control == (dword)m_ammoSpin4 || control == (dword)m_cannon12Spin || control == (dword)m_cannon16Spin
        || control == (dword)m_cannon24Spin)
    {
        sprintf(textBuffer, "%d", value);
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, control, -1, "s", strlen(textBuffer) + 1,
                                      textBuffer);
    }

    if (control == (dword)m_weaponSpin)
    {
        if (value == 0)
            strcpy(textBuffer, "12 lbs");
        else if (value == 1)
            strcpy(textBuffer, "16 lbs");
        else if (value == 2)
            strcpy(textBuffer, "24 lbs");
        else if (value == 3)
            strcpy(textBuffer, "36 lbs");
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, control, -1, "s", strlen(textBuffer) + 1,
                                      textBuffer);
    }

    if (control == (dword)m_playerSkillSpin || control == (dword)m_rigSpin || control == (dword)m_hullSpin)
    {
        sprintf(textBuffer, "%d", value);
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, control, -1, "s", strlen(textBuffer) + 1,
                                      textBuffer);
    }

    if (control == (dword)m_cannoneerSpin || control == (dword)m_soldierSpin || control == (dword)m_sailorSpin)
    {
        sprintf(textBuffer, "%d", value);
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, control, -1, "s", strlen(textBuffer) + 1,
                                      textBuffer);
    }

    if (control == (dword)m_menu)
    {
        if (value == 1)
        {
            if (g_extraApi)
                (VAPI_SEND_MESSAGE_OF(g_extraApi))(g_extraApi, MSG_TOOLS_RETURN_TO_MENU, 3, m_id, 0);
            return;
        }
        if (value == 0)
            LoadShip("reserved\\empty.shp");
    }
}

void SHIP_EDITOR::UpdateFromControls()
{
    memset(&g_shipEditorState.m_profile, 0, sizeof(g_shipEditorState.m_profile));
    memset(&g_shipEditorState.m_ship, 0, sizeof(g_shipEditorState.m_ship));
    memset(&g_shipEditorState.m_shipSkills, 0, sizeof(g_shipEditorState.m_shipSkills));

    const char *profile = (const char *)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_TEXT, m_nameEdit, -1, 0);
    if (profile && strlen(profile) > 0)
        CopyTextBounded(g_shipEditorState.m_ship.m_shipName, PLAYER_SHIP_NAME_CAPACITY, profile);

    m_selectedWorldShip = (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_shipTypeSpin, -1, 0);
    if (m_selectedWorldShip < 0 || m_selectedWorldShip >= g_world.m_shipCount)
    {
        m_selectedWorldShip = 0;
    }
    if (g_world.m_shipCount > 0)
    {
        CopyTextBounded(
            g_shipEditorState.m_ship.m_model,
            PLAYER_SHIP_MODEL_CAPACITY,
            g_world.m_ships[m_selectedWorldShip].m_filename);
    }

    g_shipEditorState.m_profile.m_rankNum =
        (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_playerSkillSpin, -1, 0);

    g_shipEditorState.m_ship.m_crewCur =
        (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_crewSpin, -1, 0);
    g_shipEditorState.m_ship.m_crewMax = g_world.m_ships[m_selectedWorldShip].m_maxcrew;
    g_shipEditorState.m_ship.m_minCrew = g_world.m_ships[m_selectedWorldShip].m_mincrew;
    g_shipEditorState.m_ship.m_crewRatio =
        (float)g_shipEditorState.m_ship.m_crewCur / (float)g_shipEditorState.m_ship.m_crewMax;

    g_shipEditorState.m_shipSkills.m_cannoneerSkill =
        (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_cannoneerSpin, -1, 0);
    g_shipEditorState.m_shipSkills.m_soldierSkill =
        (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_soldierSpin, -1, 0);
    g_shipEditorState.m_shipSkills.m_sailorSkill =
        (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_sailorSpin, -1, 0);

    g_shipEditorState.m_ship.m_shipClass = g_world.m_ships[m_selectedWorldShip].m_class;
    g_shipEditorState.m_shipSkills.m_soldierValue =
        (float)(pow(1.5, g_shipEditorState.m_shipSkills.m_soldierSkill + 21.7154) - 10000.0);
    g_shipEditorState.m_shipSkills.m_cannoneerValue =
        (float)(pow(1.5, g_shipEditorState.m_shipSkills.m_cannoneerSkill + 21.7154) - 10000.0);
    g_shipEditorState.m_shipSkills.m_sailorValue =
        (float)(pow(1.5, g_shipEditorState.m_shipSkills.m_sailorSkill + 21.7154) - 10000.0);

    g_shipEditorState.m_ship.m_weaponIndex =
        (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_weaponSpin, -1, 0);
    g_shipEditorState.m_ship.m_hullCur =
        (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_hullSpin, -1, 0);
    g_shipEditorState.m_ship.m_hullMax = g_world.m_ships[m_selectedWorldShip].m_hitpoint;
    g_shipEditorState.m_ship.m_hullRatio =
        (float)g_shipEditorState.m_ship.m_hullCur / (float)g_shipEditorState.m_ship.m_hullMax;

    g_shipEditorState.AddGoodsCount(
        "Cannonballs", (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_ammoSpin1, -1, 0));
    g_shipEditorState.AddGoodsCount(
        "Knippels", (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_ammoSpin2, -1, 0));
    g_shipEditorState.AddGoodsCount(
        "Grapes", (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_ammoSpin3, -1, 0));
    g_shipEditorState.AddGoodsCount(
        "Bombs", (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_ammoSpin4, -1, 0));
    g_shipEditorState.AddGoodsCount(
        "Demi-culverins", (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_cannon12Spin, -1, 0));
    g_shipEditorState.AddGoodsCount(
        "Culverins", (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_cannon16Spin, -1, 0));
    g_shipEditorState.AddGoodsCount(
        "Demi-cannons", (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_cannon24Spin, -1, 0));
}

void SHIP_EDITOR::SaveShip()
{
    UpdateFromControls();

    const char *name = (const char *)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_TEXT, m_nameEdit, -1, 0);
    if (!name || !strlen(name))
        return;

    char pathBuffer[256];
    int pathLength = _snprintf(pathBuffer, sizeof(pathBuffer), "RESOURCE\\SHIPS\\%s.shp", name);
    if (pathLength < 0 || pathLength >= (int)sizeof(pathBuffer))
    {
        return;
    }
    if (_strcmpi(m_currentShipName, name) != 0)
        m_dirty = 1;
    else
        m_dirty = 0;

    FILE *file = fopen(pathBuffer, "w+b");
    if (file)
    {
        fwrite(&g_shipEditorState.m_profile.m_rankNum, sizeof(g_shipEditorState.m_profile.m_rankNum), 1, file);
        fwrite(&g_shipEditorState.m_ship, sizeof(g_shipEditorState.m_ship), 1, file);
        fwrite(&g_shipEditorState.m_shipSkills, sizeof(g_shipEditorState.m_shipSkills), 1, file);
        fclose(file);
        if (m_dirty)
        {
            _snprintf(pathBuffer, sizeof(pathBuffer), "%s.shp", name);
            pathBuffer[sizeof(pathBuffer) - 1] = 0;
            (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_list, -1, "s", strlen(pathBuffer) + 1,
                                          pathBuffer);
            m_dirty = 0;
        }
    }
    CopyTextBounded(m_currentShipName, SHIPEDITOR_CURRENT_SHIP_NAME_CAPACITY, name);
}

void SHIP_EDITOR::LoadShip(const char *name)
{
    if (!name)
        return;

    SaveShip();

    char pathBuffer[256];
    int pathLength = _snprintf(pathBuffer, sizeof(pathBuffer), "RESOURCE\\SHIPS\\%s", name);
    if (pathLength < 0 || pathLength >= (int)sizeof(pathBuffer))
    {
        return;
    }
    FILE *file = fopen(pathBuffer, "r+b");
    if (!file)
        return;

    if (!ReadFileBlock(file, &g_shipEditorState.m_profile.m_rankNum, sizeof(g_shipEditorState.m_profile.m_rankNum)))
    {
        fclose(file);
        return;
    }
    ReadFileBlock(file, &g_shipEditorState.m_ship, sizeof(g_shipEditorState.m_ship));
    ReadFileBlock(file, &g_shipEditorState.m_shipSkills, sizeof(g_shipEditorState.m_shipSkills));
    fclose(file);

    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_nameEdit, -1, "s",
                                  strlen(g_shipEditorState.m_ship.m_shipName), g_shipEditorState.m_ship.m_shipName);

    int shipIndex = 0;
    if (g_world.m_shipCount > 0)
    {
        GAME_SHIP *ship = g_world.m_ships;
        while (1)
        {
            if (_strcmpi(ship->m_filename, g_shipEditorState.m_ship.m_model) == 0)
                break;
            ++shipIndex;
            ++ship;
            if (shipIndex >= g_world.m_shipCount)
                break;
        }
    }

    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_shipTypeSpin, -1, "l", shipIndex);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_crewSpin, -1, "l",
                                  g_shipEditorState.m_ship.m_crewCur);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_cannoneerSpin, -1, "l",
                                  g_shipEditorState.m_shipSkills.m_cannoneerSkill);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_soldierSpin, -1, "l",
                                  g_shipEditorState.m_shipSkills.m_soldierSkill);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_sailorSpin, -1, "l",
                                  g_shipEditorState.m_shipSkills.m_sailorSkill);

    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_ammoSpin1, -1, "l",
                                  g_shipEditorState.GetGoodsCount("Cannonballs"));
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_ammoSpin2, -1, "l",
                                  g_shipEditorState.GetGoodsCount("Knippels"));
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_ammoSpin3, -1, "l",
                                  g_shipEditorState.GetGoodsCount("Grapes"));
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_ammoSpin4, -1, "l",
                                  g_shipEditorState.GetGoodsCount("Bombs"));
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_cannon12Spin, -1, "l",
                                  g_shipEditorState.GetGoodsCount("Demi-culverins"));
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_cannon16Spin, -1, "l",
                                  g_shipEditorState.GetGoodsCount("Culverins"));
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_cannon24Spin, -1, "l",
                                  g_shipEditorState.GetGoodsCount("Demi-cannons"));

    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_hullSpin, -1, "l",
                                  g_shipEditorState.m_ship.m_hullCur);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_weaponSpin, -1, "l",
                                  g_shipEditorState.m_ship.m_weaponIndex);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_playerSkillSpin, -1, "l",
                                  g_shipEditorState.m_profile.m_rankNum);

    strcpy(m_currentShipName, g_shipEditorState.m_ship.m_shipName);
    m_dirty = 0;
}

long SHIP_EDITOR::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);
    switch (head.type)
    {
        case MSG_XWINDOWS_NOTIFY_ACTION:
        {
            dword value = cursor.PeekWord();
            cursor.SkipWords(1);
            dword notifyArg = cursor.PeekWord();
            OnControlChanged(head.command, value, notifyArg);
            if (head.command == (dword)m_list)
            {
                cursor.SkipWords(2);
                LoadShip(cursor.PeekText());
            }
            break;
        }

        case MSG_XWINDOWS_LIST_ACTIVATE:
            if (head.command == (dword)m_list)
            {
                char pathBuffer[256];
                cursor.SkipWords(3);
                int pathLength = _snprintf(pathBuffer, sizeof(pathBuffer), "RESOURCE\\SHIPS\\%s", cursor.PeekText());
                if (pathLength >= 0 && pathLength < (int)sizeof(pathBuffer))
                {
                    pathBuffer[sizeof(pathBuffer) - 1] = 0;
                    DeleteFileA(pathBuffer);
                }
                WIN32_FIND_DATAA findData;
                HANDLE findHandle = FindFirstFileA(g_strShipFilePattern, &findData);
                (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_CLEAR_LIST, m_list, -1, 0);
                if (findHandle != INVALID_HANDLE_VALUE)
                {
                    do
                    {
                        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_list, -1, g_strFormatS,
                                                      strlen(findData.cFileName) + 1, findData.cFileName);
                    } while (FindNextFileA(findHandle, &findData));
                    FindClose(findHandle);
                }
            }
            break;
    }
    return 0;
}
