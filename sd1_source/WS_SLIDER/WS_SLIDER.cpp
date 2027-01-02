#include <windows.h>
#include "face.h"
#include <math.h>
#include <string.h>
#include "message_text.h"
#include "WS_SLIDER.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "message_cursor.h"

static ENGINE_FONT_DATA *g_widget = 0;
static float g_height = 0.0f;

__declspec(dllexport) Entity *CreateEntity(char *name)
{

    WS_SLIDER *item = new WS_SLIDER;

    if (!item)
        return 0;

    item->m_texture = INVALID_TEXTURE;
    item->m_notifyId = -1;

    return item;
}

BOOL WS_SLIDER::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);

    if (!m_service)
        return 0;

    m_visible = 1;
    m_api->GetScreenSize(&m_width);

    unk_F0 = 1;
    g_height = (float)m_width * 0.00125f;
    unk_B8 = 0;
    m_ready = 0;
    m_texture = INVALID_TEXTURE;
    m_notifyOwner = 0;

    g_widget = (ENGINE_FONT_DATA *)m_api->GetFont(0);

    if (!g_widget)
        return 0;

    m_texture = m_service->LoadTextureResource((dword) "gold.tf");
    m_handleW = (long)(g_height * 8.0f);
    float margin = g_height * ((float)m_handleW * 0.5f);
    m_margin = (long)margin;
    m_value = 0;
    m_min = 0;
    m_max = 0;
    m_drag = -1;
    m_knobX = 0;
    m_dragOffset = 0;
    memset(&m_rect, 0, sizeof(m_rect));
    memset(&m_fillRect, 0, sizeof(m_fillRect));

    m_child = m_api->CreateEntityDefault("ws_background", 0x40, 0);
    m_flags = 0;

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_child, -1, "l", 2);

    m_api->SetWatcher(1, m_id, 2);

    return 1;
}

void WS_SLIDER::BuildBox(RECT_F rect, RECT_F uv, WS_BOX *out)
{
    memset(out, 0, sizeof(WS_BOX));

    for (int faceIndex = 0; faceIndex < (int)(TEXTURED_QUAD_FACE_COUNT); ++faceIndex)
    {
        out->face[faceIndex].color = 0x00FFFFFF;
        out->face[faceIndex].back = 0xFF000000;
        out->face[faceIndex].v = 0.5f;
        out->face[faceIndex].u = 0.99999f;
    }

    out->face[0].x = rect.left;
    out->face[0].y = rect.top;
    out->face[0].a = uv.left;
    out->face[0].b = uv.top;

    out->face[1].x = rect.left;
    out->face[1].y = rect.bottom;
    out->face[1].a = uv.left;
    out->face[1].b = uv.bottom;

    out->face[2].x = rect.right;
    out->face[2].y = rect.top;
    out->face[2].a = uv.right;
    out->face[2].b = uv.top;

    out->face[3].x = rect.right;
    out->face[3].y = rect.top;
    out->face[3].a = uv.right;
    out->face[3].b = uv.top;

    out->face[4].x = rect.left;
    out->face[4].y = rect.bottom;
    out->face[4].a = uv.left;
    out->face[4].b = uv.bottom;

    out->face[5].x = rect.right;
    out->face[5].y = rect.bottom;
    out->face[5].a = uv.right;
    out->face[5].b = uv.bottom;
}

static __inline RECT_F SliderUV()
{
    RECT_F uv = {0, 1.0f, 1.0f, 0};
    return uv;
}

void WS_SLIDER::Draw()
{
    RECT_F rect = m_rect;

    if (m_flags & 2)
    {
        double verticalInset = (double)m_height * 0.0027;
        rect.top = (float)(rect.top + (verticalInset - 2.0));
        rect.bottom = (float)(rect.bottom - (verticalInset + 4.0));
    }

    if ((m_flags & 4) && g_widget)
        rect.top += (float)(g_widget->m_fontHeight * 2);

    float barTop = (rect.bottom - rect.top) * 0.5f + rect.top - g_height * 2.0f;
    float barBottom = g_height * 4.0f + barTop;

    RECT_F trackRect = rect;
    trackRect.top = barTop;
    trackRect.bottom = barBottom;

    WS_BOX box;
    BuildBox(trackRect, SliderUV(), &box);

    m_service->DrawProjectedTriangles((dword)&box, m_texture);
    m_service->DrawProjectedTriangles((dword)&box.face[3], m_texture);

    RECT_F knob = rect;
    knob.left = (float)m_knobX;
    knob.right = (float)m_handleW + knob.left;

    BuildBox(knob, SliderUV(), &box);

    m_service->DrawProjectedTriangles((dword)&box, m_texture);
    m_service->DrawProjectedTriangles((dword)&box.face[3], m_texture);
}

long WS_SLIDER::Execute(dword delta)
{
    if (!m_ready)
    {
        return 0;
    }

    POINT point;
    GetCursorPos(&point);

    if (!m_rect.IsInside(point.x, point.y))
        return 0;

    long accumulatedOffset = m_dragOffset + delta;
    long cursorX = point.x;
    long dragZone = delta;
    long knobX = m_knobX;
    m_dragOffset = accumulatedOffset;

    if (cursorX < knobX)
        dragZone = 0;
    if (cursorX > knobX + m_handleW)
        dragZone = 2;

    if ((!m_drag || m_drag == 2) && m_drag == dragZone)
    {
        long stepCount = accumulatedOffset / 80;
        if (accumulatedOffset == -300)
            stepCount = 1;
        else if (stepCount <= 0)
            return 0;

        m_dragOffset = accumulatedOffset - 80 * stepCount;

        for (long stepIndex = stepCount; stepIndex > 0; --stepIndex)
            TrackPoint(&point);
    }

    return 0;
}

