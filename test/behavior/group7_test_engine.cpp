#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "ENGINE/g03_sound.h"
#include "ENGINE/g05_gdi.h"
#include "ENGINE/g11_skin.h"

extern ENGINE *lpContext;
extern byte g_group7SpritePixels[4096];
extern int g_group7SpritePitchBytes;
extern int g_group7DrawCalls;
extern int g_group7CreateSpriteCount;
extern DDSURFACEDESC2 g_group7Caps;

struct FontTestPixel
{
    byte m_red;
    byte m_green;
    byte m_blue;
};

static void createTempFile(const char *path, const void *data, int size)
{
    HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    SD1_CHECK(file != INVALID_HANDLE_VALUE);
    if (file == INVALID_HANDLE_VALUE)
        return;
    DWORD written = 0;
    if (size > 0)
        WriteFile(file, data, (DWORD)size, &written, 0);
    CloseHandle(file);
}

static void buildTempPath(char *out, const char *name)
{
    char directory[MAX_PATH];
    GetTempPathA(sizeof(directory), directory);
    sprintf(out, "%sgroup7_%s", directory, name);
}

SD1_TEST(engine_idf_open_failure_closes_handle_and_clears_arrays)
{
    char path[MAX_PATH];
    buildTempPath(path, "bad.idf");
    byte header[12];
    memset(header, 0, sizeof(header));
    *(dword *)&header[4] = 0x3FFFFFFFu;
    createTempFile(path, header, sizeof(header));

    IDF idf;
    SD1_CHECK_INT(idf.Open(path), 0);
    SD1_CHECK(idf.m_hFile == 0);
    SD1_CHECK(idf.m_offsets == 0);
    SD1_CHECK(idf.m_keys == 0);
    DeleteFileA(path);

    buildTempPath(path, "missing.idf");
    DeleteFileA(path);
    IDF missing;
    SD1_CHECK_INT(missing.Open(path), 0);
    SD1_CHECK(missing.m_hFile == 0);
}

SD1_TEST(engine_sound_helpers_cover_line_end_variant_clone_and_failure_reset)
{
    char line[4];
    line[0] = '\r';
    line[1] = '\n';
    SD1_CHECK(!IsIniLineTerminator('\n', line, 0));
    SD1_CHECK(IsIniLineTerminator('\n', line, 1));
    SD1_CHECK(!IsIniLineTerminator('\r', line, 1));

    SOUND_ENTRY entries[2];
    memset(entries, 0, sizeof(entries));
    strcpy(entries[0].m_name, "sail");
    strcpy(entries[0].m_fileName, "sail");
    entries[1].m_flags = 1;
    entries[1].m_dataSize = 123;
    entries[1].m_buffers[0] = (IDirectSoundBuffer *)1;
    entries[1].m_buffers[5] = (IDirectSoundBuffer *)2;
    CloneSoundVariant(entries[0], entries[1], 3);
    SD1_CHECK_STR(entries[1].m_name, "sail");
    SD1_CHECK_STR(entries[1].m_fileName, "sail");
    SD1_CHECK_INT(entries[1].m_variantIndex, 3);
    SD1_CHECK_INT(entries[1].m_flags, 0);
    SD1_CHECK_INT(entries[1].m_dataSize, 0);
    SD1_CHECK(entries[1].m_buffers[0] == 0);
    SD1_CHECK(entries[1].m_buffers[5] == 0);
    SD1_CHECK(entries[0].m_flags == 0);
    SD1_CHECK(entries[0].m_variantIndex == 0);

    entries[1].m_flags = 1;
    entries[1].m_dataSize = 99;
    entries[1].m_buffers[0] = (IDirectSoundBuffer *)3;
    ResetSoundEntryLoadState(entries[1]);
    SD1_CHECK_INT(entries[1].m_flags, 0);
    SD1_CHECK_INT(entries[1].m_dataSize, 0);
    SD1_CHECK(entries[1].m_buffers[0] == 0);
}

