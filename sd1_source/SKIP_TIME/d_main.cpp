#include <windows.h>
#include "face.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "camera.h"
#include "SKIP_TIME.h"
#include "message_cursor.h"

static __inline double CalcAngle(float sourceX, float sourceY, float targetX, float targetY)
{
    float deltaX = sourceX - targetX;
    float angle;
    if (deltaX == g_zeroF)
    {
        angle = g_zeroF;
    }
    else
    {
        double slope = (sourceY - targetY) / deltaX;
        if (sourceX > targetX)
            angle = g_piHalf - atan(slope);
        else
            angle = g_threePiHalf - atan(slope);
    }
    angle = angle - g_pi;
    if (angle >= g_twoPi)
        angle = angle - (double)((int)(angle * g_inv2Pi) * 2) * g_pi;
    if (angle < g_zeroF)
    {
        angle = angle + (double)((int)(angle * g_inv2Pi) * -2) * g_pi;
        angle = angle + g_twoPi;
    }
    return angle;
}

static __inline void InitFace(TEXTURED_SPRITE_FACE *face, dword color, float x, float y, float texU, float texV,
                              float tw, float th, dword back)
{
    face->x = x;
    face->y = y;
    face->u = texU;
    face->tw = tw;
    face->th = th;
    face->v = texV;
    face->color = color;
    face->back = back;
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new SKIP_TIME;
}

SKIP_TIME::SKIP_TIME()
{
    m_spriteHandle = -1;
    m_api = 0;
    m_service = 0;
    m_gameInfo = 0;
    m_world.api = 0;
    m_world.nodeApi = 0;
    m_world.m_renderService = 0;
    m_world.m_soundService = 0;
    m_world.primaryShip = 0;
    m_world.shipLinkCount = 0;
    m_world.scaleX = 0.0f;
    m_world.scaleY = 0.0f;
}

