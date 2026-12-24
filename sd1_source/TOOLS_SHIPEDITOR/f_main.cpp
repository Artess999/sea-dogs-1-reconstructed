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

int SHIP_EDITOR::LoadNameTables()
{
    SHIP_EDITOR_IDF idf;
    if (!idf.Open(g_strResourceWorldsGoodsIdfLower))
        return 0;

    int recordCount = idf.m_recordCount;
    {
        for (int goodsIndex = 0; goodsIndex < recordCount; ++goodsIndex)
        {
            const char *name = idf.FindField(goodsIndex, g_strName_6);
            if (name)
                strcpy(g_goods[goodsIndex], name);
        }
    }
    idf.Close();

    if (!idf.Open(g_strResourceWorldsItemsIdfLower))
        return 0;

    recordCount = idf.m_recordCount;
    {
        for (int itemIndex = 0; itemIndex < recordCount; ++itemIndex)
        {
            const char *name = idf.FindField(itemIndex, g_strName_7);
            if (name)
                strcpy(g_items[itemIndex], name);
        }
    }
    idf.Close();
    return 1;
}

void SHIP_EDITOR::LoadGoods()
{
    SHIP_EDITOR_IDF idf;
    char imageListPath[256];
    char goodsIconPath[256];

    if (!idf.Open(g_strResourceWorldsGoodsIdf))
        return;

    m_goodsCount = 0;
    for (int goodIndex = 0; goodIndex < 256; ++goodIndex)
    {
        const char *name = idf.FindField(goodIndex, g_strName_9);
        if (!name)
            break;

        strcpy(m_goods[goodIndex].m_name, name);
        const char *filename = idf.FindField(goodIndex, g_strFilename_6);
        sprintf(imageListPath, g_strResourceImagesGoodsTxt, filename);
        sprintf(goodsIconPath, g_strGoodsS64Tga, filename);
        sscanf(idf.FindField(goodIndex, g_strType_1), g_strFormatInt_26, &m_goods[goodIndex].m_type);
        sscanf(idf.FindField(goodIndex, g_strWeight_0), g_strFormatInt_27, &m_goods[goodIndex].m_weight);
        ++m_goodsCount;
    }
    idf.Close();
}

dword SHIP_EDITOR::Init(void *api)
{
    g_api = (VAPI *)api;
    if (!api)
        return 0;

    m_flags = 1;
    g_extraApi = (VAPI *)g_api->GetCoreInterface(-1);

    m_nationCount = 0;
    m_currentShipName[0] = 0;

    memset(&g_shipEditorState.m_body, 0, sizeof(g_shipEditorState.m_body));
    memset(&g_shipEditorState.m_state, 0, sizeof(g_shipEditorState.m_state));
    memset(&g_shipEditorState.m_skills, 0, sizeof(g_shipEditorState.m_skills));

    LoadNameTables();
    g_shipEditorState.SetTables(g_goods, g_items);
    BuildUI();
    return 1;
}

