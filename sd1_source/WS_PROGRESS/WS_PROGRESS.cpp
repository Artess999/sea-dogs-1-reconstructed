#include <windows.h>
#include "face.h"
#include <string.h>
#include "message_text.h"
#include "WS_PROGRESS.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "message_cursor.h"

static ENGINE_FONT_DATA *g_widget = 0;
static float g_height = 0.0f;

WS_PROGRESS::WS_PROGRESS()
{
    m_api = 0;
    m_service = 0;
    m_child = 0;
    m_texture = INVALID_TEXTURE;
    m_notifyOwner = -1;
    m_text[0] = 0;
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{

    WS_PROGRESS *item = new WS_PROGRESS;

    if (!item)
        return 0;

    item->m_texture = INVALID_TEXTURE;
    item->m_notifyOwner = -1;

    return item;
}

void WS_PROGRESS::BuildBox(RECT_F rect, WS_BOX *out)
{
    memset(out, 0, sizeof(WS_BOX));

    dword fillColor = m_color | 0xFF000000;

    for (int faceIndex = 0; faceIndex < (int)(TEXTURED_QUAD_FACE_COUNT); ++faceIndex)
    {
        out->face[faceIndex].color = 0;
        out->face[faceIndex].back = fillColor;
        out->face[faceIndex].v = 0.5f;
        out->face[faceIndex].u = 0.99999f;
    }

    out->face[0].x = rect.left;
    out->face[0].y = rect.top;
    out->face[0].a = 0;
    out->face[0].b = 0;

    out->face[1].x = rect.left;
    out->face[1].y = rect.bottom;
    out->face[1].a = 0;
    out->face[1].b = 1.0f;

    out->face[2].x = rect.right;
    out->face[2].y = rect.top;
    out->face[2].a = 1.0f;
    out->face[2].b = 0;

    out->face[3].x = rect.right;
    out->face[3].y = rect.top;
    out->face[3].a = 1.0f;
    out->face[3].b = 0;

    out->face[4].x = rect.left;
    out->face[4].y = rect.bottom;
    out->face[4].a = 0;
    out->face[4].b = 1.0f;

    out->face[5].x = rect.right;
    out->face[5].y = rect.bottom;
    out->face[5].a = 1.0f;
    out->face[5].b = 1.0f;
}

BOOL WS_PROGRESS::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);

    if (!m_service)
        return 0;

    m_visible = 1;

    m_api->GetScreenSize(&m_width);

    unk_1D8 = 1;

    g_height = (float)m_width * 0.00125f;

    unk_1A0 = 0;
    m_ready = 0;
    m_texture = INVALID_TEXTURE;
    m_user = 0;

    memset(m_text, 0, sizeof(m_text));

    m_texture = m_service->LoadTextureResource((dword) "toolbar\\white-zapolnenie.tf");

    unk_8C = -1;

    m_child = m_api->CreateEntityDefault("ws_editstring", 0x40, 0);

    m_flags = 0;

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_child, -1, "l", 0x2002);

    m_color = 0xFF;
    m_direction = -1;
    m_value = 1.0f;

    m_api->SetWatcher(1, m_id, 2);

    return 1;
}

long WS_PROGRESS::Execute(dword delta)
{
    return 0;
}

