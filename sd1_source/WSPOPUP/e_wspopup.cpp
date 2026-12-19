#include <windows.h>
#include "api2d.h"
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "WSPOPUP.h"

static char g_wspopupType[] = "wspopup";
static char g_arial[] = "arial";
static char g_arialFont[] = "arial";
static char g_panelTexture[] = "icons\\message_terminal.tf";
static char g_wspopupClass[] = "wspopup";
static char g_idfFilename[] = "resource\\worlds\\wspopup.idf";
static char g_fontField[] = "font";
static char g_fontFormat[] = "%d,%s";
static char g_timesNewRoman[] = "times new roman";
static char g_fontRgb[] = "font_rgb";
static char g_rgbFormat1[] = "%d,%d,%d";
static char g_fontAntialias[] = "font_antialias";
static char g_rgbFormat2[] = "%d,%d,%d";

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    if (name && _strcmpi(name, g_wspopupType) != 0)
        return new WSPOPUP2;
    return new WSPOPUP;
}

WSPOPUP::WSPOPUP()
{
    unk_A4 = -1;
    memset(&m_rect, 0, sizeof(m_rect));
    memset(m_items, 0, sizeof(m_items));

    m_scrollNotify = 0;
    m_4190 = 0;
    m_418C = 0;
    m_count = 0;
    m_scrollY = 0.0f;
    m_scrollX = 0.0f;
    m_scrollState = 0;
    m_4194 = 1;
    m_scrollMode = -1;
    m_fontHeight = 17;
    strcpy(m_fontName, g_arial);
    m_font = -1;
}

dword WSPOPUP::InitResources()
{
    m_api->v29(&m_screenW);

    WSPOPUP_FONT * font = new WSPOPUP_FONT(m_api, m_api2d);
    m_fontObj = font;
    if (!m_fontObj)
        return 0;

    if (m_screenW < 800)
    {
        m_fontHeight = (long)((800.0f / (float)(8 * m_screenW) + 1.0f) *
                              (float)m_fontHeight);
    }

    font->m_scale = (float)m_screenH * 0.0016666667f;

    WSPopupFontInit(m_api2d);
    WSPopupFontSetMode(-2);
    WSPopupFontSetScale((float)m_screenW * 0.00125f,
                        (float)m_screenH * 0.0016666667f);

    m_visible = 1;
    unk_178 = 1;
    unk_90 = 0;
    m_ready = 0;
    unk_A4 = -1;
    memset(&m_rect, 0, sizeof(m_rect));

    m_font = (long)m_api->v87(g_arialFont, 10, 2);
    m_api->v88((dword)m_font);
    m_lineHeight = (long)m_api->v92();
    return 1;
}

dword WSPOPUP::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_service)
        return 0;

    m_api2d = (API2D *)m_api->v59(m_api->v50(), 1);
    if (!m_api2d)
        return 0;

    long size[2];
    m_api->v29(size);

    m_panelTexture = (long)m_service->v06(g_panelTexture);

    m_panelRect.left = 0;
    m_panelRect.top = 0;
    m_panelRect.right = 256;
    m_panelRect.bottom = 50;
    OffsetRect(&m_panelRect, size[0] - 261, 0);

    RECT rcA = {0, 0, 256, 50};
    RECT rcB = {0, 0, 256, 64};
    RECT rcC = {0, 0, 256, 52};
    m_panel.SetupTextured(m_panelTexture, rcA, m_service, rcB, rcC);

    if (!InitResources())
        return 0;

    long v9 = (long)m_api->v42(g_wspopupClass, 0);
    if (v9 != (long)m_id)
        (VAPI_CMD_OF(m_api))(m_api, 0x0C, 0, v9, 0);

    if (v9 > 0)
    {
        while (1)
        {
            long v10 = (long)m_api->v43();
            if (v10 <= 0)
                break;
            if (v10 != (long)m_id)
                (VAPI_CMD_OF(m_api))(m_api, 0x0C, 0, v10, 0);
        }
    }

    return 1;
}

