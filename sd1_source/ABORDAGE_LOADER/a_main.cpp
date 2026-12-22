#include <windows.h>
#include "face.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "ABORDAGE_LOADER.h"
#include "message_cursor.h"

// Module strings in reference .data order.
static char g_toolbarWhiteTexture[28] = "toolbar\\white-zapolnenie.tf";
static char g_navigatorKey[10] = "navigator";
static char g_navigationEventLl[3] = "ll";
static char g_cameraFollowKey[14] = "camera_follow";
static char g_boardingExpFormat[25] = "#exp_point_for_abordage#";
static char g_eventTypeString[2] = "s";
static char g_messageTerminalKey[17] = "message_terminal";
static char g_boardingStringArg[9] = "boarding";
static char g_boardingString[9] = "boarding";
static char g_boardingCommandSl[3] = "sl";
static char g_navigationResetLl[3] = "ll";
static char g_noneStringArg[5] = "none";
static char g_noneString[5] = "none";
static char g_statusTypeString[2] = "s";

static double __stdcall NormalizeAngle(float angle)
{
    double normalized = angle;

    if (normalized >= g_twoPi)
        normalized -= (double)((int)(normalized * g_inv2Pi) * 2) * g_pi;

    if (normalized < g_zeroF)
        return normalized + (double)((int)(normalized * g_inv2Pi) * -2) * g_pi + g_twoPi;

    return normalized;
}

static double __stdcall CalcAngle(float sourceX, float sourceY, float targetX, float targetY)
{
    float deltaX = sourceX - targetX;

    if (deltaX == g_zeroF)
        return NormalizeAngle((float)(g_zeroF - g_pi));

    double slope = (sourceY - targetY) / deltaX;
    double angle;

    if (sourceX > targetX)
        angle = g_piHalf - atan(slope) - g_pi;
    else
        angle = g_threePiHalf - atan(slope) - g_pi;

    return NormalizeAngle((float)angle);
}

static void __fastcall InitFace(TEXTURED_SPRITE_FACE *face, dword color, float x, float y, float u, float v, float tw,
                                float th, dword back)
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

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new ABORDAGE_LOADER;
}

ABORDAGE_LOADER::~ABORDAGE_LOADER()
{
    ReleaseNodes();

    if (m_world.path)
        delete m_world.path;
}

