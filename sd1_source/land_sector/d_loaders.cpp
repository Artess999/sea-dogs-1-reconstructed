#include <windows.h>
#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "LAND_SECTOR.h"

int LAND_SECTOR::Check_dlg(float x, float z, float yaw)
{
    try
    {
        int loopIndex = 0;
        float xDelta;
        float zDelta;
        float rotX;
        float rotZ;
        for (; loopIndex < m_locationCount; ++loopIndex)
        {
            if ((m_locations[loopIndex].type == 5 || m_locations[loopIndex].type == 6
                 || m_locations[loopIndex].type == 7)
                && m_locations[loopIndex].entityId > 0 && x > m_locations[loopIndex].minX
                && m_locations[loopIndex].minX + m_locations[loopIndex].sizeX > x && z > m_locations[loopIndex].minZ
                && m_locations[loopIndex].minZ + m_locations[loopIndex].sizeZ > z)
            {
                m_targetX = m_locations[loopIndex].x;
                m_targetY = 0.4f;
                m_targetZ = m_locations[loopIndex].z;
                xDelta = m_targetX - x;
                zDelta = m_targetZ - z;
                rotX = xDelta * cos(yaw) - zDelta * sin(yaw);
                rotZ = xDelta * sin(yaw) + zDelta * cos(yaw);
                xDelta = rotX;
                zDelta = rotZ;
                if (rotZ > 0.0f && fabs(rotX) < 0.256f)
                    return m_locations[loopIndex].entityId;
            }
        }
        return -1;
    }
    catch (int e)
    {
        ((LOG *)g_logger)->AppendTrace((void *)e);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcCheckDlg);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcCheckDlg);
        throw;
    }
}

int LAND_SECTOR::Check_exit(float x, float z, float yaw, int mode)
{
    try
    {
        int loopIndex = 0;
        float xDelta;
        float zDelta;
        float rotX;
        float rotZ;
        while (loopIndex < m_locationCount)
        {
            if (m_locations[loopIndex].type == mode && x > m_locations[loopIndex].minX
                && m_locations[loopIndex].sizeX + m_locations[loopIndex].minX > x && z > m_locations[loopIndex].minZ
                && m_locations[loopIndex].sizeZ + m_locations[loopIndex].minZ > z)
            {
                m_api->Send_Message(0x23E7, m_api->FindEntityByName(g_strMan_6, 0), 0, 0);
                m_targetX = m_locations[loopIndex].sizeX * 0.5f + m_locations[loopIndex].minX;
                m_targetY = 0.4f;
                m_targetZ = m_locations[loopIndex].sizeZ * 0.5f + m_locations[loopIndex].minZ;
                m_exitAngle = m_locations[loopIndex].angle;
                xDelta = m_targetX - x;
                zDelta = m_targetZ - z;
                rotX = xDelta * cos(yaw) - zDelta * sin(yaw);
                rotZ = xDelta * sin(yaw) + zDelta * cos(yaw);
                xDelta = rotX;
                zDelta = rotZ;
                if (rotZ > 0.0f)
                {
                    if (fabs(rotX) < 0.27f)
                        return loopIndex;
                    return -1;
                }
            }
            ++loopIndex;
        }
        return -1;
    }
    catch (int e)
    {
        ((LOG *)g_logger)->AppendTrace((void *)e);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcCheckExit);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcCheckExit);
        throw;
    }
}

void LAND_SECTOR::setfantom()
{
    try
    {
        int remaining = 3;
        if (m_msgB.type != 2 || m_spawnedCharacterCount - 1 > 6)
            return;
        {
            dword entityId;
            for (int locationIndex = 0; locationIndex < m_locationCount; ++locationIndex)
            {
                if (m_locations[locationIndex].type == 3 && m_locations[locationIndex].entityId == 0)
                {
                    entityId = m_api->CreateEntityDefault(g_strTwnFontoms, 5, 0);
                    if ((int)entityId < 0)
                        return;
                    m_api->Send_Message(2025, entityId, 0, g_strLfff, m_activeModelId, m_locations[locationIndex].x,
                                        0.0f, m_locations[locationIndex].z);
                    m_locations[locationIndex].entityId = (int)entityId;
                    --remaining;
                }
                if (!remaining)
                    return;
            }
        }
    }
    catch (int e)
    {
        ((LOG *)g_logger)->AppendTrace((void *)e);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcSetFantom);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcSetFantom);
        throw;
    }
}

