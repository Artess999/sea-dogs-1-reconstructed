#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "DIALOG_TERMINAL.h"

static char g_noTextData[] = "no text data";
dword g_colorNpcName = 0x005A6464;
dword g_colorNpcSpeech = 0x00BFF0E1;
dword g_colorOurSpeechNormal = 0x00FFFFFF;
dword g_colorOurSpeechActive = 0x000032C8;
static char g_lDtor[] = "l";
char g_idfFileName[] = "RESOURCE\\WORLDS\\town_toolbar.idf";
static char g_colors[] = "colors";
static char g_npcName[] = "npc_name";
static char g_fmtDDD1[] = "%d,%d,%d";
static char g_npcSpeech[] = "npc_speech";
static char g_fmtDDD2[] = "%d,%d,%d";
static char g_ourSpeechNormal[] = "our_speech_normal";
static char g_fmtDDD3[] = "%d,%d,%d";
static char g_ourSpeechActive[] = "our_speech_active";
static char g_fmtDDD4[] = "%d,%d,%d";
static char g_textures[] = "textures";
static char g_background[] = "background";
static char g_border[] = "border";
static char g_font[] = "font";
static char g_class[] = "class";
static char g_logRussItalic[] = "log-russ-italic";
static char g_fontsIni[] = "RESOURCE\\INI\\fonts.ini";
static char g_rgbNpcSpeech[] = "rgb_npc_speech";
static char g_dialogTerminal1[] = "DialogTerminal";
static char g_fmtDDD5[] = "%d,%d,%d";
static char g_rgbOurSpeech[] = "rgb_our_speech";
static char g_dialogTerminal2[] = "DialogTerminal";
static char g_fmtDDD6[] = "%d,%d,%d";
static char g_fmtDDS[] = "%d,%d,%s";
static char g_font2[] = "font";
static char g_dialogTerminal3[] = "DialogTerminal";
static char g_fontShadow[] = "font_shadow";
static char g_dialogTerminal4[] = "DialogTerminal";
static char g_fmtD[] = "%d";
static char g_buttonTexture[] = "town_toolbar\\knopki.tf";
static char g_wspopup[] = "wspopup";
static char g_lInit[] = "l";
static char g_dtNext[] = "dt_next";
static char g_dtPrev[] = "dt_prev";
static char g_fmtDialogTexture[] = "TOWN_TOOLBAR\\dialog0%d.tf";
static char g_lCase8[] = "l";
static char g_lCase2[] = "l";
static char g_fmtDialogPath[] = "RESOURCE\\DIALOGS\\%s_%s";
static char g_deadDlg1[] = "dialog.dlg";
static char g_deadNs[] = "n/s";
static char g_deadDlg2[] = "dialog.dlg";
static char g_deadUnknown1[] = "unknown";
static char g_deadRes1[] = "RESOURCE\\DIALOGS\\%s_%s";
static char g_deadRes2[] = "RESOURCE\\DIALOGS\\%s_%s";
static char g_deadNode1[] = "node";
static char g_deadUnknown2[] = "unknown";
static char g_deadRes3[] = "RESOURCE\\DIALOGS\\%s_%s";
static char g_deadRes4[] = "RESOURCE\\DIALOGS\\%s_%s";
static char g_deadNode2[] = "node";
static char g_deadUnknown3[] = "unknown";
static char g_deadRes5[] = "RESOURCE\\DIALOGS\\%s_%s";
static char g_fmtNumDot[] = "%d. %s";
static char g_fmtS[] = "s";
static char g_lSelect[] = "l";
char g_punctuation[] = ".,;:\"'()^%$!?<>&";
char g_seps[4] = { '\n', '\r', ' ', '\t' };
char g_exit[] = "exit";

DT_PATH * g_path = 0;
char g_dialogPath[0x104];
char g_empty[16];
char g_linkText[0x104];

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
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

    m_face[2].x = right;
    m_face[2].y = top;
    m_face[3].x = right;
    m_face[3].y = top;
    m_face[0].x = left;
    m_face[0].y = top;
    m_face[1].x = left;
    m_face[1].y = bottom;
    m_face[4].x = left;
    m_face[4].y = bottom;
    m_face[5].x = right;
    m_face[5].y = bottom;

    m_face[0].a = 0.0f;
    m_face[0].b = 0.0f;
    m_face[1].a = 0.0f;
    m_face[1].b = 1.0f;
    m_face[2].a = 1.0f;
    m_face[2].b = 0.0f;
    m_face[3].a = 1.0f;
    m_face[3].b = 0.0f;
    m_face[4].a = 0.0f;
    m_face[4].b = 1.0f;
    m_face[5].a = 1.0f;
    m_face[5].b = 1.0f;
}

