#include <windows.h>
#include "api2d.h"
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "WSPOPUP.h"
#include "message_cursor.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    if (name && _strcmpi(name, "wspopup") != 0)
        return new WSPOPUP2;
    return new WSPOPUP;
}

WSPOPUP::WSPOPUP()
{
    m_api = 0;
    m_service = 0;
    m_api2d = 0;
    unk_90 = 0;
    m_ready = 0;
    unk_98 = 0;
    m_screenW = 0;
    m_screenH = 0;
    unk_A4 = -1;
    memset(&m_rect, 0, sizeof(m_rect));
    memset(m_items, 0, sizeof(m_items));

    unk_4184 = -1;
    unk_4188 = 0;
    m_scrollNotify = 0;
    m_countdown = 0;
    m_countdownEnabled = 0;
    m_enabled = 1;
    m_windowScale = 0;
    m_color = 0;
    m_lineHeight = 0;
    m_count = 0;
    m_scrollY = 0.0f;
    m_scrollX = 0.0f;
    m_velX = 0.0f;
    m_velY = 0.0f;
    m_scrollState = 0;
    m_scrollMode = -1;
    m_timeNeg = 0;
    m_timePos = 0;
    m_panelTexture = INVALID_TEXTURE;
    m_fontHeight = 17;
    m_fontName[0] = 0;
    strcpy(m_fontName, "arial");
    m_font = INVALID_FONT;
    m_fontObj = 0;
}

dword WSPOPUP::InitResources()
{
    m_api->GetScreenSize(&m_screenW);

    WSPOPUP_FONT *fontHelper = new WSPOPUP_FONT(m_api, m_api2d);
    m_fontObj = fontHelper;
    if (!m_fontObj)
        return 0;

    if (m_screenW < 800)
    {
        m_fontHeight = (long)((800.0f / (float)(8 * m_screenW) + 1.0f) * (float)m_fontHeight);
    }

    fontHelper->m_scale = (float)m_screenH * 0.0016666667f;

    WSPopupFontInit(m_api2d);
    WSPopupFontSetMode(-2);
    WSPopupFontSetScale((float)m_screenW * 0.00125f, (float)m_screenH * 0.0016666667f);

    m_flags = 1;
    unk_178 = 1;
    unk_90 = 0;
    m_ready = 0;
    unk_A4 = -1;
    memset(&m_rect, 0, sizeof(m_rect));

    m_font = m_api->LoadFontPage("arial", 10, 2);
    m_api->SetCurrentFontPage(m_font);
    m_lineHeight = (long)m_api->GetFontHeight();
    return 1;
}

BOOL WSPOPUP::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_api2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);
    if (!m_api2d)
        return 0;

    long screenSize[WSPOPUP_SCREEN_SIZE_COMPONENT_COUNT];
    m_api->GetScreenSize(screenSize);

    m_panelTexture = m_service->LoadTextureResource((dword) "icons\\message_terminal.tf");

    RECT panelRectC;
    memset(&panelRectC, 0, sizeof(panelRectC));
    panelRectC.right = 256;
    panelRectC.bottom = 52;
    RECT panelRectB = panelRectC;
    panelRectB.bottom = 64;
    RECT panelRectA = panelRectC;
    panelRectA.bottom = 50;
    m_panelRect = panelRectA;
    OffsetRect(&m_panelRect, screenSize[0] - 261, 0);
    m_panel.SetupTextured(m_panelTexture, panelRectA, m_service, panelRectB, panelRectC);

    if (!InitResources())
        return 0;

    long existingId = (long)m_api->FindEntityByName("wspopup", 0);
    if (existingId != (long)m_id)
        (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, existingId, 0);

    if (existingId > 0)
    {
        while (1)
        {
            long nextId = (long)m_api->SelectNextEntity();
            if (nextId <= 0)
                break;
            if (nextId != (long)m_id)
                (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, nextId, 0);
        }
    }

    return 1;
}

