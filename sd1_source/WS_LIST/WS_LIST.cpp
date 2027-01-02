#include <windows.h>
#include <string.h>
#include "ui_types.h"
#include "WS_LIST.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "message_cursor.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{

    WS_LIST *item = new WS_LIST;

    if (!item)
        return 0;

    item->m_count = 0;
    item->m_owner = 0;
    item->m_bg = -1;
    item->m_enabled = 1;

    return item;
}

WS_LIST::WS_LIST()
{
    m_id = 0;
    m_unused08 = 0;
    m_visible = 0;
    memset(m_pad, 0, sizeof(m_pad));
    m_api = 0;
    m_service = 0;
    m_texGray = INVALID_TEXTURE;
    m_selected = -1;
    memset(m_faceNormal, 0, sizeof(m_faceNormal));
    memset(m_faceSelected, 0, sizeof(m_faceSelected));
    m_font = 0;
    m_fontDim = 0;
    m_count = 0;
    m_hover = -1;
    m_visibleRows = 0;
    m_first = 0;
    memset(m_items, 0, sizeof(m_items));
    memset(m_rowRects, 0, sizeof(m_rowRects));
    memset(&m_rect, 0, sizeof(m_rect));
    memset(&m_normRect, 0, sizeof(m_normRect));
    m_rowHeight = 0.0f;
    m_bg = -1;
    m_flags = 0;
    m_texNormal = INVALID_TEXTURE;
    m_unused25C = 0;
    m_notifyId = 0;
    m_owner = 0;
    m_dragY = 0;
    m_dragScroll = 0;
    m_texArrowUp = INVALID_TEXTURE;
    m_texArrowDn = INVALID_TEXTURE;
    memset(&m_upRect, 0, sizeof(m_upRect));
    memset(&m_downRect, 0, sizeof(m_downRect));
    memset(m_arrowUpFace, 0, sizeof(m_arrowUpFace));
    memset(m_arrowDnFace, 0, sizeof(m_arrowDnFace));
    m_scrollUpPressed = 0;
    m_scrollDnPressed = 0;
    m_repeatCounter = 0;
    m_delayCounter = 0;
    m_inside = 0;
    m_enabled = 1;
    m_widget = 0;
}

