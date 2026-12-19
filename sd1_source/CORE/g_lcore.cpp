#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CORE.h"
#include "log.h"

struct CORE_INTERFACE_DESC
{
    dword type;                 // +0x00
    dword unk_04[3];            // +0x04
    float scale;                // +0x10
    dword unk_14[7];            // +0x14
    int rect[4];                // +0x30
    dword unk_40[9];            // +0x40
    CORE_UI_NODE * node;        // +0x64
    dword unk_68[2];            // +0x68
    int screen[2];              // +0x70
};

static int CoreStrLen(const char * s)
{
    return (int)strlen(s);
}

// ---------------------------------------------------------------------------
// 0x10007150: LoadInterface.
// ---------------------------------------------------------------------------

int LCORE::LoadInterface(char * logic, char * sub)
{
    try
    {
        CORE_ApiDispatch(m_api)->table->event(
            m_api, 42, 2, 0, aStr_10019ce8, 1);
        if (m_block978)
            SetPause(0);
        CORE_VIEW view;
        view.field_6C = 16;
        view.field_A0 = 1;
        m_api->s32(&view, 0);
        m_audio->a0C(-1, 0);
        m_var980 = m_mode;
        m_var974 = m_api->s78(0);
        m_mode = 1;
        if (_strcmpi(logic, aCinema_5))
            m_api->s77(3, 0);
        else
        {
            m_api->s77(2, 0);
            m_audio->a18(0);
        }
        CORE_API * iface = m_slots[m_mode].iface;
        int screen[2];
        m_api->s29(screen);
        int rcFull[4];
        rcFull[0] = 0;
        rcFull[2] = screen[0];
        rcFull[1] = 0;
        rcFull[3] = screen[1];
        if (m_texture74C >= 0)
        {
            m_renderer->r20(m_texture74C);
            m_texture74C = -1;
        }
        m_texture74C = m_renderer->r08((RECT *)rcFull);
        if (m_texture74C >= 0)
            m_renderer->r14(0, m_texture74C, -2, (RECT *)rcFull,
                            (RECT *)rcFull, 0);
        if (!m_var970 && !strcmp(m_slots[m_mode].name, logic))
        {
            m_service1->f6C(2, 0);
            int v9 = ((CORE_API_CALL *)(iface))->S66_3(0, aStr_10019cf4, m_unk_9C);
            CORE_ApiDispatch(iface)->table->event(iface, 2001, v9);
            int v11 = ((CORE_API_CALL *)(iface))->S66_3(0, aStr_10019cf8, 1);
            CORE_ApiDispatch(iface)->table->event(iface, 23, v11);
            if (sub)
            {
                int v12 = ((CORE_API_CALL *)(iface))->S66_4(0, aS_5, CoreStrLen(sub) + 1, sub);
                CORE_ApiDispatch(iface)->table->event(iface, 14, v12);
            }
            m_api->s49(2, m_slots[m_mode].handle, 0);
            m_api->s30(4);
            CORE_ApiDispatch(m_api)->table->event(
                m_api, 42, 2, 0, aStr_10019d00, 0);
            m_audio->a24(1.0f);
            return 1;
        }
        m_var970 = 0;
        dword_1002F898 = 0;
        if (aLoading0Tga)
        {
            int tex = m_renderer->r0C(aLoading0Tga);
            if (tex >= 0)
            {
                RECT src;
                RECT rc;
                m_renderer->r1C(tex, &src);
                rc = src;
                OffsetRect(&rc, 5, 5);
                m_renderer->r14(0, -1, tex, &rc, &src, 0);
                m_renderer->r20(tex);
            }
        }
        m_api->s52(m_slots[m_mode].handle);
        m_slots[m_mode].handle = m_api->s51(0);
        if (m_slots[m_mode].handle < 0)
            return 0;
        m_slots[m_mode].iface =
            (CORE_API *)m_api->s60(m_slots[m_mode].handle);
        CORE_API * newIface = m_slots[m_mode].iface;
        if (!newIface)
            return 0;
        strcpy(m_slots[m_mode].name, logic);
        int newScreen[2];
        m_api->s29(newScreen);
        m_service1->f6C(2, 0);
        CORE_INTERFACE_DESC desc;
        memset(&desc, 0, sizeof(desc));
        desc.screen[0] = newScreen[0];
        desc.screen[1] = newScreen[1];
        desc.type = 9;
        desc.rect[0] = 0;
        desc.rect[1] = 0;
        desc.rect[2] = newScreen[0];
        desc.rect[3] = newScreen[1];
        desc.scale = 1.2f;
        int v17 = newIface->s68(&desc);
        m_slots[m_mode].window =
            newIface->s35(m_slots[m_mode].name, 0, 0);
        newIface->s65(m_slots[m_mode].window);
        CORE_UI_NODE * node =
            (CORE_UI_NODE *)newIface->s40(m_slots[m_mode].window);
        desc.node = node;
        if (node && m_selectedPlayer >= 0)
            node->player = m_players[m_selectedPlayer];
        CORE_ApiDispatch(newIface)->table->event(
            newIface, 19, m_slots[m_mode].window, 0, aStr_10019d14, v17);
        int v21 = ((CORE_API_CALL *)(newIface))->S66_3(0, aStr_10019d18, m_unk_9C);
        CORE_ApiDispatch(newIface)->table->event(newIface, 2001, v21);
        if (sub)
            CORE_ApiDispatch(newIface)->table->event(
                newIface, 14, m_slots[m_mode].window, 0, aS_6,
                CoreStrLen(sub) + 1, sub);
        int v23 = ((CORE_API_CALL *)(newIface))->S66_3(0, aStr_10019d20, 1);
        CORE_ApiDispatch(newIface)->table->event(newIface, 23, v23);
        m_api->s49(2, m_slots[m_mode].handle, 0);
        m_api->s30(4);
        CORE_ApiDispatch(m_api)->table->event(
            m_api, 42, 2, 0, aStr_10019d24, 0);
        m_audio->a24(1.0f);
        return 1;
    }
    catch (int e)
    {
        ((LOG *)dword_1002050C)->v01((void *)e);
        ((LOG *)dword_1002050C)->v01((void *)aLcoreLoadinter);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)dword_1002050C)->v01((void *)aLcoreLoadinter);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x100078B0: LoadMain.