int LAND_SECTOR::setzombie(long entityIdArg, LAND_PLAYER *player)
{
    try
    {
        char modelName[92];
        int locationIndex;
        int secondIndex;
        int entityClass = CheckModelType(player->m_modelName);
        int entityId = -1;
        int spawnFlag = 1;

        if (player->m_isPlayer == 1)
        {
            locationIndex = 0;
            for (; locationIndex < m_locationCount; ++locationIndex)
            {
                if (m_locations[locationIndex].type == 4
                    && strcmp(m_locations[locationIndex].name, m_locationName) == 0)
                    break;
            }
            if (locationIndex >= m_locationCount)
            {
                strcpy(m_locationName, g_strSea_5);
                m_msgA.type = 2;
            }
        }

        if (player->m_isPlayer == 1)
        {
            locationIndex = 0;
            for (; locationIndex < m_locationCount; ++locationIndex)
            {
                if (m_locations[locationIndex].type == 4
                    && strcmp(m_locations[locationIndex].name, m_locationName) == 0)
                {
                    strcpy(modelName, player->m_modelName);
                    if (_strcmpi(m_locationTypeName, g_strCave) == 0)
                        strcpy(modelName, g_strCharactersHeroFkCff);
                    spawnFlag = 0;
                    entityId = (int)m_api->CreateEntityDefault(g_strMan_7, 4, 0);
                    m_api->Send_Message(2025, (dword)entityId, 0, g_strSslffffl, strlen(modelName) + 1, modelName,
                                        strlen(m_locationTypeName) + 1, m_locationTypeName, m_activeModelId,
                                        m_locations[locationIndex].x, 0.0f, m_locations[locationIndex].z,
                                        m_locations[locationIndex].angle, 0);
                    m_playerModel = (GAME_ENTITY_VIEW *)m_api->GetEntity((dword)entityId);
                    m_playerSpawned = 1;
                    return entityId;
                }
            }
        }

        locationIndex = 0;
        while (locationIndex < m_locationCount)
        {
            if (m_locations[locationIndex].type == entityClass && m_locations[locationIndex].player == 0)
            {
                switch (entityClass)
                {
                    case 5:
                    case 6:
                    case 7:
                        entityId = (int)m_api->CreateEntityDefault(g_strDrunkard, 4, 0);
                        m_locations[locationIndex].entityId = entityId;
                        m_api->Send_Message(2025, (dword)entityId, 0, g_strSlffff, strlen(player->m_modelName) + 1,
                                            player->m_modelName, (dword)entityId, m_locations[locationIndex].x,
                                            m_locations[locationIndex].y, m_locations[locationIndex].z,
                                            m_locations[locationIndex].angle);
                        m_locations[locationIndex].player = player;
                        return entityId;
                    case 11:
                    case 12:
                        spawnFlag = 0;
                        strcpy(modelName, player->m_modelName);
                        entityId = (int)m_api->CreateEntityDefault(g_strZombi_3, 4, 0);
                        m_api->Send_Message(2025, (dword)entityId, 0, g_strSslffffll, strlen(modelName) + 1, modelName,
                                            strlen(m_locationTypeName) + 1, m_locationTypeName, m_activeModelId,
                                            m_locations[locationIndex].x, 0.0f, m_locations[locationIndex].z,
                                            m_locations[locationIndex].angle, 0, entityClass);
                        m_locations[locationIndex].player = player;
                        m_locations[locationIndex].entityId = entityId;
                        return entityId;
                    case 2:
                        spawnFlag = 0;
                    case 3:
                        if (m_msgB.type == 6)
                            spawnFlag = 0;
                        if (m_msgB.type == 3)
                            spawnFlag = 0;
                        strcpy(modelName, player->m_modelName);
                        entityId = (int)m_api->CreateEntityDefault(g_strZombi_4, 4, 0);
                        m_api->Send_Message(2025, (dword)entityId, 0, g_strSslffffl_2, strlen(modelName) + 1, modelName,
                                            strlen(m_locationTypeName) + 1, m_locationTypeName, m_activeModelId,
                                            m_locations[locationIndex].x, 0.0f, m_locations[locationIndex].z,
                                            m_locations[locationIndex].angle, spawnFlag, entityClass);
                        m_locations[locationIndex].player = player;
                        m_locations[locationIndex].entityId = entityId;
                        secondIndex = 0;
                        while (secondIndex < m_locationCount)
                        {
                            if (m_locations[secondIndex].type == 3)
                            {
                                m_api->Send_Message(0x2381, (dword)entityId, 0, g_strFf, m_locations[secondIndex].x,
                                                    m_locations[secondIndex].z);
                            }
                            ++secondIndex;
                        }
                        return entityId;
                    default:
                        break;
                }
            }
            ++locationIndex;
        }
        return entityId;
    }
    catch (int e)
    {
        ((LOG *)g_logger)->AppendTrace((void *)e);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcSetZombie);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcSetZombie);
        throw;
    }
}

