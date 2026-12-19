#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "NAVIGATOR.h"
#include "NAVIGATOR_data.h"

static float NavBitsToFloat(dword bits)
{
    float f;
    memcpy(&f, &bits, sizeof(f));
    return f;
}

dword NAVIGATOR::ProcessMessage(MESSAGE * message)
{
    NAVIGATOR_IDF idf;
    if (!message)
        return (dword)-1;

    dword * p = &message->reserved;
    int type = (int)message->head.type;
    int command = (int)message->head.command;

    if (type <= 2020)
    {
        if (type == 2020)
        {
            int index = m_map.m_waypointCount;
            if (index >= 32)
                return 2;
            NAV_WAYPOINT * w = &m_map.m_waypoints[index];
            w->id = (int)p[0];
            w->x2 = NavBitsToFloat(p[2]);
            w->y2 = NavBitsToFloat(p[3]);
            w->z2 = NavBitsToFloat(p[4]);
            w->x1 = NavBitsToFloat(p[6]);
            w->y1 = NavBitsToFloat(p[7]);
            w->z1 = NavBitsToFloat(p[8]);
            m_map.m_o72F2C = w->x1;
            m_map.m_o72F30 = w->y1;
            m_map.m_o72F34 = w->z1;
            ++m_map.m_waypointCount;
        }
        else if (type <= 514)
        {
            if (type == 514)
            {
                m_ui.m_o7F418 = 0;
                m_ui.m_camX = NavBitsToFloat(p[1]);
                m_ui.m_camY = NavBitsToFloat(p[2]);
                m_ui.m_camZ = NavBitsToFloat(p[3]);
            }
            else
            {
                switch (type)
                {
                case 14:
                    m_ui.m_currentShip = (NAVIGATOR_SHIP_DATA *)m_50;
                    m_map.m_o72F4C = 1;
                    m_ui.m_o7F3BC = 1;
                    memcpy(m_ui.m_o7F30C, &p[1], 0x48);
                    memset(m_world.m_o565B8, 0, 0x40);
                    {
                        const char * v13 = m_ui.m_o7F30C[0] ?
                            m_ui.m_o7F30C : aOcean_0;
                        strcpy(m_world.m_o565B8, v13);
                    }
                    strcpy(m_world.m_o565F8, m_world.m_o565B8);
                    if (_strcmpi(m_world.m_o565F8, aOcean_1))
                    {
                        m_world.m_o66700 = (int)m_api->a35(aIsland, 2, 0);
                        for (int i = 0; i < rand() % 15 + 20; ++i)
                        {
                            int v15 = (int)m_api->a35(aAnimal, 2, 0);
                            NAV_ENTITY_OBJ * v16 = m_api->a40((dword)v15);
                            if (v16)
                            {
                                v16->m_140 = (float)(rand() % 20 - 10);
                                v16->m_148 = (float)(rand() % 20 - 10);
                            }
                        }
                    }
                    {
                        dword v17 = m_api->a46(14, (dword)m_world.m_o66700,
                                               (dword)m_id, aS_4,
                                               (dword)strlen(m_world.m_o565F8),
                                               m_world.m_o565F8);
                        int v18 = m_map.m_o72F48;
                        m_world.m_o66700 = (int)v17;
                        if (v18 < 0)
                            m_map.m_o72F48 = (int)m_api->a42(aFort, 0);
                        if (!_strcmpi(m_world.m_o565F8, aOcean_2) ||
                            (int)v17 < 0)
                        {
                            int v77 = (int)m_api->a42(aShelf, 0);
                            if (v77 > 0)
                                m_api->a46(13, (dword)v77, (dword)-1, aS_5,
                                           (dword)strlen(aShelfBlackTf) + 1,
                                           aShelfBlackTf_0);
                            strcpy(m_world.m_o565F8, aOcean_3);
                            strcpy(m_world.m_o565B8, m_world.m_o565F8);
                            float v19 = m_world.m_o666FC;
                            m_map.m_o7312C = m_world.m_o666FC;
                            m_map.m_o73130 = (float)(m_map.m_o072F5C /
                                                     ((double)v19 * 256.0));
                        }
                    }
                    LoadMap();
                    break;
                case 19:
                {
                    dword v75 = p[0];
                    m_map.m_o72F3C = (int)v75;
                    int v9 = (int)m_api->a75(v75);
                    dword screen[2];
                    m_api->a29(screen);
                    float v86 = m_map.m_o072F58;
                    float v87 = m_map.m_o072F5C;
                    float v88 = m_map.m_o072F60;
                    float v89 = m_map.m_o072F64;
                    if (v9)
                    {
                        double v10 = (double)(int)screen[1] -
                                     (double)m_map.m_o072F60 -
                                     (double)(2 * (int)screen[1] / 100);
                        double v11 = (double)(int)screen[0] -
                                     (double)m_map.m_o072F5C -
                                     (double)(2 * (int)screen[0] / 100);
                        v86 = (float)(v86 + v11);
                        v87 = (float)(v87 + v11);
                        v89 = (float)(v89 + v10);
                        v88 = (float)(v88 + v10);
                    }
                    m_map.m_o072F68 = v86;
                    m_map.m_o072F6C = v87;
                    m_map.m_o072F70 = v88;
                    m_map.m_o072F74 = v89;
                    m_map.m_o73110 = (int)m_service2->s06(aToolbarT256x25);
                    strcpy(m_world.m_o565F8, m_world.m_o565B8);
                    strcat(m_world.m_o565F8, g_str_100158D0);
                    InitMapTexture(m_world.m_o565F8);
                    if (!_strcmpi(m_world.m_o565B8, aOcean))
                    {
                        float v12 = m_world.m_o666FC;
                        m_map.m_o7312C = m_world.m_o666FC;
                        m_map.m_o73130 = (float)(m_map.m_o072F5C /
                                                 ((double)v12 * 256.0));
                    }
                    break;
                }
                case 21:
                    if (command == 1)
                        AddTarget((int)p[1]);
                    else if (command == 2)
                        RemoveTarget((int)p[1]);
                    break;
                case 23:
                    m_map.m_o7B544 = 0;
                    m_dispatch->a46( 517, 5, 0, aSll_0,
                                              strlen(m_world.m_o55CB0) + 1,
                                              m_world.m_o55CB0, 10, 700);
                    break;
                default:
                    break;
                }
            }
            return 0;
        }
        else
        {
            int v22 = type - 516;
            if (v22 == 0)
            {
                dword v82 = p[0];
                memcpy(&m_map.m_o72724, &p[1], 0xE8);
                int v43 = (int)m_api->a42(aPlane, 0);
                m_api->a46(516, (dword)v43, 0, aS_6, v82,
                           (char *)&m_map.m_o72724);
                m_map.m_o72814 = 0;
                return 0;
            }
            int v23 = v22 - 1488;
            if (v23 != 0)
            {
                if (v23 == 5)
                {
                    memcpy(m_ui.m_o7F354, &p[1], 0x40);
                    m_ui.m_o7F394 = (int)p[17];
                    m_ui.m_o7F398 = (int)p[18];
                }
                return 0;
            }
            if (m_map.m_o72810)
            {
                if (m_ui.m_currentShip)
                {
                    float v78 = (float)m_ui.m_currentShip->m_EC;
                    dword v25 = m_api->a42(aSun, 0);
                    m_api->a46(14, v25, (dword)-1, aFfl, (double)v78,
                               1.0, -1);
                }
                return 0;
            }
            int v79 = (int)p[1];
            m_map.m_o72818 = 2004;
            m_ui.m_o7F3B4 = 0;
            int v84 = (int)p[2];
            int v85 = (int)p[3];
            g_fantomId = (int)m_api->a35(aFantoms, 512, 0);
            if (_strcmpi(m_world.m_o565F8, aOcean_4) &&
                !m_ui.m_o7F418 && dword_10015148[0] >= 0)
            {
                int v27 = -1;
                if (m_map.m_o7272C < 0)
                    v27 = 1;
                if (m_map.m_o72728 < 0)
                    v27 = 0;
                else if (v27 < 0)
                    v27 = -2;
                if (v27 >= 0)
                {
                    if (v27 == 0)
                        m_map.m_o72728 = dword_10015148[0];
                    else
                        m_map.m_o7272C = dword_10015148[0];
                    if (m_map.m_o72724 < 0)
                        m_map.m_o72724 = 0;
                    for (int j = 0; j < rand() % 3; ++j)
                    {
                        int v29 = rand() % 2;
                        int v30 = 0;
                        while (v30 < 24 &&
                               m_map.m_o72730[24 * v27 + v30] >= 0)
                            ++v30;
                        if (v30 < 24)
                        {
                            int v32 = rand();
                            m_map.m_o72730[24 * v27 + v30] =
                                m_world.RandomShip(v32 % 3 + 4, v29);
                            ++m_ui.m_o7F3B4;
                        }
                    }
                    for (int k = 0; k < rand() % 4; ++k)
                    {
                        int v34 = 0;
                        while (v34 < 24 &&
                               m_map.m_o72730[24 * v27 + v34] >= 0)
                            ++v34;
                        if (v34 < 24)
                            m_map.m_o72730[24 * v27 + v34] =
                                m_world.RandomShip(7, 0);
                    }
                }
            }
            if (m_map.m_o72728 >= 0 && m_map.m_o72724 >= 0)
                m_api->a46(14, (dword)g_fantomId, (dword)-1, aLs,
                           (dword)m_ui.m_currentShip, 232,
                           (char *)&m_map.m_o72724);
            UpdateGame(NavBitsToFloat((dword)v79), v84, v85);
            if (m_ui.m_currentShip)
            {
                float v80 = (float)m_ui.m_currentShip->m_EC;
                dword v37 = m_api->a42(aSun, 0);
                m_api->a46(14, v37, (dword)-1, aFfl, (double)v80,
                           1.0, -1);
            }
            int v38 = (int)m_map.m_o72F38->c13(0);
            double v39 = m_map.m_o72F38->GetValue(3);
            m_map.m_o72F38->GetValue(7);
            strcpy(m_world.m_o55CB0, aFreesailing);
            if (v38 > 64)
            {
                if (v39 >= 0.2)
                    strcpy(m_world.m_o55CB0, aFg);
            }
            if (m_ui.m_currentShip)
            {
                dword v42 = m_ui.m_currentShip->m_EC;
                if (v42 >= 5 && v42 <= 9)
                    strcpy(m_world.m_o55CB0, aSr);
            }
            if (v39 > 0.0005)
                strcpy(m_world.m_o55CB0, aSt);
            m_dispatch->a46( 517, 5, 0, aSll,
                                      strlen(m_world.m_o55CB0) + 1,
                                      m_world.m_o55CB0, 10, 700);
            return 0;
        }
    }

    if (type > 3019)
    {
        if (type == 3020)
            m_map.m_o72810 = 1;
        return 0;
    }
    if (type != 3019)
    {
        switch (type)
        {
        case 2026:
        {
            int count = m_map.m_targetCount;
            int id = (int)p[0];
            int found = -1;
            m_map.m_o7E098 = id;
            for (int i = 0; i < count; ++i)
            {
                if (m_map.m_targets[i].id == id)
                {
                    found = i;
                    break;
                }
            }
            m_map.m_currentIndex = found;
            m_map.m_currentId = id;
            NAV_ENTITY_OBJ * e = m_api->a40((dword)id);
            if (e)
            {
                NAVIGATOR_SHIP_DATA * ship = e->m_ship;
                m_ui.m_currentShip = ship;
                if (ship)
                {
                    if (_strcmpi(m_world.m_o565B8, aOcean_5))
                    {
                        NAVIGATOR_IDF idf2;
                        int v61 = (int)m_api->a42(aFortCannon, 0);
                        dword_10015148[0] = -1;
                        m_map.m_o7E094 = 1;
                        m_api->a40((dword)v61);
                        if (idf2.Open(FileName))
                        {
                            int v83 = idf2.FindKey(m_world.m_o565B8);
                            if (v83 >= 0)
                            {
                                NAV_ISLAND_TOWN_LIST * list =
                                    (NAV_ISLAND_TOWN_LIST *)ship->m_9C;
                                if (list)
                                {
                                    int v64 = 0;
                                    if (list->m_count > 0)
                                    {
                                        while (v64 < list->m_count)
                                        {
                                            if (!_strcmpi(m_world.m_o565B8,
                                                          list->m_entries[v64].m_name))
                                            {
                                                dword_10015148[0] =
                                                    list->m_entries[v64].m_nation;
                                                break;
                                            }
                                            ++v64;
                                        }
                                    }
                                }
                                else
                                {
                                    const char * v66 =
                                        idf2.GetField(v83, aNation_0);
                                    sscanf(v66, aD_31, &dword_10015148[0]);
                                }
                                {
                                    const char * v67 =
                                        idf2.GetField(v83, aTown_0);
                                    if (v67 && strlen(v67))
                                        m_map.m_o7E094 = 0;
                                }
                            }
                            idf2.Close();
                        }
                    }
                    else
                    {
                        ship->m_94 &= 0xFFFFFFEDu;
                    }
                    m_ui.m_o7F3EC = ship->GetItemCount(aCannonballs);
                    m_ui.m_o7F3F0 = ship->GetItemCount(aGrapes);
                    m_ui.m_o7F3F4 = ship->GetItemCount(aKnippels);
                    m_ui.m_o7F3F8 = ship->GetItemCount(aBombs);
                    SelectAmmo(ship->m_name);
                }
            }
            break;
        }
        case 2027:
        {
            int v69 = (int)p[0];
            m_ui.m_o7F2D0 = v69;
            if (m_ui.m_currentShip)
                SelectAmmo(m_ui.m_currentShip->m_name);
            break;
        }
        case 2028:
            SelectAmmo((char *)&p[1]);
            break;
        case 2031:
            if (m_ui.m_o7F418)
                return 0;
            return (dword)&m_ui.m_camX;
        case 2032:
        {
            int v48 = (int)p[0];
            NAV_VEC3 locate;
            memcpy(&locate, &p[2], sizeof(locate));
            NAV_ENTITY_OBJ * e = m_api->a40((dword)v48);
            if (e)
                flt_10015088 = e->m_124 * 4.0f;
            if (flt_10015088 <= 0.0f)
                flt_10015088 = 3.0f;
            NAV_VEC3 out;
            FindNearbyPoint(&out, v48, &locate);
            flt_10015088 = 3.0f;
            if (e)
            {
                e->m_140 = out.x;
                e->m_144 = out.y;
                e->m_148 = out.z;
                m_api->a46(1639, (dword)v48, 0, 0);
                if (v48 == m_map.m_currentId)
                    m_api->a46(2033, (dword)v48, 0, 0);
            }
            break;
        }
        case 2034:
            m_map.m_o7E008 = NavBitsToFloat(p[0]);
            if (m_map.m_o7E008 < 0.0f)
                m_map.m_o7E008 = 0.0f;
            m_map.m_o7E008 = (float)sqrt((double)m_map.m_o7E008);
            break;
        default:
            break;
        }
        return 0;
    }

    dword_100179A0 = 0;
    dword_100179A4 = 0;
    memset(dword_100179A8, 0, sizeof(dword_100179A8));
    if (m_map.m_targetCount > 0)
    {
        int idx = 0;
        while (idx < m_map.m_targetCount)
        {
            int targetId = m_map.m_targets[idx].id;
            if (targetId != m_map.m_currentId)
            {
                NAV_ENTITY_OBJ * e = m_api->a40((dword)targetId);
                if (e)
                {
                    NAVIGATOR_SHIP_DATA * ship = e->m_ship;
                    if (ship && ship->m_1C4 == 2)
                        dword_100179A8[dword_100179A0++] = ship;
                }
            }
            ++idx;
        }
    }
    dword_100179A4 = 4 * dword_100179A0;
    return (dword)&dword_100179A0;
}

