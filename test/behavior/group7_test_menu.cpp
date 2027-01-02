#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MENU/MENU.h"
#include "MENU/MENU_menu.h"
#include "MENU/MENU_helpers.h"
#include "MENU/MENU_world.h"
#include "MENU/w_loadgame.h"
#include "MENU/w_savegame.h"
#include "fake_api.h"
#include "fake_api2d.h"
#include "idf_test_writer.h"

class FakeSoundApi : public SOUND_API
{
};

LOCALIZED_PATH::~LOCALIZED_PATH()
{
}

extern LOCALIZED_PATH *g_menuPath;
extern API2D *g_api2d;
extern WORLD_DATA *g_menuWorld;
extern PLAYER *g_gameObject;
extern VAPI_DISPATCH_OBJECT *g_vapiDispatch;
extern dword g_scrollUpNormal;
extern dword g_scrollDownNormal;
extern int g_pendingScreen;
extern float g_zeroFloat;
extern float g_oneFloat;
extern char g_monthNames[GAME_MONTH_TABLE_ROW_COUNT][GAME_MONTH_NAME_CAPACITY];

class MenuTestVapi : public FakeVapi
{
public:
    MenuTestVapi()
    {
        api2d = 0;
        sound = 0;
        dispatch = 0;
    }

    virtual long GetLayerId()
    {
        return 7;
    }

    virtual void *GetService(long, long type)
    {
        if (type == 1)
            return api2d;
        if (type == 3)
            return sound;
        return 0;
    }

    virtual void *GetCoreInterface(long)
    {
        return dispatch;
    }

    API2D *api2d;
    SOUND_API *sound;
    void *dispatch;
};

static char g_capturedRequest[512];

static long __cdecl captureSendMessage(void *, long, long, long, char *format, ...)
{
    va_list args;
    va_start(args, format);
    if (format && strcmp(format, "s") == 0)
    {
        int length = va_arg(args, int);
        const char *text = va_arg(args, const char *);
        if (text && length > 0)
        {
            int copyLength = length;
            if (copyLength >= (int)sizeof(g_capturedRequest))
                copyLength = (int)sizeof(g_capturedRequest) - 1;
            memcpy(g_capturedRequest, text, (size_t)copyLength);
            g_capturedRequest[copyLength] = 0;
        }
    }
    va_end(args);
    return -1;
}

static void setupCaptureDispatch(VAPI_DISPATCH_TABLE &table, VAPI_DISPATCH_OBJECT &dispatch)
{
    memset(&table, 0, sizeof(table));
    table.Send_Message = captureSendMessage;
    dispatch.table = &table;
    g_vapiDispatch = &dispatch;
}

static void createMenuTempDirectory(char *path, const char *name)
{
    char base[MAX_PATH];
    GetTempPathA(sizeof(base), base);
    sprintf(path, "%sgroup7_menu_%s_%lu", base, name, (unsigned long)GetCurrentProcessId());
    CreateDirectoryA(path, 0);
    char saves[MAX_PATH];
    sprintf(saves, "%s\\RESOURCE", path);
    CreateDirectoryA(saves, 0);
    sprintf(saves, "%s\\RESOURCE\\SAVES", path);
    CreateDirectoryA(saves, 0);
}

static void removeMenuTempDirectory(const char *path)
{
    char pattern[MAX_PATH];
    sprintf(pattern, "%s\\RESOURCE\\SAVES\\*", path);
    WIN32_FIND_DATAA data;
    HANDLE find = FindFirstFileA(pattern, &data);
    if (find != INVALID_HANDLE_VALUE)
    {
        do
        {
            if (strcmp(data.cFileName, ".") != 0 && strcmp(data.cFileName, "..") != 0)
            {
                char filePath[MAX_PATH];
                sprintf(filePath, "%s\\RESOURCE\\SAVES\\%s", path, data.cFileName);
                DeleteFileA(filePath);
            }
        } while (FindNextFileA(find, &data));
        FindClose(find);
    }
    char child[MAX_PATH];
    sprintf(child, "%s\\RESOURCE\\SAVES", path);
    RemoveDirectoryA(child);
    sprintf(child, "%s\\RESOURCE", path);
    RemoveDirectoryA(child);
    RemoveDirectoryA(path);
}

