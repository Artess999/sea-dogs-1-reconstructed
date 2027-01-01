#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "message_cursor.h"
#include "SKIP_TIME/SKIP_TIME.h"

class SkipTimeTestVapi : public FakeVapi
{
public:
    enum
    {
        ENTITY_CAPACITY = 16,
        MESSAGE_CAPACITY = 8
    };

    void *m_entities[ENTITY_CAPACITY];
    long m_messageCount;
    long m_messages[MESSAGE_CAPACITY];
    long m_destinations[MESSAGE_CAPACITY];

    SkipTimeTestVapi() : m_messageCount(0)
    {
        memset(m_entities, 0, sizeof(m_entities));
        memset(m_messages, 0, sizeof(m_messages));
        memset(m_destinations, 0, sizeof(m_destinations));
    }

    void SetEntity(dword handle, void *entity)
    {
        if (handle < ENTITY_CAPACITY)
            m_entities[handle] = entity;
    }

    virtual dword GetEntity(dword handle)
    {
        if (handle < ENTITY_CAPACITY)
            return (dword)m_entities[handle];
        return 0;
    }

    virtual long __cdecl Send_Message(long message, long destination, long source, char *fmt, ...)
    {
        if (m_messageCount < MESSAGE_CAPACITY)
        {
            m_messages[m_messageCount] = message;
            m_destinations[m_messageCount] = destination;
            ++m_messageCount;
        }
        return 0;
    }
};