dword ABORDAGE_LOADER::Init(void *api)
{
    m_world.api = (VAPI *)api;

    if (!api)
        return 0;

    m_world.extra = (VAPI *)m_world.api->GetCoreInterface(-1);

    if (!m_world.extra)
        return 0;

    m_world.service = (SERVICE *)m_world.api->GetService(m_world.api->GetLayerId(), 2);
    m_world.nodeApi = (API2D *)m_world.api->GetService(m_world.api->GetLayerId(), 1);
    InitNodes(m_world.nodeApi);

    m_world.api->SetWatcher(1, m_ownShipId, 0);

    m_world.m_soundService = (SOUND_API *)m_world.api->GetService(m_world.api->GetLayerId(), 3);

    if (!m_world.m_soundService)
        return 0;

    m_flags = 1;
    m_world.unk_33924 = 0;

    ENGINE_CONFIG *gameInfo = (ENGINE_CONFIG *)m_world.api->GetGameConfig();

    if (!gameInfo)
        return 0;

    m_world.path = new ABORDAGE_LOADER_PATH(&g_defaultPath[4], &g_defaultPath[0], gameInfo->language);
    m_world.active = 0;
    m_handle1 = -1;

    m_world.api->GetScreenSize(&m_world.screenW);

    int nodeSize[2];
    m_world.api->GetScreenSize(nodeSize);

    m_world.texture = m_world.service->LoadTextureResource((dword)g_toolbarWhiteTexture);

    InitFace(&m_world.faces[0], 0x00FFFFFF, 0.0f, 0.0f, 0.0f, 0.5f, 0.0f, 0.0f, 0xFF000000);
    InitFace(&m_world.faces[1], 0x00FFFFFF, (float)m_world.screenW, 0.0f, 0.0f, 0.5f, 0.0f, 0.0f, 0xFF000000);
    InitFace(&m_world.faces[2], 0x00FFFFFF, (float)m_world.screenW, (float)m_world.screenH, 0.0f, 0.5f, 0.0f, 0.0f,
             0xFF000000);
    InitFace(&m_world.faces[3], 0x00FFFFFF, 0.0f, (float)m_world.screenH, 0.0f, 0.5f, 0.0f, 0.0f, 0xFF000000);
    memcpy(&m_world.faces[4], &m_world.faces[0], 0x20);

    memset(&m_world.spriteRect, 0, sizeof(m_world.spriteRect));
    m_world.spriteRect.right = nodeSize[0];
    m_world.spriteRect.bottom = nodeSize[1];

    m_handle1 = AllocateNode(&m_world.spriteRect);
    m_handle2 = AllocateNode(&m_world.spriteRect);

    if (m_handle1 < 0)
        return 0;

    m_world.scaleX = (float)nodeSize[0] * g_inv800;
    m_world.scaleY = (float)nodeSize[1] * g_inv600;

    SetCurrentNode(m_handle1);
    SetScale(m_world.scaleX, m_world.scaleY);
    SetCurrentNode(m_handle1);

    m_world.width3 = (int)(m_world.scaleX * g_three);
    m_world.height3 = (int)(m_world.scaleY * g_three);
    m_world.unk_34B3C = 0.5f;

    m_world.LoadAll();

    m_world.api->SetupCursor(2, 0);

    m_world.fadeTimer = 0.0f;
    m_world.unk_34DB8 = 0;
    m_world.screenWf = 1.0f;
    m_world.viewportTop = 0.0f;
    m_world.viewportBottom = 1.0f;
    m_world.fadeState = 1;
    m_world.unk_34B30 = 1.0f;
    m_world.baseFov = 1.2f;

    srand((unsigned)GetTickCount());
    m_world.lastTick = GetTickCount();
    m_world.navigatorId = (dword)m_world.api->FindEntityByName(g_navigatorKey, 0);
    m_world.navigatorEvent =
        (dword)m_world.api->Send_Message(2030, m_world.navigatorId, 0, g_navigationEventLl, 1, 900);

    m_gameInfo = (ENGINE_CONFIG *)m_world.api->GetGameConfig();

    if (!m_gameInfo)
        return 0;

    memcpy(&m_gameInfo1, m_gameInfo, sizeof(ENGINE_CONFIG));
    memcpy(&m_gameInfo2, m_gameInfo, sizeof(ENGINE_CONFIG));

    m_gameInfo1.changeFlags = 0x10;
    m_gameInfo1.clearScreen = 1;
    m_world.api->ChangeMode(&m_gameInfo1, 0);

    m_world.unk_33914 = 0;
    m_world.unk_33918 = 0;
    m_world.shadeLevel = 255;

    return 1;
}