// ---------------------------------------------------------------------------

int LCORE::LoadMain(char * logic, char * sub)
{
    try
    {
        CORE_ApiDispatch(m_api)->table->event(
            m_api, 42, 2, 0, aStr_10019d28, 1);
        if (m_selectedPlayer >= 0)
        {
            CORE_PLAYER * p = m_players[m_selectedPlayer];
            p->m_stateFlags = 0;
            CORE_ENV * env = m_api->s31();
            if (env)
                p->m_block.flags = env->flags;
        }
        m_var980 = m_mode;
        CORE_VIEW view;
        view.field_6C = 16;
        view.field_A0 = 0;
        m_api->s32(&view, 0);
        m_audio->a0C(-1, 0);
        if (unk_334)
        {
            m_audio->a04(m_musicName, 0, 0);
            unk_334 = 0;
        }
        if (m_texture74C >= 0)
        {
            m_renderer->r20(m_texture74C);
            m_texture74C = -1;
        }
        m_mode = 0;
        m_api->s77(3, 0);
        CORE_API * iface = m_slots[0].iface;
        CORE_ENV * env = m_api->s31();
        if (env && (env->unk_000[20] & 1))
            m_service1->f6C(2, 2);
        dword_1002F898 = 0;
        if (aLoading0Tga_0)
        {
            int tex = m_renderer->r0C(aLoading0Tga_0);
            if (tex >= 0)
            {
                RECT src;
                RECT rc;
                m_renderer->r1C(tex, &src);
                rc = src;
                OffsetRect(&rc, 5, 5);
                m_renderer->r14(0, -1, tex, &rc, &src, 0);
                m_renderer->r20(tex);
            }
        }
        m_api->s52(m_slots[0].handle);
        m_slots[0].handle = m_api->s51(0);
        if (m_slots[0].handle < 0)
            return 0;
        m_slots[0].iface = (CORE_API *)m_api->s60(m_slots[0].handle);
        if (!m_slots[0].iface)
            return 0;
        iface = m_slots[0].iface;
        int shader = iface->s35(aShader, 512, 0);
        CORE_ApiDispatch(iface)->table->event(
            iface, 13, shader, 0, aLll, 1, 1, 2000);
        if (m_selectedPlayer >= 0)
            m_location = m_players[m_selectedPlayer]->m_profile.location;
        strcpy(m_slots[0].name, logic);
        m_slots[0].window = iface->s35(m_slots[0].name, 0, 0);
        iface->s65(m_slots[0].window);
        CORE_UI_NODE * node =
            (CORE_UI_NODE *)iface->s40(m_slots[0].window);
        if (node && m_selectedPlayer >= 0)
            node->player = m_players[m_selectedPlayer];
        int v14 = ((CORE_API_CALL *)(iface))->S66_2(0, 0);
        CORE_ApiDispatch(iface)->table->event(iface, 14, v14);
        CORE_ApiDispatch(iface)->table->event(
            iface, 2009, m_slots[0].window, 0, aS_7, 72, &m_prevLocation);
        CORE_ApiDispatch(iface)->table->event(
            iface, 3000, m_slots[0].window, 0, aS_8, 72, &m_location);
        if (m_bufSize740 > 0)
            CORE_ApiDispatch(iface)->table->event(
                iface, 516, m_slots[0].window, 0, aS_9,
                m_bufSize740, m_buf73C);
        m_bufSize740 = 0;
        if (m_buf73C)
            free(m_buf73C);
        m_buf73C = 0;
        if (m_startup748)
        {
            g_action.SetInterface(m_slots[0].iface, 5000);
            do
            {
                m_flag744 = 0;
                CheckQuests();
            }
            while (m_flag744);
            m_startup748 = 0;
        }
        LoadCharacters();
        int v17 = ((CORE_API_CALL *)(iface))->S66_3(0, aStr_10019d54, 1);
        CORE_ApiDispatch(iface)->table->event(iface, 23, v17);
        m_api->s49(2, m_slots[0].handle, 0);
        m_api->s30(4);
        g_action.SetInterface(m_slots[0].iface, 5000);
        char locationText[260];
        GetLocationText(&m_location, locationText);
        wsprintfA(NewFileName, "%s", locationText);
        g_action.LogMessage((int)m_slots[0].iface, NewFileName);
        CORE_ApiDispatch(m_api)->table->event(
            m_api, 42, 2, 0, aStr_10019d5c, 0);
        return 1;
    }
    catch (int e)
    {
        ((LOG *)dword_1002050C)->v01((void *)e);
        ((LOG *)dword_1002050C)->v01((void *)aLcoreLoadmainC);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)dword_1002050C)->v01((void *)aLcoreLoadmainC);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x10007F00: LoadSublevel.