BOOL WS_LIST::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);

    if (!m_service)
        return 0;

    m_visible = 1;
    m_inside = 0;
    m_font = 0;
    m_count = 0;

    m_widget = (ENGINE_FONT_DATA *)m_api->GetFont(0);

    if (!m_widget)
        return 0;

    m_first = 0;
    m_repeatCounter = 0;
    m_scrollUpPressed = 0;
    m_scrollDnPressed = 0;
    m_selected = -1;
    m_dragScroll = 0;
    m_flags = 0;
    m_hover = -1;
    m_visibleRows = 0;
    memset(&m_rect, 0, sizeof(m_rect));
    memset(&m_normRect, 0, sizeof(m_normRect));
    memset(&m_upRect, 0, sizeof(m_upRect));
    memset(&m_downRect, 0, sizeof(m_downRect));
    memset(m_rowRects, 0, sizeof(m_rowRects));

    long size[2];
    m_api->GetScreenSize(size);
    m_rowHeight = size[0] * 0.0027;

    m_api->SetWatcher(1, m_id, 0);

    m_bg = m_api->CreateEntityDefault("ws_background", 0x40, 0);

    m_fontDim = 1;
    m_font = 0;

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FONT, m_bg, m_id, "ll", 0, 0);

    memset(m_faceNormal, 0, sizeof(m_faceNormal));

    for (int i = 0; i < (int)(TEXTURED_QUAD_FACE_COUNT); ++i)
    {
        m_faceNormal[i].color = 0x00FFFFFF;
        m_faceNormal[i].back = 0xFF000000;
        m_faceNormal[i].v = 0.5f;
        m_faceNormal[i].u = 0.99999f;

        m_faceSelected[i].color = 0x00FFFFFF;
        m_faceSelected[i].back = 0xFF000000;
        m_faceSelected[i].v = 0.5f;
        m_faceSelected[i].u = 0.99999f;

        m_arrowUpFace[i].color = 0x00FFFFFF;
        m_arrowUpFace[i].back = 0xFF000000;
        m_arrowUpFace[i].v = 0.5f;
        m_arrowUpFace[i].u = 0.99999f;

        m_arrowDnFace[i].color = 0x00FFFFFF;
        m_arrowDnFace[i].back = 0xFF000000;
        m_arrowDnFace[i].v = 0.5f;
        m_arrowDnFace[i].u = 0.99999f;
    }

    m_faceNormal[1].b = 1.0f;
    m_faceNormal[2].a = 1.0f;
    m_faceNormal[3].a = 1.0f;
    m_faceNormal[4].b = 1.0f;
    m_faceNormal[5].a = 1.0f;
    m_faceNormal[5].b = 1.0f;

    m_faceSelected[1].b = 1.0f;
    m_faceSelected[2].a = 1.0f;
    m_faceSelected[3].a = 1.0f;
    m_faceSelected[4].b = 1.0f;
    m_faceSelected[5].a = 1.0f;
    m_faceSelected[5].b = 1.0f;

    m_arrowUpFace[1].b = 1.0f;
    m_arrowUpFace[2].a = 1.0f;
    m_arrowUpFace[3].a = 1.0f;
    m_arrowUpFace[4].b = 1.0f;
    m_arrowUpFace[5].a = 1.0f;
    m_arrowUpFace[5].b = 1.0f;

    m_arrowDnFace[1].b = 1.0f;
    m_arrowDnFace[2].a = 1.0f;
    m_arrowDnFace[3].a = 1.0f;
    m_arrowDnFace[4].b = 1.0f;
    m_arrowDnFace[5].a = 1.0f;
    m_arrowDnFace[5].b = 1.0f;

    m_faceNormal[0].a = 0;
    m_faceNormal[0].b = 0;
    m_faceNormal[1].a = 0;
    m_faceNormal[2].b = 0;
    m_faceNormal[3].b = 0;
    m_faceNormal[4].a = 0;

    m_faceSelected[0].a = 0;
    m_faceSelected[0].b = 0;
    m_faceSelected[1].a = 0;
    m_faceSelected[2].b = 0;
    m_faceSelected[3].b = 0;
    m_faceSelected[4].a = 0;

    m_arrowUpFace[0].a = 0;
    m_arrowUpFace[0].b = 0;
    m_arrowUpFace[1].a = 0;
    m_arrowUpFace[2].b = 0;
    m_arrowUpFace[3].b = 0;
    m_arrowUpFace[4].a = 0;

    m_arrowDnFace[0].a = 0;
    m_arrowDnFace[0].b = 0;
    m_arrowDnFace[1].a = 0;
    m_arrowDnFace[2].b = 0;
    m_arrowDnFace[3].b = 0;
    m_arrowDnFace[4].a = 0;

    m_texNormal = m_service->LoadTextureResource((dword) "sline.tf");
    m_texGray = m_service->LoadTextureResource((dword) "sline_gray.tf");
    m_texArrowUp = m_service->LoadTextureResource((dword) "arrow_up.tf");
    m_texArrowDn = m_service->LoadTextureResource((dword) "arrow_dn.tf");

    return 1;
}

void WS_LIST::Draw()
{
    RECT_F rect = m_rect;
    m_api->SetFontClipRect(rect, 0);

    long end = m_first + m_visibleRows;

    if (end >= m_count)
        end = m_count;

    if (!m_widget)
        return;

    for (long i = m_first; i < end; ++i)
    {
        m_api->MeasureText(m_font, m_items[i]);

        rect = m_rowRects[i - m_first];
        rect.left = rect.left + 10.0f;

        if (i == m_selected)
        {
            UpdateSelectedFace(m_selected - m_first);

            dword old;
            dword state = m_service->GetRenderState(RENDER_STATE_ZFUNC, (dword)&old);
            m_service->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_ALWAYS);

            m_service->DrawProjectedTriangles((dword)&m_faceSelected[0], m_texGray);
            m_service->DrawProjectedTriangles((dword)&m_faceSelected[3], m_texGray);

            if (!state)
                m_service->SetRenderState(RENDER_STATE_ZFUNC, old);

            m_api->DrawFontText(m_font, &rect, m_items[i], 0);
        }
        else if (i == m_hover)
        {
            dword old;
            dword state = m_service->GetRenderState(RENDER_STATE_ZFUNC, (dword)&old);
            m_service->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_ALWAYS);

            m_service->DrawProjectedTriangles((dword)&m_faceNormal[0], m_texNormal);
            m_service->DrawProjectedTriangles((dword)&m_faceNormal[3], m_texNormal);

            if (!state)
                m_service->SetRenderState(RENDER_STATE_ZFUNC, old);

            m_api->DrawFontText(m_font, &rect, m_items[i], 0);
        }
        else
        {
            m_api->DrawFontText(m_fontDim, &rect, m_items[i], 0);
        }
    }
}

