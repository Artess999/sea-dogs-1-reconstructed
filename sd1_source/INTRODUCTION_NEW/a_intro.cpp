#include <windows.h>
#include "message.h"
#include "game_data.h"
#include "sound_api.h"
#include "api2d.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "INTRODUCTION_NEW.h"
#include "message_cursor.h"

static __inline void InitFace(TEXTURED_FACE *face, dword color, float x, float y, float u, float v, float a, float b,
                              dword back)
{
    face->x = x;
    face->y = y;
    face->u = u;
    face->a = a;
    face->b = b;
    face->v = v;
    face->color = color;
    face->back = back;
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new INTRODUCTION;
}

INTRODUCTION::~INTRODUCTION()
{
    ReleaseSurfaces();
    if (m_font)
        delete m_font;
    m_api->GetSetTimeScale(1.0f, 0);
    free(m_textBuffer);
}

dword INTRODUCTION::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_dispatch = (VAPI *)m_api->GetCoreInterface(0xFFFFFFFF);
    if (!m_dispatch)
        return 0;

    m_renderApi = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    m_api2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);
    RegisterApi2D(m_api2d);
    m_api->SetWatcher(1, unk_04, 0);
    m_sound = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_sound)
        return 0;

    unk_0C = 1;
    m_textBuffer = 0;
    unk_3394C = 0;
    m_pendingStop = 0;
    m_surfaceA = 0xFFFFFFFF;
    m_api->GetScreenSize(&m_size);
    INTRO_SIZE clientSize;
    m_api->GetScreenSize(&clientSize);
    m_texture = m_renderApi->LoadTextureResource((dword)g_strToolbarWhiteZapolnenieTf);

    InitFace(&m_faces[0], 0x00FFFFFF, 0.0f, 0.0f, 0.0f, 0.5f, 0.0f, 0.0f, 0xFF000000);
    InitFace(&m_faces[1], 0x00FFFFFF, (float)m_size.width, 0.0f, 0.0f, 0.5f, 0.0f, 0.0f, 0xFF000000);
    InitFace(&m_faces[2], 0x00FFFFFF, (float)m_size.width, (float)m_size.height, 0.0f, 0.5f, 0.0f, 0.0f, 0xFF000000);
    InitFace(&m_faces[3], 0x00FFFFFF, 0.0f, (float)m_size.height, 0.0f, 0.5f, 0.0f, 0.0f, 0xFF000000);
    memcpy(&m_faces[4], &m_faces[0], sizeof(TEXTURED_FACE));

    memset(&m_clientRect, 0, sizeof(m_clientRect));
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
    font->m_scale = m_scaleY;
    m_font = font;
    m_api->SetupCursor(2, 0);
    m_dispatch->Send_Message(0x205, 5, 0, g_strSll, strlen(g_strMain_2) + 1, (dword)g_strMain, 2, 100);
    m_textBox = 0;
    m_wrapper = new INTRO_API2D_WRAPPER(m_api, 0);
    LoadConfig(-1);

    m_elapsed = 0.0f;
    m_fadeA = 0.0f;
    m_fadeB = 1.0f;
    m_colB = 0.0f;
    m_colA = 1.0f;
    m_state = 1;
    m_fade = 1.0f;
    m_baseAlpha = 1.2f;
    srand(GetTickCount());
    m_lastTime = GetTickCount();
    m_navId = m_api->FindEntityByName(g_strNavigator, 0);
    m_surfaceId = (dword)m_api->Send_Message(0x7EE, m_navId, 0, (char *)g_strLl, 1, 0x384);
    m_scroll = 0.0f;
    m_scrollDelay = 0.0f;
    m_shade = 255;
    return 1;
}

