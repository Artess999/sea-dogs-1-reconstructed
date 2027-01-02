#include <windows.h>
#include <string.h>
#include "ui_types.h"
#include "WS_EDITSTRING.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "message_cursor.h"

static ENGINE_FONT_DATA *g_widget = 0;
static float g_rowHeight = 0;

__declspec(dllexport) Entity *CreateEntity(char *name)
{

    WS_EDITSTRING *control = new WS_EDITSTRING;

    if (!control)
        return 0;

    control->unk_10DC = -1;
    control->m_target = -1;

    return control;
}

WS_EDITSTRING::WS_EDITSTRING()
{
    m_id = 0;
    unk_08 = 0;
    m_visible = 0;
    m_handle = 0;
    m_configId = 0;
    m_active = 0;
    unk_1C = 0;
    m_refId = 0;
    unk_24 = 0;
    m_type = 0;
    m_linkId = 0;
    m_categoryFlags = 0;
    m_owner = 0;
    unk_7C = 0;
    m_api = 0;
    m_service = 0;
    memset(m_text, 0, sizeof(m_text));
    m_scroll = 0;
    m_cursor = 0;
    m_font = 0;
    m_inputMode = 0;
    m_limit = WS_EDITSTRING_TEXT_CAPACITY;
    m_caretOn = 0;
    m_editActive = 0;
    m_allSelected = 0;
    m_inside = 0;
    m_flags = 0;
    memset(&m_clip, 0, sizeof(m_clip));
    m_scale = 0.0f;
    m_enabled = 1;
    unk_10CC = 0;
    m_ready = 0;
    m_size[0] = 0;
    m_size[1] = 0;
    unk_10DC = -1;
    memset(&m_rect, 0, sizeof(m_rect));
    unk_10F0 = 1;
    m_target = -1;
    m_bg = -1;
    m_notifyHandle = 0;
}

BOOL WS_EDITSTRING::Init(void *api)
{
    m_api = (VAPI *)api;
    m_bg = -1;

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);

    if (!m_service)
        return 0;

    m_visible = 1;

    m_api->GetScreenSize(m_size);

    unk_10F0 = 1;
    unk_10CC = 0;
    m_ready = 0;
    m_enabled = 1;
    unk_10DC = -1;
    m_notifyHandle = 0;
    m_font = 1;

    g_rowHeight = (float)m_size[0] * 0.00125f;

    m_cursor = 0;
    m_scroll = 0;
    m_allSelected = 0;
    m_inside = 0;
    m_editActive = 0;
    m_inputMode = 0;
    m_caretOn = 0;
    memset(&m_rect, 0, sizeof(m_rect));
    memset(&m_clip, 0, sizeof(m_clip));

    memset(m_text, 0, sizeof(m_text));

    m_limit = WS_EDITSTRING_TEXT_CAPACITY;

    g_widget = (ENGINE_FONT_DATA *)m_api->GetFont(0);

    m_bg = (long)m_api->CreateEntityDefault("ws_background", m_type - 1, 0);

    m_scale = 0.0027f;

    m_flags = 0;

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, (dword)m_bg, -1, "l", 0);

    m_api->SetWatcher(1, m_id, 2);

    return 1;
}

long WS_EDITSTRING::Execute(dword delta)
{

    POINT cursorPos;
    GetCursorPos(&cursorPos);

    return 0;
}

