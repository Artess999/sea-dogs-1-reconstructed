#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "RANSACK/RANSACK.h"
#include "RANSACK/RANSACK_path.h"
#include "RANSACK/RANSACK_entity.h"
#include "RANSACK/RANSACK_uifw.h"
#include "RANSACK/RANSACK_win.h"
#include "RANSACK/RANSACK_trans.h"
#include "RANSACK/RANSACK_widget.h"
#include "fake_api.h"
#include "fake_api2d.h"

Entity *CreateEntity(char *name);

class FakeSoundApi : public SOUND_API
{
};

class RansackTestVapi : public FakeVapi
{
public:
    RansackTestVapi()
    {
        api2d = 0;
        sound = 0;
        dispatch = 0;
        config = 0;
    }

    virtual long GetLayerId()
    {
        return 7;
    }

    virtual void *GetCoreInterface(long)
    {
        return dispatch;
    }

    virtual void *GetService(long, long type)
    {
        if (type == 1)
            return api2d;
        if (type == 3)
            return sound;
        return 0;
    }

    virtual void GetScreenSize(void *screenSize)
    {
        int *size = (int *)screenSize;
        size[0] = 800;
        size[1] = 600;
    }

    virtual void *GetGameConfig()
    {
        return config;
    }

    virtual long FindEntityByName(const char *, const char *)
    {
        return -1;
    }

    virtual long SetWatcher(long, long, long)
    {
        return 0;
    }

    virtual void SetupCursor(long, void *)
    {
    }

    API2D *api2d;
    SOUND_API *sound;
    void *dispatch;
    void *config;
};

static void buildTempIni(char *fullPath, const char *name)
{
    char directory[MAX_PATH];
    GetTempPathA(sizeof(directory), directory);
    sprintf(fullPath, "%sgroup7_%s", directory, name);
    DeleteFileA(fullPath);
}

SD1_TEST(ransack_path_resolve_app_returns_source_on_match_and_null_without_token)
{
    char fullPath[MAX_PATH];
    buildTempIni(fullPath, "ransack_resolve.ini");
    WritePrivateProfileStringA("Test", "x", "value", fullPath);
    char floodValue[900];
    memset(floodValue, '$', sizeof(floodValue) - 1);
    floodValue[sizeof(floodValue) - 1] = 0;
    WritePrivateProfileStringA("Test", "flood", floodValue, fullPath);

    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    char directory[MAX_PATH];
    sprintf(directory, "%s\\", fullPath);
    char *slash = strrchr(fullPath, '\\');
    *slash = 0;
    SetCurrentDirectoryA(fullPath);
    char fileName[64];
    strcpy(fileName, slash + 1);

    char emptyDir[4] = "";
    char language[16] = "ENGLISH";
    RansackPath path(fileName, emptyDir, language);
    char withToken[64] = "@x";
    const char *result = path.ResolveApp("Test", withToken);
    SD1_CHECK(result == withToken);
    char plain[64] = "plain";
    SD1_CHECK(path.ResolveApp("Test", plain) == 0);

    char floodSource[1024];
    strcpy(floodSource, "@flood");
    const char *floodResult = path.ResolveApp("Test", floodSource);
    SD1_CHECK(floodResult == floodSource);
    SD1_CHECK_INT((int)strlen(floodSource), 1023);
    SD1_CHECK(strncmp(floodSource, "ENGLISH", 7) == 0);

    SetCurrentDirectoryA(originalDirectory);
    DeleteFileA(fullPath);
}

