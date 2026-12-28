#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "camera.h"
#include "ABORDAGE_LOADER.h"

long ABORDAGE_LOADER::Realize(dword, long eventId)
{

    if (m_world.api->GetCameraSlotByIndex(eventId) != 0)
        return 0;

    m_world.service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_world.service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_world.service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ZERO);
    m_world.service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_SRCCOLOR);

    for (int faceIndex = 0; faceIndex < 5; ++faceIndex)
    {
        dword shadeValue = m_world.shadeLevel;
        m_world.faces[faceIndex].color = (shadeValue << 16) | (shadeValue << 8) | shadeValue;
    }

    m_world.service->DrawProjectedTriangles((dword)&m_world.faces[0], m_world.texture);
    m_world.service->DrawProjectedTriangles((dword)&m_world.faces[2], m_world.texture);
    m_world.service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);

    if (m_world.fadeTimer >= 1500.0f)
    {
        if (m_world.fadeState == -1)
        {
            PLAYER *ship1 = (PLAYER *)m_world.shipData1;
            PLAYER *ship2 = (PLAYER *)m_world.shipData2;

            float ship1Ratio = (float)(ship1->m_block.m_stats[6] + 1) * ship1->m_ship.m_crewCur;
            float ship2Ratio = (float)(ship2->m_block.m_stats[6] + 1) * ship2->m_ship.m_crewCur;

            if (ship1Ratio < 1.0f)
                ship1Ratio = 1.0f;

            if (ship2Ratio < 1.0f)
                ship2Ratio = 1.0f;

            int combatValue = (int)(ship1->m_ship.m_hullMax * ship1Ratio / ship2Ratio);
            int experiencePoints = 10 * ((combatValue + 10) / 10);

            char expFormat[256];
            char expText[256];
            strcpy(expFormat, g_boardingExpFormat);
            m_world.path->ResolveIni(expFormat);
            sprintf(expText, expFormat, experiencePoints);

            m_world.api->Send_Message(0x0E, (dword)m_world.api->FindEntityByName(g_messageTerminalKey, 0), 0,
                                      g_eventTypeString, strlen(expText) + 1, expText);

            m_world.entity2->m_pos.v[0] = m_world.entity2Pos.x;
            m_world.entity2->m_pos.v[2] = m_world.entity2Pos.z;

            m_world.extra->Send_Message(3007, 5, 0, g_boardingCommandSl, strlen(g_boardingString) + 1,
                                        g_boardingStringArg, m_world.entity2->m_owner);

            m_world.api->Send_Message(2030, m_world.navigatorId, 0, g_navigationResetLl, m_world.navigatorEvent == 0,
                                      900);

            m_world.fadeState = 0;
            m_world.active = 1;

            ENGINE_CAMERA_RECORD *node = (ENGINE_CAMERA_RECORD *)m_world.api->GetCamera(0);
            node->m_rect.bottom = m_world.screenH;
            node->m_rect.top = 0;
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
