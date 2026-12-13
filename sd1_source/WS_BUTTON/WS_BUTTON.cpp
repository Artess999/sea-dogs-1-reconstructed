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

// The six faces of a box, from the rectangle the draw pass computed.
void WS_BOX::Set(RECT_F r)
{
    memset(this, 0, sizeof(WS_BOX));

    for (int i = 0; i < 6; ++i)
    {
        face[i].color = 0x0FFFFFF;
        face[i].back = 0xFF000000;
        face[i].v = 0.5f;
        face[i].u = 0.99999f;
    }

    face[0].x = r.left;
    face[0].y = r.top;
    face[0].a = 0;
    face[0].b = 0;

    face[1].x = r.left;
    face[1].y = r.bottom;
    face[1].a = 0;
    face[1].b = 1.0f;

    face[2].x = r.right;
    face[2].y = r.top;
    face[2].a = 1.0f;
    face[2].b = 0;

    face[3].x = r.right;
    face[3].y = r.top;
    face[3].a = 1.0f;
    face[3].b = 0;

    face[4].x = r.left;
    face[4].y = r.bottom;
    face[4].a = 0;
    face[4].b = 1.0f;

    face[5].x = r.right;
    face[5].y = r.bottom;
    face[5].a = 1.0f;
    face[5].b = 1.0f;
}

dword WS_BUTTON::Init(void * api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(2));

    if (!m_service)
        return 0;

    m_api->v29(&m_10C8);

    m_visible = 1;
    g_height = (float)m_10C8 * 0.00125f;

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

// 0x100015F0: recompute the text rectangle from the button rect and the flags,
// then hand it to the owner (0x387 with a 16-byte "s" payload).
void WS_BUTTON::SetText()
{
    dword flags = m_10A8;

    if (flags & 0x80)
    {
        if (g_widget)
            m_rect.bottom = (float)(*(long *)((char *)g_widget + 0x1314)) + m_rect.top;

        if (flags & 2)
            m_rect.bottom = (float)((double)m_10CC * 0.0054 + (double)m_rect.bottom + 8.0);

        if (flags & 4)
        {
            long h = *(long *)((char *)g_widget + 0x1314) * 2 + 4;
            m_rect.bottom = (float)h + m_rect.bottom;
        }
    }

    if (flags & 0x100)
    {
        double h = (flags & 2) ? ((double)m_10C8 * 0.0054 + 4.0) : 0.0;

        m_rect.right = (float)((double)m_rect.left + h);

        long width = (long)m_api->v17(0, m_data);

        m_rect.right = (float)(width + 12) + m_rect.right;
    }

    m_textRect.right = m_rect.right / (float)m_10C8;
    m_textRect.bottom = m_rect.bottom / (float)m_10CC;

    (API_EVENT_OF(m_api))(m_api, 0x387, m_bg, m_id, "s", 0x10, &m_textRect);
}

// Slot 3 (Realize): hold-to-repeat while the cursor sits inside the button.
dword WS_BUTTON::Realize(dword delta)
{
    POINT pt;
    GetCursorPos(&pt);

    if (!m_rect.IsInside(pt.x, pt.y))
        return 0;

    if (!m_10F0)
        return 0;

    if (!m_10BC)
        return 0;

    if (!(m_10A8 & 0x8000))
        return 0;

    m_10A0 += (long)delta;
    m_10A4 += (long)delta;

    if (m_10A0 < 0)
        return 0;

    m_10A0 = m_10A0 - 50;

    long step = (m_10A4 <= 3000) ? 10 : 1;

    (API_EVENT_OF(m_10F0))(m_10F0, 0x38D, m_10E8, m_id, "ll",
                           step * m_10BC, (dword)m_10F0);

    return 0;
}