// ---------------------------------------------------------------------------

int LCORE::LoadSublevel(char * logic, int sub)
{
    try
    {
        CORE_ApiDispatch(m_api)->table->event(
            m_api, 42, 2, 0, aStr_10019d60, 1);
        CORE_VIEW view;
        view.field_6C = 16;
        view.field_A0 = 0;
        m_api->s32(&view, 0);
        m_var980 = m_mode;
        m_audio->a0C(-1, 0);
        m_audio->a18(0);
        if (unk_334)
        {
            m_audio->a04(m_musicName, 0, 0);
            unk_334 = 0;
        }
        m_mode = 2;
        m_api->s77(2, 0);
        CORE_API * iface = m_slots[2].iface;
        CORE_ENV * env = m_api->s31();
        if (env && (env->unk_000[20] & 1))
            m_service1->f6C(2, 2);
        dword_1002F898 = 0;
        if (aLoading0Tga_1)
        {
            int tex = m_renderer->r0C(aLoading0Tga_1);
            if (tex >= 0)
            {
                RECT src;
                RECT rc;
                m_renderer->r1C(tex, &src);
                rc = src;
                OffsetRect(&rc, 5, 5);
                m_renderer->r14(0, -1, tex, &rc, &src, 0);
                m_renderer->r20(tex);
            }
        }
        m_api->s52(m_slots[2].handle);
        m_slots[2].handle = m_api->s51(0);
        if (m_slots[2].handle < 0)
            return 0;
        m_slots[2].iface = (CORE_API *)m_api->s60(m_slots[2].handle);
        if (!m_slots[2].iface)
            return 0;
        iface = m_slots[2].iface;
        strcpy(m_slots[2].name, logic);
        int shader = iface->s35(aShader_0, 512, 0);
        CORE_ApiDispatch(iface)->table->event(
            iface, 13, shader, 0, aLll_0, 1, 1, 5000);
        m_slots[2].window = iface->s35(m_slots[2].name, 0, 0);
        iface->s65(m_slots[2].window);
        CORE_UI_NODE * node =
            (CORE_UI_NODE *)iface->s40(m_slots[2].window);
        if (node && m_selectedPlayer >= 0)
            node->player = m_players[m_selectedPlayer];
        int v12 = ((CORE_API_CALL *)(iface))->S66_2(0, 0);
        CORE_ApiDispatch(iface)->table->event(iface, 14, v12);
        int v15 = ((CORE_API_CALL *)(iface))->S66_3(0, aStr_10019d80, sub);
        int v22 = (int)CORE_ApiDispatch(iface)->table->event(
            iface, 2001, v15);
        CORE_UI_NODE * itemNode = (CORE_UI_NODE *)iface->s40(v22);
        if (itemNode && m_selectedPlayer >= 0)
            itemNode->player = m_players[m_selectedPlayer];
        m_api->s49(2, m_slots[2].handle, 0);
        m_api->s30(4);
        CORE_ApiDispatch(m_api)->table->event(
            m_api, 42, 2, 0, aStr_10019d84, 0);
        return 1;
    }
    catch (int e)
    {
        ((LOG *)dword_1002050C)->v01((void *)e);
        ((LOG *)dword_1002050C)->v01((void *)aLcoreLoadsuble);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)dword_1002050C)->v01((void *)aLcoreLoadsuble);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x100083C0: LoadCharacters.
// ---------------------------------------------------------------------------