SD1_TEST(engine_font_atlas_uv_uses_matching_half_texels)
{
    ENGINE_GDIFONT_UV uv;
    memset(&uv, 0, sizeof(uv));
    float halfWidth = 0.5f / 200.0f;
    float halfHeight = 0.5f / 100.0f;
    SetGlyphAtlasUv(uv, 0.1f, 0.2f, 0.3f, 0.4f, halfWidth, halfHeight);
    SD1_CHECK_NEAR(uv.m_u0, 0.1025f, 0.000001f);
    SD1_CHECK_NEAR(uv.m_v0, 0.205f, 0.000001f);
    SD1_CHECK_NEAR(uv.m_u1, 0.3025f, 0.000001f);
    SD1_CHECK_NEAR(uv.m_v1, 0.405f, 0.000001f);
}

SD1_TEST(engine_add_color_555_fallback_uses_555_green_shift)
{
    ENGINE *engine = (ENGINE *)calloc(1, sizeof(ENGINE));
    SD1_CHECK(engine != 0);
    if (!engine)
        return;
    lpContext = engine;
    memset(g_group7SpritePixels, 0, sizeof(g_group7SpritePixels));
    memset(&g_group7Caps, 0, sizeof(g_group7Caps));
    g_group7Caps.ddpfPixelFormat.dwRGBBitCount = 16;
    g_group7Caps.ddpfPixelFormat.dwGBitMask = 0x3E0;
    g_group7SpritePitchBytes = 2;
    g_group7CreateSpriteCount = 0;

    ENGINE_RENDER_CACHE cache;
    FontTestPixel pixel;
    pixel.m_red = 0;
    pixel.m_green = 0;
    pixel.m_blue = 0;
    cache.m_maxComponent = 1;
    cache.m_header[2] = 1;
    cache.m_header[3] = 1;
    cache.m_pixelData = (byte *)&pixel;

    SD1_CHECK_INT(cache.AddColor(0, 0, 0, 1, 1, 1), 0);
    word packed = (word)(g_group7SpritePixels[0] | (g_group7SpritePixels[1] << 8));
    SD1_CHECK_INT(packed, 0x0421);
    lpContext = 0;
    free(engine);
}

SD1_TEST(engine_draw_formatted_text_handles_trailing_percent_and_long_string)
{
    ENGINE *engine = (ENGINE *)calloc(1, sizeof(ENGINE));
    SD1_CHECK(engine != 0);
    if (!engine)
        return;
    lpContext = engine;
    g_group7SpritePitchBytes = 2;
    g_group7Caps.ddpfPixelFormat.dwRGBBitCount = 16;
    g_group7Caps.ddpfPixelFormat.dwGBitMask = 0x7E0 + 0;

    ENGINE_RENDER_CACHE cache;
    cache.m_lineHeight = 10;
    cache.m_colorCount = 1;
    cache.m_entries[0].SetHandle(0);
    cache.m_currentHandle = 0;

    g_group7DrawCalls = 0;
    ENGINE_DrawFormattedText(&cache, 0, 0, "abc%");
    SD1_CHECK_INT(g_group7DrawCalls, 3);

    char longText[320];
    memset(longText, 'A', sizeof(longText) - 1);
    longText[sizeof(longText) - 1] = 0;
    g_group7DrawCalls = 0;
    ENGINE_DrawFormattedText(&cache, 0, 0, "%s", longText);
    SD1_CHECK_INT(g_group7DrawCalls, ENGINE_TEXT_FORMAT_BUFFER_CAPACITY - 1);
    SD1_CHECK_INT(strlen(g_textFormatBuffer), ENGINE_TEXT_FORMAT_BUFFER_CAPACITY - 1);
    SD1_CHECK_INT(g_textFormatBuffer[ENGINE_TEXT_FORMAT_BUFFER_CAPACITY - 1], 0);

    g_group7DrawCalls = 0;
    ENGINE_DrawFormattedText(&cache, 0, 0, "%s", (const char *)0);
    SD1_CHECK_INT(g_group7DrawCalls, 0);
    lpContext = 0;
    free(engine);
}

