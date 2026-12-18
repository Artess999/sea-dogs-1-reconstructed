#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "TOOLS_SHIPEDITOR.h"

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    return new SHIP_EDITOR;
}

int SHIP_EDITOR::LoadNameTables()
{
    SHIP_EDITOR_IDF idf;
    if (!idf.Open(aResourceWorlds_6))
        return 0;

    int count = idf.m_recordCount;
    {
        for (int i = 0; i < count; ++i)
        {
            const char * name = idf.FindField(i, aName_6);
            if (name)
                strcpy(g_goods[i], name);
        }
    }
    idf.Close();

    if (!idf.Open(aResourceWorlds_7))
        return 0;

    count = idf.m_recordCount;
    {
        for (int i = 0; i < count; ++i)
        {
            const char * name = idf.FindField(i, aName_7);
            if (name)
                strcpy(g_items[i], name);
        }
    }
    idf.Close();
    return 1;
}

void SHIP_EDITOR::LoadGoods()
{
    SHIP_EDITOR_IDF idf;
    char Buffer[256];
    char ImageBuffer[256];

    if (!idf.Open(aResourceWorlds_9))
        return;

    m_goodsCount = 0;
    for (int i = 0; i < 256; ++i)
    {
        const char * name = idf.FindField(i, aName_9);
        if (!name)
            break;

        strcpy(m_goods[i].m_name, name);
        const char * filename = idf.FindField(i, aFilename_6);
        sprintf(Buffer, aResourceImages, filename);
        sprintf(ImageBuffer, aGoodsS64Tga, filename);
        sscanf(idf.FindField(i, aType_1), aD_26, &m_goods[i].m_type);
        sscanf(idf.FindField(i, aWeight_0), aD_27, &m_goods[i].m_weight);
        ++m_goodsCount;
    }
    idf.Close();
}

