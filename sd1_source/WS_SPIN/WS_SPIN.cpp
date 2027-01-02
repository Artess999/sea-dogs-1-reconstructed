#include <windows.h>
#include "WS_SPIN.h"
#include "message_cursor.h"

static float g_height = 0.0f;

__declspec(dllexport) Entity *CreateEntity(char *name)
{

    WS_SPIN *item = new WS_SPIN;

    if (!item)
        return 0;

    item->m_texture = INVALID_TEXTURE;
    item->m_notifyId = -1;

    return item;
}

WS_SPIN::WS_SPIN()
{
    m_id = 0;
    m_serviceId = 0;
    m_visible = 0;
    m_handle = 0;
    m_configId = 0;
    m_active = 0;
    unk_1C = 0;
    m_refId = 0;
    unk_24 = 0;
    m_level = 0;
    memset(pad_02C, 0, sizeof(pad_02C));
    m_linkId = 0;
    memset(pad_038, 0, sizeof(pad_038));
    m_categoryFlags = 0;
    memset(pad_044, 0, sizeof(pad_044));
    m_owner = 0;
    memset(pad_054, 0, sizeof(pad_054));
    unk_7C = 0;
    memset(pad_080, 0, sizeof(pad_080));
    m_api = 0;
    m_service = 0;
    m_value = 0;
    m_min = 0;
    m_max = 0;
    m_btnLeft = 0;
    m_btnRight = 0;
    m_edit = -1;
    memset(pad_0A4, 0, sizeof(pad_0A4));
    m_flags = 0;
    memset(&m_rect, 0, sizeof(m_rect));
    unk_CC = 0;
    unk_D0 = 0;
    m_ready = 0;
    m_screenW = 0;
    m_screenH = 0;
    m_texture = INVALID_TEXTURE;
    memset(&m_screenRect, 0, sizeof(m_screenRect));
    unk_F4 = 0;
    m_notifyId = -1;
    m_unusedChild = 0;
    m_notifyOwner = 0;
}

BOOL WS_SPIN::Init(void *api)
{
    m_api = (VAPI *)api;
    m_btnLeft = 0;
    m_btnRight = 0;
    m_edit = -1;
    m_unusedChild = 0;
    m_flags = 0;
    memset(&m_rect, 0, sizeof(m_rect));

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);

    if (!m_service)
        return 0;

    m_visible = 1;
    m_api->GetScreenSize(&m_screenW);

    g_height = (float)m_screenW * 0.00125f;

    m_ready = 0;
    m_texture = INVALID_TEXTURE;
    m_edit = -1;
    m_notifyOwner = 0;
    m_value = 0;
    m_min = 0;
    m_max = 0;

    m_btnLeft = m_api->CreateEntityDefault("ws_button", 0x80, 0);
    m_btnRight = m_api->CreateEntityDefault("ws_button", 0x80, 0);
    if ((long)m_btnLeft <= 0 || (long)m_btnRight <= 0)
    {
        if ((long)m_btnLeft > 0)
        {
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_btnLeft, 0);
        }
        if ((long)m_btnRight > 0)
        {
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_btnRight, 0);
        }
        m_btnLeft = 0;
        m_btnRight = 0;
        return 0;
    }

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_btnLeft, m_id, "ll", m_id, (dword)m_api);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_btnRight, m_id, "ll", m_id, (dword)m_api);

    m_flags = 0;

    if (m_unusedChild)
    {
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_unusedChild, -1, "l", 0);
    }

    m_api->SetWatcher(1, m_id, 2);

    return 1;
}

long WS_SPIN::Execute(dword delta)
{

    POINT point;
    GetCursorPos(&point);

    return 0;
}

long WS_SPIN::Realize(dword, long)
{

    return 0;
}

