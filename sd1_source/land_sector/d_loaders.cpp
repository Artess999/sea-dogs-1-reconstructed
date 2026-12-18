#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "LAND_SECTOR.h"

int LAND_SECTOR::Check_dlg(float x, float z, float ay)
{
    try
    {
        int i = 0;
        while (i < m_locationCount)
        {
            if ((m_locations[i].type == 5 ||
                 m_locations[i].type == 6 ||
                 m_locations[i].type == 7) &&
                m_locations[i].entityId > 0 &&
                x > m_locations[i].f14 &&
                m_locations[i].f20 + m_locations[i].f14 > x &&
                z > m_locations[i].f1c &&
                m_locations[i].f28 + m_locations[i].f1c > z)
            {
                m_targetX = m_locations[i].f04;
                m_targetY = 0.4f;
                m_targetZ = m_locations[i].f0c;
                float v16 = m_targetX - x;
                float v15 = m_targetZ - z;
                float v13 = v16 * cos(ay) - v15 * sin(ay);
                float v10 = v16 * sin(ay) + v15 * cos(ay);
                v16 = v13;
                v15 = v10;
                if (v10 > 0.0f && fabs(v13) < 0.256f)
                    return m_locations[i].entityId;
            }
            ++i;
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
        int i = 0;
        while (i < m_locationCount)
        {
            if (m_locations[i].type == mode &&
                x > m_locations[i].f14 &&
                m_locations[i].f14 + m_locations[i].f20 > x &&
                z > m_locations[i].f1c &&
                m_locations[i].f1c + m_locations[i].f28 > z)
            {
                m_api->v46(0x23E7, m_api->v42(aMan_4, 0), 0, 0);
                m_targetX = m_locations[i].f20 * 0.5f +
                            m_locations[i].f14;
                m_targetY = 0.4f;
                m_targetZ = m_locations[i].f28 * 0.5f +
                            m_locations[i].f1c;
                m_53f8 = m_locations[i].f10;
                float v19 = m_targetX - x;
                float v18 = m_targetZ - z;
                float v16 = v19 * cos(ay) - v18 * sin(ay);
                float v13 = v19 * sin(ay) + v18 * cos(ay);
                v19 = v16;
                v18 = v13;
                if (v13 > 0.0f)
                {
                    if (fabs(v16) < 0.27f)
                        return i;
                    return -1;
                }
            }
            ++i;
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
        if (m_msgB.type == 2 && m_5400 - 1 <= 6)
        {
            dword v4;
            for (int i = 0; ; ++i)
            {
                if (i >= m_locationCount)
                    break;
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
                    break;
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

int LAND_SECTOR::setzombie(long entity_id1, LAND_PLAYER * pl_ptr)
{
    (void)entity_id1;
    try
    {
        char v32[92];
        int v34 = CheckModelType(pl_ptr->m_3E8);
        int v35 = -1;
        int v30 = 1;

        if (pl_ptr->m_1C4 == 1)
        {
            int i = 0;
            for (; i < m_locationCount; ++i)
            {
                if (m_locations[i].type == 4 &&
                    strcmp(m_locations[i].name, m_5238) == 0)
                    break;
            }
            if (i >= m_locationCount)
            {
                strcpy(m_5238, aSea_2);
                m_msgA.type = 2;
            }
        }

        if (pl_ptr->m_1C4 == 1)
        {
            int j = 0;
            for (; j < m_locationCount; ++j)
            {
                if (m_locations[j].type == 4 &&
                    strcmp(m_locations[j].name, m_5238) == 0)
                {
                    strcpy(v32, pl_ptr->m_3E8);
                    if (_strcmpi(m_2928, String2) == 0)
                        strcpy(v32, aCharactersHero);
                    v30 = 0;
                    v35 = (int)m_api->v35(aMan_1, 4, 0);
                    m_api->v46(2025, (dword)v35, 0, aSslffffl,
                               strlen(v32) + 1, v32,
                               strlen(m_2928) + 1, m_2928,
                               m_5224, m_locations[j].f04, 0.0f,
                               m_locations[j].f0c, m_locations[j].f10, 0);
                    m_51a0 = (LAND_MODEL *)m_api->v40((dword)v35);
                    m_522c = 1;
                    return v35;
                }
            }
        }

        int k = 0;
        while (k < m_locationCount)
        {
            if (m_locations[k].type == v34 &&
                m_locations[k].player == 0 &&
                (unsigned int)(v34 - 2) <= 0xA)
            {
                switch (v34)
                {
                case 2:
                    v30 = 0;
                case 3:
                    if (m_msgB.type == 6)
                        v30 = 0;
                    if (m_msgB.type == 3)
                        v30 = 0;
                    strcpy(v32, pl_ptr->m_3E8);
                    v35 = (int)m_api->v35(aZombi_2, 4, 0);
                    m_api->v46(2025, (dword)v35, 0, aSslffffl_0,
                               strlen(v32) + 1, v32,
                               strlen(m_2928) + 1, m_2928,
                               m_5224, m_locations[k].f04, 0.0f,
                               m_locations[k].f0c,
                               m_locations[k].f10, v30, v34);
                    m_locations[k].player = pl_ptr;
                    m_locations[k].entityId = v35;
                    {
                        int m = 0;
                        while (m < m_locationCount)
                        {
                            if (m_locations[m].type == 3)
                            {
                                m_api->v46(0x2381, (dword)v35, 0, aFf,
                                           m_locations[m].f04,
                                           m_locations[m].f0c);
                            }
                            ++m;
                        }
                    }
                    return v35;
                case 5:
                case 6:
                case 7:
                    v35 = (int)m_api->v35(aDrunkard, 4, 0);
                    m_locations[k].entityId = v35;
                    m_api->v46(2025, (dword)v35, 0, aSlffff,
                               strlen(pl_ptr->m_3E8) + 1,
                               pl_ptr->m_3E8, (dword)v35,
                               m_locations[k].f04, m_locations[k].f08,
                               m_locations[k].f0c, m_locations[k].f10);
                    m_locations[k].player = pl_ptr;
                    return v35;
                case 11:
                case 12:
                    v30 = 0;
                    strcpy(v32, pl_ptr->m_3E8);
                    v35 = (int)m_api->v35(aZombi_1, 4, 0);
                    m_api->v46(2025, (dword)v35, 0, aSslffffll,
                               strlen(v32) + 1, v32,
                               strlen(m_2928) + 1, m_2928,
                               m_5224, m_locations[k].f04, 0.0f,
                               m_locations[k].f0c,
                               m_locations[k].f10, 0, v34);
                    m_locations[k].player = pl_ptr;
                    m_locations[k].entityId = v35;
                    return v35;
                default:
                    break;
                }
            }
            ++k;
        }
        return v35;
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

        LAND_SERVICE * v15 = (LAND_SERVICE *)m_api->v59(m_api->v50(2));
        m_5228 = m_api->v35(aModel, 2, 0);
        LAND_MODEL * v16 = (LAND_MODEL *)m_api->v40(m_5228);
        if (v16)
        {
            v16->m_texHandle = m_api->v06(1, m_2798);
            if (m_540c >= 0)
            {
                LAND_ALPHA * v18 = (LAND_ALPHA *)m_api->v46(
                    0x10001, m_540c, 0, g_s9, 0);
                v18->v00(v16->m_texHandle);
                if (v18->v05())
                    v18->v07(&v16->m_matrix[0]);
            }
            v16->m_flags |= 0x40A;
            v16->m_134 = (float)v15->v19(v16->m_texHandle,
                                          &v16->m_11C[0],
                                          &v16->m_110[0]);
            v16->m_128[0] = 0;
            v16->m_128[1] = 0;
            v16->m_128[2] = 0;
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
                    m_api->v45(14, v22, 0, g_s10, v16->m_texHandle);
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

        if (strncmp(m_27e8, aNull, 5) != 0)
        {
            m_5224 = m_api->v35(aModel_0, 2, 0);
            LAND_MODEL * v24 = (LAND_MODEL *)m_api->v40(m_5224);
            m_51a4 = v24;
            if (v24)
            {
                v24->m_texHandle = m_api->v06(1, m_27e8);
                v24->m_flags |= 0x100A;
                v24->m_134 = (float)v15->v19(v24->m_texHandle,
                                              &v24->m_11C[0],
                                              &v24->m_110[0]);
                v24->m_128[0] = 0;
                v24->m_128[1] = 0;
                v24->m_128[2] = 0;
                v24->m_140 = 0.0f;
                v24->m_148 = 0.0f;
                v24->m_144 = -0.03f;
                v24->m_150 = 0.0f;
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
        int v4 = atoi(String);
        m_locations[i].type = v4;
        switch (v4)
        {
        case 2:
            ++m_52e4;
            break;
        case 3:
        case 9:
        case 10:
            m_locations[i].type = 3;
            ++m_52ec;
            break;
        case 5:
        case 6:
        case 7:
            ++m_52e8;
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
        m_locations[i].f20 = (float)(atof(String) + 0.07);
        fscanf(f_id, aS_17, String);
        m_locations[i].f24 = (float)(atof(String) + 0.07);
        fscanf(f_id, aS_18, String);
        m_locations[i].f28 = (float)(atof(String) + 0.07);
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

int LAND_SECTOR::LoadLocatinFile(char * name)
{
    (void)name;
    try
    {
        LAND_SECTOR_IDF idf;
        m_52e4 = 0;
        m_52e8 = 0;
        m_52ec = 0;
        m_53e8 = 0;
        if (!idf.Open(aResourceWorlds_1))
            return 1;

        int v29 = 0;
        while (strcmp(m_msgB.name, idf.FindField(v29, aName)) != 0)
        {
            if (++v29 >= idf.m_recordCount)
                return 1;
        }
        if (strlen(idf.FindField(v29, aTown)) <= 1)
            return 1;

        char v31[256];
        char String[368];
        char FileName[336];
        sscanf(idf.FindField(v29, aTown_0), aS_20, v31);
        strcpy(String, idf.FindField(v29, aNation));
        m_53dc = atoi(String);
        idf.Close();
        if (m_msgB.name[strlen(m_msgB.name) - 1] == '_')
            m_53dc = -1;

        strcpy(FileName, aResourceWorlds_2);
        strcat(FileName, v31);
        strcat(FileName, g_s12);
        FILE * v6 = fopen(FileName, Mode);
        fscanf(v6, aS_22, m_2798);
        fscanf(v6, aS_23, m_27e8);
        fscanf(v6, aS_24, m_28d8);
        fscanf(v6, aS_25, m_2928);
        fscanf(v6, aS_26, m_2978);
        fscanf(v6, aS_27, m_29c8);
        fscanf(v6, aS_28, m_2a18);
        fscanf(v6, aS_29, m_2a68);
        fclose(v6);

        switch (m_msgB.type)
        {
        case 3:
            strcpy(v31, m_2978);
            break;
        case 4:
            m_53e8 = 1;
            strcpy(v31, m_29c8);
            break;
        case 5:
            m_53e8 = 1;
            strcpy(v31, m_2a18);
            break;
        case 6:
            m_53e8 = 1;
            strcpy(v31, m_2a68);
            break;
        default:
            break;
        }

        int v28 = 0;
        while (v28 < 70)
        {
            m_locations[v28].player = 0;
            ++v28;
        }

        if (m_msgB.type == 2)
        {
            if (_strcmpi(m_2928, aCave_0) == 0)
            {
                LAND_EFFECT_STATE * v26 =
                    (LAND_EFFECT_STATE *)m_service2->v29();
                v26->m_0C = 0.0f;
                m_service2->v30();
            }
            else
            {
                dword v11 = m_api->v35(aCoordinator_0, 0, 0);
                LAND_MODEL * v23 = (LAND_MODEL *)m_api->v40(v11);
                m_api->v35(aSky, 4, 0);
                dword v12 = m_api->v35(aSun, 5, 0);
                LAND_MODEL * v13 = (LAND_MODEL *)m_api->v40(v12);
                float v30 = (float)m_player->m_EC;
                m_api->v46(14, v12, 0, aFfl, v30, 0.0f, -1);
                if (v13)
                    v13->v04(1, 0);
            }
        }

        strcpy(FileName, aResourceWorlds_3);
        strcat(FileName, v31);
        strcat(FileName, g_s13);
        FILE * v14 = fopen(FileName, aR);
        fscanf(v14, aS_30, m_2798);
        fscanf(v14, aS_31, m_27e8);
        fscanf(v14, aS_32, m_28d8);
        fscanf(v14, aS_33, m_2928);
        if (m_msgB.type == 2)
        {
            fscanf(v14, aS_34, m_2978);
            fscanf(v14, aS_35, m_29c8);
            fscanf(v14, aS_36, m_2a18);
            fscanf(v14, aS_37, m_2a68);
        }
        fscanf(v14, aS_38, FileName);
        m_locationCount = atoi(FileName);
        int j = 0;
        while (j < m_locationCount)
        {
            loadpoint(v14, j);
            ++j;
        }
        fclose(v14);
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
        FILE * v3;
        char String[80];
        strcpy(String, aResourceWorlds_4);
        strcat(String, filename);
        strcat(String, g_s14);
        v3 = fopen(String, aR_0);
        fscanf(v3, aS_39, m_sound.snd_00);
        fscanf(v3, aS_40, m_sound.snd_01);
        fscanf(v3, aS_41, m_sound.snd_02);
        fscanf(v3, aS_42, m_sound.snd_03);
        fscanf(v3, aS_43, m_sound.snd_04);
        fscanf(v3, aS_44, m_sound.snd_05);
        fscanf(v3, aS_45, m_sound.snd_06);
        fscanf(v3, aS_46, m_sound.snd_07);
        fscanf(v3, aS_47, m_sound.snd_08);
        fscanf(v3, aS_48, String);
        m_sound.time0 = atoi(String);
        fscanf(v3, aS_49, m_sound.snd_09);
        fscanf(v3, aS_50, String);
        m_sound.time1 = atoi(String);
        fscanf(v3, aS_51, m_sound.snd_10);
        fscanf(v3, aS_52, m_sound.snd_11);
        fclose(v3);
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
        LAND_SECTOR_IDF idf;
        char String2[92];
        char v11[92];
        char String[92];
        int v1 = 0;
        strcpy(v11, name);
        int v2 = (int)strlen(v11);
        unsigned int v8 = v2;
        while (v2 >= 0 && v11[v2] != '\\')
            v8 = --v2;
        strcpy(String2, &v11[v2 + 1]);
        v8 = strlen(v11);
        v11[v8] = 0;
        if (!idf.Open(aResourceWorlds_5))
            return 0;
        for (int i = 0; ; ++i)
        {
            v8 = i;
            if (idf.m_recordCount <= i)
                break;
            if (strlen(idf.FindField(i, aName_0)) <= 1)
                break;
            if (_strcmpi(idf.FindField(i, aName_1), String2) == 0)
            {
                sscanf(idf.FindField(i, aClass), aS_21, String);
                v1 = atoi(String);
                break;
            }
        }
        idf.Close();
        return v1;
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
        if (idf.Open(aResourceWorlds_6))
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
            idf.Close();
        }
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
