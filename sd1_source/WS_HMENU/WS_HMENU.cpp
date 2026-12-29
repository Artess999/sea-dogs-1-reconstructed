#include <windows.h>
#include <string.h>
#include "WS_HMENU.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "message_cursor.h"

// The row height the module caches from the screen width in Init.
static float g_rowHeight = 0;

// vapi slot 0xB8: the cdecl command/event entry, api as its first stack
// argument. Same shape the other WS modules use.

__declspec(dllexport) Entity *CreateEntity(char *name)
{

    WS_HMENU *item = new WS_HMENU;

    if (!item)
        return 0;

    item->m_texture = INVALID_TEXTURE;
    item->m_target = -1;

    return item;
}

// The six-vertex box for one row. The reference zeroes the whole array and
// then fills every vertex: same u/v/colour values for all six, and the
// rectangle's corners in the order the two triangles need them.
void __fastcall SetBox(RECT_F rect, WS_BOX *box)
{
    memset(box, 0, sizeof(*box));

    for (int i = 0; i < 6; ++i)
    {
        box->face[i].color = 0x0FFFFFF;
        box->face[i].back = 0xFF000000;
        box->face[i].v = 0.5f;
        box->face[i].u = 0.99999f;
    }

    box->face[0].x = rect.left;
    box->face[0].y = rect.top;
    box->face[0].a = 0;
    box->face[0].b = 0;

    box->face[1].x = rect.left;
    box->face[1].y = rect.bottom;
    box->face[1].a = 0;
    box->face[1].b = 1;

    box->face[2].x = rect.right;
    box->face[2].y = rect.top;
    box->face[2].a = 1;
    box->face[2].b = 0;

    box->face[3].x = rect.right;
    box->face[3].y = rect.top;
    box->face[3].a = 1;
    box->face[3].b = 0;

    box->face[4].x = rect.left;
    box->face[4].y = rect.bottom;
    box->face[4].a = 0;
    box->face[4].b = 1;

    box->face[5].x = rect.right;
    box->face[5].y = rect.bottom;
    box->face[5].a = 1;
    box->face[5].b = 1;
}

BOOL WS_HMENU::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);

    if (!m_service)
        return 0;

    m_visible = 1;

    memset(m_rows, 0, sizeof(m_rows));

    m_count = 0;

    m_api->GetScreenSize(m_size);

    m_21F4 = 1;

    g_rowHeight = (float)m_size[0] * 0.00125f;

    m_21D0 = 0;
    m_ready = 0;
    m_texture = INVALID_TEXTURE;
    m_handle = 0;
    m_current = -1;

    m_widget = (ENGINE_FONT_DATA *)m_api->GetFont(0);

    if (!m_widget)
        return 0;

    m_height = (float)m_widget->m_fontHeight;

    m_bg = (long)m_api->CreateEntityDefault("ws_background", 0x40, 0);

    m_flags = 0;

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, (dword)m_bg, -1, "l", 0);

    m_texture = m_service->LoadTextureResource((dword) "sline.tf");

    m_api->SetWatcher(1, m_id, 0);

    return 1;
}

// Realize only refreshes the cursor position the engine keeps.
long WS_HMENU::Execute(dword delta)
{

    POINT point;
    GetCursorPos(&point);

    return 0;
}

// Draw the bar: the background quad for the whole rectangle, then every row,
// the selected one with its own highlight box.
long WS_HMENU::Realize(dword a, long b)
{

    if (!m_ready)
        return 0;

    RECT_F rect = m_rect;
    rect.top = m_top;

    m_api->SetFontClipRect(rect, 0);

    for (long i = 0; i < m_count; ++i)
    {
        rect.left = m_rows[i].x;

        if (m_current == i)
        {
            RECT_F box;

            box.left = m_rows[i].x - 4.0f;
            box.right = box.left + m_rows[i].width + 4.0f;
            box.top = rect.top - 1.0f;
            box.bottom = box.top + m_height + 1.0f;

            dword old;
            dword state = m_service->GetRenderState(RENDER_STATE_ZFUNC, (dword)&old);
            m_service->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_ALWAYS);

            WS_BOX quad;
            SetBox(box, &quad);

            m_service->DrawProjectedTriangles((dword)&quad.face[0], m_texture);
            m_service->DrawProjectedTriangles((dword)&quad.face[3], m_texture);

            if (!state)
                m_service->SetRenderState(RENDER_STATE_ZFUNC, old);
        }

        dword style = 1;

        if (m_current == i)
            style = 0;

        m_api->DrawFontText(style, &rect, m_rows[i].text, 0);
    }

    return 0;
}