static inline int LoadNationsInto(SHIP_EDITOR *self)
{
    SHIP_EDITOR_IDF idf;
    if (!idf.Open(g_strResourceWorldsNationsLoadIdf))
        return 0;
    memset(self->m_nations, 0, sizeof(self->m_nations));
    int nationIndex = 0;
    while (1)
    {
        const char *name = idf.FindField(nationIndex, g_strName_8);
        if (!name)
            break;
        strcpy(self->m_nations[nationIndex], name);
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

    CreateListControl((dword *)&m_list, -1, 0.0f, 30.0f, 175.0f, 540.0f, g_strShipList, 7);
    WIN32_FIND_DATAA findData;
    HANDLE findHandle = FindFirstFileA(g_strShipFilePattern, &findData);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x392, m_list, 0xFFFFFFFF, 0);
    if (findHandle != INVALID_HANDLE_VALUE)
    {
        do
        {
            (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_list, 0xFFFFFFFF, g_strFormatS_11,
                                          strlen(findData.cFileName) + 1, findData.cFileName);
        } while (FindNextFileA(findHandle, &findData));
        FindClose(findHandle);
    }

    CreateBackgroundControl(0x40, 180.0f, 30.0f, 619.0f, 540.0f, 3);

    CreateMenuControl((dword *)&m_menu, -1, 0.0f, 0.0f, 799.0f, 25.0f, 3);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_menu, 0xFFFFFFFF, g_strFormatS_12, strlen(g_strNewShip) + 1,
                                  g_strNewShip_0);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_menu, 0xFFFFFFFF, g_strFormatS_13, strlen(g_strExit) + 1, g_strExit_0);

    CreateEditControl(-1, 390.0f, 50.0f, 200.0f, 0.0f, g_strShipEditorTitle, 0x2080);
    CreateEditControl(-1, 190.0f, 90.0f, 0.0f, 0.0f, g_strProfileName, 0x180);
    m_nameEdit = CreateEditControl(-1, 295.0f, 85.0f, 210.0f, 30.0f, g_emptyText1, 0x882);
    CreateEditControl(-1, 190.0f, 150.0f, 0.0f, 0.0f, g_strCrewNumber, 0x180);

    CreateSpinControl((dword *)&m_crewSpin, 0, 0, 200, -1, 295.0f, 145.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 190.0f, 120.0f, 0.0f, 0.0f, g_strShipType, 0x180);
    CreateEditControl(-1, 190.0f, 200.0f, 0.0f, 0.0f, g_strPlayerSkill, 0x180);

    CreateSpinControl((dword *)&m_playerSkillSpin, 3, 1, 12, -1, 295.0f, 195.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 190.0f, 240.0f, 0.0f, 0.0f, g_strRigHp, 0x180);
    CreateSpinControl((dword *)&m_rigSpin, 0, 0, 18, -1, 295.0f, 235.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 190.0f, 270.0f, 0.0f, 0.0f, g_strHullHp, 0x180);
    CreateSpinControl((dword *)&m_hullSpin, 0, 0, 18, -1, 295.0f, 265.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 190.0f, 300.0f, 0.0f, 0.0f, g_strWeaponType_0, 0x180);
    CreateSpinControl((dword *)&m_weaponSpin, 0, 0, 18, -1, 295.0f, 295.0f, 140.0f, 22.0f, 0x7282);

    CreateEditControl(-1, 510.0f, 90.0f, 0.0f, 0.0f, g_strCannoneerSkill, 0x180);
    CreateSpinControl((dword *)&m_cannoneerSpin, 0, 1, 12, -1, 630.0f, 85.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 510.0f, 120.0f, 0.0f, 0.0f, g_strSoldierSkill, 0x180);
    CreateSpinControl((dword *)&m_soldierSpin, 0, 1, 12, -1, 630.0f, 115.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 510.0f, 150.0f, 0.0f, 0.0f, g_strSailorSkill, 0x180);
    CreateSpinControl((dword *)&m_sailorSpin, 0, 1, 12, -1, 630.0f, 145.0f, 140.0f, 22.0f, 0x7282);

    CreateEditControl(-1, 510.0f, 200.0f, 0.0f, 0.0f, g_strCannons12Lbs, 0x180);
    CreateSpinControl((dword *)&m_cannon12Spin, 10, 0, 100, -1, 630.0f, 195.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 510.0f, 230.0f, 0.0f, 0.0f, g_strCannons16Lbs, 0x180);
    CreateSpinControl((dword *)&m_cannon16Spin, 0, 0, 100, -1, 630.0f, 225.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 510.0f, 260.0f, 0.0f, 0.0f, g_strCannons24Lbs, 0x180);
    CreateSpinControl((dword *)&m_cannon24Spin, 0, 0, 100, -1, 630.0f, 255.0f, 140.0f, 22.0f, 0x7282);

    CreateEditControl(-1, 510.0f, 320.0f, 0.0f, 0.0f, g_strCannonballs, 0x180);
    CreateSpinControl((dword *)&m_ammoSpin1, 0x5DC, 0, 3000, -1, 630.0f, 315.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 510.0f, 350.0f, 0.0f, 0.0f, g_strKnippels, 0x180);
    CreateSpinControl((dword *)&m_ammoSpin2, 0x5DC, 0, 3000, -1, 630.0f, 345.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 510.0f, 380.0f, 0.0f, 0.0f, g_strGrapes, 0x180);
    CreateSpinControl((dword *)&m_ammoSpin3, 0x5DC, 0, 3000, -1, 630.0f, 375.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, 510.0f, 410.0f, 0.0f, 0.0f, g_strBombs, 0x180);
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