SD1_TEST(ransack_path_bounds_keys_and_handles_malformed_lists)
{
    char fullPath[MAX_PATH];
    buildTempIni(fullPath, "ransack_bounds.ini");

    char longValue[600];
    memset(longValue, 'q', sizeof(longValue) - 1);
    longValue[sizeof(longValue) - 1] = 0;
    WritePrivateProfileStringA("Test", "long", longValue, fullPath);
    WritePrivateProfileStringA("Test", "localized", "a$b", fullPath);
    WritePrivateProfileStringA("Test", "multiline", "one\\ntwo", fullPath);
    WritePrivateProfileStringA("Test", "rect", "10,20,30,40", fullPath);
    WritePrivateProfileStringA("Test", "badrect", "not,a,rect", fullPath);
    WritePrivateProfileStringA("Test", "ints", "1,2,3,4,extra", fullPath);
    WritePrivateProfileStringA("Test", "badints", "x", fullPath);

    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    char directory[MAX_PATH];
    sprintf(directory, "%s\\", fullPath);
    char *slash = strrchr(fullPath, '\\');
    *slash = 0;
    SetCurrentDirectoryA(fullPath);
    char fileName[64];
    strcpy(fileName, slash + 1);

    char emptyDir[4] = "";
    char language[16] = "ENGLISH";
    RansackPath path(fileName, emptyDir, language);

    char keyOut[16];
    memset(keyOut, 'Z', sizeof(keyOut));
    path.ReadKey("Test", "long", keyOut, sizeof(keyOut));
    SD1_CHECK_INT((int)strlen(keyOut), 15);
    SD1_CHECK_INT(strchr(keyOut, 'q') != 0, 1);
    SD1_CHECK_INT((int)strlen(keyOut) < (int)sizeof(keyOut), 1);

    char localizedOut[32];
    path.ReadKey("Test", "localized", localizedOut, sizeof(localizedOut));
    SD1_CHECK_STR(localizedOut, "aENGLISHb");

    char into[32];
    memset(into, 'Z', sizeof(into));
    path.GetKeyInto("Test", "long", into, sizeof(into));
    SD1_CHECK_INT((int)strlen(into), 31);
    path.GetKeyInto("Test", "multiline", into, sizeof(into));
    SD1_CHECK_STR(into, "one\ntwo");

    int rectOut[4] = {-1, -1, -1, -1};
    path.GetRectKey("Test", "rect", rectOut, 1.0f, 1.0f);
    SD1_CHECK_INT(rectOut[0], 10);
    SD1_CHECK_INT(rectOut[1], 20);
    SD1_CHECK_INT(rectOut[2], 40);
    SD1_CHECK_INT(rectOut[3], 60);
    path.GetRectKey("Test", "badrect", rectOut, 1.0f, 1.0f);
    SD1_CHECK_INT(rectOut[0], 0);
    SD1_CHECK_INT(rectOut[1], 0);
    SD1_CHECK_INT(rectOut[2], 0);
    SD1_CHECK_INT(rectOut[3], 0);

    int intsOut[4] = {-1, -1, -1, -1};
    path.GetIntList("Test", "ints", intsOut, 0);
    SD1_CHECK_INT(intsOut[0], 1);
    SD1_CHECK_INT(intsOut[1], 2);
    SD1_CHECK_INT(intsOut[2], 4);
    SD1_CHECK_INT(intsOut[3], 6);
    path.GetIntList("Test", "badints", intsOut, 0);
    SD1_CHECK_INT(intsOut[0], 0);
    SD1_CHECK_INT(intsOut[1], 0);
    SD1_CHECK_INT(intsOut[2], 0);
    SD1_CHECK_INT(intsOut[3], 0);

    SetCurrentDirectoryA(originalDirectory);
    DeleteFileA(fullPath);
}