int LCORE::LoadCharacters()
{
    try
    {
        int zero12[3];
        memset(zero12, 0, sizeof(zero12));
        CheckMarques();
        if (m_selectedPlayer >= 0)
            m_location = m_players[m_selectedPlayer]->m_profile.location;
        CORE_API * iface = m_slots[m_mode].iface;
        for (int i = 0; i < m_playerCount; ++i)
        {
            CORE_PLAYER * p = m_players[i];
            if (p)
            {
                p->m_ship.goods[0] = 0;
                p->m_ship.goods[1] = 0;
                p->m_ship.goods[2] = 0;
            }
        }
        if (!m_flag964)
        {
            if (!m_flag960)
            {
                int v8 = 0;
                while (v8 < m_playerCount)
                {
                    CORE_PLAYER * p = m_players[v8];
                    if (p->m_profile.field_3E4 & 1)
                    {
                        p->m_state = 3;
                        p->m_ship.hullCur = p->m_ship.hullMax;
                        p->m_ship.hullRatio = 1.0f;
                        p->m_ship.crewCur = p->m_ship.crewMax;
                        p->m_ship.crewRatio = 1.0f;
                    }
                    int st = p->m_state;
                    if ((st & 1) == 0 || (st & 2) == 0)
                    {
                        p->m_state = 0;
                        ++v8;
                        continue;
                    }
                    if (m_selectedPlayer >= 0 &&
                        m_players[m_selectedPlayer]->FindChildSlot(p) >= 0)
                    {
                        ++v8;
                        continue;
                    }
                    if (v8 < 0 || v8 >= m_playerCount)
                    {
                        ++v8;
                        continue;
                    }
                    CORE_PLAYER * cur = m_players[v8];
                    int locType = cur->m_profile.location.type;
                    if (!locType)
                    {
                        ++v8;
                        continue;
                    }
                    if (m_unk_9C != locType)
                    {
                        ++v8;
                        continue;
                    }
                    if (_strcmpi(m_location.name, cur->m_profile.location.name))
                    {
                        ++v8;
                        continue;
                    }
                    int h = ((CORE_API_CALL *)(iface))->S66_3P(0, aStr_10019d88,
                                       m_players[v8]);
                    int ev = (int)CORE_ApiDispatch(iface)->table->event(
                        iface, 2001, h);
                    cur->m_profile.nodeHandle = ev;
                    CORE_UI_NODE * node =
                        (CORE_UI_NODE *)iface->s40(ev);
                    if (!node)
                    {
                        ++v8;
                        continue;
                    }
                    node->player = m_players[v8];
                    int v17 = ((CORE_API_CALL *)(iface))->S66_7(0, aLss,
                                         cur->m_profile.nodeHandle,
                                         12, zero12, 12, zero12);
                    CORE_ApiDispatch(iface)->table->event(iface, 704, v17);
                    ++v8;
                }
                int v19 = ((CORE_API_CALL *)(iface))->S66_4(m_id, aS_11, 12, zero12);
                CORE_ApiDispatch(iface)->table->event(iface, 2004, v19);
                return 1;
            }
        }
        if (m_flag960)
        {
            int nav = iface->s42(aNavigator, 0);
            CORE_ApiDispatch(iface)->table->event(iface, 3020, nav);
            m_flag960 = 0;
            for (int i = 0; i < g_coreTable.count; ++i)
            {
                CORE_CHAR_RECORD * rec = &g_coreTable.chars[i];
                if (!rec->player)
                    continue;
                CORE_PLAYER * p = rec->player;
                int h = ((CORE_API_CALL *)(iface))->S66_3P(0, aStr_10019da0, p);
                int ev = (int)CORE_ApiDispatch(iface)->table->event(
                    iface, 2001, h);
                p->m_profile.nodeHandle = ev;
                CORE_UI_NODE * node =
                    (CORE_UI_NODE *)iface->s40(ev);
                if (!node)
                    continue;
                node->player = p;
                p->SetNameTables(&g_goodsNames[0][0], &g_itemNames[0][0]);
                p->m_pFlags = &dword_1001F670;
                p->m_pNationCount = &dword_10022FA8;
                int v31 = ((CORE_API_CALL *)(iface))->S66_7(0, aLss_0,
                                     p->m_profile.nodeHandle,
                                     12, zero12, 12, zero12);
                CORE_ApiDispatch(iface)->table->event(iface, 704, v31);
                CORE_ApiDispatch(iface)->table->event(
                    iface, 14, ev, 0, aStr_10019da8, 0);
                memcpy(node->data, rec->data, sizeof(rec->data));
                for (int k = 0; k < 6; ++k)
                    node->fields[k] = node->data[9 + k];
            }
            for (int j = 0; j < g_coreTable.count; ++j)
            {
                CORE_PLAYER * p = g_coreTable.chars[j].player;
                if (p)
                    CORE_ApiDispatch(iface)->table->event(
                        iface, 3026, p->m_profile.nodeHandle, 0, 0);
            }
            int v36 = ((CORE_API_CALL *)(iface))->S66_4(m_id, aS_12, 12, zero12);
            CORE_ApiDispatch(iface)->table->event(iface, 2004, v36);
            iface->s70(0, &g_coreTable.world.fields[0],
                       &g_coreTable.world.fields[3]);
            CORE_WORLD_STATE * ws =
                (CORE_WORLD_STATE *)iface->s75(0);
            if (ws)
            {
                CORE_UI_NODE * node =
                    (CORE_UI_NODE *)iface->s40(ws->nodeHandle);
                if (node)
                {
                    for (int k = 0; k < 6; ++k)
                        node->fields[k] = g_coreTable.world.fields[k];
                }
            }
            if (g_coreTable.flag)
            {
                int h = iface->s42(aCoordinator, 0);
                CORE_UI_NODE * node =
                    (CORE_UI_NODE *)iface->s40(h);
                if (node)
                {
                    void * data = node->vtable->getData(node);
                    memcpy(data, g_coreTable.coordData,
                           sizeof(g_coreTable.coordData));
                    CORE_ApiDispatch(iface)->table->event(
                        iface, 3026, node->id, 0, 0);
                }
            }
            int plane = iface->s42(aPlane, 0);
            CORE_ApiDispatch(iface)->table->event(iface, 3026, plane, 0, 0);
            return 1;
        }
        m_flag964 = 0;
        for (int ti = 0; ti < dword_1002F4B0; ++ti)
        {
            CORE_TOWN_RECORD * rec = &g_townRecords[ti];
            if (!rec->active)
                continue;
            CORE_PLAYER * p = rec->player;
            if (!p)
                continue;
            int h = ((CORE_API_CALL *)(iface))->S66_3P(0, aStr_10019dc4, p);
            int ev = (int)CORE_ApiDispatch(iface)->table->event(
                iface, 2001, h);
            p->m_profile.nodeHandle = ev;
            CORE_UI_NODE * node =
                (CORE_UI_NODE *)iface->s40(ev);
            if (!node)
                continue;
            node->player = p;
            int v51 = ((CORE_API_CALL *)(iface))->S66_7(0, aLss_1,
                                 p->m_profile.nodeHandle,
                                 12, zero12, 12, zero12);
            CORE_ApiDispatch(iface)->table->event(iface, 704, v51);
            CORE_ApiDispatch(iface)->table->event(
                iface, 14, ev, 0, aStr_10019dcc, 0);
            for (int tk = 0; tk < 4; ++tk)
                node->data[tk] = rec->data[tk];
            CORE_ApiDispatch(iface)->table->event(iface, 3026, ev, 0, 0);
        }
        int v54 = ((CORE_API_CALL *)(iface))->S66_4(m_id, aS_13, 12, zero12);
        CORE_ApiDispatch(iface)->table->event(iface, 2004, v54);
        iface->s70(0, &unk_1002F834.fields[0], &unk_1002F834.fields[3]);
        CORE_WORLD_STATE * ws = (CORE_WORLD_STATE *)iface->s75(0);
        if (ws)
        {
            CORE_UI_NODE * node =
                (CORE_UI_NODE *)iface->s40(ws->nodeHandle);
            if (node)
            {
                for (int k = 0; k < 6; ++k)
                    node->fields[k] = unk_1002F834.fields[k];
            }
        }
        return 1;
    }
    catch (int e)
    {
        ((LOG *)dword_1002050C)->v01((void *)e);
        ((LOG *)dword_1002050C)->v01((void *)aLcoreLoadchara);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)dword_1002050C)->v01((void *)aLcoreLoadchara);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x10008C00: OpenDialogTerminal.