dword INTRODUCTION::Execute(dword delta)
{
    POINT pt;
    GetCursorPoint(&pt);
    dword now = GetTickCount();
    m_delta = now - m_lastTime;
    unk_34AAC = now;
    m_lastTime = now;
    INTRO_VIEW *view = (INTRO_VIEW *)m_api->GetCamera(0);

    if (m_state)
    {
        if ((int)m_state > 0)
            m_fade = 1.0f - m_elapsed * 0.00066666666f;
        else
            m_fade = m_elapsed * 0.00066666666f;
        m_api->GetSetTimeScale(m_fade, 0);

        m_fadeA = 0.0f;
        m_fadeB = 1.0f;
        m_elapsed = m_elapsed + (float)m_delta;
        float normalizedTime = m_elapsed * 0.00066666666f;
        if ((int)m_state > 0)
        {
            m_shade = TruncToDword(255.0f - normalizedTime * 105.0f);
            m_colB = normalizedTime * 0.15000001f;
            m_colA = 1.0f - normalizedTime * 0.15000001f;
        }
        else
        {
            m_shade = TruncToDword(normalizedTime * 105.0f + 150.0f);
            m_colB = 0.15000001f - normalizedTime * 0.15000001f;
            m_colA = normalizedTime * 0.15000001f + 0.85000002f;
        }
        m_fadeA = 0.0f;
        m_fadeB = (float)m_size.width;
        float colBHeight = (float)m_size.height * m_colB;
        m_colB = colBHeight;
        float colAHeight = (float)m_size.height * m_colA;
        m_colA = colAHeight;
        view->unk_34 = LongToDword(colBHeight);
        view->unk_3C = LongToDword(colAHeight);
        view->unk_00 = 1;
        m_alpha = (normalizedTime * 0.2f) * (float)(int)m_state + m_baseAlpha;
        view->unk_10 = m_alpha;
        m_api->UpdateCamera(0, view);
        if (m_elapsed < 1500.0f)
            return 1;

        m_baseAlpha = m_alpha;
        if (m_state == 0xFFFFFFFF)
        {
            m_api->Send_Command(0x11, 0, 0, g_strS, (dword)strlen(g_strNone_2) + 1, (dword)g_strNone);
            m_api->SetupCursor(2, 0);
            m_dispatch->Send_Message(0xBC3, 5, 0, 0);
            GAME_INFO *gi = (GAME_INFO *)m_api->GetGameConfig();
            if ((gi->m_aliasing & 1) != 0)
                m_renderApi->SetRenderState(RENDER_STATE_ANTIALIAS, RENDER_ANTIALIAS_SORTINDEPENDENT);
            m_api->Send_Message(2030, m_navId, 0, (char *)g_strLl_2, (m_surfaceId == 0) ? 1 : 0, 900);
        }
        if (m_state == 1)
        {
            GAME_INFO *gi = (GAME_INFO *)m_api->GetGameConfig();
            if ((gi->m_aliasing & 1) != 0)
                m_renderApi->SetRenderState(RENDER_STATE_ANTIALIAS, RENDER_ANTIALIAS_NONE);
            m_api2d->DrawSpriteBlend(0, m_surfaceA, (dword)-2, &m_clientRect, &m_clientRect, 0);
            m_api2d->DrawSpriteBlend(0, m_surfaceB, (dword)-2, &m_clientRect, &m_clientRect, 0);
            m_api->Send_Message(34, 0, 1, 0);
            m_api->SetupCursor(2, 0);
            int sumR = 0;
            int sumG = 0;
            int sumB = 0;
            HDC hdc = m_api2d->GetSpriteDC(m_surfaceB);
            for (int i = 200; i > 0; --i)
            {
                int x = rand() % (m_rectA.right - m_rectA.left);
                int y = rand() % (m_rectA.bottom - m_rectA.top);
                x += m_rectA.left;
                COLORREF c = GetPixel(hdc, x, y + m_rectA.top);
                sumR += c & 0xff;
                sumG += (c >> 8) & 0xff;
                sumB += (c >> 16) & 0xff;
            }
            m_font->m_hasAvg = 1;
            m_font->m_avgR = sumR / 200;
            m_font->m_avgG = sumG / 200;
            m_font->m_avgB = sumB / 200;
            m_api2d->ReleaseSpriteDC(m_surfaceB, hdc);
            LoadRecord(m_recordName);
        }
        m_state = 0;
        return 1;
    }

    if (m_scrollDelay <= 0.0f)
    {
        INTRO_TEXTBOX *tb = m_textBox;
        int limit = tb->m_lineHeight * tb->m_lineCount + m_rectB.bottom + 30;
        float newScroll = (float)tb->m_lineHeight * m_lineSpeed * (float)m_delta * 0.001f + m_scroll;
        m_scroll = newScroll;
        if (newScroll >= limit)
        {
            m_state = 0xFFFFFFFF;
            m_elapsed = 0.0f;
            m_api->Send_Message(34, 0, 2, 0);
            m_api->SetupCursor(2, 0);
        }
    }
    else
    {
        m_scrollDelay -= (float)m_delta;
    }

    if (m_pendingStop)
    {
        m_pendingStop = 0;
        m_dispatch->Send_Message(0xBBA, 5, 0, 0);
        m_api->Send_Command(0x0C, 0, unk_04, 0);
    }
    return 1;
}

