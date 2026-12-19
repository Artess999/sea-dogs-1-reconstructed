#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "INTRODUCTION_NEW.h"

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new INTRODUCTION;
}

INTRODUCTION::~INTRODUCTION()
{
    ReleaseSurfaces();
    if (m_font)
        delete m_font;
    m_api->v33(1.0f, 0);
    free(m_textBuffer);
}

dword INTRODUCTION::Init(void *api)
{
    m_api = (INTRO_API *)api;
    if (!api)
        return 0;

    m_serviceA = (INTRO_API *)m_api->v60((dword)-1);
    if (!m_serviceA)
        return 0;

    dword h2 = m_api->v50(2);
    m_renderApi = (INTRO_RENDER_API *)m_api->v59(h2);
    dword h1 = m_api->v50(1);
    m_api2d = (INTRO_API2D *)m_api->v59(h1);
    RegisterApi2D(m_api2d);
    m_api->v62(1, unk_04, 0);
    dword h3 = m_api->v50(3);
    m_sound = (INTRO_SOUND_API *)m_api->v59(h3);
    if (!m_sound)
        return 0;

    m_0C = 1;
    m_textBuffer = 0;
    m_3394C = 0;
    m_pendingStop = 0;
    m_surfaceA = (dword)-1;
    m_api->v29(&m_size);
    INTRO_SIZE clientSize;
    clientSize.width = 0;
    clientSize.height = 0;
    m_api->v29(&clientSize);
    m_texture = m_renderApi->v06(aToolbarWhiteZa);

    float w = (float)m_size.width;
    float h = (float)m_size.height;
    for (int i = 0; i < 5; ++i)
    {
        m_faces[i].x = 0;
        m_faces[i].y = 0;
        m_faces[i].u = 0;
        m_faces[i].v = 0.5f;
        m_faces[i].color = 0x00FFFFFF;
        m_faces[i].back = 0xFF000000;
        m_faces[i].a = 0;
        m_faces[i].b = 0;
    }
    m_faces[1].x = w;
    m_faces[2].x = w;
    m_faces[2].y = h;
    m_faces[3].y = h;
    m_faces[4] = m_faces[0];

    m_clientRect.left = 0;
    m_clientRect.top = 0;
    m_clientRect.right = clientSize.width;
    m_clientRect.bottom = clientSize.height;
    m_surfaceA = CreateManagedSurface(&m_clientRect);
    m_surfaceB = CreateManagedSurface(&m_clientRect);
    if ((int)m_surfaceA < 0)
        return 0;
    m_scaleX = (float)clientSize.width * 0.00125f;
    m_scaleY = (float)clientSize.height * 0.0016666667f;
    SetCurrentSurface(m_surfaceA);
    SetRenderScale(m_scaleX, m_scaleY);
    SetCurrentSurface(m_surfaceA);
    m_textX = (int)(m_scaleX * 3.0f);
    m_textY = (int)(m_scaleY * 3.0f);
    m_lineSpeed = 0.5f;
    m_data.CheckAll();

    INTRO_FONT *font = new INTRO_FONT(m_api, m_api2d);
    if (font)
        font->m_scale = m_scaleY;
    m_font = font;
    m_api->v77(2, 0);
    m_serviceA->v46(0x205, 5, 0, (dword)aSll, strlen(aMain) + 1,
                    (dword)aMain_0, 2, 100);
    m_textBox = 0;
    m_wrapper = new INTRO_API2D_WRAPPER(m_api, 0);
    LoadConfig(-1);

    m_fade = 1.0f;
    m_state = 1;
    m_baseAlpha = 1.2f;
    m_elapsed = 0.0f;
    m_fadeA = 0.0f;
    m_fadeB = 1.0f;
    m_colA = 1.0f;
    m_colB = 0.0f;
    SetTimeValue(GetTickCount());
    m_lastTime = GetTickCount();
    m_navId = m_api->v42(aNavigator, 0);
    m_surfaceId = (dword)m_api->v46(0x7EE, m_navId, 0, (dword)aLl, 1, 0x384);
    m_scroll = 0.0f;
    m_scrollDelay = 0.0f;
    m_shade = 255;
    return 1;
}

