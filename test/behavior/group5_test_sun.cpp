#include "test_framework.h"
#include <windows.h>
#include <float.h>
#include <stdio.h>
#include <string.h>
#include "fake_api.h"
#include "log.h"
#include "sound_api.h"
#include "message_cursor.h"
#include "SUN.h"

class Group5SunService : public FakeService
{
public:
    Group5SunService() { drawPolygonCalls = 0; }
    virtual long LoadTextureResource(dword) { return 1; }
    virtual void DrawClippedPolygon(dword, dword, dword) { ++drawPolygonCalls; }
    int drawPolygonCalls;
};

class Group5SunApi : public FakeVapi
{
public:
    Group5SunApi()
    {
        renderer = 0;
        sound = 0;
        coreInterface = 0;
        camera = 0;
    }

    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return renderer;
        if (interfaceType == 3)
            return sound;
        return 0;
    }
    virtual long FindEntityByName(const char *, const char *) { return -1; }
    virtual dword GetEntity(dword) { return 0; }
    virtual void *GetCoreInterface(long) { return coreInterface; }
    virtual long GetCameraSlotByIndex(long) { return 0; }
    virtual void *GetCamera(dword) { return camera; }
    virtual long SetWatcher(long, long, long) { return 0; }

    Group5SunService *renderer;
    SOUND_API *sound;
    void *coreInterface;
    void *camera;
};

static char g_sunOldDirectory[MAX_PATH];

static void enterSunTestDirectory()
{
    GetCurrentDirectoryA(sizeof(g_sunOldDirectory), g_sunOldDirectory);
    CreateDirectoryA("sd1_source\\BUILD\\behavior\\group5_sun_cwd", 0);
    CreateDirectoryA("sd1_source\\BUILD\\behavior\\group5_sun_cwd\\RESOURCE", 0);
    SetCurrentDirectoryA("sd1_source\\BUILD\\behavior\\group5_sun_cwd");
}

static void leaveSunTestDirectory()
{
    SetCurrentDirectoryA(g_sunOldDirectory);
    DeleteFileA("sd1_source\\BUILD\\behavior\\group5_sun_cwd\\RESOURCE\\weather.ini");
}

static void writeWeatherFile(const char *content)
{
    FILE *file = fopen("RESOURCE\\weather.ini", "wb");
    if (file)
    {
        fwrite(content, 1, strlen(content), file);
        fclose(file);
    }
}

SD1_TEST(sun_load_weather_bounds_and_unknown_lines)
{
    enterSunTestDirectory();
    char content[1200];
    memset(content, 0, sizeof(content));
    strcat(content, "0\r\n");
    strcat(content, "__THE__NEXT__TIME__PERIOD__\t1\r\n");
    strcat(content, "sun_size\t120\r\n");
    strcat(content, "moon_size\t\r\n");
    strcat(content, "unknown_key\t1\r\n");
    strcat(content, "   angle\t2\r\n");
    for (int i = 0; i < 300; ++i)
        strcat(content, "a");
    strcat(content, "\t1\r\n");
    strcat(content, "__THE__NEXT__TIME__PERIOD__\t250\r\n");
    strcat(content, "sun_size\t999\r\n");
    strcat(content, "flags\t");
    for (int flagDigit = 0; flagDigit < 300; ++flagDigit)
        strcat(content, "9");
    strcat(content, "\r\n");
    writeWeatherFile(content);

    SUN *sun = new SUN;
    sun->LoadWeatherIni();
    SD1_CHECK_INT(sun->m_count, 2);
    SD1_CHECK_INT(sun->m_presetIndex, 0);
    SD1_CHECK_NEAR(sun->m_presets[1].m_sunSize, 120.0f, 0.001f);
    SD1_CHECK_NEAR(sun->m_presets[1].m_moonSize, 0.0f, 0.001f);
    delete sun;
    leaveSunTestDirectory();
}

SD1_TEST(sun_missing_weather_and_missing_core_interface)
{
    enterSunTestDirectory();
    DeleteFileA("RESOURCE\\weather.ini");

    Group5SunService service;
    SOUND_API sound;
    Group5SunApi api;
    api.renderer = &service;
    api.sound = &sound;
    api.coreInterface = 0;

    SUN *sun = new SUN;
    sun->LoadWeatherIni();
    SD1_CHECK_INT(sun->m_count, 1);

    unsigned char message[0x100];
    memset(message, 0, sizeof(message));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
    cursor->head.type = MSG_ENGINE_SET_DATA;
    SUN_MESSAGE_FIELD *fields = (SUN_MESSAGE_FIELD *)&cursor->payload.word.firstWord;
    fields[0].m_float = 12.0f;
    fields[1].m_float = 0.0f;
    fields[2].m_dword = 0;
    *(dword *)(message + 0xE8) = 100;
    *(dword *)(message + 0xEC) = 100;
    sun->m_api = &api;
    SD1_CHECK_INT(sun->ProcessMessage((LPBYTE)message), 1);
    SD1_CHECK_NEAR(sun->m_time, -12.0f, 0.001f);
    delete sun;
    leaveSunTestDirectory();
}

SD1_TEST(sun_realize_zero_sizes_avoids_division)
{
    Group5SunService service;
    SOUND_API sound;
    Group5SunApi api;
    api.renderer = &service;
    api.sound = &sound;

    SUN *sun = new SUN;
    sun->m_api = &api;
    sun->m_renderer = &service;
    sun->m_soundService = &sound;
    sun->m_fade = 0.0f;
    sun->m_presetIndex = 0;
    sun->m_time = 0.0f;
    sun->m_angle = 0.78539819f;
    sun->m_presets[0].m_sunSize = 0.0f;
    sun->m_presets[0].m_moonSize = 0.0f;
    _clearfp();
    SD1_CHECK_INT(sun->Realize(0, 0), 1);
    unsigned int status = _statusfp();
    SD1_CHECK((status & (_SW_ZERODIVIDE | _SW_INVALID | _SW_OVERFLOW)) == 0);
    SD1_CHECK_INT(service.drawPolygonCalls, 0);
    delete sun;
}
