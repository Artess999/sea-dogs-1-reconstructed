#include "engine_config.h"
#include <windows.h>
#include "message.h"
#include "game_data.h"
#include "sound_api.h"
#include "api2d.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "camera.h"
#include "INTRODUCTION_NEW.h"
#include "message_cursor.h"

static __inline void InitFace(TEXTURED_FACE *face, dword color, float x, float y, float texU, float texV, float quadX,
                              float quadY, dword back)
{
    face->x = x;
    face->y = y;
    face->u = texU;
    face->a = quadX;
    face->b = quadY;
    face->v = texV;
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
    if (m_api)
    {
        m_api->GetSetTimeScale(1.0f, 0);
    }
    free(m_textBuffer);
}

BOOL INTRODUCTION::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_dispatch = (VAPI *)m_api->GetCoreInterface(-1);
    if (!m_dispatch)
        return 0;

    m_renderApi = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    m_api2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);
    if (!m_renderApi || !m_api2d)
    {
        return 0;
    }
    RegisterApi2D(m_api2d);
    m_api->SetWatcher(1, m_id, 0);
    m_sound = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_sound)
        return 0;

    m_flags = 1;
    m_textBuffer = 0;
    unk_3394C = 0;
    m_pendingStop = 0;
    m_surfaceA = -1;
    m_api->GetScreenSize(&m_size);
    INTRO_SIZE clientSize;
    m_api->GetScreenSize(&clientSize);
    m_texture = m_renderApi->LoadTextureResource((dword) "toolbar\\white-zapolnenie.tf");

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
    if (m_surfaceA < 0)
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

    FONT *font = new FONT(m_api, m_api2d);
    font->m_scale = m_scaleY;
    m_font = font;
    m_api->SetupCursor(2, 0);
    m_dispatch->Send_Message(MSG_CORE_SET_STATUS_MESSAGE, 5, 0, "sll", strlen("Main") + 1, (dword) "Main", 2, 100);
    m_textBox = 0;
    m_wrapper = new UI_2D(m_api, 0);
    if (!LoadConfig(-1))
    {
        return 0;
    }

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
    m_navId = m_api->FindEntityByName("navigator", 0);
    m_surfaceId = (dword)m_api->Send_Message(MSG_NAVIGATOR_SET_SURFACE, m_navId, 0, (char *)"ll", 1, 0x384);
    m_scroll = 0.0f;
    m_scrollDelay = 0.0f;
    m_shade = 255;
    return 1;
}