dword SHIP_EDITOR::ProcessMessage(dword eventType, dword eventCode, dword)
{
    if (eventType == WM_KEYDOWN && eventCode == VK_ESCAPE)
    {
        if (g_extraApi)
            (VAPI_SEND_MESSAGE_OF(g_extraApi))(g_extraApi, 0x391, 3, m_id, 0);
    }
    return 0;
}

dword SHIP_EDITOR::Execute(dword delta)
{
    UpdateFromControls();

    int totalWeight = 0;
    if (m_goodsCount > 0)
    {
        SHIP_EDITOR_GOOD *good = m_goods;
        int *itemCount = g_shipEditorState.m_state.m_itemCounts;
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
        sprintf(statusText, g_strTotalWeightFormat, totalWeight, capacity);
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_infoEdit, 0xFFFFFFFF, g_strFormatS_14, strlen(statusText) + 1,
                                      statusText);
    }
    return 0;
}

void SHIP_EDITOR::OnControlChanged(dword control, dword value, dword arg)
{
    char textBuffer[256];

    if (control == (dword)m_shipTypeSpin)
    {
        m_selectedShipIndex = (int)value;
        GAME_EDITOR_SHIP *ship = &g_world.m_ships[value];
        sprintf(textBuffer, g_strFormatS_15, ship->m_type);
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, control, 0xFFFFFFFF, g_strFormatS_16, strlen(textBuffer) + 1,
                                      textBuffer);
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x0D, m_crewSpin, 0xFFFFFFFF, g_strFormatLll_0, ship->m_maxCrew,
                                      ship->m_minCrew, ship->m_maxCrew);
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x0D, m_hullSpin, 0xFFFFFFFF, g_strFormatLll_1, ship->m_hitPoint, 0,
                                      ship->m_hitPoint);

        dword flags = (dword)ship->m_weaponType;
        int mode = 0;
        if (flags & 1)
            mode = 0;
        if (flags & 2)
            mode = 1;
        if (flags & 4)
            mode = 2;
        if (flags & 8)
            mode = 3;
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x0D, m_weaponSpin, 0xFFFFFFFF, g_strFormatLll_2, flags, 0, mode);
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x0D, m_rigSpin, 0xFFFFFFFF, g_strFormatLll_3, 1000, 0, 1000);
    }

    if (control == (dword)m_crewSpin)
    {
        sprintf(textBuffer, g_strFormatInt_28, value);
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, control, 0xFFFFFFFF, g_strFormatS_17, strlen(textBuffer) + 1,
                                      textBuffer);
    }

    if (control == (dword)m_ammoSpin1 || control == (dword)m_ammoSpin2 || control == (dword)m_ammoSpin3
        || control == (dword)m_ammoSpin4)
    {
        sprintf(textBuffer, g_strFormatInt_29, value);
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, control, 0xFFFFFFFF, g_strFormatS_18, strlen(textBuffer) + 1,
                                      textBuffer);
    }

    if (control == (dword)m_ammoSpin1 || control == (dword)m_ammoSpin2 || control == (dword)m_ammoSpin3
        || control == (dword)m_ammoSpin4 || control == (dword)m_cannon12Spin || control == (dword)m_cannon16Spin
        || control == (dword)m_cannon24Spin)
    {
        sprintf(textBuffer, g_strFormatInt_30, value);
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, control, 0xFFFFFFFF, g_strFormatS_19, strlen(textBuffer) + 1,
                                      textBuffer);
    }

    if (control == (dword)m_weaponSpin)
    {
        if (value == 0)
            strcpy(textBuffer, g_str12Lbs);
        else if (value == 1)
            strcpy(textBuffer, g_str16Lbs);
        else if (value == 2)
            strcpy(textBuffer, g_str24Lbs);
        else if (value == 3)
            strcpy(textBuffer, g_str36Lbs);
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, control, 0xFFFFFFFF, g_strFormatS_20, strlen(textBuffer) + 1,
                                      textBuffer);
    }

    if (control == (dword)m_playerSkillSpin || control == (dword)m_rigSpin || control == (dword)m_hullSpin)
    {
        sprintf(textBuffer, g_strFormatInt_31, value);
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, control, 0xFFFFFFFF, g_strFormatS_21, strlen(textBuffer) + 1,
                                      textBuffer);
    }

    if (control == (dword)m_cannoneerSpin || control == (dword)m_soldierSpin || control == (dword)m_sailorSpin)
    {
        sprintf(textBuffer, g_strFormatInt_32, value);
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, control, 0xFFFFFFFF, g_strFormatS_22, strlen(textBuffer) + 1,
                                      textBuffer);
    }

    if (control == (dword)m_menu)
    {
        if (value == 1)
        {
            if (g_extraApi)
                (VAPI_SEND_MESSAGE_OF(g_extraApi))(g_extraApi, 0x391, 3, m_id, 0);
            return;
        }
        if (value == 0)
            LoadShip(g_strReservedEmptyShipPath);
    }
}

