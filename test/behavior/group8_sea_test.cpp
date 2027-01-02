#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "message_cursor.h"
#include "SEA/SEA.h"

class SeaIslandApi : public FakeVapi
{
public:
    void *m_island;
    dword m_islandHandle;

    SeaIslandApi() : m_island(0), m_islandHandle(0)
    {
    }

    virtual dword GetEntity(dword handle)
    {
        if (m_island && handle == m_islandHandle)
            return (dword)m_island;
        return 0;
    }
};

static void BuildSeaMessage(char *buffer, int size, int frequency, dword islandHandle)
{
    memset(buffer, 0, size);
    MESSAGE_CURSOR *message = (MESSAGE_CURSOR *)buffer;
    message->head.type = MSG_ENGINE_SET_DATA;
    dword *words = (dword *)&message->payload.word.firstWord;
    float speed = 1.0f;
    float amplitude = 0.5f;
    float textureScale = 0.25f;
    float transparency = 0.75f;
    words[0] = *(dword *)&speed;
    words[1] = *(dword *)&amplitude;
    words[2] = *(dword *)&textureScale;
    words[3] = *(dword *)&transparency;
    words[4] = (dword)frequency;
    words[5] = islandHandle;
    float sunX = 0.1f;
    float sunY = 0.2f;
    float sunZ = 0.3f;
    float ambient = 0.6f;
    words[6] = *(dword *)&sunX;
    words[7] = *(dword *)&sunY;
    words[8] = *(dword *)&sunZ;
    words[9] = *(dword *)&ambient;
}

SD1_TEST(group8_sea_process_message_keeps_handle_on_failed_island_lookup)
{
    SEA *sea = (SEA *)calloc(1, sizeof(SEA));
    SeaIslandApi api;
    sea->m_api = &api;
    sea->m_seaFrequency = 1;
    sea->m_islandHandle = 3;
    char *oldMap = new char[4];
    oldMap[0] = 7;
    sea->m_pMap = oldMap;
    sea->m_mapWidth = 2;
    sea->m_mapHeight = 2;
    char message[128];
    BuildSeaMessage(message, sizeof(message), 1, 5);
    SD1_CHECK_INT(sea->SEA::ProcessMessage((LPBYTE)message), 0);
    SD1_CHECK_INT(sea->m_islandHandle, 3);
    SD1_CHECK(sea->m_pMap == oldMap);
    SD1_CHECK_INT(sea->m_mapWidth, 2);
    SD1_CHECK_INT(sea->m_mapHeight, 2);
    delete[] oldMap;
    free(sea);
}

SD1_TEST(group8_sea_process_message_validates_island_before_update)
{
    SEA *sea = (SEA *)calloc(1, sizeof(SEA));
    SeaIslandApi api;
    GAME_ENTITY *island = new GAME_ENTITY;
    memset(&island->m_matrix, 0, sizeof(island->m_matrix));
    island->m_matrix.m30 = 10.0f;
    island->m_matrix.m32 = 20.0f;
    island->m_boundsB.x = 30.0f;
    island->m_boundsB.z = 40.0f;
    api.m_island = island;
    api.m_islandHandle = 6;
    sea->m_api = &api;
    sea->m_seaFrequency = 1;
    sea->m_islandHandle = 0;
    sea->m_gridStep = 10.0f;
    sea->m_pMap = new char[4];
    char *oldMap = sea->m_pMap;
    char message[128];
    BuildSeaMessage(message, sizeof(message), 1, 6);
    SD1_CHECK_INT(sea->SEA::ProcessMessage((LPBYTE)message), 1);
    SD1_CHECK_INT(sea->m_islandHandle, 6);
    SD1_CHECK_INT(sea->m_mapWidth, 6);
    SD1_CHECK_INT(sea->m_mapHeight, 8);
    SD1_CHECK(sea->m_pMap != oldMap);
    SD1_CHECK(sea->m_pMap != 0);
    if (sea->m_pMap)
    {
        int expected = 0;
        for (int i = 0; i < 48; ++i)
        {
            if (sea->m_pMap[i] != 1)
                ++expected;
        }
        SD1_CHECK_INT(expected, 0);
    }
    delete[] sea->m_pMap;
    sea->m_pMap = 0;
    free(sea);
    delete island;
}
