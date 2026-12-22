#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "DIALOG_TERMINAL.h"
#include "message_cursor.h"

static char g_noTextData[] = "no text data";
dword g_colorNpcName = 0x005A6464;
dword g_colorNpcSpeech = 0x00BFF0E1;
dword g_colorOurSpeechNormal = 0x00FFFFFF;
dword g_colorOurSpeechActive = 0x000032C8;
static char g_strFormatLong[] = "l";
char g_idfFileName[] = "RESOURCE\\WORLDS\\town_toolbar.idf";
static char g_colors[] = "colors";
static char g_npcName[] = "npc_name";
static char g_strFormatInt3[] = "%d,%d,%d";
static char g_npcSpeech[] = "npc_speech";
static char g_strFormatInt3_2[] = "%d,%d,%d";
static char g_ourSpeechNormal[] = "our_speech_normal";
static char g_strFormatInt3_3[] = "%d,%d,%d";
static char g_ourSpeechActive[] = "our_speech_active";
static char g_strFormatInt3_4[] = "%d,%d,%d";
static char g_textures[] = "textures";
static char g_background[] = "background";
static char g_border[] = "border";
static char g_font[] = "font";
static char g_class[] = "class";
static char g_logRussItalic[] = "log-russ-italic";
static char g_fontsIni[] = "RESOURCE\\INI\\fonts.ini";
static char g_rgbNpcSpeech[] = "rgb_npc_speech";
static char g_strIniSectionDialogTerminal[] = "DialogTerminal";
static char g_strFormatInt3_5[] = "%d,%d,%d";
static char g_rgbOurSpeech[] = "rgb_our_speech";
static char g_strIniSectionDialogTerminal_2[] = "DialogTerminal";
static char g_strFormatInt3_6[] = "%d,%d,%d";
static char g_strFormatIntIntStr[] = "%d,%d,%s";
static char g_strIniKeyFont[] = "font";
static char g_strIniSectionDialogTerminal_3[] = "DialogTerminal";
static char g_fontShadow[] = "font_shadow";
static char g_strIniSectionDialogTerminal_4[] = "DialogTerminal";
static char g_strFormatInt[] = "%d";
static char g_buttonTexture[] = "town_toolbar\\knopki.tf";
static char g_wspopup[] = "wspopup";
static char g_strFormatLong_2[] = "l";
static char g_dtNext[] = "dt_next";
static char g_dtPrev[] = "dt_prev";
static char g_fmtDialogTexture[] = "TOWN_TOOLBAR\\dialog0%d.tf";
static char g_strFormatLong_3[] = "l";
static char g_strFormatLong_4[] = "l";
static char g_fmtDialogPath[] = "RESOURCE\\DIALOGS\\%s_%s";
static char g_strDialogFile[] = "dialog.dlg";
static char g_strNs[] = "n/s";
static char g_strDialogFile_2[] = "dialog.dlg";
static char g_strUnknown[] = "unknown";
static char g_strDialogResourceFormat[] = "RESOURCE\\DIALOGS\\%s_%s";
static char g_strDialogResourceFormat_2[] = "RESOURCE\\DIALOGS\\%s_%s";
static char g_strNode[] = "node";
static char g_strUnknown_2[] = "unknown";
static char g_strDialogResourceFormat_3[] = "RESOURCE\\DIALOGS\\%s_%s";
static char g_strDialogResourceFormat_4[] = "RESOURCE\\DIALOGS\\%s_%s";
static char g_strNode_2[] = "node";
static char g_strUnknown_3[] = "unknown";
static char g_strDialogResourceFormat_5[] = "RESOURCE\\DIALOGS\\%s_%s";
static char g_strFormatIntDotStr[] = "%d. %s";
static char g_strFormatS[] = "s";
static char g_strFormatLong_5[] = "l";
char g_punctuation[] = ".,;:\"'()^%$!?<>&";
char g_tagSeparators[4] = {'\n', '\r', ' ', '\t'};
char g_exit[] = "exit";

DT_PATH *g_path = 0;
char g_dialogPath[0x104];
char g_emptyStrings[16];
char g_linkText[0x104];

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new DIALOG_TERMINAL;
}

void DT_QUAD::Setup(float left, float right, float bottom, float top)
{
    memset(m_face, 0, sizeof(m_face));
    for (int i = 0; i < 6; ++i)
    {
        m_face[i].color = 0x00FFFFFF;
        m_face[i].back = 0xFF000000;
        m_face[i].v = 0.5f;
        m_face[i].u = 0.99999f;
    }

    m_face[0].x = left;
    m_face[0].y = top;
    m_face[0].a = 0.0f;
    m_face[0].b = 0.0f;
    m_face[1].x = left;
    m_face[1].y = bottom;
    m_face[1].a = 0.0f;
    m_face[1].b = 1.0f;
    m_face[2].x = right;
    m_face[2].y = top;
    m_face[2].a = 1.0f;
    m_face[2].b = 0.0f;
    m_face[3].x = right;
    m_face[3].y = top;
    m_face[3].a = 1.0f;
    m_face[3].b = 0.0f;
    m_face[4].x = left;
    m_face[4].y = bottom;
    m_face[4].a = 0.0f;
    m_face[4].b = 1.0f;
    m_face[5].x = right;
    m_face[5].y = bottom;
    m_face[5].a = 1.0f;
    m_face[5].b = 1.0f;
}

