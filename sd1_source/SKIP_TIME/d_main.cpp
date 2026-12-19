#include <windows.h>
#include "face.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "SKIP_TIME.h"

static __inline double CalcAngle(float x1, float y1, float x2, float y2)
{
    float dx = x1 - x2;
    double result;
    if (dx == g_zeroF)
    {
        result = g_zeroF;
    }
    else
    {
        double ratio = (y1 - y2) / dx;
        if (x1 > x2)
            result = g_piHalf - atan(ratio);
        else
            result = g_threePiHalf - atan(ratio);
    }
    result = result - g_pi;
    if (result >= g_twoPi)
        result -= (double)((int)(result * g_inv2Pi) * 2) * g_pi;
    if ((float)result < g_zeroF)
        result = result + (double)((int)(result * g_inv2Pi) * -2) * g_pi +
                 g_twoPi;
    return result;
}

static __inline void InitFace(TEXTURED_SPRITE_FACE * face, dword color, float x,
                              float y, float u, float v, float tw, float th,
                              dword back)
{
    face->color = color;
    face->x = x;
    face->y = y;
    face->u = u;
    face->back = back;
    face->tw = tw;
    face->th = th;
    face->v = v;
}

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new SKIP_TIME;
}

dword SKIP_TIME::Init(void * api)
{
    m_world.api = (VAPI *)api;
    if (!api)
        return 0;

    m_world.extra = m_world.api->v60(-1);
    if (!m_world.extra)
        return 0;

    m_world.service2 = (SERVICE *)m_world.api->v59(m_world.api->v50(), 2);
    m_world.service3 = (SERVICE *)m_world.api->v59(m_world.api->v50(), 3);
    if (!m_world.service3)
        return 0;

    m_world.nodeApi = (SKIP_NODE_SERVICE *)m_world.api->v59(m_world.api->v50(), 1);

    m_world.api->v62(1, m_04, 0);

    m_world.service3 = (SERVICE *)m_world.api->v59(m_world.api->v50(), 3);
    if (!m_world.service3)
        return 0;

    m_0C = 1;
    m_world.unk_3433C = 0;
    m_handle = -1;

    long size2[2];
    m_world.api->v29(&m_world.screenWidth);
    m_world.api->v29(size2);

    m_world.texture = m_world.service2->v06(g_toolbarWhiteZa);

    InitFace(&m_world.faces[0], 0x00FFFFFF, 0.0f, 0.0f, 0.0f, 0.5f,
             0.0f, 0.0f, 0xFF000000);
    InitFace(&m_world.faces[1], 0x00FFFFFF, (float)m_world.screenWidth, 0.0f,
             0.0f, 0.5f, 0.0f, 0.0f, 0xFF000000);
    InitFace(&m_world.faces[2], 0x00FFFFFF, (float)m_world.screenWidth,
             (float)m_world.screenHeight, 0.0f, 0.5f, 0.0f, 0.0f,
             0xFF000000);
    InitFace(&m_world.faces[3], 0x00FFFFFF, 0.0f,
             (float)m_world.screenHeight, 0.0f, 0.5f, 0.0f, 0.0f,
             0xFF000000);
    memcpy(&m_world.faces[4], &m_world.faces[0], sizeof(TEXTURED_SPRITE_FACE));

    memset(&m_world.nodeDesc, 0, sizeof(m_world.nodeDesc));
    m_world.nodeDesc.width = size2[0];
    m_world.nodeDesc.height = size2[1];

    m_world.width3 = (int)(m_world.scaleX * g_three);
    m_world.height3 = (int)(m_world.scaleY * g_three);

    m_world.unk_35548 = 0.5f;

    m_world.LoadAll();

    m_world.api->v77(2, 0);

    m_world.unk_35568 = 0;
    m_world.screenWf = 1.0f;
    m_world.alpha2 = 0.0f;
    m_world.alpha1 = 1.0f;
    m_world.state = 1;
    m_world.timer = 0.0f;
    m_world.alpha = 1.0f;
    m_world.offsetBase = 1.2f;

    srand((unsigned)GetTickCount());
    m_world.lastTick = GetTickCount();
    m_world.targetShip = 0;

    m_world.navigatorId = m_world.api->v42(g_navigator, 0);
    m_world.navigatorEvent = (dword)m_world.api->v46(
        2030, m_world.navigatorId, 0, g_ll, 1, 900);

    m_world.shipLinkCount = 0;
    int count = m_world.api->v38();
    for (int i = 0; i < count; ++i)
    {
        SKIP_GAME_OBJ * obj = (SKIP_GAME_OBJ *)m_world.api->v39(i);
        if (obj && (obj->m_flags40 & 4))
            AddShip((int)obj->m_id);
    }

    m_gameInfo = (SKIP_GAME_INFO *)m_world.api->v31();
    if (!m_gameInfo)
        return 0;

    memcpy(&m_gameInfo1, m_gameInfo, sizeof(SKIP_GAME_INFO));
    memcpy(&m_gameInfo2, m_gameInfo, sizeof(SKIP_GAME_INFO));

    m_gameInfo1.m_A0 = 1;
    m_gameInfo1.m_6C = 0x10;
    m_world.api->v32(&m_gameInfo1, 0);

    m_world.selection = (dword)-1;
    m_world.selectionArg = (dword)-1;
    m_world.unk_3432C = 0;
    m_world.unk_34330 = 0;
    m_world.timerInt = 3000;
    return 1;
}

