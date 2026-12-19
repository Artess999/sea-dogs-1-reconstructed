#include <windows.h>
#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "LAND_SECTOR.h"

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
            if ((m_locations[loopIndex].type == 5 ||
                 m_locations[loopIndex].type == 6 ||
                 m_locations[loopIndex].type == 7) &&
                m_locations[loopIndex].entityId > 0 &&
                x > m_locations[loopIndex].f14 &&
                m_locations[loopIndex].f14 + m_locations[loopIndex].f20 > x &&
                z > m_locations[loopIndex].f1c &&
                m_locations[loopIndex].f1c + m_locations[loopIndex].f28 > z)
            {
                m_targetX = m_locations[loopIndex].f04;
                m_targetY = 0.4f;
                m_targetZ = m_locations[loopIndex].f0c;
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
    catch (int e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcCheckDlg);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcCheckDlg);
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
            if (m_locations[loopIndex].type == mode &&
                x > m_locations[loopIndex].f14 &&
                m_locations[loopIndex].f20 + m_locations[loopIndex].f14 > x &&
                z > m_locations[loopIndex].f1c &&
                m_locations[loopIndex].f28 + m_locations[loopIndex].f1c > z)
            {
                m_api->v46(0x23E7, m_api->v42(aMan_4, 0), 0, 0);
                m_targetX = m_locations[loopIndex].f20 * 0.5f +
                            m_locations[loopIndex].f14;
                m_targetY = 0.4f;
                m_targetZ = m_locations[loopIndex].f28 * 0.5f +
                            m_locations[loopIndex].f1c;
                m_53f8 = m_locations[loopIndex].f10;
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
    catch (int e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcCheckExit);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcCheckExit);
        throw;
    }
}

void LAND_SECTOR::setfantom()
{
    try
    {
        int v8 = 3;
        if (m_msgB.type != 2 || m_5400 - 1 > 6)
            return;
        {
            dword v4;
            for (int i = 0; i < m_locationCount; ++i)
            {
                if (m_locations[i].type == 3 &&
                    m_locations[i].entityId == 0)
                {
                    v4 = m_api->v35(aTwnFontoms, 5, 0);
                    if ((int)v4 < 0)
                        return;
                    m_api->v46(2025, v4, 0, aLfff, m_5224,
                               m_locations[i].f04, 0.0f,
                               m_locations[i].f0c);
                    m_locations[i].entityId = (int)v4;
                    --v8;
                }
                if (!v8)
                    return;
            }
        }
    }
    catch (int e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcSetFantom);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcSetFantom);
        throw;
    }
}

