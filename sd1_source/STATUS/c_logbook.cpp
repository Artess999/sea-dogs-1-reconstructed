#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "STATUS.h"

// 0x100015F0
CLogBook::CLogBook()
{
    m_initialized = 0;
    m_stopRequested = 1;
    m_backgroundSurface = -1;
    m_canvasSurface = -1;
    m_redraw = 1;
    unk_40 = 0;
    m_canBringToFront = 0;
    m_modal = 0;
    unk_5C = 0;
    m_rebuild = 1;
    m_questText = 0;
    m_wrapper = 0;
}

// 0x10001680
CLogBook::~CLogBook()
{
    if (m_wrapper)
    {
        m_wrapper->ReleaseWidgets();
        ::operator delete(m_wrapper);
    }
    if (m_questText)
        free(m_questText);
}

// 0x100016C0
dword CLogBook::Init()
{
    try
    {
        m_wrapper = new STATUS_UI_WRAPPER(g_api, 0);
        m_backgroundSurface = LoadTextureName(g_path->GetString(g_strLogBook, g_strBackground), g_scratchBuffer);
        m_offsetX = 0;
        m_offsetY = 0;
        m_wrapper->SetCallback(0, 0);
        m_screenRect = g_screenRect;
        m_canvasSurface = CreateSurface(&m_screenRect);
        dword copySurface = CreateSurface(&m_screenRect);
        BlitImageRect((int)copySurface, m_backgroundSurface, &g_screenRect, 0);
        g_api2d->ReleaseSprite(m_backgroundSurface);
        m_backgroundSurface = (int)copySurface;

        STATUS_CreateButton(g_strSStuff, g_strLbChest, m_backgroundSurface, 4, 0, 0x0F, (int)CLogBook::ButtonCallback,
                            this, &m_buttons[4], m_wrapper);
        STATUS_CreateButton(g_strSStuff_0, g_strLbStuff, m_backgroundSurface, 1, 0, 0x0F, (int)CLogBook::ButtonCallback,
                            this, &m_buttons[1], m_wrapper);
        STATUS_CreateButton(g_strSStuff_1, g_strLbGoods, m_backgroundSurface, 2, 0, 0x0F, (int)CLogBook::ButtonCallback,
                            this, &m_buttons[2], m_wrapper);
        STATUS_CreateButton(g_strSStuff_2, g_strLbShip, m_backgroundSurface, 3, 0, 0x0F, (int)CLogBook::ButtonCallback,
                            this, &m_buttons[3], m_wrapper);
        STATUS_CreateButton(g_strSStuff_3, g_strLbLogbook, m_backgroundSurface, 5, 0, 0x0F,
                            (int)CLogBook::ButtonCallback, this, &m_buttons[5], m_wrapper);
        STATUS_CreateButton(g_strSStuff_4, g_strLbExit, m_backgroundSurface, 0, 0, 0x0F, (int)CLogBook::ButtonCallback,
                            this, &m_buttons[0], m_wrapper);
        ((CButton *)m_buttons[5].m_control)->SetState(0);
        STATUS_DrawFrame(g_strCommon, g_strVignetteMain, m_backgroundSurface);
        STATUS_CreateButton(g_strLogBook_0, g_strLbNext, m_backgroundSurface, 6, 0, 0x0F, (int)CLogBook::ButtonCallback,
                            this, &m_buttons[6], m_wrapper);
        STATUS_CreateButton(g_strLogBook_1, g_strLbPrev, m_backgroundSurface, 7, 0, 0x0F, (int)CLogBook::ButtonCallback,
                            this, &m_buttons[7], m_wrapper);

        CButton *next = (CButton *)m_buttons[6].m_control;
        CButton *prev = (CButton *)m_buttons[7].m_control;
        next->m_flags |= 0x10;
        prev->m_flags |= 0x10;
        strcpy(next->m_title, g_strPage1);
        strcpy(prev->m_title, g_strPage1_0);

        g_path->GetValue(g_strSStuff_5, g_strKeyLoyal, m_textKeyName);
        g_path->GetValue(g_strSStuff_6, g_strKeyNeutral, m_textNeutral);
        g_path->GetValue(g_strSStuff_7, g_strKeyHostile, m_textHostile);
        g_path->GetValue(g_strSStuff_8, g_strKeyAccepted, m_textAccepted);
        g_path->GetValue(g_strSStuff_9, g_strKeyNotAccepted, m_textNotAccepted);

        char buffer[256];
        for (int i = 0; i < 4; ++i)
        {
            sprintf(buffer, g_strFormatNationKey, i);
            STATUS_CreateLabel(g_strLogBook_2, buffer, m_backgroundSurface, &m_labels[i], 0, 0, 1, 0);
        }

        m_editPage1 = STATUS_CreateEdit(g_strLogBook_3, g_strEditPage1, m_backgroundSurface, 0,
                                        (int)CLogBook::EditHelpCallback, this, m_wrapper);
        m_editPage1->SetScrollOffset(0);
        m_editPage2 = STATUS_CreateEdit(g_strLogBook_4, g_strEditPage2, m_backgroundSurface, 0,
                                        (int)CLogBook::EditHelpCallback, this, m_wrapper);
        m_editPage2->SetScrollOffset(0);

        STATUS_CreateText(g_strLogBook_5, g_strTitle0, m_backgroundSurface, &m_titles[0]);
        for (int j = 1; j < 0x40; ++j)
        {
            sprintf(buffer, g_strTitleD, j);
            if (!STATUS_CreateText(g_strLogBook_6, buffer, m_backgroundSurface, &m_titles[j]))
                break;
        }

        g_path->GetRectEx(g_strLogBook_7, g_strRectSpanish, (int *)&m_nationRects[0], g_scaleXBase, g_scaleYBase);
        g_path->GetRectEx(g_strLogBook_8, g_strRectEnglish, (int *)&m_nationRects[1], g_scaleXBase, g_scaleYBase);
        g_path->GetRectEx(g_strLogBook_9, g_strRectFrance, (int *)&m_nationRects[2], g_scaleXBase, g_scaleYBase);
        g_path->GetRectEx(g_strLogBook_10, g_strRectPirate, (int *)&m_nationRects[3], g_scaleXBase, g_scaleYBase);
        g_path->GetRectEx(g_strLogBook_11, g_strRectCivil, (int *)&m_nationRects[4], g_scaleXBase, g_scaleYBase);
        STATUS_GetIniRect(g_strLogBook_12, g_strRamka, -1, 0, 0, m_backgroundSurface, 0);
        return 0;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace(g_strLogCLogBookInit);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCLogBookInit);
        throw;
    }
}

