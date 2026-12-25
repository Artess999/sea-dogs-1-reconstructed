#include <windows.h>
#include "cvector.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "NAVIGATOR.h"
#include "NAVIGATOR_data.h"
#include "message_cursor.h"

dword NAVIGATOR::ProcessMessage(LPBYTE pData)
{
    NAV_SCREEN_RECT view;
    NAV_SCREEN_COORD screen;
    CVECTOR locate;
    CVECTOR nearbyOut;
    float angle;
    int combatArg0;
    int combatArg1;
    NAVIGATOR_IDF idf;
    if (!pData)
        return 0xFFFFFFFF;

    MESSAGE_CURSOR *message = reinterpret_cast<MESSAGE_CURSOR *>(pData);
    MESSAGE_HEAD head = message->head;
    int type = (int)head.type;
    int command = (int)head.command;
    pData += sizeof(MESSAGE_HEAD);

    switch (type)
    {
        case 19:
        {
            NAV_MSG_ID *msg = reinterpret_cast<NAV_MSG_ID *>(pData);
            int viewportId = msg->m_id;
            m_map.m_viewportId = viewportId;
            int hasViewport = (int)m_api->GetCamera((dword)viewportId);
            m_api->GetScreenSize(&screen);
            view = m_map.m_viewBase;
            if (hasViewport)
            {
                double dy = screen.m_y - m_map.m_viewBaseY0 - (2 * screen.m_y / 100);
                double dx = screen.m_x - m_map.m_viewBaseX1 - (2 * screen.m_x / 100);
                view.x0 = view.x0 + dx;
                view.x1 = view.x1 + dx;
                view.y1 = view.y1 + dy;
                view.y0 = view.y0 + dy;
            }
            m_map.m_view = view;
            m_map.m_compassFanTexture = (int)m_renderService->LoadTextureResource((dword)g_compassFanTexturePath);
            strcpy(m_world.m_mapPath, m_world.m_mapName);
            strcat(m_world.m_mapPath, g_suffixTf);
            InitMapTexture(m_world.m_mapPath);
            if (!_strcmpi(m_world.m_mapName, g_oceanMapNameCheck))
            {
                float scale = m_world.m_worldScale;
                m_map.m_worldToMapScale = scale;
                m_map.m_worldToMapScaleY = m_map.m_viewBaseX1 / (scale * 256.0f);
            }
            break;
        }
        case 14:
        {
            NAV_MSG_MAP_DESC *msg = reinterpret_cast<NAV_MSG_MAP_DESC *>(pData);
            m_ui.m_currentShip = (NAVIGATOR_SHIP_DATA *)m_shipData;
            m_map.m_mapActive = 1;
            m_ui.m_interfaceActive = 1;
            memcpy(&m_ui.m_startMap, &msg->m_desc, sizeof(m_ui.m_startMap));
            memset(m_world.m_mapName, 0, sizeof(m_world.m_mapName));
            const char *mapName = m_ui.m_startMap.m_name[0] ? m_ui.m_startMap.m_name : g_defaultOceanMapName;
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
                dword id = (dword)m_api->Send_Message(14, (dword)m_world.m_islandEntityId, m_id, g_mapPathEventFormat,
                                                      strlen(m_world.m_mapPath), m_world.m_mapPath);
                int fortId = m_map.m_fortId;
                m_world.m_islandEntityId = (int)id;
                if (fortId < 0)
                    m_map.m_fortId = (int)m_api->FindEntityByName(g_fortEntityName, 0);
                if (!_strcmpi(m_world.m_mapPath, g_oceanMapFallbackCheck) || (int)id < 0)
                {
                    int shelfId = (int)m_api->FindEntityByName(g_shelfEntityName, 0);
                    if (shelfId > 0)
                        m_api->Send_Message(13, (dword)shelfId, 0xFFFFFFFF, g_shelfTextureEventFormat,
                                            (dword)strlen(g_shelfBlackTextureName) + 1, g_shelfBlackTextureData);
                    strcpy(m_world.m_mapPath, g_oceanMapFallbackName);
                    strcpy(m_world.m_mapName, m_world.m_mapPath);
                    float scale = m_world.m_worldScale;
                    m_map.m_worldToMapScale = scale;
                    m_map.m_worldToMapScaleY = m_map.m_viewBaseX1 / (scale * 256.0f);
                }
            }
            LoadMap();
            break;
        }
        case 23:
            m_map.m_abordageTriggered = 0;
            m_dispatch->Send_Message(517, 5, 0, g_abordageResetEventFormat, (dword)strlen(m_world.m_statusText) + 1,
                                     m_world.m_statusText, 10, 700);
            break;
        case 21:
        {
            NAV_MSG_COMMAND *msg = reinterpret_cast<NAV_MSG_COMMAND *>(pData);
            switch (command)
            {
                case 1:
                    AddTarget(msg->m_id);
                    break;
                case 2:
                    RemoveTarget(msg->m_id);
                    break;
                default:
                    break;
            }
            break;
        }
        case 514:
        {
            NAV_MSG_CAMERA *msg = reinterpret_cast<NAV_MSG_CAMERA *>(pData);
            m_ui.m_cameraActive = 0;
            m_ui.m_camX = msg->m_x;
            m_ui.m_camY = msg->m_y;
            m_ui.m_camZ = msg->m_z;
            break;
        }
        case 2009:
        {
            NAV_MSG_MAP_DESC *msg = reinterpret_cast<NAV_MSG_MAP_DESC *>(pData);
            memcpy(&m_ui.m_viewMap, &msg->m_desc, sizeof(m_ui.m_viewMap));
            break;
        }
        case 2004:
        {
            if (m_map.m_combatStarted)
            {
                if (m_ui.m_currentShip)
                {
                    float hourValue = DwordToFloat(m_ui.m_currentShip->m_hour);
                    dword sunId = m_api->FindEntityByName(g_sunEntityName, 0);
                    m_api->Send_Message(14, sunId, 0xFFFFFFFF, g_eventFormatFfl, (double)hourValue, 1.0, -1);
                }
                break;
            }
            NAV_MSG_COMBAT *msg = reinterpret_cast<NAV_MSG_COMBAT *>(pData);
            angle = msg->m_angle;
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
                if (nationSlot >= 0)
                {
                    m_map.m_skyEvent.m_nations[nationSlot] = g_townNationData[0];
                    if (m_map.m_skyEvent.m_state < 0)
                        m_map.m_skyEvent.m_state = 0;
                    for (int j = 0; j < rand() % 3; ++j)
                    {
                        int shipFlag = rand() % 2;
                        int slotIndex = 0;
                        while (m_map.m_skyEvent.m_shipSlots[nationSlot][slotIndex] >= 0)
                        {
                            ++slotIndex;
                            if (slotIndex >= 24)
                                break;
                        }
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
                        while (m_map.m_skyEvent.m_shipSlots[nationSlot][slotIndex] >= 0)
                        {
                            ++slotIndex;
                            if (slotIndex >= 24)
                                break;
                        }
                        if (slotIndex < 24)
                            m_map.m_skyEvent.m_shipSlots[nationSlot][slotIndex] = m_world.RandomShip(7, 0);
                    }
                }
            }
            if (m_map.m_skyEvent.m_nationA >= 0 && m_map.m_skyEvent.m_state >= 0)
                m_api->Send_Message(14, (dword)g_fantomId, 0xFFFFFFFF, g_fantomEventFormat, (dword)m_ui.m_currentShip,
                                    232, &m_map.m_skyEvent);
            UpdateGame(angle, combatArg0, combatArg1);
            if (m_ui.m_currentShip)
            {
                float hourValue = DwordToFloat(m_ui.m_currentShip->m_hour);
                dword sunId = m_api->FindEntityByName(g_sunEntityName, 0);
                m_api->Send_Message(14, sunId, 0xFFFFFFFF, g_eventFormatFfl, (double)hourValue, 1.0, -1);
            }
            int coordinatorValue0 = (int)m_map.m_coordinator->GetInt(0);
            float coordinatorValue3 = m_map.m_coordinator->GetFloat(3);
            float coordinatorValue7 = m_map.m_coordinator->GetFloat(7);
            strcpy(m_world.m_statusText, g_statusFreeSailing);
            if (coordinatorValue0 > 64)
            {
                if (coordinatorValue3 >= 0.2f)
                    strcpy(m_world.m_statusText, g_statusFg);
            }
            if (m_ui.m_currentShip)
            {
                dword hour = m_ui.m_currentShip->m_hour;
                if (hour >= 5 && hour <= 9)
                    strcpy(m_world.m_statusText, g_statusSr);
            }
            if (coordinatorValue7 > 0.0005)
                strcpy(m_world.m_statusText, g_statusSt);
            m_dispatch->Send_Message(517, 5, 0, g_statusEventFormat, (dword)strlen(m_world.m_statusText) + 1,
                                     m_world.m_statusText, 10, 700);
            break;
        }
        case 516:
        {
            NAV_MSG_SKY_EVENT *msg = reinterpret_cast<NAV_MSG_SKY_EVENT *>(pData);
            dword length = msg->m_reserved;
            memcpy(&m_map.m_skyEvent, &msg->m_event, sizeof(m_map.m_skyEvent));
            int planeId = (int)m_api->FindEntityByName(g_planeEntityName, 0);
            m_api->Send_Message(516, (dword)planeId, 0, g_skyEventFormat, length, &m_map.m_skyEvent);
            m_map.m_skyEventActive = 0;
            break;
        }
        case 2020:
        {
            if (m_map.m_waypointCount >= 32)
                return 2;
            NAV_MSG_WAYPOINT *msg = reinterpret_cast<NAV_MSG_WAYPOINT *>(pData);
            m_map.m_waypoints[m_map.m_waypointCount].id = msg->m_id;
            m_map.m_waypoints[m_map.m_waypointCount].m_to = msg->m_to;
            m_map.m_waypointTarget.x = msg->m_from.x;
            m_map.m_waypointTarget.y = msg->m_from.y;
            m_map.m_waypointTarget.z = msg->m_from.z;
            m_map.m_waypoints[m_map.m_waypointCount].m_from = msg->m_from;
            ++m_map.m_waypointCount;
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
        case 2031:
            if (!m_ui.m_cameraActive)
                return (dword)&m_ui.m_camX;
            break;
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
            locate = *FindNearbyPoint(&nearbyOut, id, &locate);
            g_gridStep = 3.0f;
            if (e)
            {
                e->m_value[0] = locate.x;
                e->m_value[1] = locate.y;
                e->m_value[2] = locate.z;
                m_api->Send_Message(1639, (dword)id, 0, 0);
                if (id == m_map.m_currentId)
                    m_api->Send_Message(2033, (dword)id, 0, 0);
            }
            break;
        }
        case 2026:
        {
            NAV_MSG_ID *msg = reinterpret_cast<NAV_MSG_ID *>(pData);
            int count = m_map.m_targetCount;
            int id = msg->m_id;
            int found = 0;
            m_map.m_trackedTargetId = id;
            if (count > 0)
            {
                for (; found < count; ++found)
                {
                    if (m_map.m_targets[found].id == id)
                        break;
                }
            }
            if (found >= count)
                found = -1;
            m_map.m_currentIndex = found;
            m_map.m_currentId = id;
            SHIP_API *e = (SHIP_API *)m_api->GetEntity((dword)id);
            if (e)
            {
                m_ui.m_currentShip = (NAVIGATOR_SHIP_DATA *)e->m_player;
                if (m_ui.m_currentShip)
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
                                NAV_ISLAND_TOWN_LIST *list = m_ui.m_currentShip->m_islandTowns;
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
                                    sscanf(nation, g_formatIslandInfoInt, &g_townNationData[0]);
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
                        if (m_ui.m_currentShip)
                            m_ui.m_currentShip->m_statusFlags &= 0xFFFFFFEDu;
                    }
                    if (m_ui.m_currentShip)
                    {
                        m_ui.m_ammoCounts[NAV_AMMO_CANNONBALLS] =
                            m_ui.m_currentShip->GetItemCount(g_ammoItemNameCannonballs);
                        m_ui.m_ammoCounts[NAV_AMMO_GRAPES] = m_ui.m_currentShip->GetItemCount(g_ammoItemNameGrapes);
                        m_ui.m_ammoCounts[NAV_AMMO_KNIPPELS] = m_ui.m_currentShip->GetItemCount(g_ammoItemNameKnippels);
                        m_ui.m_ammoCounts[NAV_AMMO_BOMBS] = m_ui.m_currentShip->GetItemCount(g_ammoItemNameBombs);
                    }
                    SelectAmmo(m_ui.m_currentShip->m_ammoName);
                }
            }
            break;
        }
        case 2027:
        {
            NAV_MSG_ID *msg = reinterpret_cast<NAV_MSG_ID *>(pData);
            m_ui.m_selectedAmmoType = msg->m_id;
            if (m_ui.m_currentShip)
                SelectAmmo(m_ui.m_currentShip->m_ammoName);
            break;
        }
        case 2028:
        {
            NAV_MSG_AMMO *msg = reinterpret_cast<NAV_MSG_AMMO *>(pData);
            SelectAmmo(msg->m_name);
            break;
        }
        case 3019:
        {
            memset(&g_combatShipCount, 0,
                   sizeof(g_combatShipCount) + sizeof(g_combatShipListSize) + sizeof(g_combatShips));
            if (m_map.m_targetCount > 0)
            {
                int idx = 0;
                NAV_TARGET_RECORD *target = &m_map.m_targets[0];
                while (idx < m_map.m_targetCount)
                {
                    int targetId = target->id;
                    if (targetId != m_map.m_currentId)
                    {
                        SHIP_API *e = (SHIP_API *)m_api->GetEntity((dword)targetId);
                        if (e)
                        {
                            NAVIGATOR_SHIP_DATA *ship = ((NAVIGATOR_SHIP_DATA *)e->m_player);
                            if (ship && ship->m_shipCategory == 2)
                            {
                                g_combatShips[g_combatShipCount] = ship;
                                ++g_combatShipCount;
                            }
                        }
                    }
                    ++idx;
                    ++target;
                }
            }
            g_combatShipListSize = 4 * g_combatShipCount;
            return (dword)&g_combatShipCount;
        }
        case 3020:
            m_map.m_combatStarted = 1;
            break;
        default:
            break;
    }
    return 0;
}