int LAND_SECTOR::setzombie(long, LAND_PLAYER * pl_ptr)
{
    try
    {
        char modelName[92];
        int locationIndex;
        int secondIndex;
        int entityClass = CheckModelType(pl_ptr->m_3E8);
        int entityId = -1;
        int spawnFlag = 1;

        if (pl_ptr->m_1C4 == 1)
        {
            locationIndex = 0;
            for (; locationIndex < m_locationCount; ++locationIndex)
            {
                if (m_locations[locationIndex].type == 4 &&
                    strcmp(m_locations[locationIndex].name, m_5238) == 0)
                    break;
            }
            if (locationIndex >= m_locationCount)
            {
                strcpy(m_5238, aSea_2);
                m_msgA.type = 2;
            }
        }

        if (pl_ptr->m_1C4 == 1)
        {
            locationIndex = 0;
            for (; locationIndex < m_locationCount; ++locationIndex)
            {
                if (m_locations[locationIndex].type == 4 &&
                    strcmp(m_locations[locationIndex].name, m_5238) == 0)
                {
                    strcpy(modelName, pl_ptr->m_3E8);
                    if (_strcmpi(m_2928, String2) == 0)
                        strcpy(modelName, aCharactersHero);
                    spawnFlag = 0;
                    entityId = (int)m_api->v35(aMan_1, 4, 0);
                    m_api->v46(2025, (dword)entityId, 0, aSslffffl,
                               strlen(modelName) + 1, modelName,
                               strlen(m_2928) + 1, m_2928,
                               m_5224, m_locations[locationIndex].f04, 0.0f,
                               m_locations[locationIndex].f0c, m_locations[locationIndex].f10, 0);
                    m_51a0 = (LAND_MODEL *)m_api->v40((dword)entityId);
                    m_522c = 1;
                    return entityId;
                }
            }
        }

        locationIndex = 0;
        while (locationIndex < m_locationCount)
        {
            if (m_locations[locationIndex].type == entityClass &&
                m_locations[locationIndex].player == 0)
            {
                switch (entityClass)
                {
                case 5:
                case 6:
                case 7:
                    entityId = (int)m_api->v35(aDrunkard, 4, 0);
                    m_locations[locationIndex].entityId = entityId;
                    m_api->v46(2025, (dword)entityId, 0, aSlffff,
                               strlen(pl_ptr->m_3E8) + 1,
                               pl_ptr->m_3E8, (dword)entityId,
                               m_locations[locationIndex].f04, m_locations[locationIndex].f08,
                               m_locations[locationIndex].f0c, m_locations[locationIndex].f10);
                    m_locations[locationIndex].player = pl_ptr;
                    return entityId;
                case 11:
                case 12:
                    spawnFlag = 0;
                    strcpy(modelName, pl_ptr->m_3E8);
                    entityId = (int)m_api->v35(aZombi_1, 4, 0);
                    m_api->v46(2025, (dword)entityId, 0, aSslffffll,
                               strlen(modelName) + 1, modelName,
                               strlen(m_2928) + 1, m_2928,
                               m_5224, m_locations[locationIndex].f04, 0.0f,
                               m_locations[locationIndex].f0c,
                               m_locations[locationIndex].f10, 0, entityClass);
                    m_locations[locationIndex].player = pl_ptr;
                    m_locations[locationIndex].entityId = entityId;
                    return entityId;
                case 2:
                    spawnFlag = 0;
                case 3:
                    if (m_msgB.type == 6)
                        spawnFlag = 0;
                    if (m_msgB.type == 3)
                        spawnFlag = 0;
                    strcpy(modelName, pl_ptr->m_3E8);
                    entityId = (int)m_api->v35(aZombi_2, 4, 0);
                    m_api->v46(2025, (dword)entityId, 0, aSslffffl_0,
                               strlen(modelName) + 1, modelName,
                               strlen(m_2928) + 1, m_2928,
                               m_5224, m_locations[locationIndex].f04, 0.0f,
                               m_locations[locationIndex].f0c,
                               m_locations[locationIndex].f10, spawnFlag, entityClass);
                    m_locations[locationIndex].player = pl_ptr;
                    m_locations[locationIndex].entityId = entityId;
                    secondIndex = 0;
                    while (secondIndex < m_locationCount)
                    {
                        if (m_locations[secondIndex].type == 3)
                        {
                            m_api->v46(0x2381, (dword)entityId, 0, aFf,
                                       m_locations[secondIndex].f04,
                                       m_locations[secondIndex].f0c);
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
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcSetZombie);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcSetZombie);
        throw;
    }
}

int LAND_SECTOR::LoadLocation()
{
    try
    {
        m_53e0 = 0;
        m_api->v29(&m_screenW);

        memset(&m_rect, 0, sizeof(m_rect));
        m_rect.right = m_screenW;
        m_rect.bottom = m_screenH;
        m_rect.top = 0;

        m_view.mode = 13;
        m_view.rect = m_rect;
        m_view.m_10 = 1.2f;
        m_view.handle = m_api->v35(m_28d8, 0x200, 0);
        m_view.m_0c = -1;
        m_api->v68(&m_view);

        LAND_SERVICE * v15 = (LAND_SERVICE *)m_api->v59(m_api->v50(), 2);
        m_5228 = m_api->v35(aModel, 2, 0);
        LAND_MODEL * v16 = (LAND_MODEL *)m_api->v40(m_5228);
        if (v16)
        {
            v16->m_head.m_texHandle = m_api->v06(1, m_2798);
            if (m_540c >= 0)
            {
                LAND_ALPHA * v18 = (LAND_ALPHA *)m_api->v46(
                    0x10001, m_540c, 0, g_s9, 0);
                v18->v00(v16->m_head.m_texHandle);
                if (v18->v05())
                    v18->v07(&v16->m_matrix[0]);
            }
            v16->m_head.m_flags |= 0x40A;
            v16->m_134 = (float)v15->v19(v16->m_head.m_texHandle,
                                          &v16->m_11C[0],
                                          &v16->m_110[0]);
            memset(v16->m_128, 0, sizeof(v16->m_128));
            v16->m_140 = 0.0f;
            v16->m_148 = 0.0f;
            v16->m_144 = -0.03f;
            v16->m_150 = 0.0f;

            m_52f4 = 0;
            LAND_MODEL * v20 = (LAND_MODEL *)m_api->v40(
                m_api->v42(aCoordinator, 0));
            if (v20)
            {
                int v21 = m_player->m_EC;
                if (m_msgB.type == 2 && (v21 > 20 || v21 < 5))
                {
                    m_52f4 = 1;
                    dword v22 = m_api->v35(aMakeLight, 4, 0);
                    m_api->v45(14, v22, 0, g_s10, v16->m_head.m_texHandle);
                }
            }
        }

        int i = 0;
        while (i < m_locationCount)
        {
            if (m_locations[i].type == 8 && m_locations[i].player == 0)
            {
                dword v22 = m_api->v35(aFire1, 4, 0);
                m_api->v45(14, v22, 0, aFfffffl,
                           m_locations[i].f14, m_locations[i].f18,
                           m_locations[i].f1c, m_locations[i].f20,
                           0.8f, m_locations[i].f10 * -1.0f,
                           v16->m_04);
                break;
            }
            ++i;
        }

        if (strcmp(m_27e8, "null") != 0)
        {
            m_5224 = m_api->v35(aModel_0, 2, 0);
            m_51a4 = (LAND_MODEL *)m_api->v40(m_5224);
            if (m_51a4)
            {
                m_51a4->m_head.m_texHandle = m_api->v06(1, m_27e8);
                m_51a4->m_head.m_flags |= 0x100A;
                m_51a4->m_134 = (float)v15->v19(
                    m_51a4->m_head.m_texHandle,
                    &m_51a4->m_11C[0],
                    &m_51a4->m_110[0]);
                memset(m_51a4->m_128, 0, sizeof(m_51a4->m_128));
                m_51a4->m_140 = 0.0f;
                m_51a4->m_148 = 0.0f;
                m_51a4->m_144 = -0.03f;
                m_51a4->m_150 = 0.0f;
            }
        }
        else
        {
            m_5224 = m_5228;
        }

        m_api->v46(0x11CA, m_view.handle, 0, g_s11, m_5224);
        return 1;
    }
    catch (int e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcLoadLocation);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcLoadLocation);
        throw;
    }
}

void LAND_SECTOR::loadpoint(FILE * f_id, int i)
{
    try
    {
        char String[72];
        fscanf(f_id, aS_8, String);
        m_locations[i].type = atoi(String);
        switch (m_locations[i].type)
        {
        case 2:
            ++m_52e4;
            break;
        case 5:
        case 6:
        case 7:
            ++m_52e8;
            break;
        case 3:
        case 9:
        case 10:
            m_locations[i].type = 3;
            ++m_52ec;
            break;
        default:
            break;
        }
        m_locations[i].entityId = 0;
        m_locations[i].player = 0;
        fscanf(f_id, aS_9, String);
        m_locations[i].f04 = (float)atof(String);
        fscanf(f_id, aS_10, String);
        m_locations[i].f08 = (float)atof(String);
        fscanf(f_id, aS_11, String);
        m_locations[i].f0c = (float)atof(String);
        fscanf(f_id, aS_12, String);
        m_locations[i].f10 = (float)atof(String);
        fscanf(f_id, aS_13, String);
        m_locations[i].f14 = (float)atof(String);
        fscanf(f_id, aS_14, String);
        m_locations[i].f18 = (float)atof(String);
        fscanf(f_id, aS_15, String);
        m_locations[i].f1c = (float)atof(String);
        fscanf(f_id, aS_16, String);
        m_locations[i].f20 = (float)(atof(String) + 0.07f);
        fscanf(f_id, aS_17, String);
        m_locations[i].f24 = (float)(atof(String) + 0.07f);
        fscanf(f_id, aS_18, String);
        m_locations[i].f28 = (float)(atof(String) + 0.07f);
        fscanf(f_id, aS_19, m_locations[i].name);
    }
    catch (int e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcLoadPoint);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcLoadPoint);
        throw;
    }
}

