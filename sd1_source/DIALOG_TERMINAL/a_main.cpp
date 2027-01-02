#include "engine_config.h"
#include <windows.h>
#include "camera.h"
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "DIALOG_TERMINAL.h"
#include "message_cursor.h"

#define DIALOG_TERMINAL_ENTRY_BUFFER_CAPACITY 260

static void CopyBoundedText(char *destination, size_t capacity, const char *source)
{
    if (!destination || capacity == 0)
    {
        return;
    }
    if (!source)
    {
        destination[0] = 0;
        return;
    }
    size_t length = strlen(source);
    if (length >= capacity)
    {
        length = capacity - 1;
    }
    memcpy(destination, source, length);
    destination[length] = 0;
}

dword g_colorNpcName = 0x005A6464;
dword g_colorNpcSpeech = 0x00BFF0E1;
dword g_colorOurSpeechNormal = 0x00FFFFFF;
dword g_colorOurSpeechActive = 0x000032C8;
char g_tagSeparators[DIALOG_TERMINAL_TAG_SEPARATOR_COUNT] = {'\n', '\r', ' ', '\t'};

LOCALIZED_PATH *g_path = 0;
char g_dialogPath[MAX_PATH];
char g_emptyStrings[DIALOG_TERMINAL_EMPTY_STRINGS_CAPACITY];
char g_linkText[DIALOG_TERMINAL_MESSAGE_TEXT_CAPACITY];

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
    return new DIALOG_TERMINAL;
}

void DT_QUAD::Setup(RECT_F rect)
{
    memset(m_face, 0, sizeof(m_face));
    for (int i = 0; i < (int)(TEXTURED_QUAD_FACE_COUNT); ++i)
    {
        m_face[i].color = 0x00FFFFFF;
        m_face[i].back = 0xFF000000;
        m_face[i].v = 0.5f;
        m_face[i].u = 0.99999f;
    }

    m_face[0].x = rect.left;
    m_face[0].y = rect.top;
    m_face[0].a = 0.0f;
    m_face[0].b = 0.0f;
    m_face[1].x = rect.left;
    m_face[1].y = rect.bottom;
    m_face[1].a = 0.0f;
    m_face[1].b = 1.0f;
    m_face[2].x = rect.right;
    m_face[2].y = rect.top;
    m_face[2].a = 1.0f;
    m_face[2].b = 0.0f;
    m_face[3].x = rect.right;
    m_face[3].y = rect.top;
    m_face[3].a = 1.0f;
    m_face[3].b = 0.0f;
    m_face[4].x = rect.left;
    m_face[4].y = rect.bottom;
    m_face[4].a = 0.0f;
    m_face[4].b = 1.0f;
    m_face[5].x = rect.right;
    m_face[5].y = rect.bottom;
    m_face[5].a = 1.0f;
    m_face[5].b = 1.0f;
}

DIALOG_TERMINAL::DIALOG_TERMINAL()
{
    m_api = 0;
    m_event = 0;
    m_service = 0;
    m_api2d = 0;
    m_font = INVALID_FONT;
    m_fontShadow = INVALID_FONT;
    m_fontShadowFlag = 0;
    m_popup = 0;
    m_savedCursorMode = 0;
    m_fontSize = 4;
    m_fontName[0] = 0;
    m_lineHeight = 0;
    m_screenW = 0;
    m_screenH = 0;
    m_dialogId = 0;
    unk_25D74[0] = 0;
    m_dialogName[0] = 0;
    m_messageText[0] = 0;
    m_nodeCount = 0;
    unk_25CE4 = -1;
    memset(&m_header, 0, sizeof(m_header));
    memset(m_nodes, 0, sizeof(m_nodes));
    g_path = 0;
    m_header.unk_424 = -1;
    m_header.unk_428 = -1;
    for (int i = 0; i < (int)(DIALOG_TERMINAL_NODE_COUNT); ++i)
    {
        m_nodes[i].unk_424 = -1;
        m_nodes[i].unk_428 = -1;
    }
    m_scroll = 0.0f;
    unk_69838 = 0;
    unk_6983C = 0;
}

DIALOG_TERMINAL::~DIALOG_TERMINAL()
{
    if (m_api)
    {
        if (m_font >= 0)
        {
            m_api->ReleaseFontPage(m_font);
        }
        if (m_fontShadow >= 0)
        {
            m_api->ReleaseFontPage(m_fontShadow);
        }
        if (m_popup > 0)
        {
            VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_WSPOPUP_SET_ENABLED, m_popup, m_id, "l", 1);
        }
        m_api->SetupCursor(m_savedCursorMode, 0);
        m_api->SetWatcherLimit(-1);
    }
    if (g_path)
    {
        delete g_path;
        g_path = 0;
    }
}

