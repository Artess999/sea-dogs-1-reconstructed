#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "LAND_SECTOR.h"

__declspec(dllexport) Entity * CreateEntity(char *)
{
    return new LAND_SECTOR;
}

LAND_SECTOR::~LAND_SECTOR()
{
    if (m_path)
        delete m_path;
    if (m_540c > 0)
        m_api->v37(m_540c);
    if (m_53ec >= 0)
        m_service2->v39(m_53ec);
    if (m_53f0 >= 0)
        m_service2->v39(m_53f0);
}

dword LAND_SECTOR::Init(void * api)
{
    g_log = (void *)((LAND_API *)api)->v12();
    try
    {
        m_api = (LAND_API *)api;
        if (!api)
            return 0;

        m_service1 = (LAND_SERVICE *)m_api->v59(m_api->v50(1));
        if (!m_service1)
            return 0;

        m_service2 = (LAND_SERVICE *)m_api->v59(m_api->v50(2));
        if (!m_service2)
            return 0;
        m_service2->v15(0.2f);

        m_api->v54(m_api->v50(1));
        m_service3 = (LAND_SERVICE *)m_api->v59(m_api->v50(3));
        if (!m_service3)
            return 0;

        m_api->v62(1, m_id, 0);
        m_flags = 1;

        m_540c = m_api->v35(aAlphablender, 45, 0);

        memset(&m_rect, 0, sizeof(m_rect));
        m_rect.right = 640;
        m_rect.bottom = 480;

        m_api->v29(&m_screenW);
        OffsetRect(&m_rect, (m_screenW - m_rect.right) / 2,
                   (m_screenH - m_rect.bottom) / 2);

        m_5184 = -1;
        m_53f0 = -1;
        m_53ec = -1;
        m_528c = 0;
        m_09c = 0;
        m_490 = 0;
        m_5184 = -1;
        m_522c = 0;
        m_5230 = 0;
        m_5290 = 0;
        m_52f0 = 0;
        m_52f4 = 0;
        m_53e0 = 0;
        m_53f4 = 1;
        m_518c = 0;
        m_53fc = 0;
        m_5400 = 0;
        m_5404 = 0;
        m_5408 = 0;
        m_5818 = 0;

        LAND_GAMEINFO * info = (LAND_GAMEINFO *)m_api->v31();
        if (!info)
            return 0;

        m_path = new LAND_SECTOR_PATH(g_dirB, g_dirA, info->name);
        if (!m_path)
            return 0;
        return 1;
    }
    catch (int e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcInit);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcInit);
        throw;
    }
}

dword LAND_SECTOR::Execute(dword arg)
{
    m_api = (LAND_API *)arg;
    if (!arg)
        return 0;
    m_flags = 1;
    return 1;
}

static float CalcDistance(LAND_SECTOR * self, LAND_MODEL * z)
{
    float zz = z->m_148;
    float zx = z->m_140;
    float pz = self->m_51a0->m_148;
    float px = self->m_51a0->m_140;
    return (float)sqrt((px - zx) * (px - zx) +
                       (pz - zz) * (pz - zz));
}

