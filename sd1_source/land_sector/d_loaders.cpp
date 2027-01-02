#include <windows.h>
#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "layer_data.h"
#include "LAND_SECTOR.h"
#include "alphablender_item.h"

static int ReadBoundedToken(FILE *file, char *destination, int capacity)
{
    if (!file || !destination || capacity <= 1)
    {
        return 0;
    }
    char tokenFormat[16];
    _snprintf(tokenFormat, sizeof(tokenFormat), "%%%ds", capacity - 1);
    tokenFormat[sizeof(tokenFormat) - 1] = 0;
    if (fscanf(file, tokenFormat, destination) != 1)
    {
        destination[0] = 0;
        return 0;
    }
    return 1;
}

int LAND_SECTOR::Check_dlg(float x, float z, float ay)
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
            if ((m_locations[loopIndex].type == LAND_POINT_DRUNKARD_1
                 || m_locations[loopIndex].type == LAND_POINT_DRUNKARD_2
                 || m_locations[loopIndex].type == LAND_POINT_DRUNKARD_3)
                && m_locations[loopIndex].entityId > 0 && x > m_locations[loopIndex].minX
                && m_locations[loopIndex].minX + m_locations[loopIndex].sizeX > x && z > m_locations[loopIndex].minZ
                && m_locations[loopIndex].minZ + m_locations[loopIndex].sizeZ > z)
            {
                m_targetX = m_locations[loopIndex].x;
                m_targetY = 0.4f;
                m_targetZ = m_locations[loopIndex].z;
                xDelta = m_targetX - x;
                zDelta = m_targetZ - z;
                rotX = xDelta * cos(ay) - zDelta * sin(ay);
                rotZ = xDelta * sin(ay) + zDelta * cos(ay);
                xDelta = rotX;
                zDelta = rotZ;
                if (rotZ > 0.0f && fabs(rotX) < 0.256f)
                    return m_locations[loopIndex].entityId;
            }
        }
        return -1;
    }
    catch (int errorValue)
    {
        ((LOG *)g_logger)->AppendTrace((void *)errorValue);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcCheckDlg);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcCheckDlg);
        throw;
    }
}

int LAND_SECTOR::Check_exit(float x, float z, float ay, int mode)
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
                && (m_locations[loopIndex].minX + m_locations[loopIndex].sizeX) > x && z > m_locations[loopIndex].minZ
                && (m_locations[loopIndex].minZ + m_locations[loopIndex].sizeZ) > z)
            {
                m_api->Send_Message(MSG_MAN_STOP, m_api->FindEntityByName("man", 0), 0, 0);
                m_targetX = m_locations[loopIndex].sizeX * 0.5f + m_locations[loopIndex].minX;
                m_targetY = 0.4f;
                m_targetZ = m_locations[loopIndex].sizeZ * 0.5f + m_locations[loopIndex].minZ;
                m_exitAngle = m_locations[loopIndex].angle;
                xDelta = m_targetX - x;
                zDelta = m_targetZ - z;
                rotX = xDelta * cos(ay) - zDelta * sin(ay);
                rotZ = xDelta * sin(ay) + zDelta * cos(ay);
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
    catch (int errorValue)
    {
        ((LOG *)g_logger)->AppendTrace((void *)errorValue);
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
        if (m_msgB.type != PLAYER_LOCATION_TYPE_STREET || m_spawnedCharacterCount - 1 > 6)
            return;
        {
            dword entityId;
            for (int locationIndex = 0; locationIndex < m_locationCount; ++locationIndex)
            {
                if (m_locations[locationIndex].type == LAND_POINT_CROWD_NPC && m_locations[locationIndex].entityId == 0)
                {
                    entityId = m_api->CreateEntityDefault("twn_fontoms", 5, 0);
                    if ((int)entityId < 0)
                        return;
                    m_api->Send_Message(MSG_CHARACTER_CONFIGURE, entityId, 0, "lfff", m_activeModelId,
                                        m_locations[locationIndex].x, 0.0f, m_locations[locationIndex].z);
                    m_locations[locationIndex].entityId = (int)entityId;
                    --remaining;
                }
                if (!remaining)
                    return;
            }
        }
    }
    catch (int errorValue)
    {
        ((LOG *)g_logger)->AppendTrace((void *)errorValue);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcSetFantom);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcSetFantom);
        throw;
    }
}

