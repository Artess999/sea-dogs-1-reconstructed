#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tacticlogic.h"

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new TACTICLOGIC;
}

TACTICLOGIC::~TACTICLOGIC()
{
    int i;
    for (i = 0; i < 8; i++)
    {
        if (g_allShips[i])
            delete g_allShips[i];
    }
    for (i = 0; i < 8; i++)
    {
        if (g_allShips[8 + i])
            delete g_allShips[8 + i];
    }
}

dword TACTICLOGIC::Init(void * api)
{
    g_api = (VAPI *)api;
    if (!api)
        return 0;

    m_88 = g_api->v59(g_api->v50(1));
    if (!m_88)
        return 0;

    m_84 = (TACTIC_WORLD *)g_api->v60((void *)-1);
    if (!m_84)
        return 0;

    m_0C = 1;
    m_84->v30(2);
    g_toolsApi = 0;
    m_font = g_api->v16(g_fontRed, g_fontWork);
    LoadNames();

    m_ship = new TACTIC_SHIP;
    g_api->v62(1, m_04, 2);
    m_playerCount = 0;
    m_enemyCount = 0;
    g_battleStarted = 0;
    return 1;
}

dword TACTICLOGIC::Execute(dword delta)
{
    (void)delta;
    return 1;
}

int TACTICLOGIC::ShowResult(int index)
{
    char Buffer[256];
    char messages[5][64];
    int v16, v17, v18, v19, v20, v21, v22, v23;
    dword elapsed, hours, rem, minutes;
    int seconds;

    memcpy(messages[0], g_msgWinAll, 57);
    memset(messages[0] + 57, 0, 7);
    memcpy(messages[1], g_msgWinFort, 56);
    memset(messages[1] + 56, 0, 8);
    memcpy(messages[2], g_msgWinShips, 57);
    memset(messages[2] + 57, 0, 7);
    memcpy(messages[3], g_msgWinBoard, 51);
    memset(messages[3] + 51, 0, 13);
    memcpy(messages[4], g_msgLose, 26);
    memset(messages[4] + 26, 0, 38);

    if (!g_resultShown)
    {
        m_84->v77(1, 0);
        v16 = 0;
        v17 = 0;
        v18 = 0;
        v19 = 0;
        v20 = 0;
        v21 = 0;
        v22 = 0;
        v23 = 0;

        long camera = (long)g_api->v42(g_cameraFollow, 0);
        if (camera > 0)
        {
            (VAPI_EVENT_OF(g_api))(g_api, 19, (dword)camera, 0, 0);
            g_api->v37((dword)camera);
        }

        elapsed = g_battleTime;
        hours = elapsed / 3600000;
        rem = elapsed - hours * 3600000;
        minutes = rem / 60000;
        rem = rem - minutes * 60000;
        seconds = rem / 1000;
        g_battleTime = rem;

        SetResultContext(g_api, m_04);
        CreateBackgroundControl(63, 11, 200.0f, 90.0f, 400.0f, 320.0f);
        CreateEditControl(512, g_resultTable, 300.0f, 105.0f, 200.0f, 24.0f,
                          0x2000);
        CreateEditControl(512, messages[index], 200.0f, 125.0f, 400.0f, 24.0f,
                          0x2000);
        CreateEditControl(512, g_shipsSunk, 220.0f, 185.0f, 200.0f, 28.0f, 0);
        CreateEditControl(512, g_shipsLost, 220.0f, 210.0f, 200.0f, 28.0f, 0);
        CreateEditControl(512, g_damageInflicted, 220.0f, 235.0f, 200.0f, 28.0f, 0);
        CreateEditControl(512, g_experienceGained, 220.0f, 260.0f, 200.0f, 28.0f, 0);
        CreateEditControl(512, g_classObtained, 220.0f, 285.0f, 200.0f, 28.0f, 0);
        sprintf(Buffer, g_timeFormat, hours, minutes, seconds);
        CreateEditControl(512, Buffer, 220.0f, 320.0f, 340.0f, 28.0f, 0);
        CreateEditControl(512, g_we, 390.0f, 150.0f, 200.0f, 28.0f, 0);
        CreateEditControl(512, g_enemy, 480.0f, 150.0f, 200.0f, 28.0f, 0);

        int i;
        for (i = 0; i < 8; i++)
        {
            TACTIC_SHIP * u = g_allShips[i];
            if (u)
            {
                v22 += u->m_state.m_518 - u->m_state.m_51C;
                v19 += u->m_body.m_1CC;
                v16 += u->m_body.m_1D0;
                if (!((byte)u->m_flags & 2))
                    ++v18;
            }
        }
        for (i = 0; i < 8; i++)
        {
            TACTIC_SHIP * u = g_allShips[8 + i];
            if (u)
            {
                v20 += u->m_state.m_518 - u->m_state.m_51C;
                v21 += u->m_body.m_1CC;
                v17 += u->m_body.m_1D0;
                if (!((byte)u->m_flags & 2))
                    ++v23;
            }
        }

        sprintf(Buffer, g_fmtD1, v23);
        CreateEditControl(512, Buffer, 390.0f, 185.0f, 200.0f, 28.0f, 0);
        sprintf(Buffer, g_fmtD2, v18);
        CreateEditControl(512, Buffer, 480.0f, 185.0f, 200.0f, 28.0f, 0);
        sprintf(Buffer, g_fmtD3, v18);
        CreateEditControl(512, Buffer, 390.0f, 210.0f, 200.0f, 28.0f, 0);
        sprintf(Buffer, g_fmtD4, v23);
        CreateEditControl(512, Buffer, 480.0f, 210.0f, 200.0f, 28.0f, 0);
        sprintf(Buffer, g_fmtD5, v22);
        CreateEditControl(512, Buffer, 390.0f, 235.0f, 200.0f, 28.0f, 0);
        sprintf(Buffer, g_fmtD6, v20);
        CreateEditControl(512, Buffer, 480.0f, 235.0f, 200.0f, 28.0f, 0);

        if (g_allShips[0] && m_playerCount > 0)
        {
            sprintf(Buffer, g_fmtDD1, v16, g_allShips[0]->m_body.m_1D0);
            CreateEditControl(512, Buffer, 390.0f, 260.0f, 200.0f, 28.0f, 0);
        }
        if (m_enemyCount > 0)
        {
            sprintf(Buffer, g_fmtD7, v17);
            CreateEditControl(512, Buffer, 480.0f, 260.0f, 200.0f, 28.0f, 0);
        }
        if (m_playerCount > 0 && g_allShips[0])
        {
            sprintf(Buffer, g_fmtDD2, v19 / m_playerCount,
                    g_allShips[0]->m_body.m_1CC);
            CreateEditControl(512, Buffer, 390.0f, 285.0f, 200.0f, 28.0f, 0);
        }
        if (m_enemyCount > 0)
        {
            sprintf(Buffer, g_fmtD8, v21 / m_enemyCount);
            CreateEditControl(512, Buffer, 480.0f, 285.0f, 200.0f, 28.0f, 0);
        }

        m_resultButton = (dword)CreateButtonControl(-1, g_close, 360.0f, 360.0f,
                                                    80.0f, 24.0f, 130);
        g_resultShown = 1;
    }
    return (int)m_resultButton;
}

