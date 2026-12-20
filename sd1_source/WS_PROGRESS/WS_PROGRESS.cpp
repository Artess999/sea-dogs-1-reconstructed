#include <windows.h>
#include "face.h"
#include <string.h>
#include "WS_PROGRESS.h"

// The two module-level slots the reference keeps in .data: the widget pointer
// the layout code reads (only ever read in this module) and the caption height
// Init computes from the screen width.
static WIDGET_OBJECT *g_widget = 0;
static float g_height = 0.0f;

// vapi slot 0xB8 takes the interface pointer as its first stack argument and a
// printf-style format ("l", "s"); it is reached through the interface's own
// table, not as a thiscall member.

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    (void)name;

    WS_PROGRESS *item = new WS_PROGRESS;

    if (!item)
        return 0;

    item->m_texture = (dword)-1;
    item->m_owner = -1;

    return item;
}

// The fill box: six faces over the rectangle the visible pass computed, the
// face colour from m_color with an opaque alpha.
void WS_PROGRESS::BuildBox(RECT_F r, WS_BOX *out)
{
    memset(out, 0, sizeof(WS_BOX));

    dword back = m_color | 0xFF000000;

    for (int i = 0; i < 6; ++i)
    {
        out->face[i].color = 0;
        out->face[i].back = back;
        out->face[i].v = 0.5f;
        out->face[i].u = 0.99999f;
    }

    out->face[0].x = r.left;
    out->face[0].y = r.top;
    out->face[0].a = 0;
    out->face[0].b = 0;

    out->face[1].x = r.left;
    out->face[1].y = r.bottom;
    out->face[1].a = 0;
    out->face[1].b = 1.0f;

    out->face[2].x = r.right;
    out->face[2].y = r.top;
    out->face[2].a = 1.0f;
    out->face[2].b = 0;

    out->face[3].x = r.right;
    out->face[3].y = r.top;
    out->face[3].a = 1.0f;
    out->face[3].b = 0;

    out->face[4].x = r.left;
    out->face[4].y = r.bottom;
    out->face[4].a = 0;
    out->face[4].b = 1.0f;

    out->face[5].x = r.right;
    out->face[5].y = r.bottom;
    out->face[5].a = 1.0f;
    out->face[5].b = 1.0f;
}

dword WS_PROGRESS::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(), 2);

    if (!m_service)
        return 0;

    m_visible = 1;

    m_api->v29(&m_width);

    m_1D8 = 1;

    g_height = (float)m_width * 0.00125f;

    m_1A0 = 0;
    m_ready = 0;
    m_texture = (dword)-1;
    m_user = 0;

    memset(m_text, 0, sizeof(m_text));

    m_texture = m_service->v06("toolbar\\white-zapolnenie.tf");

    m_child = m_api->v35("ws_editstring", 0x40, 0);
    m_8C = (dword)-1;

    m_flags = 0;

    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_child, (dword)-1, "l", 0x2002);

    m_color = 0xFF;
    m_direction = -1;
    m_value = 1.0f;

    m_api->v62(1, m_id, 2);

    return 1;
}

dword WS_PROGRESS::Realize(dword delta)
{
    (void)delta;
    return 0;
}

// The visible pass: the inset fill box, its texture drawn twice (three faces
// per call), then the caption centred in the rectangle the flags computed.
void WS_PROGRESS::Draw()
{
    RECT_F r = m_rect;

    r.left += 2.0f;
    r.right -= 2.0f;
    r.top += 2.0f;
    r.bottom -= 2.0f;

    float amount = (1.0f - m_value) * (r.right - r.left);

    if (m_direction < 0)
        r.left = r.left + amount;
    else
        r.right = r.right - amount;

    WS_BOX box;
    BuildBox(r, &box);

    m_service->v27(0x0F, 0);
    m_service->v27(0x17, 8);
    m_service->v27(0x1B, 0);

    m_service->v12(&box.face[0], m_texture);
    m_service->v12(&box.face[3], m_texture);

    m_service->v27(0x1B, 0);

    char text[0x100];
    strcpy(text, m_text);

    RECT_F t = m_rect;

    t.left += (float)m_width * 0.0027f + 4.0f;

    if (m_flags & 2)
        t.top += (float)m_height * 0.0027f + 4.0f;

    t.right -= 4.0f;

    m_api->v23(t, 0);

    float span = t.right - t.left;

    long width = (long)m_api->v17(0, text);

    t.left += (span - (float)width) * 0.5f;

    m_api->v21(0, &t, text, 0);

    m_service->v27(0x17, 7);
}

dword WS_PROGRESS::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    if (m_ready)
        Draw();

    return 0;
}

// Recompute the fill rectangle's bottom from the flags, then hand it to the
// owner (0x387 with a 16-byte "s" payload).
void WS_PROGRESS::SetText()
{
    dword flags = m_flags;

    if (flags & 0x80)
    {
        m_rect.bottom = m_rect.top + 12.0f;

        if (flags & 2)
            m_rect.bottom = (float)m_height * 0.0054f + m_rect.bottom + 8.0f;

        WIDGET_OBJECT *widget = g_widget;

        if (widget && (flags & 4))
        {
            float h = (float)widget->fontHeight;

            m_rect.bottom = h * 2 + m_rect.bottom + 4.0f;
        }
    }

    m_fillRect.bottom = m_rect.bottom / (float)m_height;

    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_child, m_id, "s", 0x10, &m_fillRect);
}

dword WS_PROGRESS::ProcessMessage(MESSAGE *message)
{
    char text[0x100];

    if (!message)
        return (dword)-1;

    MESSAGE_HEAD msg = message->head;
    WS_PROGRESS_MESSAGE_CURSOR cursor = {&message->reserved};

    switch ((long)msg.type)
    {
        case 0x385:
            m_flags = *cursor.words;
            (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_child, m_id, "l", m_flags);
            SetText();
            break;

        case 0x0E:
            m_color = cursor.words[0];
            m_direction = cursor.words[1];
            break;

        case 0x0D:
            m_value = *(float *)&cursor.words[0];
            strcpy(m_text, (char *)&cursor.words[2]);
            break;

        case 0x387:
            m_fillRect = *(RECT_F *)&cursor.words[1];
            m_rect = *(RECT_F *)&cursor.words[1];

            m_rect.left = m_rect.left * (float)m_width;
            m_rect.right = m_rect.right * (float)m_width;
            m_rect.top = m_rect.top * (float)m_height;
            m_rect.bottom = m_rect.bottom * (float)m_height;

            SetText();
            m_rect.Floor();
            m_ready = 1;
            break;

        case 0x38A:
            m_owner = cursor.words[0];
            m_user = cursor.words[1];
            break;

        case 0x389:
            (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_child, m_id, "s", cursor.words[0], (char *)&cursor.words[1]);
            break;

        case 0x388:
        {
            long len = (long)*cursor.words++;

            if (len >= 0x104)
                len = 0x103;

            memset(text, 0, 0x104);
            memcpy(text, cursor.text, len);

            (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_child, m_id, "s", strlen(text) + 1, text);

            m_flags |= 4;
            break;
        }
    }

    return 0;
}

dword WS_PROGRESS::f5(dword a, dword b, dword c)
{
    (void)a;
    (void)b;
    (void)c;
    return 0;
}
