#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "camera.h"
#include "ABORDAGE_LOADER.h"

long ABORDAGE_LOADER::Realize(dword, long eventId)
{
    if (!m_world.api || !m_world.service)
    {
        return 0;
    }

    if (m_world.api->GetCameraSlotByIndex(eventId) != 0)
        return 0;

    m_world.service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_world.service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_world.service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ZERO);
    m_world.service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_SRCCOLOR);

    for (int faceIndex = 0; faceIndex < (int)(ABORDAGE_WORLD_FACE_COUNT); ++faceIndex)
    {
        dword shadeValue = m_world.shadeLevel;
        m_world.faces[faceIndex].color = (shadeValue << 16) | (shadeValue << 8) | shadeValue;
    }

    m_world.service->DrawProjectedTriangles((dword)&m_world.faces[0], m_world.texture);
    m_world.service->DrawProjectedTriangles((dword)&m_world.faces[2], m_world.texture);
    m_world.service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);

    if (m_world.fadeTimer >= 1500.0f)
    {
        if (m_world.fadeState == -1 && m_world.shipData1 && m_world.shipData2 && m_world.path && m_world.extra
            && m_world.entity2)
        {
            PLAYER *shipA = (PLAYER *)m_world.shipData1;
            PLAYER *shipB = (PLAYER *)m_world.shipData2;

            float shipAScore = (float)(shipA->m_block.m_stats[6] + 1) * shipA->m_ship.m_crewCur;
            float shipBScore = (float)(shipB->m_block.m_stats[6] + 1) * shipB->m_ship.m_crewCur;

            if (shipAScore < 1.0f)
                shipAScore = 1.0f;

            if (shipBScore < 1.0f)
                shipBScore = 1.0f;

            int combatValue = (int)(shipA->m_ship.m_hullMax * shipAScore / shipBScore);
            int experiencePoints = 10 * ((combatValue + 10) / 10);

            char expFormat[256];
            char expText[256];
            strcpy(expFormat, "#exp_point_for_abordage#");
            m_world.path->ResolveIni(expFormat);
            const char *expPlaceholder = strstr(expFormat, "%d");
            if (expPlaceholder)
            {
                int expPrefixLength = (int)(expPlaceholder - expFormat);
                _snprintf(
                    expText,
                    sizeof(expText),
                    "%.*s%d%s",
                    expPrefixLength,
                    expFormat,
                    experiencePoints,
                    expPlaceholder + 2);
                expText[sizeof(expText) - 1] = 0;
            }
            else
            {
                strncpy(expText, expFormat, sizeof(expText) - 1);
                expText[sizeof(expText) - 1] = 0;
            }

            m_world.api->Send_Message(MSG_ENGINE_SET_DATA, (dword)m_world.api->FindEntityByName("message_terminal", 0),
                                      0, "s", strlen(expText) + 1, expText);

            m_world.entity2->m_pos.v[0] = m_world.entity2Pos.x;
            m_world.entity2->m_pos.v[2] = m_world.entity2Pos.z;

            m_world.extra->Send_Message(MSG_CORE_LOAD_SUBLEVEL, 5, 0, "sl", strlen("boarding") + 1, "boarding",
                                        m_world.entity2->m_owner);

            m_world.api->Send_Message(MSG_NAVIGATOR_SET_SURFACE, m_world.navigatorId, 0, "ll",
                                      m_world.navigatorEvent == 0, 900);

            m_world.fadeState = 0;
            m_world.active = 1;

            ENGINE_CAMERA_RECORD *node = (ENGINE_CAMERA_RECORD *)m_world.api->GetCamera(0);
            if (node)
            {
                node->m_rect.bottom = m_world.screenH;
                node->m_rect.top = 0;
                node->m_flags = 1;
                m_world.api->UpdateCamera(0, node);
            }

            m_world.api->Send_Command(MSG_ENGINE_SET_EXCLUSIVE_ENTITY, 0, 0, "s", strlen("none") + 1, "none");

            m_gameInfo1.clearScreen = m_gameInfo2.clearScreen;
            m_gameInfo1.changeFlags = 0x10;
            m_world.api->ChangeMode(&m_gameInfo1, 0);
        }
    }

    return 1;
}
