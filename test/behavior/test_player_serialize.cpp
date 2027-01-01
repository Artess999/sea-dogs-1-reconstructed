#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "CHARACTER_EDITOR.h"

static char g_parentDummy;
static char g_childDummies[PLAYER_CHILD_CAPACITY];
static char g_slotDummies[PLAYER_SLOT_CAPACITY];

static void fillPattern(void *destination, int byteCount, unsigned int seed)
{
    unsigned char *bytes = (unsigned char *)destination;
    for (int i = 0; i < byteCount; ++i)
        bytes[i] = (unsigned char)(seed + (unsigned int)i * 37u);
}

static void fillPlayer(PLAYER &player, unsigned int seed, int rankNum)
{
    int i;
    player.m_state = (dword)(seed * 0x01010101u + 0x11223344u);
    player.m_parent = (PLAYER *)&g_parentDummy;
    for (i = 0; i < PLAYER_CHILD_CAPACITY; ++i)
        player.m_children[i] = (PLAYER *)&g_childDummies[i];

    fillPattern(player.m_unk_14C, sizeof(player.m_unk_14C), seed + 1u);
    fillPattern(&player.m_tail, sizeof(player.m_tail), seed + 2u);
    fillPattern(&player.m_profile, sizeof(player.m_profile), seed + 3u);
    player.m_profile.m_rankNum = rankNum;
    fillPattern(&player.m_shipSkills, sizeof(player.m_shipSkills), seed + 4u);
    fillPattern(&player.m_ship, sizeof(player.m_ship), seed + 5u);
    fillPattern(player.m_borts, sizeof(player.m_borts), seed + 6u);
    fillPattern(&player.m_rig, sizeof(player.m_rig), seed + 7u);
    fillPattern(&player.m_date.m_time, sizeof(player.m_date.m_time), seed + 8u);
    fillPattern(&player.m_block, sizeof(player.m_block), seed + 9u);
    fillPattern(&player.m_slotBlock, sizeof(player.m_slotBlock), seed + 10u);
    for (i = 0; i < PLAYER_SLOT_CAPACITY; ++i)
        player.m_slotBlock.m_slots[i] = (PLAYER *)&g_slotDummies[i];
}

static int expectedNextRank(int rankNum)
{
    int nextExperience = 3000;
    int experience = 0;
    for (int i = 0; i < rankNum + 1; ++i)
    {
        if (i == 0)
            experience = 0;
        else if (i == 1)
            experience = 3000;
        else
        {
            nextExperience = (int)(nextExperience * 1.92f);
            experience += nextExperience;
        }
    }
    return experience;
}

static void checkRecordMatchesPlayer(const PLAYER_RECORD *record, const PLAYER &player)
{
    SD1_CHECK_INT(record->size, sizeof(PLAYER_RECORD));
    SD1_CHECK_INT(record->state, (int)player.m_state);
    SD1_CHECK(record->parent == player.m_parent);
    SD1_CHECK(memcmp(record->children, player.m_children, sizeof(player.m_children)) == 0);
    SD1_CHECK(memcmp(record->m_unk_14C, player.m_unk_14C, sizeof(player.m_unk_14C)) == 0);
    SD1_CHECK(memcmp(&record->m_tail, &player.m_tail, sizeof(player.m_tail)) == 0);
    SD1_CHECK(memcmp(&record->profile, &player.m_profile, sizeof(player.m_profile)) == 0);
    SD1_CHECK(memcmp(&record->shipSkills, &player.m_shipSkills, sizeof(player.m_shipSkills)) == 0);
    SD1_CHECK(memcmp(&record->ship, &player.m_ship, sizeof(player.m_ship)) == 0);
    SD1_CHECK(memcmp(record->borts, player.m_borts, sizeof(player.m_borts)) == 0);
    SD1_CHECK(memcmp(&record->rig, &player.m_rig, sizeof(player.m_rig)) == 0);
    SD1_CHECK(memcmp(record->date, &player.m_date.m_time, sizeof(player.m_date.m_time)) == 0);
    SD1_CHECK(memcmp(&record->block, &player.m_block, sizeof(player.m_block)) == 0);
    SD1_CHECK_INT(record->slot, player.m_slotBlock.m_slot);
    SD1_CHECK(memcmp(record->slots, player.m_slotBlock.m_slots, sizeof(player.m_slotBlock.m_slots)) == 0);
}