dword INTRODUCTION::Realize(dword delta)
{
    (void)delta;
    POINT pt;
    GetCursorPoint(&pt);
    dword now = GetTickCount();
    m_delta = now - m_lastTime;
    m_34AAC = now;
    m_lastTime = now;
    INTRO_GAME_INFO *gi = (INTRO_GAME_INFO *)m_api->v31();
    INTRO_VIEW *view = (INTRO_VIEW *)m_api->v75(0);

    if (m_state)
    {
        float v10 = m_elapsed * 0.00066666666f;
        if ((int)m_state > 0)
            v10 = 1.0f - v10;
        m_fade = v10;
        m_api->v33(m_fade, 0);

        m_fadeA = 0.0f;
        m_fadeB = 1.0f;
        m_elapsed = m_elapsed + (float)m_delta;
        float v14 = m_elapsed * 0.00066666666f;
        float v15 = v14 * 105.0f;
        if ((int)m_state > 0)
        {
            m_shade = (dword)(int)(255.0f - v15);
            m_colB = v14 * 0.15000001f;
            m_colA = 1.0f - v14 * 0.15000001f;
        }
        else
        {
            m_shade = (dword)(int)(v15 + 150.0f);
            m_colB = 0.15000001f - v14 * 0.15000001f;
            m_colA = v14 * 0.15000001f + 0.85000002f;
        }
        m_fadeA = 0.0f;
        m_fadeB = (float)m_size.width;
        float hdca = (float)m_size.height * m_colB;
        m_colB = hdca;
        float v18 = (float)m_size.height * m_colA;
        m_colA = v18;
        view->unk_34 = (dword)(long)hdca;
        view->unk_3C = (dword)(long)v18;
        view->unk_00 = 1;
        float v21 = v14 * 0.2f * (float)m_state + m_baseAlpha;
        m_alpha = v21;
        view->unk_10 = v21;
        m_api->v71(0, view);
        if (m_elapsed < 1500.0f)
            return 1;

        m_baseAlpha = m_alpha;
        if (m_state == (dword)-1)
        {
            m_api->v45(0x11, 0, 0, (dword)aS_4, (dword)strlen(aNone), (dword)aNone_0);
            m_api->v77(2, 0);
            m_serviceA->v46(0xBC3, 5, 0, 0);
            if ((gi->m_flags14 & 1) != 0)
                m_renderApi->v27(2, 2);
            m_api->v46(2030, m_navId, 0, (dword)aLl_0,
                       (m_surfaceId == 0) ? 1 : 0, 900);
        }
        if (m_state == 1)
        {
            if ((gi->m_flags14 & 1) != 0)
                m_renderApi->v27(2, 0);
            g_api2dGlobal->v05(0, m_surfaceA, (dword)-2, &m_clientRect,
                               &m_clientRect, 0);
            g_api2dGlobal->v05(0, m_surfaceB, (dword)-2, &m_clientRect,
                               &m_clientRect, 0);
            m_api->v46(34, 0, 1, 0);
            m_api->v77(2, 0);
            HDC hdc = g_api2dGlobal->v13(m_surfaceB);
            int sumR = 0;
            int sumG = 0;
            int sumB = 0;
            for (int i = 200; i > 0; --i)
            {
                int x = rand() % (m_rectA.right - m_rectA.left) +
                        m_rectA.left;
                int y = rand() % (m_rectA.bottom - m_rectA.top) +
                        m_rectA.top;
                COLORREF c = GetPixel(hdc, x, y);
                sumR += (unsigned char)c;
                sumG += (unsigned char)(c >> 8);
                sumB += (unsigned char)(c >> 16);
            }
            m_font->m_hasAvg = 1;
            m_font->m_avgR = sumR / 200;
            m_font->m_avgG = sumG / 200;
            m_font->m_avgB = sumB / 200;
            g_api2dGlobal->v12(m_surfaceB, hdc);
            LoadRecord(m_recordName);
        }
        m_state = 0;
        return 1;
    }

    if (m_scrollDelay > 0.0f)
    {
        m_scrollDelay -= (float)m_delta;
    }
    else
    {
        INTRO_TEXTBOX *tb = m_textBox;
        int limit = tb->m_lineHeight * tb->m_lineCount + m_rectB.bottom + 30;
        float v34 = (float)tb->m_lineHeight * m_lineSpeed * (float)m_delta * 0.001f +
                    m_scroll;
        m_scroll = v34;
        if ((double)v34 >= (double)limit)
        {
            m_api->v46(34, 0, 2, 0);
            m_state = (dword)-1;
            m_elapsed = 0.0f;
            m_api->v77(2, 0);
        }
    }

    if (m_pendingStop)
    {
        m_serviceA->v46(0xBC3, 5, 0, 0);
        m_pendingStop = 0;
        m_api->v45(0x0C, 0, unk_04, 0);
    }
    return 1;
}