long WS_EDITSTRING::Realize(dword, long)
{

    if (!m_ready)
        return 0;

    if (!m_enabled)
        return 0;

    if (m_flags & 0x100)
        Layout();

    RECT_F drawRect = m_rect;

    drawRect.left = drawRect.left + (float)m_size[0] * m_scale + 4.0f;

    if (m_flags & 2)
        drawRect.top = drawRect.top + (float)m_size[1] * m_scale + 4.0f;

    if ((m_flags & 4) && g_widget)
        drawRect.top = (float)(g_widget->m_fontHeight * 2) + drawRect.top;

    drawRect.right = drawRect.right - 4.0f;

    drawRect.Floor();
    m_api->SetFontClipRect(drawRect, 0);

    if (!m_editActive && (m_flags & 0x2000))
    {
        float frameWidth = drawRect.right - drawRect.left;
        long textWidth = (long)m_api->MeasureText(0, m_text);
        drawRect.left = drawRect.left + (frameWidth - (float)textWidth) * 0.5f;
    }

    drawRect.Floor();
    m_api->DrawFontText(m_font, &drawRect, m_text + m_scroll, 0);

    drawRect.right = drawRect.right + 2.0f;
    m_api->SetFontClipRect(drawRect, 0);

    long blink = m_caretOn;

    if (m_editActive)
    {
        blink = (timeGetTime() % 500) > 250;
        m_caretOn = blink;
    }

    if (blink && m_editActive && m_inside)
    {
        char visibleText[WS_EDITSTRING_VISIBLE_TEXT_CAPACITY];

        long visibleLength = m_cursor - m_scroll;
        if (visibleLength < 0)
        {
            visibleLength = 0;
        }
        if (visibleLength >= WS_EDITSTRING_VISIBLE_TEXT_CAPACITY)
        {
            visibleLength = WS_EDITSTRING_VISIBLE_TEXT_CAPACITY - 1;
        }
        strncpy(visibleText, m_text + m_scroll, (size_t)visibleLength);
        visibleText[visibleLength] = 0;

        long textWidth = (long)m_api->MeasureText(m_font, visibleText);
        drawRect.left = (float)textWidth + drawRect.left;
        drawRect.Floor();

        m_api->DrawFontText(m_font, &drawRect, "|", 0);
    }

    return 0;
}

void WS_EDITSTRING::Layout()
{
    if (m_flags & 0x80)
    {
        if (g_widget)
            m_rect.bottom = (float)g_widget->m_fontHeight + m_rect.top;

        if (m_flags & 2)
            m_rect.bottom = (float)m_size[1] * m_scale * 2.0f + m_rect.bottom + 8.0f;

        if (m_flags & 4)
        {
            if (g_widget)
            {
                m_rect.bottom = (float)(g_widget->m_fontHeight * 2 + 4) + m_rect.bottom;
            }
        }
    }

    if (m_flags & 0x100)
    {
        m_rect.right = ((m_flags & 2) ? (float)m_size[0] * m_scale * 2.0f + 4.0f : 0.0f) + m_rect.left;

        long textWidth = (long)m_api->MeasureText(0, m_text);
        m_rect.right = (float)(textWidth + WS_EDITSTRING_TEXT_WIDTH_PADDING) + m_rect.right;
    }

    m_clip.bottom = m_rect.bottom / (float)m_size[1];
    m_clip.right = m_rect.right / (float)m_size[0];

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, (dword)m_bg, m_id, "s", sizeof(RECT_F), &m_clip);
}