SD1_TEST(skip_time_process_message_updates_selection_and_target)
{
    SKIP_TIME *skipTime = (SKIP_TIME *)calloc(1, sizeof(SKIP_TIME));
    SkipTimeTestVapi api;
    SHIP *ship = (SHIP *)calloc(1, sizeof(SHIP));
    PLAYER *owner = (PLAYER *)calloc(1, sizeof(PLAYER));

    skipTime->m_world.api = &api;
    MESSAGE_CURSOR message;
    memset(&message, 0, sizeof(message));

    message.head.type = MSG_SKIP_TIME_SET_SELECTION;
    message.payload.word.firstWord = 7;
    message.payload.word.secondWord = 42;
    SD1_CHECK_INT(skipTime->SKIP_TIME::ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_INT(skipTime->m_world.selection, 7);
    SD1_CHECK_INT(skipTime->m_world.selectionArg, 42);

    ship->m_owner = owner;
    api.SetEntity(5, ship);
    message.head.type = MSG_SKIP_TIME_SET_TARGET;
    message.payload.word.firstWord = 5;
    message.payload.word.secondWord = 0;
    SD1_CHECK_INT(skipTime->SKIP_TIME::ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_INT(skipTime->m_world.targetId, 5);
    SD1_CHECK(skipTime->m_world.targetShip == (dword)owner);

    SD1_CHECK_INT(skipTime->SKIP_TIME::ProcessMessage((LPBYTE)0), 0);

    free(owner);
    free(ship);
    free(skipTime);
}

SD1_TEST(skip_time_add_ship_tracks_links_and_primary_ship)
{
    SKIP_TIME *skipTime = (SKIP_TIME *)calloc(1, sizeof(SKIP_TIME));
    SkipTimeTestVapi api;
    SHIP *ship1 = (SHIP *)calloc(1, sizeof(SHIP));
    SHIP *ship2 = (SHIP *)calloc(1, sizeof(SHIP));
    SHIP *ship3 = (SHIP *)calloc(1, sizeof(SHIP));
    PLAYER *player1 = (PLAYER *)calloc(1, sizeof(PLAYER));
    PLAYER *player2 = (PLAYER *)calloc(1, sizeof(PLAYER));
    PLAYER *player3 = (PLAYER *)calloc(1, sizeof(PLAYER));

    skipTime->m_id = 100;
    skipTime->m_world.api = &api;
    player1->m_profile.m_isPlayer = PLAYER_KIND_HUMAN;
    ship1->m_owner = player1;
    ship2->m_owner = player2;
    ship3->m_owner = player3;
    api.SetEntity(1, ship1);
    api.SetEntity(2, ship2);
    api.SetEntity(3, ship3);
    api.SetEntity(99, 0);

    SD1_CHECK_INT(skipTime->AddShip(100), 0);
    SD1_CHECK_INT(skipTime->AddShip(99), 0);
    SD1_CHECK_INT(skipTime->AddShip(1), 1);
    SD1_CHECK_INT(skipTime->m_world.shipLinkCount, 1);
    SD1_CHECK(skipTime->m_world.primaryShip == player1);
    SD1_CHECK_INT(skipTime->m_world.shipLinks[0].id, 1);
    SD1_CHECK(skipTime->m_world.shipLinks[0].data == player1);
    SD1_CHECK_INT(skipTime->AddShip(1), 1);
    SD1_CHECK_INT(skipTime->m_world.shipLinkCount, 1);

    SD1_CHECK_INT(skipTime->IsOwnShip(-1), 0);
    SD1_CHECK_INT(skipTime->IsOwnShip(1), 1);
    SD1_CHECK_INT(skipTime->IsOwnShip(2), 0);
    player1->m_children[1] = player2;
    SD1_CHECK_INT(skipTime->IsOwnShip(2), 1);
    SD1_CHECK_INT(skipTime->IsOwnShip(99), 0);
    SD1_CHECK_INT(skipTime->IsOwnShip(3), 0);
    SD1_CHECK_INT(skipTime->AddShip(2), 1);
    SD1_CHECK_INT(skipTime->m_world.shipLinkCount, 2);
    SD1_CHECK(skipTime->m_world.primaryShip == player1);

    free(player3);
    free(player2);
    free(player1);
    free(ship3);
    free(ship2);
    free(ship1);
    free(skipTime);
}

SD1_TEST(skip_time_default_behavior_stops_enemy_sails_and_reports_position)
{
    SKIP_TIME *skipTime = (SKIP_TIME *)calloc(1, sizeof(SKIP_TIME));
    SkipTimeTestVapi api;
    SHIP *enemyShip = (SHIP *)calloc(1, sizeof(SHIP));
    PLAYER *primaryPlayer = (PLAYER *)calloc(1, sizeof(PLAYER));
    PLAYER *enemyPlayer = (PLAYER *)calloc(1, sizeof(PLAYER));

    skipTime->m_world.api = &api;
    skipTime->m_world.primaryShip = primaryPlayer;
    skipTime->m_world.navigatorId = 55;
    skipTime->m_world.shipLinkCount = 1;
    skipTime->m_world.shipLinks[0].id = 2;
    skipTime->m_world.shipLinks[0].data = enemyPlayer;

    enemyShip->m_owner = enemyPlayer;
    enemyShip->m_state.m_speed.z = 1.0f;
    enemyShip->m_pos.x = 10.0f;
    enemyShip->m_pos.z = 20.0f;
    enemyPlayer->m_ship.m_hullCur = 10;
    api.SetEntity(2, enemyShip);

    skipTime->SelectBehaviorDefault();
    SD1_CHECK_INT(api.m_messageCount, 2);
    SD1_CHECK_INT(api.m_messages[0], MSG_SHIP_SET_SAIL_STATE);
    SD1_CHECK_INT(api.m_destinations[0], 2);
    SD1_CHECK_INT(api.m_messages[1], MSG_NAVIGATOR_SET_SHIP_POSITION);
    SD1_CHECK_INT(api.m_destinations[1], 55);

    api.m_messageCount = 0;
    enemyShip->m_state.m_speed.z = 0.0f;
    skipTime->SelectBehaviorDefault();
    SD1_CHECK_INT(api.m_messageCount, 0);

    free(enemyPlayer);
    free(primaryPlayer);
    free(enemyShip);
    free(skipTime);
}