DIALOG_TERMINAL::DIALOG_TERMINAL()
{
    m_dialogId = 0;
    m_bufA[0] = 0;
    m_dialogName[0] = 0;
    m_messageText[0] = 0;
    m_nodeCount = 0;
    m_25CE4 = -1;
    memset(&m_header, 0, sizeof(m_header));
    memset(m_nodes, 0, sizeof(m_nodes));
    g_path = 0;
    m_header.m_424 = -1;
    m_header.m_428 = -1;
    for (int i = 0; i < 256; ++i)
    {
        m_nodes[i].m_424 = -1;
        m_nodes[i].m_428 = -1;
    }
    m_scroll = 0.0f;
    m_69838 = 0;
    m_6983C = 0;
}

DIALOG_TERMINAL::~DIALOG_TERMINAL()
{
    m_api->v89((dword)m_font);
    m_api->v89((dword)m_fontShadow);
    if (m_popup > 0)
        DT_EVENT_OF(m_api)(m_api, 0x13, m_popup, m_04, g_lDtor, 1);
    m_api->v77(m_6ADA0, 0);
    m_api->v63(-1);
    if (g_path)
    {
        delete g_path;
        g_path = 0;
    }
}

void DIALOG_TERMINAL::Layout(float slide)
{
    float width = (float)m_screenW;
    float height = (float)m_screenH;
    m_layout.left = 0.0f;
    m_layout.right = 1.0f;
    float ratio = slide / height;
    float v21 = (float)(ratio + 1.0);
    m_layout.bottom = v21;
    m_layout.top = (float)(ratio + 0.76);

    m_rectD4 = m_layout;
    m_rectF8 = m_layout;
    m_rectC4 = m_layout;

    m_rectC4.left = width * m_rectC4.left;
    m_rectC4.right = width * m_rectC4.right;
    m_rectC4.top = height * m_rectC4.top;
    m_rectC4.bottom = height * m_rectC4.bottom;

    m_rectD4.left = width * 0.015f;
    m_rectD4.right = width * 0.15f;
    m_rectD4.top = (float)((m_rectD4.top + 0.015) * height);
    m_rectD4.bottom = height * m_rectD4.bottom;

    m_rectF8.left = width * 0.04f;
    m_rectF8.right = width * 0.9f;
    m_rectF8.top = (m_rectF8.top + 0.02333333f) * height;
    m_rectF8.bottom = (m_rectF8.bottom - 0.02f) * height;

    float v11 = width * 0.925f;
    float v12 = width * 0.018750001f + v11;
    float v24 = v12;
    float v23 = v12 - v11 + v12;
    float v13 = (v21 - 0.12f) * height;
    float v14 = height * 0.05f;
    float v26 = v14 + v13;
    float v15 = height * 0.06666667f + v26;
    float v22 = v15;
    float v20 = v15 - v14;

    m_faces[0].x = v11;
    m_faces[0].y = v26;
    m_faces[0].u = 0.0f;
    m_faces[0].v = 0.5f;
    m_faces[0].color = 0x00FFFFFF;
    m_faces[0].back = 0xFF000000;
    m_faces[0].a = 0.0f;
    m_faces[0].b = 1.0f;

    m_faces[1].x = v12;
    m_faces[1].y = v13;
    m_faces[1].u = 0.0f;
    m_faces[1].v = 0.5f;
    m_faces[1].color = 0x00FFFFFF;
    m_faces[1].back = 0xFF000000;
    m_faces[1].a = 0.125f;
    m_faces[1].b = 0.0f;

    m_faces[2].x = v23;
    m_faces[2].y = v26;
    m_faces[2].u = 0.0f;
    m_faces[2].v = 0.5f;
    m_faces[2].color = 0x00FFFFFF;
    m_faces[2].back = 0xFF000000;
    m_faces[2].a = 0.25f;
    m_faces[2].b = 1.0f;

    m_faces[3].x = v11;
    m_faces[3].y = v26;
    m_faces[3].u = 0.0f;
    m_faces[3].v = 0.5f;
    m_faces[3].color = 0x00FFFFFF;
    m_faces[3].back = 0xFF000000;
    m_faces[3].a = 0.25f;
    m_faces[3].b = 1.0f;

    m_faces[4].x = v12;
    m_faces[4].y = v13;
    m_faces[4].u = 0.0f;
    m_faces[4].v = 0.5f;
    m_faces[4].color = 0x00FFFFFF;
    m_faces[4].back = 0xFF000000;
    m_faces[4].a = 0.3125f;
    m_faces[4].b = 0.0f;

    m_faces[5].x = v23;
    m_faces[5].y = v26;
    m_faces[5].u = 0.0f;
    m_faces[5].v = 0.5f;
    m_faces[5].color = 0x00FFFFFF;
    m_faces[5].back = 0xFF000000;
    m_faces[5].a = 0.5f;
    m_faces[5].b = 1.0f;

    m_faces[6].x = v11;
    m_faces[6].y = v20;
    m_faces[6].u = 0.0f;
    m_faces[6].v = 0.5f;
    m_faces[6].color = 0x00FFFFFF;
    m_faces[6].back = 0xFF000000;
    m_faces[6].a = 0.5f;
    m_faces[6].b = 0.0f;

    m_faces[7].x = v12;
    m_faces[7].y = v22;
    m_faces[7].u = 0.0f;
    m_faces[7].v = 0.5f;
    m_faces[7].color = 0x00FFFFFF;
    m_faces[7].back = 0xFF000000;
    m_faces[7].a = 0.625f;
    m_faces[7].b = 1.0f;

    m_faces[8].x = v23;
    m_faces[8].y = v20;
    m_faces[8].u = 0.0f;
    m_faces[8].v = 0.5f;
    m_faces[8].color = 0x00FFFFFF;
    m_faces[8].back = 0xFF000000;
    m_faces[8].a = 0.75f;
    m_faces[8].b = 0.0f;

    m_faces[9].x = v11;
    m_faces[9].y = v20;
    m_faces[9].u = 0.0f;
    m_faces[9].v = 0.5f;
    m_faces[9].color = 0x00FFFFFF;
    m_faces[9].back = 0xFF000000;
    m_faces[9].a = 0.75f;
    m_faces[9].b = 0.0f;

    m_faces[10].x = v24;
    m_faces[10].y = v22;
    m_faces[10].u = 0.0f;
    m_faces[10].v = 0.5f;
    m_faces[10].color = 0x00FFFFFF;
    m_faces[10].back = 0xFF000000;
    m_faces[10].a = 0.875f;
    m_faces[10].b = 1.0f;

    m_faces[11].x = v23;
    m_faces[11].y = v20;
    m_faces[11].u = 0.0f;
    m_faces[11].v = 0.5f;
    m_faces[11].color = 0x00FFFFFF;
    m_faces[11].back = 0xFF000000;
    m_faces[11].a = 1.0f;
    m_faces[11].b = 0.0f;

    m_rect508.left = 0.0f;
    m_rect508.right = 0.0f;
    m_rect508.bottom = 0.0f;
    m_rect508.top = 0.0f;
    m_rect508.right = 0.01f;
    m_rect508.bottom = 0.01f;
    float slideUnit = (float)((double)m_layout.top -
                       (double)m_lineHeight / (double)m_screenH);
    m_rect508.Offset(0.02f, slideUnit);
    m_rect508.top = (float)((double)m_layout.top - 0.0016666667f);
}