// 0x10001C90
dword CLogBook::Start()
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
        m_questText = LoadQuestText(g_strResourceQuestsEnglishQst);
        ListPages(m_questText);
        m_firstLine = (m_lineCount > 0) ? m_lineCount + 0x14 : 0;
        SetCurrentQuest(0);
        NewPage(0);
        BlitImageAuto(m_canvasSurface, m_backgroundSurface, 0, 0, 0);
        m_wrapper->SetModal(0);
        m_wrapper->UpdateAll();
        m_rebuild = 1;
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace(g_strLogCLogBookStart);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCLogBookStart);
        throw;
    }
}

// 0x10001E50
char *CLogBook::LoadQuestText(const char *name)
{
    HANDLE h = CreateFileA(name, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    DWORD size = GetFileSize(h, 0);
    if (!size)
        return 0;

    char *raw = (char *)malloc(size);
    char *out = (char *)malloc(size);
    DWORD read = 0;
    ReadFile(h, raw, size, &read, 0);
    CloseHandle(h);

    char *src = raw;
    char *dst = out;
    unsigned int remaining = size;
    while (remaining > 0)
    {
        char ch = *src;
        if ((ch == '\n' && src[1] == '\r') || (ch == '\r' && src[1] == '\n'))
        {
            src += 2;
            remaining -= 2;
        }
        else if (ch == '\n' || ch == '\r')
        {
            src++;
            remaining--;
        }
        else
        {
            *dst++ = ch;
            src++;
            remaining--;
            continue;
        }
        *dst++ = '\r';
    }
    *dst = 0;
    free(raw);
    return out;
}

// 0x10001F20
void CLogBook::ListPages(char *text)
{
    try
    {
        if (!text)
            return;
        int fontId = g_uiFont->GetFontId(m_editPage1->m_fontName, m_editPage1->m_fontSize);
        if (fontId < 0)
            return;

        m_lineCount = 0;
        m_lines[0] = text;
        int linesPerPage = m_editPage1->m_visibleLines;
        int widthMax = 2 * (m_editPage1->m_rect.right - m_editPage1->m_rect.left) - 0x14;
        STATUS_GLYPH *glyphs = g_uiFont->m_fonts[fontId].glyphs;
        int linesLeft = linesPerPage;
        char *cursor = text;

        while (m_lineCount < 0x3FFF)
        {
            int lineWidth = 0;
            int count = 0;
            while (lineWidth < widthMax)
            {
                unsigned char ch = (unsigned char)*cursor;
                if (!ch)
                    break;
                if (ch == 0x0D || ch == 0x0A)
                {
                    cursor++;
                    break;
                }
                lineWidth += glyphs[ch].cx;
                cursor++;
                count++;
            }

            if (*cursor != 0)
            {
                if (count > 0)
                {
                    char *backCursor = cursor;
                    int remain = count;
                    while (remain > 0)
                    {
                        if (!IsEditCharAllowed((unsigned char)*(backCursor - 1)))
                            break;
                        lineWidth -= glyphs[(unsigned char)*backCursor].cx;
                        backCursor--;
                        remain--;
                    }
                    if (remain > 0)
                    {
                        cursor = backCursor;
                        while (*cursor == ' ')
                            cursor++;
                    }
                    else
                    {
                        count = remain;
                        while (count > 0 && lineWidth > widthMax)
                        {
                            lineWidth -= glyphs[(unsigned char)*cursor].cx;
                            count--;
                            cursor--;
                        }
                        while (*cursor == ' ')
                            cursor++;
                    }
                }
                else
                {
                    while (*cursor == ' ')
                        cursor++;
                }
            }
            else
            {
                while (*cursor == ' ')
                    cursor++;
            }

            linesLeft--;
            if (linesLeft == 0)
            {
                linesLeft = linesPerPage;
                m_lineCount++;
                m_lines[m_lineCount] = cursor;
            }
            if (*cursor == 0)
            {
                if (linesLeft != linesPerPage)
                    m_lineCount++;
                m_lines[m_lineCount] = cursor;
                break;
            }
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace(g_strLogCLogBookListPages);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCLogBookListPages);
        throw;
    }
}

// 0x10002130
dword CLogBook::Realize()
{
    try
    {
        if (m_rebuild)
        {
            BlitImageAuto(m_canvasSurface, m_backgroundSurface, 0, 0, 0);
            m_wrapper->UpdateAll();
            dword *flags = g_player->m_pFlags;
            if (flags)
            {
                char *texts[5] = {m_textNeutral, m_textKeyName, m_textHostile, m_textAccepted, m_textNotAccepted};
                for (int i = 0; i < 4; ++i)
                {
                    if (i == 1)
                        continue;
                    STATUS_DrawText(g_uiFont, m_labels[i].m_fontName, m_labels[i].m_fontSize, m_canvasSurface,
                                    m_labels[i].m_x, m_labels[i].m_y, (char)m_labels[i].m_flags, 0, m_labels[i].m_color,
                                    texts[flags[i]]);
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
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace(g_strLogCLogBookRealize);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCLogBookRealize);
        throw;
    }
}

// 0x10002280
dword CLogBook::Execute(dword delta)
{
    try
    {
        POINT pt;
        GetCursorPoint(&pt);
        if (!m_questText)
        {
            ((CButton *)m_buttons[7].m_control)->SetState(0);
            ((CButton *)m_buttons[6].m_control)->SetState(0);
        }
        m_wrapper->ProcessMessage(&pt, 0x113, delta, 0);
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace(g_strLogCLogBookExecute);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCLogBookExecute);
        throw;
    }
}

// 0x10002370
dword CLogBook::ProcessMessage(dword iMsg, dword wParam, dword lParam)
{
    try
    {
        POINT pt;
        GetCursorPoint(&pt);
        if (iMsg == 0x100 && wParam == 0x1B)
            STATUS_SwitchScreen(0x0A);
        m_wrapper->ProcessMessage(&pt, iMsg, wParam, lParam);
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace(g_strLogCLogBookProcessMessage);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCLogBookProcessMessage);
        throw;
    }
}

// 0x10002440
dword CLogBook::NewPage(long delta)
{
    try
    {
        if (!m_questText)
            return 0;

        int cur = m_firstLine + (int)delta;
        m_firstLine = cur;
        if (m_lineCount <= 0)
        {
            ((CButton *)m_buttons[7].m_control)->SetState(0);
            ((CButton *)m_buttons[6].m_control)->SetState(0);
            m_editPage2->SetText(g_logbookEmptyText);
            return 0;
        }

        if (m_firstLine < 0)
            m_firstLine = 0;
        if (m_firstLine > m_lineCount - 2)
            m_firstLine = ((m_lineCount - 1) / 2) * 2;

        char buffer[0x10008];
        int idx = m_firstLine;
        int len = (int)(m_lines[idx + 1] - m_lines[idx]);
        strncpy(buffer, m_lines[idx], len);
        buffer[len] = 0;
        m_editPage1->SetText(buffer);

        if (m_firstLine + 2 <= m_lineCount)
        {
            int len2 = (int)(m_lines[m_firstLine + 2] - m_lines[m_firstLine + 1]);
            strncpy(buffer, m_lines[m_firstLine + 1], len2);
            buffer[len2] = 0;
            m_editPage2->SetText(buffer);
        }
        else
        {
            m_editPage2->SetText(g_logbookNoPageText);
        }

        int prevEnabled = (m_firstLine > 0) ? 1 : 0;
        ((CButton *)m_buttons[7].m_control)->SetState(prevEnabled);
        int nextEnabled = (m_firstLine < m_lineCount - 2) ? 1 : 0;
        ((CButton *)m_buttons[6].m_control)->SetState(nextEnabled);
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace(g_strLogCLogBookNewPage);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCLogBookNewPage);
        throw;
    }
}