DIALOG_TERMINAL::DIALOG_TERMINAL()
{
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
    for (int i = 0; i < 256; ++i)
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
    m_api->ReleaseFontPage((dword)m_font);
    m_api->ReleaseFontPage((dword)m_fontShadow);
    if (m_popup > 0)
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, 0x13, m_popup, m_id, g_strFormatLong, 1);
    m_api->SetupCursor(m_savedCursorMode, 0);
    m_api->SetWatcherLimit(-1);
    if (g_path)
    {
        delete g_path;
        g_path = 0;
    }
}

void DIALOG_TERMINAL::Layout(float slide)
{
    float height = (float)m_screenH;
    m_layout.right = 1.0f;
    float ratio = slide / height;
    m_layout.left = 0.0f;
    float bottomCoord = (float)(ratio + 1.0);
    m_layout.bottom = bottomCoord;
    m_layout.top = (float)(ratio + 0.76);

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
    m_leftPanelRect.top = (float)((m_leftPanelRect.top + 0.015) * height);
    m_leftPanelRect.bottom = height * m_leftPanelRect.bottom;

    m_textAreaRect.left = width * 0.04f;
    m_textAreaRect.right = width * 0.9f;
    m_textAreaRect.top = (m_textAreaRect.top + 0.02333333f) * height;
    m_textAreaRect.bottom = (m_textAreaRect.bottom - 0.02f) * height;

    float faceXLeft = width * 0.925f;
    float faceXMiddle = width * 0.018750001f + faceXLeft;
    float faceXMiddleCopy = faceXMiddle;
    float faceXRight = faceXMiddle - faceXLeft + faceXMiddle;
    float faceYBase = (bottomCoord - 0.12f) * height;
    float faceYStep = height * 0.05f;
    float faceYUpper = faceYStep + faceYBase;
    float faceYLower = height * 0.06666667f + faceYUpper;
    float faceYLowerCopy = faceYLower;
    float faceYInset = faceYLower - faceYStep;

    m_faces[0].x = faceXLeft;
    m_faces[0].y = faceYUpper;
    m_faces[0].u = 0.0f;
    m_faces[0].v = 0.5f;
    m_faces[0].color = 0x00FFFFFF;
    m_faces[0].back = 0xFF000000;
    m_faces[0].a = 0.0f;
    m_faces[0].b = 1.0f;

    m_faces[1].x = faceXMiddle;
    m_faces[1].y = faceYBase;
    m_faces[1].u = 0.0f;
    m_faces[1].v = 0.5f;
    m_faces[1].color = 0x00FFFFFF;
    m_faces[1].back = 0xFF000000;
    m_faces[1].a = 0.125f;
    m_faces[1].b = 0.0f;

    m_faces[2].x = faceXRight;
    m_faces[2].y = faceYUpper;
    m_faces[2].u = 0.0f;
    m_faces[2].v = 0.5f;
    m_faces[2].color = 0x00FFFFFF;
    m_faces[2].back = 0xFF000000;
    m_faces[2].a = 0.25f;
    m_faces[2].b = 1.0f;

    m_faces[3].x = faceXLeft;
    m_faces[3].y = faceYUpper;
    m_faces[3].u = 0.0f;
    m_faces[3].v = 0.5f;
    m_faces[3].color = 0x00FFFFFF;
    m_faces[3].back = 0xFF000000;
    m_faces[3].a = 0.25f;
    m_faces[3].b = 1.0f;

    m_faces[4].x = faceXMiddle;
    m_faces[4].y = faceYBase;
    m_faces[4].u = 0.0f;
    m_faces[4].v = 0.5f;
    m_faces[4].color = 0x00FFFFFF;
    m_faces[4].back = 0xFF000000;
    m_faces[4].a = 0.3125f;
    m_faces[4].b = 0.0f;

    m_faces[5].x = faceXRight;
    m_faces[5].y = faceYUpper;
    m_faces[5].u = 0.0f;
    m_faces[5].v = 0.5f;
    m_faces[5].color = 0x00FFFFFF;
    m_faces[5].back = 0xFF000000;
    m_faces[5].a = 0.5f;
    m_faces[5].b = 1.0f;

    m_faces[6].x = faceXLeft;
    m_faces[6].y = faceYInset;
    m_faces[6].u = 0.0f;
    m_faces[6].v = 0.5f;
    m_faces[6].color = 0x00FFFFFF;
    m_faces[6].back = 0xFF000000;
    m_faces[6].a = 0.5f;
    m_faces[6].b = 0.0f;

    m_faces[7].x = faceXMiddle;
    m_faces[7].y = faceYLowerCopy;
    m_faces[7].u = 0.0f;
    m_faces[7].v = 0.5f;
    m_faces[7].color = 0x00FFFFFF;
    m_faces[7].back = 0xFF000000;
    m_faces[7].a = 0.625f;
    m_faces[7].b = 1.0f;

    m_faces[8].x = faceXRight;
    m_faces[8].y = faceYInset;
    m_faces[8].u = 0.0f;
    m_faces[8].v = 0.5f;
    m_faces[8].color = 0x00FFFFFF;
    m_faces[8].back = 0xFF000000;
    m_faces[8].a = 0.75f;
    m_faces[8].b = 0.0f;

    m_faces[9].x = faceXLeft;
    m_faces[9].y = faceYInset;
    m_faces[9].u = 0.0f;
    m_faces[9].v = 0.5f;
    m_faces[9].color = 0x00FFFFFF;
    m_faces[9].back = 0xFF000000;
    m_faces[9].a = 0.75f;
    m_faces[9].b = 0.0f;

    m_faces[10].x = faceXMiddleCopy;
    m_faces[10].y = faceYLowerCopy;
    m_faces[10].u = 0.0f;
    m_faces[10].v = 0.5f;
    m_faces[10].color = 0x00FFFFFF;
    m_faces[10].back = 0xFF000000;
    m_faces[10].a = 0.875f;
    m_faces[10].b = 1.0f;

    m_faces[11].x = faceXRight;
    m_faces[11].y = faceYInset;
    m_faces[11].u = 0.0f;
    m_faces[11].v = 0.5f;
    m_faces[11].color = 0x00FFFFFF;
    m_faces[11].back = 0xFF000000;
    m_faces[11].a = 1.0f;
    m_faces[11].b = 0.0f;

    unk_rect508.left = 0.0f;
    unk_rect508.right = 0.0f;
    unk_rect508.bottom = 0.0f;
    unk_rect508.top = 0.0f;
    unk_rect508.right = 0.01f;
    unk_rect508.bottom = 0.01f;
    float slideUnit = (float)((double)m_layout.top - (double)m_lineHeight / (double)m_screenH);
    unk_rect508.Offset(0.02f, slideUnit);
    unk_rect508.top = (float)((double)m_layout.top - 0.0016666667f);
}

