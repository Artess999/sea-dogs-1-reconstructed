#include <windows.h>
#include "face.h"
#include <string.h>
#include "WS_BUTTON.h"
#include "message_cursor.h"

// The engine object the module registers itself with: api slot 0x34 in Init.
// The caption height is a module-level float (0x10007908) and the widget
// pointer another (0x10007900).
static WIDGET_OBJECT *g_widget = 0;
static float g_height = 0.0f;

__declspec(dllexport) Entity *CreateEntity(char *name)
{

    WS_BUTTON *item = new WS_BUTTON;

    if (!item)
        return 0;

    item->m_texture = 0xFFFFFFFF;
    item->m_target = -1;

    return item;
}

// Slot 0 (the deleting destructor) runs this body.
// The six faces of a box, from the rectangle the draw pass computed.
void __fastcall SetBox(RECT_F r, WS_BOX *box)
{
    memset(box, 0, sizeof(WS_BOX));

    for (int i = 0; i < 6; ++i)
    {
        box->face[i].color = 0x0FFFFFF;
        box->face[i].back = 0xFF000000;
        box->face[i].v = 0.5f;
        box->face[i].u = 0.99999f;
    }

    box->face[0].x = r.left;
    box->face[0].y = r.top;
    box->face[0].a = 0;
    box->face[0].b = 0;

    box->face[1].x = r.left;
    box->face[1].y = r.bottom;
    box->face[1].a = 0;
    box->face[1].b = 1.0f;

    box->face[2].x = r.right;
    box->face[2].y = r.top;
    box->face[2].a = 1.0f;
    box->face[2].b = 0;

    box->face[3].x = r.right;
    box->face[3].y = r.top;
    box->face[3].a = 1.0f;
    box->face[3].b = 0;

    box->face[4].x = r.left;
    box->face[4].y = r.bottom;
    box->face[4].a = 0;
    box->face[4].b = 1.0f;

    box->face[5].x = r.right;
    box->face[5].y = r.bottom;
    box->face[5].a = 1.0f;
    box->face[5].b = 1.0f;
}

dword WS_BUTTON::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);

    if (!m_service)
        return 0;

    m_api->GetScreenSize(&m_screenWidth);

    m_visible = 1;
    g_height = (float)m_screenWidth * 0.00125f;

    m_10E4 = 1;
    m_10C0 = 0;
    m_ready = 0;
    m_texture = 0xFFFFFFFF;
    m_handle = 0;
    m_108C = 0;

    memset(m_data, 0, sizeof(m_data));

    g_widget = (WIDGET_OBJECT *)m_api->GetFont(0);

    if (!g_widget)
        return 0;

    m_bg = m_api->CreateEntityDefault("ws_background", 0x40, 0);
    m_10A8 = 0;

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_bg, 0xFFFFFFFF, "l", 0);

    m_texture = m_service->LoadTextureResource((dword) "sline.tf");

    m_api->SetWatcher(1, m_id, 2);

    return 1;
}

// 0x100015F0: recompute the text rectangle from the button rect and the flags,
// then hand it to the owner (0x387 with a 16-byte "s" payload).
void WS_BUTTON::SetText()
{
    dword flags = m_10A8;

    if (flags & 0x80)
    {
        WIDGET_OBJECT *widget = g_widget;

        if (widget)
            m_rect.bottom = (float)(widget->fontHeight) + m_rect.top;

        if (flags & 2)
        {
            double bottom = (double)m_screenHeight * 0.0054 + (double)m_rect.bottom + 8.0;
            m_rect.bottom = (float)bottom;
        }

        if (flags & 4)
        {
            long h = widget->fontHeight * 2 + 4;
            m_rect.bottom = (float)h + m_rect.bottom;
        }
    }

    if (flags & 0x100)
    {
        double h = (flags & 2) ? ((double)m_screenWidth * 0.0054 + 4.0) : 0.0;

        double right = (double)m_rect.left + h;
        m_rect.right = (float)right;

        long width = (long)m_api->MeasureText(0, m_data);

        m_rect.right = (float)(width + 12) + m_rect.right;
    }

    m_textRect.right = m_rect.right / (float)m_screenWidth;
    m_textRect.bottom = m_rect.bottom / (float)m_screenHeight;

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_bg, m_id, "s", 0x10, &m_textRect);
}