long INTRODUCTION::Execute(dword delta)
{
    POINT point;
    GetCursorPoint(&point);
    dword now = GetTickCount();
    m_delta = now - m_lastTime;
    m_lastFrameTick = now;
    m_lastTime = now;
    ENGINE_CAMERA_RECORD *view = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(0);

    if (m_state)
    {
        if (m_state > 0)
            m_fade = 1.0f - m_elapsed * 0.00066666666f;
        else
            m_fade = m_elapsed * 0.00066666666f;
        m_api->GetSetTimeScale(m_fade, 0);

        m_fadeA = 0.0f;
        m_fadeB = 1.0f;
        m_elapsed = m_elapsed + (float)m_delta;
        float normalizedTime = m_elapsed * 0.00066666666f;
        if (m_state > 0)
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
        view->m_rect.top = LongToDword(colBHeight);
        view->m_rect.bottom = LongToDword(colAHeight);
        view->m_flags = 1;
        m_alpha = (normalizedTime * 0.2f) * (float)m_state + m_baseAlpha;
        view->m_fov = m_alpha;
        m_api->UpdateCamera(0, view);
        if (m_elapsed < 1500.0f)
            return 1;

        m_baseAlpha = m_alpha;
        if (m_state == -1)
        {
            m_api->Send_Command(MSG_ENGINE_SET_EXCLUSIVE_ENTITY, 0, 0, "s", (dword)strlen("none") + 1, (dword) "none");
            m_api->SetupCursor(2, 0);
            m_dispatch->Send_Message(MSG_CORE_INTRO_FINISHED, 5, 0, 0);
            ENGINE_CONFIG *gi = (ENGINE_CONFIG *)m_api->GetGameConfig();
            if ((gi->antialiasMode & 1) != 0)
                m_renderApi->SetRenderState(RENDER_STATE_ANTIALIAS, RENDER_ANTIALIAS_SORTINDEPENDENT);
            m_api->Send_Message(MSG_NAVIGATOR_SET_SURFACE, m_navId, 0, (char *)"ll", (m_surfaceId == 0) ? 1 : 0, 900);
        }
        if (m_state == 1)
        {
            ENGINE_CONFIG *gi = (ENGINE_CONFIG *)m_api->GetGameConfig();
            if ((gi->antialiasMode & 1) != 0)
                m_renderApi->SetRenderState(RENDER_STATE_ANTIALIAS, RENDER_ANTIALIAS_NONE);
            m_api2d->DrawSpriteBlend(0, m_surfaceA, (dword)-2, &m_clientRect, &m_clientRect, 0);
            m_api2d->DrawSpriteBlend(0, m_surfaceB, (dword)-2, &m_clientRect, &m_clientRect, 0);
            m_api->Send_Message(MSG_ENGINE_SET_LAYER_MODE, 0, 1, 0);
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
                COLORREF color = GetPixel(hdc, x, y + m_rectA.top);
                sumR += color & 0xff;
                sumG += (color >> 8) & 0xff;
                sumB += (color >> 16) & 0xff;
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
        CEdit *tb = m_textBox;
        if (!tb)
        {
            return 0;
        }
        int limit = tb->m_lineHeight * tb->m_lineCount + m_rectB.bottom + 30;
        float newScroll = (float)tb->m_lineHeight * m_lineSpeed * (float)m_delta * 0.001f + m_scroll;
        m_scroll = newScroll;
        if (newScroll >= limit)
        {
            m_state = -1;
            m_elapsed = 0.0f;
            m_api->Send_Message(MSG_ENGINE_SET_LAYER_MODE, 0, 2, 0);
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
        m_dispatch->Send_Message(MSG_CORE_RETURN_TO_MAIN_MENU, 5, 0, 0);
        m_api->Send_Command(MSG_ENGINE_DELETE_ENTITY, 0, m_id, 0);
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
        for (int i = 0; i < (int)(INTRODUCTION_FACE_COUNT); ++i)
            m_faces[i].color = m_shade | (m_shade << 8) | (m_shade << 16);
        m_renderApi->DrawProjectedTriangles((dword)&m_faces[0], m_texture);
        m_renderApi->DrawProjectedTriangles((dword)&m_faces[2], m_texture);
        m_renderApi->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    }
    else
    {
        BlitRect(m_surfaceA, m_surfaceB, &m_rectC, 0, 0, 0);
        if (!m_textBox)
        {
            return 1;
        }
        for (int i = 0; i < m_textBox->m_lineCount; ++i)
        {
            int dy = (int)((double)(m_textBox->m_lineHeight * i + m_rectC.bottom) - m_scroll);
            int dx = FloatToInt((float)m_rectC.left);
            BlitSurface(m_surfaceA, m_lineIds[i], &m_rectC, dx, dy, 1);
        }
        m_api2d->DrawSpriteBlend(0, (dword)-2, m_surfaceA, &m_clientRect, &m_clientRect, 0);
    }
    return 1;
}

int INTRODUCTION::LoadConfig(int recordIndex)
{
    IDF idf;
    m_fracLeft = 0.2f;
    m_fracTop = 0.2f;
    m_fracRight = 0.8f;
    m_fracBottom = 0.8f;
    m_fontColor = 0xFFFFFF;
    strcpy(m_fontName, "SeaDogs");
    m_fontSize = 45;

    if (!idf.Open("resource\\worlds\\INTRODUCTION.idf"))
        return 0;

    int rec = recordIndex;
    if (rec < 0)
        rec = idf.FindRecord("default_settings");
    if (rec < 0)
        return 0;

    const char *fieldValue;
    fieldValue = idf.FindField(rec, "rect");
    if (fieldValue)
        sscanf(fieldValue, "%f,%f,%f,%f", &m_fracLeft, &m_fracTop, &m_fracRight, &m_fracBottom);
    fieldValue = idf.FindField(rec, "font");
    if (fieldValue)
        sscanf(fieldValue, "%d,%255s", &m_fontSize, m_fontName);
    fieldValue = idf.FindField(rec, "rgb1");
    if (fieldValue)
    {
        int red, green, blue;
        sscanf(fieldValue, "%d,%d,%d", &red, &green, &blue);
        m_fontColor = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }
    fieldValue = idf.FindField(rec, "time2shade");
    if (fieldValue)
        sscanf(fieldValue, "%d", &m_time2Shade);
    fieldValue = idf.FindField(rec, "line_speed");
    if (fieldValue)
        sscanf(fieldValue, "%f", &m_lineSpeed);

    m_rectA.left = (long)(m_size.width * m_fracLeft);
    m_rectA.right = (long)(m_size.width * m_fracRight);
    m_rectA.top = (long)(m_size.height * m_fracTop);
    m_rectA.bottom = (long)(m_size.height * m_fracBottom);

    m_rectB = m_rectA;
    m_rectC = m_rectA;
    m_rectB.right -= m_rectB.left;
    m_rectB.left = 0;
    m_rectB.bottom -= m_rectB.top;
    dword fontColor = m_fontColor;
    m_rectC.right += 10;
    RECT rect = m_rectA;
    m_rectB.top = 0;

    CEdit *textBox =
        m_wrapper->CreateTextPanel(0, &rect, m_font, m_fontName, m_fontSize, m_surfaceA, IgnoreTextNotify, (dword)this);
    if (!textBox)
    {
        idf.Close();
        return 0;
    }
    textBox->m_color = fontColor;
    m_textBox = textBox;
    idf.Close();
    return 1;
}

void INTRODUCTION::LoadRecord(const char *name)
{
    IDF idf;
    if (idf.Open("resource\\worlds\\INTRODUCTION.idf"))
    {
        int rec = idf.FindRecord(name);
        if (rec >= 0)
        {
            const char *music = idf.FindField(rec, "music");
            if (music)
                m_sound->PlayMusic((char *)music, 1);

            const char *text = idf.FindField(rec, "text");
            if (text)
            {
                char *textData = LoadTextResource(text);
                m_textBuffer = textData;
                if (textData)
                    m_textBox->SetText(textData);

                RECT lineRect = m_rectB;
                lineRect.right = m_textX + lineRect.right;
                lineRect.bottom = m_textBox->m_lineHeight + m_textY;

                char lineText[1024];
                float left = (float)m_rectB.left;
                float right = (float)m_rectB.right;
                for (int i = 0; i < m_textBox->m_lineCount; ++i)
                {
                    float centerX = (left + right) * 0.5f;
                    int copyCount = m_textBox->m_lines[i].count;
                    if (copyCount < 0)
                    {
                        copyCount = 0;
                    }
                    if (copyCount >= (int)sizeof(lineText))
                    {
                        copyCount = (int)sizeof(lineText) - 1;
                    }
                    strncpy(lineText, m_textBox->m_lines[i].start, copyCount);
                    lineText[copyCount] = 0;
                    m_lineIds[i] = (int)CreateManagedSurface(&lineRect);
                    IntroDrawText(m_font, m_textBox->m_fontName, m_textBox->m_fontSize, m_lineIds[i],
                                  (int)(m_textX + centerX), m_textY, 1, 0, 0x80808, "%s", lineText);
                    IntroDrawText(m_font, m_textBox->m_fontName, m_textBox->m_fontSize, m_lineIds[i], (int)centerX, 0,
                                  1, 0, m_textBox->m_color, "%s", lineText);
                }
                idf.Close();
            }
        }
    }
}

long INTRODUCTION::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;
    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    switch (head.type)
    {
        case MSG_ENGINE_SET_DATA:
        {
            MESSAGE_EDIT *editMessage = (MESSAGE_EDIT *)pData;
            dword copyLength = editMessage->length;
            if (copyLength > INTRODUCTION_RECORD_NAME_CAPACITY - 1)
            {
                copyLength = INTRODUCTION_RECORD_NAME_CAPACITY - 1;
            }
            if (head.id >= sizeof(MESSAGE_HEAD) + sizeof(dword))
            {
                dword available = head.id - sizeof(MESSAGE_HEAD) - sizeof(dword);
                if (copyLength > available)
                {
                    copyLength = available;
                }
            }
            memcpy(m_recordName, editMessage->text, copyLength);
            m_recordName[copyLength] = 0;
            break;
        }
        case MSG_ENGINE_DEACTIVATE_INTERFACE:
            m_dispatch->Send_Message(MSG_CORE_SET_STATUS_MESSAGE, 5, 0, "sll", strlen("Main") + 1, (dword) "Main", 2,
                                     600);
            m_api->SetupCursor(2, 0);
            break;
    }
    return 1;
}

long INTRODUCTION::ProcessMessage(dword msg, dword wParam, dword lParam)
{
    switch (msg)
    {
        case WM_KEYDOWN:
            if (wParam != VK_ESCAPE && wParam != VK_SPACE)
                return 1;
        case WM_LBUTTONUP:
            m_state = -1;
            m_elapsed = 0.0f;
            m_api->Send_Message(MSG_ENGINE_SET_LAYER_MODE, 0, 2, 0);
            m_api->SetupCursor(2, 0);
            return 1;
        case WM_MOUSEWHEEL:
        {
            if (!m_textBox)
            {
                return 1;
            }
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
    ENGINE_CONFIG *gi = (ENGINE_CONFIG *)m_api->GetGameConfig();
    if (!gi)
        return 0;

    char Buffer[512];
    sprintf(Buffer, "RESOURCE\\TEXTS\\%s\\%s", gi->language, name);
    HANDLE fileHandle = CreateFileA(Buffer, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (fileHandle == INVALID_HANDLE_VALUE)
        return 0;

    DWORD size = GetFileSize(fileHandle, NULL);
    if (size == INVALID_FILE_SIZE || size > (DWORD)-1 / INTRODUCTION_TAB_EXPANSION_CAPACITY - 1)
    {
        CloseHandle(fileHandle);
        return 0;
    }
    char *raw = (char *)malloc(size ? size : 1);
    if (!raw)
    {
        CloseHandle(fileHandle);
        return 0;
    }
    char *out = (char *)malloc(INTRODUCTION_TAB_EXPANSION_CAPACITY * size + 1);
    if (!out)
    {
        free(raw);
        CloseHandle(fileHandle);
        return 0;
    }
    DWORD read = 0;
    ReadFile(fileHandle, raw, size, &read, NULL);
    CloseHandle(fileHandle);
    if (read != size)
    {
        free(raw);
        free(out);
        return 0;
    }

    char *src = raw;
    char *dst = out;
    while (size > 0)
    {
        if (size > 1 && ((*src == 10 && src[1] == 13) || (*src == 13 && src[1] == 10)))
        {
            src += INTRODUCTION_NEW_LINEBREAK_PAIR_LENGTH;
            size -= INTRODUCTION_NEW_LINEBREAK_PAIR_LENGTH;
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