void WSPOPUP::Draw()
{
    ENGINE_CAMERA_RECORD *cameraView = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(0);
    if (!cameraView)
    {
        return;
    }

    RECT_F textRect = m_rect;
    textRect.top += m_scrollY;
    textRect.bottom += m_scrollY;

    RECT panelRect = m_panelRect;
    OffsetRect(&panelRect, 0, (long)m_scrollY);

    m_service->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_ALWAYS);
    m_panel.SetRect(&panelRect);
    m_service->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_GREATEREQUAL);

    m_api->SetCurrentFontPage(m_font);
    m_api->SetFontCacheClipRect(&cameraView->m_rect);

    long halfTextHeight = m_count * m_lineHeight / 2;
    float textY = (textRect.bottom + textRect.top) * 0.5f - (float)halfTextHeight - 5.0f;
    long itemIndex = 0;

    if (m_count <= 0)
        return;

    for (; itemIndex < m_count; ++itemIndex)
    {
        long textWidth = (long)m_api->MeasureCurrentText(m_items[itemIndex]);
        m_api->SetFontColor(0, 0, 0);

        long shadowX = (long)((m_rect.left + m_rect.right - (float)textWidth) * 0.5f + 1.0f);
        long shadowY = (long)(textY + 1.0f);
        m_api->DrawCurrentPageText((dword)shadowX, (dword)shadowY, m_items[itemIndex]);

        m_api->SetFontColor(255, 255, 200);
        long glyphX = (long)((m_rect.left + m_rect.right - (float)textWidth) * 0.5f);
        long glyphY = (long)textY;
        m_api->DrawCurrentPageText((dword)glyphX, (dword)glyphY, m_items[itemIndex]);

        textY += (float)m_lineHeight;
    }
}