dword DIALOG_TERMINAL::Init(void *api_)
{
    DT_IDF idf;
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

    unk_0C = 1;
    m_savedCursorMode = m_api->GetCursorState(0);
    m_api->GetScreenSize(&m_screenW);
    GAME_INFO *info = (GAME_INFO *)m_api->GetGameConfig();
    if (!info)
        return 0;

    g_path = new DT_PATH(&g_emptyStrings[4], &g_emptyStrings[0], info->m_language);
    m_scale = (float)m_screenH * 0.0016666667f;

    if (!idf.Open(g_idfFileName))
        return 0;

    int recordIndex = idf.FindRecord(g_colors);
    if (recordIndex >= 0)
    {
        const char *fieldValue = idf.FindField(recordIndex, g_npcName);
        if (fieldValue)
        {
            sscanf(fieldValue, g_strFormatInt3, &red, &green, &blue);
            g_colorNpcName = (byte)red | (ByteToDword(green) << 8) | (ByteToDword(blue) << 16);
        }
        fieldValue = idf.FindField(recordIndex, g_npcSpeech);
        if (fieldValue)
        {
            sscanf(fieldValue, g_strFormatInt3_2, &red, &green, &blue);
            g_colorNpcSpeech = (byte)red | (ByteToDword(green) << 8) | (ByteToDword(blue) << 16);
        }
        fieldValue = idf.FindField(recordIndex, g_ourSpeechNormal);
        if (fieldValue)
        {
            sscanf(fieldValue, g_strFormatInt3_3, &red, &green, &blue);
            g_colorOurSpeechNormal = (byte)red | (ByteToDword(green) << 8) | (ByteToDword(blue) << 16);
        }
        fieldValue = idf.FindField(recordIndex, g_ourSpeechActive);
        if (fieldValue)
        {
            sscanf(fieldValue, g_strFormatInt3_4, &red, &green, &blue);
            g_colorOurSpeechActive = (byte)red | (ByteToDword(green) << 8) | (ByteToDword(blue) << 16);
        }
    }

    memset(m_bgTextureName, 0, sizeof(m_bgTextureName));
    memset(m_borderTextureName, 0, sizeof(m_borderTextureName));

    recordIndex = idf.FindRecord(g_textures);
    if (recordIndex >= 0)
    {
        const char *fieldValue = idf.FindField(recordIndex, g_background);
        if (fieldValue)
            strcpy(m_bgTextureName, fieldValue);
        fieldValue = idf.FindField(recordIndex, g_border);
        if (fieldValue)
            strcpy(m_borderTextureName, fieldValue);
    }

    recordIndex = idf.FindRecord(g_font);
    if (recordIndex >= 0)
    {
        idf.FindField(recordIndex, g_class);
        strcpy(m_fontName, g_logRussItalic);
    }

    idf.Close();

    DT_PATH *fontsPath = new DT_PATH(g_fontsIni, &g_emptyStrings[12], &g_emptyStrings[8]);
    if (!fontsPath)
        return 0;

    fontSizeDefault = 4;
    const char *iniValue = fontsPath->GetString(g_strIniSectionDialogTerminal, g_rgbNpcSpeech);
    if (iniValue && strlen(iniValue))
    {
        sscanf(iniValue, g_strFormatInt3_5, &red, &green, &blue);
        g_colorNpcSpeech = (byte)red | (ByteToDword(green) << 8) | (ByteToDword(blue) << 16);
    }
    iniValue = fontsPath->GetString(g_strIniSectionDialogTerminal_2, g_rgbOurSpeech);
    if (iniValue && strlen(iniValue))
    {
        sscanf(iniValue, g_strFormatInt3_6, &red, &green, &blue);
        g_colorOurSpeechNormal = (byte)red | (ByteToDword(green) << 8) | (ByteToDword(blue) << 16);
    }
    sscanf(fontsPath->GetString(g_strIniSectionDialogTerminal_3, g_strIniKeyFont), g_strFormatIntIntStr, &m_fontSize,
           &fontSizeDefault, m_fontName);
    m_fontShadowFlag = 1;
    iniValue = fontsPath->GetString(g_strIniSectionDialogTerminal_4, g_fontShadow);
    if (iniValue && strlen(iniValue))
        sscanf(iniValue, g_strFormatInt, &m_fontShadowFlag);

    delete fontsPath;

    m_font = (long)m_api->LoadFontPage(m_fontName, TruncToDword(m_fontSize * m_scale * 0.71428573f), 0);
    m_fontShadow = (long)m_api->LoadFontPage(m_fontName, TruncToDword(m_fontSize * m_scale * 0.71428573f), 4);
    m_api->SetCurrentFontPage((dword)m_font);
    fontLineHeight = (int)m_api->GetFontHeight();
    m_lineHeight = (int)((float)fontLineHeight - (float)fontSizeDefault * m_scale);

    memset(m_charWidths, 0, sizeof(m_charWidths));
    for (int i = 32; i < 256; ++i)
    {
        glyphText[0] = (char)i;
        glyphText[1] = 0;
        m_charWidths[i] = m_api->MeasureCurrentText(glyphText);
    }

    m_buttonTexture = m_service->LoadTextureResource((dword)g_buttonTexture);
    unk_25CE8 = 0;
    unk_25D70 = -1;
    Layout(0.0f);

    m_textRect.left = (long)m_textAreaRect.left;
    m_textRect.right = (long)m_textAreaRect.right;
    m_textRect.top = (long)m_textAreaRect.top;
    m_textRect.bottom = (long)m_textAreaRect.bottom;

    for (int textureIndex = 0; textureIndex < 4; ++textureIndex)
    {
        sprintf(texturePath, g_fmtDialogTexture, textureIndex);
        m_textures[textureIndex] = m_service->LoadTextureResource((dword)texturePath);
    }

    m_api->SetWatcher(1, m_id, 0);
    m_api->SetWatcherLimit(1);
    unk_69840 = 0;
    m_popup = m_api->FindEntityByName(g_wspopup, 0);
    if (m_popup > 0)
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, 0x13, m_popup, m_id, g_strFormatLong_2, 0);

    m_slideDuration = 500;
    m_slideState = 1;
    m_slide = (float)((double)m_screenH * 0.24 + 0.0);
    m_scrollUpHeld = 0;
    m_scrollDownHeld = 0;
    m_api->SetCurrentFontPage((dword)m_font);

    g_path->GetKey(m_dtNextText, g_dtNext);
    int nextW = (int)m_api->MeasureCurrentText(m_dtNextText) + 8;
    int nextH = m_lineHeight + 2;
    int nextCX = (int)((float)m_screenW - (float)m_screenW * 0.065f);
    int nextCY = (int)((float)m_screenH - (float)m_screenH * 0.04f);
    m_btnNext.left = nextCX - nextW / 2;
    m_btnNext.right = nextW / 2 + nextCX;
    m_btnNext.top = nextCY - nextH / 2;
    m_btnNext.bottom = nextH / 2 + nextCY;

    g_path->GetKey(m_dtPrevText, g_dtPrev);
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

