#include <windows.h>
#include <string.h>
#include "WS_EDITSTRING.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "message_cursor.h"

// The engine widget the caption font is measured from; Init caches it and the
// screen-scaled row height next to it.
static ENGINE_FONT_DATA *g_widget = 0;
static float g_rowHeight = 0;

// vapi slot 0xB8: the cdecl command/event entry, api as its first stack
// argument. Same shape the other WS modules use.

__declspec(dllexport) Entity *CreateEntity(char *name)
{

    WS_EDITSTRING *control = new WS_EDITSTRING;

    if (!control)
        return 0;

    control->unk_10DC = -1;
    control->m_target = -1;

    return control;
}

BOOL WS_EDITSTRING::Init(void *api)
{
    m_api = (VAPI *)api;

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

    memset(m_text, 0, sizeof(m_text));

    m_limit = 0x1000;

    g_widget = (ENGINE_FONT_DATA *)m_api->GetFont(0);

    m_bg = (long)m_api->CreateEntityDefault("ws_background", m_type - 1, 0);

    m_scale = 0.0027f;

    m_flags = 0;

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, (dword)m_bg, -1, "l", 0);

    m_api->SetWatcher(1, m_id, 2);

    return 1;
}

// Realize only refreshes the cursor position the engine keeps.
long WS_EDITSTRING::Execute(dword delta)
{

    POINT cursorPos;
    GetCursorPos(&cursorPos);

    return 0;
}

// Draw: the frame rectangle, then the visible caption, then the caret line.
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
        char visibleText[0x200];

        strncpy(visibleText, m_text + m_scroll, m_cursor - m_scroll);
        visibleText[m_cursor - m_scroll] = 0;

        long textWidth = (long)m_api->MeasureText(m_font, visibleText);
        drawRect.left = (float)textWidth + drawRect.left;
        drawRect.Floor();

        m_api->DrawFontText(m_font, &drawRect, "|", 0);
    }

    return 0;
}

// Recompute the frame height and the normalized clip rectangle, then publish
// it with a 0x387 command.
void WS_EDITSTRING::Layout()
{
    if (m_flags & 0x80)
    {
        if (g_widget)
            m_rect.bottom = (float)g_widget->m_fontHeight + m_rect.top;

        if (m_flags & 2)
            m_rect.bottom = (float)m_size[1] * m_scale * 2.0f + m_rect.bottom + 8.0f;

        if (m_flags & 4)
            m_rect.bottom = (float)(g_widget->m_fontHeight * 2 + 4) + m_rect.bottom;
    }

    if (m_flags & 0x100)
    {
        m_rect.right = ((m_flags & 2) ? (float)m_size[0] * m_scale * 2.0f + 4.0f : 0.0f) + m_rect.left;

        long textWidth = (long)m_api->MeasureText(0, m_text);
        m_rect.right = (float)(textWidth + 0x12) + m_rect.right;
    }

    m_clip.bottom = m_rect.bottom / (float)m_size[1];
    m_clip.right = m_rect.right / (float)m_size[0];

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, (dword)m_bg, m_id, "s", 0x10, &m_clip);
}

