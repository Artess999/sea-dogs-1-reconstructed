#include <windows.h>
#include "cvector.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "NAVIGATOR.h"
#include "NAVIGATOR_data.h"
#include "ship_entity.h"
#include "message_cursor.h"

long NAVIGATOR::ProcessMessage(LPBYTE pData)
{
    RECT_F view;
    NAV_SCREEN_COORD screen;
    CVECTOR locate;
    CVECTOR nearbyOut;
    IDF idf;
    char *sunEntityName = "sun";
    char *eventFormatFfl = "ffl";
    if (!pData)
        return -1;

    MESSAGE_CURSOR *message = (MESSAGE_CURSOR *)pData;
    MESSAGE_HEAD head = message->head;
    int type = (int)head.type;
    int command = (int)head.command;
    pData += sizeof(MESSAGE_HEAD);

    switch (type)
    {
        case MSG_NAVIGATOR_SET_VIEWPORT:
        {
            NAV_MSG_ID *msg = MessagePayloadView<NAV_MSG_ID>(pData);
            int viewportId = msg->m_id;
            m_map.m_viewportId = viewportId;
            int hasViewport = (int)m_api->GetCamera((dword)viewportId);
            m_api->GetScreenSize(&screen);
            view = m_map.m_viewBase;
            if (hasViewport)
            {
                double dy = screen.m_y - m_map.m_viewBase.bottom - (2 * screen.m_y / 100);
                double dx = screen.m_x - m_map.m_viewBase.right - (2 * screen.m_x / 100);
                view.left = view.left + dx;
                view.right = view.right + dx;
                view.top = view.top + dy;
                view.bottom = view.bottom + dy;
            }
            m_map.m_view = view;
            m_map.m_compassFanTexture = m_renderService->LoadTextureResource((dword) "toolbar\\t256x256.tf");
            strcpy(m_world.m_mapPath, m_world.m_mapName);
            strcat(m_world.m_mapPath, ".tf");
            InitMapTexture(m_world.m_mapPath);
            if (!_strcmpi(m_world.m_mapName, "ocean"))
            {
                float scale = m_world.m_worldScale;
                m_map.m_worldToMapScale = scale;
                m_map.m_worldToMapScaleY = m_map.m_viewBase.right / (scale * 256.0f);
            }
            return 0;
        }
        case MSG_ENGINE_SET_DATA:
        {
            NAV_MSG_MAP_DESC *msg = MessagePayloadView<NAV_MSG_MAP_DESC>(pData);
            m_ui.m_currentShip = m_owner;
            m_map.m_mapActive = 1;
            m_ui.m_interfaceActive = 1;
            memcpy(&m_ui.m_startMap, &msg->m_desc, sizeof(m_ui.m_startMap));
            memset(m_world.m_mapName, 0, sizeof(m_world.m_mapName));
            const char *mapName = m_ui.m_startMap.m_name[0] ? m_ui.m_startMap.m_name : "ocean";
            strcpy(m_world.m_mapName, mapName);
            strcpy(m_world.m_mapPath, m_world.m_mapName);
            if (_strcmpi(m_world.m_mapPath, "ocean"))
            {
                m_world.m_islandEntityId = (int)m_api->CreateEntityDefault("island", 2, 0);
                for (int i = 0; i < rand() % 15 + 20; ++i)
                {
                    int id = (int)m_api->CreateEntityDefault("animal", 2, 0);
                    SHIP *targetShip = (SHIP *)m_api->GetEntity((dword)id);
                    if (targetShip)
                    {
                        targetShip->m_value[0] = (float)(rand() % 20 - 10);
                        targetShip->m_value[2] = (float)(rand() % 20 - 10);
                    }
                }
            }
            {
                dword id = (dword)m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)m_world.m_islandEntityId, m_id, "s",
                                                      strlen(m_world.m_mapPath), m_world.m_mapPath);
                int fortId = m_map.m_fortId;
                m_world.m_islandEntityId = (int)id;
                if (fortId < 0)
                    m_map.m_fortId = (int)m_api->FindEntityByName("fort", 0);
                if (!_strcmpi(m_world.m_mapPath, "ocean") || (int)id < 0)
                {
                    int shelfId = (int)m_api->FindEntityByName("shelf", 0);
                    if (shelfId > 0)
                        m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, (dword)shelfId, -1, "s",
                                            (dword)strlen("shelf_black.tf") + 1, "shelf_black.tf");
                    strcpy(m_world.m_mapPath, "ocean");
                    strcpy(m_world.m_mapName, m_world.m_mapPath);
                    float scale = m_world.m_worldScale;
                    m_map.m_worldToMapScale = scale;
                    m_map.m_worldToMapScaleY = m_map.m_viewBase.right / (scale * 256.0f);
                }
            }
            LoadMap();
            return 0;
        }
        case MSG_ENGINE_DEACTIVATE_INTERFACE:
            m_map.m_abordageTriggered = 0;
            m_dispatch->Send_Message(MSG_CORE_SET_STATUS_MESSAGE, 5, 0, "sll", (dword)strlen(m_world.m_statusText) + 1,
                                     m_world.m_statusText, 10, 700);
            return 0;
        case MSG_ENGINE_EVENT:
        {
            NAV_MSG_COMMAND *msg = MessagePayloadView<NAV_MSG_COMMAND>(pData);
            switch (command)
            {
                case ENGINE_EVENT_ENTITY_CREATED:
                    AddTarget(msg->m_id);
                    break;
                case ENGINE_EVENT_ENTITY_DELETED:
                    RemoveTarget(msg->m_id);
                    break;
                default:
                    break;
            }
            return 0;
        }
        case MSG_ISLAND_LOADED:
        {
            NAV_MSG_CAMERA *msg = MessagePayloadView<NAV_MSG_CAMERA>(pData);
            m_ui.m_cameraActive = 0;
            m_ui.m_camPos = msg->m_pos;
            return 0;
        }
        case MSG_CORE_SET_PREVIOUS_LOCATION:
        {
            NAV_MSG_MAP_DESC *msg = MessagePayloadView<NAV_MSG_MAP_DESC>(pData);
            memcpy(&m_ui.m_viewMap, &msg->m_desc, sizeof(m_ui.m_viewMap));
            return 0;
        }
        case MSG_NAVIGATOR_UPDATE_COMBAT:
        {
            if (m_map.m_combatStarted)
            {
                if (m_ui.m_currentShip)
                {
                    float hourValue = DwordToFloat(m_ui.m_currentShip->m_date.m_time.m_hour);
                    dword sunId = m_api->FindEntityByName(sunEntityName, 0);
                    m_api->Send_Message(MSG_ENGINE_SET_DATA, sunId, -1, eventFormatFfl, (double)hourValue, 1.0, -1);
                }
                return 0;
            }
            NAV_MSG_COMBAT *msg = MessagePayloadView<NAV_MSG_COMBAT>(pData);
            NAV_COMBAT_ARGS combat = msg->m_args;
            m_map.m_combatState = 2004;
            m_ui.m_fantomCount = 0;
            g_fantomId = (int)m_api->CreateEntityDefault("fantoms", 512, 0);
            if (_strcmpi(m_world.m_mapPath, "ocean") && !m_ui.m_cameraActive && g_townNationData[0] >= 0)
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
                        m_map.m_skyEvent.m_state = MAP_MESSAGE_FLEET_ON_HORIZON;
                    for (int j = 0; j < rand() % 3; ++j)
                    {
                        int shipFlag = rand() % 2;
                        for (int slotIndex = 0; slotIndex < (int)(NAVIGATOR_SKY_SHIP_SLOT_COUNT); ++slotIndex)
                        {
                            if (m_map.m_skyEvent.m_shipSlots[nationSlot][slotIndex] < 0)
                            {
                                m_map.m_skyEvent.m_shipSlots[nationSlot][slotIndex] =
                                    m_world.RandomShip(rand() % 3 + 4, shipFlag);
                                ++m_ui.m_fantomCount;
                                break;
                            }
                        }
                    }
                    for (int k = 0; k < rand() % 4; ++k)
                    {
                        for (int slotIndex = 0; slotIndex < (int)(NAVIGATOR_SKY_SHIP_SLOT_COUNT); ++slotIndex)
                        {
                            if (m_map.m_skyEvent.m_shipSlots[nationSlot][slotIndex] < 0)
                            {
                                m_map.m_skyEvent.m_shipSlots[nationSlot][slotIndex] = m_world.RandomShip(7, 0);
                                break;
                            }
                        }
                    }
                }
            }
            if (m_map.m_skyEvent.m_nationA >= 0 && m_map.m_skyEvent.m_state >= 0)
                m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)g_fantomId, -1, "ls", (dword)m_ui.m_currentShip,
                                    sizeof(m_map.m_skyEvent), &m_map.m_skyEvent);
            UpdateGame(combat);
            if (m_ui.m_currentShip)
            {
                float hourValue = DwordToFloat(m_ui.m_currentShip->m_date.m_time.m_hour);
                dword sunId = m_api->FindEntityByName(sunEntityName, 0);
                m_api->Send_Message(MSG_ENGINE_SET_DATA, sunId, -1, eventFormatFfl, (double)hourValue, 1.0, -1);
            }
            int coordinatorValue0 = 0;
            float coordinatorValue3 = 0.0f;
            float coordinatorValue7 = 0.0f;
            if (m_map.m_coordinator)
            {
                coordinatorValue0 = (int)m_map.m_coordinator->GetInt(0);
                coordinatorValue3 = m_map.m_coordinator->GetFloat(3);
                coordinatorValue7 = m_map.m_coordinator->GetFloat(7);
            }
            strcpy(m_world.m_statusText, "Freesailing");
            if (coordinatorValue0 > 64)
            {
                if (coordinatorValue3 >= 0.2f)
                    strcpy(m_world.m_statusText, "Fg");
            }
            if (m_ui.m_currentShip)
            {
                dword hour = m_ui.m_currentShip->m_date.m_time.m_hour;
                if (hour >= 5 && hour <= 9)
                    strcpy(m_world.m_statusText, "Sr");
            }
            if (coordinatorValue7 > 0.0005)
                strcpy(m_world.m_statusText, "St");
            m_dispatch->Send_Message(MSG_CORE_SET_STATUS_MESSAGE, 5, 0, "sll", (dword)strlen(m_world.m_statusText) + 1,
                                     m_world.m_statusText, 10, 700);
            return 0;
        }
        case MSG_NAVIGATOR_SET_SKY_EVENT:
        {
            NAV_MSG_SKY_EVENT *msg = MessagePayloadView<NAV_MSG_SKY_EVENT>(pData);
            dword length = msg->m_reserved;
            memcpy(&m_map.m_skyEvent, &msg->m_event, sizeof(m_map.m_skyEvent));
            int planeId = (int)m_api->FindEntityByName("plane", 0);
            m_api->Send_Message(MSG_PLANE_SET_COMMAND, (dword)planeId, 0, "s", length, &m_map.m_skyEvent);
            m_map.m_skyEventActive = 0;
            return 0;
        }
        case MSG_NAVIGATOR_ADD_WAYPOINT:
        {
            if (m_map.m_waypointCount >= NAVIGATOR_WAYPOINT_CAPACITY)
                return 2;
            NAV_MSG_WAYPOINT *msg = MessagePayloadView<NAV_MSG_WAYPOINT>(pData);
            m_map.m_waypoints[m_map.m_waypointCount].id = msg->m_id;
            m_map.m_waypoints[m_map.m_waypointCount].m_to = msg->m_to;
            m_map.m_waypointTarget = msg->m_from;
            m_map.m_waypoints[m_map.m_waypointCount].m_from = msg->m_from;
            ++m_map.m_waypointCount;
            return 0;
        }
        case MSG_NAVIGATOR_SET_MAP_SCALE:
        {
            NAV_MSG_FLOAT *msg = MessagePayloadView<NAV_MSG_FLOAT>(pData);
            memcpy(&m_map.m_mapScaleFactor, &msg->m_value, sizeof(m_map.m_mapScaleFactor));
            if (m_map.m_mapScaleFactor < 0.0f)
                m_map.m_mapScaleFactor = 0.0f;
            m_map.m_mapScaleFactor = (float)sqrt((double)m_map.m_mapScaleFactor);
            return 0;
        }
        case MSG_NAVIGATOR_GET_CAMERA_POSITION:
            if (!m_ui.m_cameraActive)
                return (dword)&m_ui.m_camX;
            return 0;
        case MSG_NAVIGATOR_SET_SHIP_POSITION:
        {
            NAV_MSG_TARGET_POS *msg = MessagePayloadView<NAV_MSG_TARGET_POS>(pData);
            int id = msg->m_id;
            locate = msg->m_pos;
            SHIP *targetShip = (SHIP *)m_api->GetEntity((dword)id);
            if (targetShip)
                g_gridStep = targetShip->m_boundsB.z * 4.0f;
            if (g_gridStep <= 0.0f)
                g_gridStep = 3.0f;
            locate = *FindNearbyPoint(&nearbyOut, id, &locate);
            g_gridStep = 3.0f;
            if (targetShip)
            {
                targetShip->m_value[0] = locate.x;
                targetShip->m_value[1] = locate.y;
                targetShip->m_value[2] = locate.z;
                m_api->Send_Message(MSG_SHIP_TELEPORTED, (dword)id, 0, 0);
                if (id == m_map.m_currentId)
                    m_api->Send_Message(MSG_NAVIGATOR_NOTIFY_SHIP_UPDATED, (dword)id, 0, 0);
            }
            return 0;
        }
        case MSG_NAVIGATOR_SET_TARGET:
        {
            NAV_MSG_ID *msg = MessagePayloadView<NAV_MSG_ID>(pData);
            int targetCount = m_map.m_targetCount;
            int id = msg->m_id;
            int found = 0;
            m_map.m_trackedTargetId = id;
            bool matched = false;
            for (; found < targetCount; ++found)
            {
                if (m_map.m_targets[found].id == id)
                {
                    matched = true;
                    break;
                }
            }
            if (!matched)
                found = -1;
            m_map.m_currentIndex = found;
            m_map.m_currentId = id;
            SHIP *targetShip = (SHIP *)m_api->GetEntity((dword)id);
            if (targetShip)
            {
                m_ui.m_currentShip = (PLAYER *)targetShip->m_owner;
                if (m_ui.m_currentShip)
                {
                    if (_strcmpi(m_world.m_mapName, "ocean"))
                    {
                        IDF islandIdf;
                        int fortCannonId = (int)m_api->FindEntityByName("fort_cannon", 0);
                        g_townNationData[0] = -1;
                        m_map.m_targetInfoFlag = 1;
                        m_api->GetEntity((dword)fortCannonId);
                        if (islandIdf.Open("RESOURCE\\WORLDS\\islands_x.idf"))
                        {
                            int fieldIndex = islandIdf.FindKey(m_world.m_mapName);
                            if (fieldIndex >= 0)
                            {
                                NAV_ISLAND_TOWN_LIST *list =
                                    (NAV_ISLAND_TOWN_LIST *)m_ui.m_currentShip->m_pointers.m_pWorldTable;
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
                                    sscanf(islandIdf.FindField(fieldIndex, "nation"), "%d", &g_townNationData[0]);
                                }
                                const char *town = islandIdf.FindField(fieldIndex, "town");
                                if (town && strlen(town))
                                    m_map.m_targetInfoFlag = 0;
                            }
                            islandIdf.Close();
                        }
                    }
                    else
                    {
                        if (m_ui.m_currentShip)
                            m_ui.m_currentShip->m_pointers.m_stateFlags &= 0xFFFFFFEDu;
                    }
                    if (m_ui.m_currentShip)
                    {
                        m_ui.m_ammoCounts[NAV_AMMO_CANNONBALLS] =
                            m_ui.m_currentShip->GetItemCount(g_ammoItemNameCannonballs);
                        m_ui.m_ammoCounts[NAV_AMMO_GRAPES] = m_ui.m_currentShip->GetItemCount(g_ammoItemNameGrapes);
                        m_ui.m_ammoCounts[NAV_AMMO_KNIPPELS] = m_ui.m_currentShip->GetItemCount(g_ammoItemNameKnippels);
                        m_ui.m_ammoCounts[NAV_AMMO_BOMBS] = m_ui.m_currentShip->GetItemCount(g_ammoItemNameBombs);
                    }
                    SelectAmmo(m_ui.m_currentShip->m_ship.m_ammoName);
                }
            }
            return 0;
        }
        case MSG_NAVIGATOR_SET_CANNON:
        {
            NAV_MSG_ID *msg = MessagePayloadView<NAV_MSG_ID>(pData);
            m_ui.m_selectedAmmoType = msg->m_id;
            if (m_ui.m_currentShip)
                SelectAmmo(m_ui.m_currentShip->m_ship.m_ammoName);
            return 0;
        }
        case MSG_CANNON_SET_AMMO:
        {
            NAV_MSG_AMMO *msg = MessagePayloadView<NAV_MSG_AMMO>(pData);
            SelectAmmo(msg->m_name);
            return 0;
        }
        case MSG_NAVIGATOR_GET_COMBAT_SHIPS:
        {
            int targetIndex = 0;
            memset(&g_combatShips, 0, sizeof(g_combatShips));
            for (; targetIndex < m_map.m_targetCount; ++targetIndex)
            {
                int targetId = m_map.m_targets[targetIndex].id;
                if (targetId != m_map.m_currentId)
                {
                    SHIP *targetShip = (SHIP *)m_api->GetEntity((dword)targetId);
                    if (targetShip)
                    {
                        PLAYER *ship = ((PLAYER *)targetShip->m_owner);
                        if (ship && ship->m_profile.m_isPlayer == PLAYER_KIND_AI
                            && g_combatShips.m_count < (int)(NAVIGATOR_SHIP_CAPACITY))
                        {
                            g_combatShips.m_ships[g_combatShips.m_count] = ship;
                            ++g_combatShips.m_count;
                        }
                    }
                }
            }
            g_combatShips.m_listSize = 4 * g_combatShips.m_count;
            return (dword)&g_combatShips;
        }
        case MSG_NAVIGATOR_START_COMBAT:
            m_map.m_combatStarted = 1;
            return 0;
        default:
            return 0;
    }
    return 0;
}