void DIALOG_TERMINAL::Layout(float slide)
{
    float height = (float)m_screenH;
    float ratio = slide / height;
    m_layout.left = 0.0f;
    m_layout.right = 1.0f;
    float bottomCoord = ratio + 1.0;
    m_layout.bottom = bottomCoord;
    m_layout.top = ratio + 0.76;

    m_leftPanelRect = m_layout;
    m_textAreaRect = m_layout;
    m_panelRect = m_layout;

    float width = (float)m_screenW;
    m_panelRect.left = width * m_panelRect.left;
    m_panelRect.right = width * m_panelRect.right;
    m_panelRect.top = height * m_panelRect.top;
    m_panelRect.bottom = height * m_panelRect.bottom;

    m_leftPanelRect.left = width * 0.015f;
    m_leftPanelRect.right = width * 0.15f;
    m_leftPanelRect.top += 0.015;
    m_leftPanelRect.top *= height;
    m_leftPanelRect.bottom = height * m_leftPanelRect.bottom;

    m_textAreaRect.left = width * 0.04f;
    m_textAreaRect.right = width * 0.9f;
    m_textAreaRect.top += 0.023333333f;
    m_textAreaRect.top *= height;
    m_textAreaRect.bottom = (m_textAreaRect.bottom - 0.02f) * height;

    float faceXLeft = width * 0.925f;
    float faceXMiddle = width * 0.018750001f + faceXLeft;
    float faceXRight = faceXMiddle - faceXLeft + faceXMiddle;
    float faceYBase = (bottomCoord - 0.12f) * height;
    float faceYStep = height * 0.05f;
    float faceYUpper = faceYStep + faceYBase;
    float faceYLower = height * 0.06666667f + faceYUpper;
    float faceYInset = faceYLower - faceYStep;

    InitFace(&m_faces[0], 0x00FFFFFF, faceXLeft, faceYUpper, 0.0f, 0.5f, 0.0f, 1.0f, 0xFF000000);
    InitFace(&m_faces[1], 0x00FFFFFF, faceXMiddle, faceYBase, 0.0f, 0.5f, 0.125f, 0.0f, 0xFF000000);
    InitFace(&m_faces[2], 0x00FFFFFF, faceXRight, faceYUpper, 0.0f, 0.5f, 0.25f, 1.0f, 0xFF000000);
    InitFace(&m_faces[3], 0x00FFFFFF, faceXLeft, faceYUpper, 0.0f, 0.5f, 0.25f, 1.0f, 0xFF000000);
    InitFace(&m_faces[4], 0x00FFFFFF, faceXMiddle, faceYBase, 0.0f, 0.5f, 0.375f, 0.0f, 0xFF000000);
    InitFace(&m_faces[5], 0x00FFFFFF, faceXRight, faceYUpper, 0.0f, 0.5f, 0.5f, 1.0f, 0xFF000000);
    InitFace(&m_faces[6], 0x00FFFFFF, faceXLeft, faceYInset, 0.0f, 0.5f, 0.5f, 0.0f, 0xFF000000);
    InitFace(&m_faces[7], 0x00FFFFFF, faceXMiddle, faceYLower, 0.0f, 0.5f, 0.625f, 1.0f, 0xFF000000);
    InitFace(&m_faces[8], 0x00FFFFFF, faceXRight, faceYInset, 0.0f, 0.5f, 0.75f, 0.0f, 0xFF000000);
    InitFace(&m_faces[9], 0x00FFFFFF, faceXLeft, faceYInset, 0.0f, 0.5f, 0.75f, 0.0f, 0xFF000000);
    InitFace(&m_faces[10], 0x00FFFFFF, faceXMiddle, faceYLower, 0.0f, 0.5f, 0.875f, 1.0f, 0xFF000000);
    InitFace(&m_faces[11], 0x00FFFFFF, faceXRight, faceYInset, 0.0f, 0.5f, 1.0f, 0.0f, 0xFF000000);

    memset(&m_slideRect, 0, sizeof(m_slideRect));
    m_slideRect.right = 0.01f;
    m_slideRect.bottom = 0.01f;
    float lineHeight = (float)m_lineHeight;
    float slideUnit = m_layout.top - lineHeight / (float)m_screenH;
    m_slideRect.Offset(0.02f, slideUnit);
    m_slideRect.top = m_layout.top - 0.0016666667f;
}