// ---------------------------------------------------------------------------

int LCORE::OpenDialogTerminal(CORE_PLAYER * player)
{
    if (m_selectedPlayer < 0)
        return 0;
    if (m_playerCount <= 0)
        return 0;
    int idx = -1;
    for (int i = 0; i < m_playerCount; ++i)
    {
        if (m_players[i] == player)
        {
            idx = i;
            break;
        }
    }
    if (idx < 0)
        return 0;
    CORE_API * iface = m_slots[m_mode].iface;
    if (iface->s42(aDialogTerminal_2, 0) > 0)
        return 0;
    m_field328 = iface->s35(aDialogTerminal_3, 512, 0);
    CORE_ApiDispatch(iface)->table->event(iface, 32, 0, 0, 0);
    CORE_PLAYER * p = m_players[idx];
    wsprintfA(NewFileName, "resource\\dialogs\\%s_%s",
              p->m_profile.name, p->m_profile.dialog);
    NewFileName[strlen(NewFileName) - 2] = 0;
    if (CORE_ApiDispatch(iface)->table->event(
            iface, 8, m_field328, m_id, aS_14,
            CoreStrLen(NewFileName) + 1, NewFileName))
    {
        if (m_field328 > 0)
            CORE_ApiDispatch(iface)->table->cmd(
                iface, 12, 0, m_field328, 0);
        m_field328 = -1;
        return 0;
    }
    CORE_ApiDispatch(iface)->table->event(
        iface, 6, m_field328, m_id, aStr_10019e10, 0);
    m_api->s77(1, 0);
    m_audio->a04(p->m_profile.name, 0, 0);
    return 1;
}

// ---------------------------------------------------------------------------
// 0x10008DC0: LoadQuest.
// ---------------------------------------------------------------------------

int LCORE::LoadQuest(const char * name, int a3)
{
    if (m_scriptCount >= 256)
        return 0;
    CORE_SCRIPT * script = new CORE_SCRIPT;
    m_scripts[m_scriptCount] = script;
    if (!script)
        return 0;
    script->SetBasePath(aResourceQuests_0);
    if (script->Open(name))
    {
        script->LoadRecord(0);
        ++m_scriptCount;
        if (a3)
        {
            int found = -1;
            for (int i = 0; i < m_scriptCount; ++i)
            {
                if (!_strcmpi(m_scripts[i]->m_fileName, name))
                {
                    found = i;
                    break;
                }
            }
            if (found >= 0)
                g_action.LoadAction(m_slots[0].iface,
                                    &m_scripts[found]->m_recName[0x40]);
        }
        return 1;
    }
    script->FreeBuffer();
    delete script;
    return 0;
}

// ---------------------------------------------------------------------------
// 0x10008F00: AdvanceStoryLine.
// ---------------------------------------------------------------------------

