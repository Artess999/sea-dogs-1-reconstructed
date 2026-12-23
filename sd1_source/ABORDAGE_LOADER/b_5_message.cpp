#include <windows.h>
#include <math.h>
#include <string.h>
#include "ABORDAGE_LOADER.h"
#include "message_cursor.h"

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
                break;

            m_world.shipData1 = m_world.entity2->m_owner;
            m_world.shipData2 = m_world.entity1->m_owner;
            m_world.entity1Pos.x = m_world.entity1->m_position[0];
            m_world.entity1Pos.z = m_world.entity1->m_position[2];
            m_world.entity2Pos.x = m_world.entity2->m_position[0];
            m_world.entity2Pos.z = m_world.entity2->m_position[2];
            m_world.pos = m_world.entity2Pos;
            m_world.stopDistance = m_world.entity1->m_boundsB[0] + m_world.entity2->m_boundsB[0] + 0.1f;
            m_world.deltaX = m_world.entity1Pos.x - m_world.entity2Pos.x;
            m_world.deltaY = m_world.entity1Pos.z - m_world.entity2Pos.z;
            m_world.distance = (float)sqrt(m_world.deltaY * m_world.deltaY + m_world.deltaX * m_world.deltaX);
            m_world.angleOffset = (float)CalcAngle(m_world.entity2Pos.x, m_world.entity2Pos.z, m_world.entity1Pos.x,
                                                   m_world.entity1Pos.z);

            m_world.angleOffset =
                (NormalizeAngle((float)(NormalizeAngle(m_world.entity1->m_rotation[1]) - m_world.angleOffset)) >= g_pi)
                    ? g_pi
                    : 0.0;

            m_world.travelDuration = (m_world.distance - m_world.stopDistance) * 3000.0f;
            break;
        }

        case 0x17:
            m_world.api->SetupCursor(2, 0);
            break;
    }

    return 1;
}