dword TACTICLOGIC::Realize(dword delta)
{
    g_battleTime += delta;
    if (g_battleStarted)
    {
        int v3 = 1;
        int v18 = 1;
        int v17 = 1;
        int i;

        for (i = 0; i < 8; i++)
        {
            if (g_allShips[i] && !((byte)g_allShips[i]->m_flags & 1))
            {
                if (g_allShips[i]->m_body.m_handle > 0)
                {
                    g_api->v83((dword)g_allShips[i]->m_body.m_handle);
                    g_api->v37((dword)g_allShips[i]->m_body.m_handle);
                }
                g_allShips[i]->m_body.m_handle = -1;
            }
        }
        for (i = 0; i < 8; i++)
        {
            if (g_allShips[8 + i] && !((byte)g_allShips[8 + i]->m_flags & 1))
            {
                if (g_allShips[8 + i]->m_body.m_handle > 0)
                {
                    g_api->v83((dword)g_allShips[8 + i]->m_body.m_handle);
                    g_api->v37((dword)g_allShips[8 + i]->m_body.m_handle);
                }
                g_allShips[8 + i]->m_body.m_handle = -1;
            }
        }

        if (g_fortCannonId > 0)
        {
            if (g_allShips[0])
            {
                TACTIC_ENTITY * ent = (TACTIC_ENTITY *)g_api->v40((dword)g_fortCannonId);
                if (ent)
                {
                    TACTIC_SHIP * s = ent->m_50;
                    if (s)
                    {
                        if (s->m_body.m_1C8 != g_allShips[0]->m_body.m_1C8)
                            v18 = 0;
                    }
                }
            }
        }

        for (i = 0; i < 8; i++)
        {
            if (g_allShips[i] && ((byte)g_allShips[i]->m_flags & 2))
                v3 = 0;
        }
        for (i = 0; i < 8; i++)
        {
            if (g_allShips[8 + i] && ((byte)g_allShips[8 + i]->m_flags & 2))
                v17 = 0;
        }

        if (v3)
        {
            ShowResult(4);
            return 0;
        }

        switch (m_result.m_140)
        {
        case 0:
            if (v18 && v17)
                ShowResult(0);
            break;
        case 1:
            if (v18)
                ShowResult(1);
            break;
        case 2:
            if (v17)
                ShowResult(2);
            break;
        }
    }

    if (m_showResult)
    {
        StartBattle(m_missingName, m_oceanName);
        m_showResult = 0;
    }
    return 1;
}