int SKIP_TIME::AddShip(int id)
{
    if (id == (int)m_04)
        return 0;

    SKIP_ENTITY * entity = (SKIP_ENTITY *)m_world.api->v40((dword)id);
    if (!entity)
        return 0;

    if (m_world.shipLinkCount >= 256)
        return 0;

    for (int i = 0; i < m_world.shipLinkCount; ++i)
    {
        if ((int)m_world.shipLinks[i].id == id)
            return 1;
    }

    SKIP_SHIP_DATA * data = entity->m_ship;
    m_world.shipLinks[m_world.shipLinkCount].id = (dword)id;
    m_world.shipLinks[m_world.shipLinkCount].data = data;

    if (data && data->m_1C4 == 1)
        m_world.primaryShip = data;

    ++m_world.shipLinkCount;
    return 1;
}

int SKIP_TIME::IsOwnShip(int id)
{
    if (id < 0)
        return 0;
    if (!m_world.primaryShip)
        return 0;
    SKIP_ENTITY * entity = (SKIP_ENTITY *)m_world.api->v40((dword)id);
    if (!entity)
        return 0;
    SKIP_SHIP_DATA * data = entity->m_ship;
    if (!data)
        return 0;
    if (data == m_world.primaryShip)
        return 1;

    int index = 1;
    SKIP_SHIP_DATA ** group = (SKIP_SHIP_DATA **)m_world.primaryShip->m_group;
    while (index < 8)
    {
        if (data == *group)
            return 1;
        if (!*group)
            return 0;
        ++index;
        ++group;
    }
    return 0;
}