int LAND_SECTOR::LoadLocation()
{
    try
    {
        unk_53E0 = 0;
        m_api->GetScreenSize(&m_screenW);

        memset(&m_rect, 0, sizeof(m_rect));
        m_rect.right = m_screenW;
        m_rect.bottom = m_screenH;
        m_rect.top = 0;

        m_view.mode = 13;
        m_view.rect = m_rect;
        m_view.scale = 1.2f;
        m_view.handle = m_api->CreateEntityDefault(m_viewName, 0x200, 0);
        m_view.flag = -1;
        m_api->AddCamera(&m_view);

        SERVICE *renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
        m_primaryModelId = m_api->CreateEntityDefault(g_strModel, 2, 0);
        GAME_ENTITY_VIEW *locationModel = (GAME_ENTITY_VIEW *)m_api->GetEntity(m_primaryModelId);
        if (locationModel)
        {
            locationModel->m_handle = m_api->LoadResourceByName(1, m_primaryModelName);
            if (m_alphaBlenderId >= 0)
            {
                ALPHABLENDER_ITEM_API *alphaBlender =
                    (ALPHABLENDER_ITEM_API *)m_api->Send_Message(0x10001, m_alphaBlenderId, 0, g_strL_9, 0);
                alphaBlender->Load((dword)locationModel->m_handle);
                if (alphaBlender->GetCount())
                    alphaBlender->SetMatrix((ALPHABLENDER_MATRIX *)&locationModel->m_matrix[0]);
            }
            locationModel->m_flags |= 0x40A;
            locationModel->m_radius = renderService->GetBounds(DwordBitsToFloat((dword)locationModel->m_handle),
                                                               PointerBitsToFloat(&locationModel->m_boundsB[0]),
                                                               PointerBitsToFloat(&locationModel->m_boundsA[0]));
            memset(locationModel->unk_128, 0, sizeof(locationModel->unk_128));
            locationModel->m_position[0] = 0.0f;
            locationModel->m_position[2] = 0.0f;
            locationModel->m_position[1] = -0.03f;
            locationModel->m_rotation[1] = 0.0f;

            m_makeLightActive = 0;
            GAME_ENTITY_VIEW *coordinatorModel =
                (GAME_ENTITY_VIEW *)m_api->GetEntity(m_api->FindEntityByName(g_strCoordinator, 0));
            if (coordinatorModel)
            {
                int playerHour = m_player->m_hour;
                if (m_msgB.type == 2 && (playerHour > 20 || playerHour < 5))
                {
                    m_makeLightActive = 1;
                    dword makeLightId = m_api->CreateEntityDefault(g_strMakeLight, 4, 0);
                    m_api->Send_Command(14, makeLightId, 0, g_strL_10, locationModel->m_handle);
                }
            }
        }

        int locationScanIndex = 0;
        while (locationScanIndex < m_locationCount)
        {
            if (m_locations[locationScanIndex].type == 8 && m_locations[locationScanIndex].player == 0)
            {
                dword fireEntityId = m_api->CreateEntityDefault(g_strFire1, 4, 0);
                m_api->Send_Command(14, fireEntityId, 0, g_strFfffffl, m_locations[locationScanIndex].minX,
                                    m_locations[locationScanIndex].minY, m_locations[locationScanIndex].minZ,
                                    m_locations[locationScanIndex].sizeX, 0.8f,
                                    m_locations[locationScanIndex].angle * -1.0f, locationModel->m_id);
                break;
            }
            ++locationScanIndex;
        }

        if (strcmp(m_secondaryModelName, "null") != 0)
        {
            m_activeModelId = m_api->CreateEntityDefault(g_strModel_2, 2, 0);
            m_secondaryModel = (GAME_ENTITY_VIEW *)m_api->GetEntity(m_activeModelId);
            if (m_secondaryModel)
            {
                m_secondaryModel->m_handle = m_api->LoadResourceByName(1, m_secondaryModelName);
                m_secondaryModel->m_flags |= 0x100A;
                m_secondaryModel->m_radius =
                    renderService->GetBounds(DwordBitsToFloat((dword)m_secondaryModel->m_handle),
                                             PointerBitsToFloat(&m_secondaryModel->m_boundsB[0]),
                                             PointerBitsToFloat(&m_secondaryModel->m_boundsA[0]));
                memset(m_secondaryModel->unk_128, 0, sizeof(m_secondaryModel->unk_128));
                m_secondaryModel->m_position[0] = 0.0f;
                m_secondaryModel->m_position[2] = 0.0f;
                m_secondaryModel->m_position[1] = -0.03f;
                m_secondaryModel->m_rotation[1] = 0.0f;
            }
        }
        else
        {
            m_activeModelId = m_primaryModelId;
        }

        m_api->Send_Message(0x11CA, m_view.handle, 0, g_strL_11, m_activeModelId);
        return 1;
    }
    catch (int e)
    {
        ((LOG *)g_logger)->AppendTrace((void *)e);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcLoadLocation);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcLoadLocation);
        throw;
    }
}

