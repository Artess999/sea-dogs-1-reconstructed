#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "STATUS.h"
#include "ui_2d.h"

CLogBook::CLogBook()
{
    m_questText = 0;
    m_wrapper = 0;
}

CLogBook::~CLogBook()
{
    UI_2D *wrapper = m_wrapper;
    if (wrapper)
    {
        wrapper->ReleaseWidgets();
        ::operator delete(wrapper);
    }
    if (m_questText)
        free(m_questText);
}

#pragma inline_depth(0)

void CLogBook::Init()
{
    try
    {
        m_wrapper = new UI_2D(g_api, 0);
        m_backgroundSurface = LoadTextureName(g_path->GetString("LogBook", "background"), g_texturePath);
        m_offsetX = 0;
        m_offsetY = 0;
        m_wrapper->SetViewport(0, 0);
        m_screenRect = g_screenRect;
        m_canvasSurface = CreateSurface(&m_screenRect);
        dword copySurface = CreateSurface(&m_screenRect);
        BlitImageRect((int)copySurface, m_backgroundSurface, &g_screenRect, 0);
        g_api2d->ReleaseSprite(m_backgroundSurface);
        m_backgroundSurface = (int)copySurface;

        STATUS_CreateButton("SStuff", "lb_Chest", m_backgroundSurface, 4, 0, 0x0F, (int)CLogBook::ButtonCallback, this,
                            &m_buttons[4], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_Stuff", m_backgroundSurface, 1, 0, 0x0F, (int)CLogBook::ButtonCallback, this,
                            &m_buttons[1], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_Goods", m_backgroundSurface, 2, 0, 0x0F, (int)CLogBook::ButtonCallback, this,
                            &m_buttons[2], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_Ship", m_backgroundSurface, 3, 0, 0x0F, (int)CLogBook::ButtonCallback, this,
                            &m_buttons[3], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_Logbook", m_backgroundSurface, 5, 0, 0x0F, (int)CLogBook::ButtonCallback,
                            this, &m_buttons[5], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_Exit", m_backgroundSurface, 0, 0, 0x0F, (int)CLogBook::ButtonCallback, this,
                            &m_buttons[0], m_wrapper);
        ((CButton *)m_buttons[5].m_control)->SetEnabledState(0);
        STATUS_DrawFrame("Common", "vignette_main", m_backgroundSurface);
        STATUS_CreateButton("LogBook", "lb_Next", m_backgroundSurface, 6, 0, 0x0F, (int)CLogBook::ButtonCallback, this,
                            &m_buttons[6], m_wrapper);
        STATUS_CreateButton("LogBook", "lb_Prev", m_backgroundSurface, 7, 0, 0x0F, (int)CLogBook::ButtonCallback, this,
                            &m_buttons[7], m_wrapper);

        CButton *next = (CButton *)m_buttons[6].m_control;
        CButton *prev = (CButton *)m_buttons[7].m_control;
        next->m_flags |= 0x10;
        prev->m_flags |= 0x10;
        strcpy(next->m_title, "page1");
        strcpy(prev->m_title, "page1");

        g_path->GetKey("SStuff", "s_Loyal", m_marqueText[MARQUE_LOYAL]);
        g_path->GetKey("SStuff", "s_Neutral", m_marqueText[MARQUE_NEUTRAL]);
        g_path->GetKey("SStuff", "s_Hostile", m_marqueText[MARQUE_HOSTILE]);
        g_path->GetKey("SStuff", "s_Accepted", m_marqueText[MARQUE_ACCEPTED]);
        g_path->GetKey("SStuff", "s_NotAccepted", m_marqueText[MARQUE_NOT_ACCEPTED]);

        char buffer[256];
        for (int i = 0; i < (int)(STATUS_LOG_LABEL_COUNT); ++i)
        {
            sprintf(buffer, "s_Nation%d", i);
            STATUS_CreateLabel("LogBook", buffer, m_canvasSurface, &m_labels[i], 0, 0, 1, 0);
        }

        m_editPage1 = STATUS_CreateEdit("LogBook", "EditPage1", m_backgroundSurface, 0, (int)CLogBook::EditHelpCallback,
                                        this, m_wrapper);
        m_editPage1->SetInputEnabled(0);
        m_editPage2 = STATUS_CreateEdit("LogBook", "EditPage2", m_backgroundSurface, 0, (int)CLogBook::EditHelpCallback,
                                        this, m_wrapper);
        m_editPage2->SetInputEnabled(0);

        STATUS_CreateText("LogBook", "title0", m_backgroundSurface, &m_titles[0]);
        for (int j = 1; j < (int)(STATUS_TITLE_COUNT); ++j)
        {
            sprintf(buffer, "title%d", j);
            if (!STATUS_CreateText("LogBook", buffer, m_backgroundSurface, &m_titles[j]))
                break;
        }

        g_path->GetRectEx("LogBook", "rect_spanish", &m_nationRects[0], g_scaleXBase, g_scaleYBase);
        g_path->GetRectEx("LogBook", "rect_english", &m_nationRects[1], g_scaleXBase, g_scaleYBase);
        g_path->GetRectEx("LogBook", "rect_france", &m_nationRects[2], g_scaleXBase, g_scaleYBase);
        g_path->GetRectEx("LogBook", "rect_pirate", &m_nationRects[3], g_scaleXBase, g_scaleYBase);
        g_path->GetRectEx("LogBook", "rect_civil", &m_nationRects[4], g_scaleXBase, g_scaleYBase);
        STATUS_GetIniRect("LogBook", "ramka", -1, 0, 0, m_backgroundSurface, 0);
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCLogBookInit);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCLogBookInit);
        throw;
    }
}