dword SHIP_EDITOR::Init(void * api)
{
    g_api = (VAPI *)api;
    if (!api)
        return 0;

    m_0C = 1;
    g_extraApi = (VAPI *)g_api->v60((void *)-1);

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

int SHIP_EDITOR::BuildUI()
{
    m_dirty = 1;
    g_world.CheckAll();
    LoadGoods();
    SetWidgetContext(g_api, m_id);

    int nationCount;
    {
        SHIP_EDITOR_IDF idf;
        if (idf.Open(aResourceWorlds_8))
        {
            memset(m_nations, 0, sizeof(m_nations));
            int i = 0;
            while (1)
            {
                const char * name = idf.FindField(i, aName_8);
                if (!name)
                    break;
                strcpy(m_nations[i], name);
                ++i;
            }
            idf.Close();
            nationCount = i;
        }
        else
        {
            nationCount = 0;
        }
    }
    m_nationCount = nationCount;

    CreateListControl((dword *)&m_list, -1, 0.0f, 30.0f, 175.0f, 540.0f,
                      aShipList, 7);
    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(FileName, &findData);
    (VAPI_EVENT_OF(g_api))(g_api, 0x392, m_list, (dword)-1, 0);
    if (hFind != INVALID_HANDLE_VALUE)
    {
        do
        {
            (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_list, (dword)-1,
                                   aS_11, strlen(findData.cFileName) + 1,
                                   findData.cFileName);
        }
        while (FindNextFileA(hFind, &findData));
        FindClose(hFind);
    }

    CreateBackgroundControl(0x40, 3, 180.0f, 30.0f, 619.0f, 540.0f);

    CreateMenuControl((dword *)&m_menu, -1, 0.0f, 0.0f, 799.0f, 25.0f, 3);
    (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_menu, (dword)-1,
                           aS_12, strlen(aNewShip) + 1, aNewShip_0);
    (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_menu, (dword)-1,
                           aS_13, strlen(aExit) + 1, aExit_0);

    CreateEditControl(-1, aSHIPEDITOR, 390.0f, 50.0f, 200.0f, 0.0f, 0x2080);
    CreateEditControl(-1, aProfileName, 190.0f, 90.0f, 0.0f, 0.0f, 0x180);
    m_nameEdit = CreateEditControl(-1, g_emptyText1, 295.0f, 85.0f, 210.0f,
                                   30.0f, 0x882);
    CreateEditControl(-1, aCrewNumber, 190.0f, 150.0f, 0.0f, 0.0f, 0x180);

    CreateSpinControl((dword *)&m_crewSpin, 0, 0, 200, -1,
                      295.0f, 145.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, aShipType, 190.0f, 120.0f, 0.0f, 0.0f, 0x180);
    CreateEditControl(-1, aPlayerSkill, 190.0f, 200.0f, 0.0f, 0.0f, 0x180);

    CreateSpinControl((dword *)&m_playerSkillSpin, 3, 1, 12, -1,
                      295.0f, 195.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, aRigHp, 190.0f, 240.0f, 0.0f, 0.0f, 0x180);
    CreateSpinControl((dword *)&m_rigSpin, 0, 0, 18, -1,
                      295.0f, 235.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, aHullHp, 190.0f, 270.0f, 0.0f, 0.0f, 0x180);
    CreateSpinControl((dword *)&m_hullSpin, 0, 0, 18, -1,
                      295.0f, 265.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, aWeaponType_0, 190.0f, 300.0f, 0.0f, 0.0f, 0x180);
    CreateSpinControl((dword *)&m_weaponSpin, 0, 0, 18, -1,
                      295.0f, 295.0f, 140.0f, 22.0f, 0x7282);

    CreateEditControl(-1, aCannoneerSkill, 510.0f, 90.0f, 0.0f, 0.0f, 0x180);
    CreateSpinControl((dword *)&m_cannoneerSpin, 0, 1, 12, -1,
                      630.0f, 85.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, aSoldierSkill, 510.0f, 120.0f, 0.0f, 0.0f, 0x180);
    CreateSpinControl((dword *)&m_soldierSpin, 0, 1, 12, -1,
                      630.0f, 115.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, aSailorSkill, 510.0f, 150.0f, 0.0f, 0.0f, 0x180);
    CreateSpinControl((dword *)&m_sailorSpin, 0, 1, 12, -1,
                      630.0f, 145.0f, 140.0f, 22.0f, 0x7282);

    CreateEditControl(-1, aCannons12Lbs, 510.0f, 200.0f, 0.0f, 0.0f, 0x180);
    CreateSpinControl((dword *)&m_cannon12Spin, 10, 0, 100, -1,
                      630.0f, 195.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, aCannons16Lbs, 510.0f, 230.0f, 0.0f, 0.0f, 0x180);
    CreateSpinControl((dword *)&m_cannon16Spin, 0, 0, 100, -1,
                      630.0f, 225.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, aCannons24Lbs, 510.0f, 260.0f, 0.0f, 0.0f, 0x180);
    CreateSpinControl((dword *)&m_cannon24Spin, 0, 0, 100, -1,
                      630.0f, 255.0f, 140.0f, 22.0f, 0x7282);

    CreateEditControl(-1, aCannonballs, 510.0f, 320.0f, 0.0f, 0.0f, 0x180);
    CreateSpinControl((dword *)&m_ammoSpin1, 0x5DC, 0, 3000, -1,
                      630.0f, 315.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, aKnippels, 510.0f, 350.0f, 0.0f, 0.0f, 0x180);
    CreateSpinControl((dword *)&m_ammoSpin2, 0x5DC, 0, 3000, -1,
                      630.0f, 345.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, aGrapes, 510.0f, 380.0f, 0.0f, 0.0f, 0x180);
    CreateSpinControl((dword *)&m_ammoSpin3, 0x5DC, 0, 3000, -1,
                      630.0f, 375.0f, 140.0f, 22.0f, 0x7282);
    CreateEditControl(-1, aBombs, 510.0f, 410.0f, 0.0f, 0.0f, 0x180);
    CreateSpinControl((dword *)&m_ammoSpin4, 0x5DC, 0, 3000, -1,
                      630.0f, 405.0f, 140.0f, 22.0f, 0x7282);

    m_infoEdit = CreateEditControl(-1, g_emptyText2, 190.0f, 465.0f, 400.0f,
                                   30.0f, 0x980);
    CreateSpinControl((dword *)&m_shipTypeSpin, 0, 0,
                      g_world.m_shipCount - 1, -1,
                      295.0f, 115.0f, 210.0f, 22.0f, 0x7282);
    return 1;
}

dword SHIP_EDITOR::f4(dword a, dword b)
{
    return 0;
}

dword SHIP_EDITOR::f5(dword a, dword b, dword c)
{
    if (a == 0x100 && b == 0x1B)
    {
        if (g_extraApi)
            (VAPI_EVENT_OF(g_extraApi))(g_extraApi, 0x391, 3, m_id, 0);
    }
    return 0;
}

dword SHIP_EDITOR::Realize(dword delta)
{
    UpdateFromControls();

    int total = 0;
    if (m_goodsCount > 0)
    {
        SHIP_EDITOR_GOOD * good = m_goods;
        int * itemCount = g_shipEditorState.m_state.m_counts;
        for (int n = m_goodsCount; n > 0; --n)
        {
            if (good->m_type != 1)
                total += good->m_weight * *itemCount;
            else
                total = (int)((float)*itemCount * good->m_weight * 0.05f
                              + total);
            ++good;
            ++itemCount;
        }
    }

    if (m_selectedWorldShip >= 0)
    {
        char Buffer[256];
        int capacity = g_world.m_ships[m_selectedWorldShip].m_capacity;
        sprintf(Buffer, aTotalWeightDCw, total, capacity);
        (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_infoEdit, (dword)-1,
                               aS_14, strlen(Buffer) + 1, Buffer);
    }
    return 0;
}

void SHIP_EDITOR::OnControlChanged(dword control, dword value, dword arg)
{
    char Buffer[256];

    if (control == (dword)m_shipTypeSpin)
    {
        m_selectedShipIndex = (int)value;
        SHIP_EDITOR_SHIP * ship = &g_world.m_ships[value];
        sprintf(Buffer, aS_15, ship->m_type);
        (VAPI_EVENT_OF(g_api))(g_api, 0x38B, control, (dword)-1,
                               aS_16, strlen(Buffer) + 1, Buffer);
        (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_crewSpin, (dword)-1,
                               aLll_0, ship->m_maxCrew, ship->m_minCrew,
                               ship->m_maxCrew);
        (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_hullSpin, (dword)-1,
                               aLll_1, ship->m_hitPoint, 0, ship->m_hitPoint);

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
        (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_weaponSpin, (dword)-1,
                               aLll_2, flags, 0, mode);
        (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_rigSpin, (dword)-1,
                               aLll_3, 1000, 0, 1000);
    }

    if (control == (dword)m_crewSpin)
    {
        sprintf(Buffer, aD_28, value);
        (VAPI_EVENT_OF(g_api))(g_api, 0x38B, control, (dword)-1,
                               aS_17, strlen(Buffer) + 1, Buffer);
    }

    if (control == (dword)m_ammoSpin1 || control == (dword)m_ammoSpin2 ||
        control == (dword)m_ammoSpin3 || control == (dword)m_ammoSpin4)
    {
        sprintf(Buffer, aD_29, value);
        (VAPI_EVENT_OF(g_api))(g_api, 0x38B, control, (dword)-1,
                               aS_18, strlen(Buffer) + 1, Buffer);
    }

    if (control == (dword)m_ammoSpin1 || control == (dword)m_ammoSpin2 ||
        control == (dword)m_ammoSpin3 || control == (dword)m_ammoSpin4 ||
        control == (dword)m_cannon12Spin || control == (dword)m_cannon16Spin ||
        control == (dword)m_cannon24Spin)
    {
        sprintf(Buffer, aD_30, value);
        (VAPI_EVENT_OF(g_api))(g_api, 0x38B, control, (dword)-1,
                               aS_19, strlen(Buffer) + 1, Buffer);
    }

    if (control == (dword)m_weaponSpin)
    {
        if (value == 0)
            strcpy(Buffer, a12Lbs);
        else if (value == 1)
            strcpy(Buffer, a16Lbs);
        else if (value == 2)
            strcpy(Buffer, a24Lbs);
        else if (value == 3)
            strcpy(Buffer, a36Lbs);
        (VAPI_EVENT_OF(g_api))(g_api, 0x38B, control, (dword)-1,
                               aS_20, strlen(Buffer) + 1, Buffer);
    }

    if (control == (dword)m_playerSkillSpin || control == (dword)m_rigSpin ||
        control == (dword)m_hullSpin)
    {
        sprintf(Buffer, aD_31, value);
        (VAPI_EVENT_OF(g_api))(g_api, 0x38B, control, (dword)-1,
                               aS_21, strlen(Buffer) + 1, Buffer);
    }

    if (control == (dword)m_cannoneerSpin || control == (dword)m_soldierSpin ||
        control == (dword)m_sailorSpin)
    {
        sprintf(Buffer, aD_32, value);
        (VAPI_EVENT_OF(g_api))(g_api, 0x38B, control, (dword)-1,
                               aS_22, strlen(Buffer) + 1, Buffer);
    }

    if (control == (dword)m_menu)
    {
        if (value == 1)
        {
            if (g_extraApi)
                (VAPI_EVENT_OF(g_extraApi))(g_extraApi, 0x391, 3, m_id, 0);
            return;
        }
        if (value == 0)
            LoadShip(aReservedEmptyS);
    }
}

void SHIP_EDITOR::UpdateFromControls()
{
    memset(&g_shipEditorState.m_body, 0, sizeof(g_shipEditorState.m_body));
    memset(&g_shipEditorState.m_state, 0, sizeof(g_shipEditorState.m_state));
    memset(&g_shipEditorState.m_skills, 0, sizeof(g_shipEditorState.m_skills));

    const char * profile = (const char *)(VAPI_EVENT_OF(g_api))(
        g_api, 0x390, m_nameEdit, (dword)-1, 0);
    if (profile && strlen(profile) > 0)
        strcpy(g_shipEditorState.m_state.profileName, profile);

    m_selectedWorldShip = (int)(VAPI_EVENT_OF(g_api))(
        g_api, 0x38E, m_shipTypeSpin, (dword)-1, 0);
    strcpy(g_shipEditorState.m_state.shipFile,
           g_world.m_ships[m_selectedWorldShip].m_filename);

    g_shipEditorState.m_body.m_1CC = (int)(VAPI_EVENT_OF(g_api))(
        g_api, 0x38E, m_playerSkillSpin, (dword)-1, 0);

    g_shipEditorState.m_state.m_52C = (int)(VAPI_EVENT_OF(g_api))(
        g_api, 0x38E, m_crewSpin, (dword)-1, 0);
    g_shipEditorState.m_state.m_524 =
        g_world.m_ships[m_selectedWorldShip].m_maxCrew;
    g_shipEditorState.m_state.m_528 =
        g_world.m_ships[m_selectedWorldShip].m_minCrew;
    g_shipEditorState.m_state.m_530 =
        (float)g_shipEditorState.m_state.m_52C /
        (float)g_shipEditorState.m_state.m_524;

    g_shipEditorState.m_skills.m_4C0 = (int)(VAPI_EVENT_OF(g_api))(
        g_api, 0x38E, m_cannoneerSpin, (dword)-1, 0);
    g_shipEditorState.m_skills.m_4BC = (int)(VAPI_EVENT_OF(g_api))(
        g_api, 0x38E, m_soldierSpin, (dword)-1, 0);
    g_shipEditorState.m_skills.m_4C4 = (int)(VAPI_EVENT_OF(g_api))(
        g_api, 0x38E, m_sailorSpin, (dword)-1, 0);

    g_shipEditorState.m_state.m_7C0 =
        g_world.m_ships[m_selectedWorldShip].m_class;
    g_shipEditorState.m_skills.m_4C8 = (float)(
        pow(1.5, g_shipEditorState.m_skills.m_4BC + 21.7154) - 10000.0);
    g_shipEditorState.m_skills.m_4CC = (float)(
        pow(1.5, g_shipEditorState.m_skills.m_4C0 + 21.7154) - 10000.0);
    g_shipEditorState.m_skills.m_4D0 = (float)(
        pow(1.5, g_shipEditorState.m_skills.m_4C4 + 21.7154) - 10000.0);

    g_shipEditorState.m_state.m_554 = (int)(VAPI_EVENT_OF(g_api))(
        g_api, 0x38E, m_weaponSpin, (dword)-1, 0);
    g_shipEditorState.m_state.m_51C = (int)(VAPI_EVENT_OF(g_api))(
        g_api, 0x38E, m_hullSpin, (dword)-1, 0);
    g_shipEditorState.m_state.m_518 =
        g_world.m_ships[m_selectedWorldShip].m_hitPoint;
    g_shipEditorState.m_state.m_520 =
        (float)g_shipEditorState.m_state.m_51C /
        (float)g_shipEditorState.m_state.m_518;

    g_shipEditorState.AddItemCount(aCannonballs_0,
        (int)(VAPI_EVENT_OF(g_api))(g_api, 0x38E, m_ammoSpin1, (dword)-1, 0));
    g_shipEditorState.AddItemCount(aKnippels_0,
        (int)(VAPI_EVENT_OF(g_api))(g_api, 0x38E, m_ammoSpin2, (dword)-1, 0));
    g_shipEditorState.AddItemCount(aGrapes_0,
        (int)(VAPI_EVENT_OF(g_api))(g_api, 0x38E, m_ammoSpin3, (dword)-1, 0));
    g_shipEditorState.AddItemCount(aBombs_0,
        (int)(VAPI_EVENT_OF(g_api))(g_api, 0x38E, m_ammoSpin4, (dword)-1, 0));
    g_shipEditorState.AddItemCount(aDemiCulverins,
        (int)(VAPI_EVENT_OF(g_api))(g_api, 0x38E, m_cannon12Spin, (dword)-1, 0));
    g_shipEditorState.AddItemCount(aCulverins,
        (int)(VAPI_EVENT_OF(g_api))(g_api, 0x38E, m_cannon16Spin, (dword)-1, 0));
    g_shipEditorState.AddItemCount(aDemiCannons,
        (int)(VAPI_EVENT_OF(g_api))(g_api, 0x38E, m_cannon24Spin, (dword)-1, 0));
}

void SHIP_EDITOR::SaveShip()
{
    UpdateFromControls();

    const char * name = (const char *)(VAPI_EVENT_OF(g_api))(
        g_api, 0x390, m_nameEdit, (dword)-1, 0);
    if (!name || !strlen(name))
        return;

    char Buffer[256];
    sprintf(Buffer, aResourceShipsS_0, name);
    if (_strcmpi(m_currentShipName, name) != 0)
        m_dirty = 1;
    else
        m_dirty = 0;

    FILE * f = fopen(Buffer, aWB);
    if (f)
    {
        fwrite(&g_shipEditorState.m_body.m_1CC, 4, 1, f);
        fwrite(&g_shipEditorState.m_state, 0x2F0, 1, f);
        fwrite(&g_shipEditorState.m_skills, 0x24, 1, f);
        fclose(f);
        if (m_dirty)
        {
            sprintf(Buffer, aSShp, name);
            (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_list, (dword)-1,
                                   aS_24, strlen(Buffer) + 1, Buffer);
            m_dirty = 0;
        }
    }
    strcpy(m_currentShipName, name);
}

void SHIP_EDITOR::LoadShip(const char * name)
{
    if (!name)
        return;

    SaveShip();

    char Buffer[256];
    sprintf(Buffer, aResourceShipsS, name);
    FILE * f = fopen(Buffer, aRB);
    if (!f)
        return;

    fread(&g_shipEditorState.m_body.m_1CC, 4, 1, f);
    fread(&g_shipEditorState.m_state, 0x2F0, 1, f);
    fread(&g_shipEditorState.m_skills, 0x24, 1, f);
    fclose(f);

    (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_nameEdit, (dword)-1,
                           aS_23,
                           strlen(g_shipEditorState.m_state.profileName),
                           g_shipEditorState.m_state.profileName);

    int i = 0;
    if (g_world.m_shipCount > 0)
    {
        SHIP_EDITOR_SHIP * ship = g_world.m_ships;
        while (1)
        {
            if (_strcmpi(ship->m_filename,
                         g_shipEditorState.m_state.shipFile) == 0)
                break;
            ++i;
            ++ship;
            if (i >= g_world.m_shipCount)
                break;
        }
    }

    (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_shipTypeSpin, (dword)-1,
                           aL_11, i);
    (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_crewSpin, (dword)-1,
                           aL_12, g_shipEditorState.m_state.m_52C);
    (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_cannoneerSpin, (dword)-1,
                           aL_13, g_shipEditorState.m_skills.m_4C0);
    (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_soldierSpin, (dword)-1,
                           aL_14, g_shipEditorState.m_skills.m_4BC);
    (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_sailorSpin, (dword)-1,
                           aL_15, g_shipEditorState.m_skills.m_4C4);

    (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_ammoSpin1, (dword)-1,
                           aL_16,
                           g_shipEditorState.GetItemCount(aCannonballs_1));
    (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_ammoSpin2, (dword)-1,
                           aL_17,
                           g_shipEditorState.GetItemCount(aKnippels_1));
    (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_ammoSpin3, (dword)-1,
                           aL_18,
                           g_shipEditorState.GetItemCount(aGrapes_1));
    (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_ammoSpin4, (dword)-1,
                           aL_19,
                           g_shipEditorState.GetItemCount(aBombs_1));
    (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_cannon12Spin, (dword)-1,
                           aL_20,
                           g_shipEditorState.GetItemCount(aDemiCulverins_0));
    (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_cannon16Spin, (dword)-1,
                           aL_21,
                           g_shipEditorState.GetItemCount(aCulverins_0));
    (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_cannon24Spin, (dword)-1,
                           aL_22,
                           g_shipEditorState.GetItemCount(aDemiCannons_0));

    (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_hullSpin, (dword)-1,
                           aL_23, g_shipEditorState.m_state.m_51C);
    (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_weaponSpin, (dword)-1,
                           aL_24, g_shipEditorState.m_state.m_554);
    (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_playerSkillSpin, (dword)-1,
                           aL_25, g_shipEditorState.m_body.m_1CC);

    strcpy(m_currentShipName, g_shipEditorState.m_state.profileName);
    m_dirty = 0;
}

dword SHIP_EDITOR::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;
    SHIP_EDITOR_MESSAGE_CURSOR cursor;
    cursor.words = &message->reserved;
    switch (head.type)
    {
    case 0x38D:
    {
        dword reserved = *cursor.words;
        dword argument = cursor.words[1];
        cursor.words += 1;
        OnControlChanged(head.command, reserved, argument);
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
            char Buffer[256];
            cursor.words += 3;
            sprintf(Buffer, aResourceShipsS_1, cursor.text);
            DeleteFileA(Buffer);
            WIN32_FIND_DATAA findData;
            HANDLE hFind = FindFirstFileA(FileName, &findData);
            (VAPI_EVENT_OF(g_api))(g_api, 0x392, m_list, (dword)-1, 0);
            if (hFind != INVALID_HANDLE_VALUE)
            {
                do
                {
                    (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_list, (dword)-1,
                                           aS_11, strlen(findData.cFileName) + 1,
                                           findData.cFileName);
                }
                while (FindNextFileA(hFind, &findData));
                FindClose(hFind);
            }
        }
        break;
    }
    return 0;
}