dword DIALOG_TERMINAL::Init(void * api_)
{
    DT_IDF idf;
    char Buffer[256];
    char ch[256];
    m_api = (DT_API *)api_;
    if (!m_api)
        return 0;
    m_service = (SERVICE *)m_api->v59((void *)m_api->v50(2));
    if (!m_service)
        return 0;
    m_service2 = (SERVICE *)m_api->v59((void *)m_api->v50(1));
    if (!m_service2)
        return 0;
    m_event = (DT_API *)m_api->v60((void *)-1);
    if (!m_event)
        return 0;

    m_0C = 1;
    m_6ADA0 = m_api->v78(0);
    m_api->v29(&m_screenW);
    DT_GAMEINFO * info = (DT_GAMEINFO *)m_api->v31();
    if (!info)
        return 0;

    g_path = new DT_PATH(&g_empty[4], &g_empty[0], info->name);
    m_scale = (float)m_screenH * 0.0016666667f;

    if (!idf.Open(g_idfFileName))
        return 0;

    int rec = idf.FindRecord(g_colors);
    if (rec >= 0)
    {
        int c0, c1, c2;
        const char * v = idf.FindField(rec, g_npcName);
        if (v)
        {
            sscanf(v, g_fmtDDD1, &c0, &c1, &c2);
            g_colorNpcName = (byte)c0 | ((dword)(byte)c1 << 8) |
                             ((dword)(byte)c2 << 16);
        }
        v = idf.FindField(rec, g_npcSpeech);
        if (v)
        {
            sscanf(v, g_fmtDDD2, &c0, &c1, &c2);
            g_colorNpcSpeech = (byte)c0 | ((dword)(byte)c1 << 8) |
                               ((dword)(byte)c2 << 16);
        }
        v = idf.FindField(rec, g_ourSpeechNormal);
        if (v)
        {
            sscanf(v, g_fmtDDD3, &c0, &c1, &c2);
            g_colorOurSpeechNormal = (byte)c0 | ((dword)(byte)c1 << 8) |
                                     ((dword)(byte)c2 << 16);
        }
        v = idf.FindField(rec, g_ourSpeechActive);
        if (v)
        {
            sscanf(v, g_fmtDDD4, &c0, &c1, &c2);
            g_colorOurSpeechActive = (byte)c0 | ((dword)(byte)c1 << 8) |
                                     ((dword)(byte)c2 << 16);
        }
    }

    memset(m_bgTextureName, 0, sizeof(m_bgTextureName));
    memset(m_borderTextureName, 0, sizeof(m_borderTextureName));

    rec = idf.FindRecord(g_textures);
    if (rec >= 0)
    {
        const char * v = idf.FindField(rec, g_background);
        if (v)
            strcpy(m_bgTextureName, v);
        v = idf.FindField(rec, g_border);
        if (v)
            strcpy(m_borderTextureName, v);
    }

    rec = idf.FindRecord(g_font);
    if (rec >= 0)
    {
        idf.FindField(rec, g_class);
        strcpy(m_fontName, g_logRussItalic);
    }

    idf.Close();

    int fontSizeDefault = 4;
    DT_PATH * fonts = new DT_PATH(g_fontsIni, &g_empty[12], &g_empty[8]);
    if (!fonts)
        return 0;

    const char * str = fonts->GetString(g_dialogTerminal1, g_rgbNpcSpeech);
    if (str && strlen(str))
    {
        int c0, c1, c2;
        sscanf(str, g_fmtDDD5, &c0, &c1, &c2);
        g_colorNpcSpeech = (byte)c0 | ((dword)(byte)c1 << 8) |
                           ((dword)(byte)c2 << 16);
    }
    str = fonts->GetString(g_dialogTerminal2, g_rgbOurSpeech);
    if (str && strlen(str))
    {
        int c0, c1, c2;
        sscanf(str, g_fmtDDD6, &c0, &c1, &c2);
        g_colorOurSpeechNormal = (byte)c0 | ((dword)(byte)c1 << 8) |
                                 ((dword)(byte)c2 << 16);
    }
    str = fonts->GetString(g_dialogTerminal3, g_font2);
    sscanf(str, g_fmtDDS, &m_fontSize, &fontSizeDefault, m_fontName);
    m_fontShadowFlag = 1;
    str = fonts->GetString(g_dialogTerminal4, g_fontShadow);
    if (str && strlen(str))
        sscanf(str, g_fmtD, &m_fontShadowFlag);

    delete fonts;

    int fontHeight = (int)((double)m_fontSize * m_scale * 0.71428573);
    m_font = (long)m_api->v87(m_fontName, (dword)fontHeight, 0);
    m_fontShadow = (long)m_api->v87(m_fontName, (dword)fontHeight, 4);
    m_api->v88((dword)m_font);
    int lh = (int)m_api->v92();
    m_lineHeight = (int)((double)lh - (double)fontSizeDefault * m_scale);

    memset(m_charWidths, 0, sizeof(m_charWidths));
    for (int i = 32; i < 256; ++i)
    {
        ch[0] = (char)i;
        ch[1] = 0;
        m_charWidths[i] = m_api->v93(ch);
    }

    m_buttonTexture = (long)m_service->v06(g_buttonTexture);
    m_25CE8 = 0;
    m_25D70 = -1;
    Layout(0.0f);

    m_textRect.left = (long)m_rectF8.left;
    m_textRect.right = (long)m_rectF8.right;
    m_textRect.top = (long)m_rectF8.top;
    m_textRect.bottom = (long)m_rectF8.bottom;

    for (int t = 0; t < 4; ++t)
    {
        sprintf(Buffer, g_fmtDialogTexture, t);
        m_textures[t] = (long)m_service->v06(Buffer);
    }

    m_api->v62(1, m_04, 0);
    m_api->v63(1);
    m_69840 = 0;
    m_popup = m_api->v42(g_wspopup, 0);
    if (m_popup > 0)
        DT_EVENT_OF(m_api)(m_api, 0x13, m_popup, m_04, g_lInit, 0);

    m_slideDuration = 500;
    m_slideState = 1;
    m_slide = (float)((double)m_screenH * 0.24 + 0.0);
    m_69518 = 0;
    m_6951C = 0;
    m_api->v88((dword)m_font);

    g_path->GetKey(m_dtNextText, g_dtNext);
    int nextW = (int)m_api->v93(m_dtNextText) + 8;
    int nextH = m_lineHeight + 2;
    int nextCX = (int)((double)m_screenW - (double)m_screenW * 0.065f);
    int nextCY = (int)((double)m_screenH - (double)m_screenH * 0.04f);
    m_btnNext.left = nextCX - nextW / 2;
    m_btnNext.top = nextCY - nextH / 2;
    m_btnNext.right = nextCX + nextW / 2;
    m_btnNext.bottom = nextCY + nextH / 2;

    g_path->GetKey(m_dtPrevText, g_dtPrev);
    int prevW = (int)m_api->v93(m_dtPrevText);
    int prevH = m_lineHeight + 2;
    int prevCX = (int)((double)m_screenW - (double)m_screenW * 0.065f);
    int prevCY = (int)((double)m_screenH - (double)m_screenH * 0.19f);
    m_btnPrev.left = prevCX - prevW / 2;
    m_btnPrev.top = prevCY - prevH / 2;
    m_btnPrev.right = prevCX + prevW / 2;
    m_btnPrev.bottom = prevCY + prevH / 2;

    m_hoverPrev = 0;
    m_hoverNext = 0;
    m_scrollAmount = 0;
    return 1;
}