BOOL DIALOG_TERMINAL::Init(void *api_)
{
    IDF idf;
    char texturePath[256];
    char glyphText[256];
    int fontLineHeight;
    int fontSizeDefault;
    int blue, green, red;
    m_api = (VAPI *)api_;
    if (!m_api)
        return 0;
    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;
    m_api2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);
    if (!m_api2d)
        return 0;
    m_event = (VAPI *)m_api->GetCoreInterface(-1);
    if (!m_event)
        return 0;

    m_flags = 1;
    m_savedCursorMode = m_api->GetCursorState(0);
    m_api->GetScreenSize(&m_screenW);
    ENGINE_CONFIG *info = (ENGINE_CONFIG *)m_api->GetGameConfig();
    if (!info)
        return 0;

    g_path = new LOCALIZED_PATH(&g_emptyStrings[4], &g_emptyStrings[0], info->language);
    m_scale = (float)m_screenH * 0.0016666667f;

    if (!idf.Open("RESOURCE\\WORLDS\\town_toolbar.idf"))
        return 0;

    int recordIndex = idf.FindRecord("colors");
    if (recordIndex >= 0)
    {
        const char *fieldValue = idf.FindField(recordIndex, "npc_name");
        if (fieldValue)
        {
            sscanf(fieldValue, "%d,%d,%d", &red, &green, &blue);
            g_colorNpcName = (byte)red | (ByteToDword(green) << 8) | (ByteToDword(blue) << 16);
        }
        fieldValue = idf.FindField(recordIndex, "npc_speech");
        if (fieldValue)
        {
            sscanf(fieldValue, "%d,%d,%d", &red, &green, &blue);
            g_colorNpcSpeech = (byte)red | (ByteToDword(green) << 8) | (ByteToDword(blue) << 16);
        }
        fieldValue = idf.FindField(recordIndex, "our_speech_normal");
        if (fieldValue)
        {
            sscanf(fieldValue, "%d,%d,%d", &red, &green, &blue);
            g_colorOurSpeechNormal = (byte)red | (ByteToDword(green) << 8) | (ByteToDword(blue) << 16);
        }
        fieldValue = idf.FindField(recordIndex, "our_speech_active");
        if (fieldValue)
        {
            sscanf(fieldValue, "%d,%d,%d", &red, &green, &blue);
            g_colorOurSpeechActive = (byte)red | (ByteToDword(green) << 8) | (ByteToDword(blue) << 16);
        }
    }

    memset(m_bgTextureName, 0, sizeof(m_bgTextureName));
    memset(m_borderTextureName, 0, sizeof(m_borderTextureName));

    recordIndex = idf.FindRecord("textures");
    if (recordIndex >= 0)
    {
        const char *fieldValue = idf.FindField(recordIndex, "background");
        if (fieldValue)
            CopyBoundedText(m_bgTextureName, sizeof(m_bgTextureName), fieldValue);
        fieldValue = idf.FindField(recordIndex, "border");
        if (fieldValue)
            CopyBoundedText(m_borderTextureName, sizeof(m_borderTextureName), fieldValue);
    }

    recordIndex = idf.FindRecord("font");
    if (recordIndex >= 0)
    {
        idf.FindField(recordIndex, "class");
        strcpy(m_fontName, "log-russ-italic");
    }

    idf.Close();

    LOCALIZED_PATH *fontsPath = new LOCALIZED_PATH("RESOURCE\\INI\\fonts.ini", &g_emptyStrings[12], &g_emptyStrings[8]);
    if (!fontsPath)
        return 0;

    fontSizeDefault = 4;
    const char *iniValue = fontsPath->GetString("DialogTerminal", "rgb_npc_speech");
    if (iniValue && strlen(iniValue))
    {
        sscanf(iniValue, "%d,%d,%d", &red, &green, &blue);
        g_colorNpcSpeech = (byte)red | (ByteToDword(green) << 8) | (ByteToDword(blue) << 16);
    }
    iniValue = fontsPath->GetString("DialogTerminal", "rgb_our_speech");
    if (iniValue && strlen(iniValue))
    {
        sscanf(iniValue, "%d,%d,%d", &red, &green, &blue);
        g_colorOurSpeechNormal = (byte)red | (ByteToDword(green) << 8) | (ByteToDword(blue) << 16);
    }
    sscanf(fontsPath->GetString("DialogTerminal", "font"), "%d,%d,%255s", &m_fontSize, &fontSizeDefault, m_fontName);
    m_fontName[sizeof(m_fontName) - 1] = 0;
    m_fontShadowFlag = 1;
    iniValue = fontsPath->GetString("DialogTerminal", "font_shadow");
    if (iniValue && strlen(iniValue))
        sscanf(iniValue, "%d", &m_fontShadowFlag);

    delete fontsPath;

    m_font = m_api->LoadFontPage(m_fontName, TruncToDword(m_fontSize * m_scale * 0.71428573f), 0);
    m_fontShadow = m_api->LoadFontPage(m_fontName, TruncToDword(m_fontSize * m_scale * 0.71428573f), 4);
    m_api->SetCurrentFontPage(m_font);
    fontLineHeight = (int)m_api->GetFontHeight();
    m_lineHeight = (int)((float)fontLineHeight - (float)fontSizeDefault * m_scale);

    memset(m_charWidths, 0, sizeof(m_charWidths));
    for (int i = 32; i < (int)(DIALOG_TERMINAL_CHAR_WIDTH_COUNT); ++i)
    {
        glyphText[0] = (char)i;
        glyphText[1] = 0;
        m_charWidths[i] = m_api->MeasureCurrentText(glyphText);
    }

    m_buttonTexture = m_service->LoadTextureResource((dword) "town_toolbar\\knopki.tf");
    unk_25CE8 = 0;
    unk_25D70 = -1;
    Layout(0.0f);

    m_textRect.left = (long)m_textAreaRect.left;
    m_textRect.right = (long)m_textAreaRect.right;
    m_textRect.top = (long)m_textAreaRect.top;
    m_textRect.bottom = (long)m_textAreaRect.bottom;

    for (int textureIndex = 0; textureIndex < (int)(DIALOG_TERMINAL_TEXTURE_COUNT); ++textureIndex)
    {
        sprintf(texturePath, "TOWN_TOOLBAR\\dialog0%d.tf", textureIndex);
        m_textures[textureIndex] = m_service->LoadTextureResource((dword)texturePath);
    }

    m_api->SetWatcher(1, m_id, 0);
    m_api->SetWatcherLimit(1);
    unk_69840 = 0;
    m_popup = m_api->FindEntityByName("wspopup", 0);
    if (m_popup > 0)
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_WSPOPUP_SET_ENABLED, m_popup, m_id, "l", 0);

    m_slideDuration = 500;
    m_slideState = 1;
    m_slide = (float)((double)m_screenH * 0.24 + 0.0);
    m_scrollUpHeld = 0;
    m_scrollDownHeld = 0;
    m_api->SetCurrentFontPage(m_font);

    g_path->ResolveKey(m_dtNextText, "dt_next");
    int nextW = (int)m_api->MeasureCurrentText(m_dtNextText) + 8;
    int nextH = m_lineHeight + 2;
    int nextCX = (int)((float)m_screenW - (float)m_screenW * 0.065f);
    int nextCY = (int)((float)m_screenH - (float)m_screenH * 0.04f);
    m_btnNext.left = nextCX - nextW / 2;
    m_btnNext.right = nextW / 2 + nextCX;
    m_btnNext.top = nextCY - nextH / 2;
    m_btnNext.bottom = nextH / 2 + nextCY;

    g_path->ResolveKey(m_dtPrevText, "dt_prev");
    int prevW = (int)m_api->MeasureCurrentText(m_dtPrevText);
    int prevH = m_lineHeight + 2;
    int prevCX = (int)((float)m_screenW - (float)m_screenW * 0.065f);
    int prevCY = (int)((float)m_screenH - (float)m_screenH * 0.19f);
    m_btnPrev.left = prevCX - prevW / 2;
    m_btnPrev.right = prevW / 2 + prevCX;
    m_btnPrev.top = prevCY - prevH / 2;
    m_btnPrev.bottom = prevH / 2 + prevCY;

    m_hoverPrev = 0;
    m_hoverNext = 0;
    m_scrollAmount = 0;
    return 1;
}