void SKIP_TIME::SelectBehavior8()
{
    if (!m_world.primaryShip)
        return;

    SKIP_ENTITY * shipA =
        (SKIP_ENTITY *)m_world.api->v40(m_world.selectionArg);
    SKIP_ENTITY * shipB =
        (SKIP_ENTITY *)m_world.api->v40(m_world.primaryShip->m_1BC);
    if (!shipA || !shipB)
        return;

    SKIP_SHIP_DATA * dataA = shipA->m_ship;
    if (!dataA)
        return;

    int idxPrimary =
        m_world.FindShipIndex(m_world.primaryShip->m_className);
    float speedPrimary = m_world.ships[idxPrimary].m_speedRate;
    int idxA = m_world.FindShipIndex(dataA->m_className);
    if (m_world.ships[idxA].m_speedRate <= speedPrimary + speedPrimary)
    {
        int index = 0;
        SKIP_SHIP_LINK * link = m_world.shipLinks;
        while (index < m_world.shipLinkCount)
        {
            SKIP_ENTITY * entity =
                (SKIP_ENTITY *)m_world.api->v40(link->id);
            if (entity)
            {
                SKIP_SHIP_DATA * data = entity->m_ship;
                if ((!data || (float)data->m_51C > g_zeroF))
                {
                    if (!IsOwnShip((int)link->id) ||
                        link->id == m_world.selectionArg)
                    {
                        if (link->id != m_world.selectionArg)
                        {
                            float vec[3];
                            vec[1] = 0.0f;
                            vec[0] = shipA->m_x -
                                     (float)(rand() % 5 + 4) *
                                     (float)cos(entity->m_angle);
                            vec[2] = shipA->m_z -
                                     (float)(rand() % 5 + 4) *
                                     (float)sin(entity->m_angle);

                            m_world.api->v46(2016, link->id, 0, g_f1, 1.0);
                            m_world.api->v46(2032, m_world.navigatorId, 0,
                                             g_ls1, link->id, 12, vec);
                        }
                    }
                    else
                    {
                        float vec[3];
                        vec[1] = 0.0f;
                        vec[0] = shipA->m_x + g_three;
                        vec[2] = shipA->m_z + g_three;

                        m_world.api->v46(2016, link->id, 0, g_f0, 1.0);
                        m_world.api->v46(2032, m_world.navigatorId, 0,
                                         g_ls0, link->id, 12, vec);

                        if (link->id == m_world.primaryShip->m_1BC)
                        {
                            entity->m_angle = (float)(CalcAngle(
                                shipA->m_x, shipA->m_z,
                                entity->m_x, entity->m_z) + g_pi);
                            m_world.api->v46(1639, link->id, 0, 0, 0);
                        }
                    }
                }
            }
            ++index;
            ++link;
        }
        return;
    }

    int spread = rand() % 4 + 3;
    int index = 0;
    SKIP_SHIP_LINK * link = m_world.shipLinks;
    while (index < m_world.shipLinkCount)
    {
        SKIP_ENTITY * entity =
            (SKIP_ENTITY *)m_world.api->v40(link->id);
        if (entity)
        {
            SKIP_SHIP_DATA * data = entity->m_ship;
            if (!data || (float)data->m_51C > g_zeroF)
            {
                float radius = (float)(spread * 5);
                float vec[3];
                vec[1] = 0.0f;
                vec[0] = entity->m_x +
                         radius * (float)cos(entity->m_angle);
                vec[2] = entity->m_z +
                         radius * (float)sin(entity->m_angle);

                m_world.api->v46(2016, link->id, 0, g_f2, 1.0);
                m_world.api->v46(2032, m_world.navigatorId, 0, g_ls2,
                                 link->id, 12, vec);

                if (link->id == m_world.primaryShip->m_1BC)
                {
                    entity->m_angle = (float)(CalcAngle(
                        shipA->m_x, shipA->m_z,
                        entity->m_x, entity->m_z) + g_pi);
                    m_world.api->v46(1639, link->id, 0, 0, 0);
                }
            }
        }
        ++index;
        ++link;
    }
}