// Recompute the row origins from the rectangle the engine sent with 0x387 and
// publish the normalised clip rectangle back with a 0x387 command.
void WS_HMENU::Layout()
{
    if ((m_flags & 0x80) && m_widget)
        m_rect.bottom = (float)(m_widget->m_fontHeight * 2) + m_rect.top;

    m_top = m_rect.top;

    if (m_flags & 2)
        m_top += (double)m_size[1] * 0.0027 + 4.0;

    if ((m_flags & 4) && m_widget)
        m_top = (float)(m_widget->m_fontHeight * 2) + m_top;

    float x = m_rect.left + ((m_flags & 2) ? (double)m_size[0] * 0.0027 + 4.0 : 0.0);

    for (long i = 0; i < m_count; ++i)
    {
        m_rows[i].x = x;
        long textWidth = (long)m_api->MeasureText(0, m_rows[i].text);
        m_rows[i].width = (float)textWidth;
        x = m_rows[i].width + x + 8.0f;
    }

    if (m_flags & 0x100)
        m_rect.right = x;

    m_clip.left = m_rect.left / (float)m_size[0];
    m_clip.top = m_rect.top / (float)m_size[1];
    m_clip.right = m_rect.right / (float)m_size[0];
    m_clip.bottom = m_rect.bottom / (float)m_size[1];

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, (dword)m_bg, m_id, "s", 0x10, &m_clip);
}

// The six handlers (0x385, 0x387, 0x388, 0x38A, 0x38B) the bar answers.
long WS_HMENU::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return -1;

    MESSAGE_HEAD msg = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_CURSOR_PTR cursor = {&((MESSAGE_CURSOR *)pData)->payload.word.word0};
    char text[0x104];

    switch (msg.type)
    {
        case 0x38A:
            m_target = cursor.words[0];
            m_handle = cursor.pointers[1];
            break;

        case 0x38B:
        {
            if (m_count + 1 >= 0x20)
                break;

            long len = *cursor.words++;

            strncpy(m_rows[m_count].text, cursor.text, len);
            m_rows[m_count].text[len] = 0;

            ++m_count;

            Layout();
            break;
        }

        case 0x385:
            m_flags = *cursor.words;
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, (dword)m_bg, m_id, "l", m_flags);
            Layout();
            break;

        case 0x387:
        {
            m_rect = cursor.rectPayload->rect;

            m_rect.left = m_rect.left * (float)m_size[0];
            m_rect.right = m_rect.right * (float)m_size[0];
            m_rect.top = m_rect.top * (float)m_size[1];
            m_rect.bottom = m_rect.bottom * (float)m_size[1];

            Layout();
            m_rect.Floor();
            m_ready = 1;
            break;
        }

        case 0x388:
        {
            long len = *cursor.words++;

            if (len >= 0x104)
                len = 0x103;

            memset(text, 0, sizeof(text));
            memcpy(text, cursor.text, len);

            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, (dword)m_bg, m_id, "s", strlen(text) + 1, text);

            m_flags |= 4;
            Layout();
            break;
        }
    }

    return 0;
}

// The pointer drives the selection: a movement tracks the row under the
// cursor, a press inside it arms the bar and a release inside the selected
// row tells the owner (0x38D).
long WS_HMENU::ProcessMessage(dword msg, dword wparam, dword lparam)
{

    POINT point;
    GetCursorPos(&point);

    if (!m_ready)
        return 0;

    switch (msg)
    {
        case WM_MOUSEMOVE:
        {
            long index = 0;

            for (;;)
            {
                if (index >= m_count)
                {
                    index = -1;
                    break;
                }

                if ((float)point.x >= m_rows[index].x && (float)point.x <= m_rows[index].x + m_rows[index].width
                    && (float)point.y >= m_top && (float)point.y <= m_top + m_height)
                    break;

                ++index;
            }

            m_inside = 0;

            if (m_pressed && m_current == index && index >= 0)
                m_inside = 1;
            else
                m_current = index;

            break;
        }

        case WM_LBUTTONDOWN:
        {
            long index = 0;

            for (;;)
            {
                if (index >= m_count)
                {
                    index = -1;
                    break;
                }

                if ((float)point.x >= m_rows[index].x && (float)point.x <= m_rows[index].x + m_rows[index].width
                    && (float)point.y >= m_top && (float)point.y <= m_top + m_height)
                    break;

                ++index;
            }

            if (index == m_current)
            {
                m_inside = 1;
                m_pressed = 1;
            }

            break;
        }

        case WM_LBUTTONUP:
        {
            long index;

            for (index = 0; index < m_count; ++index)
            {
                if ((float)point.x < m_rows[index].x)
                    continue;
                if ((float)point.x > m_rows[index].x + m_rows[index].width)
                    continue;
                if ((float)point.y < m_top)
                    continue;
                if ((float)point.y > m_top + m_height)
                    continue;

                if (index >= 0 && index == m_current && m_handle)
                    (VAPI_SEND_MESSAGE_OF(m_handle))(m_handle, 0x38D, m_target, m_id, "l", index);
                break;
            }

            m_inside = 0;
            m_pressed = 0;

            break;
        }
    }

    return 0;
}
