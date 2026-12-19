#include <windows.h>
#include "face.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "ABORDAGE_LOADER.h"

// Module strings in reference .data order.
static char g_toolbarWhiteZa[28] = "toolbar\\white-zapolnenie.tf";
static char g_navigator[10] = "navigator";
static char g_ll[3] = "ll";
static char g_cameraFollow[14] = "camera_follow";
static char g_expPointForAbo[25] = "#exp_point_for_abordage#";
static char g_s_4[2] = "s";
static char g_messageTermina[17] = "message_terminal";
static char g_boarding_0[9] = "boarding";
static char g_boarding[9] = "boarding";
static char g_sl[3] = "sl";
static char g_ll_0[3] = "ll";
static char g_none_0[5] = "none";
static char g_none[5] = "none";
static char g_s_5[2] = "s";

static double __stdcall NormalizeAngle(float a)
{
    double result = a;

    if (result >= g_twoPi)
        result -= (double)((int)(result * g_inv2Pi) * 2) * g_pi;

    if (result < g_zeroF)
        return result + (double)((int)(result * g_inv2Pi) * -2) * g_pi +
               g_twoPi;

    return result;
}

static double __stdcall CalcAngle(float x1, float y1, float x2, float y2)
{
    float dx = x1 - x2;

    if (dx == g_zeroF)
        return NormalizeAngle((float)(g_zeroF - g_pi));

    double ratio = (y1 - y2) / dx;
    double result;

    if (x1 > x2)
        result = g_piHalf - atan(ratio) - g_pi;
    else
        result = g_threePiHalf - atan(ratio) - g_pi;

    return NormalizeAngle((float)result);
}

static void __fastcall InitFace(TEXTURED_SPRITE_FACE * face, dword color,
                                float x, float y, float u, float v,
                                float tw, float th, dword back)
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
    return new ABORDAGE_LOADER;
}

ABORDAGE_LOADER::~ABORDAGE_LOADER()
{
    ReleaseNodes();

    if (m_world.path)
        delete m_world.path;
}