long WS_EDITSTRING::ProcessMessage(LPBYTE pData)
{
    char eventText[0x104];

    if (!pData)
        return -1;

    MESSAGE_HEAD msg = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_CURSOR_PTR cursor = {&((MESSAGE_CURSOR *)pData)->payload.word.word0};

    switch ((long)msg.type)
    {
        case 0x0D:
            m_limit = (long)*cursor.words;

            if (m_limit < 0)
                m_limit = 0x1000;

            return 0;

        case 0x385:
            m_flags = *cursor.words;
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, (dword)m_bg, m_id, "l", m_flags);
            m_editActive = (m_flags >> 11) & 1;
            Layout();
            return 0;

        case 0x387:
            m_clip = cursor.rectPayload->rect;
            m_rect = cursor.rectPayload->rect;

            m_rect.left = m_rect.left * (float)m_size[0];
            m_rect.right = m_rect.right * (float)m_size[0];
            m_rect.top = m_rect.top * (float)m_size[1];
            m_rect.bottom = m_rect.bottom * (float)m_size[1];

            Layout();
            m_rect.Floor();
            m_ready = 1;
            return 0;

        case 0x388:
        {
            long len = *cursor.words++;

            if (len >= 0x104)
                len = 0x103;

            memset(eventText, 0, sizeof(eventText));
            memcpy(eventText, cursor.text, len);

            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, (dword)m_bg, m_id, "s", strlen(eventText) + 1, eventText);

            m_flags |= 4;
            Layout();
            return 0;
        }

        case 0x389:
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x389, (dword)m_bg, m_id, "s", cursor.words[0], cursor.text + 4);
            return 0;

        case 0x38A:
            m_target = cursor.words[0];
            m_notifyHandle = cursor.pointers[1];
            return 0;

        case 0x38B:
        {
            long len = (long)*cursor.words++;

            strncpy(m_text, cursor.text, len);
            m_text[len] = 0;

            m_cursor = 0;
            m_scroll = 0;
            m_allSelected = 0;
            m_caretOn = 1;
            return 0;
        }

        case 0x398:
            m_enabled = (long)*cursor.words;
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x398, (dword)m_bg, m_id, "l", m_enabled);
            return 0;

        case 0x38C:
            m_font = *cursor.words;
            return 0;

        case 0x390:
            return (dword)m_text;

        case 0x399:
            memcpy(&m_scale, cursor.words, sizeof(m_scale));
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x399, (dword)m_bg, m_id, "f", m_scale);
            Layout();
            return 0;

        case 0x39A:
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x39A, (dword)m_bg, m_id, "s", cursor.words[0], cursor.text + 4);
            return 0;
    }

    return 0;
}

// Slide the visible window right until the caret fits inside the frame.
void WS_EDITSTRING::AdjustScroll()
{
    char visibleText[0x200];

    float maxWidth = m_rect.right - m_rect.left - ((float)m_size[0] * m_scale + 8.0f);

    while (m_cursor != m_scroll)
    {
        if (m_cursor < m_scroll)
        {
            m_scroll = m_cursor;
            return;
        }

        strncpy(visibleText, m_text + m_scroll, m_cursor - m_scroll);
        visibleText[m_cursor - m_scroll] = 0;

        long textWidth = (long)m_api->MeasureText(m_font, visibleText);
        if ((float)textWidth < maxWidth)
            return;

        ++m_scroll;
    }
}

// Accept a typed character (digits only in the numeric input mode) and insert
// it at the caret.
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

    long len = (long)strlen(m_text);

    if (len >= m_limit - 1)
        return;

    if (m_cursor != len)
    {
        if (m_cursor < 0xFFF)
        {
            for (long textIndex = 0xFFF; textIndex > m_cursor; --textIndex)
                m_text[textIndex] = m_text[textIndex - 1];
        }

        m_text[m_cursor] = (char)ch;
    }
    else
    {
        m_text[len] = (char)ch;
        m_text[len + 1] = 0;
    }

    ++m_cursor;

    AdjustScroll();
}

// Keyboard handling for the control: backspace, delete, the arrows, home/end
// and the "return the text" event.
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

            long len = (long)strlen(m_text);

            if (len <= 0)
                return;

            if (m_cursor >= len)
                return;

            memcpy(m_text + m_cursor, m_text + m_cursor + 1, 0xFFE - m_cursor);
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
                (VAPI_SEND_MESSAGE_OF(m_notifyHandle))(m_notifyHandle, 0x393, m_target, m_id, "s", strlen(m_text) + 1,
                                                       m_text);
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

            long len = (long)strlen(m_text);

            if (len < 0)
                return;

            if (m_cursor <= 0)
                return;

            if (m_cursor != len)
            {
                memcpy(m_text + m_cursor - 1, m_text + m_cursor, 0xFFF - m_cursor);
            }
            else
            {
                m_text[len - 1] = 0;
            }

            --m_cursor;

            AdjustScroll();
            break;
        }
    }
}

// Slot 5: the mouse press arms the control, then the keyboard events feed it.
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