void WS_LIST::UpdateHoverFace(long index)
{
    if (index < 0 || index >= m_visibleRows || index >= (long)(WS_LIST_ROW_CAPACITY))
    {
        return;
    }

    m_faceNormal[0].x = m_rowRects[index].left;
    m_faceNormal[0].y = m_rowRects[index].top - 2.0f;
    m_faceNormal[1].x = m_rowRects[index].left;
    m_faceNormal[1].y = m_rowRects[index].bottom - 2.0f;
    m_faceNormal[2].x = m_rowRects[index].right;
    m_faceNormal[2].y = m_rowRects[index].top - 2.0f;
    m_faceNormal[3].x = m_rowRects[index].right;
    m_faceNormal[3].y = m_rowRects[index].top - 2.0f;
    m_faceNormal[4].x = m_rowRects[index].left;
    m_faceNormal[4].y = m_rowRects[index].bottom - 2.0f;
    m_faceNormal[5].x = m_rowRects[index].right;
    m_faceNormal[5].y = m_rowRects[index].bottom - 2.0f;
}

void WS_LIST::UpdateSelectedFace(long index)
{
    if (index < 0 || index >= m_visibleRows || index >= (long)(WS_LIST_ROW_CAPACITY))
    {
        return;
    }

    m_faceSelected[0].x = m_rowRects[index].left;
    m_faceSelected[0].y = m_rowRects[index].top - 2.0f;
    m_faceSelected[1].x = m_rowRects[index].left;
    m_faceSelected[1].y = m_rowRects[index].bottom - 2.0f;
    m_faceSelected[2].x = m_rowRects[index].right;
    m_faceSelected[2].y = m_rowRects[index].top - 2.0f;
    m_faceSelected[3].x = m_rowRects[index].right;
    m_faceSelected[3].y = m_rowRects[index].top - 2.0f;
    m_faceSelected[4].x = m_rowRects[index].left;
    m_faceSelected[4].y = m_rowRects[index].bottom - 2.0f;
    m_faceSelected[5].x = m_rowRects[index].right;
    m_faceSelected[5].y = m_rowRects[index].bottom - 2.0f;
}

void WS_LIST::LayoutArrows()
{
    m_upRect.Offset(m_rect.left + m_rowHeight, m_rect.top + m_rowHeight);
    m_downRect.Offset(m_rect.right - m_downRect.right - m_rowHeight, m_rect.top + m_rowHeight);

    m_arrowUpFace[0].x = m_upRect.left;
    m_arrowUpFace[0].y = m_upRect.top;
    m_arrowUpFace[1].x = m_upRect.left;
    m_arrowUpFace[1].y = m_upRect.bottom;
    m_arrowUpFace[2].x = m_upRect.right;
    m_arrowUpFace[2].y = m_upRect.top;
    m_arrowUpFace[3].x = m_upRect.right;
    m_arrowUpFace[3].y = m_upRect.top;
    m_arrowUpFace[4].x = m_upRect.left;
    m_arrowUpFace[4].y = m_upRect.bottom;
    m_arrowUpFace[5].x = m_upRect.right;
    m_arrowUpFace[5].y = m_upRect.bottom;

    float downTop = m_downRect.top;

    m_arrowDnFace[0].x = m_downRect.left;
    m_arrowDnFace[0].y = downTop;

    float downBottom = m_downRect.bottom;

    m_arrowDnFace[1].x = m_downRect.left;
    m_arrowDnFace[1].y = downBottom;
    m_arrowDnFace[2].x = m_downRect.right;
    m_arrowDnFace[2].y = downTop;
    m_arrowDnFace[3].x = m_downRect.right;
    m_arrowDnFace[3].y = downTop;
    m_arrowDnFace[4].x = m_downRect.left;
    m_arrowDnFace[4].y = downBottom;
    m_arrowDnFace[5].x = m_downRect.right;
    m_arrowDnFace[5].y = downBottom;
}

void WS_LIST::DrawArrows()
{
    dword old;
    dword state = m_service->GetRenderState(RENDER_STATE_ZFUNC, (dword)&old);
    m_service->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_ALWAYS);

    if (m_first > 0)
    {
        m_service->DrawProjectedTriangles((dword)&m_arrowUpFace[0], m_texArrowUp);
        m_service->DrawProjectedTriangles((dword)&m_arrowUpFace[3], m_texArrowUp);
    }

    if (m_first + m_visibleRows < m_count)
    {
        m_service->DrawProjectedTriangles((dword)&m_arrowDnFace[0], m_texArrowDn);
        m_service->DrawProjectedTriangles((dword)&m_arrowDnFace[3], m_texArrowDn);
    }

    if (!state)
        m_service->SetRenderState(RENDER_STATE_ZFUNC, old);
}

