#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tacticlogic.h"
#include "message_cursor.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new TACTICLOGIC;
}

TACTICLOGIC::~TACTICLOGIC()
{
    int i;
    for (i = 0; i < 8; i++)
    {
        if (g_allShips[i])
            delete g_allShips[i];
    }
    for (i = 0; i < 8; i++)
    {
        if (g_allShips[8 + i])
            delete g_allShips[8 + i];
    }
}

BOOL TACTICLOGIC::Init(void *api)
{
    g_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (API2D *)g_api->GetService(g_api->GetLayerId(), 1);
    if (!m_service)
        return 0;

    m_uiApi = (VAPI *)g_api->GetCoreInterface(-1);
    if (!m_uiApi)
        return 0;

    m_flags = 1;
    m_uiApi->SetFrameFlags(2);
    g_toolsApi = 0;
    m_font = g_api->LoadFont(g_fontRed, g_fontWork);
    LoadNames();

    m_ship = new PLAYER;
    g_api->SetWatcher(1, m_id, 2);
    m_playerCount = 0;
    m_enemyCount = 0;
    g_battleStarted = 0;
    return 1;
}

dword TACTICLOGIC::f2(dword delta)
{
    return 1;
}

int TACTICLOGIC::ShowResult(int index)
{
    char Buffer[256];
    char messages[5][64];
    int playerExperience, enemyExperience, playerLosses, playerClassSum;
    int enemyDamage, enemyClassSum, playerDamage, enemyLosses;
    dword hours, minutes;
    int seconds;

    memcpy(messages[0], g_msgWinAll, 57);
    memset(messages[0] + 57, 0, 7);
    memcpy(messages[1], g_msgWinFort, 56);
    memset(messages[1] + 56, 0, 8);
    memcpy(messages[2], g_msgWinShips, 57);
    memset(messages[2] + 57, 0, 7);
    memcpy(messages[3], g_msgWinBoard, 51);
    memset(messages[3] + 51, 0, 13);
    memcpy(messages[4], g_msgLose, 26);
    memset(messages[4] + 26, 0, 38);

    if (!g_resultShown)
    {
        m_uiApi->SetupCursor(1, 0);
        enemyLosses = 0;
        playerLosses = 0;
        playerExperience = 0;
        enemyExperience = 0;
        playerClassSum = 0;
        enemyClassSum = 0;
        playerDamage = 0;
        enemyDamage = 0;

        long camera = (long)g_api->FindEntityByName(g_cameraFollow, 0);
        if (camera > 0)
        {
            (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 19, (dword)camera, 0, 0);
            g_api->DeleteEntity((dword)camera);
        }

        hours = g_battleTime / 3600000;
        g_battleTime -= hours * 3600000;
        minutes = g_battleTime / 60000;
        g_battleTime -= minutes * 60000;
        seconds = g_battleTime / 1000;

        SetResultContext(g_api, m_id);
        CreateBackgroundControl(63, 200.0f, 90.0f, 400.0f, 320.0f, 11);
        CreateEditControl(512, 300.0f, 105.0f, 200.0f, 24.0f, g_resultTable, 0x2000);
        CreateEditControl(512, 200.0f, 125.0f, 400.0f, 24.0f, messages[index], 0x2000);
        CreateEditControl(512, 220.0f, 185.0f, 200.0f, 28.0f, g_shipsSunk, 0);
        CreateEditControl(512, 220.0f, 210.0f, 200.0f, 28.0f, g_shipsLost, 0);
        CreateEditControl(512, 220.0f, 235.0f, 200.0f, 28.0f, g_damageInflicted, 0);
        CreateEditControl(512, 220.0f, 260.0f, 200.0f, 28.0f, g_experienceGained, 0);
        CreateEditControl(512, 220.0f, 285.0f, 200.0f, 28.0f, g_classObtained, 0);
        sprintf(Buffer, g_timeFormat, hours, minutes, seconds);
        CreateEditControl(512, 220.0f, 320.0f, 340.0f, 28.0f, Buffer, 0);
        CreateEditControl(512, 390.0f, 150.0f, 200.0f, 28.0f, g_we, 0);
        CreateEditControl(512, 480.0f, 150.0f, 200.0f, 28.0f, g_enemy, 0);

        int i;
        for (i = 0; i < 8; i++)
        {
            PLAYER *ship = g_allShips[i];
            if (ship)
            {
                playerDamage += ship->m_ship.m_hullMax - ship->m_ship.m_hullCur;
                playerClassSum += ship->m_profile.m_rankNum;
                playerExperience += ship->m_profile.m_experience;
                if (!((byte)ship->m_state & 2))
                    ++playerLosses;
            }
        }
        for (i = 0; i < 8; i++)
        {
            PLAYER *ship = g_allShips[8 + i];
            if (ship)
            {
                enemyDamage += ship->m_ship.m_hullMax - ship->m_ship.m_hullCur;
                enemyClassSum += ship->m_profile.m_rankNum;
                enemyExperience += ship->m_profile.m_experience;
                if (!((byte)ship->m_state & 2))
                    ++enemyLosses;
            }
        }

        sprintf(Buffer, g_resultIntFormat1, enemyLosses);
        CreateEditControl(512, 390.0f, 185.0f, 200.0f, 28.0f, Buffer, 0);
        sprintf(Buffer, g_resultIntFormat2, playerLosses);
        CreateEditControl(512, 480.0f, 185.0f, 200.0f, 28.0f, Buffer, 0);
        sprintf(Buffer, g_resultIntFormat3, playerLosses);
        CreateEditControl(512, 390.0f, 210.0f, 200.0f, 28.0f, Buffer, 0);
        sprintf(Buffer, g_resultIntFormat4, enemyLosses);
        CreateEditControl(512, 480.0f, 210.0f, 200.0f, 28.0f, Buffer, 0);
        sprintf(Buffer, g_resultIntFormat5, playerDamage);
        CreateEditControl(512, 390.0f, 235.0f, 200.0f, 28.0f, Buffer, 0);
        sprintf(Buffer, g_resultIntFormat6, enemyDamage);
        CreateEditControl(512, 480.0f, 235.0f, 200.0f, 28.0f, Buffer, 0);

        if (g_allShips[0] && m_playerCount > 0)
        {
            sprintf(Buffer, g_resultPairFormat1, playerExperience, g_allShips[0]->m_profile.m_experience);
            CreateEditControl(512, 390.0f, 260.0f, 200.0f, 28.0f, Buffer, 0);
        }
        if (m_enemyCount > 0)
        {
            sprintf(Buffer, g_resultIntFormat7, enemyExperience);
            CreateEditControl(512, 480.0f, 260.0f, 200.0f, 28.0f, Buffer, 0);
        }
        if (m_playerCount > 0 && g_allShips[0])
        {
            sprintf(Buffer, g_resultPairFormat2, playerClassSum / m_playerCount, g_allShips[0]->m_profile.m_rankNum);
            CreateEditControl(512, 390.0f, 285.0f, 200.0f, 28.0f, Buffer, 0);
        }
        if (m_enemyCount > 0)
        {
            sprintf(Buffer, g_resultIntFormat8, enemyClassSum / m_enemyCount);
            CreateEditControl(512, 480.0f, 285.0f, 200.0f, 28.0f, Buffer, 0);
        }

        m_resultButton = (dword)CreateButtonControl(-1, 360.0f, 360.0f, 80.0f, 24.0f, g_close, 130);
        g_resultShown = 1;
        return (int)m_resultButton;
    }
    return (int)g_resultShown;
}