int LCORE::AdvanceStoryLine(int index)
{
    try
    {
        if (index < 0)
            return 0;
        if (index >= m_scriptCount)
            return 0;
        CORE_SCRIPT * script = m_scripts[index];
        if (!script->m_isOpen)
            return 0;
        CORE_Trace(this, aCheckOk);
        int cur = script->GetCurrentRecord();
        char name[256];
        name[0] = 0;
        if (cur < (int)script->m_recordCount)
            strcpy(name, &script->m_recName[0x80]);
        int next = cur + 1;
        if (next < (int)script->m_recordCount)
        {
            script->LoadRecord(next);
            g_action.LoadAction(m_slots[0].iface, name);
            g_action.LoadAction(m_slots[0].iface,
                                &script->m_recName[0x40]);
            m_flag744 = 1;
            CORE_Trace(this, aStorySAdvanced,
                       script->m_fileName, &script->m_recName[0]);
        }
        else
        {
            script->m_currentRecord = (int)script->m_recordCount - 1;
            script->LoadRecord((int)script->m_recordCount - 1);
            g_action.LoadAction(m_slots[0].iface, name);
        }
        return 1;
    }
    catch (int e)
    {
        ((LOG *)dword_1002050C)->v01((void *)e);
        ((LOG *)dword_1002050C)->v01((void *)aLcoreAdvancest);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)dword_1002050C)->v01((void *)aLcoreAdvancest);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x100090F0: SetStoryLineQuest.
// ---------------------------------------------------------------------------

int LCORE::SetStoryLineQuest(const char * story, char * quest)
{
    try
    {
        m_startup748 = 1;
        char fileName[256];
        wsprintfA(fileName, "%s.ql", story);
        int i;
        for (i = 0; i < m_scriptCount; ++i)
        {
            if (!_strcmpi(m_scripts[i]->m_fileName, fileName))
                break;
        }
        if (i >= m_scriptCount)
            return 0;
        CORE_SCRIPT * script = m_scripts[i];
        script->LoadRecordByName(quest);
        int cur = script->GetCurrentRecord();
        if (cur < (int)script->m_recordCount)
        {
            g_action.LoadAction(m_slots[0].iface,
                                &script->m_recName[0x40]);
            CORE_Trace(this, aSetQuestSForSl,
                       &script->m_recName[0], script->m_fileName);
            if (m_startup748)
            {
                g_action.SetInterface(m_slots[0].iface, 5000);
                do
                {
                    m_flag744 = 0;
                    CheckQuests();
                }
                while (m_flag744);
                m_startup748 = 0;
            }
        }
        else
        {
            CORE_Trace(this, aStorySClosed, script->m_fileName);
        }
        return 1;
    }
    catch (int e)
    {
        ((LOG *)dword_1002050C)->v01((void *)e);
        ((LOG *)dword_1002050C)->v01((void *)aLcoreSetstoryl);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)dword_1002050C)->v01((void *)aLcoreSetstoryl);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x100092D0: CheckQuests.
// ---------------------------------------------------------------------------