void SKIP_TIME::SelectBehaviorDefault()
{
    if (!m_world.primaryShip)
        return;

    int index = 0;
    SKIP_SHIP_LINK * link = m_world.shipLinks;
    while (index < m_world.shipLinkCount)
    {
        if (!IsOwnShip((int)link->id))
        {
            SKIP_ENTITY * entity =
                (SKIP_ENTITY *)m_world.api->v40(link->id);
            if (entity)
            {
                SKIP_SHIP_DATA * data = entity->m_ship;
                if ((!data || (float)data->m_51C > g_zeroF) &&
                    entity->m_19C != g_zeroF)
                {
                    float vec[3];
                    vec[1] = 0.5f;
                    vec[0] = (float)(cos(entity->m_angle) * g_seven +
                                     entity->m_x);
                    vec[2] = (float)(sin(entity->m_angle) * g_seven +
                                     entity->m_z);

                    m_world.api->v46(2016, link->id, 0, g_f3, 0.0);
                    m_world.api->v46(2032, m_world.navigatorId, 0, g_ls3,
                                     link->id, 12, vec);
                }
            }
        }
        ++index;
        ++link;
    }
}

void SKIP_TIME::SelectBehavior7()
{
    if (!m_world.primaryShip)
        return;

    SKIP_ENTITY * primary =
        (SKIP_ENTITY *)m_world.api->v40(m_world.primaryShip->m_1BC);
    float * vector = (float *)m_world.api->v46(
        2031, m_world.navigatorId, 0, 0);
    if (!vector)
        return;
    if (!m_world.primaryShip)
        return;

    for (int i = -1; i < m_world.shipLinkCount; ++i)
    {
        if (i >= 0)
        {
            int id = (int)m_world.shipLinks[i].id;
            if (!IsOwnShip(id))
                continue;
            if (id == (int)m_world.primaryShip->m_1BC)
                continue;
        }

        int id = (i < 0) ? (int)m_world.primaryShip->m_1BC
                         : (int)m_world.shipLinks[i].id;
        SKIP_ENTITY * entity =
            (SKIP_ENTITY *)m_world.api->v40((dword)id);
        if (!entity)
            continue;
        SKIP_SHIP_DATA * data = entity->m_ship;
        if (data && (float)data->m_51C <= g_zeroF)
            continue;

        m_world.api->v46(2016, id, 0, g_f4, 0.0);
        m_world.api->v46(2032, m_world.navigatorId, 0, g_ls4,
                         id, 12, vector);

        if (id == (int)m_world.primaryShip->m_1BC)
        {
            primary->m_angle = (float)CalcAngle(
                primary->m_x, primary->m_z, vector[0], vector[2]);
            m_world.api->v46(1639, id, 0, 0, 0);
        }
    }
}

