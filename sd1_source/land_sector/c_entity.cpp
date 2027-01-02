#include "engine_config.h"
#include "message_cursor.h"
#include <windows.h>
#include "game_data.h"
#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "layer_data.h"
#include "LAND_SECTOR.h"

__declspec(dllexport) Entity *CreateEntity(char *)
{
    return new LAND_SECTOR;
}

LAND_SECTOR::~LAND_SECTOR()
{
    if (m_path)
        delete m_path;
    if (m_api && m_alphaBlenderId > 0)
    {
        m_api->DeleteEntity(m_alphaBlenderId);
    }
    if (m_renderService && m_effectIdA >= 0)
    {
        m_renderService->RemoveLight(m_effectIdA);
    }
    if (m_renderService && m_effectIdB >= 0)
    {
        m_renderService->RemoveLight(m_effectIdB);
    }
}

BOOL LAND_SECTOR::Init(void *_API)
{
    try
    {
        m_api = (VAPI *)_API;
        if (!m_api)
        {
            return 0;
        }
        g_logger = (void *)m_api->GetLog();

        m_api2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);
        if (!m_api2d)
            return 0;

        m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
        if (!m_renderService)
            return 0;
        m_renderService->SetGamma(0.2f);

        m_api->SetLayerFlags(m_api->GetLayerId(), 1);
        m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
        if (!m_soundService)
            return 0;

        m_api->SetWatcher(1, m_id, 0);
        m_flags = 1;

        m_alphaBlenderId = m_api->CreateEntityDefault("alphablender", 45, 0);

        memset(&m_rect, 0, sizeof(m_rect));
        m_rect.right = 640;
        m_rect.bottom = 480;

        m_api->GetScreenSize(&m_screenW);
        OffsetRect(&m_rect, (m_screenW - m_rect.right) / 2, (m_screenH - m_rect.bottom) / 2);

        m_lastExitId = -1;
        m_effectIdB = -1;
        m_effectIdA = -1;
        unk_528C = 0;
        unk_09C = 0;
        unk_490 = 0;
        m_lastExitId = -1;
        m_playerSpawned = 0;
        m_exitPopupActive = 0;
        unk_5290 = 0;
        m_soundTimer = 0;
        m_makeLightActive = 0;
        unk_53E0 = 0;
        m_effectsPending = 1;
        m_locationLoaded = 0;
        m_soundStarted = 0;
        m_spawnedCharacterCount = 0;
        unk_5404 = 0;
        unk_5408 = 0;
        m_realizePaused = 0;

        ENGINE_CONFIG *info = (ENGINE_CONFIG *)m_api->GetGameConfig();
        if (!info)
            return 0;

        m_path = new LOCALIZED_PATH(g_pathFile, g_pathSubdir, info->language);
        if (!m_path)
            return 0;
        return 1;
    }
    catch (int errorValue)
    {
        int err = errorValue;
        ((LOG *)g_logger)->AppendTrace((void *)err);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcInit);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcInit);
        throw;
    }
}

dword LAND_SECTOR::f2(dword apiValue)
{
    m_api = (VAPI *)apiValue;
    if (!apiValue)
        return 0;
    m_flags = 1;
    return 1;
}

static void SetNodeVector(CVECTOR &dst, float x, float y, float z)
{
    CVECTOR value;
    value.x = x;
    value.y = y;
    value.z = z;
    dst = value;
}