long DIALOG_TERMINAL::ProcessMessage(LPBYTE pData)
{
    char fileName[MAX_PATH];
    char recordName[256];
    if (!pData)
        return 0;
    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    char *message = (char *)&((MESSAGE_CURSOR *)pData)->payload.word.firstWord;
    switch ((int)head.type)
    {
        case MSG_DIALOG_TERMINAL_LOAD_RECORD:
        {
            dword textOffset = ((MESSAGE_PAYLOAD_STRING *)message)->length;
            message = ((MESSAGE_PAYLOAD_STRING *)message)->text;
            CopyBoundedText(recordName, sizeof(recordName), message);
            message += textOffset;
            dword textLength = ((MESSAGE_PAYLOAD_STRING *)message)->length;
            message = ((MESSAGE_PAYLOAD_STRING *)message)->text;
            CopyBoundedText(fileName, sizeof(fileName), message);
            CopyBoundedText(recordName, sizeof(recordName), message + textLength + 4);
            return 0;
        }
        case MSG_DIALOG_TERMINAL_SET_TEXT:
            CopyBoundedText(m_messageText, sizeof(m_messageText), ((MESSAGE_PAYLOAD_STRING *)message)->text);
            return 0;
        case MSG_DIALOG_TERMINAL_LOAD_FILE:
            if ((int)((MESSAGE_PAYLOAD_STRING *)message)->length <= 0)
            {
                VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_DIALOG_TERMINAL_CLOSE, m_api->GetSelectedEntityId(), m_id, "l",
                                            (dword)m_dialogId);
                VAPI_SEND_MESSAGE_OF(m_event)(m_event, MSG_DIALOG_TERMINAL_CLOSE, 5, m_id, 0);
                VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_ENGINE_STOP_LAYER, 0, m_id, 0);
                VAPI_SEND_MESSAGE_OF(m_event)(m_event, MSG_ENGINE_STOP_LAYER, 5, m_id, 0);
                return -1;
            }
            message = ((MESSAGE_PAYLOAD_STRING *)message)->text;
            m_text.LoadFile(message);
            LoadDialog(0, 0);
            return 0;
        case MSG_DIALOG_TERMINAL_SELECT_LINK:
            if ((int)((MESSAGE_PAYLOAD_STRING *)message)->length <= 0)
            {
                VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_DIALOG_TERMINAL_CLOSE, m_api->GetSelectedEntityId(), m_id, "l",
                                            (dword)m_dialogId);
                VAPI_SEND_MESSAGE_OF(m_event)(m_event, MSG_DIALOG_TERMINAL_CLOSE, 5, m_id, 0);
                VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_ENGINE_STOP_LAYER, 0, m_id, 0);
                VAPI_SEND_MESSAGE_OF(m_event)(m_event, MSG_ENGINE_STOP_LAYER, 5, m_id, 0);
            }
            else
            {
                message = ((MESSAGE_PAYLOAD_STRING *)message)->text;
                _snprintf(g_dialogPath, sizeof(g_dialogPath), "RESOURCE\\DIALOGS\\%s_%s", m_dialogName, message);
                g_dialogPath[sizeof(g_dialogPath) - 1] = 0;
                if (strlen(g_dialogPath) >= 2)
                {
                    g_dialogPath[strlen(g_dialogPath) - 2] = 0;
                }
                m_text.LoadFile(g_dialogPath);
            }
            return 0;
        case MSG_DIALOG_TERMINAL_SET_DIALOG:
        {
            dword textOffset = ((MESSAGE_PAYLOAD_STRING *)message)->length;
            message = ((MESSAGE_PAYLOAD_STRING *)message)->text;
            CopyBoundedText(m_dialogName, sizeof(m_dialogName), message);
            MESSAGE_PAYLOAD_STRING *messageItem = reinterpret_cast<MESSAGE_PAYLOAD_STRING *>(&message[textOffset]);
            m_dialogId = messageItem->length;
            return 0;
        }
        case MSG_XWINDOWS_NOTIFY_ACTION:
            return 0;
        case MSG_DIALOG_TERMINAL_RELOAD:
        {
            CopyBoundedText(recordName, sizeof(recordName), m_text.m_recordName);
            CopyBoundedText(fileName, sizeof(fileName), m_text.m_filename);
            m_text.LoadFile(fileName);
            LoadDialog(-1, recordName);
            return 0;
        }
    }
    return 0;
}