void LAND_SECTOR::loadpoint(FILE *file, int locationIndex)
{
    try
    {
        char token[72];
        fscanf(file, g_strFormatStr_3, token);
        m_locations[locationIndex].type = atoi(token);
        switch (m_locations[locationIndex].type)
        {
            case 2:
                ++m_type2LocationCount;
                break;
            case 5:
            case 6:
            case 7:
                ++m_type5to7LocationCount;
                break;
            case 3:
            case 9:
            case 10:
                m_locations[locationIndex].type = 3;
                ++m_type3LocationCount;
                break;
            default:
                break;
        }
        m_locations[locationIndex].entityId = 0;
        m_locations[locationIndex].player = 0;
        fscanf(file, g_strFormatStr_4, token);
        m_locations[locationIndex].x = (float)atof(token);
        fscanf(file, g_strFormatStr_5, token);
        m_locations[locationIndex].y = (float)atof(token);
        fscanf(file, g_strFormatStr_6, token);
        m_locations[locationIndex].z = (float)atof(token);
        fscanf(file, g_strFormatStr_7, token);
        m_locations[locationIndex].angle = (float)atof(token);
        fscanf(file, g_strFormatStr_8, token);
        m_locations[locationIndex].minX = (float)atof(token);
        fscanf(file, g_strFormatStr_9, token);
        m_locations[locationIndex].minY = (float)atof(token);
        fscanf(file, g_strFormatStr_10, token);
        m_locations[locationIndex].minZ = (float)atof(token);
        fscanf(file, g_strFormatStr_11, token);
        m_locations[locationIndex].sizeX = (float)(atof(token) + 0.07f);
        fscanf(file, g_strFormatStr_12, token);
        m_locations[locationIndex].sizeY = (float)(atof(token) + 0.07f);
        fscanf(file, g_strFormatStr_13, token);
        m_locations[locationIndex].sizeZ = (float)(atof(token) + 0.07f);
        fscanf(file, g_strFormatStr_14, m_locations[locationIndex].name);
    }
    catch (int e)
    {
        ((LOG *)g_logger)->AppendTrace((void *)e);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcLoadPoint);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcLoadPoint);
        throw;
    }
}