// Slot 3 (Realize): hold-to-repeat while the cursor sits inside the button.
dword WS_BUTTON::Execute(dword delta)
{
    POINT pt;
    GetCursorPos(&pt);

    if (!m_rect.IsInside(pt.x, pt.y))
        return 0;

    if (!m_handle)
        return 0;

    if (!m_10BC)
        return 0;

    if (!(m_10A8 & 0x8000))
        return 0;

    m_10A0 += (long)delta;
    m_10A4 += (long)delta;

    if (m_10A0 < 0)
        return 0;

    m_10A0 = m_10A0 - 50;

    long step = (m_10A4 > 3000) ? 10 : 1;

    (VAPI_SEND_MESSAGE_OF(m_handle))(m_handle, 0x38D, m_target, m_id, "ll", step * m_10BC, (dword)m_handle);

    return 0;
}

// Slot 4: the visible pass, border plus the centred one-line text.
long WS_BUTTON::Realize(dword a, long b)
{

    if (!m_ready)
        return 0;

    dword old;

    RECT_F r = m_rect;
    m_api->SetFontClipRect(r, 0);

    if (m_10A8 & 2)
    {
        double top = (double)m_screenHeight * 0.0027 + (double)r.top + 4.0;
        r.top = (float)top;
    }

    if ((m_10A8 & 4) && g_widget)
        r.top = (float)(g_widget->fontHeight * 2) + r.top;

    if (m_108C == 1 || m_108C == 2)
    {
        RECT_F box;

        box.left = r.left + 3.0f;
        box.right = r.right - 3.0f;
        box.top = r.top - 1.0f;
        box.bottom = (float)g_widget->fontHeight + box.top + 1.0f;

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

    r.left = (r.right - r.left - (float)width) * 0.5f + r.left;

    dword font = 1;

    if (m_108C == 1)
        font = 0;

    m_api->DrawFontText(font, &r, m_data, 0);

    return 0;
}

// Slot 5: the mouse state machine (0x200..0x205).
dword WS_BUTTON::ProcessMessage(dword msg, dword a, dword b)
{

    POINT pt;
    GetCursorPos(&pt);

    if (!m_ready)
        return 0;

    switch (msg)
    {
        case WM_LBUTTONUP:
        case WM_RBUTTONUP:
        {
            if (m_108C == 3)
                return 0;

            dword inside = m_rect.IsInside(pt.x, pt.y);

            if (inside && m_handle)
                (VAPI_SEND_MESSAGE_OF(m_handle))(m_handle, 0x38D, m_target, m_id, "ll", m_10BC, (dword)m_handle);

            m_10BC = 0;
            m_108C = inside ? 1 : 0;
            return 0;
        }

        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
        {
            if (m_108C == 3)
                return 0;

            if (!m_rect.IsInside(pt.x, pt.y))
                return 0;

            m_10A0 = -300;
            m_10A4 = 0;
            m_108C = 2;
            m_10BC = 1;

            if (msg == WM_RBUTTONDOWN)
                m_10BC = 10;

            return 0;
        }

        case WM_MOUSEMOVE:
        {
            if (m_108C == 3)
                return 0;

            dword inside = m_rect.IsInside(pt.x, pt.y);

            if (m_10BC)
                inside = (inside ? 1 : 0) + 1;
            else
                inside = inside ? 1 : 0;
            m_108C = inside;
            return 0;
        }
    }

    return 0;
}

// Slot 6: the default (0x386/0x389/other) returns 0 without SetText.
dword WS_BUTTON::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0xFFFFFFFF;

    MESSAGE_HEAD msg = ((MESSAGE_CURSOR *)pData)->head;
    WS_BUTTON_MESSAGE_CURSOR cursor = {&((MESSAGE_CURSOR *)pData)->payload.word.word0};
    char text[0x104];

    switch (msg.type)
    {
        case 0x38A:
            m_target = cursor.words[0];
            m_handle = cursor.pointers[1];
            goto done;

        case 0x38B:
        {
            long len = (long)*cursor.words++;

            strncpy(m_data, cursor.text, len);
            m_data[len] = 0;
            break;
        }

        case 0x385:
            m_10A8 = *cursor.words;
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_bg, m_id, "l", m_10A8);
            m_10BC = 0;
            break;

        case 0x387:
            m_textRect = cursor.rectPayload->rect;
            m_rect = cursor.rectPayload->rect;

            m_rect.left = m_rect.left * (float)m_screenWidth;
            m_rect.right = m_rect.right * (float)m_screenWidth;
            m_rect.top = m_rect.top * (float)m_screenHeight;
            m_rect.bottom = m_rect.bottom * (float)m_screenHeight;

            SetText();
            m_ready = 1;
            goto done;

        case 0x388:
        {
            long len = (long)*cursor.words++;

            if (len >= 0x104)
                len = 0x103;

            memset(text, 0, sizeof(text));
            memcpy(text, cursor.text, len);

            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_bg, m_id, "s", strlen(text) + 1, text);

            m_10A8 |= 4;
            break;
        }

        default:
            goto done;
    }

    SetText();
done:
    return 0;
}