int LAND_SECTOR::setzombie(long entity_id1, PLAYER *pl_ptr)
{
    try
    {
        char modelName[92];
        int locationIndex;
        int secondIndex;
        int entityClass = CheckModelType(pl_ptr->m_profile.m_model);
        int entityId = -1;
        int spawnFlag = 1;

        if (pl_ptr->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
        {
            locationIndex = 0;
            for (; locationIndex < m_locationCount; ++locationIndex)
            {
                if (m_locations[locationIndex].type == LAND_POINT_PLAYER_SPAWN
                    && strcmp(m_locations[locationIndex].name, m_locationName) == 0)
                    break;
            }
            if (locationIndex >= m_locationCount)
            {
                strcpy(m_locationName, "sea");
                m_msgA.type = PLAYER_LOCATION_TYPE_STREET;
            }
        }

        if (pl_ptr->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
        {
            locationIndex = 0;
            for (; locationIndex < m_locationCount; ++locationIndex)
            {
                if (m_locations[locationIndex].type == LAND_POINT_PLAYER_SPAWN
                    && strcmp(m_locations[locationIndex].name, m_locationName) == 0)
                {
                    strcpy(modelName, pl_ptr->m_profile.m_model);
                    if (_strcmpi(m_locationTypeName, "cave") == 0)
                        strcpy(modelName, "CHARACTERS\\hero_fk.cff");
                    spawnFlag = 0;
                    entityId = (int)m_api->CreateEntityDefault("man", 4, 0);
                    m_api->Send_Message(MSG_CHARACTER_CONFIGURE, (dword)entityId, 0, "sslffffl", strlen(modelName) + 1,
                                        modelName, strlen(m_locationTypeName) + 1, m_locationTypeName, m_activeModelId,
                                        m_locations[locationIndex].x, 0.0f, m_locations[locationIndex].z,
                                        m_locations[locationIndex].angle, 0);
                    m_playerModel = (GAME_ENTITY *)m_api->GetEntity((dword)entityId);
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
                    case LAND_POINT_DRUNKARD_1:
                    case LAND_POINT_DRUNKARD_2:
                    case LAND_POINT_DRUNKARD_3:
                        entityId = (int)m_api->CreateEntityDefault("drunkard", 4, 0);
                        m_locations[locationIndex].entityId = entityId;
                        m_api->Send_Message(MSG_CHARACTER_CONFIGURE, (dword)entityId, 0, "slffff",
                                            strlen(pl_ptr->m_profile.m_model) + 1, pl_ptr->m_profile.m_model,
                                            (dword)entityId, m_locations[locationIndex].x, m_locations[locationIndex].y,
                                            m_locations[locationIndex].z, m_locations[locationIndex].angle);
                        m_locations[locationIndex].player = pl_ptr;
                        return entityId;
                    case LAND_POINT_ZOMBIE_1:
                    case LAND_POINT_ZOMBIE_2:
                        spawnFlag = 0;
                        strcpy(modelName, pl_ptr->m_profile.m_model);
                        entityId = (int)m_api->CreateEntityDefault("zombi", 4, 0);
                        m_api->Send_Message(MSG_CHARACTER_CONFIGURE, (dword)entityId, 0, "sslffffll",
                                            strlen(modelName) + 1, modelName, strlen(m_locationTypeName) + 1,
                                            m_locationTypeName, m_activeModelId, m_locations[locationIndex].x, 0.0f,
                                            m_locations[locationIndex].z, m_locations[locationIndex].angle, 0,
                                            entityClass);
                        m_locations[locationIndex].player = pl_ptr;
                        m_locations[locationIndex].entityId = entityId;
                        return entityId;
                    case LAND_POINT_STATIC_NPC:
                        spawnFlag = 0;
                    case LAND_POINT_CROWD_LEGACY_1:
                    case LAND_POINT_CROWD_LEGACY_2:
                    case LAND_POINT_CROWD_NPC:
                        if (m_msgB.type == PLAYER_LOCATION_TYPE_TOWNHALL)
                            spawnFlag = 0;
                        if (m_msgB.type == PLAYER_LOCATION_TYPE_TAVERN)
                            spawnFlag = 0;
                        strcpy(modelName, pl_ptr->m_profile.m_model);
                        entityId = (int)m_api->CreateEntityDefault("zombi", 4, 0);
                        m_api->Send_Message(MSG_CHARACTER_CONFIGURE, (dword)entityId, 0, "sslffffl",
                                            strlen(modelName) + 1, modelName, strlen(m_locationTypeName) + 1,
                                            m_locationTypeName, m_activeModelId, m_locations[locationIndex].x, 0.0f,
                                            m_locations[locationIndex].z, m_locations[locationIndex].angle, spawnFlag,
                                            entityClass);
                        m_locations[locationIndex].player = pl_ptr;
                        m_locations[locationIndex].entityId = entityId;
                        secondIndex = 0;
                        while (secondIndex < m_locationCount)
                        {
                            if (m_locations[secondIndex].type == LAND_POINT_CROWD_NPC)
                            {
                                m_api->Send_Message(MSG_CHARACTER_ADD_WAYPOINT, (dword)entityId, 0, "ff",
                                                    m_locations[secondIndex].x, m_locations[secondIndex].z);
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
    catch (int errorValue)
    {
        ((LOG *)g_logger)->AppendTrace((void *)errorValue);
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
        dword fireId;
        unk_53E0 = 0;
        m_api->GetScreenSize(&m_screenW);

        memset(&m_rect, 0, sizeof(m_rect));
        m_rect.right = m_screenW;
        m_rect.bottom = m_screenH;
        m_rect.top = 0;

        m_view.m_flags = 13;
        m_view.m_rect = m_rect;
        m_view.m_fov = 1.2f;
        m_view.m_entityA = m_api->CreateEntityDefault(m_viewName, 0x200, 0);
        m_view.m_entityB = -1;
        m_api->AddCamera(&m_view);

        SERVICE *renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
        m_primaryModelId = m_api->CreateEntityDefault("model", 2, 0);
        GAME_ENTITY *locationModel = (GAME_ENTITY *)m_api->GetEntity(m_primaryModelId);
        if (locationModel)
        {
            locationModel->m_handle = m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, m_primaryModelName);
            if (m_alphaBlenderId >= 0)
            {
                ALPHABLENDER_ITEM *alphaBlender =
                    (ALPHABLENDER_ITEM *)m_api->Send_Message(MSG_ALPHABLENDER_CREATE_ITEM, m_alphaBlenderId, 0, "l", 0);
                if (alphaBlender)
                {
                    alphaBlender->Load((dword)locationModel->m_handle);
                    if (alphaBlender->GetCount())
                    {
                        alphaBlender->SetMatrix(&locationModel->m_matrix);
                    }
                }
            }
            locationModel->m_flags |= 0x40A;
            locationModel->m_radius = renderService->GetBounds(
                (dword)locationModel->m_handle, &locationModel->m_boundsB.v[0], &locationModel->m_boundsA.v[0]);
            memset(&locationModel->unk_128, 0, sizeof(locationModel->unk_128));
            locationModel->m_pos.v[0] = 0.0f;
            locationModel->m_pos.v[2] = 0.0f;
            locationModel->m_pos.v[1] = -0.03f;
            locationModel->m_dir.v[1] = 0.0f;

            m_makeLightActive = 0;
            GAME_ENTITY *coordinatorModel = (GAME_ENTITY *)m_api->GetEntity(m_api->FindEntityByName("coordinator", 0));
            if (coordinatorModel && m_owner)
            {
                int playerHour = m_owner->m_date.m_time.m_hour;
                if (m_msgB.type == PLAYER_LOCATION_TYPE_STREET && (playerHour > 20 || playerHour < 5))
                {
                    m_makeLightActive = 1;
                    dword makeLightId = m_api->CreateEntityDefault("make_light", 4, 0);
                    m_api->Send_Command(MSG_ENGINE_SET_DATA, makeLightId, 0, "l", locationModel->m_handle);
                }
            }
        }

        int locationScanIndex = 0;
        while (locationScanIndex < m_locationCount)
        {
            if (m_locations[locationScanIndex].type == LAND_POINT_FIRE && m_locations[locationScanIndex].player == 0)
            {
                fireId = m_api->CreateEntityDefault("fire1", 4, 0);
                m_api->Send_Command(
                    MSG_ENGINE_SET_DATA,
                    fireId,
                    0,
                    "ffffffl",
                    m_locations[locationScanIndex].minX,
                    m_locations[locationScanIndex].minY,
                    m_locations[locationScanIndex].minZ,
                    m_locations[locationScanIndex].sizeX,
                    0.8f,
                    m_locations[locationScanIndex].angle * -1.0f,
                    locationModel ? locationModel->m_id : -1);
                break;
            }
            ++locationScanIndex;
        }

        if (strcmp(m_secondaryModelName, "null") != 0)
        {
            m_activeModelId = m_api->CreateEntityDefault("model", 2, 0);
            m_secondaryModel = (GAME_ENTITY *)m_api->GetEntity(m_activeModelId);
            if (m_secondaryModel)
            {
                m_secondaryModel->m_handle =
                    m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, m_secondaryModelName);
                m_secondaryModel->m_flags |= 0x100A;
                m_secondaryModel->m_radius =
                    renderService->GetBounds((dword)m_secondaryModel->m_handle, &m_secondaryModel->m_boundsB.v[0],
                                             &m_secondaryModel->m_boundsA.v[0]);
                memset(&m_secondaryModel->unk_128, 0, sizeof(m_secondaryModel->unk_128));
                m_secondaryModel->m_pos.v[0] = 0.0f;
                m_secondaryModel->m_pos.v[2] = 0.0f;
                m_secondaryModel->m_pos.v[1] = -0.03f;
                m_secondaryModel->m_dir.v[1] = 0.0f;
            }
        }
        else
        {
            m_activeModelId = m_primaryModelId;
        }

        m_api->Send_Message(MSG_CAM_TWN_SET_CONTEXT, m_view.m_entityA, 0, "l", m_activeModelId);
        return 1;
    }
    catch (int errorValue)
    {
        ((LOG *)g_logger)->AppendTrace((void *)errorValue);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcLoadLocation);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcLoadLocation);
        throw;
    }
}

void LAND_SECTOR::loadpoint(FILE *f_id, int i)
{
    try
    {
        char token[72];
        if (!ReadBoundedToken(f_id, token, sizeof(token)))
        {
            return;
        }
        m_locations[i].type = atoi(token);
        switch (m_locations[i].type)
        {
            case LAND_POINT_STATIC_NPC:
                ++m_type2LocationCount;
                break;
            case LAND_POINT_DRUNKARD_1:
            case LAND_POINT_DRUNKARD_2:
            case LAND_POINT_DRUNKARD_3:
                ++m_type5to7LocationCount;
                break;
            case LAND_POINT_CROWD_NPC:
            case LAND_POINT_CROWD_LEGACY_1:
            case LAND_POINT_CROWD_LEGACY_2:
                m_locations[i].type = LAND_POINT_CROWD_NPC;
                ++m_type3LocationCount;
                break;
            default:
                break;
        }
        m_locations[i].entityId = 0;
        m_locations[i].player = 0;
        ReadBoundedToken(f_id, token, sizeof(token));
        m_locations[i].x = (float)atof(token);
        ReadBoundedToken(f_id, token, sizeof(token));
        m_locations[i].y = (float)atof(token);
        ReadBoundedToken(f_id, token, sizeof(token));
        m_locations[i].z = (float)atof(token);
        ReadBoundedToken(f_id, token, sizeof(token));
        m_locations[i].angle = (float)atof(token);
        ReadBoundedToken(f_id, token, sizeof(token));
        m_locations[i].minX = (float)atof(token);
        ReadBoundedToken(f_id, token, sizeof(token));
        m_locations[i].minY = (float)atof(token);
        ReadBoundedToken(f_id, token, sizeof(token));
        m_locations[i].minZ = (float)atof(token);
        ReadBoundedToken(f_id, token, sizeof(token));
        m_locations[i].sizeX = (float)(atof(token) + 0.07f);
        ReadBoundedToken(f_id, token, sizeof(token));
        m_locations[i].sizeY = (float)(atof(token) + 0.07f);
        ReadBoundedToken(f_id, token, sizeof(token));
        m_locations[i].sizeZ = (float)(atof(token) + 0.07f);
        ReadBoundedToken(f_id, m_locations[i].name, sizeof(m_locations[i].name));
    }
    catch (int errorValue)
    {
        ((LOG *)g_logger)->AppendTrace((void *)errorValue);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcLoadPoint);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcLoadPoint);
        throw;
    }
}

int LAND_SECTOR::LoadLocatinFile(char *name)
{
    try
    {
        IDF idfInfo;
        m_type2LocationCount = 0;
        m_type5to7LocationCount = 0;
        m_type3LocationCount = 0;
        m_createEffects = 0;
        if (!idfInfo.Open("RESOURCE\\WORLDS\\islands_x.idf"))
            return 1;

        int lookupRow = 0;
        while (1)
        {
            const char *nameField = idfInfo.FindField(lookupRow, "name");
            if (nameField && strcmp(m_msgB.name, nameField) == 0)
            {
                break;
            }
            if (++lookupRow >= idfInfo.m_recordCount)
                return 1;
        }
        const char *townField = idfInfo.FindField(lookupRow, "town");
        if (!townField || strlen(townField) <= 1)
        {
            return 1;
        }

        char templateBuf[256];
        char nation[368];
        char fileNameBuf[336];
        float playerEra;
        sscanf(townField, "%255s", templateBuf);
        const char *nationField = idfInfo.FindField(lookupRow, "nation");
        if (!nationField)
        {
            return 1;
        }
        strncpy(nation, nationField, sizeof(nation) - 1);
        nation[sizeof(nation) - 1] = 0;
        m_nationIndex = atoi(nation);
        idfInfo.Close();
        if (m_msgB.name[0] != 0 && m_msgB.name[strlen(m_msgB.name) - 1] == '_')
        {
            m_nationIndex = -1;
        }

        _snprintf(fileNameBuf, sizeof(fileNameBuf), "RESOURCE\\WORLDS\\locations\\%s.loc", templateBuf);
        fileNameBuf[sizeof(fileNameBuf) - 1] = 0;
        FILE *dataFile = fopen(fileNameBuf, "r");
        if (!dataFile)
        {
            return 1;
        }
        ReadBoundedToken(dataFile, m_primaryModelName, sizeof(m_primaryModelName));
        ReadBoundedToken(dataFile, m_secondaryModelName, sizeof(m_secondaryModelName));
        ReadBoundedToken(dataFile, m_viewName, sizeof(m_viewName));
        ReadBoundedToken(dataFile, m_locationTypeName, sizeof(m_locationTypeName));
        ReadBoundedToken(dataFile, m_tavernTemplate, sizeof(m_tavernTemplate));
        ReadBoundedToken(dataFile, m_storeTemplate, sizeof(m_storeTemplate));
        ReadBoundedToken(dataFile, m_shipyardTemplate, sizeof(m_shipyardTemplate));
        ReadBoundedToken(dataFile, m_townhallTemplate, sizeof(m_townhallTemplate));
        fclose(dataFile);

        switch (m_msgB.type)
        {
            case PLAYER_LOCATION_TYPE_TAVERN:
                strcpy(templateBuf, m_tavernTemplate);
                break;
            case PLAYER_LOCATION_TYPE_STORE:
                m_createEffects = 1;
                strcpy(templateBuf, m_storeTemplate);
                break;
            case PLAYER_LOCATION_TYPE_SHIPYARD:
                m_createEffects = 1;
                strcpy(templateBuf, m_shipyardTemplate);
                break;
            case PLAYER_LOCATION_TYPE_TOWNHALL:
                m_createEffects = 1;
                strcpy(templateBuf, m_townhallTemplate);
                break;
            default:
                break;
        }

        int loopIndex = 0;
        while (loopIndex < (int)(LAND_SECTOR_LOCATION_COUNT))
        {
            m_locations[loopIndex].player = 0;
            ++loopIndex;
        }

        if (m_msgB.type == PLAYER_LOCATION_TYPE_STREET)
        {
            if (_strcmpi(m_locationTypeName, "cave") == 0)
            {
                LAYER_DATA *effectState = (LAYER_DATA *)m_renderService->GetLayerData();
                effectState->m_lightScale = 0.0f;
                m_renderService->ResetLayerLights();
            }
            else
            {
                GAME_ENTITY *coordObject =
                    (GAME_ENTITY *)m_api->GetEntity(m_api->CreateEntityDefault("coordinator", 0, 0));
                m_api->CreateEntityDefault("sky", 4, 0);
                dword sunHandle = m_api->CreateEntityDefault("sun", 5, 0);
                GAME_ENTITY *sunModel = (GAME_ENTITY *)m_api->GetEntity(sunHandle);
                PLAYER *myPlayer = m_owner;
                playerEra = myPlayer ? (float)myPlayer->m_date.m_time.m_hour : 0.0f;
                m_api->Send_Message(MSG_ENGINE_SET_DATA, sunHandle, 0, "ffl", playerEra, 0.0f, -1);
                if (sunModel)
                    sunModel->Realize(1, 0);
            }
        }

        _snprintf(fileNameBuf, sizeof(fileNameBuf), "RESOURCE\\WORLDS\\locations\\%s.loc", templateBuf);
        fileNameBuf[sizeof(fileNameBuf) - 1] = 0;
        dataFile = fopen(fileNameBuf, "r");
        if (!dataFile)
        {
            return 1;
        }
        ReadBoundedToken(dataFile, m_primaryModelName, sizeof(m_primaryModelName));
        ReadBoundedToken(dataFile, m_secondaryModelName, sizeof(m_secondaryModelName));
        ReadBoundedToken(dataFile, m_viewName, sizeof(m_viewName));
        ReadBoundedToken(dataFile, m_locationTypeName, sizeof(m_locationTypeName));
        if (m_msgB.type == PLAYER_LOCATION_TYPE_STREET)
        {
            ReadBoundedToken(dataFile, m_tavernTemplate, sizeof(m_tavernTemplate));
            ReadBoundedToken(dataFile, m_storeTemplate, sizeof(m_storeTemplate));
            ReadBoundedToken(dataFile, m_shipyardTemplate, sizeof(m_shipyardTemplate));
            ReadBoundedToken(dataFile, m_townhallTemplate, sizeof(m_townhallTemplate));
        }
        ReadBoundedToken(dataFile, fileNameBuf, sizeof(fileNameBuf));
        m_locationCount = atoi(fileNameBuf);
        if (m_locationCount < 0)
        {
            m_locationCount = 0;
        }
        if (m_locationCount > LAND_SECTOR_LOCATION_COUNT)
        {
            m_locationCount = LAND_SECTOR_LOCATION_COUNT;
        }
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
    catch (int errorValue)
    {
        ((LOG *)g_logger)->AppendTrace((void *)errorValue);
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
        _snprintf(fileName, sizeof(fileName), "RESOURCE\\WORLDS\\locations\\snd\\%s.snd", filename);
        fileName[sizeof(fileName) - 1] = 0;
        FILE *fileHandle = fopen(fileName, "r");
        if (!fileHandle)
        {
            return;
        }
        ReadBoundedToken(fileHandle, m_sound.soundNameA, sizeof(m_sound.soundNameA));
        ReadBoundedToken(fileHandle, m_sound.soundNameB, sizeof(m_sound.soundNameB));
        ReadBoundedToken(fileHandle, m_sound.soundNameC, sizeof(m_sound.soundNameC));
        ReadBoundedToken(fileHandle, m_sound.soundNameD, sizeof(m_sound.soundNameD));
        ReadBoundedToken(fileHandle, m_sound.soundNameE, sizeof(m_sound.soundNameE));
        ReadBoundedToken(fileHandle, m_sound.soundNameF, sizeof(m_sound.soundNameF));
        ReadBoundedToken(fileHandle, m_sound.soundNameG, sizeof(m_sound.soundNameG));
        ReadBoundedToken(fileHandle, m_sound.soundNameH, sizeof(m_sound.soundNameH));
        ReadBoundedToken(fileHandle, m_sound.soundNameI, sizeof(m_sound.soundNameI));
        ReadBoundedToken(fileHandle, fileName, sizeof(fileName));
        m_sound.soundIntervalDefault = atoi(fileName);
        ReadBoundedToken(fileHandle, m_sound.soundNameJ, sizeof(m_sound.soundNameJ));
        ReadBoundedToken(fileHandle, fileName, sizeof(fileName));
        m_sound.soundIntervalMakeLight = atoi(fileName);
        ReadBoundedToken(fileHandle, m_sound.soundNameK, sizeof(m_sound.soundNameK));
        ReadBoundedToken(fileHandle, m_sound.soundNameL, sizeof(m_sound.soundNameL));
        fclose(fileHandle);
    }
    catch (int errorValue)
    {
        ((LOG *)g_logger)->AppendTrace((void *)errorValue);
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
        IDF idfInfo;
        char tailName[92];
        char pathBuf[92];
        int modelClass;
        char tokenText[92];
        int loopIndex;
        if (!name)
        {
            return 0;
        }
        strncpy(pathBuf, name, sizeof(pathBuf) - 1);
        pathBuf[sizeof(pathBuf) - 1] = 0;
        loopIndex = (int)strlen(pathBuf);
        while (loopIndex >= 0 && pathBuf[loopIndex] != '\\')
            --loopIndex;
        ++loopIndex;
        strncpy(tailName, &pathBuf[loopIndex], sizeof(tailName) - 1);
        tailName[sizeof(tailName) - 1] = 0;
        loopIndex = (int)strlen(pathBuf);
        pathBuf[loopIndex] = 0;
        if (!idfInfo.Open("RESOURCE\\WORLDS\\anim_types.idf"))
            return 0;
        modelClass = 0;
        for (loopIndex = 0;; ++loopIndex)
        {
            if (idfInfo.m_recordCount <= loopIndex)
                break;
            const char *nameField = idfInfo.FindField(loopIndex, "name");
            if (!nameField || strlen(nameField) <= 1)
            {
                break;
            }
            if (_strcmpi(nameField, tailName) == 0)
            {
                const char *classField = idfInfo.FindField(loopIndex, "class");
                if (classField)
                {
                    strncpy(tokenText, classField, sizeof(tokenText) - 1);
                    tokenText[sizeof(tokenText) - 1] = 0;
                    modelClass = atoi(tokenText);
                }
                break;
            }
        }
        idfInfo.Close();
        return modelClass;
    }
    catch (int errorValue)
    {
        ((LOG *)g_logger)->AppendTrace((void *)errorValue);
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
        memset(m_weights, 0, sizeof(m_weights));
        memset(m_types, 0, sizeof(m_types));
        IDF idf;
        if (!idf.Open("resource\\worlds\\goods.idf"))
            return;
        {
            int recordIndex = 0;
            while (1)
            {
                if (recordIndex >= idf.m_recordCount || recordIndex >= LAND_SECTOR_WEIGHT_COUNT)
                {
                    break;
                }
                const char *nameValue = idf.FindField(recordIndex, "name");
                if (!nameValue)
                    break;
                const char *typeField = idf.FindField(recordIndex, "type");
                if (typeField)
                {
                    sscanf(typeField, "%d", &m_types[recordIndex]);
                }
                const char *weightField = idf.FindField(recordIndex, "weight");
                if (weightField)
                {
                    sscanf(weightField, "%d", &m_weights[recordIndex]);
                }
                ++recordIndex;
            }
        }
        idf.Close();
    }
    catch (int errorValue)
    {
        ((LOG *)g_logger)->AppendTrace((void *)errorValue);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcLoadGoodsWeight);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcLoadGoodsWeight);
        throw;
    }
}

long LAND_SECTOR::CalculateVirtualWeight(PLAYER *p)
{
    try
    {
        long totalWeight = 0;
        if (!p)
            return 0;
        for (int itemIndex = 0; itemIndex < (int)(LAND_SECTOR_WEIGHT_COUNT); ++itemIndex)
        {
            if (m_types[itemIndex] != GOODS_TYPE_AMMUNITION)
            {
                totalWeight += m_weights[itemIndex] * p->m_ship.m_goods[itemIndex];
            }
            else
            {
                totalWeight = (long)((float)m_weights[itemIndex] * (float)p->m_ship.m_goods[itemIndex] * 0.05f
                                     + (float)totalWeight);
            }
        }
        return totalWeight;
    }
    catch (int errorValue)
    {
        ((LOG *)g_logger)->AppendTrace((void *)errorValue);
        ((LOG *)g_logger)->AppendTrace((void *)g_funcCalcVirtualWeight);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logger)->AppendTrace((void *)g_funcCalcVirtualWeight);
        throw;
    }
}
