#include <windows.h>
#include <string.h>
#include "WS_BUTTON.h"

// The engine object the module registers itself with: api slot 0x34 in Init.
// The caption height is a module-level float (0x10007908) and the widget
// pointer another (0x10007900).
static void * g_widget = 0;
static float g_height = 0.0f;

typedef dword (__cdecl * API_EVENT)(void * api, dword cmd, dword target,
                                    dword id, char * fmt, ...);

#define API_EVENT_OF(iface) (((API_EVENT *)*(void **)(iface))[0xB8 / 4])

// vapi slot 0xB4 has the same shape: the interface pointer first, then four
// dwords. Delete uses it to unregister the background (0x0C).
typedef dword (__cdecl * API_CMD)(void * api, dword cmd, dword a, dword b, dword c);

#define API_CMD_OF(iface) (((API_CMD *)*(void **)(iface))[0xB4 / 4])

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;

    WS_BUTTON * item = new WS_BUTTON;

    if (!item)
        return 0;

    item->m_texture = (dword)-1;
    item->m_10E8 = -1;

    return item;
}

// Slot 0: unregister the background from the owner, then the deleting part.
dword WS_BUTTON::Delete(dword free)
{
    if ((long)m_bg > 0)
        (API_CMD_OF(m_api))(m_api, 0x0C, 0, m_bg, 0);

    if (free & 1)
        operator delete(this);

    return (dword)this;
}

dword WS_BUTTON::Init(void * api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(2));

    if (!m_service)
        return 0;

    m_api->v29(m_10C8);

    m_visible = 1;
    g_height = (float)m_10C8[0] * 0.0027f;

    m_10E4 = 1;
    m_10C0 = 0;
    m_10C4 = 0;
    m_texture = (dword)-1;
    m_10F0 = 0;
    m_108C = 0;

    memset(m_data, 0, sizeof(m_data));

    g_widget = (void *)m_api->v13(0);

    if (!g_widget)
        return 0;

    m_bg = m_api->v35("ws_background", 0x40, 0);
    m_10A8 = 0;

    (API_EVENT_OF(m_api))(m_api, 0x385, m_bg, (dword)-1, "l", 0);

    m_texture = m_service->v06("sline.tf");

    m_api->v62(1, m_id, 2);

    return 1;
}

dword WS_BUTTON::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    Draw();
    return 0;
}

dword WS_BUTTON::f5(dword a, dword b, dword c)
{
    (void)a;
    (void)b;
    (void)c;

    return 0;
}

dword WS_BUTTON::ProcessMessage(MESSAGE * message)
{
    (void)message;

    return 0;
}

void WS_BUTTON::Draw()
{
}

void WS_BUTTON::Layout()
{
}

void WS_BUTTON::SetText(char * text)
{
    (void)text;
}

void WS_BUTTON::Update()
{
}
