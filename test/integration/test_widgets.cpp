#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "fake_api.h"
#include "entity.h"
#include "message_cursor.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "WS_PROGRESS/WS_PROGRESS.h"
#include "WS_SLIDER/WS_SLIDER.h"
#include "WS_HMENU/WS_HMENU.h"
#include "WS_VCHECK/WS_VCHECK.h"
#include "WS_VRADIO/WS_VRADIO.h"

#define SD1_CHILD_HANDLE 100

class TestService : public FakeService
{
public:
    long LoadTextureResource(dword fileName);
    void SetRenderState(dword state, dword value);
    long GetRenderState(dword state, dword outValue);
    void DrawProjectedTriangles(dword verts, dword textureId);
};

static TestService g_service;

class TestVapi : public FakeVapi
{
public:
    void *GetFont(dword index);
    long LoadFont(const char *name, const char *fileName);
    long MeasureText(long fontIndex, const char *text);
    void DrawFontText(dword fontIndex, RECT_F *rect, const char *text, dword flags);
    void SetFontClipRect(RECT_F rect, dword flag);
    void GetScreenSize(void *screenSize);
    long CreateEntityDefault(const char *name, long type, long initArg);
    long GetLayerId();
    void *GetService(long coreHandle, long interfaceType);
    long SetWatcher(long add, long handle, long limit);
    dword __cdecl Send_Command(long message, long destination, long source, char *fmt, ...);
    long __cdecl Send_Message(long message, long destination, long source, char *fmt, ...);
};

static TestVapi g_api;
static ENGINE_FONT_DATA g_font;

static int g_failures = 0;
static int g_checks = 0;

static void check(int condition, const char *message)
{
    ++g_checks;
    if (!condition)
    {
        ++g_failures;
        printf("FAIL: %s\n", message);
    }
}

long TestService::LoadTextureResource(dword fileName)
{
    return 1000;
}

void TestService::SetRenderState(dword state, dword value)
{
}

long TestService::GetRenderState(dword state, dword outValue)
{
    if (outValue)
        *reinterpret_cast<dword *>(outValue) = 0;
    return 0;
}

void TestService::DrawProjectedTriangles(dword verts, dword textureId)
{
}

void *TestVapi::GetFont(dword index)
{
    return &g_font;
}

long TestVapi::LoadFont(const char *name, const char *fileName)
{
    return 1;
}

long TestVapi::MeasureText(long fontIndex, const char *text)
{
    return text ? (long)strlen(text) * 7 : 0;
}

void TestVapi::DrawFontText(dword fontIndex, RECT_F *rect, const char *text, dword flags)
{
}

void TestVapi::SetFontClipRect(RECT_F rect, dword flag)
{
}

void TestVapi::GetScreenSize(void *screenSize)
{
    long *size = reinterpret_cast<long *>(screenSize);
    size[0] = 1024;
    size[1] = 768;
}

long TestVapi::CreateEntityDefault(const char *name, long type, long initArg)
{
    return SD1_CHILD_HANDLE;
}

long TestVapi::GetLayerId()
{
    return 5;
}

void *TestVapi::GetService(long coreHandle, long interfaceType)
{
    if (interfaceType == 2)
        return &g_service;
    return 0;
}

long TestVapi::SetWatcher(long add, long handle, long limit)
{
    return 1;
}

dword __cdecl TestVapi::Send_Command(long message, long destination, long source, char *fmt, ...)
{
    return 0;
}

static long g_lastMessage;
static long g_lastLength;
static char g_lastText[1024];
static int g_sendCount;

long __cdecl TestVapi::Send_Message(long message, long destination, long source, char *fmt, ...)
{
    ++g_sendCount;
    if (message == MSG_XWINDOWS_SET_TEXT)
    {
        g_lastMessage = message;
        g_lastLength = 0;
        g_lastText[0] = 0;
    }
    if (message == MSG_XWINDOWS_SET_TEXT && fmt && strcmp(fmt, "s") == 0)
    {
        va_list args;
        va_start(args, fmt);
        long length = va_arg(args, long);
        const char *text = va_arg(args, const char *);
        g_lastLength = length;
        if (text)
        {
            size_t copyLength = length > 0 ? (size_t)length : 0;
            if (copyLength >= sizeof(g_lastText))
                copyLength = sizeof(g_lastText) - 1;
            memcpy(g_lastText, text, copyLength);
            g_lastText[copyLength] = 0;
        }
        va_end(args);
    }
    return 1;
}