dword TACTICLOGIC::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 0;
}

dword TACTICLOGIC::f5(dword a, dword b, dword c)
{
    (void)c;
    if (a == 0x100 && b == 0x1B)
    {
        dword id = g_toolsApi->v42(g_toolsTactic, 0);
        (VAPI_EVENT_OF(g_toolsApi))(g_toolsApi, 0x391, id, (dword)-1,
                                    g_fmt_l1, 0);
    }
    return 0;
}

dword TACTICLOGIC::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;
    switch (head.type)
    {
    case 0x38D:
        if (head.command == m_resultButton)
        {
            dword id = g_toolsApi->v42(g_toolsTactic2, 0);
            (VAPI_EVENT_OF(g_toolsApi))(g_toolsApi, 0x391, id, (dword)-1,
                                        g_fmt_l2, 0);
        }
        break;
    case 0x391:
        if (m_result.m_140 == message->reserved)
            ShowResult((int)message->reserved);
        break;
    case 0xBB8:
        g_toolsApi = (VAPI *)message->reserved;
        m_showResult = 1;
        memcpy(&m_result, &((TACTIC_MESSAGE_BB8 *)message)->data,
               sizeof(m_result));
        break;
    }
    return 1;
}

int TACTICLOGIC::StartBattle(const char * missingName, char * oceanName)
{
    TACTIC_IDF temp;
    if (!g_api)
        return 0;

    TACTIC_WORLD_INFO * info = (TACTIC_WORLD_INFO *)m_84->v31();
    if (!strlen(m_result.name))
    {
        strcpy(oceanName, g_ocean);
    }
    else
    {
        strcpy(oceanName, m_result.name);
    }

    wsprintfA(g_buffer, g_loading);
    (VAPI_EVENT_OF(m_84))(m_84, 24, 2, 0, g_fmt_s1, strlen(g_buffer),
                          g_buffer);
    if (m_8C && (info->flags & 1))
        m_8C->v27(2, 2);

    long id = (long)g_api->v35(g_seaSector, 0, 0);
    m_seaSectorId = id;
    if (id < 0)
    {
        wsprintfA(g_buffer, g_missingModule, missingName);
        (VAPI_EVENT_OF(m_84))(m_84, 24, 2, 0, g_fmt_s2, strlen(g_buffer),
                              g_buffer);
        ((TACTIC_WORLD3 *)m_84)->e49((dword)-1, m_CD674, 200);
        strcpy(m_error1, g_err1);
        strcpy(m_error2, g_err2);
        return 0;
    }

    TACTIC_ENTITY * ent = (TACTIC_ENTITY *)g_api->v40((dword)id);
    if (ent)
        ent->m_50 = m_ship;

    (VAPI_EVENT_OF(g_api))(g_api, 3005, (dword)m_seaSectorId, 0,
                           g_fmt_l3, m_CE020);
    (VAPI_EVENT_OF(g_api))(g_api, 3000, (dword)m_seaSectorId, 0,
                           g_fmt_s3, strlen(oceanName), oceanName);
    const char * name = (const char *)(VAPI_EVENT_OF(g_api))(
        g_api, 19, (dword)m_seaSectorId, 0, 0);
    if (name)
        strcpy(m_resultText, name);
    (VAPI_EVENT_OF(g_api))(g_api, 23, (dword)m_seaSectorId, 0,
                           g_fmt_l4, 1);
    g_api->v65((dword)m_seaSectorId);

    long fortId = (long)g_api->v42(g_fortCannon, 0);
    g_fortCannonId = fortId;
    if (fortId > 0)
    {
        TACTIC_ENTITY * fort = (TACTIC_ENTITY *)g_api->v40((dword)fortId);
        dword v16 = m_result.m_110;
        g_staticShip.m_body.m_1C8 = v16;
        if (fort)
            fort->m_50 = &g_staticShip;
        (VAPI_EVENT_OF(m_84))(m_84, 7905, (dword)g_fortCannonId, m_04,
                              g_fmt_l5, v16);
    }

    LoadShips();
    m_84->v49(2, (dword)g_api->v50(30));
    m_84->v30(4);
    return 1;
}

