#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "fake_api.h"
#include "game_vector.h"
#include "game_entity.h"
#include "message_cursor.h"
#include "CinemaSun/CINEMASUN.h"

class Group5CinemaService : public FakeService
{
public:
    Group5CinemaService() { textureLoads = 0; }
    virtual long LoadTextureResource(dword)
    {
        ++textureLoads;
        return 1;
    }
    int textureLoads;
};

class Group5CinemaApi : public FakeVapi
{
public:
    Group5CinemaApi()
    {
        service = 0;
        findResult = -1;
        entity = 0;
    }

    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType) { return interfaceType == 2 ? service : 0; }
    virtual long FindEntityByName(const char *, const char *) { return findResult; }
    virtual dword GetEntity(dword) { return (dword)entity; }

    Group5CinemaService *service;
    long findResult;
    GAME_ENTITY *entity;
};

static char g_cinemaOldDirectory[MAX_PATH];

static void enterCinemaDirectory()
{
    GetCurrentDirectoryA(sizeof(g_cinemaOldDirectory), g_cinemaOldDirectory);
    CreateDirectoryA("sd1_source\\BUILD\\behavior\\group5_cinema_cwd", 0);
    CreateDirectoryA("sd1_source\\BUILD\\behavior\\group5_cinema_cwd\\RESOURCE", 0);
    SetCurrentDirectoryA("sd1_source\\BUILD\\behavior\\group5_cinema_cwd");
}

static void leaveCinemaDirectory()
{
    SetCurrentDirectoryA(g_cinemaOldDirectory);
    DeleteFileA("sd1_source\\BUILD\\behavior\\group5_cinema_cwd\\RESOURCE\\weather.ini");
}

static void writeCinemaWeather(const char *content)
{
    FILE *file = fopen("RESOURCE\\weather.ini", "wb");
    if (file)
    {
        fwrite(content, 1, strlen(content), file);
        fclose(file);
    }
}

SD1_TEST(cinemasun_init_checks_api_and_service)
{
    CINEMASUN *cinema = new CINEMASUN;
    SD1_CHECK_INT(cinema->Init(0), 0);
    delete cinema;

    Group5CinemaApi api;
    api.service = 0;
    cinema = new CINEMASUN;
    SD1_CHECK_INT(cinema->Init(&api), 0);
    delete cinema;
}

SD1_TEST(cinemasun_missing_weather_initializes_count)
{
    enterCinemaDirectory();
    DeleteFileA("RESOURCE\\weather.ini");

    Group5CinemaService service;
    Group5CinemaApi api;
    api.service = &service;
    CINEMASUN *cinema = new CINEMASUN;
    SD1_CHECK_INT(cinema->Init(&api), 1);
    SD1_CHECK_INT(cinema->m_count, 0);

    unsigned char message[64];
    memset(message, 0, sizeof(message));
    MESSAGE *msg = (MESSAGE *)message;
    msg->head.type = MSG_CINEMASUN_SELECT_PRESET;
    msg->reserved = 5;
    SD1_CHECK_INT(cinema->ProcessMessage((LPBYTE)message), 1);
    delete cinema;
    leaveCinemaDirectory();
}

SD1_TEST(cinemasun_load_weather_bounds_and_unknown_lines)
{
    enterCinemaDirectory();
    char content[1400];
    memset(content, 0, sizeof(content));
    for (int i = 0; i < 100; ++i)
        strcat(content, "h");
    strcat(content, "\r\n");
    strcat(content, "__THE__NEXT__TIME__PERIOD__\t1\r\n");
    strcat(content, "sun_size\t100\r\n");
    strcat(content, "moon_size\t\r\n");
    strcat(content, "unknown_key\t1\r\n");
    strcat(content, "   angle\t2\r\n");
    for (int longKeyIndex = 0; longKeyIndex < 300; ++longKeyIndex)
        strcat(content, "b");
    strcat(content, "\t1\r\n");
    strcat(content, "__THE__NEXT__TIME__PERIOD__\t250\r\n");
    strcat(content, "sun_size\t999\r\n");
    writeCinemaWeather(content);

    CINEMASUN *cinema = new CINEMASUN;
    cinema->LoadWeatherIni();
    SD1_CHECK_INT(cinema->m_count, 2);
    SD1_CHECK_NEAR(cinema->m_presets[1].m_sunSize, 100.0f, 0.001f);
    SD1_CHECK_NEAR(cinema->m_presets[1].m_moonSize, 0.0f, 0.001f);
    delete cinema;
    leaveCinemaDirectory();
}