void SHIP_EDITOR::UpdateFromControls()
{
    memset(&g_shipEditorState.m_body, 0, sizeof(g_shipEditorState.m_body));
    memset(&g_shipEditorState.m_state, 0, sizeof(g_shipEditorState.m_state));
    memset(&g_shipEditorState.m_skills, 0, sizeof(g_shipEditorState.m_skills));

    const char *profile = (const char *)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x390, m_nameEdit, 0xFFFFFFFF, 0);
    if (profile && strlen(profile) > 0)
        strcpy(g_shipEditorState.m_state.profileName, profile);

    m_selectedWorldShip = (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38E, m_shipTypeSpin, 0xFFFFFFFF, 0);
    strcpy(g_shipEditorState.m_state.shipFile, g_world.m_ships[m_selectedWorldShip].m_filename);

    g_shipEditorState.m_body.m_playerSkill =
        (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38E, m_playerSkillSpin, 0xFFFFFFFF, 0);

    g_shipEditorState.m_state.m_crewValue = (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38E, m_crewSpin, 0xFFFFFFFF, 0);
    g_shipEditorState.m_state.m_maxCrew = g_world.m_ships[m_selectedWorldShip].m_maxCrew;
    g_shipEditorState.m_state.m_minCrew = g_world.m_ships[m_selectedWorldShip].m_minCrew;
    g_shipEditorState.m_state.m_crewRatio =
        (float)g_shipEditorState.m_state.m_crewValue / (float)g_shipEditorState.m_state.m_maxCrew;

    g_shipEditorState.m_skills.m_cannoneerSkill =
        (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38E, m_cannoneerSpin, 0xFFFFFFFF, 0);
    g_shipEditorState.m_skills.m_soldierSkill =
        (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38E, m_soldierSpin, 0xFFFFFFFF, 0);
    g_shipEditorState.m_skills.m_sailorSkill =
        (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38E, m_sailorSpin, 0xFFFFFFFF, 0);

    g_shipEditorState.m_state.m_shipClass = g_world.m_ships[m_selectedWorldShip].m_class;
    g_shipEditorState.m_skills.m_soldierValue =
        (float)(pow(1.5, g_shipEditorState.m_skills.m_soldierSkill + 21.7154) - 10000.0);
    g_shipEditorState.m_skills.m_cannoneerValue =
        (float)(pow(1.5, g_shipEditorState.m_skills.m_cannoneerSkill + 21.7154) - 10000.0);
    g_shipEditorState.m_skills.m_sailorValue =
        (float)(pow(1.5, g_shipEditorState.m_skills.m_sailorSkill + 21.7154) - 10000.0);

    g_shipEditorState.m_state.m_weaponType =
        (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38E, m_weaponSpin, 0xFFFFFFFF, 0);
    g_shipEditorState.m_state.m_hullValue = (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38E, m_hullSpin, 0xFFFFFFFF, 0);
    g_shipEditorState.m_state.m_hitPoints = g_world.m_ships[m_selectedWorldShip].m_hitPoint;
    g_shipEditorState.m_state.m_hullRatio =
        (float)g_shipEditorState.m_state.m_hullValue / (float)g_shipEditorState.m_state.m_hitPoints;

    g_shipEditorState.AddGoodsCount(g_strCannonballs_0,
                                    (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38E, m_ammoSpin1, 0xFFFFFFFF, 0));
    g_shipEditorState.AddGoodsCount(g_strKnippels_0,
                                    (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38E, m_ammoSpin2, 0xFFFFFFFF, 0));
    g_shipEditorState.AddGoodsCount(g_strGrapes_0,
                                    (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38E, m_ammoSpin3, 0xFFFFFFFF, 0));
    g_shipEditorState.AddGoodsCount(g_strBombs_0,
                                    (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38E, m_ammoSpin4, 0xFFFFFFFF, 0));
    g_shipEditorState.AddGoodsCount(g_strDemiCulverins,
                                    (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38E, m_cannon12Spin, 0xFFFFFFFF, 0));
    g_shipEditorState.AddGoodsCount(g_strCulverins,
                                    (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38E, m_cannon16Spin, 0xFFFFFFFF, 0));
    g_shipEditorState.AddGoodsCount(g_strDemiCannons,
                                    (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38E, m_cannon24Spin, 0xFFFFFFFF, 0));
}