dword SKIP_TIME::Realize(dword delta)
{
    (void)delta;

    DWORD now = GetTickCount();
    m_world.tickDelta = now - m_world.lastTick;
    m_world.tickNow = now;
    m_world.lastTick = now;

    SKIP_NODE * node = (SKIP_NODE *)m_world.api->v75(0);
    dword elapsed = m_world.tickDelta;

    if (m_world.state == 0)
    {
        m_world.timerInt -= elapsed;
        return 1;
    }

    m_world.timer = (float)m_world.tickDelta + m_world.timer;
    if (m_world.timer > g_fadeTime)
        m_world.timer = g_fadeTime;

    m_world.alpha = m_world.timer * g_inv1500;
    if (m_world.state > 0)
        m_world.alpha = g_one - m_world.alpha;
    m_world.api->v33(m_world.alpha, 0);
    m_world.service3->v09(m_world.alpha);

    m_world.unk_35568 = 0;
    m_world.screenWf = 1.0f;

    float t = m_world.timer * g_inv1500;
    if (m_world.state > 0)
    {
        m_world.shade = (int)(g_255 - t * g_105);
        float a = t * g_0p15;
        m_world.alpha2 = a;
        m_world.alpha1 = g_one - a;
    }
    else
    {
        m_world.shade = (int)(t * g_105 + g_150);
        float a = t * g_0p15;
        m_world.alpha2 = g_0p15 - a;
        m_world.alpha1 = a + g_0p85;
    }

    m_world.unk_35568 = 0;
    m_world.screenWf = (float)m_world.screenWidth;
    m_world.alpha2 = (float)m_world.screenHeight * m_world.alpha2;
    m_world.alpha1 = (float)m_world.screenHeight * m_world.alpha1;

    node->m_34 = (int)m_world.alpha2;
    node->m_3C = (int)m_world.alpha1;
    node->kind = 1;

    m_world.offset = t * g_0p2 * m_world.state + m_world.offsetBase;
    node->x = m_world.offset;

    m_world.api->v71(0, node);

    if (m_world.timer < g_fadeTime)
        return 1;

    m_world.offsetBase = m_world.offset;

    if (m_world.state == -1)
    {
        m_world.api->v33(1.0f, 0);
        m_world.api->v45(17, 0, 0, g_s_4, strlen(g_none) + 1, g_none_0);
        m_world.api->v77(2, 0);

        if ((*(byte *)((char *)m_world.api->v31() + 0x14) & 1) != 0)
            m_world.service2->v27(2, 2);

        m_world.api->v46(2030, m_world.navigatorId, 0, g_ll_0,
                         m_world.navigatorEvent == 0, 900);
        m_gameInfo1.m_A0 = m_gameInfo2.m_A0;
        m_gameInfo1.m_6C = 0x10;
        m_world.api->v32(&m_gameInfo1, 0);
    }

    if (m_world.state == 1)
    {
        m_world.state = 0;
        m_world.api->v31();

        long handle = m_world.nodeApi->CreateNode(&m_world.nodeDesc);
        m_handle = handle;
        m_world.nodeApi->n05(0, handle, -1, &m_world.nodeDesc,
                             &m_world.nodeDesc, 0);

        m_world.api->v46(34, 0, 3, 0);
        m_world.api->v77(2, 0);

        if (m_world.selection == 7)
            SelectBehavior7();
        else if (m_world.selection == 8)
            SelectBehavior8();
        else
            SelectBehaviorDefault();
    }

    m_world.state = 0;
    m_world.timerInt = 3000;
    return 1;
}

dword SKIP_TIME::f4(dword a, dword b)
{
    (void)a;

    if (m_world.api->v73(b) != 0)
        return 0;

    if (m_world.timerInt <= 0)
    {
        if (m_world.state >= 0)
        {
            m_world.api->v33(1.0f, 0);
            m_world.state = -1;
            m_world.timer = 0.0f;
            m_world.api->v46(34, 0, 2, 0);
            m_world.api->v77(2, 0);
        }
    }

    if (m_world.state != 0)
    {
        m_world.service2->v27(0x0F, 0);
        m_world.service2->v27(0x1B, 1);
        m_world.service2->v27(0x13, 1);
        m_world.service2->v27(0x14, 3);

        for (int i = 0; i < 5; ++i)
        {
            dword shade = (dword)m_world.shade;
            m_world.faces[i].color =
                shade | ((shade | (shade << 8)) << 8);
        }

        m_world.service2->v12(&m_world.faces[0], m_world.texture);
        m_world.service2->v12(&m_world.faces[2], m_world.texture);
        m_world.service2->v27(0x1B, 0);
        return 1;
    }

    m_world.nodeApi->n05(0, -2, m_handle, &m_world.nodeDesc,
                         &m_world.nodeDesc, 0);
    return 1;
}

dword SKIP_TIME::f5(dword a, dword b, dword c)
{
    (void)a;
    (void)b;
    (void)c;
    return 1;
}

dword SKIP_TIME::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;

    switch (head.type)
    {
    case 0x17:
        m_world.api->v77(2, 0);
        break;
    case 0x7D7:
        m_world.selection = message->reserved;
        m_world.selectionArg = message->argument;
        break;
    case 0x7EA:
    {
        m_world.targetId = message->reserved;
        SKIP_ENTITY * entity =
            (SKIP_ENTITY *)m_world.api->v40(m_world.targetId);
        if (entity)
            m_world.targetShip = (dword)entity->m_ship;
        break;
    }
    default:
        break;
    }
    return 1;
}