int WSPOPUP::CheckScroll()
{
    float topWithScroll = m_rect.top + m_scrollY;
    long scrollMode = m_scrollMode;
    float bottomWithScroll = m_rect.bottom + m_scrollY;

    switch (scrollMode)
    {
        case 0:
        {
            if ((m_scrollState > 0 && topWithScroll >= m_rect.top) || (m_scrollState < 0 && bottomWithScroll <= 0.0f))
                return 1;
        }
        break;
        case 2:
        {
            if ((m_scrollState > 0 && topWithScroll <= m_rect.top)
                || (m_scrollState < 0 && (float)m_screenH <= topWithScroll))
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
        float deltaFloat = UIntToFloat(delta);
        float timeFloat = UIntToFloat(m_timePos);
        m_scrollX = m_scrollX - deltaFloat * m_velX / timeFloat;
        m_scrollY = m_scrollY - deltaFloat * m_velY / timeFloat;
        if (CheckScroll())
        {
            m_scrollX = 0.0f;
            m_scrollState = 0;
            m_scrollY = 5.0f;
        }
    }
    else if (m_scrollState < 0)
    {
        float deltaFloat = UIntToFloat(delta);
        float timeFloat = UIntToFloat(m_timeNeg);
        m_scrollX = m_scrollX + deltaFloat * m_velX / timeFloat;
        m_scrollY = m_scrollY + deltaFloat * m_velY / timeFloat;
        if (CheckScroll())
        {
            m_scrollX = m_velX;
            m_scrollY = m_velY;
            m_scrollState = 0;
            if (m_scrollNotify)
                (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_id, 0);
        }
    }
}

long WSPOPUP::Execute(dword delta)
{
    UpdateScroll(delta);
    return 0;
}

long WSPOPUP::Realize(dword delta, long)
{

    if (m_count > 0)
    {
        if (m_enabled)
        {
            if (m_countdownEnabled)
            {
                if (m_countdown >= 0)
                {
                    m_countdown -= delta;
                    if (m_countdown < 0)
                    {
                        SetScroll(-1);
                        if (m_scrollMode < 0)
                            (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_id, 0);
                        m_scrollNotify = 1;
                    }
                }
            }
        }

        if (m_ready && (m_enabled || m_scrollMode >= 0))
            Draw();
    }

    return 0;
}

void WSPOPUP::SetScroll(int dir)
{
    long scrollMode = m_scrollMode;
    if (scrollMode < 0 || dir == 0)
        return;

    float rectHeight = m_rect.bottom - m_rect.top;
    m_scrollY = 0.0f;
    m_scrollX = 0.0f;
    m_velX = 0.0f;
    m_velY = 0.0f;

    switch (scrollMode)
    {
        case 0:
        {
            float scrollDelta = -(rectHeight + m_rect.top) - 5.0f;
            m_velY = scrollDelta;
            m_scrollY = (dir > 0) ? scrollDelta : 0.0f;
        }
        break;
        case 2:
        {
            float scrollDelta = (float)m_screenH - m_rect.top;
            m_velY = scrollDelta;
            m_scrollY = (dir > 0) ? scrollDelta : 0.0f;
        }
        break;
    }
    m_scrollState = dir;
}

long WSPOPUP::ProcessMessage(LPBYTE pData)
{
    MESSAGE_HEAD messageHead;
    MESSAGE_PAYLOAD_CURSOR messageCursor;
    int recordIndex;
    int red;
    int green;
    int blue;
    IDF idfFile;

    if (!pData)
    {
        return -1;
    }

    messageHead = ((MESSAGE_CURSOR *)pData)->head;
    messageCursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    switch ((int)messageHead.type)
    {
        case MSG_WSPOPUP_SET_ENABLED:
        {
            long enabledValue = (long)messageCursor.PeekWord();
            m_enabled = enabledValue;
            SetScroll(enabledValue != 0 ? 1 : -1);
        }
        break;

        case MSG_ENGINE_SET_DATA:
        {
            messageCursor.SkipWords(1);
            m_rect = messageCursor.PeekRect();
            m_rect.top = 5.0f;
            m_rect.bottom = 50.0f;
            m_rect.left = (float)(m_screenW - 261);
            m_rect.right = (float)(m_screenW - 5);
            m_rect.Floor();

            if (messageHead.id > 0x14 && idfFile.Open("resource\\worlds\\wspopup.idf"))
            {
                messageCursor.SkipBytes(0x14);
                recordIndex = idfFile.FindRecord(messageCursor.PeekText());
                if (recordIndex >= 0)
                {
                    const char *fieldValue = idfFile.FindField(recordIndex, "font");
                    if (fieldValue)
                    {
                        sscanf(fieldValue, "%d,%255s", &m_fontHeight, m_fontName);
                        m_fontHeight = (long)((float)m_fontHeight * 800.0f / (float)m_screenW);
                        m_fontName[WSPOPUP_FONT_NAME_CAPACITY - 1] = 0;
                    }

                    fieldValue = idfFile.FindField(recordIndex, "font_rgb");
                    if (fieldValue)
                    {
                        sscanf(fieldValue, "%d,%d,%d", &red, &green, &blue);
                        m_color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
                    }

                    fieldValue = idfFile.FindField(recordIndex, "font_antialias");
                    if (fieldValue)
                    {
                        sscanf(fieldValue, "%d,%d,%d", &m_fontObj->m_avgR, &m_fontObj->m_avgG, &m_fontObj->m_avgB);
                        m_fontObj->m_hasAvg = 1;
                    }
                }
                idfFile.Close();
            }
            m_ready = 1;
        }
            return 0;

        case MSG_ENGINE_SET_PARAMETER:
            if (m_count < WSPOPUP_ITEM_COUNT)
            {
                long textLength = (long)messageCursor.PeekWord();
                messageCursor.SkipWords(1);
                memset(m_items[m_count], 0, sizeof(m_items[m_count]));
                if (textLength < 0)
                {
                    textLength = 0;
                }
                else if (textLength >= WSPOPUP_ITEM_TEXT_CAPACITY)
                {
                    textLength = WSPOPUP_ITEM_TEXT_CAPACITY - 1;
                }
                memcpy(m_items[m_count], messageCursor.PeekBytes(), (size_t)textLength);
                ++m_count;
            }
            break;

        case MSG_WSPOPUP_CLOSE:
            SetScroll(-1);
            if (m_scrollMode < 0)
                (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_id, 0);
            m_scrollNotify = 1;
            break;

        case MSG_WSPOPUP_SET_COUNTDOWN:
        {
            long timeoutValue = (long)messageCursor.PeekWord();
            m_countdown = timeoutValue;
            if (timeoutValue < 0)
                m_countdownEnabled = 0;
            else
                m_countdownEnabled = 1;
        }
        break;

        case MSG_WSPOPUP_SET_SCROLL:
            m_scrollMode = (long)messageCursor.PeekWord();
            messageCursor.SkipWords(1);
            m_timePos = (long)messageCursor.PeekWord(0);
            m_timeNeg = (long)messageCursor.PeekWord(1);
            SetScroll(1);
            break;

        case MSG_XWINDOWS_CLEAR_LIST:
            m_count = 0;
            break;

        case MSG_XWINDOWS_SET_SCALE:
            m_windowScale = (long)messageCursor.PeekWord();
            break;

        default:
            break;
    }

    return 0;
}