void SHIP_EDITOR::SaveShip()
{
    UpdateFromControls();

    const char *name = (const char *)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x390, m_nameEdit, 0xFFFFFFFF, 0);
    if (!name || !strlen(name))
        return;

    char pathBuffer[256];
    sprintf(pathBuffer, g_strResourceShipsShpFormat, name);
    if (_strcmpi(m_currentShipName, name) != 0)
        m_dirty = 1;
    else
        m_dirty = 0;

    FILE *file = fopen(pathBuffer, g_strWriteBinaryMode);
    if (file)
    {
        fwrite(&g_shipEditorState.m_body.m_playerSkill, 4, 1, file);
        fwrite(&g_shipEditorState.m_state, 0x2F0, 1, file);
        fwrite(&g_shipEditorState.m_skills, 0x24, 1, file);
        fclose(file);
        if (m_dirty)
        {
            sprintf(pathBuffer, g_strShpNameFormat, name);
            (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_list, 0xFFFFFFFF, g_strFormatS_24, strlen(pathBuffer) + 1,
                                          pathBuffer);
            m_dirty = 0;
        }
    }
    strcpy(m_currentShipName, name);
}

void SHIP_EDITOR::LoadShip(const char *name)
{
    if (!name)
        return;

    SaveShip();

    char pathBuffer[256];
    sprintf(pathBuffer, g_strResourceShipsPathFormat, name);
    FILE *file = fopen(pathBuffer, g_strReadBinaryMode);
    if (!file)
        return;

    fread(&g_shipEditorState.m_body.m_playerSkill, 4, 1, file);
    fread(&g_shipEditorState.m_state, 0x2F0, 1, file);
    fread(&g_shipEditorState.m_skills, 0x24, 1, file);
    fclose(file);

    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_nameEdit, 0xFFFFFFFF, g_strFormatS_23,
                                  strlen(g_shipEditorState.m_state.profileName), g_shipEditorState.m_state.profileName);

    int shipIndex = 0;
    if (g_world.m_shipCount > 0)
    {
        GAME_EDITOR_SHIP *ship = g_world.m_ships;
        while (1)
        {
            if (_strcmpi(ship->m_filename, g_shipEditorState.m_state.shipFile) == 0)
                break;
            ++shipIndex;
            ++ship;
            if (shipIndex >= g_world.m_shipCount)
                break;
        }
    }

    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x0D, m_shipTypeSpin, 0xFFFFFFFF, g_strFormatL_11, shipIndex);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x0D, m_crewSpin, 0xFFFFFFFF, g_strFormatL_12,
                                  g_shipEditorState.m_state.m_crewValue);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x0D, m_cannoneerSpin, 0xFFFFFFFF, g_strFormatL_13,
                                  g_shipEditorState.m_skills.m_cannoneerSkill);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x0D, m_soldierSpin, 0xFFFFFFFF, g_strFormatL_14,
                                  g_shipEditorState.m_skills.m_soldierSkill);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x0D, m_sailorSpin, 0xFFFFFFFF, g_strFormatL_15,
                                  g_shipEditorState.m_skills.m_sailorSkill);

    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x0D, m_ammoSpin1, 0xFFFFFFFF, g_strFormatL_16,
                                  g_shipEditorState.GetGoodsCount(g_strCannonballs_1));
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x0D, m_ammoSpin2, 0xFFFFFFFF, g_strFormatL_17,
                                  g_shipEditorState.GetGoodsCount(g_strKnippels_1));
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x0D, m_ammoSpin3, 0xFFFFFFFF, g_strFormatL_18,
                                  g_shipEditorState.GetGoodsCount(g_strGrapes_1));
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x0D, m_ammoSpin4, 0xFFFFFFFF, g_strFormatL_19,
                                  g_shipEditorState.GetGoodsCount(g_strBombs_1));
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x0D, m_cannon12Spin, 0xFFFFFFFF, g_strFormatL_20,
                                  g_shipEditorState.GetGoodsCount(g_strDemiCulverins_0));
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x0D, m_cannon16Spin, 0xFFFFFFFF, g_strFormatL_21,
                                  g_shipEditorState.GetGoodsCount(g_strCulverins_0));
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x0D, m_cannon24Spin, 0xFFFFFFFF, g_strFormatL_22,
                                  g_shipEditorState.GetGoodsCount(g_strDemiCannons_0));

    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x0D, m_hullSpin, 0xFFFFFFFF, g_strFormatL_23,
                                  g_shipEditorState.m_state.m_hullValue);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x0D, m_weaponSpin, 0xFFFFFFFF, g_strFormatL_24,
                                  g_shipEditorState.m_state.m_weaponType);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x0D, m_playerSkillSpin, 0xFFFFFFFF, g_strFormatL_25,
                                  g_shipEditorState.m_body.m_playerSkill);

    strcpy(m_currentShipName, g_shipEditorState.m_state.profileName);
    m_dirty = 0;
}

