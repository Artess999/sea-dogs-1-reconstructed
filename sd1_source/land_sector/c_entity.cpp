#include <windows.h>
#include "game_data.h"
#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "LAND_SECTOR.h"

__declspec(dllexport) Entity *CreateEntity(char *)
{
    return new LAND_SECTOR;
}

LAND_SECTOR::~LAND_SECTOR()
{
    if (m_path)
        delete m_path;
    if (m_alphaBlenderId > 0)
        m_api->DeleteEntity(m_alphaBlenderId);
    if (m_effectIdA >= 0)
        m_renderService->RemoveLight(m_effectIdA);
    if (m_effectIdB >= 0)
        m_renderService->RemoveLight(m_effectIdB);
}

dword LAND_SECTOR::Init(void *_API)
{
    g_logger = (void *)((VAPI *)_API)->GetLog();
    try
    {
        m_api = (VAPI *)_API;
        if (!_API)
            return 0;

        m_api2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);
        if (!m_api2d)
            return 0;

        m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
        if (!m_renderService)
            return 0;
        m_renderService->SetGamma(0.2f);

        m_api->UnknownStub54(m_api->GetLayerId(), 1);
        m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
        if (!m_soundService)
            return 0;

        m_api->SetWatcher(1, m_id, 0);
        m_flags = 1;

        m_alphaBlenderId = m_api->CreateEntityDefault(g_strAlphaBlender, 45, 0);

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

        GAME_INFO *info = (GAME_INFO *)m_api->GetGameConfig();
        if (!info)
            return 0;

        m_path = new LAND_SECTOR_PATH(g_pathFile, g_pathSubdir, info->m_language);
        if (!m_path)
            return 0;
        return 1;
    }
    catch (int e)
    {
        int err = e;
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

static void SetVector(CVECTOR &dst, float x, float y, float z)
{
    CVECTOR value;
    value.z = z;
    value.y = y;
    value.x = x;
    dst = value;
}

static void SetNodeVector(CVECTOR &dst, float x, float y, float z)
{
    CVECTOR value;
    value.x = x;
    value.y = y;
    value.z = z;
    dst = value;
}

dword LAND_SECTOR::Execute(dword DeltaTime)
{
    try
    {
        RENDER_NODE_UNION *lightNode;
        LAND_EFFECT_STATE *effectState;
        GAME_ENTITY_VIEW *scanModel;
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

        m_targetEntityId = -1;
        scanId = m_api->FindEntityByName(g_strZombi_2, 0);
        scanModel = (GAME_ENTITY_VIEW *)m_api->GetEntity(scanId);
        while (scanId != 0xFFFFFFFF)
        {
            if ((float)sqrt((m_playerModel->m_position[2] - scanModel->m_position[2])
                                * (m_playerModel->m_position[2] - scanModel->m_position[2])
                            + (m_playerModel->m_position[0] - scanModel->m_position[0])
                                  * (m_playerModel->m_position[0] - scanModel->m_position[0]))
                < 0.6)
            {
                xDelta = scanModel->m_position[0] - m_playerModel->m_position[0];
                zDelta = scanModel->m_position[2] - m_playerModel->m_position[2];
                rotX = xDelta * cos(m_playerModel->m_rotation[1]) - zDelta * sin(m_playerModel->m_rotation[1]);
                rotZ = xDelta * sin(m_playerModel->m_rotation[1]) + zDelta * cos(m_playerModel->m_rotation[1]);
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
            scanModel = (GAME_ENTITY_VIEW *)m_api->GetEntity(scanId);
        }

        if (m_targetEntityId < 0)
        {
            m_targetEntityId =
                Check_dlg(m_playerModel->m_position[0], m_playerModel->m_position[2], m_playerModel->m_rotation[1]);
        }

        if (m_displayedTargetId != m_targetEntityId && m_targetEntityId > 0)
        {
            m_displayedTargetId = m_targetEntityId;
            g_popupId = m_api->CreateEntityDefault(g_strWspopup, 0x200, 0);
            m_api->Send_Message(14, g_popupId, 0, g_strSs, 16, &g_popupParams[0], strlen(g_strGorodCff_2) + 1,
                                g_strGorodCff);
            m_api->Send_Message(0x238C, m_targetEntityId, 0, g_strL, m_api->FindEntityByName(g_strMan, 0));
            location = 0;
            while (location < m_locationCount && m_targetEntityId != m_locations[location].entityId)
                ++location;
            strcpy(m_selectedName, m_locations[location].player->m_profile.m_title);
            wsprintfA(g_popupText, g_strFormatStr, m_selectedName);
            m_api->Send_Message(13, g_popupId, 0, g_strS, strlen(g_popupText) + 1, g_popupText);
            m_api->Send_Message(0x24, g_popupId, 0, g_strLll, 0, 300, 300);
        }

        if (m_targetEntityId < 0 && g_popupId > 0)
        {
            m_api->Send_Message(0x2397, m_displayedTargetId, 0, g_strL_2, 1);
            m_displayedTargetId = -1;
            if (!m_exitPopupActive)
            {
                m_api->Send_Message(12, g_popupId, 0, 0);
                g_popupId = -1;
            }
        }

        exitIndex =
            Check_exit(m_playerModel->m_position[0], m_playerModel->m_position[2], m_playerModel->m_rotation[1], 1);
        if (exitIndex != m_lastExitId)
        {
            m_lastExitId = exitIndex;
            if (exitIndex >= 0)
            {
                strcpy(destination, m_locations[exitIndex].name);
                m_exitPopupActive = 1;
                strcpy(m_selectedName, destination);
                g_popupId = m_api->CreateEntityDefault(g_strWspopup_2, 0x200, 0);
                m_api->Send_Message(14, g_popupId, 0, g_strSs_2, 16, &g_popupParams[0], strlen(g_strGorodCff_4) + 1,
                                    g_strGorodCff_3);
                m_path->GetKey(g_popupText, m_selectedName);
                m_api->Send_Message(13, g_popupId, 0, g_strS_2, strlen(g_popupText) + 1, g_popupText);
                m_api->Send_Message(0x24, g_popupId, 0, g_strLll_2, 0, 300, 300);
            }
            else
            {
                m_exitPopupActive = 0;
                m_api->Send_Message(12, g_popupId, 0, 0);
                g_popupId = -1;
            }
        }

        if (m_effectsPending == 1)
        {
            m_effectsPending = 0;
            if (m_createEffects)
            {
                effectState = (LAND_EFFECT_STATE *)m_renderService->GetLayerData();
                effectState->unk_00 = 0;
                effectState->unk_0C = 0.4f;
                SetVector(effectState->m_scale, 1.0f, 1.0f, 1.0f);
                effectState->unk_08 = 0;
                m_renderService->ResetLayerLights();

                m_effectIdA = m_renderService->AddLight();
                if (m_effectIdA >= 0)
                {
                    lightNode = (RENDER_NODE_UNION *)m_renderService->GetLight(m_effectIdA);
                    lightNode->m_kind = 1;
                    SetNodeVector(lightNode->pos, -0.4f, 0.75f, -0.6f);
                    lightNode->m_exponent = 1.0f;
                    lightNode->m_scale = 0.32f;
                    SetNodeVector(lightNode->colour, 1.0f, 0.8f, 0.6f);
                }

                m_effectIdB = m_renderService->AddLight();
                if (m_effectIdB >= 0)
                {
                    lightNode = (RENDER_NODE_UNION *)m_renderService->GetLight(m_effectIdB);
                    lightNode->m_kind = 1;
                    SetNodeVector(lightNode->pos, -0.4f, 1.3f, 0.3f);
                    lightNode->m_exponent = 1.0f;
                    lightNode->m_scale = 2.0f;
                    SetNodeVector(lightNode->colour, 1.0f, 0.8f, 0.6f);
                }
            }
        }

        m_soundTimer += (int)DeltaTime;
        if (m_msgB.type == 3)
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
        if (m_msgB.type == 2)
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
    catch (int e)
    {
        ((LOG *)g_logger)->AppendTrace((void *)e);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcExecute);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcExecute);
        throw;
    }
}

long LAND_SECTOR::Realize(dword, long)
{
    return 0;
}

dword LAND_SECTOR::ProcessMessage(dword iMsg, dword wParam, dword lParam)
{
    try
    {
        LAND_SECTOR_IDF recordReader;
        return 1;
    }
    catch (int e)
    {
        ((LOG *)g_logger)->AppendTrace((void *)e);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcProcDword);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcProcDword);
        throw;
    }
}