long WS_LIST::Realize(dword delta, long viewportCode)
{

    if (!m_enabled)
        return 0;

    if (m_dragScroll)
    {
        POINT point;
        GetCursorPos(&point);
        long scrollSteps = (point.y - m_dragY) / 50;

        if (scrollSteps > 0)
        {
            while (scrollSteps > 0)
            {
                if (m_first + m_visibleRows < m_count)
                    ++m_first;
                --scrollSteps;
            }
        }

        if (scrollSteps < 0)
        {
            scrollSteps = -scrollSteps;
            do
            {
                if (m_first > 0)
                    --m_first;
            } while (--scrollSteps);
        }
    }

    if (m_scrollUpPressed)
    {
        if (m_delayCounter > 0)
        {
            m_delayCounter -= (long)delta;
        }
        else
        {
            m_repeatCounter -= (long)delta;
            if (m_repeatCounter < 0)
            {
                m_repeatCounter = 25;
                if (m_first > 0)
                    --m_first;
                else
                    m_scrollUpPressed = 0;
            }
        }
    }

    if (m_scrollDnPressed)
    {
        if (m_delayCounter > 0)
        {
            m_delayCounter -= (long)delta;
        }
        else
        {
            m_repeatCounter -= (long)delta;
            if (m_repeatCounter < 0)
            {
                m_repeatCounter = 25;
                if (m_first + m_visibleRows < m_count)
                    ++m_first;
                else
                    m_scrollDnPressed = 0;
            }
        }
    }

    Draw();

    if (m_count >= m_visibleRows)
        DrawArrows();

    return 0;
}