dword SHIP_EDITOR::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    SHIP_EDITOR_MESSAGE_CURSOR cursor = {&((MESSAGE_CURSOR *)pData)->payload.word.word0};
    switch (head.type)
    {
        case 0x38D:
        {
            dword value = *cursor.words++;
            dword arg = *cursor.words;
            OnControlChanged(head.command, value, arg);
            if (head.command == (dword)m_list)
            {
                cursor.words += 2;
                LoadShip(cursor.text);
            }
            break;
        }

        case 0x396:
            if (head.command == (dword)m_list)
            {
                char pathBuffer[256];
                cursor.words += 3;
                sprintf(pathBuffer, g_strResourceShipsDeletePath, cursor.text);
                DeleteFileA(pathBuffer);
                WIN32_FIND_DATAA findData;
                HANDLE findHandle = FindFirstFileA(g_strShipFilePattern, &findData);
                (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x392, m_list, 0xFFFFFFFF, 0);
                if (findHandle != INVALID_HANDLE_VALUE)
                {
                    do
                    {
                        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_list, 0xFFFFFFFF, g_strFormatS_11,
                                                      strlen(findData.cFileName) + 1, findData.cFileName);
                    } while (FindNextFileA(findHandle, &findData));
                    FindClose(findHandle);
                }
            }
            break;
    }
    return 0;
}