dword INTRODUCTION::f4(dword a, dword b)
{
    (void)a;
    if (m_api->v73(b))
        return 0;
    if (m_state)
    {
        m_renderApi->v27(0x0F, 0);
        m_renderApi->v27(0x1B, 1);
        m_renderApi->v27(0x13, 1);
        m_renderApi->v27(0x14, 3);
        dword shade = m_shade | (m_shade << 8);
        shade |= shade << 8;
        for (int i = 0; i < 5; ++i)
            m_faces[i].color = shade;
        m_renderApi->v12(&m_faces[0], m_texture);
        m_renderApi->v12(&m_faces[2], m_texture);
        m_renderApi->v27(0x1B, 0);
        return 1;
    }
    BlitRect(m_surfaceA, m_surfaceB, &m_rectC, 0, 0, 0);
    for (int i = 0; i < m_textBox->m_lineCount; ++i)
    {
        int dy = (int)((double)(m_textBox->m_lineHeight * i + m_rectC.bottom) -
                       m_scroll);
        int dx = (int)((double)m_rectC.left);
        BlitSurface(m_surfaceA, m_lineIds[i], &m_rectC, dx, dy, 1);
    }
    g_api2dGlobal->v05(0, m_surfaceA, (dword)-2, &m_clientRect,
                       &m_clientRect, 0);
    return 1;
}

int INTRODUCTION::LoadConfig(int a2)
{
    INTRO_IDF idf;
    m_fracLeft = 0.2f;
    m_fracTop = 0.2f;
    m_fracRight = 0.8f;
    m_fracBottom = 0.8f;
    m_fontColor = 0xFFFFFF;
    strcpy(m_fontName, aSeadogs);
    m_fontSize = 45;

    if (!idf.Open(FileName))
        return 0;

    int rec = a2;
    if (rec < 0)
        rec = idf.FindRecord(aDefaultSetting);
    if (rec < 0)
        return 0;

    const char *v;
    v = idf.FindField(rec, String1);
    if (v)
        sscanf(v, Format, &m_fracLeft, &m_fracTop, &m_fracRight,
               &m_fracBottom);
    v = idf.FindField(rec, aFont);
    if (v)
        sscanf(v, aDS, &m_fontSize, m_fontName);
    v = idf.FindField(rec, aRgb1);
    if (v)
    {
        int r, g, b;
        sscanf(v, aDDD, &r, &g, &b);
        m_fontColor = (r & 0xFF) | ((g & 0xFF) << 8) | ((b & 0xFF) << 16);
    }
    v = idf.FindField(rec, aTime2shade);
    if (v)
        sscanf(v, aD, &m_time2Shade);
    v = idf.FindField(rec, aLineSpeed);
    if (v)
        sscanf(v, g_fmtF_a, &m_lineSpeed);

    m_rectA.left = (long)((double)m_size.width * m_fracLeft);
    m_rectA.top = (long)((double)m_size.height * m_fracTop);
    m_rectA.right = (long)((double)m_size.width * m_fracRight);
    m_rectA.bottom = (long)((double)m_size.height * m_fracBottom);

    m_rectB = m_rectA;
    m_rectC = m_rectA;
    RECT rect = m_rectA;

    int width = m_rectB.right - m_rectB.left;
    int height = m_rectB.bottom - m_rectB.top;
    m_rectB.left = 0;
    m_rectB.top = 0;
    m_rectB.right = width;
    m_rectB.bottom = height;
    m_rectC.right += 10;

    m_textBox = m_wrapper->CreateText(0, &rect, m_fontName, m_font,
                                      m_fontSize, m_surfaceA, NullSub1, this);
    m_textBox->m_color = m_fontColor;
    idf.Close();
    return 1;
}