dword LAND_SECTOR::Realize(dword DeltaTime)
{
    try
    {
        LAND_MODEL * obj;

        if (m_5818)
            return 1;
        if (!m_522c)
            return 1;
        if (!m_518c)
            return 1;

        m_5234 = -1;
        dword id = m_api->v42(aZombi, 0);
        for (LAND_MODEL * z = (LAND_MODEL *)m_api->v40(id); ;
             z = (LAND_MODEL *)m_api->v40(id))
        {
            if (id == (dword)-1)
                break;
            if (CalcDistance(this, z) < 0.6)
            {
                float v60 = z->m_140 - m_51a0->m_140;
                float v59 = z->m_148 - m_51a0->m_148;
                float v54 = v60 * cos(m_51a0->m_150) -
                            v59 * sin(m_51a0->m_150);
                float v53 = v60 * sin(m_51a0->m_150) +
                            v59 * cos(m_51a0->m_150);
                v60 = v54;
                v59 = v53;
                if (v53 > 0.0f && fabs(v54) < 0.25f)
                {
                    m_5234 = id;
                    break;
                }
            }
            m_5234 = -1;
            id = m_api->v43();
        }

        if (m_5234 < 0)
        {
            m_5234 = Check_dlg(m_51a0->m_140, m_51a0->m_148,
                               m_51a0->m_150);
        }

        if (m_5288 != m_5234 && m_5234 > 0)
        {
            m_5288 = m_5234;
            g_popup = m_api->v35(aWspopup, 0x200, 0);
            m_api->v46(14, g_popup, 0, aSs, 16, &g_params[0],
                       strlen(aGorodCff_0) + 1, aGorodCff);
            m_api->v46(0x238C, m_5234, 0, g_s1, m_api->v42(aMan, 0));
            int j = 0;
            while (j < m_locationCount &&
                   m_5234 != m_locations[j].entityId)
                ++j;
            strcpy(m_526a, m_locations[j].player->m_178);
            wsprintfA(g_buffer, aS, m_526a);
            m_api->v46(13, g_popup, 0, aS_0,
                       strlen(g_buffer) + 1, g_buffer);
            m_api->v46(0x24, g_popup, 0, aLll, 0, 300, 300);
        }

        if (m_5234 < 0 && g_popup > 0)
        {
            m_api->v46(0x2397, m_5288, 0, g_s2, 1);
            m_5288 = -1;
            if (!m_5230)
            {
                m_api->v46(12, g_popup, 0, 0);
                g_popup = -1;
            }
        }

        int exitId = Check_exit(m_51a0->m_140, m_51a0->m_148,
                                m_51a0->m_150, 1);
        if (exitId != m_5184)
        {
            m_5184 = exitId;
            if (exitId >= 0)
            {
                char name[20];
                strcpy(name, m_locations[exitId].name);
                m_5230 = 1;
                strcpy(m_526a, name);
                g_popup = m_api->v35(aWspopup_0, 0x200, 0);
                m_api->v46(14, g_popup, 0, aSs_0, 16, &g_params[0],
                           strlen(aGorodCff_2) + 1, aGorodCff_1);
                m_path->GetKey(g_buffer, m_526a);
                m_api->v46(13, g_popup, 0, aS_2,
                           strlen(g_buffer) + 1, g_buffer);
                m_api->v46(0x24, g_popup, 0, aLll_0, 0, 300, 300);
            }
            else
            {
                m_5230 = 0;
                m_api->v46(12, g_popup, 0, 0);
                g_popup = -1;
            }
        }

        if (m_53f4 == 1)
        {
            m_53f4 = 0;
            if (m_53e8)
            {
                LAND_EFFECT_STATE * state =
                    (LAND_EFFECT_STATE *)m_service2->v29();
                state->m_00 = 0;
                state->m_0C = 0.4f;
                state->m_scale = LAND_VECTOR3_VALUE(1.0f, 1.0f, 1.0f);
                state->m_08 = 0;
                m_service2->v30();

                m_53ec = m_service2->v38();
                if (m_53ec >= 0)
                {
                    obj = (LAND_MODEL *)m_service2->v40(m_53ec);
                    obj->m_08 = 1;
                    obj->m_color = LAND_VECTOR3_VALUE(-0.4f, 0.75f, -0.6f);
                    obj->m_c7 = 1.0f;
                    obj->m_c6 = 0.32f;
                    obj->m_scale = LAND_VECTOR3_VALUE(1.0f, 0.8f, 0.6f);
                }

                m_53f0 = m_service2->v38();
                if (m_53f0 >= 0)
                {
                    obj = (LAND_MODEL *)m_service2->v40(m_53f0);
                    obj->m_08 = 1;
                    obj->m_color = LAND_VECTOR3_VALUE(-0.4f, 1.3f, 0.3f);
                    obj->m_c7 = 1.0f;
                    obj->m_c6 = 2.0f;
                    obj->m_scale = LAND_VECTOR3_VALUE(1.0f, 0.8f, 0.6f);
                }
            }
        }

        m_52f0 += (int)DeltaTime;
        if (m_msgB.type == 3)
        {
            if (m_5400 - 1 > 1)
            {
                if (!m_53fc)
                {
                    m_service3->v01(m_sound.snd_11, 0, 1);
                    m_53fc = !m_53fc;
                }
            }
            else
            {
                if (m_52f0 > 15000)
                {
                    m_service3->v01(m_sound.snd_10, 0, 0);
                    srand((unsigned)GetTickCount());
                    m_52f0 = rand() % 5000;
                }
            }
        }
        if (m_msgB.type == 2)
        {
            if (m_52f4)
            {
                if (!m_53fc)
                {
                    m_service3->v01(m_sound.snd_07, 0, 1);
                    m_53fc = !m_53fc;
                }
                if (m_52f0 > m_sound.time1)
                {
                    m_service3->v01(m_sound.snd_09, 0, 0);
                    srand((unsigned)GetTickCount());
                    m_52f0 = rand() % (m_sound.time1 / 10);
                }
            }
            else
            {
                if (!m_53fc)
                {
                    m_service3->v01(m_sound.snd_06, 0, 1);
                    m_53fc = !m_53fc;
                }
                if (m_52f0 > m_sound.time0)
                {
                    m_service3->v01(m_sound.snd_08, 0, 0);
                    srand((unsigned)GetTickCount());
                    m_52f0 = rand() % (m_sound.time0 / 10);
                }
            }
        }
        return 1;
    }
    catch (int e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcExecute);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcExecute);
        throw;
    }
}

