#include <windows.h>
#include "face.h"
#include "ui_types.h"
#include <string.h>
#include "WS_BUTTON.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "message_cursor.h"

static ENGINE_FONT_DATA *g_widget = 0;
static float g_height = 0.0f;

__declspec(dllexport) Entity *CreateEntity(char *name)
{

    WS_BUTTON *item = new WS_BUTTON;

    if (!item)
        return 0;

    item->m_texture = INVALID_TEXTURE;
    item->m_target = -1;

    return item;
}

WS_BUTTON::WS_BUTTON()
{
    m_id = 0;
    unk_08 = 0;
    m_visible = 0;
    memset(m_pad, 0, sizeof(m_pad));
    m_api = 0;
    m_service = 0;
    memset(m_data, 0, sizeof(m_data));
    m_state = 0;
    memset(unk_Pad2, 0, sizeof(unk_Pad2));
    m_repeatDelay = 0;
    m_holdTime = 0;
    m_flags = 0;
    memset(&m_textRect, 0, sizeof(m_textRect));
    m_repeatStep = 0;
    unk_10C0 = 0;
    m_ready = 0;
    m_screenWidth = 0;
    m_screenHeight = 0;
    m_texture = INVALID_TEXTURE;
    memset(&m_rect, 0, sizeof(m_rect));
    unk_10E4 = 1;
    m_target = -1;
    m_bg = -1;
    m_handle = 0;
}

void __fastcall SetBox(RECT_F rect, WS_BOX *box)
{
    memset(box, 0, sizeof(WS_BOX));

    for (int i = 0; i < (int)(TEXTURED_QUAD_FACE_COUNT); ++i)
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
    box->face[1].b = 1.0f;

    box->face[2].x = rect.right;
    box->face[2].y = rect.top;
    box->face[2].a = 1.0f;
    box->face[2].b = 0;

    box->face[3].x = rect.right;
    box->face[3].y = rect.top;
    box->face[3].a = 1.0f;
    box->face[3].b = 0;

    box->face[4].x = rect.left;
    box->face[4].y = rect.bottom;
    box->face[4].a = 0;
    box->face[4].b = 1.0f;

    box->face[5].x = rect.right;
    box->face[5].y = rect.bottom;
    box->face[5].a = 1.0f;
    box->face[5].b = 1.0f;
}

BOOL WS_BUTTON::Init(void *api)
{
    m_api = (VAPI *)api;
    m_bg = -1;
    m_ready = 0;
    m_repeatStep = 0;
    memset(&m_rect, 0, sizeof(m_rect));

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);

    if (!m_service)
        return 0;

    m_visible = 1;
    m_api->GetScreenSize(&m_screenWidth);

    g_height = (float)m_screenWidth * 0.00125f;

    unk_10E4 = 1;
    unk_10C0 = 0;
    m_ready = 0;
    m_texture = INVALID_TEXTURE;
    m_handle = 0;
    m_state = 0;

    memset(m_data, 0, sizeof(m_data));

    g_widget = (ENGINE_FONT_DATA *)m_api->GetFont(0);

    if (!g_widget)
        return 0;

    m_bg = m_api->CreateEntityDefault("ws_background", 0x40, 0);
    m_flags = 0;

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_bg, -1, "l", 0);

    m_texture = m_service->LoadTextureResource((dword) "sline.tf");

    m_api->SetWatcher(1, m_id, 2);

    return 1;
}

void WS_BUTTON::SetText()
{
    dword flags = m_flags;

    if (flags & 0x80)
    {
        ENGINE_FONT_DATA *widget = g_widget;

        if (widget)
            m_rect.bottom = (float)(widget->m_fontHeight) + m_rect.top;

        if (flags & 2)
        {
            double bottom = (double)m_screenHeight * 0.0054 + (double)m_rect.bottom + 8.0;
            m_rect.bottom = (float)bottom;
        }

        if ((flags & 4) && widget)
        {
            long height = widget->m_fontHeight * 2 + 4;
            m_rect.bottom = (float)height + m_rect.bottom;
        }
    }

    if (flags & 0x100)
    {
        double height = (flags & 2) ? ((double)m_screenWidth * 0.0054 + 4.0) : 0.0;

        m_rect.right = m_rect.left + height;

        long width = (long)m_api->MeasureText(0, m_data);

        m_rect.right = (float)(width + 12) + m_rect.right;
    }

    m_textRect.right = m_rect.right / (float)m_screenWidth;
    m_textRect.bottom = m_rect.bottom / (float)m_screenHeight;

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_bg, m_id, "s", sizeof(RECT_F), &m_textRect);
}

long WS_BUTTON::Execute(dword delta)
{
    if (!m_ready)
    {
        return 0;
    }

    POINT point;
    GetCursorPos(&point);

    if (!m_rect.IsInside(point.x, point.y))
        return 0;

    if (!m_handle)
        return 0;

    if (!m_repeatStep)
        return 0;

    if (!(m_flags & 0x8000))
        return 0;

    m_repeatDelay += (long)delta;
    m_holdTime += (long)delta;

    if (m_repeatDelay < 0)
        return 0;

    m_repeatDelay = m_repeatDelay - 50;

    long step = (m_holdTime > 3000) ? 10 : 1;

    (VAPI_SEND_MESSAGE_OF(m_handle))(m_handle, MSG_XWINDOWS_NOTIFY_ACTION, m_target, m_id, "ll", step * m_repeatStep,
                                     (dword)m_handle);

    return 0;
}

