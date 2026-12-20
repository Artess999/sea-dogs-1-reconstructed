#include <windows.h>
#include "face.h"
#include <math.h>
#include <string.h>
#include "WS_SLIDER.h"

// The two module-level slots the reference keeps in .data: the widget pointer
// the layout code reads and the height Init computes from the screen width.
static WIDGET_OBJECT *g_widget = 0;
static float g_height = 0.0f;

// vapi slot 0xB8 takes the interface pointer as its first stack argument and a
// printf-style format ("l", "ll", "s"); reached through the interface's table.

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    (void)name;

    WS_SLIDER *item = new WS_SLIDER;

    if (!item)
        return 0;

    item->m_texture = (dword)-1;
    item->m_FC = (dword)-1;

    return item;
}

dword WS_SLIDER::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(), 2);

    if (!m_service)
        return 0;

    m_visible = 1;
    m_api->v29(&m_width);

    m_F0 = 1;
    g_height = (float)m_width * 0.00125f;
    m_B8 = 0;
    m_ready = 0;
    m_texture = (dword)-1;
    m_108 = 0;

    g_widget = (WIDGET_OBJECT *)m_api->v13(0);

    if (!g_widget)
        return 0;

    m_texture = m_service->v06("gold.tf");
    m_handleW = (long)(g_height * 8.0f);
    float margin = (float)m_handleW * 0.5f * g_height;
    m_margin = (long)margin;
    m_value = 0;
    m_min = 0;
    m_max = 0;
    m_drag = -1;

    m_child = m_api->v35("ws_background", 0x40, 0);
    m_flags = 0;

    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_child, (dword)-1, "l", 2);

    m_api->v62(1, m_id, 2);

    return 1;
}

// The two boxes: six faces over a rectangle, white faces with a black
// transparent back and the texture corner flags in the last four arguments.
void WS_SLIDER::BuildBox(RECT_F r, RECT_F uv, WS_BOX *out)
{
    memset(out, 0, sizeof(WS_BOX));

    for (int i = 0; i < 6; ++i)
    {
        out->face[i].color = 0x00FFFFFF;
        out->face[i].back = 0xFF000000;
        out->face[i].v = 0.5f;
        out->face[i].u = 0.99999f;
    }

    out->face[0].x = r.left;
    out->face[0].y = r.top;
    out->face[0].a = uv.left;
    out->face[0].b = uv.top;

    out->face[1].x = r.left;
    out->face[1].y = r.bottom;
    out->face[1].a = uv.left;
    out->face[1].b = uv.bottom;

    out->face[2].x = r.right;
    out->face[2].y = r.top;
    out->face[2].a = uv.right;
    out->face[2].b = uv.top;

    out->face[3].x = r.right;
    out->face[3].y = r.top;
    out->face[3].a = uv.right;
    out->face[3].b = uv.top;

    out->face[4].x = r.left;
    out->face[4].y = r.bottom;
    out->face[4].a = uv.left;
    out->face[4].b = uv.bottom;

    out->face[5].x = r.right;
    out->face[5].y = r.bottom;
    out->face[5].a = uv.right;
    out->face[5].b = uv.bottom;
}

// The visible pass: a horizontal bar across the track and the vertical knob at
// its current position, each drawn as two three-face halves.
static __inline RECT_F SliderUV()
{
    RECT_F uv = {0, 1.0f, 1.0f, 0};
    return uv;
}

void WS_SLIDER::Draw()
{
    RECT_F r = m_rect;

    if (m_flags & 2)
    {
        double off = (double)m_height * 0.0027;
        r.top = (float)(r.top + (off - 2.0));
        r.bottom = (float)(r.bottom - (off + 4.0));
    }

    if ((m_flags & 4) && g_widget)
        r.top += (float)(g_widget->fontHeight * 2);

    float barTop = (r.bottom - r.top) * 0.5f + r.top - g_height * 2.0f;
    float barBottom = g_height * 4.0f + barTop;

    RECT_F bar = r;
    bar.bottom = barBottom;
    bar.top = barTop;

    WS_BOX box;
    BuildBox(bar, SliderUV(), &box);

    m_service->v12(&box, m_texture);
    m_service->v12(&box.face[3], m_texture);

    RECT_F knob = r;
    knob.left = (float)m_knobX;
    knob.right = (float)m_handleW + knob.left;

    BuildBox(knob, SliderUV(), &box);

    m_service->v12(&box, m_texture);
    m_service->v12(&box.face[3], m_texture);
}

dword WS_SLIDER::Realize(dword delta)
{
    POINT point;
    GetCursorPos(&point);

    if (!m_rect.IsInside(point.x, point.y))
        return 0;

    long offset = m_dragOffset + delta;
    long x = point.x;
    long zone = delta;
    long pos = m_knobX;
    m_dragOffset = offset;

    if (x < pos)
        zone = 0;
    if (x > pos + m_handleW)
        zone = 2;

    if ((!m_drag || m_drag == 2) && m_drag == zone)
    {
        long step = offset / 80;
        if (offset == -300)
            step = 1;
        else if (step <= 0)
            return 0;

        m_dragOffset = offset - 80 * step;

        for (long i = step; i > 0; --i)
            TrackPoint(&point);
    }

    return 0;
}