long WS_SLIDER::Realize(dword, long)
{

    if (m_ready)
        Draw();

    return 0;
}

dword WS_SLIDER::SetValue(long value)
{
    m_value = value;

    if (value < m_min)
        m_value = m_min;

    if (value > m_max)
        m_value = m_max;

    long clampedValue = m_value;
    long range = m_max - m_min;

    if (range != 0)
    {
        float knobX =
            (m_rect.right - m_rect.left - (float)m_handleW + g_height) / (float)range * (float)(clampedValue - m_min)
            + m_rect.left;
        m_knobX = (long)knobX;
    }
    else
    {
        m_knobX = (long)m_rect.left;
    }

    void *owner = m_notifyOwner;

    if (owner)
        return (VAPI_SEND_MESSAGE_OF(owner))(owner, MSG_XWINDOWS_NOTIFY_ACTION, m_notifyId, m_id, "ll", clampedValue,
                                             owner);

    return 0;
}

void WS_SLIDER::TrackPoint(POINT *point)
{
    float cursorX = (float)point->x;
    float margin = (float)m_margin;
    float leftBound = margin + m_rect.left;

    if (cursorX < leftBound)
        cursorX = leftBound;

    float rightBound = m_rect.right - margin;

    if (cursorX > rightBound)
        cursorX = rightBound;

    float distanceFromLeft = cursorX - leftBound;
    long range = m_max - m_min;
    float track = m_rect.right - m_rect.left - (float)m_handleW;
    float halfStep = 0.0f;
    if (range != 0 && track != 0.0f)
    {
        halfStep = track / (float)range * 0.5f;
    }

    long valueStep = range ? range / 10 : 1;

    if (valueStep <= 0)
        valueStep = 1;

    switch (m_drag)
    {
        case 0:
            SetValue(m_value - valueStep);
            break;

        case 1:
            if (range != 0 && track != 0.0f)
            {
                SetValue((long)(floor((range * distanceFromLeft - halfStep) / track + 0.5f) + m_min));
            }
            else
            {
                SetValue(m_min);
            }
            break;

        case 2:
            SetValue(m_value + valueStep);
            break;
    }
}

void WS_SLIDER::SetText()
{
    dword flags = m_flags;

    if ((flags & 0x80) && g_widget)
    {
        long fontHeight = g_widget->m_fontHeight;

        m_rect.bottom = (float)fontHeight + m_rect.top;

        if (flags & 2)
            m_rect.bottom = (float)m_height * 0.0054 + m_rect.bottom + 8.0;

        if (flags & 4)
            m_rect.bottom = (float)(2 * fontHeight + 4) + m_rect.bottom;
    }

    m_fillRect.bottom = m_rect.bottom / (float)m_height;

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_child, m_id, "s", sizeof(RECT_F), &m_fillRect);
}

long WS_SLIDER::ProcessMessage(LPBYTE pData)
{
    char text[WS_SLIDER_TEXT_CAPACITY];

    if (!pData)
        return -1;

    MESSAGE_HEAD msg = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    switch ((long)msg.type)
    {
        case MSG_ENGINE_SET_PARAMETER:
        {
            long value = (long)cursor.PeekWord();
            cursor.SkipWords(1);
            if ((dword)(msg.id - 16) > 4)
            {
                m_min = (long)cursor.PeekWord(0);
                m_max = (long)cursor.PeekWord(1);
            }
            SetValue(value);
            return 0;
        }

        case MSG_XWINDOWS_SET_FLAGS:
            m_flags = cursor.PeekWord();
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_child, m_id, "l", m_flags);
            SetText();
            return 0;

        case MSG_XWINDOWS_SET_RECT:
            m_fillRect = cursor.PeekPayloadRect();
            m_rect = cursor.PeekPayloadRect();

            m_rect.left = m_rect.left * (float)m_width + m_width * 0.00875;
            m_rect.right = m_rect.right * (float)m_width - m_width * 0.00875;
            m_rect.top = m_rect.top * (float)m_height + m_height * 0.00875;
            m_rect.bottom = m_rect.bottom * (float)m_height - m_height * 0.00875;

            SetText();
            m_rect.Floor();
            m_knobX = (long)m_rect.left;
            m_ready = 1;
            return 0;

        case MSG_XWINDOWS_SET_TEXT:
        {
            long length = (long)cursor.PeekWord();
            cursor.SkipWords(1);

            CopyMessageText(text, sizeof(text), cursor.PeekText(), length);

            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_child, m_id, "s", strlen(text) + 1, text);

            m_flags |= 4;
            return 0;
        }

        case MSG_XWINDOWS_SET_NOTIFY_TARGET:
            m_notifyId = cursor.PeekWord(0);
            m_notifyOwner = cursor.PeekPointer(1);
            return 0;

        case MSG_XWINDOWS_GET_VALUE:
            return (dword)m_value;
    }

    return 0;
}

long WS_SLIDER::ProcessMessage(dword msg, dword, dword)
{

    POINT point;
    GetCursorPos(&point);

    if (!m_ready)
        return 0;

    switch (msg)
    {
        case WM_MOUSEMOVE:
            if (m_drag == 1)
                TrackPoint(&point);
            return 0;

        case WM_LBUTTONDOWN:
        {
            if (!m_rect.IsInside(point.x, point.y))
                return 0;

            m_dragOffset = -300;

            if (point.x < m_knobX)
                m_drag = 0;

            if (point.x > m_knobX + m_handleW)
                m_drag = 2;

            if (point.x >= m_knobX && point.x <= m_knobX + m_handleW)
                m_drag = 1;

            TrackPoint(&point);
            return 1;
        }

        case WM_LBUTTONUP:
            m_drag = -1;
            return 0;
    }

    return 0;
}