long WS_LIST::ProcessMessage(dword msg, dword wparam, dword lparam)
{
    long x, y;
    long count, i;

    if (!m_enabled)
        return 0;

    switch (msg)
    {
        case WM_KEYDOWN:
            if (wparam == '.')
            {
                if (m_inside && m_selected >= 0 && m_selected < m_count && m_owner)
                {
                    char *text = m_items[m_selected];
                    (VAPI_SEND_MESSAGE_OF(m_owner))(m_owner, MSG_XWINDOWS_LIST_ACTIVATE, m_notifyId, m_id, "lls",
                                                    m_selected, (dword)m_api, strlen(text) + 1, text);
                }
            }
            return 0;

        case WM_MOUSEMOVE:
            break;

        case WM_LBUTTONDOWN:
        {
            x = lparam & 0xFFFF;
            y = lparam >> 16;

            if ((float)x > m_rect.left && (float)x < m_rect.right && (float)y > m_rect.top && (float)y <= m_rect.bottom)
                m_inside = 1;
            else
                m_inside = 0;

            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_ALTERNATE_TEXTURE, m_bg, m_id, "l", (dword)m_inside);

            if ((float)x > m_upRect.left && (float)x < m_upRect.right && (float)y > m_upRect.top
                && (float)y < m_upRect.bottom)
            {
                if (m_first > 0)
                    --m_first;
                m_scrollUpPressed = 1;
                m_delayCounter = 500;
                return 0;
            }

            if ((float)x > m_downRect.left && (float)x < m_downRect.right && (float)y > m_downRect.top
                && (float)y < m_downRect.bottom)
            {
                if (m_first + m_visibleRows < m_count)
                    ++m_first;
                m_scrollDnPressed = 1;
                m_delayCounter = 500;
                return 0;
            }

            goto done;
        }

        case WM_LBUTTONUP:
        {
            x = lparam & 0xFFFF;
            y = lparam >> 16;

            if ((float)x > m_rect.left && (float)x < m_rect.right && (float)y > m_rect.top && (float)y <= m_rect.bottom)
                m_inside = 1;
            else
                m_inside = 0;

            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_ALTERNATE_TEXTURE, m_bg, m_id, "l", (dword)m_inside);

            m_scrollDnPressed = 0;
            m_scrollUpPressed = 0;

            if ((float)x > m_upRect.left && (float)x < m_upRect.right && (float)y > m_upRect.top
                && (float)y < m_upRect.bottom)
                return 0;

            if ((float)x > m_downRect.left && (float)x < m_downRect.right && (float)y > m_downRect.top
                && (float)y < m_downRect.bottom)
                return 0;

            m_hover = -1;
            count = m_count;
            if (count > m_visibleRows)
            {
                count = m_visibleRows;
            }
            if (count > (long)(WS_LIST_ROW_CAPACITY))
            {
                count = (long)(WS_LIST_ROW_CAPACITY);
            }
            if (count < 0)
            {
                count = 0;
            }

            for (i = 0; i < count; ++i)
            {
                if ((float)x > m_rowRects[i].left && (float)x < m_rowRects[i].right && (float)y > m_rowRects[i].top
                    && (float)y <= m_rowRects[i].bottom)
                {
                    if (m_first + i >= 0 && m_first + i < m_count)
                    {
                        m_hover = m_first + i;
                    }
                    break;
                }
            }

            if (m_hover >= 0)
                UpdateHoverFace(m_hover - m_first);

            if (m_hover >= 0 && m_owner)
            {
                char *text = m_items[m_hover];
                (VAPI_SEND_MESSAGE_OF(m_owner))(m_owner, MSG_XWINDOWS_NOTIFY_ACTION, m_notifyId, m_id, "lls", m_hover,
                                                (dword)m_api, strlen(text) + 1, text);
            }

            if (m_hover >= 0)
            {
                m_selected = m_hover;
                UpdateSelectedFace(m_selected - m_first);
            }

            return 0;
        }

        case WM_RBUTTONDOWN:
        {
            x = lparam & 0xFFFF;
            y = lparam >> 16;

            if ((float)x > m_rect.left && (float)x < m_rect.right && (float)y > m_rect.top && (float)y <= m_rect.bottom)
            {
                m_inside = 1;
                if (m_owner)
                    (VAPI_SEND_MESSAGE_OF(m_owner))(m_owner, MSG_XWINDOWS_LIST_CONTEXT, m_notifyId, m_id, "l",
                                                    (dword)m_selected);
            }
            else
            {
                m_inside = 0;
            }

            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_ALTERNATE_TEXTURE, m_bg, m_id, "l", (dword)m_inside);
            goto done;
        }

        case WM_MBUTTONUP:
            m_dragY = (long)(lparam >> 16);
            m_dragScroll ^= 1;
            return 0;

        case WM_MOUSEWHEEL:
        {
            x = lparam & 0xFFFF;
            y = lparam >> 16;

            if (m_visibleRows < m_count)
            {
                if ((float)x > m_rect.left && (float)x < m_rect.right && (float)y > m_rect.top
                    && (float)y <= m_rect.bottom)
                {
                    long step = 1;
                    if (GetAsyncKeyState(VK_SHIFT) < 0)
                        step = 10;

                    long delta = (long)((short)(wparam >> 16) * -0.0083333338f);

                    m_first += delta * step;
                    if (m_first < 0)
                        m_first = 0;

                    const long &visibleRows = m_visibleRows;
                    if (m_first + visibleRows >= m_count)
                        m_first = m_count - visibleRows;
                }
            }
            break;
        }

        default:
            return 0;
    }

    x = lparam & 0xFFFF;
    y = lparam >> 16;

    m_hover = -1;
    count = m_count;
    if (count > m_visibleRows)
    {
        count = m_visibleRows;
    }
    if (count > (long)(WS_LIST_ROW_CAPACITY))
    {
        count = (long)(WS_LIST_ROW_CAPACITY);
    }
    if (count < 0)
    {
        count = 0;
    }

    for (i = 0; i < count; ++i)
    {
        if ((float)x > m_rowRects[i].left && (float)x < m_rowRects[i].right && (float)y > m_rowRects[i].top
            && (float)y <= m_rowRects[i].bottom)
        {
            if (m_first + i >= 0 && m_first + i < m_count)
            {
                m_hover = m_first + i;
            }
            break;
        }
    }

    if (m_hover >= 0)
        UpdateHoverFace(m_hover - m_first);

    return 0;
done:
    return 0;
}