dword ABORDAGE_LOADER::Execute(dword)
{

    POINT cursorPoint;
    GetCursorPoint(&cursorPoint);

    if (m_world.active)
        return 1;

    dword currentTick = GetTickCount();
    m_world.tickDelta = currentTick - m_world.lastTick;
    m_world.tickNow = currentTick;
    m_world.lastTick = currentTick;

    CAMERA_NODE *node = (CAMERA_NODE *)m_world.api->GetCamera(0);

    if (m_world.fadeState != 0)
    {
        m_world.unk_34DB8 = 0;
        m_world.screenWf = 1.0f;

        m_world.fadeTimer = (float)m_world.tickDelta + m_world.fadeTimer;
        float fadeProgress = m_world.fadeTimer * g_inv1500;

        if (m_world.fadeState > 0)
        {
            m_world.shadeLevel = (int)(g_255 - fadeProgress * g_105);
            m_world.viewportTop = fadeProgress * g_0p15;
            m_world.viewportBottom = g_one - fadeProgress * g_0p15;
        }
        else
        {
            int shadeValue = (int)(g_150 - fadeProgress * g_150);
            if (shadeValue < 0)
                shadeValue = 0;
            m_world.shadeLevel = shadeValue;
            m_world.viewportTop = g_0p15;
            m_world.viewportBottom = 0.85f;
        }

        m_world.unk_34DB8 = 0;
        m_world.screenWf = (float)m_world.screenW;
        m_world.viewportTop = (float)m_world.screenH * m_world.viewportTop;
        m_world.viewportBottom = (float)m_world.screenH * m_world.viewportBottom;

        node->m_rect[1] = (int)m_world.viewportTop;
        node->m_rect[3] = (int)m_world.viewportBottom;

        float fadeOffset = fadeProgress * g_0p2 * m_world.fadeState;
        node->m_flags = 5;
        node->m_entityA = -1;
        node->m_vecB[0] = 0.4f;
        node->m_vecB[2] = 0;
        node->m_vecA[1] = 1.4f;
        m_world.fov = fadeOffset + m_world.baseFov;
        node->m_fov = m_world.fov;

        float nodeAngle = m_world.entity1->m_rotation[1] - g_piHalf + m_world.angleOffset;
        float nodeX = m_world.entity1->m_position[0] + 2.0f * (float)sin(nodeAngle);
        float nodeY = m_world.entity1->m_position[2] + 2.0f * (float)cos(nodeAngle);
        node->m_vecA[0] = nodeX;
        node->m_vecA[2] = nodeY;

        node->m_vecB[1] =
            (float)(CalcAngle(m_world.entity1->m_position[0], m_world.entity1->m_position[2], nodeX, nodeY) + g_pi);

        if (m_world.fadeTimer >= g_fadeTime)
        {
            m_world.baseFov = m_world.fov;

            if (m_world.fadeState == -1)
            {
                node->m_flags |= 4;
                m_world.viewportBottom = (float)m_world.screenH;
                m_world.viewportTop = 0.0f;
                node->m_entityA = (int)m_world.api->FindEntityByName(g_cameraFollowKey, 0);
                m_world.api->UpdateCamera(0, node);
            }

            if (m_world.fadeState == 1)
            {
                m_world.fadeTimer = 0.0f;
                m_world.api->SetupCursor(2, 0);
                m_world.fadeState = 0;
            }
        }

        m_world.entity2->m_position[0] = m_world.posX;
        m_world.entity2->m_position[2] = m_world.posZ;
        m_world.entity1->m_position[0] = m_world.entity1X;
        m_world.entity1->m_position[2] = m_world.entity1Y;
        return 1;
    }

    m_world.fadeTimer = (float)m_world.tickDelta + m_world.fadeTimer;

    GAME_ENTITY_VIEW *entity2 = m_world.entity2;
    GAME_ENTITY_VIEW *entity1 = m_world.entity1;
    entity1->m_position[0] = m_world.entity1X;

    float travelProgress = (m_world.distance - m_world.stopDistance) * (m_world.fadeTimer / m_world.travelDuration);

    m_world.posX = travelProgress * m_world.deltaX + m_world.entity2X;
    m_world.posZ = travelProgress * m_world.deltaY + m_world.entity2Y;
    entity2->m_position[0] = m_world.posX;
    entity2->m_position[2] = m_world.posZ;
    entity1->m_position[2] = m_world.entity1Y;

    if (m_world.fadeTimer >= m_world.travelDuration)
    {
        m_world.fadeState = -1;
        m_world.fadeTimer = 0.0f;
    }

    node->m_rect[1] = (int)m_world.viewportTop;
    node->m_rect[3] = (int)m_world.viewportBottom;

    float nodeAngle = m_world.entity1->m_rotation[1] - g_piHalf + m_world.angleOffset;
    float nodeX = m_world.entity1->m_position[0] + 2.0f * (float)sin(nodeAngle);
    float nodeY = m_world.entity1Y + 2.0f * (float)cos(nodeAngle);

    node->m_flags = 1;
    node->m_fov = m_world.baseFov;
    node->m_vecA[0] = nodeX;
    node->m_vecA[2] = nodeY;
    node->m_vecB[1] = (float)(CalcAngle(m_world.entity1->m_position[0], m_world.entity1Y, nodeX, nodeY) + g_pi);

    m_world.api->UpdateCamera(0, node);
    return 1;
}