#pragma inline_depth()

void CLogBook::Start()
{
    try
    {
        if (!m_initialized)
        {
            Init();
            m_initialized = 1;
        }
        if (m_questText)
            free(m_questText);
        m_questText = LoadFile("RESOURCE\\QUESTS\\english.qst");
        ListPages(m_questText);
        m_firstLine = (m_lineCount > 0) ? m_lineCount + STATUS_LOG_LAST_PAGE_OFFSET : 0;
        SetCurrentQuest(0);
        NewPage(0);
        BlitImageAuto(m_canvasSurface, m_backgroundSurface, 0, 0, 0);
        m_wrapper->SetModal(0);
        m_wrapper->Reset();
        m_rebuild = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCLogBookStart);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCLogBookStart);
        throw;
    }
}

char *CLogBook::LoadFile(char *filename)
{
    HANDLE fileHandle =
        CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (fileHandle == INVALID_HANDLE_VALUE)
        return 0;
    DWORD size = GetFileSize(fileHandle, 0);
    if (!size)
        return 0;

    char *raw = (char *)malloc(size);
    char *out = (char *)malloc(size);
    DWORD read;
    ReadFile(fileHandle, raw, size, &read, 0);
    CloseHandle(fileHandle);

    char *src = raw;
    char *dst = out;
    while (size > 0)
    {
        if ((*src == '\n' && src[1] == '\r') || (*src == '\r' && src[1] == '\n'))
        {
            src += STATUS_LOG_LINEBREAK_PAIR_LENGTH;
            size -= STATUS_LOG_LINEBREAK_PAIR_LENGTH;
            *dst++ = '\r';
        }
        else if (*src == '\n' || *src == '\r')
        {
            src++;
            size--;
            *dst++ = '\r';
        }
        else
        {
            *dst++ = *src;
            src++;
            size--;
        }
    }
    *dst = 0;
    free(raw);
    return out;
}