long LAND_SECTOR::Execute(dword DeltaTime)
{
    try
    {
        RENDER_NODE *lightNode;
        LAYER_DATA *effectState;
        GAME_ENTITY *scanModel;
        dword scanId;
        int exitIndex;
        int location;
        char destination[20];
        float xDelta;
        float zDelta;
        float rotX;
        float rotZ;

        if (m_realizePaused)
            return 1;
        if (!m_playerSpawned)
            return 1;
        if (!m_locationLoaded)
            return 1;
        if (!m_playerModel)
        {
            return 1;
        }

        m_targetEntityId = -1;
        scanId = m_api->FindEntityByName("zombi", 0);
        scanModel = (GAME_ENTITY *)m_api->GetEntity(scanId);
        while (scanId != (dword)-1)
        {
            if (!scanModel)
            {
                scanId = m_api->SelectNextEntity();
                scanModel = (GAME_ENTITY *)m_api->GetEntity(scanId);
                continue;
            }
            if ((float)sqrt((m_playerModel->m_pos.v[2] - scanModel->m_pos.v[2])
                                * (m_playerModel->m_pos.v[2] - scanModel->m_pos.v[2])
                            + (m_playerModel->m_pos.v[0] - scanModel->m_pos.v[0])
                                  * (m_playerModel->m_pos.v[0] - scanModel->m_pos.v[0]))
                < 0.6)
            {
                xDelta = scanModel->m_pos.v[0] - m_playerModel->m_pos.v[0];
                zDelta = scanModel->m_pos.v[2] - m_playerModel->m_pos.v[2];
                rotX = xDelta * cos(m_playerModel->m_dir.v[1]) - zDelta * sin(m_playerModel->m_dir.v[1]);
                rotZ = xDelta * sin(m_playerModel->m_dir.v[1]) + zDelta * cos(m_playerModel->m_dir.v[1]);
                xDelta = rotX;
                zDelta = rotZ;
                if (rotZ > 0.0f)
                {
                    if (fabs(rotX) < 0.25f)
                    {
                        m_targetEntityId = scanId;
                        break;
                    }
                    m_targetEntityId = -1;
                }
            }
            else
            {
                m_targetEntityId = -1;
            }
            scanId = m_api->SelectNextEntity();
            scanModel = (GAME_ENTITY *)m_api->GetEntity(scanId);
        }

        if (m_targetEntityId < 0)
        {
            m_targetEntityId =
                Check_dlg(m_playerModel->m_pos.v[0], m_playerModel->m_pos.v[2], m_playerModel->m_dir.v[1]);
        }

        if (m_displayedTargetId != m_targetEntityId && m_targetEntityId > 0)
        {
            location = 0;
            while (location < m_locationCount && m_targetEntityId != m_locations[location].entityId)
                ++location;
            if (location < m_locationCount && m_locations[location].player)
            {
                m_displayedTargetId = m_targetEntityId;
                g_popupId = m_api->CreateEntityDefault("wspopup", 0x200, 0);
                m_api->Send_Message(
                    MSG_ENGINE_SET_DATA,
                    g_popupId,
                    0,
                    "ss",
                    sizeof(g_popupParams),
                    &g_popupParams[0],
                    strlen("gorod_cff") + 1,
                    "gorod_cff");
                m_api->Send_Message(
                    MSG_CHARACTER_START_TALK,
                    m_targetEntityId,
                    0,
                    "l",
                    m_api->FindEntityByName("man", 0));
                strcpy(m_selectedName, m_locations[location].player->m_profile.m_title);
                wsprintfA(g_popupText, "%s", m_selectedName);
                m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, g_popupId, 0, "s", strlen(g_popupText) + 1, g_popupText);
                m_api->Send_Message(MSG_WSPOPUP_SET_SCROLL, g_popupId, 0, "lll", 0, 300, 300);
            }
        }

        if (m_targetEntityId < 0 && g_popupId > 0)
        {
            m_api->Send_Message(MSG_CHARACTER_STOP_TALK, m_displayedTargetId, 0, "l", 1);
            m_displayedTargetId = -1;
            if (!m_exitPopupActive)
            {
                m_api->Send_Message(MSG_WSPOPUP_CLOSE, g_popupId, 0, 0);
                g_popupId = -1;
            }
        }

        exitIndex = Check_exit(m_playerModel->m_pos.v[0], m_playerModel->m_pos.v[2], m_playerModel->m_dir.v[1],
                               LAND_POINT_EXIT);
        if (exitIndex != m_lastExitId)
        {
            m_lastExitId = exitIndex;
            if (exitIndex >= 0)
            {
                strcpy(destination, m_locations[exitIndex].name);
                m_exitPopupActive = 1;
                strcpy(m_selectedName, destination);
                g_popupId = m_api->CreateEntityDefault("wspopup", 0x200, 0);
                m_api->Send_Message(MSG_ENGINE_SET_DATA, g_popupId, 0, "ss", sizeof(g_popupParams), &g_popupParams[0],
                                    strlen("gorod_cff") + 1, "gorod_cff");
                m_path->ResolveKey(g_popupText, m_selectedName);
                m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, g_popupId, 0, "s", strlen(g_popupText) + 1, g_popupText);
                m_api->Send_Message(MSG_WSPOPUP_SET_SCROLL, g_popupId, 0, "lll", 0, 300, 300);
            }
            else
            {
                m_exitPopupActive = 0;
                m_api->Send_Message(MSG_WSPOPUP_CLOSE, g_popupId, 0, 0);
                g_popupId = -1;
            }
        }

        if (m_effectsPending == 1)
        {
            m_effectsPending = 0;
            if (m_createEffects)
            {
                effectState = (LAYER_DATA *)m_renderService->GetLayerData();
                effectState->m_unk_00 = 0;
                effectState->m_lightScale = 0.4f;
                effectState->m_lightColor = CVECTOR(1.0f, 1.0f, 1.0f);
                effectState->m_depthAlphaScale = 0.0f;
                m_renderService->ResetLayerLights();

                m_effectIdA = m_renderService->AddLight();
                if (m_effectIdA >= 0)
                {
                    lightNode = (RENDER_NODE *)m_renderService->GetLight(m_effectIdA);
                    lightNode->kind = 1;
                    SetNodeVector(lightNode->pos, -0.4f, 0.75f, -0.6f);
                    lightNode->m_exponent = 1.0f;
                    lightNode->m_scale = 0.32f;
                    SetNodeVector(lightNode->color, 1.0f, 0.8f, 0.6f);
                }

                m_effectIdB = m_renderService->AddLight();
                if (m_effectIdB >= 0)
                {
                    lightNode = (RENDER_NODE *)m_renderService->GetLight(m_effectIdB);
                    lightNode->kind = 1;
                    SetNodeVector(lightNode->pos, -0.4f, 1.3f, 0.3f);
                    lightNode->m_exponent = 1.0f;
                    lightNode->m_scale = 2.0f;
                    SetNodeVector(lightNode->color, 1.0f, 0.8f, 0.6f);
                }
            }
        }

        m_soundTimer += (int)DeltaTime;
        if (m_msgB.type == PLAYER_LOCATION_TYPE_TAVERN)
        {
            if (m_spawnedCharacterCount - 1 > 1)
            {
                if (!m_soundStarted)
                {
                    m_soundService->PlaySoundByName(m_sound.soundNameL, 0, 1);
                    m_soundStarted = !m_soundStarted;
                }
            }
            else
            {
                if (m_soundTimer > 15000)
                {
                    m_soundService->PlaySoundByName(m_sound.soundNameK, 0, 0);
                    srand((unsigned)GetTickCount());
                    m_soundTimer = rand() % 5000;
                }
            }
        }
        if (m_msgB.type == PLAYER_LOCATION_TYPE_STREET)
        {
            if (m_makeLightActive)
            {
                if (!m_soundStarted)
                {
                    m_soundService->PlaySoundByName(m_sound.soundNameH, 0, 1);
                    m_soundStarted = !m_soundStarted;
                }
                if (m_soundTimer > m_sound.soundIntervalMakeLight)
                {
                    m_soundService->PlaySoundByName(m_sound.soundNameJ, 0, 0);
                    srand((unsigned)GetTickCount());
                    m_soundTimer = rand() % (m_sound.soundIntervalMakeLight / 10);
                }
            }
            else
            {
                if (!m_soundStarted)
                {
                    m_soundService->PlaySoundByName(m_sound.soundNameG, 0, 1);
                    m_soundStarted = !m_soundStarted;
                }
                if (m_soundTimer > m_sound.soundIntervalDefault)
                {
                    m_soundService->PlaySoundByName(m_sound.soundNameI, 0, 0);
                    srand((unsigned)GetTickCount());
                    m_soundTimer = rand() % (m_sound.soundIntervalDefault / 10);
                }
            }
        }
        return 1;
    }
    catch (int errorValue)
    {
        ((LOG *)g_logger)->AppendTrace((void *)errorValue);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcExecute);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcExecute);
        throw;
    }
}