// 0x10002650
dword __fastcall CLogBook::ButtonCallback(CButton *button, CLogBook *self)
{
    try
    {
        int oldState = button->m_result;
        int clicked = (int)button->m_dragStep;
        button->m_dragStep = 0;
        button->m_result = 0;

        int id = button->m_id;
        int surface = self->m_buttons[id].m_surfaces[button->m_state];
        BlitImageAuto(self->m_canvasSurface, surface, button->m_rect.left, button->m_rect.top, 1);

        if (oldState == 1 || clicked)
        {
            switch (id)
            {
                case 0:
                    STATUS_SwitchScreen(0x0A);
                    break;
                case 1:
                    STATUS_SwitchScreen(0);
                    break;
                case 2:
                    STATUS_SwitchScreen(1);
                    break;
                case 3:
                    STATUS_SwitchScreen(2);
                    break;
                case 4:
                    STATUS_SwitchScreen(3);
                    break;
                case 6:
                    if (clicked)
                        self->NewPage(2 * clicked);
                    break;
                case 7:
                    if (clicked)
                        self->NewPage(-2 * clicked);
                    break;
                default:
                    break;
            }
        }
        self->m_redraw = 1;
        return 0;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace(g_strLogCLogBookButtonCallback);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCLogBookButtonCallback);
        throw;
    }
}