SD1_TEST(ransack_layout_positions_use_rect_center_when_tokens_missing)
{
    float oldScaleX = g_uiScaleX;
    float oldScaleY = g_uiScaleY;
    g_uiScaleX = 1.0f;
    g_uiScaleY = 1.0f;
    RECT rect = {0, 0, 200, 100};
    int x = -1;
    int y = -1;
    SD1_CHECK_INT(RansackLayoutPositions("plain", &rect, &x, &y), (int)&x);
    SD1_CHECK_INT(x, 100);
    SD1_CHECK_INT(y, 50);

    SD1_CHECK_INT(RansackLayoutPositions("xo:40,yo:20", &rect, &x, &y), (int)&x);
    SD1_CHECK_INT(x, -60);
    SD1_CHECK_INT(y, -30);

    SD1_CHECK_INT(RansackLayoutPositions("xo:,yo:", &rect, &x, &y), (int)&x);
    SD1_CHECK_INT(x, -100);
    SD1_CHECK_INT(y, -50);

    SD1_CHECK_INT(RansackLayoutPositions("yr:20", &rect, &x, &y), -80);
    SD1_CHECK_INT(x, 100);
    SD1_CHECK_INT(y, -80);
    g_uiScaleX = oldScaleX;
    g_uiScaleY = oldScaleY;
}

SD1_TEST(ransack_switch_screen_returns_deterministic_values)
{
    int oldActive = g_activeScreen;
    dword oldPending = g_screenSwitchPending;
    int oldRequested = g_requestedScreen;
    g_activeScreen = -1;
    g_screenSwitchPending = 0;
    g_requestedScreen = -1;
    SD1_CHECK_INT(RansackSwitchScreen(-1), 0);
    SD1_CHECK_INT(g_screenSwitchPending, 0);
    SD1_CHECK_INT(RansackSwitchScreen(5), 1);
    SD1_CHECK_INT(g_screenSwitchPending, 1);
    SD1_CHECK_INT(g_requestedScreen, 5);
    g_activeScreen = oldActive;
    g_screenSwitchPending = oldPending;
    g_requestedScreen = oldRequested;
}

SD1_TEST(ransack_window_button_notify_returns_success)
{
    FakeApi2D api2d;
    UI_DIALOG_WINDOW window;
    memset(window.m_slots, 0, sizeof(window.m_slots));
    memset(window.m_buttonOrder, 0, sizeof(window.m_buttonOrder));
    window.m_currentButton = 0;
    window.m_buttonCount = 0;
    window.m_screenSurface = 0;
    window.m_redraw = 0;
    CButton button(&api2d);
    memset(&button.m_rect, 0, sizeof(button.m_rect));
    button.m_state = 0;
    button.m_result = 0;
    button.m_id = 0;
    API2D *oldRenderer = g_renderer;
    g_renderer = &api2d;
    SD1_CHECK_INT(RansackWindowButtonNotify(&button, &window), 1);
    SD1_CHECK_INT(window.m_redraw, 1);
    g_renderer = oldRenderer;
}

SD1_TEST(ransack_draw_text_returns_zero_on_invalid_font)
{
    FONT *font = (FONT *)calloc(1, sizeof(FONT));
    SD1_CHECK(font != 0);
    if (!font)
        return;
    SD1_CHECK_INT(RansackDrawText(font, 0, 12, 0, 0, 0, 0, 0, 0, "text"), 0);
    free(font);
}

SD1_TEST(ransack_entity_lifetime_and_null_config_are_safe)
{
    RansackEntity *entity = (RansackEntity *)CreateEntity(0);
    SD1_CHECK(entity != 0);
    if (!entity)
        return;
    SD1_CHECK_INT(entity->m_viewId, (dword)-1);
    SD1_CHECK_INT(entity->Init(0), 0);
    delete entity;

    RansackTestVapi api;
    FakeApi2D api2d;
    FakeSoundApi sound;
    int dispatchToken = 0;
    api.api2d = &api2d;
    api.sound = &sound;
    api.dispatch = &dispatchToken;
    api.config = 0;
    RansackEntity *failedConfig = (RansackEntity *)CreateEntity(0);
    SD1_CHECK(failedConfig != 0);
    if (failedConfig)
    {
        SD1_CHECK_INT(failedConfig->Init(&api), 0);
        SD1_CHECK_INT(failedConfig->m_viewId, (dword)-1);
        delete failedConfig;
    }
}