long LAND_SECTOR::Realize(dword delta, long viewportCode)
{
    return 0;
}

long LAND_SECTOR::ProcessMessage(dword iMsg, dword wParam, dword lParam)
{
    try
    {
        IDF recordReader;
        return 1;
    }
    catch (int errorValue)
    {
        ((LOG *)g_logger)->AppendTrace((void *)errorValue);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcProcDword);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcProcDword);
        throw;
    }
}

long LAND_SECTOR::ProcessMessage(LPBYTE pData)
{
    try
    {
        VAPI *trackApi;
        IDF recordReader;
        VAPI *uiApi;
        char musicData[268];
        int capNum;
        long idNode = 0;
        const char *musicString;
        MESSAGE_HEAD msgHeader;
        GAME_ENTITY *modelItem;
        MESSAGE_PAYLOAD_CURSOR messageCursor;
        PLAYER *playerPtr;
        VAPI *popupInterface;
        int shipRec;
        char *keyText;
        GAME_ENTITY *fieldEntity;

        if (!pData)
            return 0;

        messageCursor.SetPosition((dword *)pData);
        msgHeader = ((MESSAGE_CURSOR *)pData)->head;
        messageCursor.SkipWords(4);

        switch ((int)msgHeader.type)
        {
            case MSG_ENGINE_DEACTIVATE_INTERFACE:
            {
                m_renderService->SetGamma(0.2f);
                m_soundStarted = 0;
                m_api->SetupCursor(2, 0);
                modelItem = (GAME_ENTITY *)m_api->GetEntity(m_inputTargetId);
                if (modelItem)
                    ((Entity *)modelItem)->ProcessMessage(WM_KEYDOWN, 0x116, 0);
                if (m_nationIndex < 0)
                    break;
                if (!recordReader.Open("RESOURCE\\WORLDS\\nations.idf"))
                    return -1;
                musicString = recordReader.FindField(m_nationIndex, "town_music");
                if (musicString)
                    sscanf(musicString, "%s", musicData);
                recordReader.Close();
                trackApi = 0;
                trackApi = (VAPI *)m_api->GetCoreInterface(-1);
                if (!trackApi)
                    return 1;
                trackApi->Send_Message(MSG_CORE_SET_STATUS_MESSAGE, 5, 0, "sll", strlen(musicData) + 1, musicData, 10,
                                       700);
                break;
            }
            case MSG_CORE_SPAWN_PLAYER_ENTITY:
            {
                if (!m_locationLoaded)
                    break;
                m_spawnedCharacterCount++;
                playerPtr = (PLAYER *)messageCursor.PeekPointer();
                messageCursor.SkipWords(1);
                idNode = setzombie(idNode, playerPtr);
                modelItem = (GAME_ENTITY *)m_api->GetEntity((dword)idNode);
                if (modelItem)
                    modelItem->m_owner = playerPtr;
                return (dword)idNode;
            }
            case MSG_LAND_SECTOR_GET_TYPE:
                m_entityTypeName = "zombi";
                return (long)m_entityTypeName;
            case MSG_DIALOG_TERMINAL_CLOSE:
                m_api->Send_Message(MSG_CHARACTER_STOP_TALK, m_api->FindEntityByName("man", 0), 0, "l", 1);
                m_api->Send_Message(MSG_CHARACTER_STOP_TALK, m_api->FindEntityByName(m_viewName, 0), 0, "l", 1);
                m_api->Send_Message(MSG_MAN_SET_VISIBLE, m_api->FindEntityByName("man", 0), 0, "l", 0);
                m_realizePaused = 0;
                break;
            case MSG_NAVIGATOR_UPDATE_COMBAT:
                if (m_msgB.name[0] != 0 && m_msgB.name[strlen(m_msgB.name) - 1] == '_')
                {
                    setfantom();
                }
                break;
            case MSG_CORE_SET_PREVIOUS_LOCATION:
                messageCursor.SkipWords(1);
                memcpy(&m_msgA, messageCursor.PeekBytes(), sizeof(m_msgA));
                messageCursor.SkipBytes(sizeof(m_msgA));
                switch (m_msgA.type)
                {
                    case PLAYER_LOCATION_TYPE_STREET:
                        strcpy(m_locationName, "sea");
                        break;
                    case PLAYER_LOCATION_TYPE_TAVERN:
                        strcpy(m_locationName, "tavern");
                        break;
                    case PLAYER_LOCATION_TYPE_STORE:
                        strcpy(m_locationName, "store");
                        break;
                    case PLAYER_LOCATION_TYPE_SHIPYARD:
                        strcpy(m_locationName, "shipyard");
                        break;
                    case PLAYER_LOCATION_TYPE_TOWNHALL:
                        strcpy(m_locationName, "townhall");
                        break;
                    default:
                        strcpy(m_locationName, "sea");
                        m_msgA.type = PLAYER_LOCATION_TYPE_STREET;
                        break;
                }
                break;
            case MSG_ENGINE_SET_PLAYER_CONTEXT:
                playerPtr = m_owner;
                break;
            case MSG_CORE_LOAD_LOCATION:
            {
                m_realizePaused = 0;
                messageCursor.SkipWords(1);
                memcpy(&m_msgB, messageCursor.PeekBytes(), sizeof(m_msgB));
                messageCursor.SkipBytes(sizeof(m_msgB));
                LoadGoodsWeight();
                if (LoadLocatinFile(m_msgB.name))
                    m_locationLoaded = 0;
                else
                    m_locationLoaded = 1;
                unk_5290 = 0;
                if (m_msgB.type != PLAYER_LOCATION_TYPE_STREET)
                {
                    strcpy(m_locationName, "sea");
                    m_msgA.type = PLAYER_LOCATION_TYPE_STREET;
                }
                if (m_msgB.name[0] != 0 && m_msgB.name[strlen(m_msgB.name) - 1] == '_')
                {
                    m_nationIndex = -1;
                }
                break;
            }
            case MSG_LAND_SECTOR_INTERACT:
            {
                if (m_exitPopupActive)
                {
                    if (g_popupId > 0)
                    {
                        m_api->Send_Message(MSG_WSPOPUP_CLOSE, g_popupId, 0, 0);
                        g_popupId = -1;
                    }
                    m_realizePaused = 1;
                    popupInterface = (VAPI *)m_api->GetCoreInterface(-1);
                    if (popupInterface)
                    {
                        memcpy(&m_msgC, &m_msgB, sizeof(m_msgC));
                        if (!_strcmpi(m_selectedName, "tavern"))
                            m_msgC.type = PLAYER_LOCATION_TYPE_TAVERN;
                        if (!_strcmpi(m_selectedName, "store"))
                            m_msgC.type = PLAYER_LOCATION_TYPE_STORE;
                        if (!_strcmpi(m_selectedName, "shipyard"))
                            m_msgC.type = PLAYER_LOCATION_TYPE_SHIPYARD;
                        if (!_strcmpi(m_selectedName, "townhall"))
                            m_msgC.type = PLAYER_LOCATION_TYPE_TOWNHALL;
                        if (!_strcmpi(m_selectedName, "street"))
                            m_msgC.type = PLAYER_LOCATION_TYPE_STREET;
                        if (!_strcmpi(m_selectedName, "sea"))
                        {
                            m_msgC.type = PLAYER_LOCATION_TYPE_SHIP;
                            playerPtr = m_owner;
                            capNum = CalculateVirtualWeight(playerPtr);
                            if (recordReader.Open("RESOURCE\\WORLDS\\ships.idf"))
                            {
                                shipRec = recordReader.FindRecord("filename", playerPtr->m_ship.m_model);
                                if (shipRec >= 0)
                                {
                                    const char *capacityField = recordReader.FindField(shipRec, "capacity");
                                    if (capacityField)
                                    {
                                        sscanf(capacityField, "%d", &m_shipCapacity);
                                    }
                                }
                                if (m_shipCapacity < capNum)
                                {
                                    g_popupId = m_api->CreateEntityDefault("wspopup", 0x200, 0);
                                    m_api->Send_Message(MSG_ENGINE_SET_DATA, g_popupId, 0, "ss", sizeof(g_popupParams),
                                                        &g_popupParams[0], strlen("gorod_cff") + 1, "gorod_cff");
                                    keyText = m_path->GetKey("town_overload1");
                                    m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, g_popupId, 0, "s",
                                                        strlen(keyText) + 1, keyText);
                                    keyText = m_path->GetKey("town_overload2");
                                    m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, g_popupId, 0, "s",
                                                        strlen(keyText) + 1, keyText);
                                    m_api->Send_Message(MSG_WSPOPUP_SET_SCROLL, g_popupId, 0, "lll", 0, 300, 300);
                                    recordReader.Close();
                                    m_realizePaused = 0;
                                    break;
                                }
                            }
                        }
                        m_api->Send_Message(MSG_MAN_ROTATE_TO_ANGLE, m_api->FindEntityByName("man", 0), 0, "l", 0);
                    }
                }
                if (m_targetEntityId > 0)
                {
                    uiApi = (VAPI *)m_api->GetCoreInterface(-1);
                    if (uiApi)
                    {
                        fieldEntity = (GAME_ENTITY *)m_api->GetEntity(m_targetEntityId);
                        if (fieldEntity)
                            uiApi->Send_Message(MSG_CORE_OPEN_DIALOG_TERMINAL, 5, (dword)fieldEntity->m_owner, 0);
                        m_api->Send_Message(MSG_CAM_TWN_FOLLOW_TARGET, m_api->FindEntityByName(m_viewName, 0), 0, "l",
                                            m_targetEntityId);
                        m_api->Send_Message(MSG_CHARACTER_START_TALK, m_api->FindEntityByName("man", 0), 0, "l", 1);
                    }
                }
                break;
            }
            case MSG_LAND_SECTOR_ACTION_FINISHED:
            {
                if (m_msgC.type == PLAYER_LOCATION_TYPE_SHIP)
                {
                    if (m_msgC.name[0] != 0 && m_msgC.name[strlen(m_msgC.name) - 1] == '_')
                    {
                        m_msgC.name[strlen(m_msgC.name) - 1] = 0;
                    }
                }
                uiApi = (VAPI *)m_api->GetCoreInterface(-1);
                uiApi->Send_Message(MSG_CORE_SET_LOCATION, 5, 0, "s", sizeof(m_msgC), m_msgC.name);
                uiApi->Send_Message(MSG_CORE_ACTIVATE_INTERFACE, 5, 0, 0);
                break;
            }
            default:
                break;
        }
        return 0;
    }
    catch (int errorValue)
    {
        ((LOG *)g_logger)->AppendTrace((void *)errorValue);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcProcDword2);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcProcDword2);
        throw;
    }
}
