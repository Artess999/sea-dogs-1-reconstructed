#include <windows.h>
#include <math.h>
#include <string.h>
#include "WS_VMENU.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "message_cursor.h"

// The engine object the module registers itself with: api slot 0x34 in Init.
// DrawList refuses to run until it is set.
static ENGINE_FONT_DATA *g_widget = 0;

// vapi slot 0xB8 takes the interface pointer as its first stack argument and a
// printf-style format ("l", "ll", "s", "lsl"); it is reached through the
// interface's own table, not as a thiscall member.
// The slot as the reference reaches it: one indirection to the interface's
// table, then the entry.

BOOL WS_VMENU::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);

    if (!m_service)
        return 0;

    m_visible = 1;
    m_font = 0;
    m_count = 0;

    g_widget = (ENGINE_FONT_DATA *)m_api->GetFont(0);

    if (!g_widget)
        return 0;

    long size[2];
    m_api->GetScreenSize(size);
    m_rowHeight = size[0] * 0.0027;

    m_api->SetWatcher(1, m_id, 2);

    m_bg = (void *)m_api->CreateEntityDefault("ws_background", 0x40, 0);

    m_font = 0;
    m_fontDim = 1;

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38C, (dword)m_bg, m_id, "ll", 0, 0);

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

    m_texture = m_service->LoadTextureResource((dword) "sline.tf");

    return 1;
}

// The i-th row's six faces, laid out from the row's screen box.
void WS_VMENU::Layout(long index)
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

void WS_VMENU::DrawList()
{
    RECT_F rect = m_area;
    m_api->SetFontClipRect(rect, 0);

    if (!g_widget)
        return;

    for (long i = 0; i < m_count; ++i)
    {
        m_api->MeasureText(m_font, (const char *)&m_data[i]);

        rect = m_pos[i];
        rect.left = rect.left + 10.0f;

        if (i == m_current)
        {
            dword old;
            dword state = m_service->GetRenderState(RENDER_STATE_ZFUNC, (dword)&old);
            m_service->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_ALWAYS);

            m_service->DrawProjectedTriangles((dword)&m_face[0], m_texture);
            m_service->DrawProjectedTriangles((dword)&m_face[3], m_texture);

            if (!state)
                m_service->SetRenderState(RENDER_STATE_ZFUNC, old);

            m_api->DrawFontText(m_font, &rect, (const char *)&m_data[i], 0);
        }
        else
        {
            m_api->DrawFontText(m_fontDim, &rect, (const char *)&m_data[i], 0);
        }
    }
}

// Slot 4.
long WS_VMENU::Realize(dword a, long b)
{

    DrawList();
    return 0;
}

// Slot 5: the pointer drives the selection. A button up inside a row selects it
// and tells the owner (0x38D for the left button, 0x38F for the right); a move
// only tracks the row under the pointer, clearing the selection outside.
long WS_VMENU::ProcessMessage(dword msg, dword wparam, dword lparam)
{

    switch (msg)
    {
        case WM_LBUTTONUP:
        case WM_RBUTTONUP:
        {
            m_current = -1;

            long x = (long)(lparam & 0xFFFF);
            long y = (long)(lparam >> 16);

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

                m_current = i;
                break;
            }

            if (m_current >= 0)
                Layout(m_current);

            if (m_handle && m_current >= 0)
                (VAPI_SEND_MESSAGE_OF(m_handle))(m_handle, (msg == WM_LBUTTONUP) ? 0x38D : 0x38F, m_target, m_id, "ll",
                                                 m_current, m_api);

            break;
        }

        case WM_MOUSEMOVE:
        {
            m_current = -1;

            long x = (long)(lparam & 0xFFFF);
            long y = (long)(lparam >> 16);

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

                m_current = i;
                break;
            }

            if (m_current >= 0)
                Layout(m_current);

            break;
        }
    }

    return 0;
}

// The six handlers (0x385, 0x387, 0x388, 0x38A, 0x38B, 0x392) the widget
// answers, in the reference's emission order: 0x38A, 0x385, 0x387, 0x388,
// 0x392, 0x38B.
long WS_VMENU::ProcessMessage(LPBYTE pData)
{
    long size[2];
    MESSAGE_HEAD msg;
    char text[0x104];

    if (!pData)
        return -1;

    msg = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_CURSOR_PTR cursor = {&((MESSAGE_CURSOR *)pData)->payload.word.word0};

    switch (msg.type)
    {
        case 0x38A:
            m_target = cursor.words[0];
            m_handle = cursor.pointers[1];
            return 0;

        case 0x385:
            m_flags = *cursor.words;
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, (dword)m_bg, m_id, "l", m_flags);
            return 0;

        case 0x387:
        {
            m_clip = cursor.rectPayload->rect;
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, (dword)m_bg, m_id, "s", 0x10, &m_clip);

            m_api->GetScreenSize(size);

            m_area = m_clip;
            m_area.left = m_area.left * (float)size[0];
            m_area.right = m_area.right * (float)size[0];
            m_area.top = m_area.top * (float)size[1];
            m_area.bottom = m_area.bottom * (float)size[1];
            m_area.Floor();
            return 0;
        }

        case 0x388:
        {
            long len = (long)*cursor.words++;

            if (len >= 0x104)
                len = 0x103;

            memset(text, 0, sizeof(text));
            memcpy(text, cursor.text, len);

            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, (dword)m_bg, m_id, "s", strlen(text) + 1, text);
            return 0;
        }

        case 0x392:
            m_count = 0;
            return 0;

        case 0x38B:
        {
            if (m_count >= 0x40)
                return 0;

            long len = (long)*cursor.words++;

            memset(&m_data[m_count], 0, 0x40);

            if (len >= 0x40)
                len = 0x3F;

            memcpy(&m_data[m_count], cursor.text, len);

            m_pos[m_count].left = m_area.left + m_rowHeight;
            m_pos[m_count].right = m_area.right - m_rowHeight;

            long fontHeight = g_widget->m_fontHeight;

            m_pos[m_count].top = (float)((fontHeight + 4) * m_count) + m_area.top + 4.0f;
            m_pos[m_count].bottom = (float)fontHeight + m_pos[m_count].top + 4.0f;

            if (m_flags & 4)
            {
                m_pos[m_count].top = (float)(fontHeight + fontHeight) + m_pos[m_count].top;
                m_pos[m_count].bottom = (float)(fontHeight + fontHeight) + m_pos[m_count].bottom;
            }

            ++m_count;

            if (m_flags & 0x80)
            {
                m_area.bottom = (float)((fontHeight + 4) * m_count) + m_area.top + 4.0f;

                if (m_flags & 4)
                    m_area.bottom = (float)(fontHeight + fontHeight) + m_area.bottom;

                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x386, (dword)m_bg, m_id, "s", 0x10, &m_area);
            }

            if (m_flags & 0x100)
            {
                long width = (long)m_api->MeasureText(m_font, (const char *)&m_data[m_count - 1]);

                if ((float)width > m_lastWidth)
                {
                    m_lastWidth = (float)width;
                    m_area.right = (float)width + m_area.left + 20.0f;

                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x386, (dword)m_bg, m_id, "s", 0x10, &m_area);

                    for (long i = 0; i < m_count; ++i)
                    {
                        m_pos[i].left = m_area.left + m_rowHeight;
                        m_pos[i].right = m_area.right - m_rowHeight;
                    }
                }
            }

            Layout(m_current);
            break;
        }
    }

    return 0;
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{

    WS_VMENU *item = new WS_VMENU;

    if (!item)
        return 0;

    item->m_count = 0;
    item->m_handle = 0;

    return item;
}