long TACTICLOGIC::Execute(dword delta)
{
    g_battleTime += delta;
    if (g_battleStarted)
    {
        int noPlayerShips = 1;
        int noEnemyFort = 1;
        int noEnemyShips = 1;
        int i;

        for (i = 0; i < 8; i++)
        {
            if (g_allShips[i] && !((byte)g_allShips[i]->m_state & 1))
            {
                if (g_allShips[i]->m_profile.m_nodeHandle > 0)
                {
                    g_api->ExecuteChain((dword)g_allShips[i]->m_profile.m_nodeHandle);
                    g_api->DeleteEntity((dword)g_allShips[i]->m_profile.m_nodeHandle);
                }
                g_allShips[i]->m_profile.m_nodeHandle = -1;
            }
        }
        for (i = 0; i < 8; i++)
        {
            if (g_allShips[8 + i] && !((byte)g_allShips[8 + i]->m_state & 1))
            {
                if (g_allShips[8 + i]->m_profile.m_nodeHandle > 0)
                {
                    g_api->ExecuteChain((dword)g_allShips[8 + i]->m_profile.m_nodeHandle);
                    g_api->DeleteEntity((dword)g_allShips[8 + i]->m_profile.m_nodeHandle);
                }
                g_allShips[8 + i]->m_profile.m_nodeHandle = -1;
            }
        }

        if (g_fortCannonId > 0)
        {
            if (g_allShips[0])
            {
                GAME_ENTITY_VIEW *entity = (GAME_ENTITY_VIEW *)g_api->GetEntity((dword)g_fortCannonId);
                if (entity)
                {
                    PLAYER *fortShip = (PLAYER *)entity->m_owner;
                    if (fortShip)
                    {
                        if (fortShip->m_profile.m_nation != g_allShips[0]->m_profile.m_nation)
                            noEnemyFort = 0;
                    }
                }
            }
        }

        for (i = 0; i < 8; i++)
        {
            if (g_allShips[i] && ((byte)g_allShips[i]->m_state & 2))
                noPlayerShips = 0;
        }
        for (i = 0; i < 8; i++)
        {
            if (g_allShips[8 + i] && ((byte)g_allShips[8 + i]->m_state & 2))
                noEnemyShips = 0;
        }

        if (noPlayerShips)
        {
            ShowResult(4);
            return 0;
        }

        switch (m_result.m_winCondition)
        {
            case 0:
                if (noEnemyFort && noEnemyShips)
                    ShowResult(0);
                break;
            case 1:
                if (noEnemyFort)
                    ShowResult(1);
                break;
            case 2:
                if (noEnemyShips)
                    ShowResult(2);
                break;
        }
    }

    if (m_showResult)
    {
        StartBattle(m_missingName, m_oceanName);
        m_showResult = 0;
    }
    return 1;
}