SD1_TEST(engine_load_font_rejects_oversized_file_and_releases_texture_slot)
{
    char tempDirectory[MAX_PATH];
    char originalDirectory[MAX_PATH];
    GetTempPathA(sizeof(tempDirectory), tempDirectory);
    DWORD pid = GetCurrentProcessId();
    sprintf(tempDirectory, "%sgroup7_font_%lu\\", tempDirectory, (unsigned long)pid);
    CreateDirectoryA(tempDirectory, 0);
    char resourceDirectory[MAX_PATH];
    sprintf(resourceDirectory, "%sRESOURCE", tempDirectory);
    CreateDirectoryA(resourceDirectory, 0);
    char textureDirectory[MAX_PATH];
    sprintf(textureDirectory, "%s\\TEXTURES", resourceDirectory);
    CreateDirectoryA(textureDirectory, 0);
    char largePath[MAX_PATH];
    sprintf(largePath, "%s\\big.tff", textureDirectory);
    int largeSize = (int)sizeof(ENGINE_FONT_DATA) + 64;
    byte *largeData = (byte *)calloc(1, (size_t)largeSize);
    createTempFile(largePath, largeData, largeSize);
    free(largeData);
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    SetCurrentDirectoryA(tempDirectory);

    ENGINE *engine = (ENGINE *)calloc(1, sizeof(ENGINE));
    lpContext = engine;
    ENGINE_FONT_MANAGER *manager = (ENGINE_FONT_MANAGER *)calloc(1, sizeof(ENGINE_FONT_MANAGER));
    int result = manager->LoadFont("testfont", "big.tff");
    SD1_CHECK_INT(result, INVALID_FONT);
    SD1_CHECK(manager->m_fonts[0] == 0);
    SD1_CHECK_INT(engine->m_textureSlots[7].m_name[0], 0);

    char smallPath[MAX_PATH];
    sprintf(smallPath, "%s\\small.tff", textureDirectory);
    byte smallData[16];
    memset(smallData, 0, sizeof(smallData));
    createTempFile(smallPath, smallData, sizeof(smallData));
    int smallResult = manager->LoadFont("smallfont", "small.tff");
    SD1_CHECK(smallResult >= 0);
    if (smallResult >= 0)
    {
        SD1_CHECK(manager->m_fonts[smallResult] != 0);
        SD1_CHECK(engine->m_textureSlots[7].m_name[0] != 0);
        delete manager->m_fonts[smallResult];
        manager->m_fonts[smallResult] = 0;
    }

    SetCurrentDirectoryA(originalDirectory);
    DeleteFileA(largePath);
    DeleteFileA(smallPath);
    RemoveDirectoryA(textureDirectory);
    RemoveDirectoryA(resourceDirectory);
    RemoveDirectoryA(tempDirectory);
    free(manager);
    lpContext = 0;
    free(engine);
}

SD1_TEST(engine_clip_polygon_restores_negated_fields_on_plane_failure)
{
    ENGINE *engine = (ENGINE *)calloc(1, sizeof(ENGINE));
    SD1_CHECK(engine != 0);
    if (!engine)
        return;

    g_clipCounts.plane0 = 0;
    g_clipCounts.plane1 = 0;
    g_clipCounts.plane2 = 0;
    g_clipCounts.plane3 = 1;
    engine->m_clipCount = 3;
    engine->m_planeScaleB = 1.0f;
    engine->m_tanHalfFov = 1.0f;
    for (int i = 0; i < 3; ++i)
    {
        engine->m_clipA[i] = 0.0;
        engine->m_clipB[i] = (i < 2) ? -5.0 : -1.0;
        engine->m_clipC[i] = 1.0;
    }
    SD1_CHECK_INT(engine->ClipPolygon(), 0);
    SD1_CHECK_NEAR(engine->m_planeScaleB, 1.0f, 0.00001f);
    SD1_CHECK_NEAR(engine->m_tanHalfFov, 1.0f, 0.00001f);

    g_clipCounts.plane0 = 0;
    g_clipCounts.plane1 = 0;
    g_clipCounts.plane2 = 0;
    g_clipCounts.plane3 = 0;
    engine->m_clipCount = 3;
    engine->m_planeScaleB = 1.0f;
    engine->m_tanHalfFov = 1.0f;
    for (int j = 0; j < 3; ++j)
    {
        engine->m_clipA[j] = -10.0;
        engine->m_clipB[j] = 0.0;
        engine->m_clipC[j] = (j < 2) ? 0.0 : 10.0;
    }
    SD1_CHECK_INT(engine->ClipPolygon(), 0);
    SD1_CHECK_NEAR(engine->m_tanHalfFov, 1.0f, 0.00001f);
    SD1_CHECK_NEAR(engine->m_planeScaleB, 1.0f, 0.00001f);
    free(engine);
}