dword ABORDAGE_LOADER::Init(void * api)
{
    m_world.api = (VAPI *)api;

    if (!api)
        return 0;

    m_world.extra = (VAPI *)m_world.api->v60(-1);

    if (!m_world.extra)
        return 0;

    m_world.service = (SERVICE *)m_world.api->v59(m_world.api->v50(), 2);
    m_world.nodeApi = (ABORDAGE_NODE_SERVICE *)m_world.api->v59(m_world.api->v50(), 1);
    InitNodes(m_world.nodeApi);

    m_world.api->v62(1, m_04, 0);

    m_world.service3 = (SERVICE *)m_world.api->v59(m_world.api->v50(), 3);

    if (!m_world.service3)
        return 0;

    m_flags = 1;
    m_world.unk_33924 = 0;

    ABORDAGE_GAMEINFO * info = (ABORDAGE_GAMEINFO *)m_world.api->v31();

    if (!info)
        return 0;

    m_world.path = new ABORDAGE_LOADER_PATH(&g_default[4], &g_default[0],
                                            info->m_name);
    m_world.active = 0;
    m_handle1 = -1;

    m_world.api->v29(&m_world.screenW);

    int size[2];
    m_world.api->v29(size);

    m_world.texture = m_world.service->v06(g_toolbarWhiteZa);

    InitFace(&m_world.faces[0], 0x00FFFFFF, 0.0f, 0.0f, 0.0f, 0.5f,
             0.0f, 0.0f, 0xFF000000);
    InitFace(&m_world.faces[1], 0x00FFFFFF, (float)m_world.screenW, 0.0f,
             0.0f, 0.5f, 0.0f, 0.0f, 0xFF000000);
    InitFace(&m_world.faces[2], 0x00FFFFFF, (float)m_world.screenW,
             (float)m_world.screenH, 0.0f, 0.5f, 0.0f, 0.0f, 0xFF000000);
    InitFace(&m_world.faces[3], 0x00FFFFFF, 0.0f, (float)m_world.screenH,
             0.0f, 0.5f, 0.0f, 0.0f, 0xFF000000);
    memcpy(&m_world.faces[4], &m_world.faces[0], 0x20);

    memset(&m_world.nodeDesc, 0, sizeof(m_world.nodeDesc));
    m_world.nodeDesc.width = size[0];
    m_world.nodeDesc.height = size[1];

    m_handle1 = AllocateNode(&m_world.nodeDesc);
    m_handle2 = AllocateNode(&m_world.nodeDesc);

    if (m_handle1 < 0)
        return 0;

    m_world.scaleX = (float)size[0] * g_inv800;
    m_world.scaleY = (float)size[1] * g_inv600;

    SetCurrentNode(m_handle1);
    SetScale(m_world.scaleX, m_world.scaleY);
    SetCurrentNode(m_handle1);

    m_world.width3 = (int)(m_world.scaleX * g_three);
    m_world.height3 = (int)(m_world.scaleY * g_three);
    m_world.m_34B3C = 0.5f;

    m_world.LoadAll();

    m_world.api->v77(2, 0);

    m_world.timer = 0.0f;
    m_world.unk_34DB8 = 0;
    m_world.screenWf = 1.0f;
    m_world.alpha2 = 0.0f;
    m_world.alpha1 = 1.0f;
    m_world.state = 1;
    m_world.m_34B30 = 1.0f;
    m_world.m_34B38 = 1.2f;

    srand((unsigned)GetTickCount());
    m_world.lastTick = GetTickCount();
    m_world.navigatorId = (dword)m_world.api->v42(g_navigator, 0);
    m_world.navigatorEvent = (dword)m_world.api->v46(
        2030, m_world.navigatorId, 0, g_ll, 1, 900);

    m_gameInfo = (ABORDAGE_GAMEINFO *)m_world.api->v31();

    if (!m_gameInfo)
        return 0;

    memcpy(&m_gameInfo1, m_gameInfo, sizeof(ABORDAGE_GAMEINFO));
    memcpy(&m_gameInfo2, m_gameInfo, sizeof(ABORDAGE_GAMEINFO));

    m_gameInfo1.m_6C = 0x10;
    m_gameInfo1.m_A0 = 1;
    m_world.api->v32(&m_gameInfo1, 0);

    m_world.unk_33914 = 0;
    m_world.unk_33918 = 0;
    m_world.shade = 255;

    return 1;
}