void DIALOG_TERMINAL::PushStates()
{
    m_stateIds[1] = 18;
    m_stateIds[2] = 17;
    m_stateFlags[0] = 8;
    m_stateIds[0] = 23;
    m_stateFlags[1] = 1;
    m_stateFlags[2] = 1;
    for (int i = 0; i < (int)(DIALOG_TERMINAL_STATE_COUNT); ++i)
        m_stateStatus[i] = m_service->GetRenderState(m_stateIds[i], (dword)&m_oldStates[i]);
    for (int j = 0; j < (int)(DIALOG_TERMINAL_STATE_COUNT); ++j)
        m_service->SetRenderState(m_stateIds[j], m_stateFlags[j]);
}

dword DIALOG_TERMINAL::Render(long, long)
{
    int scrolled = 0;
    int more = 0;
    m_showNext = 0;
    m_showPrev = 0;

    int i;
    for (i = 0; i < DIALOG_TERMINAL_TEXTURE_COUNT; ++i)
    {
        RECT_F rect = m_layout;
        DT_QUAD quad;
        rect.left = (float)i * 0.25f;
        rect.right = (float)(i + 1) * 0.25f;
        rect.left = (float)m_screenW * rect.left;
        rect.right = (float)m_screenW * rect.right;
        rect.top = (float)m_screenH * rect.top;
        rect.bottom = (float)m_screenH * rect.bottom;
        quad.Setup(rect);
        m_service->DrawProjectedTriangles((dword)&quad.m_face[0], (dword)m_textures[i]);
        m_service->DrawProjectedTriangles((dword)&quad.m_face[3], (dword)m_textures[i]);
    }

    float overflow = (float)m_contentHeight - (float)(m_textRect.bottom - m_textRect.top);
    if (overflow > 0.0f)
        more = 1;
    if (m_scroll < 0.0f)
        m_scroll = 0.0f;
    int scrollLineHeight = m_lineHeight;
    if (scrollLineHeight * (int)((int)overflow / scrollLineHeight + 1.0f) <= m_scroll)
    {
        m_scroll = (float)(scrollLineHeight * (int)(overflow / scrollLineHeight + 1.0f) + 1);
        more = 0;
        m_scrollAmount = 0;
    }
    if (overflow < 0.0f)
        m_scroll = 0.0f;
    if (m_scroll > 0.0f)
        scrolled = 1;

    RECT clip = m_textRect;
    clip.top = (long)(clip.top + m_slide);
    clip.bottom = (long)(clip.bottom + m_slide);
    float textLeft = (float)clip.left;
    float textTop = (float)clip.top;
    int contentY = m_header.m_height;
    if (clip.top > m_screenH)
        clip.top = m_screenH;
    if (clip.bottom > m_screenH)
        clip.bottom = m_screenH;
    m_api->SetCurrentFontPage(m_font);
    m_api->SetFontCacheClipRect(&clip);

    int lineHeight = m_lineHeight;
    for (i = 0; i < m_lines[0].lineCount; ++i)
    {
        if (m_fontShadowFlag)
        {
            m_api->SetFontColor(0, 0, 0);
            m_api->DrawCurrentPageText(TruncToDword(textLeft + 1.0f),
                                       TruncToDword(textTop + 1.0f - m_scroll + i * lineHeight), m_lines[0].lines[i]);
        }
        dword color = g_colorNpcSpeech;
        m_api->SetFontColor(color, color >> 8, color >> 16);
        m_api->DrawCurrentPageText(TruncToDword(textLeft), TruncToDword(textTop - m_scroll + i * lineHeight),
                                   m_lines[0].lines[i]);
    }

    if (!more)
    {
        for (i = 0; i < m_nodeCount; ++i)
        {
            float yBase = (float)contentY + textTop;
            m_nodes[i].m_rect.top = yBase - m_scroll;
            m_nodes[i].m_rect.bottom = yBase - m_scroll + m_nodes[i].m_height;
            for (int j = 0; j < m_lines[i + 1].lineCount; ++j)
            {
                if (m_selected == i)
                    m_api->SetCurrentFontPage(m_font);
                else
                    m_api->SetCurrentFontPage(m_fontShadow);
                if (m_selected == i)
                {
                    if (m_fontShadowFlag)
                    {
                        m_api->SetFontColor(0, 0, 0);
                        m_api->DrawCurrentPageText(TruncToDword(textLeft + 1.0f),
                                                   TruncToDword(yBase + 1.0f - m_scroll + j * lineHeight),
                                                   m_lines[i + 1].lines[j]);
                    }
                }
                if (m_selected == i)
                {
                    dword color = g_colorOurSpeechNormal;
                    m_api->SetFontColor(color, color >> 8, color >> 16);
                }
                else
                {
                    m_api->SetFontColor(0, 0, 0);
                }
                m_api->DrawCurrentPageText(TruncToDword(textLeft), TruncToDword(yBase - m_scroll + j * lineHeight),
                                           m_lines[i + 1].lines[j]);
            }
            contentY += m_nodes[i].m_height;
        }
    }
    else
    {
        if (!m_scrollAmount)
        {
            m_showNext = 1;
            dword color = m_hoverNext ? g_colorOurSpeechActive : g_colorOurSpeechNormal;
            m_api->SetCurrentFontPage(m_font);
            m_api->SetFontCacheClipRect(0);
            m_api->SetFontColor(color, color >> 8, color >> 16);
            m_api->DrawCurrentPageText((dword)m_btnNext.left, TruncToDword(m_btnNext.top + m_slide), m_dtNextText);
        }
    }

    if (scrolled && !m_scrollAmount)
    {
        m_showPrev = 1;
        dword color = m_hoverPrev ? g_colorOurSpeechActive : g_colorOurSpeechNormal;
        m_api->SetCurrentFontPage(m_font);
        m_api->SetFontCacheClipRect(0);
        m_api->SetFontColor(color, color >> 8, color >> 16);
        m_api->DrawCurrentPageText((dword)m_btnPrev.left, TruncToDword(m_btnPrev.top + m_slide), m_dtPrevText);
    }
    return 1;
}