long WS_EDITSTRING::ProcessMessage(LPBYTE pData)
{
    char eventText[UI_WIDGET_TEXT_CAPACITY];

    if (!pData)
        return -1;

    MESSAGE_HEAD msg = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    switch ((long)msg.type)
    {
        case MSG_ENGINE_SET_PARAMETER:
            m_limit = (long)cursor.PeekWord();

            if (m_limit < 0 || m_limit > WS_EDITSTRING_TEXT_CAPACITY)
            {
                m_limit = WS_EDITSTRING_TEXT_CAPACITY;
            }

            return 0;

        case MSG_XWINDOWS_SET_FLAGS:
            m_flags = cursor.PeekWord();
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, (dword)m_bg, m_id, "l", m_flags);
            m_editActive = (m_flags >> 11) & 1;
            Layout();
            return 0;

        case MSG_XWINDOWS_SET_RECT:
            m_clip = cursor.PeekPayloadRect();
            m_rect = cursor.PeekPayloadRect();

            m_rect.left = m_rect.left * (float)m_size[0];
            m_rect.right = m_rect.right * (float)m_size[0];
            m_rect.top = m_rect.top * (float)m_size[1];
            m_rect.bottom = m_rect.bottom * (float)m_size[1];

            Layout();
            m_rect.Floor();
            m_ready = 1;
            return 0;

        case MSG_XWINDOWS_SET_TEXT:
        {
            long length = cursor.PeekWord();
            cursor.SkipWords(1);

            if (length < 0)
            {
                length = 0;
            }
            else if (length >= (long)sizeof(eventText))
            {
                length = (long)sizeof(eventText) - 1;
            }

            memset(eventText, 0, sizeof(eventText));
            memcpy(eventText, cursor.PeekText(), length);

            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, (dword)m_bg, m_id, "s", strlen(eventText) + 1,
                                          eventText);

            m_flags |= 4;
            Layout();
            return 0;
        }

        case MSG_XWINDOWS_SET_TEXTURE:
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXTURE, (dword)m_bg, m_id, "s", cursor.PeekWord(0),
                                          cursor.PeekText(4));
            return 0;

        case MSG_XWINDOWS_SET_NOTIFY_TARGET:
            m_target = cursor.PeekWord(0);
            m_notifyHandle = cursor.PeekPointer(1);
            return 0;

        case MSG_XWINDOWS_SET_STRING:
        {
            long length = (long)cursor.PeekWord();
            cursor.SkipWords(1);

            if (length < 0)
            {
                length = 0;
            }
            else if (length >= (long)sizeof(m_text))
            {
                length = (long)sizeof(m_text) - 1;
            }

            strncpy(m_text, cursor.PeekText(), (size_t)length);
            m_text[length] = 0;

            m_cursor = 0;
            m_scroll = 0;
            m_allSelected = 0;
            m_caretOn = 1;
            return 0;
        }

        case MSG_XWINDOWS_SET_ENABLED:
            m_enabled = (long)cursor.PeekWord();
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_ENABLED, (dword)m_bg, m_id, "l", m_enabled);
            return 0;

        case MSG_XWINDOWS_SET_FONT:
            m_font = cursor.PeekWord();
            return 0;

        case MSG_XWINDOWS_GET_TEXT:
            return (dword)m_text;

        case MSG_XWINDOWS_SET_SCALE:
            memcpy(&m_scale, cursor.PeekBytes(), sizeof(m_scale));
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_SCALE, (dword)m_bg, m_id, "f", m_scale);
            Layout();
            return 0;

        case MSG_XWINDOWS_SET_BORDER_TEXTURE:
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_BORDER_TEXTURE, (dword)m_bg, m_id, "s",
                                          cursor.PeekWord(0), cursor.PeekText(4));
            return 0;
    }

    return 0;
}

void WS_EDITSTRING::AdjustScroll()
{
    char visibleText[WS_EDITSTRING_VISIBLE_TEXT_CAPACITY];

    float maxWidth = m_rect.right - m_rect.left - ((float)m_size[0] * m_scale + 8.0f);

    while (m_cursor != m_scroll)
    {
        if (m_cursor < m_scroll)
        {
            m_scroll = m_cursor;
            return;
        }

        long visibleLength = m_cursor - m_scroll;
        if (visibleLength < 0)
        {
            visibleLength = 0;
        }
        if (visibleLength >= WS_EDITSTRING_VISIBLE_TEXT_CAPACITY)
        {
            visibleLength = WS_EDITSTRING_VISIBLE_TEXT_CAPACITY - 1;
        }
        strncpy(visibleText, m_text + m_scroll, (size_t)visibleLength);
        visibleText[visibleLength] = 0;

        long textWidth = (long)m_api->MeasureText(m_font, visibleText);
        if ((float)textWidth < maxWidth)
            return;

        ++m_scroll;
    }
}

