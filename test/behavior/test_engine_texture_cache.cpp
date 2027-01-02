#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "ENGINE/g03_texture.h"

static void fillTextureData(ENGINE *engine)
{
    for (int i = 0; i < ENGINE_TEXTURE_CAPACITY; ++i)
        engine->m_textures[i].m_pixels = (byte *)1;
}

SD1_TEST(texture_cache_finds_next_free_slot_and_reports_full_cache)
{
    ENGINE *engine = (ENGINE *)calloc(1, sizeof(ENGINE));
    SD1_CHECK(engine != 0);
    if (!engine)
        return;

    SD1_CHECK_INT(FindFreeEngineTextureIndex(engine->m_textures, ENGINE_TEXTURE_CAPACITY), 0);
    engine->m_textures[0].m_pixels = (byte *)1;
    engine->m_textures[1].m_pixels = (byte *)1;
    SD1_CHECK_INT(FindFreeEngineTextureIndex(engine->m_textures, ENGINE_TEXTURE_CAPACITY), 2);

    fillTextureData(engine);
    void *sprite0 = (void *)0x11111111;
    void *sprite1 = (void *)0x22222222;
    engine->m_sprites[0] = sprite0;
    engine->m_sprites[1] = sprite1;
    SD1_CHECK_INT(FindFreeEngineTextureIndex(engine->m_textures, ENGINE_TEXTURE_CAPACITY), INVALID_TEXTURE);
    SD1_CHECK(engine->m_sprites[0] == sprite0);
    SD1_CHECK(engine->m_sprites[1] == sprite1);

    engine->m_textures[ENGINE_TEXTURE_CAPACITY - 1].m_pixels = 0;
    SD1_CHECK_INT(FindFreeEngineTextureIndex(engine->m_textures, ENGINE_TEXTURE_CAPACITY),
                  ENGINE_TEXTURE_CAPACITY - 1);
    free(engine);
}