void DIALOG_TERMINAL::UpdateSlide(int delta)
{
    if (!m_slideState)
        return;
    int notify = 0;
    double maxSlide = (double)m_screenH * 0.24;
    if (m_slideState > 0)
    {
        m_slide -= (float)(maxSlide * UIntToFloat(delta) / UIntToFloat(m_slideDuration));
        if (m_slide < 0.0f)
        {
            m_slide = 0.0f;
            m_slideState = 0;
        }
    }
    else if (m_slideState < 0)
    {
        m_slide += (float)(UIntToDouble(delta) * maxSlide / UIntToFloat(m_slideDuration));
        if (m_slide > maxSlide)
        {
            m_slide = (float)maxSlide;
            m_slideState = 0;
            notify = 1;
            VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_id, 0);
        }
    }

    const void *surfaceData = m_api->GetCamera(0);
    if (surfaceData)
    {
        dword surfaceDesc[25];
        double screenHeight = (double)m_screenH;
        memcpy(surfaceDesc, surfaceData, sizeof(ENGINE_CAMERA_RECORD));
        double panelInset = screenHeight * 0.24;
        double panelTopY = screenHeight - panelInset + m_slide;
        surfaceDesc[0] = 1;
        surfaceDesc[15] = TruncToDword(panelTopY + 1.0);
        if (notify)
        {
            int screenSize[2];
            m_api->GetScreenSize(screenSize);
            surfaceDesc[15] = (dword)screenSize[1];
        }
        if ((int)surfaceDesc[15] > m_screenH)
        {
            surfaceDesc[15] = (dword)m_screenH;
        }
        m_api->UpdateCamera(0, surfaceDesc);
    }
    Layout(m_slide);
}

long DIALOG_TERMINAL::Execute(dword delta)
{
    if (m_scrollUpHeld)
        m_scroll = m_scroll - delta * 0.1f;
    if (m_scrollDownHeld)
        m_scroll = m_scroll + delta * 0.1f;
    UpdateSlide(delta);

    if (m_scrollAmount > 0)
    {
        m_scrollRemainder = (long)delta + m_scrollRemainder;
        long step = m_scrollRemainder / 8;
        if (step > 0)
        {
            if (step > m_scrollAmount)
                step = m_scrollAmount;
            m_scroll = m_scroll + step;
            m_scrollRemainder = m_scrollRemainder - 8 * step;
            m_scrollAmount = m_scrollAmount - step;
        }
    }
    if (m_scrollAmount < 0)
    {
        m_scrollRemainder = m_scrollRemainder - (long)delta;
        long step = m_scrollRemainder / 8;
        if (step < 0)
        {
            if (step < m_scrollAmount)
                step = m_scrollAmount;
            m_scroll = m_scroll + step;
            m_scrollRemainder = m_scrollRemainder - 8 * step;
            m_scrollAmount = m_scrollAmount - step;
            if (m_scroll <= 0.0f)
            {
                m_scroll = 0.0f;
                m_scrollAmount = 0;
            }
        }
    }
    return 0;
}

long DIALOG_TERMINAL::Realize(dword, long)
{
    PushStates();
    Render((long)&m_header, -1);
    for (int i = 0; i < (int)(DIALOG_TERMINAL_STATE_COUNT); ++i)
    {
        if (!m_stateStatus[i])
            m_service->SetRenderState(m_stateIds[i], m_oldStates[i]);
    }
    return 0;
}