static void writeMenuTempFile(const char *cwd, const char *name, const void *data, int size)
{
    char fullPath[MAX_PATH];
    sprintf(fullPath, "%s\\RESOURCE\\SAVES\\%s", cwd, name);
    HANDLE file = CreateFileA(fullPath, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    SD1_CHECK(file != INVALID_HANDLE_VALUE);
    if (file == INVALID_HANDLE_VALUE)
        return;
    DWORD written = 0;
    if (size > 0)
        WriteFile(file, data, (DWORD)size, &written, 0);
    CloseHandle(file);
}

SD1_TEST(menu_parse_layout_position_uses_rect_center_when_tokens_missing)
{
    float oldScaleX = g_uiScaleX;
    float oldScaleY = g_uiScaleY;
    g_uiScaleX = 1.0f;
    g_uiScaleY = 1.0f;
    RECT rect = {0, 0, 200, 100};
    int x = -1;
    int y = -1;
    SD1_CHECK_INT(ParseLayoutPosition("plain", &rect, &x, &y), (int)&x);
    SD1_CHECK_INT(x, 100);
    SD1_CHECK_INT(y, 50);
    SD1_CHECK_INT(ParseLayoutPosition("xo:40,yo:20", &rect, &x, &y), (int)&x);
    SD1_CHECK_INT(x, -60);
    SD1_CHECK_INT(y, -30);
    SD1_CHECK_INT(ParseLayoutPosition("xo:,yo:", &rect, &x, &y), (int)&x);
    SD1_CHECK_INT(x, -100);
    SD1_CHECK_INT(y, -50);
    SD1_CHECK_INT(ParseLayoutPosition("yr:20", &rect, &x, &y), -80);
    SD1_CHECK_INT(x, 100);
    SD1_CHECK_INT(y, -80);
    g_uiScaleX = oldScaleX;
    g_uiScaleY = oldScaleY;
}

SD1_TEST(menu_request_screen_switch_returns_deterministic_values)
{
    int oldCurrent = g_currentScreen;
    dword oldPending = g_screenSwitchPending;
    int oldPendingScreen = g_pendingScreen;
    g_currentScreen = -1;
    g_screenSwitchPending = 0;
    SD1_CHECK_INT(RequestScreenSwitch(-1), 0);
    SD1_CHECK_INT(g_screenSwitchPending, 0);
    SD1_CHECK_INT(RequestScreenSwitch(3), 1);
    SD1_CHECK_INT(g_screenSwitchPending, 1);
    SD1_CHECK_INT(g_pendingScreen, 3);
    g_currentScreen = oldCurrent;
    g_screenSwitchPending = oldPending;
    g_pendingScreen = oldPendingScreen;
}

SD1_TEST(menu_draw_text_returns_zero_for_invalid_font)
{
    FONT *font = (FONT *)calloc(1, sizeof(FONT));
    SD1_CHECK(font != 0);
    if (!font)
        return;
    SD1_CHECK_INT(MenuDrawText(font, 0, 12, 0, 0, 0, 0, 0, 0, "text"), 0);
    free(font);
}

SD1_TEST(menu_load_game_refresh_files_returns_zero_without_saves)
{
    char tempDirectory[MAX_PATH];
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    createMenuTempDirectory(tempDirectory, "empty");
    SetCurrentDirectoryA(tempDirectory);

    LoadGameWindow window;
    window.m_count = 0;
    SD1_CHECK_INT(window.RefreshFiles(), 0);

    SetCurrentDirectoryA(originalDirectory);
    removeMenuTempDirectory(tempDirectory);
}

SD1_TEST(menu_create_layout_edit_box_ignores_extra_numbers)
{
    char fullPath[MAX_PATH];
    char base[MAX_PATH];
    GetTempPathA(sizeof(base), base);
    sprintf(fullPath, "%sgroup7_menu_%lu.ini", base, (unsigned long)GetCurrentProcessId());
    DeleteFileA(fullPath);
    WritePrivateProfileStringA("Test", "box", "-1,100,200,300,9,9,9,9", fullPath);

    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    char *slash = strrchr(fullPath, '\\');
    *slash = 0;
    SetCurrentDirectoryA(fullPath);
    char fileName[64];
    strcpy(fileName, slash + 1);

    char emptyDir[4] = "";
    LOCALIZED_PATH path(fileName, emptyDir, "ENGLISH");
    LOCALIZED_PATH *oldPath = g_menuPath;
    API2D *oldApi = g_api2d;
    dword oldUp = g_scrollUpNormal;
    dword oldDown = g_scrollDownNormal;
    float oldScaleX = g_uiScaleX;
    float oldScaleY = g_uiScaleY;
    g_menuPath = &path;
    FakeApi2D api2d;
    api2d.surfaces[1].rect.left = 0;
    api2d.surfaces[1].rect.top = 0;
    api2d.surfaces[1].rect.right = 20;
    api2d.surfaces[1].rect.bottom = 10;
    api2d.surfaces[2].rect.left = 0;
    api2d.surfaces[2].rect.top = 0;
    api2d.surfaces[2].rect.right = 20;
    api2d.surfaces[2].rect.bottom = 10;
    g_api2d = &api2d;
    g_scrollUpNormal = 1;
    g_scrollDownNormal = 2;
    g_uiScaleX = 1.0f;
    g_uiScaleY = 1.0f;

    MenuTestVapi vapi;
    FakeSoundApi sound;
    int dispatch = 0;
    vapi.api2d = &api2d;
    vapi.sound = &sound;
    vapi.dispatch = &dispatch;
    UI_2D menu2d(&vapi, 0);
    UI_EDITBOX_LAYOUT layout;
    memset(&layout, 0, sizeof(layout));
    int edit = CreateLayoutEditBox("Test", "box", 0, &menu2d, 0, &layout, 0, 0);
    SD1_CHECK(edit != 0);
    SD1_CHECK_INT(layout.xPos, 79);
    SD1_CHECK_INT(layout.yPos, 200);
    SD1_CHECK_INT(layout.top, 211);
    SD1_CHECK_INT(layout.bottom, 289);
    SD1_CHECK_INT(layout.height, 78);

    g_uiScaleX = oldScaleX;
    g_uiScaleY = oldScaleY;
    g_scrollUpNormal = oldUp;
    g_scrollDownNormal = oldDown;
    g_api2d = oldApi;
    g_menuPath = oldPath;
    SetCurrentDirectoryA(originalDirectory);
    DeleteFileA(fullPath);
}

SD1_TEST(menu_load_game_input_uses_save_name_as_literal_text)
{
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    createMenuTempDirectory(originalDirectory, "literal");
    SetCurrentDirectoryA(originalDirectory);

    VAPI_DISPATCH_TABLE table;
    VAPI_DISPATCH_OBJECT dispatch;
    setupCaptureDispatch(table, dispatch);
    VAPI_DISPATCH_OBJECT *oldDispatch = g_vapiDispatch;
    FakeApi2D api2d;
    MenuTestVapi vapi;
    FakeSoundApi sound;
    int dispatchToken = 0;
    vapi.api2d = &api2d;
    vapi.sound = &sound;
    vapi.dispatch = &dispatchToken;
    LoadGameWindow window;
    window.m_ui2d = new UI_2D(&vapi, 0);
    window.m_count = 1;
    window.m_selected = 0;
    strcpy(window.m_saveFiles[0].name, "100%%save");
    g_capturedRequest[0] = 0;
    int oldCurrent = g_currentScreen;
    g_currentScreen = -1;
    SD1_CHECK_INT(window.Input(WM_KEYDOWN, VK_RETURN, 0), 1);
    SD1_CHECK_STR(g_capturedRequest, "100%%save.sav");
    delete window.m_ui2d;
    window.m_ui2d = 0;
    g_currentScreen = oldCurrent;
    g_vapiDispatch = oldDispatch;
    SetCurrentDirectoryA(originalDirectory);
    removeMenuTempDirectory(originalDirectory);
}

SD1_TEST(menu_save_game_refresh_fills_last_write_and_terminates_description)
{
    char tempDirectory[MAX_PATH];
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    createMenuTempDirectory(tempDirectory, "files");
    SetCurrentDirectoryA(tempDirectory);

    char longDescription[300];
    memset(longDescription, 'A', sizeof(longDescription));
    writeMenuTempFile(tempDirectory, "alpha.sav", 0, 0);
    writeMenuTempFile(tempDirectory, "beta.sav", 0, 0);
    writeMenuTempFile(tempDirectory, "alpha.txt", longDescription, sizeof(longDescription));
    FILETIME oldTime;
    oldTime.dwLowDateTime = 1000;
    oldTime.dwHighDateTime = 1000;
    FILETIME newTime;
    newTime.dwLowDateTime = 2000;
    newTime.dwHighDateTime = 2000;
    char alphaPath[MAX_PATH];
    sprintf(alphaPath, "%s\\RESOURCE\\SAVES\\alpha.sav", tempDirectory);
    HANDLE alpha = CreateFileA(alphaPath, GENERIC_WRITE, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    SetFileTime(alpha, 0, 0, &oldTime);
    CloseHandle(alpha);
    char betaPath[MAX_PATH];
    sprintf(betaPath, "%s\\RESOURCE\\SAVES\\beta.sav", tempDirectory);
    HANDLE beta = CreateFileA(betaPath, GENERIC_WRITE, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    SetFileTime(beta, 0, 0, &newTime);
    CloseHandle(beta);

    FakeApi2D api2d;
    VAPI_DISPATCH_TABLE table;
    VAPI_DISPATCH_OBJECT dispatch;
    setupCaptureDispatch(table, dispatch);
    VAPI_DISPATCH_OBJECT *oldDispatch = g_vapiDispatch;
    API2D *oldApi = g_api2d;
    API2D *oldHelper = g_helperApi2d;
    PLAYER *oldGameObject = g_gameObject;
    WORLD_DATA *oldWorld = g_menuWorld;
    int oldCurrent = g_currentScreen;
    g_api2d = &api2d;
    g_helperApi2d = &api2d;
    g_gameObject = (PLAYER *)calloc(1, sizeof(PLAYER));
    g_menuWorld = 0;
    g_currentScreen = -1;
    SaveGameWindow window;
    window.m_count = 0;
    window.m_columns = 1;
    window.m_rows = 1;
    CScrollBar scroll;
    RECT scrollRect = {0, 0, 100, 100};
    scroll.Setup(0, &scrollRect, 1, 0, 0);
    window.m_scrollBox = &scroll;
    window.RefreshFileList();
    SD1_CHECK_INT(window.m_count, 3);
    SD1_CHECK_INT(window.m_files[0].lastWrite.dwLowDateTime, oldTime.dwLowDateTime);
    SD1_CHECK_INT(window.m_files[1].lastWrite.dwLowDateTime, newTime.dwLowDateTime);
    SD1_CHECK_INT((int)strlen(window.m_files[0].description), 255);
    SD1_CHECK_INT(window.m_files[0].description[255], 0);
    window.m_count = 0;
    window.m_selected = 0;

    g_currentScreen = oldCurrent;
    g_menuWorld = oldWorld;
    free(g_gameObject);
    g_gameObject = oldGameObject;
    g_helperApi2d = oldHelper;
    g_api2d = oldApi;
    g_vapiDispatch = oldDispatch;
    SetCurrentDirectoryA(originalDirectory);
    removeMenuTempDirectory(tempDirectory);
}

SD1_TEST(menu_save_game_refresh_reserves_slot_for_new_save_at_capacity)
{
    char tempDirectory[MAX_PATH];
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    createMenuTempDirectory(tempDirectory, "full");
    SetCurrentDirectoryA(tempDirectory);
    char fileName[64];
    for (int i = 0; i < MENU_SAVE_FILE_CAPACITY + 4; ++i)
    {
        sprintf(fileName, "save%03d.sav", i);
        writeMenuTempFile(tempDirectory, fileName, 0, 0);
    }

    FakeApi2D api2d;
    VAPI_DISPATCH_TABLE table;
    VAPI_DISPATCH_OBJECT dispatch;
    setupCaptureDispatch(table, dispatch);
    VAPI_DISPATCH_OBJECT *oldDispatch = g_vapiDispatch;
    API2D *oldApi = g_api2d;
    API2D *oldHelper = g_helperApi2d;
    PLAYER *oldGameObject = g_gameObject;
    WORLD_DATA *oldWorld = g_menuWorld;
    g_api2d = &api2d;
    g_helperApi2d = &api2d;
    g_gameObject = (PLAYER *)calloc(1, sizeof(PLAYER));
    g_menuWorld = 0;
    SaveGameWindow window;
    window.m_count = 0;
    window.m_columns = 1;
    window.m_rows = 1;
    CScrollBar scroll;
    RECT scrollRect = {0, 0, 100, 100};
    scroll.Setup(0, &scrollRect, 1, 0, 0);
    window.m_scrollBox = &scroll;
    window.RefreshFileList();
    SD1_CHECK_INT(window.m_count, MENU_SAVE_FILE_CAPACITY);
    SD1_CHECK_INT(window.m_selected, MENU_SAVE_FILE_CAPACITY - 1);
    SD1_CHECK(strncmp(window.m_files[window.m_selected].description, "Open sea", 8) == 0);
    window.m_count = 0;
    window.m_selected = 0;

    g_menuWorld = oldWorld;
    free(g_gameObject);
    g_gameObject = oldGameObject;
    g_helperApi2d = oldHelper;
    g_api2d = oldApi;
    g_vapiDispatch = oldDispatch;
    SetCurrentDirectoryA(originalDirectory);
    removeMenuTempDirectory(tempDirectory);
}

SD1_TEST(menu_world_loaders_close_idf_at_capacity)
{
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    char testDirectory[MAX_PATH];
    char basePath[MAX_PATH];
    GetTempPathA(sizeof(basePath), basePath);
    sprintf(testDirectory, "%sgroup7_menu_world_capacity_%lu", basePath, (unsigned long)GetCurrentProcessId());
    CreateDirectoryA(testDirectory, 0);
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));
    CreateDirectoryA("RESOURCE", 0);
    CreateDirectoryA("RESOURCE\\WORLDS", 0);

    static Sd1IdfRecord nations[WORLD_NATION_CAPACITY + 1];
    memset(nations, 0, sizeof(nations));
    for (int nationIndex = 0; nationIndex < (int)(WORLD_NATION_CAPACITY + 1); ++nationIndex)
    {
        nations[nationIndex].fieldCount = 1;
        nations[nationIndex].names[0] = "name";
        nations[nationIndex].values[0] = "Eng";
    }
    Sd1IdfRecord cannons[1];
    memset(cannons, 0, sizeof(cannons));
    cannons[0].fieldCount = 1;
    cannons[0].names[0] = "name";
    cannons[0].values[0] = "Gun";
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\cannons.idf", cannons, 1), 1);

    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\nations.idf", nations, WORLD_NATION_CAPACITY), 1);
    WORLD_DATA *data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadNations(), WORLD_NATION_CAPACITY);
    SD1_CHECK_INT(data->m_nationCount, WORLD_NATION_CAPACITY);
    SD1_CHECK(data->m_idf.m_hFile == 0);
    SD1_CHECK_INT(data->LoadCannons(), 1);
    SD1_CHECK_INT(data->m_cannonCount, 1);
    SD1_CHECK(data->m_idf.m_hFile == 0);
    delete data;

    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\nations.idf", nations, WORLD_NATION_CAPACITY + 1), 1);
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadNations(), WORLD_NATION_CAPACITY);
    SD1_CHECK_INT(data->m_nationCount, WORLD_NATION_CAPACITY);
    SD1_CHECK(data->m_idf.m_hFile == 0);
    delete data;

    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\menu_idf.idf", nations, 1), 1);
    IDF idf;
    SD1_CHECK_INT(idf.Open("RESOURCE\\WORLDS\\menu_idf.idf"), 1);
    SD1_CHECK(idf.m_hFile != 0 && idf.m_hFile != INVALID_HANDLE_VALUE);
    SD1_CHECK_INT(idf.Open("RESOURCE\\WORLDS\\menu_idf.idf"), 1);
    SD1_CHECK(idf.m_hFile != 0 && idf.m_hFile != INVALID_HANDLE_VALUE);
    idf.Close();
    SD1_CHECK(idf.m_hFile == 0);
    idf.Close();
    SD1_CHECK(idf.m_hFile == 0);

    typedef BOOL(__stdcall * GetProcessHandleCountFn)(HANDLE, PDWORD);
    GetProcessHandleCountFn getHandleCount =
        (GetProcessHandleCountFn)GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetProcessHandleCount");
    DWORD before = 0;
    if (getHandleCount)
        getHandleCount(GetCurrentProcess(), &before);
    for (int openIndex = 0; openIndex < 20; ++openIndex)
        SD1_CHECK_INT(idf.Open("RESOURCE\\WORLDS\\menu_idf.idf"), 1);
    DWORD after = 0;
    if (getHandleCount)
        getHandleCount(GetCurrentProcess(), &after);
    if (getHandleCount)
        SD1_CHECK((int)(after - before) < 5);
    idf.Close();

    DeleteFileA("RESOURCE\\WORLDS\\nations.idf");
    DeleteFileA("RESOURCE\\WORLDS\\cannons.idf");
    DeleteFileA("RESOURCE\\WORLDS\\menu_idf.idf");
    SetCurrentDirectoryA(originalDirectory);
    char childPath[MAX_PATH];
    sprintf(childPath, "%s\\RESOURCE\\WORLDS", testDirectory);
    RemoveDirectoryA(childPath);
    sprintf(childPath, "%s\\RESOURCE", testDirectory);
    RemoveDirectoryA(childPath);
    RemoveDirectoryA(testDirectory);
}
