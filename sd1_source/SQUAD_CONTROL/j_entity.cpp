#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new SQUAD_CONTROL;
}

dword SQUAD_CONTROL::Init(void * apiPtr)
{
    m_api = (SQC_API *)apiPtr;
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
        m_service2 = (SERVICE *)m_api->v59(m_api->v50(2));
        if (!m_service2)
            return 0;
        m_service3 = (SERVICE *)m_api->v59(m_api->v50(3));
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
        SQC_GAME_INFO * info = (SQC_GAME_INFO *)m_api->v31();
        if (!info)
            return 0;

        SQC_PATH * path = new SQC_PATH(g_sqzPathExtraB, g_sqzPathExtraA, info->m_74);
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
        ((SQC_LOG *)g_logObject)->v01(&e);
        ((SQC_LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::Init(void * _API)");
        throw;
    }
    catch (...)
    {
        ((SQC_LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::Init(void * _API)");
        throw;
    }
}

dword SQUAD_CONTROL::ProcessMessage(MESSAGE * message)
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
        ((SQC_LOG *)g_logObject)->v01(&e);
        ((SQC_LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::ProcessMessage(LPBYTE pMData)");
        throw;
    }
    catch (...)
    {
        ((SQC_LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::ProcessMessage(LPBYTE pMData)");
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
            SQC_ENTITY * ent = (SQC_ENTITY *)m_api->v40(m_entries[idx].m_shipId);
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
        ((SQC_LOG *)g_logObject)->v01(&e);
        ((SQC_LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::Execute(DWORD DeltaTime)");
        throw;
    }
    catch (...)
    {
        ((SQC_LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::Execute(DWORD DeltaTime)");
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
                            SQC_ENTRY & e = m_entries[v21];
                            if (e.m_data.m_334 == 1)
                            {
                                SQC_SHIP_OBJECT * target = (SQC_SHIP_OBJECT *)e.m_data.m_338;
                                if (target)
                                    (VAPI_EVENT_OF(m_api))(m_api, 2007, e.m_shipId,
                                        m_04, aLl_2, 5, target->m_id);
                            }
                            else if (e.m_data.m_334 == 2)
                            {
                                SQC_SHIP_OBJECT * target = (SQC_SHIP_OBJECT *)e.m_data.m_338;
                                if (target)
                                    (VAPI_EVENT_OF(m_api))(m_api, 2007, e.m_shipId,
                                        m_04, aLl_6, 5, target->m_id);
                            }
                        }
                        int v25 = m_selectedIndex;
                        if (v25 == FindPlayerIndex() && m_66828 == 3)
                        {
                            SQC_SHIP_OBJECT * target = (SQC_SHIP_OBJECT *)m_entries[v25].m_data.m_338;
                            if (target)
                            {
                                SQC_ENTITY * ent = (SQC_ENTITY *)m_api->v40(target->m_id);
                                if (ent)
                                {
                                    (VAPI_EVENT_OF(m_api))(m_api, 17, 0, 2, aS_11,
                                        strlen(aSkipTime_0) + 1, aSkipTime);
                                    dword v27 = m_api->v05(aShip_0, aShip);
                                    if (ent->m_08 == v27)
                                        (VAPI_EVENT_OF(m_api))(m_api, 2007, 3, 0, aLl_3,
                                            8, target->m_id);
                                    else
                                        (VAPI_EVENT_OF(m_api))(m_api, 2007, 3, 0, aLl_4,
                                            7, (dword)-1);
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
                                (VAPI_EVENT_OF(m_api))(m_api, 2007,
                                    m_entries[m_selectedIndex].m_shipId, m_04, aLl_1, 2,
                                    m_entries[v20].m_shipId);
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
                            (VAPI_EVENT_OF(m_api))(m_api, 2007,
                                m_entries[m_selectedIndex].m_shipId, m_04, aL, 0);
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
                            (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 3001, 5, 0, aSs,
                                strlen(aMap_2) + 1, aMap_1,
                                strlen(aMap_0) + 1, aMap);
                            (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 3022, 5, 0, aS_5,
                                strlen(aGotomap_0) + 1, aGotomap);
                            break;
                        case 1:
                        {
                            SQC_SHIP_OBJECT * ship = m_playerShip;
                            if (ship)
                            {
                                dword flags = ship->m_94;
                                if (flags & 2)
                                {
                                    int eventBuf[18];
                                    memcpy(eventBuf, ship->m_468, sizeof(eventBuf));
                                    eventBuf[16] = 2;
                                    (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 8000, 5, 0, aS_6,
                                        72, eventBuf);
                                    (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 3010, 5, 0, 0);
                                    (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 3022, 5, 0, aS_7,
                                        strlen(aGototown_4) + 1, aGototown_3);
                                }
                            }
                            break;
                        }
                        case 2:
                        {
                            SQC_SHIP_OBJECT * ship = m_playerShip;
                            SQC_SHIP_OBJECT * target = ship ? ship->m_98 : 0;
                            (VAPI_EVENT_OF(m_api))(m_api, 17, 0, 2, aS_8,
                                strlen(aAbordageLoader_2) + 1, aAbordageLoader_1);
                            (VAPI_EVENT_OF(m_api))(m_api, 14, 3, 0, aLl_0,
                                ship->m_id, target ? target->m_id : 0);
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
                            SQC_SHIP_OBJECT * ship = m_playerShip;
                            if (ship)
                            {
                                dword flags = ship->m_94;
                                if (flags & 0x10)
                                {
                                    int eventBuf[18];
                                    memcpy(eventBuf, ship->m_468, sizeof(eventBuf));
                                    eventBuf[16] = 8;
                                    (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 8000, 5, 0, aS_9,
                                        72, eventBuf);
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
                    SQC_SHIP_OBJECT * ship = m_playerShip;
                    if (ship)
                    {
                        dword flags = ship->m_94;
                        if (flags & 4)
                        {
                            SQC_SHIP_OBJECT * target = ship->m_98;
                            dword v31 = (VAPI_EVENT_RET_OF(m_api))(m_api, 2007,
                                ship->m_id, 0, aLl_5, 5, target ? target->m_id : 0);
                            dword id = m_api->v42(aPlane, 0);
                            SQC_OBJECT_IFACE * plane = (SQC_OBJECT_IFACE *)m_api->v40(id);
                            if (plane)
                                plane->v06(v31);
                            (VAPI_EVENT_OF(m_api))(m_api, 17, 0, 2, aS_0,
                                strlen(aAbordageLoader_0) + 1, aAbordageLoader);
                            (VAPI_EVENT_OF(m_api))(m_api, 14, 3, 0, aLl,
                                ship->m_id, target ? target->m_id : 0);
                            m_service3->v01(aGotoboard, 0, 0);
                        }
                        else if ((flags & 2) && (flags & 0x40))
                        {
                            int eventBuf[18];
                            memcpy(eventBuf, ship->m_468, sizeof(eventBuf));
                            eventBuf[16] = 2;
                            (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 8000, 5, 0, aS_1,
                                72, eventBuf);
                            (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 3010, 5, 0, 0);
                            (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 3022, 5, 0, aS_2,
                                strlen(aGototown_0) + 1, aGototown);
                        }
                        else if ((flags & 0x10) && (flags & 0x40))
                        {
                            int eventBuf[18];
                            memcpy(eventBuf, ship->m_468, sizeof(eventBuf));
                            eventBuf[16] = 8;
                            (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 8000, 5, 0, aS_3,
                                72, eventBuf);
                            (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 3010, 5, 0, 0);
                            (VAPI_EVENT_OF(m_dispatch))(m_dispatch, 3022, 5, 0, aS_4,
                                strlen(aGototown_2) + 1, aGototown_1);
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
                    SQC_SHIP_OBJECT * ship = m_playerShip;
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
        ((SQC_LOG *)g_logObject)->v01(&e);
        ((SQC_LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)");
        throw;
    }
    catch (...)
    {
        ((SQC_LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)");
        throw;
    }
    return 0;
}

dword SQUAD_CONTROL::f4(dword delta, dword code)
{
    (void)delta;
    (void)code;
    try
    {
        if (m_66840)
            return 0;

        int v39[4] = { 23, 27, 18, 17 };
        int v34[4] = { 8, 0, 1, 1 };
        int v37[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
        for (int nix = 0; nix < 4; ++nix)
        {
            v37[nix + 4] = (int)m_service2->v28(v39[nix], (dword *)&v37[nix]);
            m_service2->v27(v39[nix], v34[nix]);
        }
        m_service2->v27(23, 8);
        m_service2->v27(27, 0);

        SQC_SHIP_OBJECT * player = m_playerShip;
        dword flags = player ? player->m_94 : 0;
        BOOL v38 = 0;
        if ((flags & 2) != 0)
            v38 = ((flags & 0x40) != 0);
        if ((flags & 4) != 0)
            v38 = 1;
        if ((flags & 0x10) != 0 && (flags & 0x40) != 0)
            v38 = 1;

        int size[2];
        m_api->v29(size);
        int screenW = size[0];
        int screenH = size[1];

        RECT v40;
        v40.left = 5;
        v40.bottom = screenH - 5;
        v40.right = 69;
        v40.top = screenH - 55;
        RECT v35;
        v35.left = 5;
        v35.top = screenH - 55;
        v35.right = 69;
        v35.bottom = screenH - 5;
        RECT rc = v35;

        if (m_65898 == 1)
        {
            int v9 = 0;
            for (int j = 0; j < m_shipCount; ++j)
            {
                if (!m_entries[j].m_state)
                    ++v9;
            }
            OffsetRect(&rc, screenW - 66 * v9 - 5, 0);
            for (int ia = 0; ia < m_shipCount; ++ia)
            {
                SQC_ENTRY & e = m_entries[ia];
                if (e.m_ship == m_playerShip)
                {
                    RECT v32;
                    v32.left = 0; v32.top = 0; v32.right = 64; v32.bottom = 20;
                    OffsetRect(&v32, v35.left, v35.top - 22);
                    e.m_data.Draw(&v35);
                    e.m_icon.SetRect(&v32);
                    OffsetRect(&v35, 66, 0);
                }
            }
            for (int i = 0; i < m_shipCount; ++i)
            {
                SQC_ENTRY & e = m_entries[i];
                if (!e.m_state)
                {
                    if (m_66838 == 1)
                    {
                        RECT v32;
                        v32.left = 0; v32.top = 0; v32.right = 64; v32.bottom = 20;
                        OffsetRect(&v32, rc.left, rc.top - 22);
                        e.m_data.Draw(&rc);
                        if (m_66834)
                            e.m_icon.SetRect(&v32);
                        OffsetRect(&rc, 66, 0);
                    }
                    continue;
                }
                if (e.m_ship == m_playerShip)
                    continue;
                RECT v32;
                v32.left = 0; v32.top = 0; v32.right = 64; v32.bottom = 20;
                OffsetRect(&v32, v35.left, v35.top - 22);
                e.m_data.Draw(&v35);
                e.m_icon.SetRect(&v32);
                OffsetRect(&v35, 66, 0);
            }
        }
        if (!m_66838)
        {
            v40.left = 0; v40.top = 0; v40.right = 256; v40.bottom = 50;
            OffsetRect(&v40, screenW - 261, screenH - 55);
            m_shipInfo.Draw(&v40);
        }
        if (m_65898 == 4)
        {
            RECT v32;
            v32.left = 0; v32.top = 0; v32.right = 64; v32.bottom = 20;
            OffsetRect(&v32, 5, screenH - 77);
            m_entries[m_selectedIndex].m_icon.SetRect(&v32);
            v40.left = 0; v40.top = 0; v40.right = 64; v40.bottom = 50;
            OffsetRect(&v40, 5, screenH - 55);
            m_entries[m_selectedIndex].m_data.Draw(&v40);
            v40.left = 0; v40.top = 0; v40.right = 64; v40.bottom = 50;
            OffsetRect(&v40, 71, screenH - 55);
            for (int k = 0; k < 4; ++k)
            {
                m_actionIcons[k].Draw(&v40);
                OffsetRect(&v40, 66, 0);
            }
        }
        if (m_65898 == 5)
        {
            RECT v32;
            v32.left = 0; v32.top = 0; v32.right = 64; v32.bottom = 20;
            OffsetRect(&v32, 5, screenH - 77);
            m_entries[m_selectedIndex].m_icon.SetRect(&v32);
            v40.left = 0; v40.top = 0; v40.right = 64; v40.bottom = 50;
            OffsetRect(&v40, 5, screenH - 55);
            m_entries[m_selectedIndex].m_data.Draw(&v40);
            v40.left = 0; v40.top = 0; v40.right = 64; v40.bottom = 50;
            OffsetRect(&v40, 71, screenH - 55);
            player = m_playerShip;
            for (int m = 0; m < 5; ++m)
            {
                BOOL ok = 0;
                if (player)
                {
                    dword fl = player->m_94;
                    switch (m)
                    {
                    case 0:
                        ok = ((fl & 1) != 0);
                        break;
                    case 1:
                        ok = ((fl & 2) != 0 && (fl & 0x40) != 0);
                        break;
                    case 2:
                        ok = ((fl & 4) != 0);
                        break;
                    case 3:
                        ok = (CountInactive() != 0);
                        break;
                    case 4:
                        ok = ((fl & 0x10) != 0 && (fl & 0x40) != 0);
                        break;
                    default:
                        break;
                    }
                }
                else
                {
                    ok = v38;
                }
                if (!ok)
                    continue;
                m_commandIcons[m].Draw(&v40);
                OffsetRect(&v40, 66, 0);
            }
        }
        if (m_65898 == 3)
        {
            RECT v32;
            v32.left = 0; v32.top = 0; v32.right = 64; v32.bottom = 20;
            OffsetRect(&v32, 5, screenH - 77);
            m_entries[m_selectedIndex].m_icon.SetRect(&v32);
            v40.left = 0; v40.top = 0; v40.right = 64; v40.bottom = 50;
            OffsetRect(&v40, 5, screenH - 55);
            m_entries[m_selectedIndex].m_data.Draw(&v40);
            v40.left = 0; v40.top = 0; v40.right = 64; v40.bottom = 50;
            OffsetRect(&v40, 71, screenH - 55);
            int sel = m_selectedIndex;
            if (sel == FindPlayerIndex())
                m_commandIcons[m_66828].Draw(&v40);
            else
                m_actionIcons[m_entries[sel].m_data.m_334].Draw(&v40);
            v40.left = 0; v40.top = 0; v40.right = 64; v40.bottom = 50;
            OffsetRect(&v40, 140, screenH - 55);
            for (int i = 0; i < m_shipCount; ++i)
            {
                SQC_ENTRY & e = m_entries[i];
                if (!e.m_state)
                {
                    BOOL match = ((dword)e.m_ship == m_entries[m_selectedIndex].m_data.m_338);
                    if (match)
                    {
                        e.m_data.SetSelected(1);
                        e.m_icon.SetState(1);
                    }
                    else
                    {
                        e.m_data.SetSelected(0);
                        e.m_icon.SetState(0);
                    }
                    RECT v32;
                    v32.left = 0; v32.top = 0; v32.right = 64; v32.bottom = 20;
                    OffsetRect(&v32, v40.left, v40.top - 22);
                    e.m_data.Draw(&v40);
                    if (m_66834)
                        e.m_icon.SetRect(&v32);
                    OffsetRect(&v40, 66, 0);
                }
            }
        }
        if (m_66830)
        {
            if (m_65898 == 5 || m_65898 == 4)
            {
                v40.left = 0; v40.top = 0; v40.right = 130; v40.bottom = 20;
                OffsetRect(&v40, 71, screenH - 77);
                m_command.Draw(&v40);
            }
        }
        for (int n2 = 0; n2 < 4; ++n2)
        {
            if (!v37[n2 + 4])
                m_service2->v27(v39[n2], v37[n2]);
        }
    }
    catch (int e)
    {
        ((SQC_LOG *)g_logObject)->v01(&e);
        ((SQC_LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::Realize(DWORD DeltaTime,long viewport_code)");
        throw;
    }
    catch (...)
    {
        ((SQC_LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::Realize(DWORD DeltaTime,long viewport_code)");
        throw;
    }
    return 0;
}