dword DIALOG_TERMINAL::ProcessMessage(MESSAGE * message)
{
    if (message)
    {
        MESSAGE_HEAD head = message->head;
        DT_MESSAGE_PAYLOAD * payload =
            (DT_MESSAGE_PAYLOAD *)&message->reserved;
        switch (head.type)
        {
        case 7:
        {
            char v15[256];
            char String1[260];
            dword offset = payload->reserved;
            const char * p = payload->payload;
            strcpy(v15, p);
            const char * q = p + offset;
            dword len = *(dword *)q;
            DT_MESSAGE_ITEM * item = (DT_MESSAGE_ITEM *)q;
            strcpy(String1, item->text);
            strcpy(v15, item->text + len + 4);
            return 0;
        }
        case 0:
            strcpy(m_messageText, payload->payload);
            return 0;
        case 8:
            if (payload->reserved <= 0)
            {
                dword v = m_api->v66(m_04, g_lCase8, (dword)m_dialogId);
                DT_CMD_OF(m_api)(m_api, 2010, v);
                DT_EVENT_OF(m_event)(m_event, 2010, 5, m_04, 0);
                DT_EVENT_OF(m_api)(m_api, 32, 0, m_04, 0);
                DT_EVENT_OF(m_event)(m_event, 32, 5, m_04, 0);
                return (dword)-1;
            }
            m_text.LoadFile(payload->payload);
            LoadDialog(0, 0);
            return 0;
        case 2:
            if (payload->reserved <= 0)
            {
                dword v = m_api->v66(m_04, g_lCase2, (dword)m_dialogId);
                DT_CMD_OF(m_api)(m_api, 2010, v);
                DT_EVENT_OF(m_event)(m_event, 2010, 5, m_04, 0);
                DT_EVENT_OF(m_api)(m_api, 32, 0, m_04, 0);
                DT_EVENT_OF(m_event)(m_event, 32, 5, m_04, 0);
            }
            else
            {
                wsprintfA(g_dialogPath, g_fmtDialogPath, m_dialogName,
                          payload->payload);
                g_dialogPath[strlen(g_dialogPath) - 2] = 0;
                m_text.LoadFile(g_dialogPath);
            }
            return 0;
        case 1:
            strcpy(m_dialogName, payload->payload);
            m_dialogId = *(dword *)(payload->payload + payload->reserved);
            return 0;
        case 0x38D:
            return 0;
        case 0x2329:
        {
            char v15[256];
            char String1[260];
            strcpy(v15, m_text.m_recordName);
            strcpy(String1, m_text.m_filename);
            m_text.LoadFile(String1);
            LoadDialog(-1, v15);
            return 0;
        }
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
        m_stateStatus[i] = m_service->v28(m_stateIds[i], &m_oldStates[i]);
    for (int j = 0; j < 3; ++j)
        m_service->v27(m_stateIds[j], m_stateFlags[j]);
}

dword DIALOG_TERMINAL::Render(long a, long b)
{
    (void)a;
    (void)b;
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
        m_service->v12(&quad.m_face[0], (dword)m_textures[i]);
        m_service->v12(&quad.m_face[3], (dword)m_textures[i]);
    }

    double over = (double)m_contentHeight -
                  (double)(m_textRect.bottom - m_textRect.top);
    if (over > 0.0)
        more = 1;
    if (m_scroll < 0.0f)
        m_scroll = 0.0f;
    int lh = m_lineHeight;
    if ((double)(int)(lh * (int)((int)over / lh + 1)) <= (double)m_scroll)
    {
        more = 0;
        m_scrollAmount = 0;
        m_scroll = (float)(int)(lh * (int)(over / (double)lh + 1) + 1);
    }
    if (over < 0.0)
        m_scroll = 0.0f;
    if (m_scroll > 0.0f)
        scrolled = 1;

    RECT clip;
    clip.left = m_textRect.left;
    clip.top = (long)((double)m_textRect.top + (double)m_slide);
    clip.right = m_textRect.right;
    clip.bottom = (long)((double)m_textRect.bottom + (double)m_slide);
    float leftF = (float)clip.left;
    float topF = (float)clip.top;
    if (clip.top > m_screenH)
        clip.top = m_screenH;
    if (clip.bottom > m_screenH)
        clip.bottom = m_screenH;
    m_api->v88((dword)m_font);
    m_api->v22(&clip);

    int lineHeight = m_lineHeight;
    int titleX = (int)leftF;
    int titleYOff = 0;
    if (m_lines[0].lineCount > 0)
    {
        char * text = m_lines[0].lines[0];
        for (int i = 0; i < m_lines[0].lineCount; ++i)
        {
            if (m_fontShadowFlag)
            {
                m_api->v90(0, 0, 0);
                m_api->v94((dword)(int)(leftF + 1.0f),
                           (dword)(int)(topF + 1.0f - m_scroll + titleYOff),
                           text);
            }
            dword col = g_colorNpcSpeech;
            m_api->v90(col, col >> 8, col >> 16);
            m_api->v94((dword)titleX,
                       (dword)(int)(topF - m_scroll + titleYOff), text);
            titleYOff += lineHeight;
            text += 0x180;
        }
    }

    int contentY = m_header.m_height;
    if (more)
    {
        if (!m_scrollAmount)
        {
            dword col = m_hoverNext ? g_colorOurSpeechActive
                                    : g_colorOurSpeechNormal;
            m_showNext = 1;
            m_api->v88((dword)m_font);
            m_api->v22(0);
            m_api->v90(col, col >> 8, col >> 16);
            m_api->v94((dword)m_btnNext.left,
                       (dword)(int)((double)m_btnNext.top + (double)m_slide),
                       m_dtNextText);
        }
    }
    else
    {
        if (m_nodeCount > 0)
        {
            DT_NODE * node = &m_nodes[0];
            DT_LINE_RECORD * rec = &m_lines[1];
            for (int nodeIdx = 0; nodeIdx < m_nodeCount; ++nodeIdx)
            {
                float yBase = (float)contentY + topF;
                node->m_rect.top = yBase - m_scroll;
                node->m_rect.bottom = yBase - m_scroll +
                                      (float)node->m_height;
                int lineOff = 0;
                if (rec->lineCount > 0)
                {
                    char * text = rec->lines[0];
                    for (int j = 0; j < rec->lineCount; ++j)
                    {
                        dword font = (m_selected == nodeIdx) ? (dword)m_font
                                                             : (dword)m_fontShadow;
                        m_api->v88(font);
                        if (m_selected == nodeIdx)
                        {
                            if (m_fontShadowFlag)
                            {
                                m_api->v90(0, 0, 0);
                                m_api->v94((dword)(int)(leftF + 1.0f),
                                           (dword)(int)(yBase + 1.0f -
                                                        m_scroll + lineOff),
                                           text);
                            }
                            dword col = g_colorOurSpeechNormal;
                            m_api->v90(col, col >> 8, col >> 16);
                        }
                        else
                        {
                            m_api->v90(0, 0, 0);
                        }
                        m_api->v94((dword)(int)leftF,
                                   (dword)(int)(yBase - m_scroll + lineOff),
                                   text);
                        lineOff += lineHeight;
                        text += 0x180;
                    }
                }
                contentY += node->m_height;
                node++;
                rec++;
            }
        }
    }

    if (scrolled && !m_scrollAmount)
    {
        dword col = m_hoverPrev ? g_colorOurSpeechActive
                                : g_colorOurSpeechNormal;
        m_showPrev = 1;
        m_api->v88((dword)m_font);
        m_api->v22(0);
        m_api->v90(col, col >> 8, col >> 16);
        m_api->v94((dword)m_btnPrev.left,
                   (dword)(int)((double)m_btnPrev.top + (double)m_slide),
                   m_dtPrevText);
    }
    return 1;
}

void DIALOG_TERMINAL::UpdateSlide(dword delta)
{
    long state = m_slideState;
    if (!state)
        return;
    int notify = 0;
    float maxSlide = (float)((double)m_screenH * 0.24);
    if (state <= 0)
    {
        float v = (float)((double)(unsigned int)delta * (double)maxSlide /
                          (double)m_slideDuration + (double)m_slide);
        m_slide = v;
        if (v > maxSlide)
        {
            m_slide = maxSlide;
            m_slideState = 0;
            notify = 1;
            DT_CMD_OF(m_api)(m_api, 12, 0, m_04, 0);
        }
    }
    else
    {
        float v = (float)((double)m_slide - (double)(unsigned int)delta *
                          (double)maxSlide / (double)m_slideDuration);
        m_slide = v;
        if (v < 0.0f)
        {
            m_slide = 0.0f;
            m_slideState = 0;
        }
    }

    dword desc[25];
    memcpy(desc, m_api->v75(0), 0x61);
    desc[0] = 1;
    float y = (float)((double)m_screenH - (double)m_screenH * 0.24 +
                      (double)m_slide);
    desc[15] = (dword)(int)(y + 1.0);
    if (notify)
    {
        int size[2];
        m_api->v29(size);
        desc[15] = (dword)size[1];
    }
    if ((int)desc[15] > m_screenH)
        desc[15] = (dword)m_screenH;
    m_api->v71(0, desc);
    Layout(m_slide);
}

dword DIALOG_TERMINAL::Realize(dword delta)
{
    if (m_69518)
        m_scroll = (float)((double)m_scroll -
                    (double)(unsigned int)delta * 0.1f);
    if (m_6951C)
        m_scroll = (float)((double)m_scroll +
                    (double)(unsigned int)delta * 0.1f);
    UpdateSlide(delta);

    long amount = m_scrollAmount;
    if (amount > 0)
    {
        long rem = (long)delta + m_scrollRemainder;
        m_scrollRemainder = rem;
        long step = rem / 8;
        if (step > 0)
        {
            if (step > amount)
                step = amount;
            m_scroll = (float)((double)m_scroll + (double)step);
            m_scrollRemainder = rem - 8 * step;
            m_scrollAmount = amount - step;
        }
    }
    long amount2 = m_scrollAmount;
    if (amount2 < 0)
    {
        long rem = m_scrollRemainder - (long)delta;
        m_scrollRemainder = rem;
        long step = rem / 8;
        if (step < 0)
        {
            if (step < amount2)
                step = amount2;
            m_scrollAmount = amount2 - step;
            m_scroll = (float)((double)m_scroll + (double)step);
            m_scrollRemainder = rem - 8 * step;
            if (m_scroll <= 0.0f)
            {
                m_scroll = 0.0f;
                m_scrollAmount = 0;
            }
        }
    }
    return 0;
}

dword DIALOG_TERMINAL::f4(dword a, dword b)
{
    PushStates();
    Render((long)&m_header, -1);
    for (int i = 0; i < 3; ++i)
    {
        if (!m_stateStatus[i])
            m_service->v27(m_stateIds[i], m_oldStates[i]);
    }
    return 0;
}

dword DIALOG_TERMINAL::f5(dword msg, dword wparam, dword lparam)
{
    if (msg > 0x202)
    {
        if (msg != 0x20A)
            return 0;
    }
    else if (msg == 0x202)
    {
        long x = (unsigned short)LOWORD(lparam);
        long y = (unsigned short)HIWORD(lparam);
        POINT pt;
        pt.x = x;
        pt.y = y;
        m_69518 = 0;
        m_6951C = 0;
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
        DT_NODE * node = &m_nodes[0];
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
    else if (msg == 0x100)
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
                long page = (m_textRect.bottom - m_textRect.top) /
                            m_lineHeight;
                m_scrollRemainder = 0;
                m_scrollAmount = -(m_lineHeight * page);
            }
            return 0;
        case 13:
        case 32:
            if (m_showNext)
            {
                long page = (m_textRect.bottom - m_textRect.top) /
                            m_lineHeight;
                m_scrollRemainder = 0;
                m_scrollAmount = m_lineHeight * page;
                return 0;
            }
            if (m_selected < 0)
                return 0;
            SelectLink(m_recordId, m_selected);
            return 0;
        case 34:
            if (!m_showNext)
                return 0;
            {
                long page = (m_textRect.bottom - m_textRect.top) /
                            m_lineHeight;
                m_scrollRemainder = 0;
                m_scrollAmount = m_lineHeight * page;
            }
            return 0;
        case 40:
            if (m_showNext)
            {
                long page = (m_textRect.bottom - m_textRect.top) /
                            m_lineHeight;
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
    else if (msg != 0x200)
    {
        return 0;
    }

    long x = (unsigned short)LOWORD(lparam);
    long y = (unsigned short)HIWORD(lparam);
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
                DT_NODE * node = &m_nodes[0];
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

int DIALOG_TERMINAL::WrapText(const char * text, int index)
{
    char line[1024];
    char Source[8192];
    line[0] = 0;
    int lines = 0;
    if (!text || index < 0)
        return 0;
    memset(Source, 0, sizeof(Source));
    strcpy(Source, text);
    DT_LINE_RECORD * rec = &m_lines[index];
    memset(rec, 0, sizeof(DT_LINE_RECORD));
    strncpy(rec->lines[0], Source, 0x180);
    int width = m_textRect.right - m_textRect.left;
    char * p = Source;
    char * dest = rec->lines[1];
    char * term = rec->lines[0];
    while (1)
    {
        int used = 0;
        line[0] = 0;
        int count = 0;
        if (width > 0)
        {
            while (1)
            {
                char c = *p;
                if (c == 13 || c == 10 || !c)
                {
                    ++p;
                    break;
                }
                used += m_charWidths[(byte)*p++];
                ++count;
                if (used >= width)
                    break;
            }
        }
        char * q = p;
        int n2 = count;
        int needTrim = 0;
        if (count <= 0)
        {
            needTrim = 1;
        }
        else
        {
            while (1)
            {
                char c = *(q - 1);
                if (!c)
                    break;
                if ((c >= 'A' && c <= 'Z') ||
                    (c >= 'a' && c <= 'z') ||
                    (c >= '0' && c <= '9') ||
                    (byte)c >= 0xC0)
                {
                }
                else if (!strchr(g_punctuation, c))
                {
                    break;
                }
                used -= m_charWidths[(byte)*q];
                --q;
                --n2;
                if (n2 <= 0)
                {
                    needTrim = 1;
                    break;
                }
            }
            if (!needTrim)
            {
                p = q;
                count = n2;
            }
        }
        if (needTrim)
        {
            while (used > width)
            {
                used -= m_charWidths[(byte)*p];
                if (used <= width && *p == ' ')
                    break;
                --p;
                --count;
            }
        }
        while (strlen(p) > 0 && *p == ' ')
            ++p;
        if (line[strlen(line) - 1] == 13)
            --count;
        if (line[strlen(line) - 1] == 10)
            --count;
        strncpy(dest, p, 0x180);
        term[count] = 0;
        rec->lineCount++;
        ++lines;
        dest += 0x180;
        term += 0x180;
        if (!strlen(p))
            return lines;
    }
}

int DIALOG_TERMINAL::LoadDialog(int index, const char * name)
{
    m_25D34 = 0;
    m_25D38 = 0;
    if (index < 0)
    {
        if (!m_text.SelectRecord(name))
            return 0;
    }
    else
    {
        if (!m_text.SelectIndex(index))
            return 0;
    }
    memset(&m_lines[0], 0, sizeof(m_lines));
    m_selected = 0;
    m_scroll = 0.0f;
    if (!m_text.m_recordTitle)
        m_header.m_text = g_noTextData;
    else
        m_header.m_text = m_text.m_recordTitle;
    if (!m_header.m_text)
        return 0;
    int lines = WrapText(m_header.m_text, 0);
    m_header.m_height = (int)((double)lines * (double)m_lineHeight + 3.0f);
    m_contentHeight = m_header.m_height;
    m_header.m_rect = m_rectF8;
    m_nodeCount = m_text.m_linkCount;
    if (m_text.m_linkCount > 0)
    {
        DT_LINK * link = &m_text.m_links[0];
        DT_NODE * node = &m_nodes[0];
        int idx = 1;
        for (int i = 0; i < m_text.m_linkCount; ++i)
        {
            node->m_text = link->m_title;
            if (!node->m_text)
                node->m_text = g_noTextData;
            if (!node->m_text)
                return 0;
            char Buffer[260];
            sprintf(Buffer, g_fmtNumDot, idx, node->m_text);
            while (strlen(Buffer) && Buffer[strlen(Buffer) - 1] < 32)
                Buffer[strlen(Buffer) - 1] = 0;
            int h = WrapText(Buffer, idx) * m_lineHeight;
            node->m_height = h;
            m_contentHeight += h;
            idx++;
            link++;
            node++;
        }
    }
    m_recordId = index;
    m_nodeCount = m_text.m_linkCount;
    return 1;
}

void DIALOG_TERMINAL::SelectLink(int a, int linkIndex)
{
    (void)a;
    const char * out;
    int res = m_text.GetLink(linkIndex, &out);
    if (out && *out)
    {
        char text[256];
        strcpy(text, out);
        DT_EVENT_OF(m_event)(m_event, 0x323, 5, m_04, g_fmtS,
                             strlen(text) + 1, text);
        DT_EVENT_OF(m_event)(m_event, 0xBD0, 5, m_04, 0);
    }
    if (!res)
    {
        m_slideState = -1;
        m_slideDuration = 500;
        dword v = m_api->v66(m_04, g_lSelect, (dword)m_dialogId);
        DT_CMD_OF(m_api)(m_api, 2010, v);
        DT_EVENT_OF(m_event)(m_event, 2010, 5, m_04, res);
        DT_EVENT_OF(m_api)(m_api, 32, res, m_04, res);
        DT_EVENT_OF(m_event)(m_event, 32, 5, m_04, res);
    }
    else
    {
        LoadDialog(-1, m_text.m_recordName);
    }
}
