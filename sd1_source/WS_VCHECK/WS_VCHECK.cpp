#include <windows.h>
#include <math.h>
#include <string.h>
#include "message_text.h"
#include "WS_VCHECK.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "message_cursor.h"

static ENGINE_FONT_DATA *g_widget = 0;

WS_VCHECK::WS_VCHECK()
{
    m_id = 0;
    m_unused08 = 0;
    m_visible = 0;
    memset(m_pad, 0, sizeof(m_pad));
    m_api = 0;
    m_service = 0;
    memset(m_face, 0, sizeof(m_face));
    m_font = 0;
    m_fontDim = 0;
    m_count = 0;
    m_current = 0;
    memset(m_data, 0, sizeof(m_data));
    memset(m_pos, 0, sizeof(m_pos));
    memset(m_checked, 0, sizeof(m_checked));
    memset(&m_area, 0, sizeof(m_area));
    memset(&m_clip, 0, sizeof(m_clip));
    m_rowHeight = 0.0f;
    m_bg = 0;
    m_flags = 0;
    m_texture = INVALID_TEXTURE;
    m_lastWidth = 0.0f;
    m_target = 0;
    m_handle = 0;
}

BOOL WS_VCHECK::Init(void *api)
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
    m_current = 0;
    m_flags = 0;
    m_lastWidth = 0.0f;
    memset(&m_area, 0, sizeof(m_area));
    memset(&m_clip, 0, sizeof(m_clip));
    memset(m_pos, 0, sizeof(m_pos));

    g_widget = (ENGINE_FONT_DATA *)m_api->GetFont(0);

    if (!g_widget)
        return 0;

    long size[2];
    m_api->GetScreenSize(size);
    m_rowHeight = size[0] * 0.0027;

    m_api->SetWatcher(1, m_id, 2);

    m_bg = (void *)m_api->CreateEntityDefault("ws_background", 0x40, 0);

    m_font = m_api->LoadFont("sle\\font12_black.tf", "sle\\_font_workv2.tff");
    m_fontDim = m_api->LoadFont("sle\\font12_gray.tf", "sle\\_font_workv2.tff");

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FONT, (dword)m_bg, m_id, "ll", 0, m_font);

    memset(m_face, 0, sizeof(m_face));

    for (int i = 0; i < (int)(TEXTURED_QUAD_FACE_COUNT); ++i)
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

    m_current = 0;
    Layout(0);

    memset(m_checked, 0, sizeof(m_checked));

    return 1;
}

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
    RECT_F rect = m_area;
    m_api->SetFontClipRect(rect, 0);

    if (!g_widget)
        return;

    for (long i = 0; i < m_count; ++i)
    {
        m_api->MeasureText(m_font, (const char *)&m_data[i]);

        rect = m_pos[i];
        rect.left = rect.left + 10.0f;

        if (m_checked[i])
        {
            Layout(i);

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

long WS_VCHECK::Realize(dword deltaTime, long viewportCode)
{

    DrawList();
    return 0;
}

long WS_VCHECK::ProcessMessage(dword msg, dword wparam, dword lparam)
{

    if (msg != WM_LBUTTONUP)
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

long WS_VCHECK::ProcessMessage(LPBYTE pData)
{
    long size[2];
    MESSAGE_HEAD head;
    char text[UI_WIDGET_TEXT_CAPACITY];
    dword list[WS_SELECTION_ITEM_COUNT];

    if (!pData)
        return -1;

    head = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    switch (head.type)
    {
        case MSG_XWINDOWS_GET_VALUE:
        {
            if (!m_handle)
                return 0;

            long checkedCount = 0;

            for (long i = 0; i < m_count; ++i)
            {
                if (m_checked[i])
                {
                    list[checkedCount] = i;
                    ++checkedCount;
                }
            }

            (VAPI_SEND_MESSAGE_OF(m_handle))(m_handle, MSG_XWINDOWS_NOTIFY_STATE, m_target, m_id, "lsl", checkedCount,
                                             checkedCount * 4, list, m_api);
            return 0;
        }

        case MSG_XWINDOWS_NOTIFY_STATE:
        {
            long count = (long)cursor.PeekWord();
            cursor.SkipWords(1);
            cursor.SkipWords(1);
            if (count > WS_SELECTION_ITEM_COUNT)
            {
                count = WS_SELECTION_ITEM_COUNT;
            }
            if (count < 0)
            {
                count = 0;
            }

            for (long i = 0; i < count; ++i)
            {
                dword checked = cursor.PeekWord();
                cursor.SkipWords(1);

                if (checked)
                    m_checked[i] = 1;
                else
                    m_checked[i] = 0;
            }
            return 0;
        }

        case MSG_XWINDOWS_SET_NOTIFY_TARGET:
            m_target = cursor.PeekWord(0);
            m_handle = cursor.PeekPointer(1);
            return 0;

        case MSG_XWINDOWS_SET_FLAGS:
            m_flags = cursor.PeekWord();
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, (dword)m_bg, m_id, "l", m_flags);
            return 0;

        case MSG_XWINDOWS_SET_RECT:
        {
            cursor.SkipWords(1);
            m_clip = cursor.PeekRect();
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, (dword)m_bg, m_id, "s", sizeof(RECT_F),
                                          &m_clip);

            m_api->GetScreenSize(size);

            m_area = m_clip;
            m_area.left = m_area.left * (float)size[0];
            m_area.right = m_area.right * (float)size[0];
            m_area.top = m_area.top * (float)size[1];
            m_area.bottom = m_area.bottom * (float)size[1];
            m_area.Floor();
            return 0;
        }

        case MSG_XWINDOWS_SET_TEXT:
        {
            long length = (long)cursor.PeekWord();
            cursor.SkipWords(1);

            CopyMessageText(text, sizeof(text), cursor.PeekText(), length);

            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, (dword)m_bg, m_id, "s", strlen(text) + 1, text);
            return 0;
        }

        case MSG_XWINDOWS_SET_STRING:
        {
            if (m_count >= WS_SELECTION_ITEM_COUNT)
                return 0;

            long length = (long)cursor.PeekWord();
            cursor.SkipWords(1);

            CopyMessageText(m_data[m_count], sizeof(m_data[m_count]), cursor.PeekText(), length);

            m_pos[m_count].left = m_rowHeight + m_area.left;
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

                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_AREA, (dword)m_bg, m_id, "s", sizeof(RECT_F),
                                              &m_area);
            }

            if (m_flags & 0x100)
            {
                long width = (long)m_api->MeasureText(m_font, (const char *)&m_data[m_count - 1]);

                if ((float)width > m_lastWidth)
                {
                    m_lastWidth = (float)width;
                    m_area.right = (float)width + m_area.left + 20.0f;

                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_AREA, (dword)m_bg, m_id, "s", sizeof(RECT_F),
                                                  &m_area);

                    for (long i = 0; i < m_count; ++i)
                    {
                        m_pos[i].left = m_rowHeight + m_area.left;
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

    WS_VCHECK *item = new WS_VCHECK;

    if (!item)
        return 0;

    item->m_count = 0;
    item->m_handle = 0;
    item->m_current = 0;
    item->m_lastWidth = 0;

    return item;
}
