#include <windows.h>
#include <math.h>
#include "camera.h"
#include "ABORDAGE_LOADER.h"

long ABORDAGE_LOADER::Execute(dword)
{
    if (!m_world.api)
    {
        return 0;
    }

    POINT cursorPoint;
    GetCursorPoint(&cursorPoint);

    if (m_world.active)
        return 1;

    dword currentTick = GetTickCount();
    m_world.tickDelta = currentTick - m_world.lastTick;
    m_world.tickNow = currentTick;
    m_world.lastTick = currentTick;

    ENGINE_CAMERA_RECORD *node = (ENGINE_CAMERA_RECORD *)m_world.api->GetCamera(0);
    if (!node)
    {
        return 0;
    }
    if (!m_world.entity1 || !m_world.entity2)
    {
        return 0;
    }
    if (!(m_world.travelDuration > 0.0f))
    {
        m_world.travelDuration = 1.0f;
    }

    if (m_world.fadeState != 0)
    {
        m_world.unk_34DB8 = 0;
        m_world.screenWf = 1.0f;

        m_world.fadeTimer = (float)m_world.tickDelta + m_world.fadeTimer;
        float fadeProgress = m_world.fadeTimer * 0.00066666666f;

        if (m_world.fadeState > 0)
        {
            m_world.shadeLevel = (int)(255.0f - fadeProgress * 105.0f);
            m_world.viewportTop = fadeProgress * 0.15f;
            m_world.viewportBottom = 1.0f - fadeProgress * 0.15f;
        }
        else
        {
            m_world.shadeLevel = (int)(150.0f - fadeProgress * 150.0f);
            if (m_world.shadeLevel < 0)
                m_world.shadeLevel = 0;
            m_world.viewportTop = 0.15f;
            m_world.viewportBottom = 0.85f;
        }

        m_world.unk_34DB8 = 0;
        m_world.screenWf = (float)m_world.screenW;
        m_world.viewportTop = (float)m_world.screenH * m_world.viewportTop;
        m_world.viewportBottom = (float)m_world.screenH * m_world.viewportBottom;

        node->m_rect.top = (int)m_world.viewportTop;
        node->m_rect.bottom = (int)m_world.viewportBottom;

        float fadeOffset = (fadeProgress * 0.2f) * m_world.fadeState;
        node->m_flags = 5;
        node->m_entityA = -1;
        node->m_vecB.x = 0.4f;
        node->m_vecB.z = 0;
        node->m_vecA.y = 1.4f;
        m_world.fov = fadeOffset + m_world.baseFov;
        node->m_fov = m_world.fov;

        node->m_vecA.x = m_world.entity1->m_pos.v[0]
                         + 2.0f * (float)sin(m_world.entity1->m_dir.v[1] - 1.5707963267948966 + m_world.angleOffset);
        node->m_vecA.z = m_world.entity1->m_pos.v[2]
                         + 2.0f * (float)cos(m_world.entity1->m_dir.v[1] - 1.5707963267948966 + m_world.angleOffset);

        node->m_vecB.y =
            (float)(CalcAngle(m_world.entity1->m_pos.v[0], m_world.entity1->m_pos.v[2], node->m_vecA.x, node->m_vecA.z)
                    + g_pi);

        if (m_world.fadeTimer >= 1500.0f)
        {
            m_world.baseFov = m_world.fov;

            if (m_world.fadeState == -1)
            {
                node->m_flags |= 4;
                m_world.viewportBottom = (float)m_world.screenH;
                m_world.viewportTop = 0.0f;
                node->m_entityA = (int)m_world.api->FindEntityByName("camera_follow", 0);
                m_world.api->UpdateCamera(0, node);
            }

            if (m_world.fadeState == 1)
            {
                m_world.fadeTimer = 0.0f;
                m_world.api->SetupCursor(2, 0);
                m_world.fadeState = 0;
            }
        }

        m_world.entity2->m_pos.v[0] = m_world.pos.x;
        m_world.entity2->m_pos.v[2] = m_world.pos.z;
        m_world.entity1->m_pos.v[0] = m_world.entity1Pos.x;
        m_world.entity1->m_pos.v[2] = m_world.entity1Pos.z;
    }
    else
    {
        m_world.fadeTimer = (float)m_world.tickDelta + m_world.fadeTimer;

        GAME_ENTITY *movingEntity = m_world.entity2;
        GAME_ENTITY *anchorEntity = m_world.entity1;

        m_world.pos.x =
            (m_world.distance - m_world.stopDistance) * (m_world.fadeTimer / m_world.travelDuration) * m_world.deltaX
            + m_world.entity2Pos.x;
        m_world.pos.z =
            (m_world.distance - m_world.stopDistance) * (m_world.fadeTimer / m_world.travelDuration) * m_world.deltaY
            + m_world.entity2Pos.z;
        movingEntity->m_pos.v[0] = m_world.pos.x;
        movingEntity->m_pos.v[2] = m_world.pos.z;
        anchorEntity->m_pos.v[0] = m_world.entity1Pos.x;
        float startY = m_world.entity1Pos.z;
        anchorEntity->m_pos.v[2] = startY;

        if (m_world.fadeTimer >= m_world.travelDuration)
        {
            m_world.fadeState = -1;
            m_world.fadeTimer = 0.0f;
        }

        node->m_rect.top = (int)m_world.viewportTop;
        node->m_rect.bottom = (int)m_world.viewportBottom;

        node->m_flags = 1;
        node->m_fov = m_world.baseFov;

        node->m_vecA.x = m_world.entity1->m_pos.v[0]
                         + 2.0f * (float)sin(m_world.entity1->m_dir.v[1] - 1.5707963267948966 + m_world.angleOffset);
        node->m_vecA.z =
            startY + 2.0f * (float)cos(m_world.entity1->m_dir.v[1] - 1.5707963267948966 + m_world.angleOffset);
        node->m_vecB.y = CalcAngle(m_world.entity1->m_pos.v[0], startY, node->m_vecA.x, node->m_vecA.z) + g_pi;

        m_world.api->UpdateCamera(0, node);
    }
    return 1;
}