void WS_EDITSTRING::InsertChar(dword ch)
{
    long accepted = 0;

    if (m_inputMode == 2)
    {
        if (ch < '0')
            return;

        if (ch > '9')
            return;
    }
    else
    {
        if (ch > 0x1F && ch < 0x7F)
            accepted = 1;

        if (ch >= 0xC0 && ch <= 0xFF)
            accepted = 1;

        if (!accepted)
            return;
    }

    if (m_allSelected)
    {
        m_text[0] = 0;
        m_allSelected = 0;
        m_cursor = 0;
    }

    long length = (long)strlen(m_text);
    long limit = m_limit;
    if (limit > WS_EDITSTRING_TEXT_CAPACITY)
    {
        limit = WS_EDITSTRING_TEXT_CAPACITY;
    }

    if (length >= limit - 1)
    {
        return;
    }

    if (m_cursor != length)
    {
        if (m_cursor < WS_EDITSTRING_TEXT_CAPACITY - 1)
        {
            for (long textIndex = WS_EDITSTRING_TEXT_CAPACITY - 1; textIndex > m_cursor; --textIndex)
                m_text[textIndex] = m_text[textIndex - 1];
        }

        m_text[m_cursor] = (char)ch;
    }
    else
    {
        m_text[length] = (char)ch;
        m_text[length + 1] = 0;
    }

    ++m_cursor;

    AdjustScroll();
}

void WS_EDITSTRING::KeyPress(dword key)
{
    switch (key)
    {
        case VK_DELETE:
        {
            if (m_allSelected)
            {
                m_text[0] = 0;
                m_allSelected = 0;
            }

            long length = (long)strlen(m_text);

            if (length <= 0)
                return;

            if (m_cursor >= length)
                return;

            memcpy(m_text + m_cursor, m_text + m_cursor + 1, sizeof(m_text) - 2 - m_cursor);
            break;
        }
        case VK_LEFT:
            m_allSelected = 0;

            if (m_cursor > 0)
            {
                --m_cursor;
                AdjustScroll();
            }

            break;

        case VK_RIGHT:
            m_allSelected = 0;

            if (m_cursor < (long)strlen(m_text))
            {
                ++m_cursor;
                AdjustScroll();
            }

            break;

        case VK_UP:
        case VK_DOWN:
            m_allSelected = 0;
            break;

        case VK_RETURN:
            if (m_notifyHandle)
                (VAPI_SEND_MESSAGE_OF(m_notifyHandle))(m_notifyHandle, MSG_XWINDOWS_EDIT_SUBMIT, m_target, m_id, "s",
                                                       strlen(m_text) + 1, m_text);
            break;

        case VK_HOME:
            m_allSelected = 0;
            m_cursor = 0;
            m_scroll = 0;
            AdjustScroll();
            break;

        case VK_END:
            m_allSelected = 0;
            m_cursor = (long)strlen(m_text);
            AdjustScroll();
            break;

        case VK_BACK:
        {
            if (m_allSelected)
            {
                m_text[0] = 0;
                m_allSelected = 0;
                m_cursor = 0;
            }

            long length = (long)strlen(m_text);

            if (length < 0)
                return;

            if (m_cursor <= 0)
                return;

            if (m_cursor != length)
            {
                memcpy(m_text + m_cursor - 1, m_text + m_cursor, sizeof(m_text) - 1 - m_cursor);
            }
            else
            {
                m_text[length - 1] = 0;
            }

            --m_cursor;

            AdjustScroll();
            break;
        }
    }
}

long WS_EDITSTRING::ProcessMessage(dword msg, dword wparam, dword lparam)
{

    POINT cursorPos;
    GetCursorPos(&cursorPos);

    if (!m_ready)
        return 0;

    if (!m_enabled)
        return 0;

    switch (msg)
    {
        case WM_KEYDOWN:
            if (m_editActive && m_inside)
            {
                KeyPress(wparam);
                m_caretOn = 1;
            }
            break;

        case WM_CHAR:
            if (m_editActive && m_inside)
            {
                InsertChar(wparam);
                m_caretOn = 1;
            }
            break;

        case WM_LBUTTONDOWN:
            m_inside = m_rect.IsInside(cursorPos.x, cursorPos.y);
            break;
    }

    return 0;
}