void CLogBook::ListPages(char *t)
{
    try
    {
        if (!t)
            return;
        int fontId = g_uiFont->GetFontId(m_editPage1->m_fontName, m_editPage1->m_fontSize);
        if (fontId < 0)
            return;

        int linesPerPage;
        int maxWidth;
        int linesLeft;
        FONT_GLYPH *glyphs;
        char *scan = t;
        linesPerPage = m_editPage1->m_visibleLines;
        maxWidth = 2 * (m_editPage1->m_rect.right - m_editPage1->m_rect.left) - STATUS_LOG_WRAP_MARGIN;
        linesLeft = linesPerPage;
        glyphs = g_uiFont->m_fonts[fontId].glyphs;
        m_lineCount = 0;
        m_lines[0] = t;

        while (m_lineCount < 0x3FFF)
        {
            int lineWidth = 0;
            int charCount = 0;
            for (; lineWidth < maxWidth; ++charCount)
            {
                char ch = *scan;
                if (!ch)
                    break;
                if (ch == 13 || ch == 10)
                {
                    ++scan;
                    break;
                }
                lineWidth += glyphs[(unsigned char)*scan++].cx;
            }

            char *breakScan = scan;
            int breakCount = charCount;
            if (*scan)
            {
                while (breakCount > 0)
                {
                    if (!IsEditCharAllowed((unsigned char)*(breakScan - 1)))
                        break;
                    lineWidth -= glyphs[(unsigned char)*breakScan].cx;
                    --breakScan;
                    --breakCount;
                }
                if (breakCount > 0)
                {
                    scan = breakScan;
                    charCount = breakCount;
                }
                else
                {
                    while (charCount && lineWidth > maxWidth)
                    {
                        lineWidth -= glyphs[(unsigned char)*scan].cx;
                        --charCount;
                        --scan;
                    }
                }
            }
            while (*scan == ' ')
                ++scan;

            --linesLeft;
            if (!linesLeft)
            {
                linesLeft = linesPerPage;
                ++m_lineCount;
                m_lines[m_lineCount] = scan;
            }
            if (!*scan)
            {
                if (linesLeft != linesPerPage)
                    ++m_lineCount;
                m_lines[m_lineCount] = scan;
                break;
            }
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCLogBookListPages);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCLogBookListPages);
        throw;
    }
}

BOOL CLogBook::Realize()
{
    try
    {
        if (m_rebuild)
        {
            BlitImageAuto(m_canvasSurface, m_backgroundSurface, 0, 0, 0);
            m_wrapper->Reset();
            dword *flags = g_player->m_pointers.m_pMarqueStates;
            if (flags)
            {
                for (int i = 0; i < (int)(STATUS_LOG_LABEL_COUNT); ++i)
                {
                    if (i == NATION_PIRATE)
                        continue;
                    int state = flags[i];
                    STATUS_DrawText(g_uiFont, m_labels[i].m_fontName, m_labels[i].m_fontSize, m_canvasSurface,
                                    m_labels[i].m_x, m_labels[i].m_y, m_labels[i].m_flags, 0, m_labels[i].m_color,
                                    m_marqueText[state]);
                }
            }
            m_rebuild = 0;
            m_redraw = 1;
        }
        if (m_redraw)
        {
            DrawImageRect(m_canvasSurface, m_offsetX, m_offsetY, 0);
        }
        m_redraw = 0;
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCLogBookRealize);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCLogBookRealize);
        throw;
    }
}

BOOL CLogBook::Execute(DWORD DeltaTime)
{
    try
    {
        POINT point;
        GetCursorPoint(&point);
        if (!m_questText)
        {
            ((CButton *)m_buttons[7].m_control)->SetEnabledState(0);
            ((CButton *)m_buttons[6].m_control)->SetEnabledState(0);
        }
        m_wrapper->ProcessEvent(&point, 0x113, DeltaTime, 0);
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCLogBookExecute);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCLogBookExecute);
        throw;
    }
}

BOOL CLogBook::ProcessMessage(DWORD iMsg, DWORD wParam, DWORD lParam)
{
    try
    {
        POINT point;
        GetCursorPoint(&point);
        if (iMsg == WM_KEYDOWN && wParam == VK_ESCAPE)
            STATUS_SwitchScreen(0x0A);
        m_wrapper->ProcessEvent(&point, iMsg, wParam, lParam);
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCLogBookProcessMessage);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCLogBookProcessMessage);
        throw;
    }
}