void WS_PROGRESS::Draw()
{
    RECT_F fillRect = m_rect;

    fillRect.left += 2.0f;
    fillRect.right -= 2.0f;
    fillRect.top += 2.0f;
    fillRect.bottom -= 2.0f;

    float emptyWidth = (1.0f - m_value) * (fillRect.right - fillRect.left);

    if (m_direction < 0)
        fillRect.left = fillRect.left + emptyWidth;
    else
        fillRect.right = fillRect.right - emptyWidth;

    WS_BOX box;
    BuildBox(fillRect, &box);

    m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_ALWAYS);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);

    m_service->DrawProjectedTriangles((dword)&box.face[0], m_texture);
    m_service->DrawProjectedTriangles((dword)&box.face[3], m_texture);

    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);

    char text[WS_PROGRESS_TEXT_CAPACITY];
    strncpy(text, m_text, sizeof(text) - 1);
    text[sizeof(text) - 1] = 0;

    RECT_F captionRect = m_rect;

    captionRect.left += (float)m_width * 0.0027f + 4.0f;

    if (m_flags & 2)
        captionRect.top += (float)m_height * 0.0027f + 4.0f;

    captionRect.right -= 4.0f;

    m_api->SetFontClipRect(captionRect, 0);

    float availableWidth = captionRect.right - captionRect.left;

    long textWidth = (long)m_api->MeasureText(0, text);

    captionRect.left += (availableWidth - (float)textWidth) * 0.5f;

    m_api->DrawFontText(0, &captionRect, text, 0);

    m_service->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_GREATEREQUAL);
}

long WS_PROGRESS::Realize(dword, long)
{

    if (m_ready)
        Draw();

    return 0;
}

void WS_PROGRESS::SetText()
{
    dword flags = m_flags;

    if (flags & 0x80)
    {
        m_rect.bottom = m_rect.top + 12.0f;

        if (flags & 2)
            m_rect.bottom = (float)m_height * 0.0054f + m_rect.bottom + 8.0f;

        ENGINE_FONT_DATA *widget = g_widget;

        if (widget && (flags & 4))
        {
            float fontHeight = (float)widget->m_fontHeight;

            m_rect.bottom = fontHeight * 2 + m_rect.bottom + 4.0f;
        }
    }

    m_fillRect.bottom = m_rect.bottom / (float)m_height;

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_child, m_id, "s", sizeof(RECT_F), &m_fillRect);
}

long WS_PROGRESS::ProcessMessage(LPBYTE pData)
{
    char text[WS_PROGRESS_TEXT_CAPACITY];

    if (!pData)
        return -1;

    MESSAGE_HEAD msg = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    switch ((long)msg.type)
    {
        case MSG_XWINDOWS_SET_FLAGS:
            m_flags = cursor.PeekWord();
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_child, m_id, "l", m_flags);
            SetText();
            break;

        case MSG_ENGINE_SET_DATA:
            m_color = cursor.PeekWord(0);
            m_direction = cursor.PeekWord(1);
            break;

        case MSG_ENGINE_SET_PARAMETER:
        {
            m_value = cursor.PeekFloat(0);
            const char *parameterText = cursor.PeekText(8);
            if (parameterText)
            {
                strncpy(m_text, parameterText, sizeof(m_text) - 1);
                m_text[sizeof(m_text) - 1] = 0;
            }
            else
            {
                m_text[0] = 0;
            }
            break;
        }

        case MSG_XWINDOWS_SET_RECT:
            m_fillRect = cursor.PeekPayloadRect();
            m_rect = cursor.PeekPayloadRect();

            m_rect.left = m_rect.left * (float)m_width;
            m_rect.right = m_rect.right * (float)m_width;
            m_rect.top = m_rect.top * (float)m_height;
            m_rect.bottom = m_rect.bottom * (float)m_height;

            SetText();
            m_rect.Floor();
            m_ready = 1;
            break;

        case MSG_XWINDOWS_SET_NOTIFY_TARGET:
            m_notifyOwner = cursor.PeekWord(0);
            m_user = cursor.PeekWord(1);
            break;

        case MSG_XWINDOWS_SET_TEXTURE:
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_child, m_id, "s", cursor.PeekWord(0),
                                          cursor.PeekText(4));
            break;

        case MSG_XWINDOWS_SET_TEXT:
        {
            long messageTextLength = (long)cursor.PeekWord();
            cursor.SkipWords(1);

            CopyMessageText(text, sizeof(text), cursor.PeekText(), messageTextLength);

            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_child, m_id, "s", strlen(text) + 1, text);

            m_flags |= 4;
            break;
        }
    }

    return 0;
}

long WS_PROGRESS::ProcessMessage(dword, dword, dword)
{
    return 0;
}