int LCORE::CheckQuests()
{
    CORE_IDF idf;
    CORE_Trace(this, aQuestsChecking);
    for (int cmd = 0; cmd < 5; ++cmd)
    {
        int scriptIdx = 0;
        for (scriptIdx = 0; scriptIdx < m_scriptCount; ++scriptIdx)
        {
            CORE_SCRIPT * script = m_scripts[scriptIdx];
            if ((int)script->m_recLength <= 0)
                continue;
            if (!script->m_isOpen)
                continue;
            unsigned char * data =
                (unsigned char *)script->m_recData;
            unsigned char type = data[0];
            unsigned char * p = data + 1;
            if (type != cmd)
                continue;
            unsigned char sub = *p;
            unsigned int * args = (unsigned int *)(p + 1);
            int passed = 0;
            CORE_Trace(this, aStoryLineSQues,
                       script->m_fileName, &script->m_recName[0]);
            switch (type)
            {
            case 1:
                switch (sub)
                {
                case 0:
                {
                    CORE_Trace(this, aObtainPerson);
                    unsigned int len = *args;
                    char * s = (char *)(args + 1);
                    char name[256];
                    memcpy(name, s, len);
                    int idx = -1;
                    for (int j = 0; j < m_playerCount; ++j)
                    {
                        if (!strcmp(m_players[j]->m_profile.name, name))
                        {
                            idx = j;
                            break;
                        }
                    }
                    if (idx >= 0 && idx != m_selectedPlayer &&
                        m_players[m_selectedPlayer]->FindChild(
                            m_players[idx]) >= 0)
                        passed = 1;
                    break;
                }
                case 3:
                {
                    CORE_Trace(this, aObtainItem);
                    unsigned int len = *args;
                    char * s = (char *)(args + 1);
                    int need = *(int *)(s + len);
                    char name[256];
                    memcpy(name, s, len);
                    CORE_PLAYER * cur =
                        m_players[m_selectedPlayer];
                    int have = cur->GetItem(name);
                    if (have >= need && have)
                        passed = 1;
                    break;
                }
                case 4:
                {
                    CORE_Trace(this, aObtainGoods);
                    unsigned int len = *args;
                    char * s = (char *)(args + 1);
                    int need = *(int *)(s + len);
                    char name[256];
                    memcpy(name, s, len);
                    CORE_PLAYER * cur =
                        m_players[m_selectedPlayer];
                    int have = cur->GetGoods(name);
                    if (have >= need && have)
                        passed = 1;
                    break;
                }
                case 12:
                {
                    CORE_Trace(this, aObtainRank);
                    CORE_PLAYER * cur = m_players[m_selectedPlayer];
                    if (cur->m_profile.monthCount >= (int)*args)
                        passed = 1;
                    break;
                }
                case 20:
                {
                    CORE_Trace(this, aObtainReputati);
                    CORE_PLAYER * cur = m_players[m_selectedPlayer];
                    if (cur->m_profile.field_3D8 >= (int)*args)
                        passed = 1;
                    break;
                }
                case 24:
                {
                    CORE_Trace(this, aObtainOfficer);
                    unsigned int slot = *args;
                    CORE_PLAYER * cur = m_players[m_selectedPlayer];
                    if (slot <= 5 && cur->m_slots[slot])
                        passed = 1;
                    break;
                }
                default:
                    break;
                }
                break;
            case 2:
            {
                if (sub)
                    break;
                CORE_Trace(this, aKillPerson);
                unsigned int len = *args;
                char * s = (char *)(args + 1);
                char name[256];
                memcpy(name, s, len);
                int idx = -1;
                for (int j = 0; j < m_playerCount; ++j)
                {
                    if (!strcmp(m_players[j]->m_profile.name, name))
                    {
                        idx = j;
                        break;
                    }
                }
                if (idx < 0 || idx == m_selectedPlayer)
                    break;
                CORE_PLAYER * p = m_players[idx];
                if ((p->m_state & 1) && (p->m_state & 2))
                    break;
                passed = 1;
                break;
            }
            case 3:
            {
                if (sub)
                    break;
                CORE_Trace(this, aEscortPerson);
                unsigned int len = *args;
                char * s = (char *)(args + 1);
                char name[256];
                memcpy(name, s, len);
                char * rest = s + len;
                int idx = -1;
                for (int j = 0; j < m_playerCount; ++j)
                {
                    if (!strcmp(m_players[j]->m_profile.name, name))
                    {
                        idx = j;
                        break;
                    }
                }
                if (idx < 0)
                    break;
                if (rest[0] != 7)
                    break;
                CORE_LOCATION loc;
                memcpy(&loc, rest + 5, sizeof(loc));
                CORE_PLAYER * p = m_players[idx];
                if (strcmp(p->m_profile.location.name, loc.name) ||
                    p->m_profile.location.type == 1)
                    break;
                passed = 1;
                break;
            }
            default:
                if (type != 4 || sub != 18)
                    break;
                {
                    CORE_Trace(this, aMatch);
                    unsigned int len = *args;
                    char * s = (char *)(args + 1);
                    char name[256];
                    memcpy(name, s, len);
                    char * rest = s + len;
                    idf.Open(aResourceWorlds_5);
                    int found = idf.FindRecord(aName_4, name);
                    idf.Close();
                    if (found < 0)
                        found = 0;
                    unsigned char tag = *rest;
                    unsigned int * restArgs = (unsigned int *)(rest + 1);
                    if (tag)
                    {
                        if (tag != 7)
                            break;
                        char nationName[72];
                        memcpy(nationName, restArgs + 1,
                               sizeof(nationName));
                        int nationIdx = 0;
                        if (dword_10022FA8 <= 0)
                            break;
                        while (strcmp(nationName, nationName))
                        {
                            if (++nationIdx >= (int)dword_10022FA8)
                                break;
                        }
                        if (nationIdx >= (int)dword_10022FA8)
                            break;
                        if (g_nations[nationIdx].nation != found)
                            break;
                        passed = 1;
                    }
                    else
                    {
                        unsigned int nlen = *restArgs;
                        char pname[256];
                        memcpy(pname, restArgs + 1, nlen);
                        int idx = -1;
                        for (int j = 0; j < m_playerCount; ++j)
                        {
                            if (!strcmp(m_players[j]->m_profile.name, pname))
                            {
                                idx = j;
                                break;
                            }
                        }
                        if (idx < 0)
                            break;
                        if (m_players[idx]->m_profile.field_1C8 != found)
                            break;
                        passed = 1;
                    }
                }
                break;
            }
            if (passed)
                AdvanceStoryLine(scriptIdx);
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// 0x10009A30: SomeEventA (player death / event handling).
// ---------------------------------------------------------------------------

int LCORE::SomeEventA(CORE_PACKET * packet)
{
    m_startup748 = 1;
    if (!packet)
        return 0;
    int result = 0;
    CORE_PLAYER * p = 0;
    if (packet->argument == 2011)
    {
        p = *(CORE_PLAYER **)packet->data;
        if (p && p->m_profile.isPlayer == 1)
        {
            if (GetTickCount() & 1)
            {
                m_startup748 = 1;
                m_state = 1;
                if (aCinema_9)
                {
                    strcpy(m_menuName, aCinema_9);
                    if (aDeath_0)
                        strcpy(m_subName, aDeath_0);
                    else
                        strcpy(m_subName, byte_1002F8A8);
                    if (!_strcmpi(m_menuName, aCinema_1))
                    {
                        m_var970 = 1;
                        m_var97C = 1;
                        m_var988 = 0;
                    }
                }
            }
            else
            {
                DWORD tc = GetTickCount();
                m_startup748 = 1;
                m_state = 1;
                if ((tc & 2) == 0)
                {
                    if (aCinema_11)
                    {
                        strcpy(m_menuName, aCinema_11);
                        if (aUnderwater_0)
                            strcpy(m_subName, aUnderwater_0);
                        else
                            strcpy(m_subName, byte_1002F8A8);
                        if (!_strcmpi(m_menuName, aCinema_1))
                        {
                            m_var970 = 1;
                            m_var97C = 1;
                            m_var988 = 0;
                        }
                    }
                }
                else if (aCinema_10)
                {
                    strcpy(m_menuName, aCinema_10);
                    if (aDeathShark_0)
                        strcpy(m_subName, aDeathShark_0);
                    else
                        strcpy(m_subName, byte_1002F8A8);
                    if (!_strcmpi(m_menuName, aCinema_1))
                    {
                        m_var970 = 1;
                        m_var97C = 1;
                        m_var988 = 0;
                    }
                }
            }
            unk_32C = 1;
            unk_330 = 1;
            result = m_slots[m_mode].iface->s63(1);
            m_slots[0].name[0] = 0;
            if (m_slots[0].iface)
            {
                int h = m_slots[0].iface->s42(aCameraFollow_0, 0);
                CORE_ApiDispatch(m_slots[0].iface)->table->event(
                    m_slots[0].iface, 19, h);
            }
            m_timer990 = 10000;
        }
        else if (p)
        {
            if ((p->m_profile.field_3E4 & 1) || m_selectedPlayer < 0)
            {
            }
            else
            {
                m_players[m_selectedPlayer]->RemoveChild(p);
            }
        }
    }
    else if (packet->argument == 2018)
    {
        p = *(CORE_PLAYER **)packet->data;
        if (p && p->m_profile.isPlayer == 1)
        {
            if (GetTickCount() & 1)
            {
                m_startup748 = 1;
                m_state = 1;
                if (aCinema_6)
                {
                    strcpy(m_menuName, aCinema_6);
                    if (aDeath)
                        strcpy(m_subName, aDeath);
                    else
                        strcpy(m_subName, byte_1002F8A8);
                    if (!_strcmpi(m_menuName, aCinema_1))
                    {
                        m_var970 = 1;
                        m_var97C = 1;
                        m_var988 = 0;
                    }
                }
            }
            else
            {
                DWORD tc = GetTickCount();
                m_startup748 = 1;
                m_state = 1;
                if ((tc & 2) == 0)
                {
                    if (aCinema_8)
                    {
                        strcpy(m_menuName, aCinema_8);
                        if (aUnderwater)
                            strcpy(m_subName, aUnderwater);
                        else
                            strcpy(m_subName, byte_1002F8A8);
                        if (!_strcmpi(m_menuName, aCinema_1))
                        {
                            m_var970 = 1;
                            m_var97C = 1;
                            m_var988 = 0;
                        }
                    }
                }
                else if (aCinema_7)
                {
                    strcpy(m_menuName, aCinema_7);
                    if (aDeathShark)
                        strcpy(m_subName, aDeathShark);
                    else
                        strcpy(m_subName, byte_1002F8A8);
                    if (!_strcmpi(m_menuName, aCinema_1))
                    {
                        m_var970 = 1;
                        m_var97C = 1;
                        m_var988 = 0;
                    }
                }
            }
            unk_32C = 1;
            unk_330 = 1;
            result = m_slots[m_mode].iface->s63(1);
            m_slots[0].name[0] = 0;
            if (m_slots[0].iface)
            {
                int h = m_slots[0].iface->s42(aCameraFollow, 0);
                CORE_ApiDispatch(m_slots[0].iface)->table->event(
                    m_slots[0].iface, 19, h);
            }
            m_timer990 = 0;
        }
        else if (p)
        {
            if ((p->m_profile.field_3E4 & 1) || m_selectedPlayer < 0)
            {
            }
            else
            {
                m_players[m_selectedPlayer]->RemoveChild(p);
            }
        }
    }
    if (m_startup748)
    {
        g_action.SetInterface(m_slots[0].iface, 5000);
        do
        {
            m_flag744 = 0;
            CheckQuests();
        }
        while (m_flag744);
        m_startup748 = 0;
    }
    return result;
}

// ---------------------------------------------------------------------------
// 0x1000CB40: CheckMarques.
// ---------------------------------------------------------------------------

void LCORE::CheckMarques()
{
    int result = m_selectedPlayer;
    if (result >= 0 && m_players[result])
    {
        CORE_PLAYER * p = m_players[result];
        if (p->GetItem(aEnglishLetterO) > 0 && dword_1001F670 != 1)
            p->TakeItem(aEnglishLetterO_0, 1);
        if (p->GetItem(aSpanishLetterO) > 0 && dword_1001F67C != 1)
            p->TakeItem(aSpanishLetterO_0, 1);
        result = p->GetItem(aFrenchLetterOf);
        if (result > 0 && dword_1001F678 != 1)
            p->TakeItem(aFrenchLetterOf_0, 1);
    }
}