long TACTICLOGIC::Realize(dword, long)
{
    return 0;
}

long TACTICLOGIC::ProcessMessage(dword msg, dword wparam, dword lparam)
{
    if (msg == WM_KEYDOWN && wparam == VK_ESCAPE)
    {
        dword toolId = g_toolsApi->FindEntityByName(g_toolsTactic, 0);
        (VAPI_SEND_MESSAGE_OF(g_toolsApi))(g_toolsApi, 0x391, toolId, 0xFFFFFFFF, g_toolsTacticFormatL, 0);
    }
    return 0;
}

long TACTICLOGIC::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    switch (head.type)
    {
        case 0x38D:
            if (head.command == m_resultButton)
            {
                dword toolId = g_toolsApi->FindEntityByName(g_toolsTactic2, 0);
                (VAPI_SEND_MESSAGE_OF(g_toolsApi))(g_toolsApi, 0x391, toolId, 0xFFFFFFFF, g_toolsTactic2FormatL, 0);
            }
            break;
        case 0x391:
            if (m_result.m_winCondition == ((MESSAGE_CURSOR *)pData)->payload.word.word0)
                ShowResult((int)((MESSAGE_CURSOR *)pData)->payload.word.word0);
            break;
        case 0xBB8:
            g_toolsApi = (VAPI *)((MESSAGE_CURSOR *)pData)->payload.word.word0;
            memcpy(&m_result, &((TACTIC_MESSAGE_BB8 *)pData)->data, sizeof(m_result));
            m_showResult = 1;
            break;
    }
    return 1;
}