BOOL SKIP_TIME::Init(void *api)
{
    m_world.api = (VAPI *)api;
    if (!api)
        return 0;

    m_world.extra = m_world.api->GetCoreInterface(-1);
    if (!m_world.extra)
        return 0;

    m_world.m_renderService = (SERVICE *)m_world.api->GetService(m_world.api->GetLayerId(), 2);
    if (!m_world.m_renderService)
    {
        return 0;
    }
    m_world.m_soundService = (SOUND_API *)m_world.api->GetService(m_world.api->GetLayerId(), 3);
    if (!m_world.m_soundService)
        return 0;

    m_world.nodeApi = (API2D *)m_world.api->GetService(m_world.api->GetLayerId(), 1);
    if (!m_world.nodeApi)
    {
        return 0;
    }

    m_world.api->SetWatcher(1, m_id, 0);

    m_flags = 1;
    m_world.unk_3433C = 0;
    m_spriteHandle = -1;

    long nodeSize[2];
    m_world.api->GetScreenSize(&m_world.screenWidth);
    m_world.api->GetScreenSize(nodeSize);

    m_world.texture = m_world.m_renderService->LoadTextureResource((dword) "toolbar\\white-zapolnenie.tf");

    InitFace(&m_world.faces[0], 0x00FFFFFF, 0.0f, 0.0f, 0.0f, 0.5f, 0.0f, 0.0f, 0xFF000000);
    InitFace(&m_world.faces[1], 0x00FFFFFF, (float)m_world.screenWidth, 0.0f, 0.0f, 0.5f, 0.0f, 0.0f, 0xFF000000);
    InitFace(&m_world.faces[2], 0x00FFFFFF, (float)m_world.screenWidth, (float)m_world.screenHeight, 0.0f, 0.5f, 0.0f,
             0.0f, 0xFF000000);
    InitFace(&m_world.faces[3], 0x00FFFFFF, 0.0f, (float)m_world.screenHeight, 0.0f, 0.5f, 0.0f, 0.0f, 0xFF000000);
    memcpy(&m_world.faces[4], &m_world.faces[0], sizeof(TEXTURED_SPRITE_FACE));

    memset(&m_world.spriteRect, 0, sizeof(m_world.spriteRect));
    m_world.spriteRect.right = nodeSize[0];
    m_world.spriteRect.bottom = nodeSize[1];

    m_world.scaleX = 0.0f;
    m_world.scaleY = 0.0f;
    m_world.width3 = (int)(m_world.scaleX * 3.0f);
    m_world.height3 = (int)(m_world.scaleY * 3.0f);

    m_world.unk_35548 = 0.5f;

    m_world.LoadAll();

    m_world.api->SetupCursor(2, 0);

    m_world.unk_35568 = 0;
    m_world.screenWf = 1.0f;
    m_world.viewportTop = 0.0f;
    m_world.viewportBottom = 1.0f;
    m_world.fadeState = 1;
    m_world.fadeTimer = 0.0f;
    m_world.alpha = 1.0f;
    m_world.baseFov = 1.2f;

    srand((unsigned)GetTickCount());
    m_world.lastTick = GetTickCount();
    m_world.targetShip = 0;

    m_world.navigatorId = m_world.api->FindEntityByName("navigator", 0);
    m_world.navigatorEvent =
        (dword)m_world.api->Send_Message(MSG_NAVIGATOR_SET_SURFACE, m_world.navigatorId, 0, "ll", 1, 900);

    m_world.shipLinkCount = 0;
    int objectCount = m_world.api->GetEntityCount();
    for (int objectIndex = 0; objectIndex < objectCount; ++objectIndex)
    {
        GAME_ENTITY *gameObject = (GAME_ENTITY *)m_world.api->GetEntityByIndex(objectIndex);
        if (gameObject && (gameObject->m_categoryFlags & 4))
            AddShip((int)gameObject->m_id);
    }

    m_gameInfo = (ENGINE_CONFIG *)m_world.api->GetGameConfig();
    if (!m_gameInfo)
        return 0;

    memcpy(&m_gameInfo1, m_gameInfo, sizeof(ENGINE_CONFIG));
    memcpy(&m_gameInfo2, m_gameInfo, sizeof(ENGINE_CONFIG));

    m_gameInfo1.clearScreen = 1;
    m_gameInfo1.changeFlags = 0x10;
    m_world.api->ChangeMode(&m_gameInfo1, 0);

    m_world.selection = -1;
    m_world.selectionArg = -1;
    m_world.unk_3432C = 0;
    m_world.unk_34330 = 0;
    m_world.autoCloseTimer = 3000;
    return 1;
}

