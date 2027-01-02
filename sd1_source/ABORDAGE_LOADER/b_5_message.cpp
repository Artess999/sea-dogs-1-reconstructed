#include <windows.h>
#include <math.h>
#include <string.h>
#include "ABORDAGE_LOADER.h"
#include "message_cursor.h"

long ABORDAGE_LOADER::ProcessMessage(dword, dword, dword)
{
    return 1;
}

long ABORDAGE_LOADER::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    switch (head.type)
    {
        case MSG_ENGINE_SET_DATA:
        {
            m_world.entity1Id = ((MESSAGE_CURSOR *)pData)->payload.word.firstWord;
            m_world.entity2Id = ((MESSAGE_CURSOR *)pData)->payload.word.secondWord;

            if (!m_world.api)
            {
                break;
            }

            m_world.entity1 = (GAME_ENTITY *)m_world.api->GetEntity(m_world.entity1Id);
            m_world.entity2 = (GAME_ENTITY *)m_world.api->GetEntity(m_world.entity2Id);

            if (!m_world.entity1 || !m_world.entity2)
            {
                m_world.entity1 = 0;
                m_world.entity2 = 0;
                m_world.shipData1 = 0;
                m_world.shipData2 = 0;
                m_world.travelDuration = 1.0f;
                break;
            }

            m_world.shipData1 = m_world.entity2->m_owner;
            m_world.shipData2 = m_world.entity1->m_owner;
            m_world.entity1Pos.x = m_world.entity1->m_pos.v[0];
            m_world.entity1Pos.z = m_world.entity1->m_pos.v[2];
            m_world.entity2Pos.x = m_world.entity2->m_pos.v[0];
            m_world.entity2Pos.z = m_world.entity2->m_pos.v[2];
            m_world.pos = m_world.entity2Pos;
            m_world.stopDistance = m_world.entity1->m_boundsB.v[0] + m_world.entity2->m_boundsB.v[0] + 0.1f;
            m_world.deltaX = m_world.entity1Pos.x - m_world.entity2Pos.x;
            m_world.deltaY = m_world.entity1Pos.z - m_world.entity2Pos.z;
            m_world.distance = (float)sqrt(m_world.deltaY * m_world.deltaY + m_world.deltaX * m_world.deltaX);
            m_world.angleOffset = (float)CalcAngle(m_world.entity2Pos.x, m_world.entity2Pos.z, m_world.entity1Pos.x,
                                                   m_world.entity1Pos.z);

            m_world.angleOffset =
                (NormalizeAngle((float)(NormalizeAngle(m_world.entity1->m_dir.v[1]) - m_world.angleOffset)) >= g_pi)
                    ? g_pi
                    : 0.0;

            m_world.travelDuration = (m_world.distance - m_world.stopDistance) * 3000.0f;
            if (!(m_world.travelDuration > 0.0f))
            {
                m_world.travelDuration = 1.0f;
            }
            break;
        }

        case MSG_ENGINE_DEACTIVATE_INTERFACE:
            if (m_world.api)
            {
                m_world.api->SetupCursor(2, 0);
            }
            break;
    }

    return 1;
}