dword ABORDAGE_LOADER::Realize(dword delta)
{
    (void)delta;

    POINT point;
    GetCursorPoint(&point);

    if (m_world.active)
        return 1;

    dword now = GetTickCount();
    m_world.tickDelta = now - m_world.lastTick;
    m_world.tickNow = now;
    m_world.lastTick = now;

    ABORDAGE_NODE * node = (ABORDAGE_NODE *)m_world.api->v75(0);

    if (m_world.state != 0)
    {
        m_world.unk_34DB8 = 0;
        m_world.screenWf = 1.0f;

        m_world.timer = (float)m_world.tickDelta + m_world.timer;
        float t = m_world.timer * g_inv1500;

        if (m_world.state > 0)
        {
            m_world.shade = (int)(g_255 - t * g_105);
            m_world.alpha2 = t * g_0p15;
            m_world.alpha1 = g_one - t * g_0p15;
        }
        else
        {
            int shade = (int)(g_150 - t * g_150);
            if (shade < 0)
                shade = 0;
            m_world.shade = shade;
            m_world.alpha2 = g_0p15;
            m_world.alpha1 = 0.85f;
        }

        m_world.unk_34DB8 = 0;
        m_world.screenWf = (float)m_world.screenW;
        m_world.alpha2 = (float)m_world.screenH * m_world.alpha2;
        m_world.alpha1 = (float)m_world.screenH * m_world.alpha1;

        node->m_34 = (int)m_world.alpha2;
        node->m_3C = (int)m_world.alpha1;

        float offset = t * g_0p2 * m_world.state;
        node->kind = 5;
        node->id = -1;
        node->m_24 = 0.4f;
        node->m_2C = 0;
        node->m_1C = 1.4f;
        m_world.m_34B34 = offset + m_world.m_34B38;
        node->x = m_world.m_34B34;

        float angle = m_world.entity1->m_150 - g_piHalf +
                      m_world.angleOffset;
        float nodeX = m_world.entity1->m_140 +
                      2.0f * (float)sin(angle);
        float nodeY = m_world.entity1->m_148 +
                      2.0f * (float)cos(angle);
        node->y = nodeX;
        node->z = nodeY;

        node->angle = (float)(CalcAngle(m_world.entity1->m_140,
                                        m_world.entity1->m_148,
                                        nodeX, nodeY) + g_pi);

        if (m_world.timer >= g_fadeTime)
        {
            m_world.m_34B38 = m_world.m_34B34;

            if (m_world.state == -1)
            {
                node->kind |= 4;
                m_world.alpha1 = (float)m_world.screenH;
                m_world.alpha2 = 0.0f;
                node->id = (dword)m_world.api->v42(g_cameraFollow, 0);
                m_world.api->v71(0, node);
            }

            if (m_world.state == 1)
            {
                m_world.timer = 0.0f;
                m_world.api->v77(2, 0);
                m_world.state = 0;
            }
        }

        m_world.entity2->m_140 = m_world.posX;
        m_world.entity2->m_148 = m_world.posZ;
        m_world.entity1->m_140 = m_world.e1x;
        m_world.entity1->m_148 = m_world.e1y;
        return 1;
    }

    m_world.timer = (float)m_world.tickDelta + m_world.timer;

    ABORDAGE_ENTITY * entity2 = m_world.entity2;
    ABORDAGE_ENTITY * entity1 = m_world.entity1;
    entity1->m_140 = m_world.e1x;

    float t = (m_world.distance - m_world.stopDistance) *
              (m_world.timer / m_world.travelDen);

    m_world.posX = t * m_world.dx + m_world.e2x;
    m_world.posZ = t * m_world.dy + m_world.e2y;
    entity2->m_140 = m_world.posX;
    entity2->m_148 = m_world.posZ;
    entity1->m_148 = m_world.e1y;

    if (m_world.timer >= m_world.travelDen)
    {
        m_world.state = -1;
        m_world.timer = 0.0f;
    }

    node->m_34 = (int)m_world.alpha2;
    node->m_3C = (int)m_world.alpha1;

    float angle = m_world.entity1->m_150 - g_piHalf + m_world.angleOffset;
    float nodeX = m_world.entity1->m_140 + 2.0f * (float)sin(angle);
    float nodeY = m_world.e1y + 2.0f * (float)cos(angle);

    node->kind = 1;
    node->x = m_world.m_34B38;
    node->y = nodeX;
    node->z = nodeY;
    node->angle = (float)(CalcAngle(m_world.entity1->m_140, m_world.e1y,
                                    nodeX, nodeY) + g_pi);

    m_world.api->v71(0, node);
    return 1;
}