// Slot 4: the visible pass, border plus the centred one-line text.
dword WS_BUTTON::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    if (!m_10C4)
        return 0;

    RECT_F r = m_rect;
    m_api->v23(r, 0);

    if (m_10A8 & 2)
        r.top = (float)((double)m_10CC * 0.0027 + (double)r.top + 4.0);

    if ((m_10A8 & 4) && g_widget)
        r.top = (float)(*(long *)((char *)g_widget + 0x1314) * 2) + r.top;

    if (m_108C == 1 || m_108C == 2)
    {
        RECT_F box;

        box.left = r.left + 3.0f;
        box.right = r.right - 3.0f;
        box.bottom = (float)*(long *)((char *)g_widget + 0x1314) + (r.top - 1.0f) + 1.0f;
        box.top = r.top - 1.0f;

        dword old;
        dword state = m_service->v28(0x17, &old);
        m_service->v27(0x17, 8);

        WS_BOX faces;
        faces.Set(box);

        m_service->v12(&faces.face[0], m_texture);
        m_service->v12(&faces.face[3], m_texture);

        if (!state)
            m_service->v27(0x17, old);
    }

    long width = (long)m_api->v17(0, m_data);

    r.left = (r.right - r.left - (float)width) * 0.5f + r.left;

    m_api->v21((m_108C == 1) ? 0 : 1, &r, m_data, 0);

    return 0;
}

// Slot 5: the mouse state machine (0x200..0x205).
dword WS_BUTTON::f5(dword msg, dword a, dword b)
{
    (void)a;
    (void)b;

    POINT pt;
    GetCursorPos(&pt);

    if (!m_10C4)
        return 0;

    switch (msg)
    {
    case 0x202:
    case 0x205:
    {
        if (m_108C == 3)
            return 0;

        dword inside = m_rect.IsInside(pt.x, pt.y);

        if (inside && m_10F0)
            (API_EVENT_OF(m_10F0))(m_10F0, 0x38D, m_10E8, m_id, "ll",
                                   m_10BC, (dword)m_10F0);

        m_10BC = 0;
        m_108C = inside ? 1 : 0;
        return 0;
    }

    case 0x201:
    case 0x204:
    {
        if (m_108C == 3)
            return 0;

        if (!m_rect.IsInside(pt.x, pt.y))
            return 0;

        m_10A0 = -300;
        m_10A4 = 0;
        m_108C = 2;
        m_10BC = 1;

        if (msg == 0x204)
            m_10BC = 10;

        return 0;
    }

    case 0x200:
    {
        if (m_108C == 3)
            return 0;

        dword inside = m_rect.IsInside(pt.x, pt.y);

        if (m_10BC)
            m_108C = (inside ? 1 : 0) + 1;
        else
            m_108C = inside ? 1 : 0;
        return 0;
    }
    }

    return 0;
}

// Slot 6: seven messages, 0x386 and 0x389 are the default.
dword WS_BUTTON::ProcessMessage(MESSAGE * message)
{
    char text[0x104];

    if (!message)
        return (dword)-1;

    dword * arg = &message->reserved;
    MESSAGE_HEAD msg = message->head;

    switch (msg.type)
    {
    case 0x38A:
        m_10E8 = arg[0];
        m_10F0 = (void *)arg[1];
        return 0;

    case 0x38B:
    {
        long len = (long)*arg++;

        strncpy(m_data, (char *)arg, len);
        m_data[len] = 0;
        break;
    }

    case 0x385:
        m_10A8 = *arg;
        (API_EVENT_OF(m_api))(m_api, 0x385, m_bg, m_id, "l", m_10A8);
        m_10BC = 0;
        break;

    case 0x387:
        m_textRect = *(RECT_F *)&arg[1];
        m_rect = *(RECT_F *)&arg[1];

        m_rect.left = m_rect.left * (float)m_10C8;
        m_rect.right = m_rect.right * (float)m_10C8;
        m_rect.top = m_rect.top * (float)m_10CC;
        m_rect.bottom = m_rect.bottom * (float)m_10CC;

        SetText();
        m_10C4 = 1;
        return 0;

    case 0x388:
    {
        long len = (long)*arg++;

        if (len >= 0x104)
            len = 0x103;

        memset(text, 0, sizeof(text));
        memcpy(text, arg, len);

        (API_EVENT_OF(m_api))(m_api, 0x388, m_bg, m_id, "s",
                              strlen(text) + 1, text);

        m_10A8 |= 4;
        break;
    }
    }

    SetText();
    return 0;
}