int LAND_SECTOR::LoadLocatinFile(char *)
{
    try
    {
        LAND_SECTOR_IDF idfInfo;
        m_type2LocationCount = 0;
        m_type5to7LocationCount = 0;
        m_type3LocationCount = 0;
        m_createEffects = 0;
        if (!idfInfo.Open(g_strResourceWorldsIslandsXIdf))
            return 1;

        int lookupRow = 0;
        while (strcmp(m_msgB.name, idfInfo.FindField(lookupRow, g_strName)) != 0)
        {
            if (++lookupRow >= idfInfo.m_recordCount)
                return 1;
        }
        if (strlen(idfInfo.FindField(lookupRow, g_strTown_3)) <= 1)
            return 1;

        char templateBuf[256];
        char nation[368];
        char fileNameBuf[336];
        float playerEra;
        sscanf(idfInfo.FindField(lookupRow, g_strTown_4), g_strFormatStr_15, templateBuf);
        strcpy(nation, idfInfo.FindField(lookupRow, g_strNation));
        m_nationIndex = atoi(nation);
        idfInfo.Close();
        if (m_msgB.name[strlen(m_msgB.name) - 1] == '_')
            m_nationIndex = -1;

        strcpy(fileNameBuf, g_strResourceWorldsLocations);
        strcat(fileNameBuf, templateBuf);
        strcat(fileNameBuf, ".loc");
        FILE *dataFile = fopen(fileNameBuf, g_strReadMode);
        fscanf(dataFile, g_strFormatStr_16, m_primaryModelName);
        fscanf(dataFile, g_strFormatStr_17, m_secondaryModelName);
        fscanf(dataFile, g_strFormatStr_18, m_viewName);
        fscanf(dataFile, g_strFormatStr_19, m_locationTypeName);
        fscanf(dataFile, g_strFormatStr_20, m_tavernTemplate);
        fscanf(dataFile, g_strFormatStr_21, m_storeTemplate);
        fscanf(dataFile, g_strFormatStr_22, m_shipyardTemplate);
        fscanf(dataFile, g_strFormatStr_23, m_townhallTemplate);
        fclose(dataFile);

        switch (m_msgB.type)
        {
            case 3:
                strcpy(templateBuf, m_tavernTemplate);
                break;
            case 4:
                m_createEffects = 1;
                strcpy(templateBuf, m_storeTemplate);
                break;
            case 5:
                m_createEffects = 1;
                strcpy(templateBuf, m_shipyardTemplate);
                break;
            case 6:
                m_createEffects = 1;
                strcpy(templateBuf, m_townhallTemplate);
                break;
            default:
                break;
        }

        int loopIndex = 0;
        while (loopIndex < 70)
        {
            m_locations[loopIndex].player = 0;
            ++loopIndex;
        }

        if (m_msgB.type == 2)
        {
            if (_strcmpi(m_locationTypeName, g_strCave_2) == 0)
            {
                LAND_EFFECT_STATE *effectState = (LAND_EFFECT_STATE *)m_renderService->GetLayerData();
                effectState->unk_0C = 0.0f;
                m_renderService->ResetLayerLights();
            }
            else
            {
                GAME_ENTITY_VIEW *coordObject =
                    (GAME_ENTITY_VIEW *)m_api->GetEntity(m_api->CreateEntityDefault(g_strCoordinator_2, 0, 0));
                m_api->CreateEntityDefault(g_strSky, 4, 0);
                dword sunHandle = m_api->CreateEntityDefault(g_strSun, 5, 0);
                GAME_ENTITY_VIEW *sunModel = (GAME_ENTITY_VIEW *)m_api->GetEntity(sunHandle);
                LAND_PLAYER *myPlayer = m_player;
                playerEra = (float)myPlayer->m_hour;
                m_api->Send_Message(14, sunHandle, 0, g_strFfl, playerEra, 0.0f, -1);
                if (sunModel)
                    sunModel->Realize(1, 0);
            }
        }

        strcpy(fileNameBuf, g_strResourceWorldsLocations_2);
        strcat(fileNameBuf, templateBuf);
        strcat(fileNameBuf, ".loc");
        dataFile = fopen(fileNameBuf, g_strReadMode_2);
        fscanf(dataFile, g_strFormatStr_24, m_primaryModelName);
        fscanf(dataFile, g_strFormatStr_25, m_secondaryModelName);
        fscanf(dataFile, g_strFormatStr_26, m_viewName);
        fscanf(dataFile, g_strFormatStr_27, m_locationTypeName);
        if (m_msgB.type == 2)
        {
            fscanf(dataFile, g_strFormatStr_28, m_tavernTemplate);
            fscanf(dataFile, g_strFormatStr_29, m_storeTemplate);
            fscanf(dataFile, g_strFormatStr_30, m_shipyardTemplate);
            fscanf(dataFile, g_strFormatStr_31, m_townhallTemplate);
        }
        fscanf(dataFile, g_strFormatStr_32, fileNameBuf);
        m_locationCount = atoi(fileNameBuf);
        loopIndex = 0;
        while (loopIndex < m_locationCount)
        {
            loadpoint(dataFile, loopIndex);
            ++loopIndex;
        }
        fclose(dataFile);
        LoadLocation();
        LoadLocSound(m_locationTypeName);
        return 0;
    }
    catch (int e)
    {
        ((LOG *)g_logger)->AppendTrace((void *)e);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcLoadLocFile);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcLoadLocFile);
        throw;
    }
}