void WSPOPUP::Draw()
{
    WSPOPUP_VIEW * view = (WSPOPUP_VIEW *)m_api->v75(0);

    RECT_F r = m_rect;
    r.top += m_scrollY;
    r.bottom += m_scrollY;

    RECT rc = m_panelRect;
    OffsetRect(&rc, 0, (long)m_scrollY);

    m_service->v27(0x17, 8);
    m_panel.SetRect(&rc);
    m_service->v27(0x17, 7);

    m_api->v88((dword)m_font);
    m_api->v22(&view->left);

    long half = m_count * m_lineHeight / 2;
    float y = (r.bottom + r.top) * 0.5f - (float)half - 5.0f;
    long i = 0;

    if (m_count <= 0)
        return;

    for (; i < m_count; ++i)
    {
        long width = (long)m_api->v93(m_items[i]);
        m_api->v90(0, 0, 0);

        long x = (long)((m_rect.left + m_rect.right - (float)width) * 0.5f +
                        1.0f);
        long y1 = (long)(y + 1.0f);
        m_api->v94((dword)x, (dword)y1, m_items[i]);

        m_api->v90(255, 255, 200);
        long x2 =
            (long)((m_rect.left + m_rect.right - (float)width) * 0.5f);
        long y2 = (long)y;
        m_api->v94((dword)x2, (dword)y2, m_items[i]);

        y += (float)m_lineHeight;
    }
}

int WSPOPUP::CheckScroll()
{
    float topPlus = m_rect.top + m_scrollY;
    long mode = m_scrollMode;
    float bottomPlus = m_rect.bottom + m_scrollY;

    switch (mode)
    {
    case 0:
        {
            if ((m_scrollState > 0 && topPlus >= m_rect.top) ||
                (m_scrollState < 0 && bottomPlus <= 0.0f))
                return 1;
        }
        break;
    case 2:
        {
            if ((m_scrollState > 0 && topPlus <= m_rect.top) ||
                (m_scrollState < 0 && (float)m_screenH <= topPlus))
                return 1;
        }
        break;
    }
    return 0;
}

void WSPOPUP::UpdateScroll(dword delta)
{
    if (m_scrollMode < 0)
        return;
    if (m_scrollState == 0)
        return;

    if (m_scrollState > 0)
    {
        float d = (float)(unsigned int)delta;
        float t = (float)(unsigned int)m_timePos;
        m_scrollX = m_scrollX - d * m_velX / t;
        m_scrollY = m_scrollY - d * m_velY / t;
        if (CheckScroll())
        {
            m_scrollX = 0.0f;
            m_scrollState = 0;
            m_scrollY = 5.0f;
        }
    }
    else if (m_scrollState < 0)
    {
        float d = (float)(unsigned int)delta;
        float t = (float)(unsigned int)m_timeNeg;
        m_scrollX = m_scrollX + d * m_velX / t;
        m_scrollY = m_scrollY + d * m_velY / t;
        if (CheckScroll())
        {
            m_scrollX = m_velX;
            m_scrollY = m_velY;
            m_scrollState = 0;
            if (m_scrollNotify)
                (VAPI_CMD_OF(m_api))(m_api, 0x0C, 0, m_id, 0);
        }
    }
}

dword WSPOPUP::Realize(dword delta)
{
    UpdateScroll(delta);
    return 0;
}

dword WSPOPUP::f4(dword a, dword b)
{
    (void)b;

    if (m_count > 0)
    {
        if (m_4194)
        {
            if (m_418C)
            {
                if (m_4190 >= 0)
                {
                    m_4190 -= a;
                    if (m_4190 < 0)
                    {
                        SetScroll(-1);
                        if (m_scrollMode < 0)
                            (VAPI_CMD_OF(m_api))(m_api, 0x0C, 0, m_id, 0);
                        m_scrollNotify = 1;
                    }
                }
            }
        }

        if (m_ready && (m_4194 || m_scrollMode >= 0))
            Draw();
    }

    return 0;
}