long INTRODUCTION::Realize(dword delta, long viewIndex)
{
    if (m_api->GetCameraSlotByIndex(viewIndex))
        return 0;
    if (m_state)
    {
        m_renderApi->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
        m_renderApi->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
        m_renderApi->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ZERO);
        m_renderApi->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_SRCCOLOR);
        for (int i = 0; i < 5; ++i)
            m_faces[i].color = m_shade | (m_shade << 8) | (m_shade << 16);
        m_renderApi->DrawProjectedTriangles((dword)&m_faces[0], m_texture);
        m_renderApi->DrawProjectedTriangles((dword)&m_faces[2], m_texture);
        m_renderApi->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    }
    else
    {
        BlitRect(m_surfaceA, m_surfaceB, &m_rectC, 0, 0, 0);
        for (int i = 0; i < m_textBox->m_lineCount; ++i)
        {
            int dy = (int)((double)(m_textBox->m_lineHeight * i + m_rectC.bottom) - m_scroll);
            int dx = (int)(float)m_rectC.left;
            BlitSurface(m_surfaceA, m_lineIds[i], &m_rectC, dx, dy, 1);
        }
        m_api2d->DrawSpriteBlend(0, (dword)-2, m_surfaceA, &m_clientRect, &m_clientRect, 0);
    }
    return 1;
}

int INTRODUCTION::LoadConfig(int recordIndex)
{
    INTRO_IDF idf;
    m_fracLeft = 0.2f;
    m_fracTop = 0.2f;
    m_fracRight = 0.8f;
    m_fracBottom = 0.8f;
    m_fontColor = 0xFFFFFF;
    m_fontSize = 45;
    strcpy(m_fontName, g_strSeaDogs);

    if (!idf.Open(g_strResourceWorldsIntroductionIdf))
        return 0;

    int rec = recordIndex;
    if (rec < 0)
        rec = idf.FindRecord(g_strDefaultSettings);
    if (rec < 0)
        return 0;

    const char *fieldValue;
    fieldValue = idf.FindField(rec, g_strRect);
    if (fieldValue)
        sscanf(fieldValue, g_strFormatFloat4, &m_fracLeft, &m_fracTop, &m_fracRight, &m_fracBottom);
    fieldValue = idf.FindField(rec, g_strFont);
    if (fieldValue)
        sscanf(fieldValue, g_strFormatIntStr, &m_fontSize, m_fontName);
    fieldValue = idf.FindField(rec, g_strRgb1);
    if (fieldValue)
    {
        int r, g, b;
        sscanf(fieldValue, g_strFormatInt3, &r, &g, &b);
        m_fontColor = (r & 0xFF) | ((g & 0xFF) << 8) | ((b & 0xFF) << 16);
    }
    fieldValue = idf.FindField(rec, g_strTime2shade);
    if (fieldValue)
        sscanf(fieldValue, g_strFormatInt, &m_time2Shade);
    fieldValue = idf.FindField(rec, g_strLineSpeed);
    if (fieldValue)
        sscanf(fieldValue, g_fmtLineSpeed, &m_lineSpeed);

    m_rectA.left = (long)(m_size.width * m_fracLeft);
    m_rectA.right = (long)(m_size.width * m_fracRight);
    m_rectA.top = (long)(m_size.height * m_fracTop);
    m_rectA.bottom = (long)(m_size.height * m_fracBottom);

    m_rectB = m_rectA;
    m_rectC = m_rectA;
    RECT rect = m_rectA;

    int width = m_rectB.right - m_rectB.left;
    m_rectB.left = 0;
    int height = m_rectB.bottom - m_rectB.top;
    m_rectB.top = 0;
    m_rectB.right = width;
    m_rectB.bottom = height;
    m_rectC.right += 10;

    m_textBox = m_wrapper->CreateText(0, &rect, m_font, m_fontName, m_fontSize, m_surfaceA, IgnoreTextNotify, this);
    idf.Close();
    m_textBox->m_color = m_fontColor;
    return 1;
}