void LAND_SECTOR::LoadLocSound(char *filename)
{
    try
    {
        char fileName[80];
        FILE *fileHandle;
        strcpy(fileName, g_strResourceWorldsLocationsSnd);
        strcat(fileName, filename);
        strcat(fileName, ".snd");
        fileHandle = fopen(fileName, g_strReadMode_3);
        fscanf(fileHandle, g_strFormatStr_33, m_sound.soundNameA);
        fscanf(fileHandle, g_strFormatStr_34, m_sound.soundNameB);
        fscanf(fileHandle, g_strFormatStr_35, m_sound.soundNameC);
        fscanf(fileHandle, g_strFormatStr_36, m_sound.soundNameD);
        fscanf(fileHandle, g_strFormatStr_37, m_sound.soundNameE);
        fscanf(fileHandle, g_strFormatStr_38, m_sound.soundNameF);
        fscanf(fileHandle, g_strFormatStr_39, m_sound.soundNameG);
        fscanf(fileHandle, g_strFormatStr_40, m_sound.soundNameH);
        fscanf(fileHandle, g_strFormatStr_41, m_sound.soundNameI);
        fscanf(fileHandle, g_strFormatStr_42, fileName);
        m_sound.soundIntervalDefault = atoi(fileName);
        fscanf(fileHandle, g_strFormatStr_43, m_sound.soundNameJ);
        fscanf(fileHandle, g_strFormatStr_44, fileName);
        m_sound.soundIntervalMakeLight = atoi(fileName);
        fscanf(fileHandle, g_strFormatStr_45, m_sound.soundNameK);
        fscanf(fileHandle, g_strFormatStr_46, m_sound.soundNameL);
        fclose(fileHandle);
    }
    catch (int e)
    {
        ((LOG *)g_logger)->AppendTrace((void *)e);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcLoadLocSound);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcLoadLocSound);
        throw;
    }
}