typedef Entity *(__cdecl *CreateEntityFn)(char *name);

static Entity *createWidget(const char *moduleName)
{
    char path[MAX_PATH];
    sprintf(path, "sd1_source\\BUILD\\game\\MODULES\\%s.dll", moduleName);
    HMODULE module = LoadLibraryA(path);
    if (!module)
    {
        printf("FAIL: cannot load %s (error %lu)\n", path, (unsigned long)GetLastError());
        ++g_failures;
        return 0;
    }
    CreateEntityFn create = reinterpret_cast<CreateEntityFn>(GetProcAddress(module, "?CreateEntity@@YAPAVEntity@@PAD@Z"));
    if (!create)
    {
        printf("FAIL: missing CreateEntity export in %s\n", path);
        ++g_failures;
        return 0;
    }
    Entity *entity = create("test");
    if (!entity)
    {
        printf("FAIL: CreateEntity returned null for %s\n", moduleName);
        ++g_failures;
        return 0;
    }
    if (!entity->Init(&g_api))
    {
        printf("FAIL: Init failed for %s\n", moduleName);
        ++g_failures;
        return 0;
    }
    return entity;
}

static unsigned char g_message[2048];

static void buildStringMessage(dword type, const char *text, long length, int copyBytes)
{
    memset(g_message, 0, sizeof(g_message));
    MESSAGE_CURSOR *cursor = reinterpret_cast<MESSAGE_CURSOR *>(g_message);
    cursor->head.type = type;
    dword *payload = &cursor->payload.word.firstWord;
    payload[0] = (dword)length;
    if (copyBytes > 0 && text)
        memcpy(&payload[1], text, (size_t)copyBytes);
}

static void sendMessage(Entity *entity, dword type, const char *text, long length, int copyBytes)
{
    buildStringMessage(type, text, length, copyBytes);
    g_sendCount = 0;
    g_lastMessage = 0;
    g_lastLength = 0;
    g_lastText[0] = 0;
    entity->ProcessMessage((LPBYTE)g_message);
}

static void checkForwardedText(const char *label, const char *expected, long expectedLength)
{
    if (g_sendCount == 0)
    {
        printf("FAIL: %s did not call Send_Message\n", label);
        ++g_failures;
        ++g_checks;
        return;
    }
    check(g_lastMessage == MSG_XWINDOWS_SET_TEXT, label);
    check(g_lastLength == expectedLength + 1, label);
    check(strcmp(g_lastText, expected) == 0, label);
}

static void testSetTextModule(const char *moduleName, int capacity)
{
    Entity *entity = createWidget(moduleName);
    if (!entity)
        return;

    char longText[320];
    memset(longText, 'A', 300);
    longText[300] = 0;
    int maxLength = capacity - 1;

    char maxText[300];
    memset(maxText, 'B', maxLength);
    maxText[maxLength] = 0;

    sendMessage(entity, MSG_XWINDOWS_SET_TEXT, "abc", 3, 3);
    checkForwardedText(moduleName, "abc", 3);

    sendMessage(entity, MSG_XWINDOWS_SET_TEXT, "abc\0def", 6, 7);
    checkForwardedText(moduleName, "abc", 3);

    sendMessage(entity, MSG_XWINDOWS_SET_TEXT, maxText, maxLength, maxLength);
    checkForwardedText(moduleName, maxText, maxLength);

    sendMessage(entity, MSG_XWINDOWS_SET_TEXT, longText, capacity, capacity);
    check(g_lastLength == maxLength + 1, moduleName);
    check(strlen(g_lastText) == (size_t)maxLength, moduleName);
    check(g_lastText[0] == 'A' && g_lastText[maxLength - 1] == 'A', moduleName);

    sendMessage(entity, MSG_XWINDOWS_SET_TEXT, longText, 300, 300);
    check(g_lastLength == maxLength + 1, moduleName);
    check(strlen(g_lastText) == (size_t)maxLength, moduleName);

    sendMessage(entity, MSG_XWINDOWS_SET_TEXT, "xyz", -1, 3);
    checkForwardedText(moduleName, "", 0);
}