int LAND_SECTOR::LoadLocatinFile(char *)
{
    try
    {
        LAND_SECTOR_IDF idfInfo;
        m_52e4 = 0;
        m_52e8 = 0;
        m_52ec = 0;
        m_53e8 = 0;
        if (!idfInfo.Open(aResourceWorlds_1))
            return 1;

        int lookupRow = 0;
        while (strcmp(m_msgB.name, idfInfo.FindField(lookupRow, aName)) != 0)
        {
            if (++lookupRow >= idfInfo.m_recordCount)
                return 1;
        }
        if (strlen(idfInfo.FindField(lookupRow, aTown)) <= 1)
            return 1;

        char templateBuf[256];
        char nation[368];
        char fileNameBuf[336];
        float playerEra;
        sscanf(idfInfo.FindField(lookupRow, aTown_0), aS_20, templateBuf);
        strcpy(nation, idfInfo.FindField(lookupRow, aNation));
        m_53dc = atoi(nation);
        idfInfo.Close();
        if (m_msgB.name[strlen(m_msgB.name) - 1] == '_')
            m_53dc = -1;

        strcpy(fileNameBuf, aResourceWorlds_2);
        strcat(fileNameBuf, templateBuf);
        strcat(fileNameBuf, ".loc");
        FILE * dataFile = fopen(fileNameBuf, Mode);
        fscanf(dataFile, aS_22, m_2798);
        fscanf(dataFile, aS_23, m_27e8);
        fscanf(dataFile, aS_24, m_28d8);
        fscanf(dataFile, aS_25, m_2928);
        fscanf(dataFile, aS_26, m_2978);
        fscanf(dataFile, aS_27, m_29c8);
        fscanf(dataFile, aS_28, m_2a18);
        fscanf(dataFile, aS_29, m_2a68);
        fclose(dataFile);

        switch (m_msgB.type)
        {
        case 3:
            strcpy(templateBuf, m_2978);
            break;
        case 4:
            m_53e8 = 1;
            strcpy(templateBuf, m_29c8);
            break;
        case 5:
            m_53e8 = 1;
            strcpy(templateBuf, m_2a18);
            break;
        case 6:
            m_53e8 = 1;
            strcpy(templateBuf, m_2a68);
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
            if (_strcmpi(m_2928, aCave_0) == 0)
            {
                LAND_EFFECT_STATE * effectState =
                    (LAND_EFFECT_STATE *)m_service2->v29();
                effectState->m_0C = 0.0f;
                m_service2->v30();
            }
            else
            {
                LAND_MODEL * coordObject = (LAND_MODEL *)m_api->v40(
                    m_api->v35(aCoordinator_0, 0, 0));
                m_api->v35(aSky, 4, 0);
                dword sunHandle = m_api->v35(aSun, 5, 0);
                LAND_MODEL * sunModel = (LAND_MODEL *)m_api->v40(sunHandle);
                LAND_PLAYER * myPlayer = m_player;
                playerEra = (float)myPlayer->m_EC;
                m_api->v46(14, sunHandle, 0, aFfl, playerEra, 0.0f, -1);
                if (sunModel)
                    sunModel->v04(1, 0);
            }
        }

        strcpy(fileNameBuf, aResourceWorlds_3);
        strcat(fileNameBuf, templateBuf);
        strcat(fileNameBuf, ".loc");
        dataFile = fopen(fileNameBuf, aR);
        fscanf(dataFile, aS_30, m_2798);
        fscanf(dataFile, aS_31, m_27e8);
        fscanf(dataFile, aS_32, m_28d8);
        fscanf(dataFile, aS_33, m_2928);
        if (m_msgB.type == 2)
        {
            fscanf(dataFile, aS_34, m_2978);
            fscanf(dataFile, aS_35, m_29c8);
            fscanf(dataFile, aS_36, m_2a18);
            fscanf(dataFile, aS_37, m_2a68);
        }
        fscanf(dataFile, aS_38, fileNameBuf);
        m_locationCount = atoi(fileNameBuf);
        loopIndex = 0;
        while (loopIndex < m_locationCount)
        {
            loadpoint(dataFile, loopIndex);
            ++loopIndex;
        }
        fclose(dataFile);
        LoadLocation();
        LoadLocSound(m_2928);
        return 0;
    }
    catch (int e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcLoadLocFile);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcLoadLocFile);
        throw;
    }
}