long DIALOG_TERMINAL::ProcessMessage(dword msg, dword wparam, dword lparam)
{
    switch (msg)
    {
        case WM_KEYDOWN:
        {
            switch (wparam)
            {
                case VK_UP:
                    if (m_showNext)
                        return 0;
                    if (--m_selected >= 0)
                        return 0;
                    m_selected = m_nodeCount - 1;
                    return 0;
                case VK_PRIOR:
                    if (!m_showPrev)
                        return 0;
                    {
                        long page = (m_textRect.bottom - m_textRect.top) / m_lineHeight;
                        m_scrollRemainder = 0;
                        m_scrollAmount = -(m_lineHeight * page);
                    }
                    return 0;
                case VK_RETURN:
                case VK_SPACE:
                    if (m_showNext)
                    {
                        long page = (m_textRect.bottom - m_textRect.top) / m_lineHeight;
                        m_scrollRemainder = 0;
                        m_scrollAmount = m_lineHeight * page;
                    }
                    if (m_showNext)
                        return 0;
                    if (m_selected < 0)
                        return 0;
                    SelectLink(m_recordId, m_selected);
                    return 0;
                case VK_NEXT:
                    if (!m_showNext)
                        return 0;
                    {
                        long page = (m_textRect.bottom - m_textRect.top) / m_lineHeight;
                        m_scrollRemainder = 0;
                        m_scrollAmount = m_lineHeight * page;
                    }
                    return 0;
                case VK_DOWN:
                    if (m_showNext)
                    {
                        long page = (m_textRect.bottom - m_textRect.top) / m_lineHeight;
                        m_scrollRemainder = 0;
                        m_scrollAmount = m_lineHeight * page;
                        return 0;
                    }
                    if (++m_selected < m_nodeCount)
                        return 0;
                    m_selected = 0;
                    return 0;
                default:
                    return 0;
            }
        }
        case WM_LBUTTONUP:
        {
            long y;
            POINT point;
            m_scrollUpHeld = 0;
            m_scrollDownHeld = 0;
            point.x = LOWORD(lparam);
            y = HIWORD(lparam);
            point.y = y;
            if (PtInRect(&m_btnNext, point) && m_showNext)
            {
                long page = (m_textRect.bottom - m_textRect.top) / m_lineHeight;
                m_scrollRemainder = 0;
                m_scrollAmount = m_lineHeight * page;
            }
            if (PtInRect(&m_btnPrev, point) && m_showPrev)
            {
                long page = (m_textRect.bottom - m_textRect.top) / m_lineHeight;
                m_scrollRemainder = 0;
                m_scrollAmount = -(m_lineHeight * page);
            }
            if (!PtInRect(&m_textRect, point))
                return 0;
            if (m_showNext)
                return 0;
            DT_NODE *node = &m_nodes[0];
            for (int i = 0; i < m_nodeCount; ++i, ++node)
            {
                float fy = (float)y;
                if (fy > node->m_rect.top && fy <= node->m_rect.bottom)
                {
                    m_selected = i;
                    SelectLink(m_recordId, i);
                    return 0;
                }
            }
            return 0;
        }
        case WM_MOUSEMOVE:
        case WM_MOUSEWHEEL:
        {
            long y;
            POINT point;
            point.x = LOWORD(lparam);
            y = HIWORD(lparam);
            point.y = y;
            m_hoverNext = 0;
            m_hoverPrev = 0;
            if (PtInRect(&m_btnNext, point) && m_showNext && !m_scrollAmount)
                m_hoverNext = 1;
            if (PtInRect(&m_btnPrev, point) && m_showPrev && !m_scrollAmount)
                m_hoverPrev = 1;
            if (PtInRect(&m_textRect, point))
            {
                if (!m_showNext)
                {
                    DT_NODE *node = &m_nodes[0];
                    for (int i = 0; i < m_nodeCount; ++i, ++node)
                    {
                        if ((float)y > node->m_rect.top && (float)y <= node->m_rect.bottom)
                            m_selected = i;
                    }
                }
            }
            return 0;
        }
        default:
            return 0;
    }
}

int DIALOG_TERMINAL::WrapText(const char *text, int index)
{
    char line[1024];
    char sourceText[8192];
    line[0] = 0;
    int wrappedLineCount = 0;
    if (!text || index < 0 || index >= DIALOG_TERMINAL_LINE_RECORD_COUNT)
    {
        return 0;
    }
    memset(sourceText, 0, sizeof(sourceText));
    strncpy(sourceText, text, sizeof(sourceText) - 1);
    sourceText[sizeof(sourceText) - 1] = 0;
    char *cursor = sourceText;
    memset(&m_lines[index], 0, sizeof(DT_LINE_RECORD));
    strncpy(m_lines[index].lines[0], sourceText, sizeof(m_lines[index].lines[0]) - 1);
    int width = m_textRect.right - m_textRect.left;
    int lineIndex = 0;
    while (1)
    {
        if (lineIndex >= DIALOG_TERMINAL_LINE_COUNT)
        {
            break;
        }
        int usedWidth = 0;
        line[0] = 0;
        int charCount = 0;
        while (usedWidth < width && charCount < DIALOG_TERMINAL_LINE_TEXT_CAPACITY - 1)
        {
            char ch = *cursor;
            if (ch == 13 || ch == 10 || !ch)
            {
                ++cursor;
                break;
            }
            usedWidth += m_charWidths[(byte)*cursor++];
            ++charCount;
        }
        int remainingChars = charCount;
        char *wrapPos = cursor;
        if (charCount > 0)
        {
            while (1)
            {
                char ch = *(wrapPos - 1);
                if (!ch)
                    break;
                if ((ch < 'A' || ch > 'Z') && (ch < 'a' || ch > 'z') && (ch < '0' || ch > '9') && (ch < -64 || ch > -33)
                    && (ch < -32 || ch > -1))
                {
                    if (!strchr(".,;:\"'()^%$!?<>&", ch))
                        break;
                }
                usedWidth -= m_charWidths[(byte)*wrapPos];
                --wrapPos;
                --remainingChars;
                if (remainingChars <= 0)
                    break;
            }
            if (remainingChars > 0)
            {
                cursor = wrapPos;
                charCount = remainingChars;
            }
        }
        if (remainingChars <= 0)
        {
            while (usedWidth > width)
            {
                usedWidth -= m_charWidths[(byte)*cursor];
                if (usedWidth <= width && *cursor == ' ')
                    break;
                --charCount;
                --cursor;
            }
        }
        while (strlen(cursor) && *cursor == ' ')
            ++cursor;
        int lineLength = (int)strlen(line);
        if (lineLength > 0 && line[lineLength - 1] == 13)
        {
            --charCount;
        }
        if (lineLength > 0 && line[lineLength - 1] == 10)
        {
            --charCount;
        }
        if (charCount < 0)
        {
            charCount = 0;
        }
        if (lineIndex + 1 < DIALOG_TERMINAL_LINE_COUNT)
        {
            strncpy(m_lines[index].lines[lineIndex + 1], cursor, sizeof(m_lines[index].lines[lineIndex + 1]) - 1);
            m_lines[index].lines[lineIndex][charCount] = 0;
        }
        else
        {
            m_lines[index].lines[lineIndex][charCount] = 0;
        }
        ++wrappedLineCount;
        ++lineIndex;
        m_lines[index].lineCount++;
        if (!strlen(cursor))
            return wrappedLineCount;
    }
}

