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
                return 1;

            m_world.shipData1 = m_world.entity2->m_owner;
            m_world.shipData2 = m_world.entity1->m_owner;
            m_world.stopDistance = m_world.entity1->m_boundsB[0] + m_world.entity2->m_boundsB[0] + 0.1f;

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
                    ? 0.0
                    : g_pi;

            m_world.travelDuration = (m_world.distance - m_world.stopDistance) * 3000.0f;
            return 1;
        }

        case 0x17:
            m_world.api->SetupCursor(2, 0);
            return 1;
    }

    return 1;
}