void LAND_SECTOR::LoadLocSound(char * filename)
{
    try
    {
        char fileName[80];
        FILE * fileHandle;
        strcpy(fileName, aResourceWorlds_4);
        strcat(fileName, filename);
        strcat(fileName, ".snd");
        fileHandle = fopen(fileName, aR_0);
        fscanf(fileHandle, aS_39, m_sound.snd_00);
        fscanf(fileHandle, aS_40, m_sound.snd_01);
        fscanf(fileHandle, aS_41, m_sound.snd_02);
        fscanf(fileHandle, aS_42, m_sound.snd_03);
        fscanf(fileHandle, aS_43, m_sound.snd_04);
        fscanf(fileHandle, aS_44, m_sound.snd_05);
        fscanf(fileHandle, aS_45, m_sound.snd_06);
        fscanf(fileHandle, aS_46, m_sound.snd_07);
        fscanf(fileHandle, aS_47, m_sound.snd_08);
        fscanf(fileHandle, aS_48, fileName);
        m_sound.time0 = atoi(fileName);
        fscanf(fileHandle, aS_49, m_sound.snd_09);
        fscanf(fileHandle, aS_50, fileName);
        m_sound.time1 = atoi(fileName);
        fscanf(fileHandle, aS_51, m_sound.snd_10);
        fscanf(fileHandle, aS_52, m_sound.snd_11);
        fclose(fileHandle);
    }
    catch (int e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcLoadLocSound);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcLoadLocSound);
        throw;
    }
}