void INTRODUCTION::LoadRecord(const char *name)
{
    INTRO_IDF idf;
    if (idf.Open(aResourceWorlds_7))
    {
        int rec = idf.FindRecord(name);
        if (rec >= 0)
        {
            const char *music = idf.FindField(rec, aMusic_0);
            if (music)
                m_sound->v04((char *)music, 1);

            const char *text = idf.FindField(rec, aText_2);
            if (text)
            {
                char *textData = LoadTextResource(text);
                m_textBuffer = textData;
                if (textData)
                    m_textBox->SetText(textData);

                RECT v20 = m_rectB;
                v20.right = m_textX + v20.right;
                v20.bottom = m_textY + m_textBox->m_lineHeight;

                char Destination[1024];
                int lineCount = m_textBox->m_lineCount;
                if (lineCount > 0)
                {
                    float v18 = (float)(((double)m_rectB.left + (double)m_rectB.right) * 0.5);
                    for (int i = 0; i < lineCount; ++i)
                    {
                        const char *src = m_textBox->m_lines[i].start;
                        int count = m_textBox->m_lines[i].count;
                        strncpy(Destination, src, count);
                        Destination[count] = 0;
                        m_lineIds[i] = (int)CreateManagedSurface(&v20);
                        IntroDrawText(m_font, m_textBox->m_fontName, m_textBox->m_fontSize,
                                      m_lineIds[i], (int)((double)m_textX + v18), m_textY, 1, 0,
                                      0x80808, aS_5, Destination);
                        IntroDrawText(m_font, m_textBox->m_fontName, m_textBox->m_fontSize,
                                      m_lineIds[i], (int)v18, 0, 1, 0, m_textBox->m_color,
                                      aS_6, Destination);
                    }
                }
                idf.Close();
            }
        }
    }
}

struct INTRO_MESSAGE_TEXT
{
    MESSAGE_HEAD head;      // +0x00 .. +0x0F
    dword length;           // +0x10
    char  text[1];          // +0x14
};

dword INTRODUCTION::ProcessMessage(MESSAGE *message)
{
    if (!message)
        return 0;
    MESSAGE_HEAD head = message->head;
    if (head.type == 14)
    {
        INTRO_MESSAGE_TEXT *m = (INTRO_MESSAGE_TEXT *)message;
        memcpy(m_recordName, m->text, m->length);
    }
    else if (head.type == 23)
    {
        m_serviceA->v46(0x205, 5, 0, (dword)aSll_0,
                        strlen(aMain_1) + 1, (dword)aMain_2, 2, 600);
        m_api->v77(2, 0);
        return 1;
    }
    return 1;
}

dword INTRODUCTION::f5(dword a, dword b, dword c)
{
    (void)c;
    switch (a)
    {
    case 0x100:
        if (b != 0x1B && b != 0x20)
            return 1;
    case 0x202:
        m_state = (dword)-1;
        m_elapsed = 0.0f;
        m_api->v46(0x22, 0, 2, 0);
        m_api->v77(2, 0);
        return 1;
    case 0x20A:
        {
            int delta = (int)(short)((b >> 16) & 0xFFFF);
            m_scrollDelay = 3000.0f;
            float step = (float)delta * 0.0083333338f;
            step = step * m_textBox->m_lineHeight;
            step = step * -0.5f;
            m_scroll += step;
        }
        return 1;
    default:
        return 1;
    }
}

char * INTRODUCTION::LoadTextResource(const char *name)
{
    INTRO_GAME_INFO *gi = (INTRO_GAME_INFO *)m_api->v31();
    if (!gi)
        return 0;

    char Buffer[512];
    sprintf(Buffer, aResourceTextsS_0, gi->m_name, name);
    HANDLE h = CreateFileA(Buffer, GENERIC_READ, 0, NULL, OPEN_EXISTING,
                           FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE)
        return 0;

    DWORD size = GetFileSize(h, NULL);
    char *raw = (char *)malloc(size);
    char *out = (char *)malloc(2 * size);
    DWORD read;
    ReadFile(h, raw, size, &read, NULL);
    CloseHandle(h);

    char *src = raw;
    char *dst = out;
    DWORD remaining = size;
    while (remaining)
    {
        char ch = *src;
        if (ch == 10 && src[1] == 13)
        {
            src += 2;
            remaining -= 2;
            *dst++ = 13;
            continue;
        }
        if (ch == 13 && src[1] == 10)
        {
            src += 2;
            remaining -= 2;
            *dst++ = 13;
            continue;
        }
        if (ch == 9)
        {
            *dst++ = ' ';
            *dst++ = ' ';
            *dst++ = ' ';
            *dst++ = ' ';
            ++src;
            --remaining;
            continue;
        }
        if (ch == 10 || ch == 13)
        {
            ++src;
            --remaining;
            *dst++ = 13;
            continue;
        }
        *dst++ = ch;
        ++src;
        --remaining;
    }
    *dst = 0;
    free(raw);
    return out;
}
