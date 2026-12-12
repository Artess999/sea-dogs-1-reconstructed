#include <windows.h>
#include <math.h>
#include <string.h>
#include "WS_VCHECK.h"

// The engine object the module registers itself with: api slot 0x34 in Init.
// DrawList refuses to run until it is set.
static void * g_widget = 0;

// vapi slot 0xB8 takes the interface pointer as its first stack argument and a
// printf-style format ("l", "ll", "s", "lsl"); it is reached through the
// interface's own table, not as a thiscall member.
typedef dword (__cdecl * API_EVENT)(void * api, dword cmd, dword target,
                                    dword id, char * fmt, ...);

void RECT_F::Floor()
{
    left = (float)floor(left);
    right = (float)floor(right);
    top = (float)floor(top);
    bottom = (float)floor(bottom);
}

dword WS_VCHECK::Init(void * api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(2));

    if (!m_service)
        return 0;

    m_visible = 1;
    m_font = 0;
    m_count = 0;

    g_widget = (void *)m_api->v13(0);

    if (!g_widget)
        return 0;

    long width;
    m_api->v29(&width);
    m_rowHeight = width * 0.0027;

    m_api->v62(1, m_id, 2);

    m_bg = (void *)m_api->v35("ws_background", 0x40, 0);

    m_font = m_api->v16("sle\\font12_black.tf", "sle\\_font_workv2.tff");
    m_fontDim = m_api->v16("sle\\font12_gray.tf", "sle\\_font_workv2.tff");

    ((API_EVENT)((void **)*(void **)m_api)[0xB8 / 4])(m_api, 0x38C, (dword)m_bg,
                                                      m_id, "ll", 0, m_font);

    memset(m_face, 0, sizeof(m_face));

    for (int i = 0; i < 6; ++i)
    {
        m_face[i].color = 0x0FFFFFF;
        m_face[i].back = 0xFF000000;
        m_face[i].v = 0.5f;
        m_face[i].u = 0.99999f;
    }

    m_face[1].b = 1.0f;
    m_face[2].a = 1.0f;
    m_face[3].a = 1.0f;
    m_face[4].b = 1.0f;
    m_face[5].a = 1.0f;
    m_face[5].b = 1.0f;

    m_face[0].a = 0;
    m_face[0].b = 0;
    m_face[1].a = 0;
    m_face[2].b = 0;
    m_face[3].b = 0;
    m_face[4].a = 0;

    m_texture = m_service->v06("cloud843.tf");
    m_texture = m_service->v06("sle\\medium_fon.tf");
    m_texture = m_service->v06("sline.tf");

    Layout(0);

    memset(m_checked, 0, sizeof(m_checked));

    return 1;
}

// The i-th row's six faces, laid out from the row's screen box.
void WS_VCHECK::Layout(long index)
{
    if (index < 0)
        return;

    if (index >= m_count)
        return;

    m_face[0].x = m_pos[index].left;
    m_face[0].y = m_pos[index].top - 2.0f;
    m_face[1].x = m_pos[index].left;
    m_face[1].y = m_pos[index].bottom - 2.0f;
    m_face[2].x = m_pos[index].right;
    m_face[2].y = m_pos[index].top - 2.0f;
    m_face[3].x = m_pos[index].right;
    m_face[3].y = m_pos[index].top - 2.0f;
    m_face[4].x = m_pos[index].left;
    m_face[4].y = m_pos[index].bottom - 2.0f;
    m_face[5].x = m_pos[index].right;
    m_face[5].y = m_pos[index].bottom - 2.0f;
}

void WS_VCHECK::DrawList()
{
    m_api->v23(m_area, 0);

    if (!g_widget)
        return;

    for (long i = 0; i < m_count; ++i)
    {
        RECT_F rect;

        m_api->v17(m_font, &m_data[i]);

        rect.left = m_pos[i].left;
        rect.right = m_pos[i].right;
        rect.bottom = m_pos[i].bottom;
        rect.top = m_pos[i].top;
        rect.left = rect.left + 10.0f;

        if (m_checked[i])
        {
            Layout(i);

            dword old;
            dword state = m_service->v28(0x17, &old);
            m_service->v27(0x17, 8);

            m_service->v12(m_texture, &m_face[0]);
            m_service->v12(m_texture, &m_face[3]);

            if (!state)
                m_service->v27(0x17, old);

            m_api->v21(m_font, &m_data[i], &rect, 0);
        }
        else
        {
            m_api->v21(m_fontDim, &m_data[i], &rect, 0);
        }
    }
}

// Slot 4.
dword WS_VCHECK::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    DrawList();
    return 0;
}

// Slot 5: the window messages forwarded to the widget. Only the button-up
// message is used, and its two words are the cursor.
dword WS_VCHECK::f5(dword msg, dword wparam, dword lparam)
{
    (void)wparam;

    if (msg != 0x202)
        return 0;

    int x = (int)(lparam & 0xFFFF);
    int y = (int)(lparam >> 16);

    for (long i = 0; i < m_count; ++i)
    {
        if ((float)x <= m_pos[i].left)
            continue;
        if ((float)x >= m_pos[i].right)
            continue;
        if ((float)y <= m_pos[i].top)
            continue;
        if ((float)y > m_pos[i].bottom)
            continue;

        if (i >= 0)
            m_checked[i] = !m_checked[i];

        return 0;
    }

    return 0;
}

// Round 2: the command handlers (0x385..0x38F).
dword WS_VCHECK::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return (dword)-1;

    return 0;
}

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;

    WS_VCHECK * item = new WS_VCHECK;

    if (!item)
        return 0;

    item->m_count = 0;
    item->m_handle = 0;
    item->m_current = 0;
    item->m_lastWidth = 0;

    return item;
}

BOOL APIENTRY DllMain(HANDLE, DWORD, LPVOID)
{
    return TRUE;
}
