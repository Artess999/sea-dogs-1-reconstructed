#include <windows.h>
#include <string.h>
#include "TOOLS_LAUNCHER.h"

// vapi slot 0xB8 takes the interface pointer as its first stack argument and a
// printf-style format ("l", "s", "ll", ...); it is reached through the
// interface's own table, not as a thiscall member.
typedef dword (__cdecl * API_EVENT)(void * api, dword cmd, dword target,
                                    dword id, char * fmt, ...);

#define API_EVENT_OF(iface) (((API_EVENT *)*(void **)(iface))[0xB8 / 4])

// The nine menu rows, in the order BuildMenu adds them. The loop walks the
// array by pointer, so the reference compares against the address just past
// the ninth entry.
static char * g_items[] =
{
    "Character editor",
    "Dialog viewer",
    "Quest editor",
    "Item editor",
    "Ship editor",
    "Action files editor",
    "Tactic",
    "Game",
    "Exit"
};

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new TOOLS_LAUNCHER;
}

dword TOOLS_LAUNCHER::Init(void * api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_0C = 1;
    m_api->v30(2);
    m_98 = -1;

    for (int i = 0; i < 2; ++i)
        m_screen[i].index = -2;

    LAUNCHER_DESC desc;
    desc.mode = 0x10;
    desc.flag = 1;
    m_api->v32(&desc, 0);

    m_api->v16("fonts\\_font12h.tf", "fonts\\_font12.tff");
    m_api->v16("fonts\\_font12.tf", "fonts\\_font12.tff");

    m_page = -1;
    BuildMenu();
    return 1;
}

// The row picked in the menu is loaded on the next frame; Load clears m_page,
// so each selection runs once. Row 0xFF means "rebuild the menu".
dword TOOLS_LAUNCHER::Realize(dword delta)
{
    (void)delta;

    switch (m_page)
    {
    case 0:
        m_handle[0] = Load("character_editor");
        return 0;
    case 1:
        m_handle[1] = Load("dialog_editor");
        return 0;
    case 2:
        m_handle[4] = Load("quest_editor");
        return 0;
    case 4:
        m_handle[0] = Load("tools_shipeditor");
        return 0;
    case 5:
        m_handle[2] = Load("action_editor");
        return 0;
    case 6:
        m_handle[3] = Load("tools_tactic");
        return 0;
    case 0xFF:
        BuildMenu();
        return 0;
    }

    return 0;
}

dword TOOLS_LAUNCHER::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD msg = message->head;

    switch (msg.type)
    {
    case 0x38D:
        switch (message->reserved)
        {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            m_page = message->reserved;
            return 0;

        case 7:
        {
            LAUNCHER_DESC * current = (LAUNCHER_DESC *)m_api->v31();

            if (!current)
                return 0;

            LAUNCHER_DESC desc;
            memcpy(&desc, current, sizeof(desc));
            strcpy(desc.name, "core");
            m_api->v32(&desc, 1);
            return 0;
        }

        case 8:
            (API_EVENT_OF(m_api))(m_api, 0x0B, 2, 0, 0);
            return 0;
        }
        return 0;

    case 0x391:
        m_page = 0xFF;
        return 0;
    }

    return 0;
}

dword TOOLS_LAUNCHER::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 0;
}

dword TOOLS_LAUNCHER::f5(dword a, dword b, dword c)
{
    (void)a;
    (void)b;
    (void)c;
    return 0;
}

// Opens a view, creates a ws_vmenu control inside it and feeds it the title,
// the clip box, the event target and the nine rows. The control's own area is
// 0.4..0.6 of the screen width and 0.35..0.65 of its height; the pointer goes
// to the box's top right corner, and the screen size is halved and pushed to
// the interface twice (slots 4 and 1).
//
// The reference frame (0x8C) carries three locals besides the size pair and
// the view box: a 16-byte rect whose first half the box-fill zeroes and whose
// second half is dead (0x10001404..0x1000141A), and a second dead 16-byte
// rect (0x1000140E/0x10001416) that the module never reads. Both are volatile
// so the compiler keeps the two reference stores instead of folding them away;
// the box's left/top come from a memset in the reference, not from the
// constant pool (a plain `= 0` moves the zero iota into the prologue and
// changes every stack offset of the body).
dword TOOLS_LAUNCHER::BuildMenu()
{
    if ((long)m_screen[0].index >= 0)
        m_api->v52(m_screen[0].index);

    m_screen[0].index = (dword)m_api->v51(0);

    if ((long)m_screen[0].index < 0)
        return 0;

    VAPI * view = (VAPI *)m_api->v60((void *)m_screen[0].index);
    m_screen[0].view = view;

    if (!view)
        return 0;

    long size[2];
    RECT_F rect;
    memset(&rect, 0, sizeof(rect));
    volatile RECT_F clip;
    clip.bottom = 0.0f;
    clip.top = 0.0f;

    view->v29(size);

    LAUNCHER_VIEW box;
    box.mode = 1;
    memset(&box.left, 0, sizeof(long) * 2);
    box.right = size[0];
    box.bottom = size[1];
    view->v68(&box);

    rect.left = 0.4f;
    rect.right = 0.6f;
    rect.top = 0.35f;
    rect.bottom = 0.65f;

    m_menu = (void *)view->v35("ws_vmenu", 0x200, 0);

    (API_EVENT_OF(view))(view, 0x385, (dword)m_menu, -1, "l", 0x87);

    (API_EVENT_OF(view))(view, 0x387, (dword)m_menu, -1, "s", 0x10, &rect);

    (API_EVENT_OF(view))(view, 0x388, (dword)m_menu, -1, "s",
                         strlen("Tools Launcher") + 1, "Tools Launcher");

    (API_EVENT_OF(view))(view, 0x38A, (dword)m_menu, -1, "ll", 3, m_api);

    char ** p = g_items;

    while ((long)p < (long)(g_items + 9))
    {
        (API_EVENT_OF(view))(view, 0x38B, (dword)m_menu, -1, "s",
                             strlen(*p) + 1, *p);
        ++p;
    }

    view->v30(4);

    SetCursorPos((long)(size[0] * rect.right), (long)(size[1] * rect.top));

    size[0] /= 2;
    size[1] /= 2;
    m_api->v77(4, size);
    m_api->v77(1, size);

    m_page = -1;
    return 1;
}

// Opens the module in a fresh view and hands the view its control; -1 on
// failure. The module handle lands in +0xA4, which is also the slot Realize
// assigns for rows 0 and 4. The frame (0x7C) carries the same dead rect as
// BuildMenu, at the same place before the view box.
void * TOOLS_LAUNCHER::Load(char * name)
{
    if ((long)m_screen[0].index >= 0)
        m_api->v52(m_screen[0].index);

    m_screen[0].index = (dword)m_api->v51(0);

    if ((long)m_screen[0].index < 0)
        return (void *)-1;

    VAPI * view = (VAPI *)m_api->v60((void *)m_screen[0].index);
    m_screen[0].view = view;

    if (!view)
        return (void *)-1;

    long size[2];
    volatile RECT_F clip;
    clip.bottom = 0.0f;
    clip.top = 0.0f;

    view->v29(size);

    LAUNCHER_VIEW box;
    box.mode = 1;
    memset(&box.left, 0, sizeof(long) * 2);
    box.right = size[0];
    box.bottom = size[1];
    view->v68(&box);

    void * handle = (void *)view->v35(name, 0x200, 0);
    m_handle[0] = handle;
    view->v65((dword)handle);
    view->v30(4);

    m_page = -1;
    return handle;
}
