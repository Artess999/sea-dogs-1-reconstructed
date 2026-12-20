#include <windows.h>
#include "vec3.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "NAVIGATOR.h"
#include "NAVIGATOR_data.h"
#include "message_cursor.h"

dword NAVIGATOR::ProcessMessage(LPBYTE pData)
{
    NAV_SCREEN_COORD screen;
    float viewX0;
    float viewX1;
    float viewY0;
    float viewY1;
    int viewportId;
    VEC3 locate;
    VEC3 nearbyOut;
    int combatArg0;
    int combatArg1;
    NAVIGATOR_IDF idf;
    if (!pData)
        return (dword)-1;

    int type = (int)((MESSAGE_CURSOR *)pData)->head.type;
    int command = (int)((MESSAGE_CURSOR *)pData)->head.command;

    if (type <= 2020)
    {
        if (type == 2020)
        {
            int index = m_map.m_waypointCount;
            if (index >= 32)
                return 2;
            NAV_MSG_WAYPOINT *msg = reinterpret_cast<NAV_MSG_WAYPOINT *>(pData);
            NAV_WAYPOINT *waypoint = &m_map.m_waypoints[index];
            waypoint->id = msg->m_id;
            waypoint->x1 = msg->m_from.x;
            waypoint->y1 = msg->m_from.y;
            waypoint->z1 = msg->m_from.z;
            waypoint->x2 = msg->m_to.x;
            waypoint->y2 = msg->m_to.y;
            waypoint->z2 = msg->m_to.z;
            m_map.m_waypointTarget.x = msg->m_from.x;
            m_map.m_waypointTarget.y = msg->m_from.y;
            m_map.m_waypointTarget.z = msg->m_from.z;
            ++m_map.m_waypointCount;
        }
        else if (type <= 514)
        {
            if (type == 514)
            {
                NAV_MSG_CAMERA *msg = reinterpret_cast<NAV_MSG_CAMERA *>(pData);
                m_ui.m_cameraActive = 0;
                m_ui.m_camX = msg->m_x;
                m_ui.m_camY = msg->m_y;
                m_ui.m_camZ = msg->m_z;
            }
            else
            {
                switch (type)
                {
                    case 14:
                    {
                        NAV_MSG_MAP_DESC *msg = reinterpret_cast<NAV_MSG_MAP_DESC *>(pData);
                        m_ui.m_currentShip = (NAVIGATOR_SHIP_DATA *)m_shipData;
                        m_map.m_mapActive = 1;
                        m_ui.m_interfaceActive = 1;
                        memcpy(&m_ui.m_startMap, &msg->m_desc, sizeof(m_ui.m_startMap));
                        memset(m_world.m_mapName, 0, sizeof(m_world.m_mapName));
                        const char *mapName =
                            m_ui.m_startMap.m_name[0] ? m_ui.m_startMap.m_name : g_defaultOceanMapName;
                        strcpy(m_world.m_mapName, mapName);
                        strcpy(m_world.m_mapPath, m_world.m_mapName);
                        if (_strcmpi(m_world.m_mapPath, g_oceanMapInitialPathCheck))
                        {
                            m_world.m_islandEntityId = (int)m_api->CreateEntityDefault(g_islandEntityName, 2, 0);
                            for (int i = 0; i < rand() % 15 + 20; ++i)
                            {
                                int id = (int)m_api->CreateEntityDefault(g_animalEntityName, 2, 0);
                                SHIP_API *e = (SHIP_API *)m_api->GetEntity((dword)id);
                                if (e)
                                {
                                    e->m_value[0] = (float)(rand() % 20 - 10);
                                    e->m_value[2] = (float)(rand() % 20 - 10);
                                }
                            }
                        }
                        {
                            dword id = (dword)m_api->Send_Message(14, (dword)m_world.m_islandEntityId, m_id,
                                                                  g_mapPathEventFormat, strlen(m_world.m_mapPath),
                                                                  m_world.m_mapPath);
                            int fortId = m_map.m_fortId;
                            m_world.m_islandEntityId = (int)id;
                            if (fortId < 0)
                                m_map.m_fortId = (int)m_api->FindEntityByName(g_fortEntityName, 0);
                            if (!_strcmpi(m_world.m_mapPath, g_oceanMapFallbackCheck) || (int)id < 0)
                            {
                                int shelfId = (int)m_api->FindEntityByName(g_shelfEntityName, 0);
                                if (shelfId > 0)
                                    m_api->Send_Message(13, (dword)shelfId, (dword)-1, g_shelfTextureEventFormat,
                                                        (dword)strlen(g_shelfBlackTextureName) + 1,
                                                        g_shelfBlackTextureData);
                                strcpy(m_world.m_mapPath, g_oceanMapFallbackName);
                                strcpy(m_world.m_mapName, m_world.m_mapPath);
                                float scale = m_world.m_worldScale;
                                m_map.m_worldToMapScale = m_world.m_worldScale;
                                m_map.m_worldToMapScaleY = (float)(m_map.m_viewBaseX1 / ((double)scale * 256.0));
                            }
                        }
                        LoadMap();
                        break;
                    }
                    case 19:
                    {
                        NAV_MSG_ID *msg = reinterpret_cast<NAV_MSG_ID *>(pData);
                        viewportId = msg->m_id;
                        m_map.m_viewportId = viewportId;
                        int hasViewport = (int)m_api->GetCamera((dword)viewportId);
                        m_api->GetScreenSize(&screen);
                        viewX0 = m_map.m_viewBaseX0;
                        viewX1 = m_map.m_viewBaseX1;
                        viewY0 = m_map.m_viewBaseY0;
                        viewY1 = m_map.m_viewBaseY1;
                        if (hasViewport)
                        {
                            double dy = (double)screen.m_y - m_map.m_viewBaseY0 - (double)(2 * screen.m_y / 100);
                            double dx = (double)screen.m_x - m_map.m_viewBaseX1 - (double)(2 * screen.m_x / 100);
                            viewX0 = (float)(viewX0 + dx);
                            viewX1 = (float)(viewX1 + dx);
                            viewY1 = (float)(viewY1 + dy);
                            viewY0 = (float)(viewY0 + dy);
                        }
                        m_map.m_viewX0 = viewX0;
                        m_map.m_viewX1 = viewX1;
                        m_map.m_viewY0 = viewY0;
                        m_map.m_viewY1 = viewY1;
                        m_map.m_compassFanTexture =
                            (int)m_renderService->LoadTextureResource((dword)g_compassFanTexturePath);
                        strcpy(m_world.m_mapPath, m_world.m_mapName);
                        strcat(m_world.m_mapPath, g_suffixTf);
                        InitMapTexture(m_world.m_mapPath);
                        if (!_strcmpi(m_world.m_mapName, g_oceanMapNameCheck))
                        {
                            float scale = m_world.m_worldScale;
                            m_map.m_worldToMapScale = m_world.m_worldScale;
                            m_map.m_worldToMapScaleY = (float)(m_map.m_viewBaseX1 / ((double)scale * 256.0));
                        }
                        break;
                    }
                    case 21:
                    {
                        NAV_MSG_COMMAND *msg = reinterpret_cast<NAV_MSG_COMMAND *>(pData);
                        if (command == 1)
                            AddTarget(msg->m_id);
                        else if (command == 2)
                            RemoveTarget(msg->m_id);
                        break;
                    }
                    case 23:
                        m_map.m_abordageTriggered = 0;
                        m_dispatch->Send_Message(517, 5, 0, g_abordageResetEventFormat,
                                                 (dword)strlen(m_world.m_statusText) + 1, m_world.m_statusText, 10,
                                                 700);
                        break;
                    default:
                        break;
                }
            }
            return 0;
        }
        else
        {
            int typeOffset = type - 516;
            if (typeOffset == 0)
            {
                NAV_MSG_SKY_EVENT *msg = reinterpret_cast<NAV_MSG_SKY_EVENT *>(pData);
                dword length = msg->m_reserved;
                memcpy(&m_map.m_skyEvent, &msg->m_event, sizeof(m_map.m_skyEvent));
                int planeId = (int)m_api->FindEntityByName(g_planeEntityName, 0);
                m_api->Send_Message(516, (dword)planeId, 0, g_skyEventFormat, length, &m_map.m_skyEvent);
                m_map.m_skyEventActive = 0;
                return 0;
            }
            int subOffset = typeOffset - 1488;
            if (subOffset != 0)
            {
                if (subOffset == 5)
                {
                    NAV_MSG_MAP_DESC *msg = reinterpret_cast<NAV_MSG_MAP_DESC *>(pData);
                    memcpy(&m_ui.m_viewMap, &msg->m_desc, sizeof(m_ui.m_viewMap));
                }
                return 0;
            }
            if (m_map.m_combatStarted)
            {
                if (m_ui.m_currentShip)
                {
                    float shipStateValue = DwordToFloat(m_ui.m_currentShip->m_shipState);
                    dword sunId = m_api->FindEntityByName(g_sunEntityName, 0);
                    m_api->Send_Message(14, sunId, (dword)-1, g_eventFormatFfl, (double)shipStateValue, 1.0, -1);
                }
                return 0;
            }
            NAV_MSG_COMBAT *msg = reinterpret_cast<NAV_MSG_COMBAT *>(pData);
            float angle = msg->m_angle;
            m_map.m_combatState = 2004;
            m_ui.m_fantomCount = 0;
            combatArg0 = msg->m_combatArg0;
            combatArg1 = msg->m_combatArg1;
            g_fantomId = (int)m_api->CreateEntityDefault(g_fantomEntityName, 512, 0);
            if (_strcmpi(m_world.m_mapPath, g_oceanMapPathCompare) && !m_ui.m_cameraActive && g_townNationData[0] >= 0)
            {
                int nationSlot = -1;
                if (m_map.m_skyEvent.m_nationB < 0)
                    nationSlot = 1;
                if (m_map.m_skyEvent.m_nationA < 0)
                    nationSlot = 0;
                else if (nationSlot < 0)
                    nationSlot = -2;
                if (nationSlot >= 0)
                {
                    if (nationSlot == 0)
                        m_map.m_skyEvent.m_nationA = g_townNationData[0];
                    else
                        m_map.m_skyEvent.m_nationB = g_townNationData[0];
                    if (m_map.m_skyEvent.m_state < 0)
                        m_map.m_skyEvent.m_state = 0;
                    for (int j = 0; j < rand() % 3; ++j)
                    {
                        int shipFlag = rand() % 2;
                        int slotIndex = 0;
                        while (slotIndex < 24 && m_map.m_skyEvent.m_shipSlots[nationSlot][slotIndex] >= 0)
                            ++slotIndex;
                        if (slotIndex < 24)
                        {
                            int randomShipClass = rand();
                            m_map.m_skyEvent.m_shipSlots[nationSlot][slotIndex] =
                                m_world.RandomShip(randomShipClass % 3 + 4, shipFlag);
                            ++m_ui.m_fantomCount;
                        }
                    }
                    for (int k = 0; k < rand() % 4; ++k)
                    {
                        int slotIndex = 0;
                        while (slotIndex < 24 && m_map.m_skyEvent.m_shipSlots[nationSlot][slotIndex] >= 0)
                            ++slotIndex;
                        if (slotIndex < 24)
                            m_map.m_skyEvent.m_shipSlots[nationSlot][slotIndex] = m_world.RandomShip(7, 0);
                    }
                }
            }
            if (m_map.m_skyEvent.m_nationA >= 0 && m_map.m_skyEvent.m_state >= 0)
                m_api->Send_Message(14, (dword)g_fantomId, (dword)-1, g_fantomEventFormat, (dword)m_ui.m_currentShip,
                                    232, &m_map.m_skyEvent);
            UpdateGame(angle, combatArg0, combatArg1);
            if (m_ui.m_currentShip)
            {
                float shipStateValue = DwordToFloat(m_ui.m_currentShip->m_shipState);
                dword sunId = m_api->FindEntityByName(g_sunEntityName, 0);
                m_api->Send_Message(14, sunId, (dword)-1, g_eventFormatFfl, (double)shipStateValue, 1.0, -1);
            }
            int coordinatorValue0 = (int)m_map.m_coordinator->GetInt(0);
            double coordinatorValue3 = m_map.m_coordinator->GetFloat(3);
            m_map.m_coordinator->GetFloat(7);
            strcpy(m_world.m_statusText, g_statusFreeSailing);
            if (coordinatorValue0 > 64)
            {
                if (coordinatorValue3 >= 0.2)
                    strcpy(m_world.m_statusText, g_statusFg);
            }
            if (m_ui.m_currentShip)
            {
                dword state = m_ui.m_currentShip->m_shipState;
                if (state >= 5 && state <= 9)
                    strcpy(m_world.m_statusText, g_statusSr);
            }
            if (coordinatorValue3 > 0.0005)
                strcpy(m_world.m_statusText, g_statusSt);
            m_dispatch->Send_Message(517, 5, 0, g_statusEventFormat, (dword)strlen(m_world.m_statusText) + 1,
                                     m_world.m_statusText, 10, 700);
            return 0;
        }
    }

    if (type > 3019)
    {
        if (type == 3020)
            m_map.m_combatStarted = 1;
        return 0;
    }
    if (type != 3019)
    {
        switch (type)
        {
            case 2026:
            {
                NAV_MSG_ID *msg = reinterpret_cast<NAV_MSG_ID *>(pData);
                int count = m_map.m_targetCount;
                int id = msg->m_id;
                int found = -1;
                m_map.m_trackedTargetId = id;
                for (int i = 0; i < count; ++i)
                {
                    if (m_map.m_targets[i].id == id)
                    {
                        found = i;
                        break;
                    }
                }
                m_map.m_currentIndex = found;
                m_map.m_currentId = id;
                SHIP_API *e = (SHIP_API *)m_api->GetEntity((dword)id);
                if (e)
                {
                    NAVIGATOR_SHIP_DATA *ship = ((NAVIGATOR_SHIP_DATA *)e->m_player);
                    m_ui.m_currentShip = ship;
                    if (ship)
                    {
                        if (_strcmpi(m_world.m_mapName, g_oceanMapNameTrackCheck))
                        {
                            NAVIGATOR_IDF islandIdf;
                            int fortCannonId = (int)m_api->FindEntityByName(g_fortCannonEntityName, 0);
                            g_townNationData[0] = -1;
                            m_map.m_targetInfoFlag = 1;
                            m_api->GetEntity((dword)fortCannonId);
                            if (islandIdf.Open(g_islandInfoIdfPath))
                            {
                                int fieldIndex = islandIdf.FindKey(m_world.m_mapName);
                                if (fieldIndex >= 0)
                                {
                                    NAV_ISLAND_TOWN_LIST *list = ship->m_islandTowns;
                                    if (list)
                                    {
                                        int townIndex = 0;
                                        if (list->m_count > 0)
                                        {
                                            while (townIndex < list->m_count)
                                            {
                                                if (!_strcmpi(m_world.m_mapName, list->m_entries[townIndex].m_name))
                                                {
                                                    g_townNationData[0] = list->m_entries[townIndex].m_nation;
                                                    break;
                                                }
                                                ++townIndex;
                                            }
                                        }
                                    }
                                    else
                                    {
                                        const char *nation = islandIdf.GetField(fieldIndex, g_fieldIslandNationInfo);
                                        sscanf(nation, g_formatDecimalInt, &g_townNationData[0]);
                                    }
                                    const char *town = islandIdf.GetField(fieldIndex, g_fieldIslandTownInfo);
                                    if (town && strlen(town))
                                        m_map.m_targetInfoFlag = 0;
                                }
                                islandIdf.Close();
                            }
                        }
                        else
                        {
                            ship->m_statusFlags &= 0xFFFFFFEDu;
                        }
                        m_ui.m_ammoCounts[NAV_AMMO_CANNONBALLS] = ship->GetItemCount(g_ammoItemNameCannonballs);
                        m_ui.m_ammoCounts[NAV_AMMO_GRAPES] = ship->GetItemCount(g_ammoItemNameGrapes);
                        m_ui.m_ammoCounts[NAV_AMMO_KNIPPELS] = ship->GetItemCount(g_ammoItemNameKnippels);
                        m_ui.m_ammoCounts[NAV_AMMO_BOMBS] = ship->GetItemCount(g_ammoItemNameBombs);
                        SelectAmmo(ship->m_name);
                    }
                }
                break;
            }
            case 2027:
            {
                NAV_MSG_ID *msg = reinterpret_cast<NAV_MSG_ID *>(pData);
                m_ui.m_selectedAmmoType = msg->m_id;
                if (m_ui.m_currentShip)
                    SelectAmmo(m_ui.m_currentShip->m_name);
                break;
            }
            case 2028:
            {
                NAV_MSG_AMMO *msg = reinterpret_cast<NAV_MSG_AMMO *>(pData);
                SelectAmmo(msg->m_name);
                break;
            }
            case 2031:
                if (m_ui.m_cameraActive)
                    return 0;
                return (dword)&m_ui.m_camX;
            case 2032:
            {
                NAV_MSG_TARGET_POS *msg = reinterpret_cast<NAV_MSG_TARGET_POS *>(pData);
                int id = msg->m_id;
                locate = msg->m_pos;
                SHIP_API *e = (SHIP_API *)m_api->GetEntity((dword)id);
                if (e)
                    g_gridStep = e->m_boxZ * 4.0f;
                if (g_gridStep <= 0.0f)
                    g_gridStep = 3.0f;
                FindNearbyPoint(&nearbyOut, id, &locate);
                g_gridStep = 3.0f;
                if (e)
                {
                    e->m_value[0] = nearbyOut.x;
                    e->m_value[1] = nearbyOut.y;
                    e->m_value[2] = nearbyOut.z;
                    m_api->Send_Message(1639, (dword)id, 0, 0);
                    if (id == m_map.m_currentId)
                        m_api->Send_Message(2033, (dword)id, 0, 0);
                }
                break;
            }
            case 2034:
            {
                NAV_MSG_FLOAT *msg = reinterpret_cast<NAV_MSG_FLOAT *>(pData);
                m_map.m_mapScaleFactor = msg->m_value;
                if (m_map.m_mapScaleFactor < 0.0f)
                    m_map.m_mapScaleFactor = 0.0f;
                m_map.m_mapScaleFactor = (float)sqrt((double)m_map.m_mapScaleFactor);
                break;
            }
            default:
                break;
        }
        return 0;
    }

    g_combatShipCount = 0;
    g_combatShipListSize = 0;
    memset(g_combatShips, 0, sizeof(g_combatShips));
    if (m_map.m_targetCount > 0)
    {
        int idx = 0;
        while (idx < m_map.m_targetCount)
        {
            int targetId = m_map.m_targets[idx].id;
            if (targetId != m_map.m_currentId)
            {
                SHIP_API *e = (SHIP_API *)m_api->GetEntity((dword)targetId);
                if (e)
                {
                    NAVIGATOR_SHIP_DATA *ship = ((NAVIGATOR_SHIP_DATA *)e->m_player);
                    if (ship && ship->m_shipCategory == 2)
                        g_combatShips[g_combatShipCount++] = ship;
                }
            }
            ++idx;
        }
    }
    g_combatShipListSize = 4 * g_combatShipCount;
    return (dword)&g_combatShipCount;
}