union LAND_PAYLOAD_CURSOR
{
    dword *words;
    char *bytes;
};

dword LAND_SECTOR::ProcessMessage(LPBYTE pData)
{
    try
    {
        VAPI *trackApi;
        LAND_SECTOR_IDF recordReader;
        VAPI *uiApi;
        char musicData[268];
        int capNum;
        long idNode;
        const char *musicString;
        MESSAGE_HEAD msgHeader;
        GAME_ENTITY_VIEW *modelItem;
        LAND_PAYLOAD_CURSOR messageCursor;
        PLAYER *playerPtr;
        VAPI *popupInterface;
        int shipRec;
        char *keyText;
        GAME_ENTITY_VIEW *fieldEntity;

        if (!pData)
            return 0;

        messageCursor.words = (dword *)pData;
        msgHeader = *(MESSAGE_HEAD *)messageCursor.words;
        messageCursor.words += 4;

        switch ((int)msgHeader.type)
        {
            case 23:
            {
                m_renderService->SetGamma(0.2f);
                m_soundStarted = 0;
                m_api->SetupCursor(2, 0);
                modelItem = (GAME_ENTITY_VIEW *)m_api->GetEntity(unk_5198);
                if (modelItem)
                    modelItem->ProcessMessage(WM_KEYDOWN, 0x116, 0);
                if (m_nationIndex < 0)
                    break;
                if (!recordReader.Open(g_strResourceWorldsNationsIdf))
                    return 0xFFFFFFFF;
                musicString = recordReader.FindField(m_nationIndex, g_strTownMusic);
                if (musicString)
                    sscanf(musicString, g_strFormatStr_2, musicData);
                recordReader.Close();
                trackApi = 0;
                trackApi = (VAPI *)m_api->GetCoreInterface(0xFFFFFFFF);
                if (!trackApi)
                    return 1;
                trackApi->Send_Message(517, 5, 0, g_strSll, strlen(musicData) + 1, musicData, 10, 700);
                break;
            }
            case 2001:
            {
                if (!m_locationLoaded)
                    break;
                m_spawnedCharacterCount++;
                playerPtr = (PLAYER *)(*messageCursor.words++);
                idNode = setzombie(idNode, playerPtr);
                modelItem = (GAME_ENTITY_VIEW *)m_api->GetEntity((dword)idNode);
                if (modelItem)
                    modelItem->m_owner = playerPtr;
                return (dword)idNode;
            }
            case 19:
                unk_5188 = (dword)g_strZombi;
                return (dword)g_strZombi;
            case 2010:
                m_api->Send_Message(0x2397, m_api->FindEntityByName(g_strMan_4, 0), 0, g_strL_6, 1);
                m_api->Send_Message(0x2397, m_api->FindEntityByName(m_viewName, 0), 0, g_strL_7, 1);
                m_api->Send_Message(0x77F, m_api->FindEntityByName(g_strMan_5, 0), 0, g_strL_8, 0);
                m_realizePaused = 0;
                break;
            case 2004:
                if (m_msgB.name[strlen(m_msgB.name) - 1] == '_')
                    setfantom();
                break;
            case 2009:
                messageCursor.words += 1;
                memcpy(&m_msgA, messageCursor.bytes, sizeof(m_msgA));
                messageCursor.bytes += sizeof(m_msgA);
                switch (m_msgA.type)
                {
                    case 2:
                        strcpy(m_locationName, g_strSea_2);
                        break;
                    case 3:
                        strcpy(m_locationName, g_strTavern_2);
                        break;
                    case 4:
                        strcpy(m_locationName, g_strStore_2);
                        break;
                    case 5:
                        strcpy(m_locationName, g_strShipyard_2);
                        break;
                    case 6:
                        strcpy(m_locationName, g_strTownhall_2);
                        break;
                    default:
                        strcpy(m_locationName, g_strSea_3);
                        m_msgA.type = 2;
                        break;
                }
                break;
            case 3005:
                playerPtr = m_player;
                break;
            case 3000:
            {
                m_realizePaused = 0;
                messageCursor.words += 1;
                memcpy(&m_msgB, messageCursor.bytes, sizeof(m_msgB));
                messageCursor.bytes += sizeof(m_msgB);
                LoadGoodsWeight();
                if (LoadLocatinFile(m_msgB.name))
                    m_locationLoaded = 0;
                else
                    m_locationLoaded = 1;
                unk_5290 = 0;
                if (m_msgB.type != 2)
                {
                    strcpy(m_locationName, g_strSea_4);
                    m_msgA.type = 2;
                }
                if (m_msgB.name[strlen(m_msgB.name) - 1] == '_')
                    m_nationIndex = -1;
                break;
            }
            case 2944:
            {
                if (m_exitPopupActive)
                {
                    if (g_popupId > 0)
                    {
                        m_api->Send_Message(12, g_popupId, 0, 0);
                        g_popupId = -1;
                    }
                    m_realizePaused = 1;
                    popupInterface = (VAPI *)m_api->GetCoreInterface(0xFFFFFFFF);
                    if (popupInterface)
                    {
                        memcpy(&m_msgC, &m_msgB, sizeof(m_msgC));
                        if (!_strcmpi(m_selectedName, g_strTavern))
                            m_msgC.type = 3;
                        if (!_strcmpi(m_selectedName, g_strStore))
                            m_msgC.type = 4;
                        if (!_strcmpi(m_selectedName, g_strShipyard))
                            m_msgC.type = 5;
                        if (!_strcmpi(m_selectedName, g_strTownhall))
                            m_msgC.type = 6;
                        if (!_strcmpi(m_selectedName, g_strStreet))
                            m_msgC.type = 2;
                        if (!_strcmpi(m_selectedName, g_strSea))
                        {
                            m_msgC.type = 1;
                            playerPtr = m_player;
                            capNum = CalculateVirtualWeight(playerPtr);
                            if (recordReader.Open(g_strResourceWorldsShipsIdf))
                            {
                                shipRec = recordReader.FindRecord(g_strFilename, playerPtr->m_ship.m_model);
                                if (shipRec >= 0)
                                {
                                    sscanf(recordReader.FindField(shipRec, g_strCapacity), g_strFormatInt,
                                           &m_shipCapacity);
                                }
                                if (m_shipCapacity < capNum)
                                {
                                    g_popupId = m_api->CreateEntityDefault(g_strWspopup_3, 0x200, 0);
                                    m_api->Send_Message(14, g_popupId, 0, g_strSs_3, 16, &g_popupParams[0],
                                                        strlen(g_strGorodCff_6) + 1, g_strGorodCff_5);
                                    keyText = m_path->GetKey(g_strTownOverload1);
                                    m_api->Send_Message(13, g_popupId, 0, g_strS_4, strlen(keyText) + 1, keyText);
                                    keyText = m_path->GetKey(g_strTownOverload2);
                                    m_api->Send_Message(13, g_popupId, 0, g_strS_5, strlen(keyText) + 1, keyText);
                                    m_api->Send_Message(0x24, g_popupId, 0, g_strLll_3, 0, 300, 300);
                                    recordReader.Close();
                                    m_realizePaused = 0;
                                    break;
                                }
                            }
                        }
                        m_api->Send_Message(0x23FB, m_api->FindEntityByName(g_strMan_2, 0), 0, g_strL_3, 0);
                    }
                }
                if (m_targetEntityId > 0)
                {
                    uiApi = (VAPI *)m_api->GetCoreInterface(0xFFFFFFFF);
                    if (uiApi)
                    {
                        fieldEntity = (GAME_ENTITY_VIEW *)m_api->GetEntity(m_targetEntityId);
                        if (fieldEntity)
                            uiApi->Send_Message(0xBC1, 5, (dword)fieldEntity->m_owner, 0);
                        m_api->Send_Message(0x238C, m_api->FindEntityByName(m_viewName, 0), 0, g_strL_4,
                                            m_targetEntityId);
                        m_api->Send_Message(0x238C, m_api->FindEntityByName(g_strMan_3, 0), 0, g_strL_5, 1);
                    }
                }
                break;
            }
            case 9211:
            {
                if (m_msgC.type == 1)
                {
                    if (m_msgC.name[strlen(m_msgC.name) - 1] == '_')
                        m_msgC.name[strlen(m_msgC.name) - 1] = 0;
                }
                uiApi = (VAPI *)m_api->GetCoreInterface(0xFFFFFFFF);
                uiApi->Send_Message(8000, 5, 0, g_strS_3, 72, m_msgC.name);
                uiApi->Send_Message(3010, 5, 0, 0);
                break;
            }
            default:
                break;
        }
        return 0;
    }
    catch (int e)
    {
        ((LOG *)g_logger)->AppendTrace((void *)e);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcProcDword2);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcProcDword2);
        throw;
    }
}
