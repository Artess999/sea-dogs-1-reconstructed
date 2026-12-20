#include <windows.h>
#include "WS_SPIN.h"

// The screen-scaled row height computed in Init (reference 0x10007958).
static float g_height = 0.0f;

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    (void)name;

    WS_SPIN *item = new WS_SPIN;

    if (!item)
        return 0;

    item->m_texture = (dword)-1;
    item->m_FC = (dword)-1;

    return item;
}

dword WS_SPIN::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(), 2);

    if (!m_service)
        return 0;

    m_visible = 1;
    m_api->v29(&m_screenW);

    g_height = (float)m_screenW * 0.00125f;

    m_ready = 0;
    m_texture = (dword)-1;
    m_edit = -1;
    m_owner = 0;
    m_value = 0;
    m_min = 0;
    m_max = 0;

    m_btnLeft = m_api->v35("ws_button", 0x80, 0);
    m_btnRight = m_api->v35("ws_button", 0x80, 0);

    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_btnLeft, m_id, "ll", m_id, (dword)m_api);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_btnRight, m_id, "ll", m_id, (dword)m_api);

    m_flags = 0;

    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_FC2, (dword)-1, "l", 0);

    m_api->v62(1, m_id, 2);

    return 1;
}

dword WS_SPIN::Realize(dword delta)
{
    (void)delta;

    POINT point;
    GetCursorPos(&point);

    return 0;
}

dword WS_SPIN::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    return 0;
}

// Recompute the two arrow-button rectangles and the edit-string rectangle from
// the normalised m_rect and the layout flags, and forward each to its child.
void WS_SPIN::Layout()
{
    RECT_F r = m_rect;
    RECT_F tmp;

    if (m_flags & 0x200)
    {
        tmp = m_rect;
        tmp.right = (m_rect.bottom - m_rect.top) + tmp.left;
        (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_btnLeft, m_id, "s", 0x10, &tmp);
        (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_btnLeft, m_id, "s", 2, "<");

        r.left = tmp.right + 0.00125f;

        tmp = m_rect;
        tmp.left = tmp.right - (m_rect.bottom - m_rect.top);
        (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_btnRight, m_id, "s", 0x10, &tmp);
        (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_btnRight, m_id, "s", 2, ">");

        r.right = tmp.left - 0.00125f;
    }

    if (m_flags & 0x400)
    {
        tmp = m_rect;
        tmp.bottom = (m_rect.right - m_rect.left) + tmp.top;
        (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_btnLeft, m_id, "s", 0x10, &tmp);
        (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_btnLeft, m_id, "s", 2, "^");

        r.top = tmp.bottom + 0.00125f;

        tmp = m_rect;
        tmp.top = tmp.bottom - (m_rect.right - m_rect.left);
        (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_btnRight, m_id, "s", 0x10, &tmp);
        (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_btnLeft, m_id, "s", 2, "&");

        r.bottom = tmp.top + 0.00125f;
    }

    if ((long)m_edit > 0)
        (VAPI_EVENT_OF(m_api))(m_api, 0x387, (dword)m_edit, (dword)-1, "s", 0x10, &r);
}

dword WS_SPIN::ProcessMessage(MESSAGE *message)
{
    if (!message)
        return (dword)-1;

    MESSAGE_HEAD msg = message->head;
    WS_SPIN_MESSAGE_CURSOR cursor = {&message->reserved};
    dword id = (dword)(msg.id - 16);

    switch ((long)msg.type)
    {
        case 0x0D:
        {
            m_value = (long)*cursor.words++;

            if (id > 4)
                m_min = (long)*cursor.words++;

            if (id > 8)
                m_max = (long)*cursor.words;

            if (m_value < m_min)
                m_value = m_min;

            if (m_value > m_max)
                m_value = m_max;

            (VAPI_EVENT_OF(m_api))(m_api, 0x38D, m_FC, m_id, "ll", m_value, (dword)m_owner);
            break;
        }

        case 0x38B:
        {
            long len;

            if ((len = (long)cursor.string->length, (long)m_edit > 0 && m_owner))
                (VAPI_EVENT_OF(m_owner))(m_owner, 0x38B, (dword)m_edit, (dword)-1, "s", len, cursor.string->text);

            Layout();
            return 0;
        }

        case 0x385:
            m_flags = *cursor.words;
            m_flags = (m_flags & ~4) | 0x8000;

            (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_btnLeft, m_id, "l", m_flags);
            (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_btnRight, m_id, "l", m_flags);

            if ((m_flags & 0x1000) && m_owner && (long)m_edit <= 0)
            {
                m_edit = (long)((VAPI *)m_owner)->v35("ws_editstring", 0x80, 0);
            }

            if ((long)m_edit > 0)
                (VAPI_EVENT_OF(m_api))(m_api, 0x385, (dword)m_edit, m_id, "l", m_flags);

            Layout();
            return 0;

        case 0x387:
            m_CC = 0;
            m_rect = cursor.rect->rect;
            m_screenRect = cursor.rect->rect;

            m_screenRect.left = m_screenRect.left * (float)m_screenW;
            m_screenRect.right = m_screenRect.right * (float)m_screenW;
            m_screenRect.top = m_screenRect.top * (float)m_screenH;
            m_screenRect.bottom = m_screenRect.bottom * (float)m_screenH;

            Layout();
            m_ready = 1;
            return 0;

        case 0x38A:
            m_FC = cursor.words[0];
            m_owner = (void *)cursor.words[1];
            return 0;

        case 0x38D:
        {
            long delta = (long)*cursor.words;

            if (msg.command == m_btnLeft)
            {
                m_value -= delta;
                if (m_value < m_min)
                    m_value = (m_flags & 0x4000) ? m_max : m_min;
            }

            if (msg.command == m_btnRight)
            {
                m_value += delta;
                if (m_value > m_max)
                    m_value = (m_flags & 0x4000) ? m_min : m_max;
            }

            (VAPI_EVENT_OF(m_api))(m_api, 0x38D, m_FC, m_id, "ll", m_value, (dword)m_owner);
            break;
        }

        case 0x38E:
            return (dword)m_value;
    }

    return 0;
}

dword WS_SPIN::f5(dword a, dword b, dword c)
{
    (void)a;
    (void)b;
    (void)c;

    return 0;
}