static void testSetStringSelectionModules()
{
    char longText[320];
    memset(longText, 'C', 300);
    longText[300] = 0;

    {
        Entity *entity = createWidget("WS_HMENU");
        if (!entity)
            return;
        WS_HMENU *menu = reinterpret_cast<WS_HMENU *>(entity);
        sendMessage(entity, MSG_XWINDOWS_SET_STRING, "hello", 5, 5);
        check(menu->m_count == 1, "hmenu count");
        check(strcmp(menu->m_rows[0].text, "hello") == 0, "hmenu row text");
        sendMessage(entity, MSG_XWINDOWS_SET_STRING, "xyz", -1, 3);
        check(menu->m_count == 2, "hmenu negative count");
        check(menu->m_rows[1].text[0] == 0, "hmenu negative text");
        sendMessage(entity, MSG_XWINDOWS_SET_STRING, longText, 300, 300);
        check(menu->m_count == 3, "hmenu long count");
        check(strlen(menu->m_rows[2].text) == WS_HMENU_ROW_TEXT_CAPACITY - 1, "hmenu long text");
        check(menu->m_rows[2].text[WS_HMENU_ROW_TEXT_CAPACITY - 1] == 0, "hmenu terminator");
    }

    for (int moduleIndex = 0; moduleIndex < 2; ++moduleIndex)
    {
        const char *moduleName = moduleIndex == 0 ? "WS_VCHECK" : "WS_VRADIO";
        Entity *entity = createWidget(moduleName);
        if (!entity)
            return;
        long *count = 0;
        byte (*data)[WS_SELECTION_TEXT_CAPACITY] = 0;
        if (moduleIndex == 0)
        {
            WS_VCHECK *widget = reinterpret_cast<WS_VCHECK *>(entity);
            count = &widget->m_count;
            data = widget->m_data;
        }
        else
        {
            WS_VRADIO *widget = reinterpret_cast<WS_VRADIO *>(entity);
            count = &widget->m_count;
            data = widget->m_data;
        }
        sendMessage(entity, MSG_XWINDOWS_SET_STRING, "hello", 5, 5);
        check(*count == 1, moduleName);
        check(strcmp((char *)data[0], "hello") == 0, moduleName);
        sendMessage(entity, MSG_XWINDOWS_SET_STRING, "xyz", -1, 3);
        check(*count == 2, moduleName);
        check(data[1][0] == 0, moduleName);
        sendMessage(entity, MSG_XWINDOWS_SET_STRING, longText, 300, 300);
        check(*count == 3, moduleName);
        check(strlen((char *)data[2]) == WS_SELECTION_TEXT_CAPACITY - 1, moduleName);
        check(data[2][WS_SELECTION_TEXT_CAPACITY - 1] == 0, moduleName);
    }
}

int main()
{
    memset(&g_font, 0, sizeof(g_font));
    g_font.m_fontHeight = 14;

    testSetTextModule("WS_PROGRESS", WS_PROGRESS_TEXT_CAPACITY);
    testSetTextModule("WS_SLIDER", WS_SLIDER_TEXT_CAPACITY);
    testSetTextModule("WS_HMENU", UI_WIDGET_TEXT_CAPACITY);
    testSetTextModule("WS_VCHECK", UI_WIDGET_TEXT_CAPACITY);
    testSetTextModule("WS_VRADIO", UI_WIDGET_TEXT_CAPACITY);
    testSetStringSelectionModules();

    printf("%d checks, %d failures\n", g_checks, g_failures);
    return g_failures == 0 ? 0 : 1;
}