int TACTICLOGIC::LoadNames()
{
    int i = 0;
    char * dst;
    const char * name;
    int count;

    m_goodsCount = 0;
    m_itemsCount = 0;
    if (!m_idf.Open(g_goodsIdf))
        return 0;

    count = m_idf.m_recordCount;
    m_goodsCount = count;
    if (count > 0)
    {
        dst = &g_goods[0][0];
        do
        {
            name = m_idf.FindField(i, g_nameField1);
            if (name)
                strcpy(dst, name);
            ++i;
            dst += 32;
        }
        while (i < count);
    }
    m_idf.Close();

    if (!m_idf.Open(g_itemsIdf))
        return 0;

    count = m_idf.m_recordCount;
    m_itemsCount = count;
    i = 0;
    if (count > 0)
    {
        dst = &g_items[0][0];
        do
        {
            name = m_idf.FindField(i, g_nameField2);
            if (name)
                strcpy(dst, name);
            ++i;
            dst += 32;
        }
        while (i < count);
    }
    m_idf.Close();
    return 1;
}

int TACTICLOGIC::LoadShips()
{
    char Buffer[256];
    int i;
    char * name;
    char * field534;
    int loadedA;
    TACTIC_SHIP ** slot;

    memset(g_allShips, 0, 8 * sizeof(TACTIC_SHIP *));
    memset(g_allShips + 8, 0, 8 * sizeof(TACTIC_SHIP *));

    loadedA = 0;
    name = m_result.m_shipNamesA[0];
    slot = g_allShips;
    i = 0;
    do
    {
        if (strlen(name))
        {
            FILE * f;
            *slot = new TACTIC_SHIP;
            (*slot)->SetTables(g_goods, g_items);
            if (!*slot)
                return 0;
            (*slot)->m_flags = 3;
            sprintf(Buffer, g_resourceShips1, name);
            f = fopen(Buffer, g_mode1);
            if (!f)
                return 0;
            fread(&(*slot)->m_body.m_1CC, 4, 1, f);
            fread(&(*slot)->m_state, 0x2F0, 1, f);
            fread((*slot)->m_4B0, 0x24, 1, f);
            fclose(f);
            field534 = (*slot)->m_state.m_cannonballs;
            strcpy(field534, g_cannonballs1);
            (*slot)->m_body.m_1C8 = m_result.m_130;
            if (slot > g_allShips)
            {
                (*slot)->m_body.m_1C4 = 0;
                g_allShips[0]->AddLink(*slot);
            }
            else
            {
                (*slot)->m_body.m_1C4 = 1;
            }
            (VAPI_EVENT_OF(g_api))(g_api, 0x7D1, (dword)m_seaSectorId, m_04,
                                   g_llf1, *slot, field534, 0.3f);
            ++m_playerCount;
            ++loadedA;
            slot++;
        }
        name += 0x40;
        ++i;
    }
    while (i < 8);
    if (loadedA > 0)
        g_allShips[0]->m_links[0] = g_allShips[0];

    name = m_result.m_shipNamesB[0];
    slot = g_allShips + 8;
    i = 0;
    do
    {
        if (strlen(name))
        {
            FILE * f;
            *slot = new TACTIC_SHIP;
            (*slot)->SetTables(g_goods, g_items);
            if (!*slot)
                return 0;
            sprintf(Buffer, g_resourceShips2, name);
            f = fopen(Buffer, g_mode2);
            if (!f)
                return 0;
            fread(&(*slot)->m_body.m_1CC, 4, 1, f);
            fread(&(*slot)->m_state, 0x2F0, 1, f);
            fread((*slot)->m_4B0, 0x24, 1, f);
            fclose(f);
            field534 = (*slot)->m_state.m_cannonballs;
            strcpy(field534, g_cannonballs2);
            (*slot)->m_body.m_1C4 = 0;
            (*slot)->m_body.m_1C8 = m_result.m_134;
            (*slot)->m_flags = 3;
            (VAPI_EVENT_OF(g_api))(g_api, 0x7D1, (dword)m_seaSectorId, m_04,
                                   g_llf2, *slot, field534, 0.3f);
            ++m_enemyCount;
            slot++;
        }
        name += 0x40;
        ++i;
    }
    while (i < 8);

    (VAPI_EVENT_OF(g_api))(g_api, 2008, (dword)m_seaSectorId, m_04,
                           g_fmt_s4, 0x550, &m_result);
    g_battleStarted = 1;
    return 1;
}
