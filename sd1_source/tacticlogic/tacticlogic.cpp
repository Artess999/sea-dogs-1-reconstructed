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

TACTICLOGIC::~TACTICLOGIC()
{
    int i;
    for (i = 0; i < TACTIC_SHIP_COUNT_PER_SIDE; i++)
    {
        if (g_allShips[i])
            delete g_allShips[i];
    }
    for (i = 0; i < TACTIC_SHIP_COUNT_PER_SIDE; i++)
    {
        if (g_allShips[TACTIC_SHIP_COUNT_PER_SIDE + i])
            delete g_allShips[TACTIC_SHIP_COUNT_PER_SIDE + i];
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
    m_overlayService = 0;
    m_worldStateHandle = 0;
    m_playerContext = 0;
    m_font = g_api->LoadFont("sle\\font12_red.tf", "sle\\_font_workv2.tff");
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
    char messages[TACTICLOGIC_MESSAGE_COUNT][TACTICLOGIC_MESSAGE_CAPACITY];
    int playerExperience, enemyExperience, playerLosses, playerClassSum;
    int enemyDamage, enemyClassSum, playerDamage, enemyLosses;
    dword hours, minutes;
    int seconds;

    if (index < 0 || index >= TACTICLOGIC_MESSAGE_COUNT)
    {
        index = TACTICLOGIC_MESSAGE_COUNT - 1;
    }

    memcpy(messages[0], "You've wasted all enemy forces. You have won the battle!",
           sizeof("You've wasted all enemy forces. You have won the battle!"));
    memset(messages[0] + sizeof("You've wasted all enemy forces. You have won the battle!"), 0,
           sizeof(messages[0]) - sizeof("You've wasted all enemy forces. You have won the battle!"));
    memcpy(messages[1], "Enemy fort has been destroyed. You have won the battle!",
           sizeof("Enemy fort has been destroyed. You have won the battle!"));
    memset(messages[1] + sizeof("Enemy fort has been destroyed. You have won the battle!"), 0,
           sizeof(messages[1]) - sizeof("Enemy fort has been destroyed. You have won the battle!"));
    memcpy(messages[2], "All enemy ships have been sunk. You have won the battle!",
           sizeof("All enemy ships have been sunk. You have won the battle!"));
    memset(messages[2] + sizeof("All enemy ships have been sunk. You have won the battle!"), 0,
           sizeof(messages[2]) - sizeof("All enemy ships have been sunk. You have won the battle!"));
    memcpy(messages[3], "You have won the boarding and captured enemy ship!",
           sizeof("You have won the boarding and captured enemy ship!"));
    memset(messages[3] + sizeof("You have won the boarding and captured enemy ship!"), 0,
           sizeof(messages[3]) - sizeof("You have won the boarding and captured enemy ship!"));
    memcpy(messages[4], "You have lost the battle!", sizeof("You have lost the battle!"));
    memset(messages[4] + sizeof("You have lost the battle!"), 0,
           sizeof(messages[4]) - sizeof("You have lost the battle!"));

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

        long camera = (long)g_api->FindEntityByName("camera_follow", 0);
        if (camera > 0)
        {
            (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_CAMERA_FOLLOW_RELEASE_LOOK, (dword)camera, 0, 0);
            g_api->DeleteEntity((dword)camera);
        }

        hours = g_battleTime / 3600000;
        g_battleTime -= hours * 3600000;
        minutes = g_battleTime / 60000;
        g_battleTime -= minutes * 60000;
        seconds = g_battleTime / 1000;

        SetResultContext(g_api, m_id);
        CreateBackgroundControl(63, 200.0f, 90.0f, 400.0f, 320.0f, 11);
        CreateEditControl(512, 300.0f, 105.0f, 200.0f, 24.0f, "R e s u l t  t a b l e", 0x2000);
        CreateEditControl(512, 200.0f, 125.0f, 400.0f, 24.0f, messages[index], 0x2000);
        CreateEditControl(512, 220.0f, 185.0f, 200.0f, 28.0f, "Ships sunk", 0);
        CreateEditControl(512, 220.0f, 210.0f, 200.0f, 28.0f, "Ships lost", 0);
        CreateEditControl(512, 220.0f, 235.0f, 200.0f, 28.0f, "Damage inflicted", 0);
        CreateEditControl(512, 220.0f, 260.0f, 200.0f, 28.0f, "Experience gained", 0);
        CreateEditControl(512, 220.0f, 285.0f, 200.0f, 28.0f, "Class obtained", 0);
        sprintf(Buffer, "Time passed: %d hours %d minutes %d seconds", hours, minutes, seconds);
        CreateEditControl(512, 220.0f, 320.0f, 340.0f, 28.0f, Buffer, 0);
        CreateEditControl(512, 390.0f, 150.0f, 200.0f, 28.0f, "We", 0);
        CreateEditControl(512, 480.0f, 150.0f, 200.0f, 28.0f, "Enemy", 0);

        int i;
        for (i = 0; i < TACTIC_SHIP_COUNT_PER_SIDE; i++)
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
        for (i = 0; i < TACTIC_SHIP_COUNT_PER_SIDE; i++)
        {
            PLAYER *ship = g_allShips[TACTIC_SHIP_COUNT_PER_SIDE + i];
            if (ship)
            {
                enemyDamage += ship->m_ship.m_hullMax - ship->m_ship.m_hullCur;
                enemyClassSum += ship->m_profile.m_rankNum;
                enemyExperience += ship->m_profile.m_experience;
                if (!((byte)ship->m_state & 2))
                    ++enemyLosses;
            }
        }

        sprintf(Buffer, "%d", enemyLosses);
        CreateEditControl(512, 390.0f, 185.0f, 200.0f, 28.0f, Buffer, 0);
        sprintf(Buffer, "%d", playerLosses);
        CreateEditControl(512, 480.0f, 185.0f, 200.0f, 28.0f, Buffer, 0);
        sprintf(Buffer, "%d", playerLosses);
        CreateEditControl(512, 390.0f, 210.0f, 200.0f, 28.0f, Buffer, 0);
        sprintf(Buffer, "%d", enemyLosses);
        CreateEditControl(512, 480.0f, 210.0f, 200.0f, 28.0f, Buffer, 0);
        sprintf(Buffer, "%d", playerDamage);
        CreateEditControl(512, 390.0f, 235.0f, 200.0f, 28.0f, Buffer, 0);
        sprintf(Buffer, "%d", enemyDamage);
        CreateEditControl(512, 480.0f, 235.0f, 200.0f, 28.0f, Buffer, 0);

        if (g_allShips[0] && m_playerCount > 0)
        {
            sprintf(Buffer, "%d(%d)", playerExperience, g_allShips[0]->m_profile.m_experience);
            CreateEditControl(512, 390.0f, 260.0f, 200.0f, 28.0f, Buffer, 0);
        }
        if (m_enemyCount > 0)
        {
            sprintf(Buffer, "%d", enemyExperience);
            CreateEditControl(512, 480.0f, 260.0f, 200.0f, 28.0f, Buffer, 0);
        }
        if (m_playerCount > 0 && g_allShips[0])
        {
            sprintf(Buffer, "%d(%d)", playerClassSum / m_playerCount, g_allShips[0]->m_profile.m_rankNum);
            CreateEditControl(512, 390.0f, 285.0f, 200.0f, 28.0f, Buffer, 0);
        }
        if (m_enemyCount > 0)
        {
            sprintf(Buffer, "%d", enemyClassSum / m_enemyCount);
            CreateEditControl(512, 480.0f, 285.0f, 200.0f, 28.0f, Buffer, 0);
        }

        m_resultButton = (dword)CreateButtonControl(-1, 360.0f, 360.0f, 80.0f, 24.0f, "Close", 130);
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

        for (i = 0; i < TACTIC_SHIP_COUNT_PER_SIDE; i++)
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
        for (i = 0; i < TACTIC_SHIP_COUNT_PER_SIDE; i++)
        {
            if (g_allShips[TACTIC_SHIP_COUNT_PER_SIDE + i]
                && !((byte)g_allShips[TACTIC_SHIP_COUNT_PER_SIDE + i]->m_state & 1))
            {
                if (g_allShips[TACTIC_SHIP_COUNT_PER_SIDE + i]->m_profile.m_nodeHandle > 0)
                {
                    g_api->ExecuteChain((dword)g_allShips[TACTIC_SHIP_COUNT_PER_SIDE + i]->m_profile.m_nodeHandle);
                    g_api->DeleteEntity((dword)g_allShips[TACTIC_SHIP_COUNT_PER_SIDE + i]->m_profile.m_nodeHandle);
                }
                g_allShips[TACTIC_SHIP_COUNT_PER_SIDE + i]->m_profile.m_nodeHandle = -1;
            }
        }

        if (g_fortCannonId > 0)
        {
            if (g_allShips[0])
            {
                GAME_ENTITY *entity = (GAME_ENTITY *)g_api->GetEntity((dword)g_fortCannonId);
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

        for (i = 0; i < TACTIC_SHIP_COUNT_PER_SIDE; i++)
        {
            if (g_allShips[i] && ((byte)g_allShips[i]->m_state & 2))
                noPlayerShips = 0;
        }
        for (i = 0; i < TACTIC_SHIP_COUNT_PER_SIDE; i++)
        {
            if (g_allShips[TACTIC_SHIP_COUNT_PER_SIDE + i]
                && ((byte)g_allShips[TACTIC_SHIP_COUNT_PER_SIDE + i]->m_state & 2))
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
        dword toolId = g_toolsApi->FindEntityByName("tools_tactic", 0);
        (VAPI_SEND_MESSAGE_OF(g_toolsApi))(g_toolsApi, MSG_TOOLS_TACTIC_RETURN, toolId, -1, "l", 0);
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
        case MSG_XWINDOWS_NOTIFY_ACTION:
            if (head.command == m_resultButton)
            {
                dword toolId = g_toolsApi->FindEntityByName("tools_tactic", 0);
                (VAPI_SEND_MESSAGE_OF(g_toolsApi))(g_toolsApi, MSG_TOOLS_TACTIC_RETURN, toolId, -1, "l", 0);
            }
            break;
        case MSG_TACTIC_SHOW_RESULT:
            if (m_result.m_winCondition == ((MESSAGE_CURSOR *)pData)->payload.word.firstWord)
                ShowResult((int)((MESSAGE_CURSOR *)pData)->payload.word.firstWord);
            break;
        case MSG_TOOLS_TACTIC_START_TASK:
            g_toolsApi = (VAPI *)((MESSAGE_CURSOR *)pData)->payload.word.firstWord;
            memcpy(&m_result, &((TACTIC_START_TASK_MESSAGE *)pData)->data, sizeof(m_result));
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
        strcpy(oceanName, "ocean");
    }
    else
    {
        strcpy(oceanName, m_result.name);
    }

    wsprintfA(g_buffer, "Loading...");
    (VAPI_SEND_MESSAGE_OF(m_uiApi))(m_uiApi, MSG_ENGINE_SHOW_TEXT, 2, 0, "s", strlen(g_buffer), g_buffer);
    if (m_overlayService && worldInfo && (worldInfo->antialiasModeBytes[0] & 1))
    {
        m_overlayService->SetRenderState(RENDER_STATE_ANTIALIAS, RENDER_ANTIALIAS_SORTINDEPENDENT);
    }

    long sectorId = (long)g_api->CreateEntityDefault("sea_sector", 0, 0);
    m_seaSectorId = sectorId;
    if (sectorId < 0)
    {
        wsprintfA(g_buffer, "Missing module: %s", missingName);
        (VAPI_SEND_MESSAGE_OF(m_uiApi))(m_uiApi, MSG_ENGINE_SHOW_TEXT, 2, 0, "s", strlen(g_buffer), g_buffer);
        m_uiApi->SetWorldState(-1, m_worldStateHandle, 200);
        strcpy(m_error1, g_err1);
        strcpy(m_error2, g_err2);
        return 0;
    }

    GAME_ENTITY *entity = (GAME_ENTITY *)g_api->GetEntity((dword)sectorId);
    if (entity)
        entity->m_owner = m_ship;

    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PLAYER_CONTEXT, (dword)m_seaSectorId, 0, "l", m_playerContext);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_CORE_LOAD_LOCATION, (dword)m_seaSectorId, 0, "s", strlen(oceanName),
                                  oceanName);
    const char *sectorName =
        (const char *)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_SEA_SECTOR_GET_TYPE, (dword)m_seaSectorId, 0, 0);
    if (sectorName)
        strcpy(m_resultText, sectorName);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_DEACTIVATE_INTERFACE, (dword)m_seaSectorId, 0, "l", 1);
    g_api->SetControlledEntity((dword)m_seaSectorId);

    long fortId = (long)g_api->FindEntityByName("fort_cannon", 0);
    g_fortCannonId = fortId;
    if (fortId > 0)
    {
        GAME_ENTITY *fort = (GAME_ENTITY *)g_api->GetEntity((dword)fortId);
        dword fortTeam = m_result.m_fortTeam;
        g_staticShip.m_profile.m_nation = fortTeam;
        if (fort)
            fort->m_owner = &g_staticShip;
        (VAPI_SEND_MESSAGE_OF(m_uiApi))(m_uiApi, MSG_FORT_CANNON_SET_TEAM, (dword)g_fortCannonId, m_id, "l", fortTeam);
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
    const char *name;
    int count;

    m_goodsCount = 0;
    m_itemsCount = 0;
    if (!m_idf.Open("resource\\worlds\\goods.idf"))
        return 0;

    count = m_idf.m_recordCount;
    if (count < 0)
    {
        count = 0;
    }
    if (count > PLAYER_GOODS_CAPACITY)
    {
        count = PLAYER_GOODS_CAPACITY;
    }
    m_goodsCount = count;
    if (count > 0)
    {
        do
        {
            name = m_idf.FindField(i, "name");
            if (name)
                CopyTextBounded(g_goods[i], PLAYER_GOODS_NAME_CAPACITY, name);
            ++i;
        } while (i < count);
    }
    m_idf.Close();

    if (!m_idf.Open("resource\\worlds\\items.idf"))
        return 0;

    count = m_idf.m_recordCount;
    if (count < 0)
    {
        count = 0;
    }
    if (count > PLAYER_GOODS_CAPACITY)
    {
        count = PLAYER_GOODS_CAPACITY;
    }
    m_itemsCount = count;
    j = 0;
    if (count > 0)
    {
        do
        {
            name = m_idf.FindField(j, "name");
            if (name)
                CopyTextBounded(g_items[j], PLAYER_GOODS_NAME_CAPACITY, name);
            ++j;
        } while (j < count);
    }
    m_idf.Close();
    return 1;
}