void INTRODUCTION::LoadRecord(const char *name)
{
    INTRO_IDF idf;
    if (idf.Open(g_strResourceWorldsIntroductionIdf_2))
    {
        int rec = idf.FindRecord(name);
        if (rec >= 0)
        {
            const char *music = idf.FindField(rec, g_strMusic);
            if (music)
                m_sound->PlayMusic((char *)music, 1);

            const char *text = idf.FindField(rec, g_strText);
            if (text)
            {
                char *textData = LoadTextResource(text);
                m_textBuffer = textData;
                if (textData)
                    m_textBox->SetText(textData);

                RECT lineRect = m_rectB;
                lineRect.right = m_textX + lineRect.right;
                lineRect.bottom = m_textY + m_textBox->m_lineHeight;

                char lineText[1024];
                int lineCount = m_textBox->m_lineCount;
                if (lineCount > 0)
                {
                    float centerX = (float)(((double)m_rectB.left + (double)m_rectB.right) * 0.5);
                    for (int i = 0; i < lineCount; ++i)
                    {
                        const char *src = m_textBox->m_lines[i].start;
                        int count = m_textBox->m_lines[i].count;
                        strncpy(lineText, src, count);
                        lineText[count] = 0;
                        m_lineIds[i] = (int)CreateManagedSurface(&lineRect);
                        IntroDrawText(m_font, m_textBox->m_fontName, m_textBox->m_fontSize, m_lineIds[i],
                                      (int)((double)m_textX + centerX), m_textY, 1, 0, 0x80808, g_strFormatStr,
                                      lineText);
                        IntroDrawText(m_font, m_textBox->m_fontName, m_textBox->m_fontSize, m_lineIds[i], (int)centerX,
                                      0, 1, 0, m_textBox->m_color, g_strFormatStr_2, lineText);
                    }
                }
                idf.Close();
            }
        }
    }
}

dword INTRODUCTION::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;
    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    switch (head.type)
    {
        case 14:
        {
            MESSAGE_EDIT *editMessage = (MESSAGE_EDIT *)pData;
            memcpy(m_recordName, editMessage->text, editMessage->length);
            break;
        }
        case 23:
            m_dispatch->Send_Message(0x205, 5, 0, g_strSll_2, strlen(g_strMain_4) + 1, (dword)g_strMain_3, 2, 600);
            m_api->SetupCursor(2, 0);
            break;
    }
    return 1;
}

dword INTRODUCTION::ProcessMessage(dword msg, dword wParam, dword lParam)
{
    switch (msg)
    {
        case WM_KEYDOWN:
            if (wParam != VK_ESCAPE && wParam != VK_SPACE)
                return 1;
        case WM_LBUTTONUP:
            m_state = 0xFFFFFFFF;
            m_elapsed = 0.0f;
            m_api->Send_Message(0x22, 0, 2, 0);
            m_api->SetupCursor(2, 0);
            return 1;
        case WM_MOUSEWHEEL:
        {
            int wheelDelta = ShortToInt((wParam >> 16) & 0xFFFF);
            m_scrollDelay = 3000.0f;
            float step = (float)wheelDelta * 0.0083333338f;
            step = step * m_textBox->m_lineHeight;
            step = step * -0.5f;
            m_scroll += step;
        }
            return 1;
        default:
            return 1;
    }
}

char *INTRODUCTION::LoadTextResource(const char *name)
{
    GAME_INFO *gi = (GAME_INFO *)m_api->GetGameConfig();
    if (!gi)
        return 0;

    char Buffer[512];
    sprintf(Buffer, g_strResourceTextsLangFile, gi->m_language, name);
    HANDLE h = CreateFileA(Buffer, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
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
    while (size > 0)
    {
        if ((*src == 10 && src[1] == 13) || (*src == 13 && src[1] == 10))
        {
            src += 2;
            size -= 2;
            *dst++ = 13;
            continue;
        }
        if (*src == 9)
        {
            *dst++ = ' ';
            *dst++ = ' ';
            *dst++ = ' ';
            *dst++ = ' ';
            ++src;
            --size;
            continue;
        }
        if (*src == 10 || *src == 13)
        {
            ++src;
            --size;
            *dst++ = 13;
            continue;
        }
        *dst++ = *src;
        ++src;
        --size;
    }
    *dst = 0;
    free(raw);
    return out;
}