long WS_BUTTON::Realize(dword deltaTime, long viewportCode)
{

    if (!m_ready)
        return 0;

    dword old;

    RECT_F buttonRect = m_rect;
    m_api->SetFontClipRect(buttonRect, 0);

    if (m_flags & 2)
    {
        double top = (double)m_screenHeight * 0.0027 + (double)buttonRect.top + 4.0;
        buttonRect.top = (float)top;
    }

    if ((m_flags & 4) && g_widget)
        buttonRect.top = (float)(g_widget->m_fontHeight * 2) + buttonRect.top;

    if (m_state == 1 || m_state == 2)
    {
        RECT_F box;

        box.left = buttonRect.left + 3.0f;
        box.right = buttonRect.right - 3.0f;
        box.top = buttonRect.top - 1.0f;
        box.bottom = (g_widget ? (float)g_widget->m_fontHeight : 0.0f) + box.top + 1.0f;

        dword state = m_service->GetRenderState(RENDER_STATE_ZFUNC, (dword)&old);
        m_service->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_ALWAYS);

        WS_BOX faces;
        SetBox(box, &faces);

        m_service->DrawProjectedTriangles((dword)&faces.face[0], m_texture);
        m_service->DrawProjectedTriangles((dword)&faces.face[3], m_texture);

        if (!state)
            m_service->SetRenderState(RENDER_STATE_ZFUNC, old);
    }

    long width = (long)m_api->MeasureText(0, m_data);

    buttonRect.left = (buttonRect.right - buttonRect.left - (float)width) * 0.5f + buttonRect.left;

    dword font = 1;

    if (m_state == 1)
        font = 0;

    m_api->DrawFontText(font, &buttonRect, m_data, 0);

    return 0;
}

long WS_BUTTON::ProcessMessage(dword iMsg, dword wParam, dword lParam)
{

    POINT point;
    GetCursorPos(&point);

    if (!m_ready)
        return 0;

    switch (iMsg)
    {
        case WM_LBUTTONUP:
        case WM_RBUTTONUP:
        {
            if (m_state == 3)
                return 0;

            dword inside = m_rect.IsInside(point.x, point.y);

            if (inside && m_handle)
                (VAPI_SEND_MESSAGE_OF(m_handle))(m_handle, MSG_XWINDOWS_NOTIFY_ACTION, m_target, m_id, "ll",
                                                 m_repeatStep, (dword)m_handle);

            m_repeatStep = 0;
            m_state = inside ? 1 : 0;
            return 0;
        }

        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
        {
            if (m_state == 3)
                return 0;

            if (!m_rect.IsInside(point.x, point.y))
                return 0;

            m_repeatDelay = -300;
            m_holdTime = 0;
            m_state = 2;
            m_repeatStep = 1;

            if (iMsg == WM_RBUTTONDOWN)
                m_repeatStep = 10;

            return 0;
        }

        case WM_MOUSEMOVE:
        {
            if (m_state == 3)
                return 0;

            dword inside = m_rect.IsInside(point.x, point.y);

            if (m_repeatStep)
                inside = (inside ? 1 : 0) + 1;
            else
                inside = inside ? 1 : 0;
            m_state = inside;
            return 0;
        }
    }

    return 0;
}

long WS_BUTTON::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return -1;

    MESSAGE_HEAD msg = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);
    char text[UI_WIDGET_TEXT_CAPACITY];

    switch (msg.type)
    {
        case MSG_XWINDOWS_SET_NOTIFY_TARGET:
            m_target = cursor.PeekWord(0);
            m_handle = cursor.PeekPointer(1);
            goto done;

        case MSG_XWINDOWS_SET_STRING:
        {
            long length = (long)cursor.PeekWord();
            cursor.SkipWords(1);

            if (length < 0)
            {
                length = 0;
            }
            else if (length >= (long)sizeof(m_data))
            {
                length = (long)sizeof(m_data) - 1;
            }

            strncpy(m_data, cursor.PeekText(), (size_t)length);
            m_data[length] = 0;
            break;
        }

        case MSG_XWINDOWS_SET_FLAGS:
            m_flags = cursor.PeekWord();
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_bg, m_id, "l", m_flags);
            m_repeatStep = 0;
            break;

        case MSG_XWINDOWS_SET_RECT:
            m_textRect = cursor.PeekPayloadRect();
            m_rect = cursor.PeekPayloadRect();

            m_rect.left = m_rect.left * (float)m_screenWidth;
            m_rect.right = m_rect.right * (float)m_screenWidth;
            m_rect.top = m_rect.top * (float)m_screenHeight;
            m_rect.bottom = m_rect.bottom * (float)m_screenHeight;

            SetText();
            m_ready = 1;
            goto done;

        case MSG_XWINDOWS_SET_TEXT:
        {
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

            m_flags |= 4;
            break;
        }

        default:
            goto done;
    }

    SetText();
done:
    return 0;
}
