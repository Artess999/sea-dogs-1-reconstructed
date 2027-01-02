#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "ISLAND/ISLAND.h"

class IslandWorldVapi : public FakeVapi
{
public:
    IslandWorldVapi() : m_fortPlayer(0) {}

    virtual long __cdecl Send_Message(long message, long, long, char *, ...)
    {
        if (message == MSG_CORE_FIND_PLAYER_BY_LOCATION)
            return (long)m_fortPlayer;
        return 0;
    }

    PLAYER *m_fortPlayer;
};

class IslandTestVapi : public FakeVapi
{
public:
    IslandTestVapi() : m_worldApi(0) {}

    virtual void *GetCoreInterface(long) { return m_worldApi; }

    IslandWorldVapi *m_worldApi;
};

static void fillSentinel(int *values, int count)
{
    for (int i = 0; i < count; ++i)
        values[i] = 0x5A5A5A5A;
}

static int allSentinel(const int *values, int count)
{
    for (int i = 0; i < count; ++i)
    {
        if (values[i] != 0x5A5A5A5A)
            return 0;
    }
    return 1;
}

static int allZero(const int *values, int count)
{
    for (int i = 0; i < count; ++i)
    {
        if (values[i] != 0)
            return 0;
    }
    return 1;
}

SD1_TEST(island_load_context_checks_bit_zero_of_extra_flags)
{
    dword flagValues[3] = {0, 1, 2};
    for (int caseIndex = 0; caseIndex < 3; ++caseIndex)
    {
        IslandWorldVapi worldApi;
        IslandTestVapi api;
        api.m_worldApi = &worldApi;
        PLAYER *worldFort = (PLAYER *)calloc(1, sizeof(PLAYER));
        PLAYER *fortPlayer = (PLAYER *)calloc(1, sizeof(PLAYER));
        worldApi.m_fortPlayer = fortPlayer;
        fortPlayer->m_ship.m_crewCur = 20;
        fortPlayer->m_ship.m_crewMax = 20;
        fortPlayer->m_profile.m_nation = 4;
        fortPlayer->m_rig.m_rigFlags = flagValues[caseIndex];
        fillSentinel(fortPlayer->m_rig.m_rigDamage, PLAYER_RIG_DAMAGE_COUNT);
        fillSentinel(fortPlayer->m_ship.m_hullDamage, PLAYER_HULL_DAMAGE_COUNT);
        fillSentinel(fortPlayer->m_unk_14C, 8);

        ISLAND *island = new ISLAND;
        island->m_api = &api;
        island->m_worldFort = worldFort;
        island->m_fortIndex = 0;
        island->LoadContext("harbor");

        SD1_CHECK(island->m_owner == fortPlayer);
        SD1_CHECK_INT(island->m_fortIndex, 4);
        SD1_CHECK_INT(worldFort->m_pointers.m_stateFlags, 0);
        if (flagValues[caseIndex] == PLAYER_RIG_FLAG_DAMAGE_INITIALIZED)
        {
            SD1_CHECK_INT(fortPlayer->m_rig.m_rigFlags, PLAYER_RIG_FLAG_DAMAGE_INITIALIZED);
            SD1_CHECK(allSentinel(fortPlayer->m_rig.m_rigDamage, PLAYER_RIG_DAMAGE_COUNT));
            SD1_CHECK(allSentinel(fortPlayer->m_ship.m_hullDamage, PLAYER_HULL_DAMAGE_COUNT));
            SD1_CHECK(allSentinel(fortPlayer->m_unk_14C, 8));
        }
        else
        {
            SD1_CHECK_INT(fortPlayer->m_rig.m_rigFlags,
                          PLAYER_RIG_FLAG_DAMAGE_INITIALIZED | flagValues[caseIndex]);
            SD1_CHECK(allZero(fortPlayer->m_rig.m_rigDamage, PLAYER_RIG_DAMAGE_COUNT));
            SD1_CHECK(allZero(fortPlayer->m_ship.m_hullDamage, PLAYER_HULL_DAMAGE_COUNT));
            SD1_CHECK(allZero(fortPlayer->m_unk_14C, 8));
        }

        delete island;
        free(fortPlayer);
        free(worldFort);
    }
}