// 0x100027B0
dword __fastcall CLogBook::EditHelpCallback(CEdit *edit, CLogBook *self)
{
    try
    {
        RECT rc;
        rc.left = edit->m_rect.left;
        rc.top = edit->m_rect.top;
        rc.right = (int)((double)g_scaleXBase * 20.0 + (double)edit->m_rect.right);
        rc.bottom = edit->m_rect.bottom;
        self->m_redraw = 1;
        BlitRect(self->m_canvasSurface, self->m_backgroundSurface, &rc, 0, 0, 0);

        g_uiFont->m_hasAvg = 1;
        g_uiFont->m_avgR = 0xEF;
        g_uiFont->m_avgG = 0xDE;
        g_uiFont->m_avgB = 0xB5;

        char buffer[1024];
        int startLine = edit->m_topLine;
        int endLine = edit->m_visibleLines + edit->m_topLine;
        for (int i = startLine; i < endLine; ++i)
        {
            if (i >= edit->m_lineCount)
                continue;
            int len = edit->m_lines[i].count;
            if (len > 0x3FF)
                len = 0x3FF;
            strncpy(buffer, edit->m_lines[i].start, len);
            buffer[len] = 0;
            STATUS_DrawText(g_uiFont, edit->m_fontName, edit->m_fontSize, self->m_canvasSurface, edit->m_rect.left,
                            edit->m_rect.top + (i - edit->m_topLine) * edit->m_lineHeight, 0, 1, edit->m_color,
                            g_strFormatStr, buffer);
        }
        g_uiFont->m_hasAvg = 0;
        return 0;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace(g_strLogCLogBookEditHelpCallback);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCLogBookEditHelpCallback);
        throw;
    }
}