dword ABORDAGE_LOADER::f4(dword a, dword b)
{
    (void)a;

    if (m_world.api->v73(b) != 0)
        return 0;

    m_world.service->v27(0x0F, 0);
    m_world.service->v27(0x1B, 1);
    m_world.service->v27(0x13, 1);
    m_world.service->v27(0x14, 3);

    for (int i = 0; i < 5; ++i)
    {
        dword shade = m_world.shade;
        m_world.faces[i].color = (shade << 16) | (shade << 8) | shade;
    }

    m_world.service->v12(&m_world.faces[0], m_world.texture);
    m_world.service->v12(&m_world.faces[2], m_world.texture);
    m_world.service->v27(0x1B, 0);

    if (m_world.timer >= g_fadeTime)
    {
        if (m_world.state == -1)
        {
            ABORDAGE_SHIP_DATA * ship1 =
                (ABORDAGE_SHIP_DATA *)m_world.shipData1;
            ABORDAGE_SHIP_DATA * ship2 =
                (ABORDAGE_SHIP_DATA *)m_world.shipData2;

            float ratio1 = (float)(ship1->m_854 + 1) * ship1->m_52C;
            float ratio2 = (float)(ship2->m_854 + 1) * ship2->m_52C;

            if (ratio1 < g_one)
                ratio1 = 1.0f;

            if (ratio2 < g_one)
                ratio2 = g_one;

            int value = (int)((ship1->m_518 * ratio1) / ratio2);
            int exp = 10 * ((value + 10) / 10);

            char format[256];
            char buffer[256];
            strcpy(format, g_expPointForAbo);
            m_world.path->ResolveIni(format);
            sprintf(buffer, format, exp);

            m_world.api->v46(0x0E,
                             (dword)m_world.api->v42(g_messageTermina, 0),
                             0, g_s_4, strlen(buffer) + 1, buffer);

            m_world.entity2->m_140 = m_world.e2x;
            m_world.entity2->m_148 = m_world.e2y;

            m_world.extra->v46(3007, 5, 0, g_sl, strlen(g_boarding) + 1,
                               g_boarding_0, m_world.entity2->m_50);

            m_world.api->v46(2030, m_world.navigatorId, 0, g_ll_0,
                             m_world.navigatorEvent == 0, 900);

            m_world.state = 0;
            m_world.active = 1;

            ABORDAGE_NODE * node = (ABORDAGE_NODE *)m_world.api->v75(0);
            node->m_3C = m_world.screenH;
            node->m_34 = 0;
            node->kind = 1;
            m_world.api->v71(0, node);

            m_world.api->v45(17, 0, 0, g_s_5, strlen(g_none) + 1, g_none_0);

            m_gameInfo1.m_A0 = m_gameInfo2.m_A0;
            m_gameInfo1.m_6C = 0x10;
            m_world.api->v32(&m_gameInfo1, 0);
        }
    }

    return 1;
}

dword ABORDAGE_LOADER::f5(dword a, dword b, dword c)
{
    (void)a;
    (void)b;
    (void)c;
    return 1;
}

dword ABORDAGE_LOADER::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;

    switch (head.type)
    {
    case 0x0E:
    {
        m_world.id1 = message->reserved;
        m_world.id2 = message->argument;

        m_world.entity1 =
            (ABORDAGE_ENTITY *)m_world.api->v40(m_world.id1);
        m_world.entity2 =
            (ABORDAGE_ENTITY *)m_world.api->v40(m_world.id2);

        if (!m_world.entity1 || !m_world.entity2)
            return 1;

        m_world.shipData1 = m_world.entity2->m_50;
        m_world.shipData2 = m_world.entity1->m_50;
        m_world.stopDistance = m_world.entity1->m_11C +
                               m_world.entity2->m_11C + g_0p1;

        m_world.e1x = m_world.entity1->m_140;
        m_world.e1y = m_world.entity1->m_148;
        m_world.e2x = m_world.entity2->m_140;
        m_world.e2y = m_world.entity2->m_148;

        m_world.dx = m_world.e1x - m_world.e2x;
        m_world.dy = m_world.e1y - m_world.e2y;

        m_world.posX = m_world.e2x;
        m_world.posY = m_world.unk_338AC;
        m_world.posZ = m_world.e2y;

        m_world.distance = (float)sqrt(m_world.dy * m_world.dy +
                                       m_world.dx * m_world.dx);

        m_world.angleOffset = (float)CalcAngle(m_world.e2x, m_world.e2y,
                                              m_world.e1x, m_world.e1y);

        m_world.angleOffset =
            (NormalizeAngle((float)(
                 NormalizeAngle(m_world.entity1->m_150) -
                 m_world.angleOffset)) < g_pi)
                ? g_zeroD
                : g_pi;

        m_world.travelDen =
            (m_world.distance - m_world.stopDistance) * g_3000;
        return 1;
    }

    case 0x17:
        m_world.api->v77(2, 0);
        return 1;
    }

    return 1;
}
