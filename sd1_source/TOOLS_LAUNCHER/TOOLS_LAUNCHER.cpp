#include <windows.h>
#include <string.h>
#include "TOOLS_LAUNCHER.h"
#include "message_cursor.h"

static char *g_items[] = {"Character editor",    "Dialog viewer", "Quest editor", "Item editor", "Ship editor",
                          "Action files editor", "Tactic",        "Game",         "Exit"};

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new TOOLS_LAUNCHER;
}

BOOL TOOLS_LAUNCHER::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_flags = 1;
    m_api->SetFrameFlags(2);
    unk_98 = -1;

    for (int screenIndex = 0; screenIndex < LAUNCHER_SCREEN_COUNT; ++screenIndex)
        m_screen[screenIndex].index = -2;

    ENGINE_CONFIG desc;
    desc.changeFlags = 0x10;
    desc.clearScreen = 1;
    m_api->ChangeMode(&desc, 0);

    m_api->LoadFont("fonts\\_font12h.tf", "fonts\\_font12.tff");
    m_api->LoadFont("fonts\\_font12.tf", "fonts\\_font12.tff");

    m_page = -1;
    BuildMenu();
    return 1;
}

long TOOLS_LAUNCHER::Execute(dword delta)
{

    switch (m_page)
    {
        case 0:
            m_handles[0] = Load("character_editor");
            return 0;
        case 1:
            m_handles[1] = Load("dialog_editor");
            return 0;
        case 2:
            m_handles[2] = Load("quest_editor");
            return 0;
        case 3:
            return 0;
        case 4:
            m_handles[4] = Load("tools_shipeditor");
            return 0;
        case 5:
            m_handles[5] = Load("action_editor");
            return 0;
        case 6:
            m_handles[6] = Load("tools_tactic");
            return 0;
        case 0xFF:
            BuildMenu();
            return 0;
    }

    return 0;
}

long TOOLS_LAUNCHER::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD msg = ((MESSAGE_CURSOR *)pData)->head;

    switch (msg.type)
    {
        case MSG_XWINDOWS_NOTIFY_ACTION:
            switch (((MESSAGE_CURSOR *)pData)->payload.word.firstWord)
            {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                    m_page = ((MESSAGE_CURSOR *)pData)->payload.word.firstWord;
                    return 0;

                case 7:
                {
                    ENGINE_CONFIG *currentDesc = (ENGINE_CONFIG *)m_api->GetGameConfig();

                    if (!currentDesc)
                        return 0;

                    ENGINE_CONFIG updatedDesc;
                    memcpy(&updatedDesc, currentDesc, sizeof(updatedDesc));
                    strcpy(updatedDesc.moduleName, "core");
                    m_api->ChangeMode(&updatedDesc, 1);
                    return 0;
                }

                case 8:
                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_EXIT, 2, 0, 0);
                    return 0;
            }
            return 0;

        case MSG_TOOLS_RETURN_TO_MENU:
            m_page = 0xFF;
            return 0;
    }

    return 0;
}

long TOOLS_LAUNCHER::Realize(dword, long)
{
    return 0;
}

long TOOLS_LAUNCHER::ProcessMessage(dword, dword, dword)
{
    return 0;
}

dword TOOLS_LAUNCHER::BuildMenu()
{
    if (m_screen[0].index >= 0)
        m_api->DestroyCore(m_screen[0].index);

    m_screen[0].index = m_api->CreateCore(0);

    if (m_screen[0].index < 0)
        return 0;

    VAPI *view = (VAPI *)m_api->GetCoreInterface(m_screen[0].index);
    m_screen[0].view = view;

    if (!view)
        return 0;

    long screenSize[2];
    RECT zeroRect;
    RECT_F controlRect;
    memset(&zeroRect, 0, sizeof(zeroRect));
    memset(&controlRect, 0, sizeof(controlRect));

    view->GetScreenSize(screenSize);

    ENGINE_CAMERA_RECORD viewBox;
    viewBox.m_flags = 1;
    viewBox.m_rect.left = zeroRect.left;
    viewBox.m_rect.top = zeroRect.top;
    viewBox.m_rect.right = screenSize[0];
    viewBox.m_rect.bottom = screenSize[1];
    view->AddCamera(&viewBox);

    controlRect.left = 0.4f;
    controlRect.right = 0.6f;
    controlRect.top = 0.35f;
    controlRect.bottom = 0.65f;
    m_menu = (void *)view->CreateEntityDefault("ws_vmenu", 0x200, 0);

    (VAPI_SEND_MESSAGE_OF(view))(view, MSG_XWINDOWS_SET_FLAGS, (dword)m_menu, -1, "l", 0x87);

    (VAPI_SEND_MESSAGE_OF(view))(view, MSG_XWINDOWS_SET_RECT, (dword)m_menu, -1, "s", sizeof(RECT_F), &controlRect);

    (VAPI_SEND_MESSAGE_OF(view))(view, MSG_XWINDOWS_SET_TEXT, (dword)m_menu, -1, "s", strlen("Tools Launcher") + 1,
                                 "Tools Launcher");

    (VAPI_SEND_MESSAGE_OF(view))(view, MSG_XWINDOWS_SET_NOTIFY_TARGET, (dword)m_menu, -1, "ll", 3, m_api);

    char **item = g_items;

    while ((long)item < (long)(g_items + 9))
    {
        (VAPI_SEND_MESSAGE_OF(view))(view, MSG_XWINDOWS_SET_STRING, (dword)m_menu, -1, "s", strlen(*item) + 1, *item);
        ++item;
    }

    view->SetFrameFlags(4);

    SetCursorPos((long)(screenSize[0] * controlRect.right), (long)(screenSize[1] * controlRect.top));

    screenSize[0] /= 2;
    screenSize[1] /= 2;
    m_api->SetupCursor(4, screenSize);
    m_api->SetupCursor(1, screenSize);

    m_page = -1;
    return 1;
}

void *TOOLS_LAUNCHER::Load(char *name)
{
    if (m_screen[0].index >= 0)
        m_api->DestroyCore(m_screen[0].index);

    m_screen[0].index = m_api->CreateCore(0);

    if (m_screen[0].index < 0)
        return reinterpret_cast<void *>(-1);

    VAPI *view = (VAPI *)m_api->GetCoreInterface(m_screen[0].index);
    m_screen[0].view = view;

    if (!view)
        return reinterpret_cast<void *>(-1);

    long screenSize[6];
    RECT zeroRect = {0};
    screenSize[4] = zeroRect.bottom;
    screenSize[5] = zeroRect.top;

    view->GetScreenSize(screenSize);

    ENGINE_CAMERA_RECORD viewBox;
    viewBox.m_flags = 1;
    viewBox.m_rect.left = zeroRect.top;
    viewBox.m_rect.top = zeroRect.right;
    viewBox.m_rect.bottom = screenSize[1];
    viewBox.m_rect.right = screenSize[0];
    view->AddCamera(&viewBox);

    void *handle = (void *)view->CreateEntityDefault(name, 0x200, 0);
    view->SetControlledEntity((dword)handle);
    view->SetFrameFlags(4);

    m_page = -1;
    return handle;
}