int LAND_SECTOR::CheckModelType(char *name)
{
    try
    {
        LAND_SECTOR_IDF idfInfo;
        char tailName[92];
        char pathBuf[92];
        int modelClass;
        char tokenText[92];
        int loopIndex;
        strcpy(pathBuf, name);
        loopIndex = (int)strlen(pathBuf);
        while (loopIndex >= 0 && pathBuf[loopIndex] != '\\')
            --loopIndex;
        ++loopIndex;
        strcpy(tailName, &pathBuf[loopIndex]);
        loopIndex = (int)strlen(pathBuf);
        pathBuf[loopIndex] = 0;
        if (!idfInfo.Open(g_strResourceWorldsAnimTypesIdf))
            return 0;
        modelClass = 0;
        for (loopIndex = 0;; ++loopIndex)
        {
            if (idfInfo.m_recordCount <= loopIndex)
                break;
            if (strlen(idfInfo.FindField(loopIndex, g_strName_2)) <= 1)
                break;
            if (_strcmpi(idfInfo.FindField(loopIndex, g_strName_3), tailName) == 0)
            {
                sscanf(idfInfo.FindField(loopIndex, g_strClass), g_strFormatStr_47, tokenText);
                modelClass = atoi(tokenText);
                break;
            }
        }
        idfInfo.Close();
        return modelClass;
    }
    catch (int e)
    {
        ((LOG *)g_logger)->AppendTrace((void *)e);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcCheckModelType);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcCheckModelType);
        throw;
    }
}

void LAND_SECTOR::LoadGoodsWeight()
{
    try
    {
        memset(m_weights, 0, 0x200);
        memset(m_types, 0, 0x200);
        LAND_SECTOR_IDF idf;
        if (!idf.Open(g_strResourceWorldsGoodsIdf))
            return;
        {
            int recordIndex = 0;
            while (1)
            {
                if (recordIndex >= idf.m_recordCount)
                    break;
                const char *nameValue = idf.FindField(recordIndex, g_strName_4);
                if (!nameValue)
                    break;
                sscanf(idf.FindField(recordIndex, g_strType), g_strFormatInt_2, &m_types[recordIndex]);
                sscanf(idf.FindField(recordIndex, g_strWeight), g_strFormatInt_3, &m_weights[recordIndex]);
                ++recordIndex;
            }
        }
        idf.Close();
    }
    catch (int e)
    {
        ((LOG *)g_logger)->AppendTrace((void *)e);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcLoadGoodsWeight);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcLoadGoodsWeight);
        throw;
    }
}

long LAND_SECTOR::CalculateVirtualWeight(LAND_PLAYER *player)
{
    try
    {
        long totalWeight = 0;
        if (!player)
            return 0;
        for (int itemIndex = 0; itemIndex < 128; ++itemIndex)
        {
            if (m_types[itemIndex] != 1)
            {
                totalWeight += m_weights[itemIndex] * player->m_goods[itemIndex];
            }
            else
            {
                totalWeight = (long)((float)m_weights[itemIndex] * (float)player->m_goods[itemIndex] * 0.05f
                                     + (float)totalWeight);
            }
        }
        return totalWeight;
    }
    catch (int e)
    {
        ((LOG *)g_logger)->AppendTrace((void *)e);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcCalcVirtualWeight);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcCalcVirtualWeight);
        throw;
    }
}