int LAND_SECTOR::CheckModelType(char * name)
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
        if (!idfInfo.Open(aResourceWorlds_5))
            return 0;
        modelClass = 0;
        for (loopIndex = 0; ; ++loopIndex)
        {
            if (idfInfo.m_recordCount <= loopIndex)
                break;
            if (strlen(idfInfo.FindField(loopIndex, aName_0)) <= 1)
                break;
            if (_strcmpi(idfInfo.FindField(loopIndex, aName_1), tailName) == 0)
            {
                sscanf(idfInfo.FindField(loopIndex, aClass), aS_21, tokenText);
                modelClass = atoi(tokenText);
                break;
            }
        }
        idfInfo.Close();
        return modelClass;
    }
    catch (int e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcCheckModelType);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcCheckModelType);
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
        if (!idf.Open(aResourceWorlds_6))
            return;
        {
            int v2 = 0;
            while (1)
            {
                if (v2 >= idf.m_recordCount)
                    break;
                const char * v7 = idf.FindField(v2, aName_2);
                if (!v7)
                    break;
                sscanf(idf.FindField(v2, aType), aD_0, &m_types[v2]);
                sscanf(idf.FindField(v2, aWeight), aD_1, &m_weights[v2]);
                ++v2;
            }
        }
        idf.Close();
    }
    catch (int e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcLoadGoodsWeight);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcLoadGoodsWeight);
        throw;
    }
}

long LAND_SECTOR::CalculateVirtualWeight(LAND_PLAYER * p)
{
    try
    {
        long v2 = 0;
        if (!p)
            return 0;
        for (int i = 0; i < 128; ++i)
        {
            if (m_types[i] != 1)
            {
                v2 += m_weights[i] * p->m_560[i];
            }
            else
            {
                v2 = (long)((float)m_weights[i] * (float)p->m_560[i] *
                             0.05f + (float)v2);
            }
        }
        return v2;
    }
    catch (int e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcCalcVirtualWeight);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcCalcVirtualWeight);
        throw;
    }
}