dword DIALOG_TERMINAL::ProcessMessage(LPBYTE pData)
{
    char fileName[260];
    char recordName[256];
    if (!pData)
        return 0;
    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    char *message = (char *)&((MESSAGE_CURSOR *)pData)->payload.word.word0;
    switch ((int)head.type)
    {
        case 7:
        {
            dword textOffset = ((MESSAGE_PAYLOAD_STRING *)message)->length;
            message = ((MESSAGE_PAYLOAD_STRING *)message)->text;
            strcpy(recordName, message);
            message += textOffset;
            dword textLength = ((MESSAGE_PAYLOAD_STRING *)message)->length;
            message = ((MESSAGE_PAYLOAD_STRING *)message)->text;
            strcpy(fileName, message);
            strcpy(recordName, message + textLength + 4);
            return 0;
        }
        case 0:
            strcpy(m_messageText, ((MESSAGE_PAYLOAD_STRING *)message)->text);
            return 0;
        case 8:
            if ((int)((MESSAGE_PAYLOAD_STRING *)message)->length <= 0)
            {
                VAPI_SEND_COMMAND_OF(m_api)(m_api, 2010, m_api->GetSelectedEntityId(), m_id, g_strFormatLong_3,
                                            (dword)m_dialogId);
                VAPI_SEND_MESSAGE_OF(m_event)(m_event, 2010, 5, m_id, 0);
                VAPI_SEND_MESSAGE_OF(m_api)(m_api, 32, 0, m_id, 0);
                VAPI_SEND_MESSAGE_OF(m_event)(m_event, 32, 5, m_id, 0);
                return (dword)-1;
            }
            message = ((MESSAGE_PAYLOAD_STRING *)message)->text;
            m_text.LoadFile(message);
            LoadDialog(0, 0);
            return 0;
        case 2:
            if ((int)((MESSAGE_PAYLOAD_STRING *)message)->length <= 0)
            {
                VAPI_SEND_COMMAND_OF(m_api)(m_api, 2010, m_api->GetSelectedEntityId(), m_id, g_strFormatLong_4,
                                            (dword)m_dialogId);
                VAPI_SEND_MESSAGE_OF(m_event)(m_event, 2010, 5, m_id, 0);
                VAPI_SEND_MESSAGE_OF(m_api)(m_api, 32, 0, m_id, 0);
                VAPI_SEND_MESSAGE_OF(m_event)(m_event, 32, 5, m_id, 0);
            }
            else
            {
                message = ((MESSAGE_PAYLOAD_STRING *)message)->text;
                wsprintfA(g_dialogPath, g_fmtDialogPath, m_dialogName, message);
                g_dialogPath[strlen(g_dialogPath) - 2] = 0;
                m_text.LoadFile(g_dialogPath);
            }
            return 0;
        case 1:
        {
            dword textOffset = ((MESSAGE_PAYLOAD_STRING *)message)->length;
            message = ((MESSAGE_PAYLOAD_STRING *)message)->text;
            strcpy(m_dialogName, message);
            MESSAGE_PAYLOAD_STRING *messageItem = (MESSAGE_PAYLOAD_STRING *)(message + textOffset);
            m_dialogId = messageItem->length;
            return 0;
        }
        case 0x38D:
            return 0;
        case 0x2329:
        {
            strcpy(recordName, m_text.m_recordName);
            strcpy(fileName, m_text.m_filename);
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
    for (int i = 0; i < 3; ++i)
        m_stateStatus[i] = m_service->GetRenderState(m_stateIds[i], (dword)&m_oldStates[i]);
    for (int j = 0; j < 3; ++j)
        m_service->SetRenderState(m_stateIds[j], m_stateFlags[j]);
}

dword DIALOG_TERMINAL::Render(long a, long b)
{
    int more = 0;
    int scrolled = 0;
    m_showNext = 0;
    m_showPrev = 0;

    for (int i = 0; i < 4; ++i)
    {
        RECT_F rect = m_layout;
        rect.left = (float)i * 0.25f;
        rect.right = (float)(i + 1) * 0.25f;
        rect.left = (float)m_screenW * rect.left;
        rect.right = (float)m_screenW * rect.right;
        rect.top = (float)m_screenH * rect.top;
        rect.bottom = (float)m_screenH * rect.bottom;
        DT_QUAD quad;
        quad.Setup(rect.left, rect.right, rect.bottom, rect.top);
        m_service->DrawProjectedTriangles((dword)&quad.m_face[0], (dword)m_textures[i]);
        m_service->DrawProjectedTriangles((dword)&quad.m_face[3], (dword)m_textures[i]);
    }

    float overflow = (float)m_contentHeight - (m_textRect.bottom - m_textRect.top);
    if (overflow > 0.0f)
        more = 1;
    if (m_scroll < 0.0f)
        m_scroll = 0.0f;
    int scrollLineHeight = m_lineHeight;
    if (TruncToDouble(scrollLineHeight * (int)((int)overflow / scrollLineHeight + 1.0f)) <= m_scroll)
    {
        more = 0;
        m_scrollAmount = 0;
        m_scroll = (float)(scrollLineHeight * (int)(overflow / scrollLineHeight + 1.0f) + 1);
    }
    if (overflow < 0.0f)
        m_scroll = 0.0f;
    if (m_scroll > 0.0f)
        scrolled = 1;

    RECT clip;
    clip.left = m_textRect.left;
    clip.top = (long)((double)m_textRect.top + (double)m_slide);
    clip.right = m_textRect.right;
    clip.bottom = (long)((double)m_textRect.bottom + (double)m_slide);
    float textLeft = (float)clip.left;
    float textTop = (float)clip.top;
    if (clip.top > m_screenH)
        clip.top = m_screenH;
    if (clip.bottom > m_screenH)
        clip.bottom = m_screenH;
    m_api->SetCurrentFontPage((dword)m_font);
    m_api->SetFontCacheClipRect(&clip);

    int lineHeight = m_lineHeight;
    int titleX = (int)textLeft;
    int titleYOff = 0;
    if (m_lines[0].lineCount > 0)
    {
        char *text = m_lines[0].lines[0];
        for (int i = 0; i < m_lines[0].lineCount; ++i)
        {
            if (m_fontShadowFlag)
            {
                m_api->SetFontColor(0, 0, 0);
                m_api->DrawCurrentPageText(TruncToDword(textLeft + 1.0f),
                                           TruncToDword(textTop + 1.0f - m_scroll + titleYOff), text);
            }
            dword color = g_colorNpcSpeech;
            m_api->SetFontColor(color, color >> 8, color >> 16);
            m_api->DrawCurrentPageText((dword)titleX, TruncToDword(textTop - m_scroll + titleYOff), text);
            titleYOff += lineHeight;
            text += 0x180;
        }
    }

    int contentY = m_header.m_height;
    if (more)
    {
        if (!m_scrollAmount)
        {
            dword color = m_hoverNext ? g_colorOurSpeechActive : g_colorOurSpeechNormal;
            m_showNext = 1;
            m_api->SetCurrentFontPage((dword)m_font);
            m_api->SetFontCacheClipRect(0);
            m_api->SetFontColor(color, color >> 8, color >> 16);
            m_api->DrawCurrentPageText((dword)m_btnNext.left, TruncToDword((double)m_btnNext.top + (double)m_slide),
                                       m_dtNextText);
        }
    }
    else
    {
        if (m_nodeCount > 0)
        {
            DT_NODE *node = &m_nodes[0];
            DT_LINE_RECORD *lineRecord = &m_lines[1];
            for (int nodeIdx = 0; nodeIdx < m_nodeCount; ++nodeIdx)
            {
                float yBase = (float)contentY + textTop;
                node->m_rect.top = yBase - m_scroll;
                node->m_rect.bottom = yBase - m_scroll + (float)node->m_height;
                int lineOffset = 0;
                if (lineRecord->lineCount > 0)
                {
                    char *text = lineRecord->lines[0];
                    for (int j = 0; j < lineRecord->lineCount; ++j)
                    {
                        dword font = (m_selected == nodeIdx) ? (dword)m_font : (dword)m_fontShadow;
                        m_api->SetCurrentFontPage(font);
                        if (m_selected == nodeIdx)
                        {
                            if (m_fontShadowFlag)
                            {
                                m_api->SetFontColor(0, 0, 0);
                                m_api->DrawCurrentPageText(TruncToDword(textLeft + 1.0f),
                                                           TruncToDword(yBase + 1.0f - m_scroll + lineOffset), text);
                            }
                            dword color = g_colorOurSpeechNormal;
                            m_api->SetFontColor(color, color >> 8, color >> 16);
                        }
                        else
                        {
                            m_api->SetFontColor(0, 0, 0);
                        }
                        m_api->DrawCurrentPageText(TruncToDword(textLeft), TruncToDword(yBase - m_scroll + lineOffset),
                                                   text);
                        lineOffset += lineHeight;
                        text += 0x180;
                    }
                }
                contentY += node->m_height;
                node++;
                lineRecord++;
            }
        }
    }

    if (scrolled && !m_scrollAmount)
    {
        dword color = m_hoverPrev ? g_colorOurSpeechActive : g_colorOurSpeechNormal;
        m_showPrev = 1;
        m_api->SetCurrentFontPage((dword)m_font);
        m_api->SetFontCacheClipRect(0);
        m_api->SetFontColor(color, color >> 8, color >> 16);
        m_api->DrawCurrentPageText((dword)m_btnPrev.left, TruncToDword((double)m_btnPrev.top + (double)m_slide),
                                   m_dtPrevText);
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
        m_slide -= maxSlide * delta / m_slideDuration;
        if (m_slide < 0.0f)
        {
            m_slide = 0.0f;
            m_slideState = 0;
        }
    }
    else
    {
        m_slide += UIntToDouble(delta) * maxSlide / m_slideDuration;
        if (m_slide > maxSlide)
        {
            m_slide = (float)maxSlide;
            m_slideState = 0;
            notify = 1;
            VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_id, 0);
        }
    }

    dword surfaceDesc[25];
    const void *surfaceData = m_api->GetCamera(0);
    double screenHeight = (double)m_screenH;
    memcpy(surfaceDesc, surfaceData, 0x61);
    double panelTopY = screenHeight - screenHeight * 0.24 + m_slide;
    surfaceDesc[0] = 1;
    surfaceDesc[15] = TruncToDword(panelTopY + 1.0);
    if (notify)
    {
        int screenSize[2];
        m_api->GetScreenSize(screenSize);
        surfaceDesc[15] = (dword)screenSize[1];
    }
    if ((int)surfaceDesc[15] > m_screenH)
        surfaceDesc[15] = (dword)m_screenH;
    m_api->UpdateCamera(0, surfaceDesc);
    Layout(m_slide);
}

dword DIALOG_TERMINAL::Execute(dword delta)
{
    if (m_scrollUpHeld)
        m_scroll = m_scroll - delta * 0.1f;
    if (m_scrollDownHeld)
        m_scroll = m_scroll + delta * 0.1f;
    UpdateSlide(delta);

    long scrollPositive = m_scrollAmount;
    if (scrollPositive > 0)
    {
        long accumulatedRemainder = (long)delta + m_scrollRemainder;
        m_scrollRemainder = accumulatedRemainder;
        long step = accumulatedRemainder / 8;
        if (step > 0)
        {
            if (step > scrollPositive)
                step = scrollPositive;
            m_scroll = m_scroll + step;
            m_scrollRemainder = accumulatedRemainder - 8 * step;
            m_scrollAmount = scrollPositive - step;
        }
    }
    long scrollNegative = m_scrollAmount;
    if (scrollNegative < 0)
    {
        long accumulatedRemainder = m_scrollRemainder - (long)delta;
        m_scrollRemainder = accumulatedRemainder;
        long step = accumulatedRemainder / 8;
        if (step < 0)
        {
            if (step < scrollNegative)
                step = scrollNegative;
            m_scrollAmount = scrollNegative - step;
            m_scroll = m_scroll + step;
            m_scrollRemainder = accumulatedRemainder - 8 * step;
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
    for (int i = 0; i < 3; ++i)
    {
        if (!m_stateStatus[i])
            m_service->SetRenderState(m_stateIds[i], m_oldStates[i]);
    }
    return 0;
}

dword DIALOG_TERMINAL::ProcessMessage(dword msg, dword wparam, dword lparam)
{
    switch (msg)
    {
        case 0x100:
        {
            switch (wparam)
            {
                case 38:
                    if (m_showNext)
                        return 0;
                    if (--m_selected >= 0)
                        return 0;
                    m_selected = m_nodeCount - 1;
                    return 0;
                case 33:
                    if (!m_showPrev)
                        return 0;
                    {
                        long page = (m_textRect.bottom - m_textRect.top) / m_lineHeight;
                        m_scrollRemainder = 0;
                        m_scrollAmount = -(m_lineHeight * page);
                    }
                    return 0;
                case 13:
                case 32:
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
                case 34:
                    if (!m_showNext)
                        return 0;
                    {
                        long page = (m_textRect.bottom - m_textRect.top) / m_lineHeight;
                        m_scrollRemainder = 0;
                        m_scrollAmount = m_lineHeight * page;
                    }
                    return 0;
                case 40:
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
        case 0x202:
        {
            long y = (unsigned short)HIWORD(lparam);
            long x = (unsigned short)LOWORD(lparam);
            POINT pt;
            pt.x = x;
            pt.y = y;
            m_scrollUpHeld = 0;
            m_scrollDownHeld = 0;
            if (PtInRect(&m_btnNext, pt) && m_showNext)
            {
                long page = (m_textRect.bottom - m_textRect.top) / m_lineHeight;
                m_scrollRemainder = 0;
                m_scrollAmount = m_lineHeight * page;
            }
            if (PtInRect(&m_btnPrev, pt) && m_showPrev)
            {
                long page = (m_textRect.bottom - m_textRect.top) / m_lineHeight;
                m_scrollRemainder = 0;
                m_scrollAmount = -(m_lineHeight * page);
            }
            if (!PtInRect(&m_textRect, pt))
                return 0;
            if (m_showNext)
                return 0;
            if (m_nodeCount <= 0)
                return 0;
            float fy = (float)y;
            DT_NODE *node = &m_nodes[0];
            for (int i = 0; i < m_nodeCount; ++i)
            {
                if (fy > node->m_rect.top && fy <= node->m_rect.bottom)
                {
                    m_selected = i;
                    SelectLink(m_recordId, i);
                    return 0;
                }
                node++;
            }
            return 0;
        }
        case 0x200:
        case 0x20A:
        {
            long y = (unsigned short)HIWORD(lparam);
            long x = (unsigned short)LOWORD(lparam);
            POINT pt;
            pt.x = x;
            pt.y = y;
            m_hoverNext = 0;
            m_hoverPrev = 0;
            if (PtInRect(&m_btnNext, pt) && m_showNext && !m_scrollAmount)
                m_hoverNext = 1;
            if (PtInRect(&m_btnPrev, pt) && m_showPrev && !m_scrollAmount)
                m_hoverPrev = 1;
            if (PtInRect(&m_textRect, pt))
            {
                if (!m_showNext)
                {
                    if (m_nodeCount > 0)
                    {
                        float fy = (float)y;
                        DT_NODE *node = &m_nodes[0];
                        for (int i = 0; i < m_nodeCount; ++i)
                        {
                            if (fy > node->m_rect.top && fy <= node->m_rect.bottom)
                                m_selected = i;
                            node++;
                        }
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
    if (!text || index < 0)
        return 0;
    memset(sourceText, 0, sizeof(sourceText));
    strcpy(sourceText, text);
    char *cursor = sourceText;
    memset(&m_lines[index], 0, sizeof(DT_LINE_RECORD));
    strncpy(m_lines[index].lines[0], sourceText, 0x180);
    int width = m_textRect.right - m_textRect.left;
    int lineIndex = 0;
    while (1)
    {
        int usedWidth = 0;
        line[0] = 0;
        int charCount = 0;
        while (usedWidth < width)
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
                    if (!strchr(g_punctuation, ch))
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
        if (line[strlen(line) - 1] == 13)
            --charCount;
        if (line[strlen(line) - 1] == 10)
            --charCount;
        strncpy(m_lines[index].lines[lineIndex + 1], cursor, 0x180);
        m_lines[index].lines[lineIndex][charCount] = 0;
        ++wrappedLineCount;
        ++lineIndex;
        m_lines[index].lineCount++;
        if (!strlen(cursor))
            return wrappedLineCount;
    }
}

int DIALOG_TERMINAL::LoadDialog(int index, char *name)
{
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
        m_header.m_text = g_noTextData;
    if (!m_header.m_text)
        return 0;
    int lineCount = WrapText(m_header.m_text, 0);
    m_header.m_height = (int)((float)lineCount * m_lineHeight + 3.0f);
    m_contentHeight = m_header.m_height;
    m_header.m_rect = m_textAreaRect;
    m_nodeCount = m_text.m_linkCount;
    if (m_text.m_linkCount > 0)
    {
        DT_LINK *link = &m_text.m_links[0];
        DT_NODE *node = &m_nodes[0];
        int lineIndex = 1;
        for (int i = 0; i < m_text.m_linkCount; ++i)
        {
            node->m_text = link->m_title;
            if (!node->m_text)
                node->m_text = g_noTextData;
            if (!node->m_text)
                return 0;
            char entryBuffer[260];
            sprintf(entryBuffer, g_strFormatIntDotStr, lineIndex, node->m_text);
            while (strlen(entryBuffer) && entryBuffer[strlen(entryBuffer) - 1] < 32)
                entryBuffer[strlen(entryBuffer) - 1] = 0;
            int entryHeight = WrapText(entryBuffer, lineIndex) * m_lineHeight;
            node->m_height = entryHeight;
            m_contentHeight += entryHeight;
            lineIndex++;
            link++;
            node++;
        }
    }
    m_recordId = index;
    m_nodeCount = m_text.m_linkCount;
    return 1;
}

int DIALOG_TERMINAL::SelectLink(int, int linkIndex)
{
    const char *linkActionText;
    char actionText[256];
    int linkFound = m_text.GetLink(linkIndex, &linkActionText);
    if (linkActionText && *linkActionText)
    {
        strcpy(actionText, linkActionText);
        VAPI_SEND_MESSAGE_OF(m_event)(m_event, 0x323, 5, m_id, g_strFormatS, strlen(actionText) + 1, actionText);
        VAPI_SEND_MESSAGE_OF(m_event)(m_event, 0xBD0, 5, m_id, 0);
    }
    if (!linkFound)
    {
        m_slideState = -1;
        m_slideDuration = 500;
        m_api->Send_Command(2010, m_api->GetSelectedEntityId(), m_id, g_strFormatLong_5, m_dialogId);
        VAPI_SEND_MESSAGE_OF(m_event)(m_event, 2010, 5, m_id, (char *)linkFound);
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, 32, linkFound, m_id, (char *)linkFound);
        VAPI_SEND_MESSAGE_OF(m_event)(m_event, 32, 5, m_id, (char *)linkFound);
    }
    else
    {
        LoadDialog(-1, m_text.m_recordName);
    }
    return 0;
}