int TACTICLOGIC::LoadShips()
{
    char Buffer[256];
    int i;
    char (*shipName)[TACTIC_SHIP_NAME_CAPACITY];
    char *cannonballs;
    int playerLoaded;
    PLAYER **shipSlot;

    for (i = 0; i < TACTIC_SHIP_COUNT; ++i)
    {
        if (g_allShips[i])
        {
            delete g_allShips[i];
            g_allShips[i] = 0;
        }
    }
    memset(g_allShips, 0, sizeof(g_allShips[0]) * TACTIC_SHIP_COUNT_PER_SIDE);
    memset(g_allShips + TACTIC_SHIP_COUNT_PER_SIDE, 0, sizeof(g_allShips[0]) * TACTIC_SHIP_COUNT_PER_SIDE);
    m_playerCount = 0;
    m_enemyCount = 0;

    playerLoaded = 0;
    i = 0;
    shipSlot = g_allShips;
    shipName = &m_result.m_shipNamesA[0];
    do
    {
        if (strlen(*shipName))
        {
            FILE *file;
            *shipSlot = new PLAYER;
            if (!*shipSlot)
                return 0;
            (*shipSlot)->SetTables((void *)g_goods, (void *)g_items);
            (*shipSlot)->m_state = 3;
            sprintf(Buffer, "RESOURCE\\SHIPS\\%s", *shipName);
            file = fopen(Buffer, "r+b");
            if (!file)
                return 0;
            fread(&(*shipSlot)->m_profile.m_rankNum, sizeof((*shipSlot)->m_profile.m_rankNum), 1, file);
            fread(&(*shipSlot)->m_ship, sizeof((*shipSlot)->m_ship), 1, file);
            fread(&(*shipSlot)->m_shipSkills, sizeof((*shipSlot)->m_shipSkills), 1, file);
            fclose(file);
            cannonballs = (*shipSlot)->m_ship.m_ammoName;
            strcpy(cannonballs, "Cannonballs");
            (*shipSlot)->m_profile.m_nation = m_result.m_playerTeam;
            if ((int)shipSlot > (int)g_allShips)
            {
                (*shipSlot)->m_profile.m_isPlayer = PLAYER_KIND_NPC;
                if (g_allShips[0])
                {
                    g_allShips[0]->AddLink(*shipSlot);
                }
            }
            else
            {
                (*shipSlot)->m_profile.m_isPlayer = PLAYER_KIND_HUMAN;
                (*shipSlot)->m_children[0] = *shipSlot;
            }
            (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_CORE_SPAWN_PLAYER_ENTITY, (dword)m_seaSectorId, m_id, "llf",
                                          *shipSlot, cannonballs, 0.3f);
            ++m_playerCount;
            ++playerLoaded;
            shipSlot++;
        }
        ++shipName;
        ++i;
    } while (i < TACTIC_SHIP_COUNT_PER_SIDE);
    if (playerLoaded > 0 && g_allShips[0])
    {
        g_allShips[0]->m_children[0] = g_allShips[0];
    }

    i = 0;
    shipSlot = g_allShips + TACTIC_SHIP_COUNT_PER_SIDE;
    shipName = &m_result.m_shipNamesB[0];
    for (; i < TACTIC_SHIP_COUNT_PER_SIDE; i++)
    {
        if (strlen(*shipName))
        {
            FILE *file;
            *shipSlot = new PLAYER;
            if (!*shipSlot)
                return 0;
            (*shipSlot)->SetTables((void *)g_goods, (void *)g_items);
            sprintf(Buffer, "RESOURCE\\SHIPS\\%s", *shipName);
            file = fopen(Buffer, "r+b");
            if (!file)
                return 0;
            fread(&(*shipSlot)->m_profile.m_rankNum, sizeof((*shipSlot)->m_profile.m_rankNum), 1, file);
            fread(&(*shipSlot)->m_ship, sizeof((*shipSlot)->m_ship), 1, file);
            fread(&(*shipSlot)->m_shipSkills, sizeof((*shipSlot)->m_shipSkills), 1, file);
            cannonballs = (*shipSlot)->m_ship.m_ammoName;
            fclose(file);
            strcpy(cannonballs, "Cannonballs");
            (*shipSlot)->m_profile.m_isPlayer = PLAYER_KIND_NPC;
            (*shipSlot)->m_profile.m_nation = m_result.m_enemyTeam;
            (*shipSlot)->m_state = 3;
            (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_CORE_SPAWN_PLAYER_ENTITY, (dword)m_seaSectorId, m_id, "llf",
                                          *shipSlot, cannonballs, 0.3f);
            ++m_enemyCount;
            shipSlot++;
        }
        ++shipName;
    }

    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_SEA_SECTOR_SET_COMBAT_DATA, (dword)m_seaSectorId, m_id, "s",
                                  sizeof(m_result), &m_result);
    g_battleStarted = 1;
    return 1;
}