static void checkRestoredMatchesPlayer(const PLAYER &restored, const PLAYER &source, int rankNum)
{
    SD1_CHECK_INT((int)restored.m_state, (int)source.m_state);
    SD1_CHECK(restored.m_parent == source.m_parent);
    SD1_CHECK(memcmp(restored.m_children, source.m_children, sizeof(source.m_children)) == 0);
    SD1_CHECK(memcmp(restored.m_unk_14C, source.m_unk_14C, sizeof(source.m_unk_14C)) == 0);
    SD1_CHECK(memcmp(&restored.m_tail, &source.m_tail, sizeof(source.m_tail)) == 0);
    SD1_CHECK(memcmp(&restored.m_profile, &source.m_profile, sizeof(source.m_profile)) == 0);
    SD1_CHECK(memcmp(&restored.m_shipSkills, &source.m_shipSkills, sizeof(source.m_shipSkills)) == 0);
    SD1_CHECK(memcmp(&restored.m_ship, &source.m_ship, sizeof(source.m_ship)) == 0);
    SD1_CHECK(memcmp(restored.m_borts, source.m_borts, sizeof(source.m_borts)) == 0);
    SD1_CHECK(memcmp(&restored.m_rig, &source.m_rig, sizeof(source.m_rig)) == 0);
    SD1_CHECK(memcmp(&restored.m_date.m_time, &source.m_date.m_time, sizeof(source.m_date.m_time)) == 0);
    SD1_CHECK(memcmp(&restored.m_block, &source.m_block, sizeof(source.m_block)) == 0);
    SD1_CHECK_INT(restored.m_slotBlock.m_slot, source.m_slotBlock.m_slot);
    SD1_CHECK(memcmp(restored.m_slotBlock.m_slots, source.m_slotBlock.m_slots,
                     sizeof(source.m_slotBlock.m_slots)) == 0);
    SD1_CHECK_INT(restored.m_nextRank, expectedNextRank(rankNum));
}

SD1_TEST(serialize_data_rejects_null_size)
{
    PLAYER player;
    SD1_CHECK(player.SerializeData(0) == 0);
}

SD1_TEST(serialize_data_matches_record_layout)
{
    for (int caseIndex = 0; caseIndex < 8; ++caseIndex)
    {
        PLAYER player;
        fillPlayer(player, (unsigned int)caseIndex * 19u + 3u, caseIndex % 6);
        int size = 0;
        void *data = player.SerializeData(&size);
        SD1_CHECK(data != 0);
        if (!data)
            continue;
        SD1_CHECK_INT(size, sizeof(PLAYER_RECORD));
        checkRecordMatchesPlayer((const PLAYER_RECORD *)data, player);
        free(data);
    }
}

SD1_TEST(deserialize_data_round_trips_record)
{
    for (int caseIndex = 0; caseIndex < 8; ++caseIndex)
    {
        int rankNum = caseIndex % 6;
        PLAYER source;
        fillPlayer(source, (unsigned int)caseIndex * 23u + 7u, rankNum);
        int size = 0;
        void *data = source.SerializeData(&size);
        SD1_CHECK(data != 0);
        if (!data)
            continue;

        PLAYER restored;
        SD1_CHECK_INT(restored.DeserializeData(data), 0);
        checkRestoredMatchesPlayer(restored, source, rankNum);

        int secondSize = 0;
        void *secondData = restored.SerializeData(&secondSize);
        SD1_CHECK(secondData != 0);
        if (secondData)
        {
            SD1_CHECK_INT(secondSize, size);
            SD1_CHECK(memcmp(data, secondData, (size_t)size) == 0);
            free(secondData);
        }
        free(data);
    }
}

SD1_TEST(deserialize_data_rejects_invalid_input)
{
    PLAYER player;
    SD1_CHECK_INT(player.DeserializeData(0), -1);

    dword badTag = 0;
    SD1_CHECK_INT(player.DeserializeData(&badTag), -1);
}

SD1_TEST(serialize_wrapper_uses_serialize_data)
{
    PLAYER player;
    fillPlayer(player, 71u, 2);
    int size = 0;
    void *data = player.Serialize(&size);
    SD1_CHECK(data != 0);
    if (data)
    {
        SD1_CHECK_INT(size, sizeof(PLAYER_RECORD));
        checkRecordMatchesPlayer((const PLAYER_RECORD *)data, player);
        free(data);
    }
}
