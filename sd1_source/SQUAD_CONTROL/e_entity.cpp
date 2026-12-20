#include <windows.h>
#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    (void)name;
    return new SQUAD_CONTROL;
}

dword SQUAD_CONTROL::Init(void *apiPtr)
{
    m_api = (VAPI *)apiPtr;
    if (!m_api)
        return 0;
    g_logObject = m_api->v12();
    try
    {
        m_dispatch = (SQC_DISPATCH *)m_api->v60(0xFFFFFFFF);
        if (!m_dispatch)
            return 0;
        m_66840 = 0;
        g_keyTable = (void *)((VAPI_EVENT_OF(m_dispatch))(m_dispatch, 0xBD4, 3, 0, 0));
        m_service2 = (SERVICE *)m_api->v59(m_api->v50(), 2);
        if (!m_service2)
            return 0;
        m_service3 = (SERVICE *)m_api->v59(m_api->v50(), 3);
        if (!m_service3)
            return 0;
        m_flags |= 1;
        m_playerShip = (SQC_SHIP_OBJECT *)((VAPI_EVENT_OF(m_dispatch))(m_dispatch, 0xBC5, 5, m_04, 0));
        m_66820 = (dword)m_playerShip;
        m_rebuildList = 0;
        m_658A0 = 0;
        m_6682C = 0;
        m_66830 = 1;
        m_shipCount = 0;
        m_65898 = 1;
        m_api->v64(1, m_04, 1, 15, 4);
        m_api->v64(1, m_04, 2, 15, 4);
        m_api->v64(1, m_04, 1, 15, 8);
        m_api->v64(1, m_04, 2, 15, 8);
        m_api->v62(0, m_04, 0);
        m_shipInfo.Init(m_api, m_service2);
        m_shipInfo.SetSystem((SQC_SYSTEM *)m_playerShip);
        m_command.Setup(m_api, m_service2);
        m_command.SetText(g_sqzInfoText[0]);
        m_actionIcons[0].Setup(m_api, m_service2, aFollowme);
        m_actionIcons[1].Setup(m_api, m_service2, aDestroy);
        m_actionIcons[2].Setup(m_api, m_service2, aBoard);
        m_actionIcons[3].Setup(m_api, m_service2, aRunaway);
        m_commandIcons[0].Setup(m_api, m_service2, aMap2);
        m_commandIcons[1].Setup(m_api, m_service2, aTown);
        m_commandIcons[2].Setup(m_api, m_service2, aBoard_0);
        m_commandIcons[3].Setup(m_api, m_service2, aChase);
        m_commandIcons[4].Setup(m_api, m_service2, aAssault);

        RECT rc;
        rc.left = 0;
        rc.top = 0;
        rc.right = 64;
        rc.bottom = 50;
        OffsetRect(&rc, 5, 5);
        RECT texRect;
        texRect.left = 0;
        texRect.top = 0;
        texRect.right = 64;
        texRect.bottom = 64;
        RECT srcRect;
        srcRect.left = 0;
        srcRect.top = 0;
        srcRect.right = 64;
        srcRect.bottom = 50;
        int tex = m_service2->v06(aIconsTimeATf);
        m_quadTime.SetupEx(tex, rc, m_service2, texRect, srcRect);

        rc.left = 0;
        rc.top = 0;
        rc.right = 30;
        rc.bottom = 16;
        OffsetRect(&rc, 48, 42);

        m_66828 = 0;
        m_actionIcons[0].SetActive(1);
        m_66834 = 0;
        m_66838 = 0;
        if (m_playerShip)
        {
            for (int i = 0; i < 3; ++i)
            {
                if (m_playerShip->GetByNameB(g_glassNames[i]))
                {
                    m_66834 = 1;
                    break;
                }
            }
            m_66838 = m_playerShip->m_4B9;
        }

        m_6683C = m_api->v35(aMarker, 128, 0);
        SQC_GAME_INFO *info = (SQC_GAME_INFO *)m_api->v31();
        if (!info)
            return 0;

        SQC_PATH *path = new SQC_PATH(g_sqzPathExtraB, g_sqzPathExtraA, info->m_74);
        if (!path)
            return 0;
        char buffer[256];

        for (int i = 0; i < 4; ++i)
        {
            g_sqzMsgText[i][0] = 0;
            path->GetString(g_sqzMsgText[i], g_actionNames[i]);
        }
        for (int j = 0; j < 5; ++j)
        {
            g_sqzInfoText[j][0] = 0;
            path->GetString(g_sqzInfoText[j], g_commandNames[j]);
        }
        m_command.SetText(g_sqzInfoText[0]);
        path->GetString(buffer, aInfoBar);
        m_shipInfo.SetFormat(buffer);
        delete path;
        return 1;
    }
    catch (int e)
    {
        ((LOG *)g_logObject)->v01(&e);
        ((LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::Init(void * _API)");
        throw;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::Init(void * _API)");
        throw;
    }
}

dword SQUAD_CONTROL::ProcessMessage(MESSAGE *message)
{
    try
    {
        if (message)
        {
            MESSAGE_HEAD head = message->head;
            if (head.type == 0x0E)
            {
                DelAllShips();
                AddAllShips();
                m_selectedIndex = FindPlayerIndex();
            }
            else if (head.type == 0x15)
            {
                if (head.command == 1)
                {
                    long shipId = (long)message->argument;
                    AddShip(shipId);
                }
                else if (head.command == 2)
                {
                    long shipId = (long)message->argument;
                    DelShip(shipId);
                }
            }
        }
    }
    catch (int e)
    {
        ((LOG *)g_logObject)->v01(&e);
        ((LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::ProcessMessage(LPBYTE pMData)");
        throw;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::ProcessMessage(LPBYTE pMData)");
        throw;
    }
    return 0;
}

dword SQUAD_CONTROL::Realize(dword delta)
{
    (void)delta;
    try
    {
        if (!m_rebuildList)
            return 0;
        m_rebuildList = 0;
        for (int idx = 0; idx < m_shipCount; ++idx)
        {
            if (m_entries[idx].m_ship)
                continue;
            SQC_ENTITY *ent = (SQC_ENTITY *)m_api->v40(m_entries[idx].m_shipId);
            if (!ent)
            {
                DelShip(m_entries[idx].m_shipId);
                continue;
            }
            m_entries[idx].m_ship = ent->m_50;
            if (!m_entries[idx].m_ship)
            {
                m_rebuildList = 1;
                continue;
            }
            m_entries[idx].m_ship->m_id = m_entries[idx].m_shipId;
            m_entries[idx].m_data.Init(m_entries[idx].m_ship, m_service2, m_api);
            RECT rcA;
            rcA.left = 0;
            rcA.top = 0;
            rcA.right = 64;
            rcA.bottom = 21;
            RECT rcB;
            rcB.left = 0;
            rcB.top = 0;
            rcB.right = 64;
            rcB.bottom = 64;
            RECT rcC;
            rcC.left = 0;
            rcC.top = 0;
            rcC.right = 64;
            rcC.bottom = 20;
            int tex = m_service2->v06(aIconsShipStatu);
            m_entries[idx].m_icon.SetupEx(m_entries[idx].m_ship, tex, rcA, m_service2, rcB, rcC);

            if (m_playerShip)
            {
                if (m_playerShip == m_entries[idx].m_ship)
                {
                    m_entries[idx].m_state = 1;
                    m_selectedIndex = idx;
                    m_entries[idx].m_data.SetSelected(1);
                    m_entries[idx].m_icon.SetState(1);
                    m_entries[idx].m_icon.m_healthChecks = 1;
                    if (m_selectedIndex < 0)
                    {
                        m_selectedIndex = idx;
                        continue;
                    }
                }
                else if (m_playerShip->FindSquadMember((long)m_entries[idx].m_ship) >= 0)
                {
                    m_entries[idx].m_state = 1;
                    m_entries[idx].m_icon.m_healthChecks = 1;
                }
                else
                {
                    m_entries[idx].m_state = 0;
                }
            }
        }
    }
    catch (int e)
    {
        ((LOG *)g_logObject)->v01(&e);
        ((LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::Execute(DWORD DeltaTime)");
        throw;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::Execute(DWORD DeltaTime)");
        throw;
    }
    return 0;
}

dword SQUAD_CONTROL::f5(dword iMsg, dword wParam, dword lParam)
{
    (void)lParam;
    try
    {
        UpdateCommandState();
        if (iMsg == 0x100)
        {
            if (wParam == 27)
            {
                m_65898 = 1;
                (VAPI_EVENT_OF(m_api))(m_api, 14, m_6683C, 0, aLb_0, -1, 0);
                SetSquadActive(0);
            }
            else
            {
                if (wParam == 'g')
                    m_66840 = (m_66840 == 0);
                switch (((SQC_KEY_TABLE *)g_keyTable)->Find(0, wParam))
                {
                    case 12:
                        switch (m_65898)
                        {
                            case 1:
                                ActivateSelection();
                                break;
                            case 3:
                                SelectNextShip();
                                break;
                            case 4:
                                CycleActionNext();
                                break;
                            case 5:
                                CycleCommandNext();
                                break;
                            default:
                                return 0;
                        }
                        break;
                    case 13:
                        SetSquadActive(1);
                        switch (m_65898)
                        {
                            case 1:
                                if (m_entries[m_selectedIndex].m_ship == m_playerShip)
                                {
                                    m_65898 = 5;
                                    m_command.SetText(g_sqzInfoText[m_66828]);
                                }
                                else
                                {
                                    m_65898 = 4;
                                    m_command.SetText(g_sqzMsgText[m_entries[m_selectedIndex].m_data.m_334]);
                                }
                                SetSquadActive(1);
                                break;
                            case 3:
                            {
                                (VAPI_EVENT_OF(m_api))(m_api, 14, m_6683C, 0, aLb, -1, 0);
                                m_65898 = 1;
                                SetSquadActive(0);
                                int v21 = m_selectedIndex;
                                if (v21 != FindPlayerIndex())
                                {
                                    SQC_ENTRY &e = m_entries[v21];
                                    if (e.m_data.m_334 == 1)
                                    {
                                        SQC_SHIP_OBJECT *target = (SQC_SHIP_OBJECT *)e.m_data.m_338;
                                        if (target)
                                            (VAPI_EVENT_OF(m_api))(m_api, 2007, e.m_shipId, m_04, aLl_2, 5,
                                                                   target->m_id);
                                    }
                                    else if (e.m_data.m_334 == 2)
                                    {
                                        SQC_SHIP_OBJECT *target = (SQC_SHIP_OBJECT *)e.m_data.m_338;
                                        if (target)
                                            (VAPI_EVENT_OF(m_api))(m_api, 2007, e.m_shipId, m_04, aLl_6, 5,
                                                                   target->m_id);
                                    }
                                }
                                int v25 = m_selectedIndex;
                                if (v25 == FindPlayerIndex() && m_66828 == 3)
                                {
                                    SQC_SHIP_OBJECT *target = (SQC_SHIP_OBJECT *)m_entries[v25].m_data.m_338;
                                    if (target)
                                    {
                                        SQC_ENTITY *ent = (SQC_ENTITY *)m_api->v40(target->m_id);
                                        if (ent)
                                        {
                                            (VAPI_EVENT_OF(m_api))(m_api, 17, 0, 2, aS_11, strlen(aSkipTime_0) + 1,
                                                                   aSkipTime);
                                            dword v27 = m_api->v05(aShip_0, aShip);
                                            if (ent->m_08 == v27)
                                                (VAPI_EVENT_OF(m_api))(m_api, 2007, 3, 0, aLl_3, 8, target->m_id);
                                            else
                                                (VAPI_EVENT_OF(m_api))(m_api, 2007, 3, 0, aLl_4, 7, (dword)-1);
                                        }
                                    }
                                }
                                break;
                            }
                            case 4:
                                switch (m_entries[m_selectedIndex].m_data.m_334)
                                {
                                    case 0:
                                    {
                                        m_65898 = 1;
                                        SetSquadActive(0);
                                        int v20 = FindPlayerIndex();
                                        if (v20 >= 0)
                                            (VAPI_EVENT_OF(m_api))(m_api, 2007, m_entries[m_selectedIndex].m_shipId,
                                                                   m_04, aLl_1, 2, m_entries[v20].m_shipId);
                                        break;
                                    }
                                    case 1:
                                    case 2:
                                        m_65898 = 3;
                                        SelectNextShip();
                                        SetSquadActive(1);
                                        break;
                                    case 3:
                                        m_65898 = 1;
                                        SetSquadActive(0);
                                        (VAPI_EVENT_OF(m_api))(m_api, 2007, m_entries[m_selectedIndex].m_shipId, m_04,
                                                               aL, 0);
                                        break;
                                    default:
                                        return 0;
                                }
                                break;
                            case 5:
                                m_65898 = 1;
                                SetSquadActive(0);
                                switch (m_66828)
                                {
                                    case 0:
                                        (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 3001, 5, 0, aSs, strlen(aMap_2) + 1,
                                                                    aMap_1, strlen(aMap_0) + 1, aMap);
                                        (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 3022, 5, 0, aS_5,
                                                                    strlen(aGotomap_0) + 1, aGotomap);
                                        break;
                                    case 1:
                                    {
                                        SQC_SHIP_OBJECT *ship = m_playerShip;
                                        if (ship)
                                        {
                                            dword flags = ship->m_94;
                                            if (flags & 2)
                                            {
                                                int eventBuf[18];
                                                memcpy(eventBuf, ship->m_468, sizeof(eventBuf));
                                                eventBuf[16] = 2;
                                                (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 8000, 5, 0, aS_6, 72, eventBuf);
                                                (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 3010, 5, 0, 0);
                                                (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 3022, 5, 0, aS_7,
                                                                            strlen(aGototown_4) + 1, aGototown_3);
                                            }
                                        }
                                        break;
                                    }
                                    case 2:
                                    {
                                        SQC_SHIP_OBJECT *ship = m_playerShip;
                                        SQC_SHIP_OBJECT *target = ship ? ship->m_98 : 0;
                                        (VAPI_EVENT_OF(m_api))(m_api, 17, 0, 2, aS_8, strlen(aAbordageLoader_2) + 1,
                                                               aAbordageLoader_1);
                                        (VAPI_EVENT_OF(m_api))(m_api, 14, 3, 0, aLl_0, ship->m_id,
                                                               target ? target->m_id : 0);
                                        m_service3->v01(aGotoboard_0, 0, 0);
                                        break;
                                    }
                                    case 3:
                                        m_65898 = 3;
                                        SelectNextShip();
                                        SetSquadActive(1);
                                        break;
                                    case 4:
                                    {
                                        m_65898 = 1;
                                        SQC_SHIP_OBJECT *ship = m_playerShip;
                                        if (ship)
                                        {
                                            dword flags = ship->m_94;
                                            if (flags & 0x10)
                                            {
                                                int eventBuf[18];
                                                memcpy(eventBuf, ship->m_468, sizeof(eventBuf));
                                                eventBuf[16] = 8;
                                                (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 8000, 5, 0, aS_9, 72, eventBuf);
                                                (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 3010, 5, 0, 0);
                                                (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 3022, 5, 0, aS_10,
                                                                            strlen(aGototown_6) + 1, aGototown_5);
                                            }
                                        }
                                        break;
                                    }
                                    default:
                                        return 0;
                                }
                                break;
                            default:
                                return 0;
                        }
                        break;
                    case 14:
                    {
                        SQC_SHIP_OBJECT *ship = m_playerShip;
                        if (ship)
                        {
                            dword flags = ship->m_94;
                            if (flags & 4)
                            {
                                SQC_SHIP_OBJECT *target = ship->m_98;
                                dword v31 = (VAPI_EVENT_RET_OF(m_api))(m_api, 2007, ship->m_id, 0, aLl_5, 5,
                                                                       target ? target->m_id : 0);
                                dword id = m_api->v42(aPlane, 0);
                                SQC_OBJECT_IFACE *plane = (SQC_OBJECT_IFACE *)m_api->v40(id);
                                if (plane)
                                    plane->v06(v31);
                                (VAPI_EVENT_OF(m_api))(m_api, 17, 0, 2, aS_0, strlen(aAbordageLoader_0) + 1,
                                                       aAbordageLoader);
                                (VAPI_EVENT_OF(m_api))(m_api, 14, 3, 0, aLl, ship->m_id, target ? target->m_id : 0);
                                m_service3->v01(aGotoboard, 0, 0);
                            }
                            else if ((flags & 2) && (flags & 0x40))
                            {
                                int eventBuf[18];
                                memcpy(eventBuf, ship->m_468, sizeof(eventBuf));
                                eventBuf[16] = 2;
                                (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 8000, 5, 0, aS_1, 72, eventBuf);
                                (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 3010, 5, 0, 0);
                                (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 3022, 5, 0, aS_2, strlen(aGototown_0) + 1,
                                                            aGototown);
                            }
                            else if ((flags & 0x10) && (flags & 0x40))
                            {
                                int eventBuf[18];
                                memcpy(eventBuf, ship->m_468, sizeof(eventBuf));
                                eventBuf[16] = 8;
                                (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 8000, 5, 0, aS_3, 72, eventBuf);
                                (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 3010, 5, 0, 0);
                                (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 3022, 5, 0, aS_4, strlen(aGototown_2) + 1,
                                                            aGototown_1);
                            }
                        }
                        break;
                    }
                    case 19:
                    {
                        dword v5 = m_66838 + 1;
                        m_66838 = v5;
                        if (v5 >= 3)
                            m_66838 = 0;
                        SQC_SHIP_OBJECT *ship = m_playerShip;
                        dword v8 = (m_66838 << 8) | (ship->m_4B8 & 0xFFFF00FF);
                        if (ship)
                            ship->m_4B8 = v8;
                        break;
                    }
                    case 21:
                        m_66840 = 1;
                        break;
                    case 42:
                        switch (m_65898)
                        {
                            case 3:
                                SelectOtherPrev();
                                break;
                            case 4:
                                CycleActionPrev();
                                break;
                            case 5:
                                CycleCommandPrev();
                                break;
                        }
                        break;
                    case 43:
                        switch (m_65898)
                        {
                            case 3:
                                SelectNextShip();
                                break;
                            case 4:
                                CycleActionNext();
                                break;
                            case 5:
                                CycleCommandNext();
                                break;
                        }
                        break;
                    default:
                        return 0;
                }
            }
        }
        else if (iMsg == 0x101 && ((SQC_KEY_TABLE *)g_keyTable)->Find(0, wParam) == 21)
        {
            m_66840 = 0;
        }
    }
    catch (int e)
    {
        ((LOG *)g_logObject)->v01(&e);
        ((LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)");
        throw;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)");
        throw;
    }
    return 0;
}

dword SQUAD_CONTROL::f4(dword delta, dword code)
{
    (void)delta;
    (void)code;
    int v30;
    SQC_SHIP_OBJECT *player;
    RECT v32;
    int i;
    int v34[4];
    RECT v35;
    RECT rc;
    int v37[8];
    BOOL v38;
    int v39[4];
    RECT v40;
    dword flags;
    int size[2];
    try
    {
        if (m_66840)
            return 0;

        v39[0] = 23;
        v39[1] = 27;
        v39[2] = 18;
        v39[3] = 17;
        v34[0] = 8;
        v34[1] = 0;
        v34[2] = 1;
        v34[3] = 1;
        for (i = 0; i < 4; ++i)
        {
            v37[i + 4] = (int)m_service2->v28(v39[i], (dword *)&v37[i]);
            m_service2->v27(v39[i], v34[i]);
        }
        m_service2->v27(23, 8);
        m_service2->v27(27, 0);

        player = m_playerShip;
        flags = player->m_94;
        v38 = 0;
        if ((flags & 2) != 0 && (flags & 0x40) != 0)
            v38 = 1;
        if ((flags & 4) != 0)
            v38 = 1;
        if ((flags & 0x10) != 0 && (flags & 0x40) != 0)
            v38 = 1;

        m_api->v29(size);
        v40.left = 5;
        v40.bottom = size[1] - 5;
        v40.right = 69;
        v40.top = size[1] - 55;
        v35.left = 5;
        v35.top = size[1] - 55;
        v35.right = 69;
        v35.bottom = size[1] - 5;
        rc.left = 5;
        rc.top = size[1] - 55;
        rc.right = 69;
        rc.bottom = size[1] - 5;

        if (m_65898 == 1)
        {
            v30 = 0;
            for (i = 0; i < m_shipCount; ++i)
            {
                if (!m_entries[i].m_state)
                    ++v30;
            }
            OffsetRect(&rc, size[0] - 66 * v30 - 5, 0);
            for (i = 0; i < m_shipCount; ++i)
            {
                if (m_entries[i].m_ship == m_playerShip)
                {
                    memset(&v32, 0, sizeof(v32));
                    v32.right = 64;
                    v32.bottom = 20;
                    OffsetRect(&v32, v35.left, v35.top - 22);
                    m_entries[i].m_data.Draw(&v35);
                    m_entries[i].m_icon.SetRect(&v32);
                    OffsetRect(&v35, 66, 0);
                }
            }
            for (i = 0; i < m_shipCount; ++i)
            {
                if (!m_entries[i].m_state)
                {
                    if (m_66838 == 1)
                    {
                        memset(&v32, 0, sizeof(v32));
                        v32.right = 64;
                        v32.bottom = 20;
                        OffsetRect(&v32, rc.left, rc.top - 22);
                        m_entries[i].m_data.Draw(&rc);
                        if (m_66834)
                            m_entries[i].m_icon.SetRect(&v32);
                        OffsetRect(&rc, 66, 0);
                    }
                    continue;
                }
                if (m_entries[i].m_ship == m_playerShip)
                    continue;
                memset(&v32, 0, sizeof(v32));
                v32.right = 64;
                v32.bottom = 20;
                OffsetRect(&v32, v35.left, v35.top - 22);
                m_entries[i].m_data.Draw(&v35);
                m_entries[i].m_icon.SetRect(&v32);
                OffsetRect(&v35, 66, 0);
            }
        }
        if (!m_66838)
        {
            memset(&v40, 0, sizeof(v40));
            v40.right = 256;
            v40.bottom = 50;
            OffsetRect(&v40, size[0] - 261, size[1] - 55);
            m_shipInfo.Draw(&v40);
        }
        if (m_65898 == 4)
        {
            memset(&v32, 0, sizeof(v32));
            v32.right = 64;
            v32.bottom = 20;
            OffsetRect(&v32, 5, size[1] - 77);
            m_entries[m_selectedIndex].m_icon.SetRect(&v32);
            memset(&v40, 0, sizeof(v40));
            v40.right = 64;
            v40.bottom = 50;
            OffsetRect(&v40, 5, size[1] - 55);
            m_entries[m_selectedIndex].m_data.Draw(&v40);
            memset(&v40, 0, sizeof(v40));
            v40.right = 64;
            v40.bottom = 50;
            OffsetRect(&v40, 71, size[1] - 55);
            for (i = 0; i < 4; ++i)
            {
                m_actionIcons[i].Draw(&v40);
                OffsetRect(&v40, 66, 0);
            }
        }
        if (m_65898 == 5)
        {
            memset(&v32, 0, sizeof(v32));
            v32.right = 64;
            v32.bottom = 20;
            OffsetRect(&v32, 5, size[1] - 77);
            m_entries[m_selectedIndex].m_icon.SetRect(&v32);
            memset(&v40, 0, sizeof(v40));
            v40.right = 64;
            v40.bottom = 50;
            OffsetRect(&v40, 5, size[1] - 55);
            m_entries[m_selectedIndex].m_data.Draw(&v40);
            memset(&v40, 0, sizeof(v40));
            v40.right = 64;
            v40.bottom = 50;
            OffsetRect(&v40, 71, size[1] - 55);
            player = m_playerShip;
            for (i = 0; i < 5; ++i)
            {
                if (player)
                {
                    v38 = 0;
                    flags = player->m_94;
                    switch (i)
                    {
                        case 0:
                            if (flags & 1)
                                v38 = 1;
                            break;
                        case 1:
                            if ((flags & 2) && (flags & 0x40))
                                v38 = 1;
                            break;
                        case 2:
                            if (flags & 4)
                                v38 = 1;
                            break;
                        case 3:
                            if (CountInactive())
                                v38 = 1;
                            break;
                        case 4:
                            if ((flags & 0x10) && (flags & 0x40))
                                v38 = 1;
                            break;
                        default:
                            break;
                    }
                }
                if (!v38)
                    continue;
                m_commandIcons[i].Draw(&v40);
                OffsetRect(&v40, 66, 0);
            }
        }
        if (m_65898 == 3)
        {
            memset(&v32, 0, sizeof(v32));
            v32.right = 64;
            v32.bottom = 20;
            OffsetRect(&v32, 5, size[1] - 77);
            m_entries[m_selectedIndex].m_icon.SetRect(&v32);
            memset(&v40, 0, sizeof(v40));
            v40.right = 64;
            v40.bottom = 50;
            OffsetRect(&v40, 5, size[1] - 55);
            m_entries[m_selectedIndex].m_data.Draw(&v40);
            memset(&v40, 0, sizeof(v40));
            v40.right = 64;
            v40.bottom = 50;
            OffsetRect(&v40, 71, size[1] - 55);
            if (m_selectedIndex == FindPlayerIndex())
                m_commandIcons[m_66828].Draw(&v40);
            else
                m_actionIcons[m_entries[m_selectedIndex].m_data.m_334].Draw(&v40);
            memset(&v40, 0, sizeof(v40));
            v40.right = 64;
            v40.bottom = 50;
            OffsetRect(&v40, 140, size[1] - 55);
            for (i = 0; i < m_shipCount; ++i)
            {
                if (!m_entries[i].m_state)
                {
                    if ((dword)m_entries[i].m_ship == m_entries[m_selectedIndex].m_data.m_338)
                    {
                        m_entries[i].m_data.SetSelected(1);
                        m_entries[i].m_icon.SetState(1);
                    }
                    else
                    {
                        m_entries[i].m_data.SetSelected(0);
                        m_entries[i].m_icon.SetState(0);
                    }
                    memset(&v32, 0, sizeof(v32));
                    v32.right = 64;
                    v32.bottom = 20;
                    OffsetRect(&v32, v40.left, v40.top - 22);
                    m_entries[i].m_data.Draw(&v40);
                    if (m_66834)
                        m_entries[i].m_icon.SetRect(&v32);
                    OffsetRect(&v40, 66, 0);
                }
            }
        }
        if (m_66830)
        {
            if (m_65898 == 5 || m_65898 == 4)
            {
                memset(&v40, 0, sizeof(v40));
                v40.right = 130;
                v40.bottom = 20;
                OffsetRect(&v40, 71, size[1] - 77);
                m_command.Draw(&v40);
            }
        }
        for (i = 0; i < 4; ++i)
        {
            if (!v37[i + 4])
                m_service2->v27(v39[i], v37[i]);
        }
    }
    catch (int e)
    {
        ((LOG *)g_logObject)->v01(&e);
        ((LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::Realize(DWORD DeltaTime,long viewport_code)");
        throw;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::Realize(DWORD DeltaTime,long viewport_code)");
        throw;
    }
    return 0;
}