int SKIP_TIME::AddShip(int shipId)
{
    if (shipId == (int)m_id)
        return 0;

    SHIP *entity = (SHIP *)m_world.api->GetEntity((dword)shipId);
    if (!entity)
        return 0;

    if (m_world.shipLinkCount >= SKIP_TIME_SHIP_LINK_CAPACITY)
        return 0;

    for (int linkIndex = 0; linkIndex < m_world.shipLinkCount; ++linkIndex)
    {
        if ((int)m_world.shipLinks[linkIndex].id == shipId)
            return 1;
    }

    PLAYER *shipData = entity->m_owner;
    m_world.shipLinks[m_world.shipLinkCount].id = (dword)shipId;
    m_world.shipLinks[m_world.shipLinkCount].data = shipData;

    if (shipData && shipData->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
        m_world.primaryShip = shipData;

    ++m_world.shipLinkCount;
    return 1;
}

int SKIP_TIME::IsOwnShip(int shipId)
{
    if (shipId < 0)
        return 0;
    if (!m_world.primaryShip)
        return 0;
    SHIP *entity = (SHIP *)m_world.api->GetEntity((dword)shipId);
    if (!entity)
        return 0;
    PLAYER *shipData = entity->m_owner;
    if (!shipData)
        return 0;
    if (shipData == m_world.primaryShip)
        return 1;

    int groupIndex = 1;
    PLAYER **shipGroup = &m_world.primaryShip->m_children[1];
    while (groupIndex < PLAYER_CHILD_CAPACITY)
    {
        if (shipData == *shipGroup)
            return 1;
        if (!*shipGroup)
            return 0;
        ++groupIndex;
        ++shipGroup;
    }
    return 0;
}

void SKIP_TIME::SelectBehavior8()
{
    float eventPosition[3];
    int linkIndex;
    int spread;

    if (!m_world.primaryShip)
        return;

    SHIP *selectedEntity = (SHIP *)m_world.api->GetEntity(m_world.selectionArg);
    SHIP *primaryEntity = (SHIP *)m_world.api->GetEntity(m_world.primaryShip->m_profile.m_nodeHandle);
    if (!selectedEntity || !primaryEntity)
        return;

    PLAYER *selectedShipData = selectedEntity->m_owner;
    if (!selectedShipData)
        return;

    int primaryShipIndex = m_world.FindShipIndex(m_world.primaryShip->m_ship.m_model);
    float primarySpeed = (primaryShipIndex >= 0 && primaryShipIndex < m_world.m_shipCount)
                             ? m_world.m_ships[primaryShipIndex].m_speedrate
                             : 0.0f;
    int selectedShipIndex = m_world.FindShipIndex(selectedShipData->m_ship.m_model);
    float selectedSpeed = (selectedShipIndex >= 0 && selectedShipIndex < m_world.m_shipCount)
                              ? m_world.m_ships[selectedShipIndex].m_speedrate
                              : 0.0f;
    if (primarySpeed + primarySpeed >= selectedSpeed)
    {
        for (linkIndex = 0; linkIndex < m_world.shipLinkCount; ++linkIndex)
        {
            SKIP_SHIP_LINK *shipLink = &m_world.shipLinks[linkIndex];
            SHIP *linkedEntity = (SHIP *)m_world.api->GetEntity(shipLink->id);
            if (linkedEntity)
            {
                PLAYER *shipData = linkedEntity->m_owner;
                if ((!shipData || (float)shipData->m_ship.m_hullCur > g_zeroF))
                {
                    if (!IsOwnShip((int)shipLink->id) || shipLink->id == m_world.selectionArg)
                    {
                        if (shipLink->id != m_world.selectionArg)
                        {
                            double startX = selectedEntity->m_pos.x;
                            eventPosition[1] = 0.0f;
                            eventPosition[0] = startX - (rand() % 5 + 4) * cos(linkedEntity->m_dir.y);
                            double startZ = selectedEntity->m_pos.z;
                            eventPosition[2] = startZ - (rand() % 5 + 4) * sin(linkedEntity->m_dir.y);

                            m_world.api->Send_Message(MSG_SHIP_SET_SAIL_STATE, shipLink->id, 0, "f", 1.0);
                            m_world.api->Send_Message(MSG_NAVIGATOR_SET_SHIP_POSITION, m_world.navigatorId, 0, "ls",
                                                      shipLink->id, sizeof(eventPosition), eventPosition);
                        }
                    }
                    else
                    {
                        eventPosition[0] = selectedEntity->m_pos.x + 3.0f;
                        eventPosition[1] = 0.0f;
                        eventPosition[2] = selectedEntity->m_pos.z + 3.0f;

                        m_world.api->Send_Message(MSG_SHIP_SET_SAIL_STATE, shipLink->id, 0, "f", 1.0);
                        m_world.api->Send_Message(MSG_NAVIGATOR_SET_SHIP_POSITION, m_world.navigatorId, 0, "ls",
                                                  shipLink->id, sizeof(eventPosition), eventPosition);

                        if (shipLink->id == m_world.primaryShip->m_profile.m_nodeHandle)
                        {
                            double newAngle = CalcAngle(selectedEntity->m_pos.x, selectedEntity->m_pos.z,
                                                        linkedEntity->m_pos.x, linkedEntity->m_pos.z);
                            linkedEntity->m_dir.y = (float)newAngle + (float)g_pi;
                            m_world.api->Send_Message(MSG_SHIP_TELEPORTED, shipLink->id, 0, 0);
                        }
                    }
                }
            }
        }
        return;
    }

    spread = rand() % 4 + 3;
    for (linkIndex = 0; linkIndex < m_world.shipLinkCount; ++linkIndex)
    {
        SKIP_SHIP_LINK *shipLink = &m_world.shipLinks[linkIndex];
        SHIP *linkedEntity = (SHIP *)m_world.api->GetEntity(shipLink->id);
        if (linkedEntity)
        {
            PLAYER *shipData = linkedEntity->m_owner;
            if (!shipData || (float)shipData->m_ship.m_hullCur > g_zeroF)
            {
                float radius = (float)(spread * 5);
                eventPosition[1] = 0.0f;
                eventPosition[0] = linkedEntity->m_pos.x + radius * (float)cos(linkedEntity->m_dir.y);
                eventPosition[2] = linkedEntity->m_pos.z + radius * (float)sin(linkedEntity->m_dir.y);

                m_world.api->Send_Message(MSG_SHIP_SET_SAIL_STATE, shipLink->id, 0, "f", 1.0);
                m_world.api->Send_Message(MSG_NAVIGATOR_SET_SHIP_POSITION, m_world.navigatorId, 0, "ls", shipLink->id,
                                          sizeof(eventPosition), eventPosition);

                if (shipLink->id == m_world.primaryShip->m_profile.m_nodeHandle)
                {
                    double newAngle = CalcAngle(selectedEntity->m_pos.x, selectedEntity->m_pos.z, linkedEntity->m_pos.x,
                                                linkedEntity->m_pos.z);
                    linkedEntity->m_dir.y = (float)newAngle + (float)g_pi;
                    m_world.api->Send_Message(MSG_SHIP_TELEPORTED, shipLink->id, 0, 0);
                }
            }
        }
    }
}

void SKIP_TIME::SelectBehaviorDefault()
{
    if (!m_world.primaryShip)
        return;

    for (int linkIndex = 0; linkIndex < m_world.shipLinkCount; ++linkIndex)
    {
        SKIP_SHIP_LINK *shipLink = &m_world.shipLinks[linkIndex];
        if (!IsOwnShip((int)shipLink->id))
        {
            SHIP *linkedEntity = (SHIP *)m_world.api->GetEntity(shipLink->id);
            if (linkedEntity)
            {
                PLAYER *shipData = linkedEntity->m_owner;
                if ((!shipData || (float)shipData->m_ship.m_hullCur > g_zeroF)
                    && linkedEntity->m_state.m_speed.z != g_zeroF)
                {
                    float eventPosition[3];
                    eventPosition[1] = 0.5f;
                    eventPosition[0] = (float)(cos(linkedEntity->m_dir.y) * g_seven + linkedEntity->m_pos.x);
                    eventPosition[2] = (float)(sin(linkedEntity->m_dir.y) * g_seven + linkedEntity->m_pos.z);

                    m_world.api->Send_Message(MSG_SHIP_SET_SAIL_STATE, shipLink->id, 0, "f", 0.0);
                    m_world.api->Send_Message(MSG_NAVIGATOR_SET_SHIP_POSITION, m_world.navigatorId, 0, "ls",
                                              shipLink->id, sizeof(eventPosition), eventPosition);
                }
            }
        }
    }
}

void SKIP_TIME::SelectBehavior7()
{
    if (!m_world.primaryShip)
        return;

    SHIP *primaryEntity = (SHIP *)m_world.api->GetEntity(m_world.primaryShip->m_profile.m_nodeHandle);
    float *navigatorPosition =
        (float *)m_world.api->Send_Message(MSG_NAVIGATOR_GET_CAMERA_POSITION, m_world.navigatorId, 0, 0);
    if (!navigatorPosition)
        return;
    if (!m_world.primaryShip)
        return;

    for (int linkIndex = -1; linkIndex < m_world.shipLinkCount; ++linkIndex)
    {
        if (linkIndex < 0
            || (IsOwnShip((int)m_world.shipLinks[linkIndex].id)
                && (int)m_world.shipLinks[linkIndex].id != (int)m_world.primaryShip->m_profile.m_nodeHandle))
        {
            int shipId = (int)m_world.primaryShip->m_profile.m_nodeHandle;
            if (linkIndex >= 0)
                shipId = (int)m_world.shipLinks[linkIndex].id;
            SHIP *linkedEntity = (SHIP *)m_world.api->GetEntity((dword)shipId);
            if (!linkedEntity)
                continue;
            PLAYER *shipData = linkedEntity->m_owner;
            if (shipData && (float)shipData->m_ship.m_hullCur <= g_zeroF)
                continue;

            m_world.api->Send_Message(MSG_SHIP_SET_SAIL_STATE, shipId, 0, "f", 0.0);
            m_world.api->Send_Message(MSG_NAVIGATOR_SET_SHIP_POSITION, m_world.navigatorId, 0, "ls", shipId,
                                      sizeof(CVECTOR), navigatorPosition);

            if (shipId == (int)m_world.primaryShip->m_profile.m_nodeHandle)
            {
                primaryEntity->m_dir.y = (float)CalcAngle(primaryEntity->m_pos.x, primaryEntity->m_pos.z,
                                                          navigatorPosition[0], navigatorPosition[2]);
                m_world.api->Send_Message(MSG_SHIP_TELEPORTED, shipId, 0, 0);
            }
        }
    }
}

long SKIP_TIME::Execute(dword)
{

    DWORD now = GetTickCount();
    m_world.tickDelta = now - m_world.lastTick;
    m_world.tickNow = now;
    m_world.lastTick = now;

    ENGINE_CAMERA_RECORD *node = (ENGINE_CAMERA_RECORD *)m_world.api->GetCamera(0);

    if (m_world.fadeState != 0)
    {
        m_world.fadeTimer = (float)m_world.tickDelta + m_world.fadeTimer;
        if (m_world.fadeTimer > 1500.0f)
            m_world.fadeTimer = 1500.0f;

        if (m_world.fadeState > 0)
            m_world.alpha = 1.0f - m_world.fadeTimer * 0.00066666666f;
        else
            m_world.alpha = m_world.fadeTimer * 0.00066666666f;
        m_world.api->GetSetTimeScale(m_world.alpha, 0);
        m_world.m_soundService->SetMasterVolume(m_world.alpha);

        m_world.unk_35568 = 0;
        m_world.screenWf = 1.0f;

        float fadeProgress = m_world.fadeTimer * 0.00066666666f;
        if (m_world.fadeState > 0)
        {
            m_world.shadeLevel = (int)(255.0f - fadeProgress * 105.0f);
            float fadeAmount = fadeProgress * 0.15f;
            m_world.viewportTop = fadeAmount;
            m_world.viewportBottom = 1.0f - fadeAmount;
        }
        else
        {
            m_world.shadeLevel = (int)(fadeProgress * 105.0f + 150.0f);
            float fadeAmount = fadeProgress * 0.15f;
            m_world.viewportTop = 0.15f - fadeAmount;
            m_world.viewportBottom = fadeAmount + 0.85f;
        }

        m_world.unk_35568 = 0;
        m_world.screenWf = (float)m_world.screenWidth;
        m_world.viewportTop = (float)m_world.screenHeight * m_world.viewportTop;
        m_world.viewportBottom = (float)m_world.screenHeight * m_world.viewportBottom;

        if (node)
        {
            node->m_rect.top = (int)m_world.viewportTop;
            node->m_rect.bottom = (int)m_world.viewportBottom;
            node->m_flags = 1;

            m_world.fov = (fadeProgress * 0.2f) * m_world.fadeState + m_world.baseFov;
            node->m_fov = m_world.fov;

            m_world.api->UpdateCamera(0, node);
        }

        if (m_world.fadeTimer < 1500.0f)
            return 1;

        m_world.baseFov = m_world.fov;

        if (m_world.fadeState == -1)
        {
            m_world.api->GetSetTimeScale(1.0f, 0);
            m_world.api->Send_Command(MSG_ENGINE_SET_EXCLUSIVE_ENTITY, 0, 0, "s", strlen("none") + 1, "none");
            m_world.api->SetupCursor(2, 0);

            ENGINE_CONFIG *gameInfo = (ENGINE_CONFIG *)m_world.api->GetGameConfig();
            if (gameInfo && (gameInfo->antialiasMode & 1) != 0)
            {
                m_world.m_renderService->SetRenderState(RENDER_STATE_ANTIALIAS, RENDER_ANTIALIAS_SORTINDEPENDENT);
            }

            m_world.api->Send_Message(MSG_NAVIGATOR_SET_SURFACE, m_world.navigatorId, 0, "ll",
                                      m_world.navigatorEvent == 0, 900);
            m_gameInfo1.clearScreen = m_gameInfo2.clearScreen;
            m_gameInfo1.changeFlags = 0x10;
            m_world.api->ChangeMode(&m_gameInfo1, 0);
        }

        if (m_world.fadeState == 1)
        {
            m_world.fadeState = 0;
            m_world.api->GetGameConfig();

            long nodeHandle = m_world.nodeApi->CreateSprite((RECT *)&m_world.spriteRect);
            m_spriteHandle = nodeHandle;
            m_world.nodeApi->DrawSpriteBlend(0, nodeHandle, -1, (RECT *)&m_world.spriteRect,
                                             (RECT *)&m_world.spriteRect, 0);

            m_world.api->Send_Message(MSG_ENGINE_SET_LAYER_MODE, 0, 3, 0);
            m_world.api->SetupCursor(2, 0);

            switch (m_world.selection)
            {
                case 7:
                    SelectBehavior7();
                    break;
                case 8:
                    SelectBehavior8();
                    break;
                default:
                    SelectBehaviorDefault();
                    break;
            }
        }

        m_world.fadeState = 0;
        m_world.autoCloseTimer = 3000;
        return 1;
    }

    m_world.autoCloseTimer -= m_world.tickDelta;
    return 1;
}

long SKIP_TIME::Realize(dword, long eventId)
{

    if (m_world.api->GetCameraSlotByIndex(eventId) != 0)
        return 0;

    if (m_world.autoCloseTimer <= 0)
    {
        if (m_world.fadeState >= 0)
        {
            m_world.api->GetSetTimeScale(1.0f, 0);
            m_world.fadeState = -1;
            m_world.fadeTimer = 0.0f;
            m_world.api->Send_Message(MSG_ENGINE_SET_LAYER_MODE, 0, 2, 0);
            m_world.api->SetupCursor(2, 0);
        }
    }

    if (m_world.fadeState != 0)
    {
        m_world.m_renderService->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
        m_world.m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
        m_world.m_renderService->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ZERO);
        m_world.m_renderService->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_SRCCOLOR);

        for (int faceIndex = 0; faceIndex < (int)(SKIP_TIME_WORLD_FACE_COUNT); ++faceIndex)
        {
            dword shadeValue = (dword)m_world.shadeLevel;
            m_world.faces[faceIndex].color = shadeValue | ((shadeValue | (shadeValue << 8)) << 8);
        }

        m_world.m_renderService->DrawProjectedTriangles((dword)&m_world.faces[0], m_world.texture);
        m_world.m_renderService->DrawProjectedTriangles((dword)&m_world.faces[2], m_world.texture);
        m_world.m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
        return 1;
    }

    m_world.nodeApi->DrawSpriteBlend(0, (dword)-2, m_spriteHandle, (RECT *)&m_world.spriteRect,
                                     (RECT *)&m_world.spriteRect, 0);
    return 1;
}

long SKIP_TIME::ProcessMessage(dword, dword, dword)
{
    return 1;
}

long SKIP_TIME::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    switch (head.type)
    {
        case MSG_ENGINE_DEACTIVATE_INTERFACE:
            m_world.api->SetupCursor(2, 0);
            break;
        case MSG_SKIP_TIME_SET_SELECTION:
        {
            dword selection = ((MESSAGE_CURSOR *)pData)->payload.word.firstWord;
            dword selectionArg = ((MESSAGE_CURSOR *)pData)->payload.word.secondWord;
            m_world.selection = selection;
            m_world.selectionArg = selectionArg;
            break;
        }
        case MSG_SKIP_TIME_SET_TARGET:
        {
            VAPI *api = m_world.api;
            dword targetId = ((MESSAGE_CURSOR *)pData)->payload.word.firstWord;
            m_world.targetId = targetId;
            SHIP *entity = (SHIP *)api->GetEntity(targetId);
            if (entity)
                m_world.targetShip = (dword)entity->m_owner;
            break;
        }
        default:
            break;
    }
    return 1;
}