long WS_LIST::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return -1;

    MESSAGE_HEAD msg = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    switch ((long)msg.type)
    {
        case MSG_XWINDOWS_SET_ENABLED:
        {
            dword value = cursor.PeekWord();
            m_enabled = value;
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_ENABLED, m_bg, m_id, "l", value);
            return 0;
        }

        case MSG_XWINDOWS_SET_NOTIFY_TARGET:
            m_notifyId = cursor.PeekWord(0);
            m_owner = cursor.PeekPointer(1);
            return 0;

        case MSG_XWINDOWS_SET_FLAGS:
        {
            dword value = cursor.PeekWord();
            m_flags = value;
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_bg, m_id, "l", value);
            return 0;
        }

        case MSG_XWINDOWS_NOTIFY_ACTION:
        {
            m_selected = (long)cursor.PeekWord();

            if (m_selected >= 0 && m_selected < m_count && m_hover >= 0 && m_owner)
            {
                char *text = m_items[m_selected];
                (VAPI_SEND_MESSAGE_OF(m_owner))(m_owner, MSG_XWINDOWS_NOTIFY_ACTION, m_notifyId, m_id, "lls",
                                                m_selected, (dword)m_api, strlen(text) + 1, text);
            }
            return 0;
        }

        case MSG_XWINDOWS_CLEAR_LIST:
            m_count = 0;
            m_first = 0;
            m_selected = -1;
            return 0;

        case MSG_XWINDOWS_SET_RECT:
        {
            cursor.SkipWords(1);
            m_normRect = cursor.PeekRect();
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_bg, m_id, "s", sizeof(RECT_F), &m_normRect);

            long size[2];
            m_api->GetScreenSize(size);

            m_rect = m_normRect;
            m_rect.left = m_rect.left * (float)size[0];
            m_rect.right = m_rect.right * (float)size[0];
            m_rect.top = m_rect.top * (float)size[1];
            m_rect.bottom = m_rect.bottom * (float)size[1];
            m_rect.Floor();

            memset(&m_upRect, 0, sizeof(m_upRect));
            memset(&m_downRect, 0, sizeof(m_downRect));

            float height2 = (float)(m_widget->m_fontHeight * 2);
            m_upRect.right = height2;
            m_upRect.bottom = height2 - m_rowHeight * 2.0f;
            m_downRect.right = height2 - m_rowHeight;
            m_downRect.bottom = height2 - m_rowHeight * 2.0f;

            LayoutArrows();

            m_visibleRows = 0;

            float avail = m_rect.bottom - m_rect.top - (m_rowHeight + m_rowHeight);
            if (m_flags & 4)
                avail = avail - (float)(m_widget->m_fontHeight * 2);

            if (m_widget->m_fontHeight > 0)
                m_visibleRows = (long)(avail / (float)(m_widget->m_fontHeight + 4));

            for (long i = 0; i < m_visibleRows; ++i)
            {
                m_rowRects[i].left = m_rect.left + m_rowHeight;
                m_rowRects[i].right = m_rect.right - m_rowHeight;
                m_rowRects[i].top = (float)(i * (m_widget->m_fontHeight + 4)) + m_rect.top + 4.0f;
                m_rowRects[i].bottom = (float)m_widget->m_fontHeight + m_rowRects[i].top + 4.0f;

                if (m_flags & 4)
                {
                    m_rowRects[i].top = (float)(m_widget->m_fontHeight * 2) + m_rowRects[i].top;
                    m_rowRects[i].bottom = (float)(m_widget->m_fontHeight * 2) + m_rowRects[i].bottom;
                }
            }
            return 0;
        }

        case MSG_XWINDOWS_SET_TEXT:
        {
            char text[UI_WIDGET_TEXT_CAPACITY];
            long length = (long)cursor.PeekWord();
            cursor.SkipWords(1);
            if (length < 0)
            {
                length = 0;
            }
            else if (length >= (long)sizeof(text))
            {
                length = (long)sizeof(text) - 1;
            }
            memset(text, 0, sizeof(text));
            memcpy(text, cursor.PeekText(), length);

            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_bg, m_id, "s", strlen(text) + 1, text);
            return 0;
        }

        case MSG_XWINDOWS_SET_STRING:
        {
            if (m_count < (int)(WS_LIST_ROW_CAPACITY))
            {
                long length = (long)cursor.PeekWord();
                cursor.SkipWords(1);
                memset(m_items[m_count], 0, sizeof(m_items[m_count]));
                if (length < 0)
                {
                    length = 0;
                }
                else if (length >= (long)sizeof(m_items[0]))
                {
                    length = (long)sizeof(m_items[0]) - 1;
                }
                memcpy(m_items[m_count], cursor.PeekText(), length);
                ++m_count;
                if (m_hover >= 0)
                {
                    UpdateHoverFace(m_hover - m_first);
                }
            }
            return 0;
        }
    }

    return 0;
}