long ABORDAGE_LOADER::Realize(dword, long eventId)
{

    if (m_world.api->GetCameraSlotByIndex(eventId) != 0)
        return 0;

    m_world.service->SetRenderState(0x0F, 0);
    m_world.service->SetRenderState(0x1B, 1);
    m_world.service->SetRenderState(0x13, 1);
    m_world.service->SetRenderState(0x14, 3);

    for (int faceIndex = 0; faceIndex < 5; ++faceIndex)
    {
        dword shadeValue = m_world.shadeLevel;
        m_world.faces[faceIndex].color = (shadeValue << 16) | (shadeValue << 8) | shadeValue;
    }

    m_world.service->DrawProjectedTriangles((dword)&m_world.faces[0], m_world.texture);
    m_world.service->DrawProjectedTriangles((dword)&m_world.faces[2], m_world.texture);
    m_world.service->SetRenderState(0x1B, 0);

    if (m_world.fadeTimer >= g_fadeTime)
    {
        if (m_world.fadeState == -1)
        {
            PLAYER *ship1 = (PLAYER *)m_world.shipData1;
            PLAYER *ship2 = (PLAYER *)m_world.shipData2;

            float ship1Ratio = (float)(ship1->m_block.m_stats[6] + 1) * ship1->m_ship.m_crewCur;
            float ship2Ratio = (float)(ship2->m_block.m_stats[6] + 1) * ship2->m_ship.m_crewCur;

            if (ship1Ratio < g_one)
                ship1Ratio = 1.0f;

            if (ship2Ratio < g_one)
                ship2Ratio = g_one;

            int combatValue = (int)(ship1->m_ship.m_hullMax * ship1Ratio / ship2Ratio);
            int experiencePoints = 10 * ((combatValue + 10) / 10);

            char expFormat[256];
            char expText[256];
            strcpy(expFormat, g_boardingExpFormat);
            m_world.path->ResolveIni(expFormat);
            sprintf(expText, expFormat, experiencePoints);

            m_world.api->Send_Message(0x0E, (dword)m_world.api->FindEntityByName(g_messageTerminalKey, 0), 0,
                                      g_eventTypeString, strlen(expText) + 1, expText);

            m_world.entity2->m_position[0] = m_world.entity2X;
            m_world.entity2->m_position[2] = m_world.entity2Y;

            m_world.extra->Send_Message(3007, 5, 0, g_boardingCommandSl, strlen(g_boardingString) + 1,
                                        g_boardingStringArg, m_world.entity2->m_owner);

            m_world.api->Send_Message(2030, m_world.navigatorId, 0, g_navigationResetLl, m_world.navigatorEvent == 0,
                                      900);

            m_world.fadeState = 0;
            m_world.active = 1;

            CAMERA_NODE *node = (CAMERA_NODE *)m_world.api->GetCamera(0);
            node->m_rect[3] = m_world.screenH;
            node->m_rect[1] = 0;
            node->m_flags = 1;
            m_world.api->UpdateCamera(0, node);

            m_world.api->Send_Command(17, 0, 0, g_statusTypeString, strlen(g_noneString) + 1, g_noneStringArg);

            m_gameInfo1.clearScreen = m_gameInfo2.clearScreen;
            m_gameInfo1.changeFlags = 0x10;
            m_world.api->ChangeMode(&m_gameInfo1, 0);
        }
    }

    return 1;
}

dword ABORDAGE_LOADER::ProcessMessage(dword, dword, dword)
{
    return 1;
}

dword ABORDAGE_LOADER::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    switch (head.type)
    {
        case 0x0E:
        {
            m_world.entity1Id = ((MESSAGE_CURSOR *)pData)->payload.word.word0;
            m_world.entity2Id = ((MESSAGE_CURSOR *)pData)->payload.word.word1;

            m_world.entity1 = (GAME_ENTITY_VIEW *)m_world.api->GetEntity(m_world.entity1Id);
            m_world.entity2 = (GAME_ENTITY_VIEW *)m_world.api->GetEntity(m_world.entity2Id);

            if (!m_world.entity1 || !m_world.entity2)
                return 1;

            m_world.shipData1 = m_world.entity2->m_owner;
            m_world.shipData2 = m_world.entity1->m_owner;
            m_world.stopDistance = m_world.entity1->m_boundsB[0] + m_world.entity2->m_boundsB[0] + g_0p1;

            m_world.entity1X = m_world.entity1->m_position[0];
            m_world.entity1Y = m_world.entity1->m_position[2];
            m_world.entity2X = m_world.entity2->m_position[0];
            m_world.entity2Y = m_world.entity2->m_position[2];

            m_world.deltaX = m_world.entity1X - m_world.entity2X;
            m_world.deltaY = m_world.entity1Y - m_world.entity2Y;

            m_world.posX = m_world.entity2X;
            m_world.posY = m_world.unk_338AC;
            m_world.posZ = m_world.entity2Y;

            m_world.distance = (float)sqrt(m_world.deltaY * m_world.deltaY + m_world.deltaX * m_world.deltaX);

            m_world.angleOffset =
                (float)CalcAngle(m_world.entity2X, m_world.entity2Y, m_world.entity1X, m_world.entity1Y);

            m_world.angleOffset =
                (NormalizeAngle((float)(NormalizeAngle(m_world.entity1->m_rotation[1]) - m_world.angleOffset)) < g_pi)
                    ? g_zeroD
                    : g_pi;

            m_world.travelDuration = (m_world.distance - m_world.stopDistance) * g_3000;
            return 1;
        }

        case 0x17:
            m_world.api->SetupCursor(2, 0);
            return 1;
    }

    return 1;
}