int TACTICLOGIC::StartBattle(const char *missingName, char *oceanName)
{
    IDF idf;

    if (!g_api)
        return 0;

    ENGINE_CONFIG *worldInfo = (ENGINE_CONFIG *)m_uiApi->GetGameConfig();
    if (!strlen(m_result.name))
    {
        strcpy(oceanName, g_ocean);
    }
    else
    {
        strcpy(oceanName, m_result.name);
    }

    wsprintfA(g_buffer, g_loading);
    (VAPI_SEND_MESSAGE_OF(m_uiApi))(m_uiApi, 24, 2, 0, g_loadingFormatS, strlen(g_buffer), g_buffer);
    if (m_overlayService && (worldInfo->antialiasModeBytes[0] & 1))
        m_overlayService->SetRenderState(RENDER_STATE_ANTIALIAS, RENDER_ANTIALIAS_SORTINDEPENDENT);

    long sectorId = (long)g_api->CreateEntityDefault(g_seaSector, 0, 0);
    m_seaSectorId = sectorId;
    if (sectorId < 0)
    {
        wsprintfA(g_buffer, g_missingModule, missingName);
        (VAPI_SEND_MESSAGE_OF(m_uiApi))(m_uiApi, 24, 2, 0, g_missingModuleFormatS, strlen(g_buffer), g_buffer);
        m_uiApi->SetWorldState(0xFFFFFFFF, unk_CD674, 200);
        strcpy(m_error1, g_err1);
        strcpy(m_error2, g_err2);
        return 0;
    }

    GAME_ENTITY_VIEW *entity = (GAME_ENTITY_VIEW *)g_api->GetEntity((dword)sectorId);
    if (entity)
        entity->m_owner = m_ship;

    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 3005, (dword)m_seaSectorId, 0, g_seaSectorEventFormatL, unk_CE020);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 3000, (dword)m_seaSectorId, 0, g_oceanNameFormatS, strlen(oceanName),
                                  oceanName);
    const char *sectorName = (const char *)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 19, (dword)m_seaSectorId, 0, 0);
    if (sectorName)
        strcpy(m_resultText, sectorName);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 23, (dword)m_seaSectorId, 0, g_seaSectorEventFormatL2, 1);
    g_api->SetControlledEntity((dword)m_seaSectorId);

    long fortId = (long)g_api->FindEntityByName(g_fortCannon, 0);
    g_fortCannonId = fortId;
    if (fortId > 0)
    {
        GAME_ENTITY_VIEW *fort = (GAME_ENTITY_VIEW *)g_api->GetEntity((dword)fortId);
        dword fortTeam = m_result.m_fortTeam;
        g_staticShip.m_profile.m_nation = fortTeam;
        if (fort)
            fort->m_owner = &g_staticShip;
        (VAPI_SEND_MESSAGE_OF(m_uiApi))(m_uiApi, 7905, (dword)g_fortCannonId, m_id, g_fortCannonFormatL, fortTeam);
    }

    LoadShips();
    m_uiApi->SetWorldState(2, (dword)g_api->GetLayerId(), 30);
    m_uiApi->SetFrameFlags(4);
    return 1;
}

int TACTICLOGIC::LoadNames()
{
    int i = 0;
    int j;
    char *dst;
    const char *name;
    int count;

    m_goodsCount = 0;
    m_itemsCount = 0;
    if (!m_idf.Open(g_goodsIdf))
        return 0;

    count = m_idf.m_recordCount;
    m_goodsCount = count;
    if (count > 0)
    {
        dst = &g_goods[0][0];
        do
        {
            name = m_idf.FindField(i, g_nameField1);
            if (name)
                strcpy(dst, name);
            ++i;
            dst += 32;
        } while (i < count);
    }
    m_idf.Close();

    if (!m_idf.Open(g_itemsIdf))
        return 0;

    count = m_idf.m_recordCount;
    m_itemsCount = count;
    j = 0;
    if (count > 0)
    {
        dst = &g_items[0][0];
        do
        {
            name = m_idf.FindField(j, g_nameField2);
            if (name)
                strcpy(dst, name);
            ++j;
            dst += 32;
        } while (j < count);
    }
    m_idf.Close();
    return 1;
}