dword LAND_SECTOR::f4(dword, dword)
{
    return 0;
}

dword LAND_SECTOR::f5(dword, dword, dword)
{
    try
    {
        LAND_SECTOR_IDF idf;
        return 1;
    }
    catch (int e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcProcDword);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcProcDword);
        throw;
    }
}

struct LAND_MESSAGE_FULL
{
    MESSAGE_HEAD head;       // +0x00
    dword first;             // +0x10
    byte  data[0x48];        // +0x14
};

dword LAND_SECTOR::ProcessMessage(MESSAGE * message)
{
    try
    {
        LAND_API * ev;
        LAND_SECTOR_IDF idfText;
        LAND_API * evText;
        char musicData[268];
        int capNum;
        long idNode;
        dword firstVal;
        MESSAGE_HEAD msgHeader;
        LAND_MODEL * objMax;
        dword * payloadCode;
        LAND_PLAYER * playerPtr;
        LAND_API * evMenu;
        int shipRec;
        char * keyRef;
        LAND_MODEL * fieldModel;
        const char * fieldKey;

        if (!message)
            return 0;

        payloadCode = (dword *)message;
        msgHeader = *(MESSAGE_HEAD *)payloadCode;
        payloadCode += 4;

        switch ((int)msgHeader.type)
        {
        case 23:
        {
            m_service2->v15(0.2f);
            m_53fc = 0;
            m_api->v77(2, 0);
            objMax = (LAND_MODEL *)m_api->v40(m_5198);
            if (objMax)
                objMax->v05(0x100, 0x116, 0);
            if (m_53dc < 0)
                break;
            if (!idfText.Open(FileName))
                return (dword)-1;
            fieldKey = idfText.FindField(m_53dc, aTownMusic);
            if (fieldKey)
                sscanf(fieldKey, aS_3, musicData);
            idfText.Close();
            ev = 0;
            ev = (LAND_API *)m_api->v60((dword)-1);
            if (!ev)
                return 1;
            ev->v46(517, 5, 0, aSll, strlen(musicData) + 1,
                    musicData, 10, 700);
            break;
        }
        case 19:
            m_5188 = (dword)aZombi_0;
            return (dword)aZombi_0;
        case 2001:
        {
            if (!m_518c)
                break;
            m_5400++;
            playerPtr = (LAND_PLAYER *)(*payloadCode++);
            idNode = setzombie(idNode, playerPtr);
            objMax = (LAND_MODEL *)m_api->v40((dword)idNode);
            if (objMax)
                objMax->m_50 = (dword)playerPtr;
            return (dword)idNode;
        }
        case 2010:
            m_api->v46(0x2397, m_api->v42(aMan_2, 0), 0, g_s6, 1);
            m_api->v46(0x2397, m_api->v42(m_28d8, 0), 0, g_s7, 1);
            m_api->v46(0x77F, m_api->v42(aMan_3, 0), 0, g_s8, 0);
            m_5818 = 0;
            break;
        case 2004:
            if (m_msgB.name[strlen(m_msgB.name) - 1] == '_')
                setfantom();
            break;
        case 2009:
            firstVal = *payloadCode++;
            memcpy(&m_msgA, payloadCode, 0x48);
            payloadCode += 0x12;
            switch (m_msgA.type)
            {
            case 2:
                strcpy(m_5238, aSea_3);
                break;
            case 3:
                strcpy(m_5238, aTavern);
                break;
            case 4:
                strcpy(m_5238, aStore);
                break;
            case 5:
                strcpy(m_5238, aShipyard);
                break;
            case 6:
                strcpy(m_5238, aTownhall);
                break;
            default:
                strcpy(m_5238, aSea);
                m_msgA.type = 2;
                break;
            }
            break;
        case 3005:
            playerPtr = m_player;
            break;
        case 3000:
        {
            m_5818 = 0;
            firstVal = *payloadCode++;
            memcpy(&m_msgB, payloadCode, 0x48);
            payloadCode += 0x12;
            LoadGoodsWeight();
            if (LoadLocatinFile(m_msgB.name))
                m_518c = 0;
            else
                m_518c = 1;
            m_5290 = 0;
            if (m_msgB.type != 2)
            {
                strcpy(m_5238, aSea_0);
                m_msgA.type = 2;
            }
            if (m_msgB.name[strlen(m_msgB.name) - 1] == '_')
                m_53dc = -1;
            break;
        }
        case 2944:
        {
            if (m_5230)
            {
                if (g_popup > 0)
                {
                    m_api->v46(12, g_popup, 0, 0);
                    g_popup = -1;
                }
                m_5818 = 1;
                evMenu = (LAND_API *)m_api->v60((dword)-1);
                if (evMenu)
                {
                    memcpy(&m_msgC, &m_msgB, 0x48);
                    if (!_strcmpi(m_526a, aTavern_0))
                        m_msgC.type = 3;
                    if (!_strcmpi(m_526a, aStore_0))
                        m_msgC.type = 4;
                    if (!_strcmpi(m_526a, aShipyard_0))
                        m_msgC.type = 5;
                    if (!_strcmpi(m_526a, aTownhall_0))
                        m_msgC.type = 6;
                    if (!_strcmpi(m_526a, aStreet))
                        m_msgC.type = 2;
                    if (!_strcmpi(m_526a, aSea_1))
                    {
                        m_msgC.type = 1;
                        playerPtr = m_player;
                        capNum = CalculateVirtualWeight(playerPtr);
                        if (idfText.Open(aResourceWorlds_0))
                        {
                            shipRec = idfText.FindRecord(String1,
                                                         playerPtr->m_4F8);
                            if (shipRec >= 0)
                            {
                                sscanf(idfText.FindField(shipRec, aCapacity),
                                       aD, &m_5810);
                            }
                            if (m_5810 < capNum)
                            {
                                g_popup = m_api->v35(aWspopup_1, 0x200, 0);
                                m_api->v46(14, g_popup, 0, aSs_1, 16,
                                           &g_params[0],
                                           strlen(aGorodCff_4) + 1,
                                           aGorodCff_3);
                                keyRef = m_path->GetKey(aTownOverload1);
                                m_api->v46(13, g_popup, 0, aS_5,
                                           strlen(keyRef) + 1, keyRef);
                                keyRef = m_path->GetKey(aTownOverload2);
                                m_api->v46(13, g_popup, 0, aS_6,
                                           strlen(keyRef) + 1, keyRef);
                                m_api->v46(0x24, g_popup, 0, aLll_1, 0, 300,
                                           300);
                                idfText.Close();
                                m_5818 = 0;
                                break;
                            }
                        }
                    }
                    m_api->v46(0x23FB, m_api->v42(aMan_0, 0), 0, g_s3, 0);
                }
            }
            if (m_5234 > 0)
            {
                evText = (LAND_API *)m_api->v60((dword)-1);
                if (evText)
                {
                    fieldModel = (LAND_MODEL *)m_api->v40(m_5234);
                    if (fieldModel)
                        evText->v46(0xBC1, 5, fieldModel->m_50, 0);
                    m_api->v46(0x238C, m_api->v42(m_28d8, 0), 0, g_s4,
                               m_5234);
                    m_api->v46(0x238C, m_api->v42(aMan_5, 0), 0, g_s5, 1);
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
            evText = (LAND_API *)m_api->v60((dword)-1);
            evText->v46(8000, 5, 0, aS_7, 72, m_msgC.name);
            evText->v46(3010, 5, 0, 0);
            break;
        }
        default:
            break;
        }
        return 0;
    }
    catch (int e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcProcDword2);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcProcDword2);
        throw;
    }
}