int DIALOG_TERMINAL::LoadDialog(int index, char *name)
{
    char recordData[DIALOG_RECORD_BYTES];
    unk_25D34 = 0;
    unk_25D38 = 0;
    if (index >= 0)
    {
        if (!m_text.SelectIndex(index))
            return 0;
    }
    else
    {
        if (!m_text.SelectRecord(name))
            return 0;
    }
    memset(&m_lines[0], 0, sizeof(m_lines));
    m_selected = 0;
    m_scroll = 0.0f;
    m_header.m_text = m_text.m_recordTitle;
    if (!m_header.m_text)
        m_header.m_text = "no text data";
    if (!m_header.m_text)
        return 0;
    int lineCount = WrapText(m_header.m_text, 0);
    m_header.m_height = (int)((float)lineCount * m_lineHeight + 3.0f);
    m_contentHeight = m_header.m_height;
    m_header.m_rect = m_textAreaRect;
    int linkCount = m_text.m_linkCount;
    if (linkCount > DIALOG_TERMINAL_LINE_RECORD_COUNT - 1)
    {
        linkCount = DIALOG_TERMINAL_LINE_RECORD_COUNT - 1;
    }
    if (linkCount > 0)
    {
        for (int i = 0; i < linkCount; ++i)
        {
            m_nodes[i].m_text = m_text.m_links[i].m_title;
            if (!m_nodes[i].m_text)
                m_nodes[i].m_text = "no text data";
            if (!m_nodes[i].m_text)
                return 0;
            char entryBuffer[DIALOG_TERMINAL_ENTRY_BUFFER_CAPACITY];
            _snprintf(entryBuffer, sizeof(entryBuffer), "%d. %s", i + 1, m_nodes[i].m_text);
            entryBuffer[sizeof(entryBuffer) - 1] = 0;
            while (strlen(entryBuffer) && entryBuffer[strlen(entryBuffer) - 1] < 32)
                entryBuffer[strlen(entryBuffer) - 1] = 0;
            m_nodes[i].m_height = WrapText(entryBuffer, i + 1) * m_lineHeight;
            m_contentHeight += m_nodes[i].m_height;
        }
    }
    m_recordId = index;
    m_nodeCount = linkCount;
    return 1;
}

int DIALOG_TERMINAL::SelectLink(int, int linkIndex)
{
    const char *linkActionText;
    char actionText[256];
    int linkFound = m_text.GetLink(linkIndex, &linkActionText);
    if (linkActionText && *linkActionText)
    {
        CopyBoundedText(actionText, sizeof(actionText), linkActionText);
        VAPI_SEND_MESSAGE_OF(m_event)(m_event, MSG_CORE_LOAD_ACTION, 5, m_id, "s", strlen(actionText) + 1, actionText);
        VAPI_SEND_MESSAGE_OF(m_event)(m_event, MSG_CORE_CHECK_QUESTS, 5, m_id, 0);
    }
    if (!linkFound)
    {
        m_slideState = -1;
        m_slideDuration = 500;
        m_api->Send_Command(MSG_DIALOG_TERMINAL_CLOSE, m_api->GetSelectedEntityId(), m_id, "l", m_dialogId);
        VAPI_SEND_MESSAGE_OF(m_event)(m_event, MSG_DIALOG_TERMINAL_CLOSE, 5, m_id, (char *)linkFound);
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_ENGINE_STOP_LAYER, linkFound, m_id, (char *)linkFound);
        VAPI_SEND_MESSAGE_OF(m_event)(m_event, MSG_ENGINE_STOP_LAYER, 5, m_id, (char *)linkFound);
    }
    else
    {
        LoadDialog(-1, m_text.m_recordName);
    }
    return 0;
}