void WS_SPIN::Layout()
{
    RECT_F editRect = m_rect;
    RECT_F buttonRect;

    if (m_flags & 0x200)
    {
        buttonRect = m_rect;
        buttonRect.right = (m_rect.bottom - m_rect.top) + buttonRect.left;
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_btnLeft, m_id, "s", sizeof(RECT_F), &buttonRect);
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_btnLeft, m_id, "s", sizeof("<"), "<");

        editRect.left = buttonRect.right + 0.00125f;

        buttonRect = m_rect;
        buttonRect.left = buttonRect.right - (m_rect.bottom - m_rect.top);
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_btnRight, m_id, "s", sizeof(RECT_F), &buttonRect);
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_btnRight, m_id, "s", sizeof(">"), ">");

        editRect.right = buttonRect.left - 0.00125f;
    }

    if (m_flags & 0x400)
    {
        buttonRect = m_rect;
        buttonRect.bottom = (m_rect.right - m_rect.left) + buttonRect.top;
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_btnLeft, m_id, "s", sizeof(RECT_F), &buttonRect);
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_btnLeft, m_id, "s", sizeof("^"), "^");

        editRect.top = buttonRect.bottom + 0.00125f;

        buttonRect = m_rect;
        buttonRect.top = buttonRect.bottom - (m_rect.right - m_rect.left);
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_btnRight, m_id, "s", sizeof(RECT_F), &buttonRect);
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_btnRight, m_id, "s", sizeof("&"), "&");

        editRect.bottom = buttonRect.top - 0.00125f;
    }

    if ((long)m_edit > 0)
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, (dword)m_edit, -1, "s", sizeof(RECT_F), &editRect);
}

long WS_SPIN::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return -1;

    MESSAGE_HEAD msg = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);
    dword idOffset = (dword)(msg.id - 16);

    switch ((long)msg.type)
    {
        case MSG_ENGINE_SET_PARAMETER:
        {
            m_value = (long)cursor.PeekWord();
            cursor.SkipWords(1);

            if (idOffset > 4)
            {
                m_min = (long)cursor.PeekWord();
                cursor.SkipWords(1);
            }

            if (idOffset > 8)
                m_max = (long)cursor.PeekWord();

            if (m_value < m_min)
                m_value = m_min;

            if (m_value > m_max)
                m_value = m_max;

            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_NOTIFY_ACTION, m_notifyId, m_id, "ll", m_value,
                                          (dword)m_notifyOwner);
            break;
        }

        case MSG_XWINDOWS_SET_STRING:
        {
            long textLength = (long)cursor.PeekWord();
            if (textLength < 0)
            {
                textLength = 0;
            }
            bool shouldSend = (long)m_edit > 0 && m_notifyOwner;

            if (shouldSend)
                (VAPI_SEND_MESSAGE_OF(m_notifyOwner))(m_notifyOwner, MSG_XWINDOWS_SET_STRING, (dword)m_edit, -1, "s",
                                                      textLength, cursor.PeekText(4));

            Layout();
            return 0;
        }

        case MSG_XWINDOWS_SET_FLAGS:
            m_flags = cursor.PeekWord();
            m_flags = (m_flags & ~4) | 0x8000;

            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_btnLeft, m_id, "l", m_flags);
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_btnRight, m_id, "l", m_flags);

            if ((m_flags & 0x1000) && m_notifyOwner && (long)m_edit <= 0)
            {
                m_edit = (long)m_notifyOwner->CreateEntityDefault("ws_editstring", 0x80, 0);
            }

            if ((long)m_edit > 0)
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, (dword)m_edit, m_id, "l", m_flags);

            Layout();
            return 0;

        case MSG_XWINDOWS_SET_RECT:
            unk_CC = 0;
            m_rect = cursor.PeekPayloadRect();
            m_screenRect = cursor.PeekPayloadRect();

            m_screenRect.left = m_screenRect.left * (float)m_screenW;
            m_screenRect.right = m_screenRect.right * (float)m_screenW;
            m_screenRect.top = m_screenRect.top * (float)m_screenH;
            m_screenRect.bottom = m_screenRect.bottom * (float)m_screenH;

            Layout();
            m_ready = 1;
            return 0;

        case MSG_XWINDOWS_SET_NOTIFY_TARGET:
            m_notifyId = cursor.PeekWord(0);
            m_notifyOwner = (VAPI *)cursor.PeekPointer(1);
            return 0;

        case MSG_XWINDOWS_NOTIFY_ACTION:
        {
            long valueDelta = (long)cursor.PeekWord();

            if (msg.command == m_btnLeft)
            {
                m_value -= valueDelta;
                if (m_value < m_min)
                    m_value = (m_flags & 0x4000) ? m_max : m_min;
            }

            if (msg.command == m_btnRight)
            {
                m_value += valueDelta;
                if (m_value > m_max)
                    m_value = (m_flags & 0x4000) ? m_min : m_max;
            }

            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_NOTIFY_ACTION, m_notifyId, m_id, "ll", m_value,
                                          (dword)m_notifyOwner);
            break;
        }

        case MSG_XWINDOWS_GET_VALUE:
            return (dword)m_value;
    }

    return 0;
}

long WS_SPIN::ProcessMessage(dword, dword, dword)
{

    return 0;
}