void WSPOPUP::SetScroll(int dir)
{
    long mode = m_scrollMode;
    if (mode < 0 || dir == 0)
        return;

    float diff = m_rect.bottom - m_rect.top;
    m_scrollY = 0.0f;
    m_scrollX = 0.0f;
    m_velX = 0.0f;
    m_velY = 0.0f;

    switch (mode)
    {
    case 0:
        {
            float v = -(diff + m_rect.top) - 5.0f;
            m_velY = v;
            m_scrollY = (dir > 0) ? v : 0.0f;
        }
        break;
    case 2:
        {
            float v = (float)m_screenH - m_rect.top;
            m_velY = v;
            m_scrollY = (dir > 0) ? v : 0.0f;
        }
        break;
    }
    m_scrollState = dir;
}

dword WSPOPUP::ProcessMessage(MESSAGE * message)
{
    MESSAGE_HEAD head;
    WSPOPUP_MESSAGE_CURSOR cursor;
    int record;
    int r;
    int g;
    int b;
    WSPOPUP_IDF file;

    if (!message)
    {
        return (dword)-1;
    }

    head = message->head;
    cursor.words = &message->reserved;

    switch ((int)head.type)
    {
    case 19:
        {
            long value = (long)*cursor.words;
            m_4194 = value;
            SetScroll(value != 0 ? 1 : -1);
        }
        break;

    case 14:
        {
            cursor.words++;
            m_rect = *cursor.rect;
            m_rect.top = 5.0f;
            m_rect.bottom = 50.0f;
            m_rect.left = (float)(m_screenW - 261);
            m_rect.right = (float)(m_screenW - 5);
            m_rect.Floor();

            if (head.id > 0x14 && file.Open(g_idfFilename))
            {
                cursor.bytes += 0x14;
                record = file.FindRecord(cursor.bytes);
                if (record >= 0)
                {
                    const char * value =
                        file.FindField(record, g_fontField);
                    if (value)
                    {
                        sscanf(value, g_fontFormat, &m_fontHeight,
                               m_fontName);
                        m_fontHeight = (long)((float)m_fontHeight * 800.0f /
                                              (float)m_screenW);
                        strcpy(m_fontName, g_timesNewRoman);
                    }

                    value = file.FindField(record, g_fontRgb);
                    if (value)
                    {
                        sscanf(value, g_rgbFormat1, &r, &g, &b);
                        m_color = (r & 0xFF) | ((g & 0xFF) << 8) |
                                  ((b & 0xFF) << 16);
                    }

                    value = file.FindField(record, g_fontAntialias);
                    if (value)
                    {
                        sscanf(value, g_rgbFormat2, &m_fontObj->unk_24,
                               &m_fontObj->unk_28, &m_fontObj->unk_2C);
                        m_fontObj->unk_30 = 1;
                    }
                }
                file.Close();
            }
            m_ready = 1;
        }
        return 0;

    case 13:
        if (m_count < 16)
        {
            long len = (long)*cursor.words;
            cursor.words++;
            memset(m_items[m_count], 0, 0x400);
            if (len >= 0x400)
                len = 0x3FF;
            memcpy(m_items[m_count], cursor.bytes, (size_t)len);
            ++m_count;
        }
        break;

    case 12:
        SetScroll(-1);
        if (m_scrollMode < 0)
            (VAPI_CMD_OF(m_api))(m_api, 0x0C, 0, m_id, 0);
        m_scrollNotify = 1;
        break;

    case 28:
        {
            long value = (long)*cursor.words;
            m_4190 = value;
            if (value < 0)
                m_418C = 0;
            else
                m_418C = 1;
        }
        break;

    case 36:
        m_scrollMode = (long)*cursor.words++;
        m_timePos = (long)cursor.words[0];
        m_timeNeg = (long)cursor.words[1];
        SetScroll(1);
        break;

    case 0x392:
        m_count = 0;
        break;

    case 0x399:
        m_4198 = (long)*cursor.words;
        break;

    default:
        break;
    }

    return 0;
}