void CLogBook::NewPage(long delta)
{
    try
    {
        if (!m_questText)
            return;

        m_firstLine += delta;
        if (m_lineCount <= 0)
        {
            ((CButton *)m_buttons[7].m_control)->SetEnabledState(0);
            ((CButton *)m_buttons[6].m_control)->SetEnabledState(0);
            m_editPage2->SetText(g_logbookEmptyText);
            return;
        }

        if (m_firstLine < 0)
            m_firstLine = 0;
        if (m_firstLine > m_lineCount - 2)
            m_firstLine = ((m_lineCount - 1) / 2) * 2;

        char buffer[0x10000];
        strncpy(buffer, m_lines[m_firstLine], m_lines[m_firstLine + 1] - m_lines[m_firstLine]);
        buffer[m_lines[m_firstLine + 1] - m_lines[m_firstLine]] = 0;
        m_editPage1->SetText(buffer);

        if (m_firstLine + 2 <= m_lineCount)
        {
            strncpy(buffer, m_lines[m_firstLine + 1], m_lines[m_firstLine + 2] - m_lines[m_firstLine + 1]);
            buffer[m_lines[m_firstLine + 2] - m_lines[m_firstLine + 1]] = 0;
            m_editPage2->SetText(buffer);
        }
        else
        {
            m_editPage2->SetText(g_logbookNoPageText);
        }

        ((CButton *)m_buttons[7].m_control)->SetEnabledState(m_firstLine > 0);
        ((CButton *)m_buttons[6].m_control)->SetEnabledState(m_firstLine < m_lineCount - 2);
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCLogBookNewPage);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCLogBookNewPage);
        throw;
    }
}

void __fastcall CLogBook::ButtonCallback(CButton *b, char *Temp)
{
    try
    {
        CLogBook *self = (CLogBook *)Temp;
        int clicked = (b->m_result == 1);
        int dragStep = b->m_dragStep;
        b->m_dragStep = 0;
        b->m_result = 0;

        BlitImageAuto(self->m_canvasSurface, self->m_buttons[b->m_id].m_surfaces[b->m_state], b->m_rect.left,
                      b->m_rect.top, 1);

        if (clicked || dragStep)
        {
            switch (b->m_id)
            {
                case 0:
                    STATUS_SwitchScreen(0x0A);
                    break;
                case 6:
                    if (dragStep)
                        self->NewPage(2 * dragStep);
                    break;
                case 7:
                    if (dragStep)
                        self->NewPage(-2 * dragStep);
                    break;
                case 2:
                    STATUS_SwitchScreen(1);
                    break;
                case 4:
                    STATUS_SwitchScreen(3);
                    break;
                case 1:
                    STATUS_SwitchScreen(0);
                    break;
                case 3:
                    STATUS_SwitchScreen(2);
                    break;
                default:
                    break;
            }
        }
        self->m_redraw = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCLogBookButtonCallback);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCLogBookButtonCallback);
        throw;
    }
}

void __fastcall CLogBook::EditHelpCallback(CEdit *e, char *Temp)
{
    try
    {
        CLogBook *self = (CLogBook *)Temp;
        self->m_redraw = 1;
        RECT rect = e->m_rect;
        rect.right = (int)(g_editHelpExtraWidth * g_scaleXBase + rect.right);
        BlitRect(self->m_canvasSurface, self->m_backgroundSurface, &rect, 0, 0, 0);

        g_uiFont->m_hasAvg = 1;
        g_uiFont->m_avgR = 0xEF;
        g_uiFont->m_avgG = 0xDE;
        g_uiFont->m_avgB = 0xB5;

        char buffer[1024];
        for (int i = e->m_topLine; i < e->m_visibleLines + e->m_topLine; ++i)
        {
            if (i >= e->m_lineCount)
                continue;
            int length = e->m_lines[i].count;
            if (length > 0x3FF)
                length = 0x3FF;
            strncpy(buffer, e->m_lines[i].start, length);
            buffer[length] = 0;
            STATUS_DrawText(g_uiFont, e->m_fontName, e->m_fontSize, self->m_canvasSurface, e->m_rect.left,
                            e->m_rect.top + (i - e->m_topLine) * e->m_lineHeight, 0, 1, e->m_color, "%s", buffer);
        }
        g_uiFont->m_hasAvg = 0;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCLogBookEditHelpCallback);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCLogBookEditHelpCallback);
        throw;
    }
}