int TACTICLOGIC::LoadShips()
{
    char Buffer[256];
    int i;
    char *shipName;
    char *cannonballs;
    int playerLoaded;
    PLAYER **shipSlot;

    memset(g_allShips, 0, 8 * sizeof(PLAYER *));
    memset(g_allShips + 8, 0, 8 * sizeof(PLAYER *));

    playerLoaded = 0;
    i = 0;
    shipSlot = g_allShips;
    shipName = m_result.m_shipNamesA[0];
    do
    {
        if (strlen(shipName))
        {
            FILE *file;
            *shipSlot = new PLAYER;
            (*shipSlot)->SetTables(g_goods, g_items);
            if (!*shipSlot)
                return 0;
            (*shipSlot)->m_state = 3;
            sprintf(Buffer, g_resourceShips1, shipName);
            file = fopen(Buffer, g_mode1);
            if (!file)
                return 0;
            fread(&(*shipSlot)->m_profile.m_rankNum, 4, 1, file);
            fread(&(*shipSlot)->m_ship, 0x2F0, 1, file);
            fread(&(*shipSlot)->m_shipSkills, 0x24, 1, file);
            fclose(file);
            cannonballs = (*shipSlot)->m_ship.m_ammoName;
            strcpy(cannonballs, g_cannonballs1);
            (*shipSlot)->m_profile.m_nation = m_result.m_playerTeam;
            if ((int)shipSlot > (int)g_allShips)
            {
                (*shipSlot)->m_profile.m_isPlayer = 0;
                g_allShips[0]->AddLink(*shipSlot);
            }
            else
            {
                (*shipSlot)->m_profile.m_isPlayer = 1;
            }
            (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x7D1, (dword)m_seaSectorId, m_id, g_playerShipSpawnFormatLLF,
                                          *shipSlot, cannonballs, 0.3f);
            ++m_playerCount;
            ++playerLoaded;
            shipSlot++;
        }
        shipName += 0x40;
        ++i;
    } while (i < 8);
    if (playerLoaded > 0)
        g_allShips[0]->m_children[0] = g_allShips[0];

    i = 0;
    shipSlot = g_allShips + 8;
    shipName = m_result.m_shipNamesB[0];
    for (; i < 8; i++)
    {
        if (strlen(shipName))
        {
            FILE *file;
            *shipSlot = new PLAYER;
            (*shipSlot)->SetTables(g_goods, g_items);
            if (!*shipSlot)
                return 0;
            sprintf(Buffer, g_resourceShips2, shipName);
            file = fopen(Buffer, g_mode2);
            if (!file)
                return 0;
            fread(&(*shipSlot)->m_profile.m_rankNum, 4, 1, file);
            fread(&(*shipSlot)->m_ship, 0x2F0, 1, file);
            fread(&(*shipSlot)->m_shipSkills, 0x24, 1, file);
            cannonballs = (*shipSlot)->m_ship.m_ammoName;
            fclose(file);
            strcpy(cannonballs, g_cannonballs2);
            (*shipSlot)->m_profile.m_isPlayer = 0;
            (*shipSlot)->m_profile.m_nation = m_result.m_enemyTeam;
            (*shipSlot)->m_state = 3;
            (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x7D1, (dword)m_seaSectorId, m_id, g_enemyShipSpawnFormatLLF,
                                          *shipSlot, cannonballs, 0.3f);
            ++m_enemyCount;
            shipSlot++;
        }
        shipName += 0x40;
    }

    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 2008, (dword)m_seaSectorId, m_id, g_resultFormatS, 0x550, &m_result);
    g_battleStarted = 1;
    return 1;
}