dword WS_SLIDER::f4(dword a, dword b)
{
    (void)a;
    (void)b;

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

    long v = m_value;

    float knobX =
        (m_rect.right - m_rect.left - (float)m_handleW + g_height) / (float)(m_max - m_min) * (float)(v - m_min)
        + m_rect.left;
    m_knobX = (long)knobX;

    void *target = m_108;

    if (target)
        return (VAPI_EVENT_OF(target))(target, 0x38D, m_FC, m_id, "ll", v, target);
}

void WS_SLIDER::TrackPoint(POINT *point)
{
    float x = (float)point->x;
    float margin = (float)m_margin;
    float leftBound = margin + m_rect.left;

    if (x < leftBound)
        x = leftBound;

    float rightBound = m_rect.right - margin;

    if (x > rightBound)
        x = rightBound;

    float dx = x - leftBound;
    long range = m_max - m_min;
    float track = m_rect.right - m_rect.left - (float)m_handleW;
    float half = track / (float)range * 0.5f;

    long step = range ? range / 10 : 1;

    if (step <= 0)
        step = 1;

    switch (m_drag)
    {
        case 0:
            SetValue(m_value - step);
            break;

        case 1:
            SetValue((long)(floor((range * dx - half) / track + 0.5f) + m_min));
            break;

        case 2:
            SetValue(m_value + step);
            break;
    }
}

void WS_SLIDER::SetText()
{
    dword flags = m_flags;

    if ((flags & 0x80) && g_widget)
    {
        long h = g_widget->fontHeight;

        m_rect.bottom = (float)h + m_rect.top;

        if (flags & 2)
            m_rect.bottom = (float)m_height * 0.0054 + m_rect.bottom + 8.0;

        if (flags & 4)
            m_rect.bottom = (float)(2 * h + 4) + m_rect.bottom;
    }

    m_fillRect.bottom = m_rect.bottom / (float)m_height;

    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_child, m_id, "s", 16, &m_fillRect);
}

dword WS_SLIDER::ProcessMessage(MESSAGE *message)
{
    char text[0x100];

    if (!message)
        return (dword)-1;

    MESSAGE_HEAD msg = message->head;
    WS_SLIDER_MESSAGE_CURSOR cursor = {&message->reserved};

    switch ((long)msg.type)
    {
        case 0x0D:
        {
            long value = (long)*cursor.words++;
            if ((dword)(msg.id - 16) > 4)
            {
                m_min = (long)cursor.words[0];
                m_max = (long)cursor.words[1];
            }
            SetValue(value);
            return 0;
        }

        case 0x385:
            m_flags = *cursor.words;
            (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_child, m_id, "l", m_flags);
            SetText();
            return 0;

        case 0x387:
            m_fillRect = *(RECT_F *)&cursor.words[1];
            m_rect = *(RECT_F *)&cursor.words[1];

            m_rect.left = m_rect.left * (float)m_width + m_width * 0.00875;
            m_rect.right = m_rect.right * (float)m_width - m_width * 0.00875;
            m_rect.top = m_rect.top * (float)m_height + m_height * 0.00875;
            m_rect.bottom = m_rect.bottom * (float)m_height - m_height * 0.00875;

            SetText();
            m_rect.Floor();
            m_ready = 1;
            return 0;

        case 0x388:
        {
            long len = (long)*cursor.words++;

            if (len >= 0x104)
                len = 0x103;

            memset(text, 0, 0x104);
            memcpy(text, cursor.text, len);

            (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_child, m_id, "s", strlen(text) + 1, text);

            m_flags |= 4;
            return 0;
        }

        case 0x38A:
            m_FC = cursor.words[0];
            m_108 = (void *)cursor.words[1];
            return 0;

        case 0x38E:
            return (dword)m_value;
    }

    return 0;
}

dword WS_SLIDER::f5(dword a, dword b, dword c)
{
    (void)b;
    (void)c;

    POINT point;
    GetCursorPos(&point);

    if (!m_ready)
        return 0;

    switch (a)
    {
        case 0x200:
            if (m_drag == 1)
                TrackPoint(&point);
            return 0;

        case 0x201:
        {
            if (!m_rect.IsInside(point.x, point.y))
                return 0;

            long x = point.x;
            long knobX = m_knobX;

            m_dragOffset = -300;

            if (x < knobX)
                m_drag = 0;

            long right = knobX + m_handleW;

            if (x > right)
                m_drag = 2;

            if (x >= knobX && x <= right)
                m_drag = 1;

            TrackPoint(&point);
            return 1;
        }

        case 0x202:
            m_drag = -1;
            return 0;
    }

    return 0;
}
