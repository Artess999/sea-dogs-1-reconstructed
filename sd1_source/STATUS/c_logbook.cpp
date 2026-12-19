#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "STATUS.h"

// 0x100015F0
CLogBook::CLogBook()
{
    m_initialized = 0;
    m_flag14 = 1;
    m_surface4 = -1;
    m_surface8 = -1;
    unk_38 = 1;
    unk_40 = 0;
    unk_54 = 0;
    unk_58 = 0;
    unk_5C = 0;
    unk_3C = 1;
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
        m_surface4 = LoadTextureName(lpFileName->GetString(aLogbook, aBackground),
                                     ReturnedString);
        unk_18 = 0;
        unk_1C = 0;
        m_wrapper->SetCallback(0, 0);
        m_screenRect = g_screenRect;
        m_surface8 = CreateSurface(&m_screenRect);
        dword copySurface = CreateSurface(&m_screenRect);
        BlitImageRect((int)copySurface, m_surface4, &g_screenRect, 0);
        g_api2d->v08(m_surface4);
        m_surface4 = (int)copySurface;

        STATUS_CreateButton(aSstuff, aLbChest, m_surface4, 4, 0, 0x0F,
                            (int)CLogBook::ButtonCallback, this,
                            &m_buttons[4], m_wrapper);
        STATUS_CreateButton(aSstuff_0, aLbStuff, m_surface4, 1, 0, 0x0F,
                            (int)CLogBook::ButtonCallback, this,
                            &m_buttons[1], m_wrapper);
        STATUS_CreateButton(aSstuff_1, aLbGoods, m_surface4, 2, 0, 0x0F,
                            (int)CLogBook::ButtonCallback, this,
                            &m_buttons[2], m_wrapper);
        STATUS_CreateButton(aSstuff_2, aLbShip, m_surface4, 3, 0, 0x0F,
                            (int)CLogBook::ButtonCallback, this,
                            &m_buttons[3], m_wrapper);
        STATUS_CreateButton(aSstuff_3, aLbLogbook, m_surface4, 5, 0, 0x0F,
                            (int)CLogBook::ButtonCallback, this,
                            &m_buttons[5], m_wrapper);
        STATUS_CreateButton(aSstuff_4, aLbExit, m_surface4, 0, 0, 0x0F,
                            (int)CLogBook::ButtonCallback, this,
                            &m_buttons[0], m_wrapper);
        ((CButton *)m_buttons[5].m_control)->SetState(0);
        STATUS_DrawFrame(aCommon, aVignetteMain, m_surface4);
        STATUS_CreateButton(aLogbook_0, aLbNext, m_surface4, 6, 0, 0x0F,
                            (int)CLogBook::ButtonCallback, this,
                            &m_buttons[6], m_wrapper);
        STATUS_CreateButton(aLogbook_1, aLbPrev, m_surface4, 7, 0, 0x0F,
                            (int)CLogBook::ButtonCallback, this,
                            &m_buttons[7], m_wrapper);

        CButton * next = (CButton *)m_buttons[6].m_control;
        CButton * prev = (CButton *)m_buttons[7].m_control;
        next->m_28 |= 0x10;
        prev->m_28 |= 0x10;
        strcpy(next->m_title, aPage1);
        strcpy(prev->m_title, aPage1);

        lpFileName->GetValue(aSstuff_5, KeyName, m_textKeyName);
        lpFileName->GetValue(aSstuff_6, aSNeutral, m_textNeutral);
        lpFileName->GetValue(aSstuff_7, aSHostile, m_textHostile);
        lpFileName->GetValue(aSstuff_8, aSAccepted, m_textAccepted);
        lpFileName->GetValue(aSstuff_9, aSNotaccepted, m_textNotAccepted);

        char buffer[256];
        for (int i = 0; i < 4; ++i)
        {
            sprintf(buffer, Format, i);
            STATUS_CreateLabel(aLogbook_2, buffer, m_surface4, &m_labels[i],
                               0, 0, 1, 0);
        }

        m_editPage1 = STATUS_CreateEdit(aLogbook_3, aEditpage1, m_surface4, 0,
                                        (int)CLogBook::EditHelpCallback, this,
                                        m_wrapper);
        m_editPage1->SetScrollOffset(0);
        m_editPage2 = STATUS_CreateEdit(aLogbook_4, aEditpage2, m_surface4, 0,
                                        (int)CLogBook::EditHelpCallback, this,
                                        m_wrapper);
        m_editPage2->SetScrollOffset(0);

        STATUS_CreateText(aLogbook_5, aTitle0, m_surface4, &m_titles[0]);
        for (int j = 1; j < 0x40; ++j)
        {
            sprintf(buffer, aTitleD, j);
            if (!STATUS_CreateText(aLogbook_6, buffer, m_surface4, &m_titles[j]))
                break;
        }

        lpFileName->GetRectEx(aLogbook_7, aRectSpanish, (int *)&m_nationRects[0],
                              g_scaleXBase, g_scaleYBase);
        lpFileName->GetRectEx(aLogbook_8, aRectEnglish, (int *)&m_nationRects[1],
                              g_scaleXBase, g_scaleYBase);
        lpFileName->GetRectEx(aLogbook_9, aRectFrance, (int *)&m_nationRects[2],
                              g_scaleXBase, g_scaleYBase);
        lpFileName->GetRectEx(aLogbook_10, aRectPirate, (int *)&m_nationRects[3],
                              g_scaleXBase, g_scaleYBase);
        lpFileName->GetRectEx(aLogbook_11, aRectCivil, (int *)&m_nationRects[4],
                              g_scaleXBase, g_scaleYBase);
        STATUS_GetIniRect(aLogbook_12, aRamka, -1, 0, 0, m_surface4, 0);
        return 0;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aClogbookInit);
        throw;
    }
    catch (...)
    {
        g_log->v01(aClogbookInit);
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
        m_questText = LoadQuestText(aResourceQuests);
        ListPages(m_questText);
        m_firstLine = (m_lineCount > 0) ? m_lineCount + 0x14 : 0;
        SetCurrentQuest(0);
        NewPage(0);
        BlitImageAuto(m_surface8, m_surface4, 0, 0, 0);
        m_wrapper->SetModal(0);
        m_wrapper->UpdateAll();
        unk_3C = 1;
        return 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aClogbookStart);
        throw;
    }
    catch (...)
    {
        g_log->v01(aClogbookStart);
        throw;
    }
}

// 0x10001E50
char * CLogBook::LoadQuestText(const char * name)
{
    HANDLE h = CreateFileA(name, GENERIC_READ, FILE_SHARE_READ, 0,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    DWORD size = GetFileSize(h, 0);
    if (!size)
        return 0;

    char * raw = (char *)malloc(size);
    char * out = (char *)malloc(size);
    DWORD read = 0;
    ReadFile(h, raw, size, &read, 0);
    CloseHandle(h);

    char * src = raw;
    char * dst = out;
    unsigned int remaining = size;
    while (remaining > 0)
    {
        char c = *src;
        if ((c == '\n' && src[1] == '\r') ||
            (c == '\r' && src[1] == '\n'))
        {
            src += 2;
            remaining -= 2;
        }
        else if (c == '\n' || c == '\r')
        {
            src++;
            remaining--;
        }
        else
        {
            *dst++ = c;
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
void CLogBook::ListPages(char * text)
{
    try
    {
        if (!text)
            return;
        int fontId = ArgList->GetFontId(m_editPage1->m_fontName,
                                        m_editPage1->m_fontSize);
        if (fontId < 0)
            return;

        m_lineCount = 0;
        m_lines[0] = text;
        int linesPerPage = m_editPage1->m_visibleLines;
        int widthMax = 2 * (m_editPage1->m_rect.right - m_editPage1->m_rect.left)
                       - 0x14;
        STATUS_GLYPH * glyphs = ArgList->m_fonts[fontId].glyphs;
        int linesLeft = linesPerPage;
        char * p = text;

        while (m_lineCount < 0x3FFF)
        {
            int lineWidth = 0;
            int count = 0;
            while (lineWidth < widthMax)
            {
                unsigned char c = (unsigned char)*p;
                if (!c)
                    break;
                if (c == 0x0D || c == 0x0A)
                {
                    p++;
                    break;
                }
                lineWidth += glyphs[c].cx;
                p++;
                count++;
            }

            if (*p != 0)
            {
                if (count > 0)
                {
                    char * q = p;
                    int remain = count;
                    while (remain > 0)
                    {
                        if (!IsEditCharAllowed((unsigned char)*(q - 1)))
                            break;
                        lineWidth -= glyphs[(unsigned char)*q].cx;
                        q--;
                        remain--;
                    }
                    if (remain > 0)
                    {
                        p = q;
                        while (*p == ' ')
                            p++;
                    }
                    else
                    {
                        count = remain;
                        while (count > 0 && lineWidth > widthMax)
                        {
                            lineWidth -= glyphs[(unsigned char)*p].cx;
                            count--;
                            p--;
                        }
                        while (*p == ' ')
                            p++;
                    }
                }
                else
                {
                    while (*p == ' ')
                        p++;
                }
            }
            else
            {
                while (*p == ' ')
                    p++;
            }

            linesLeft--;
            if (linesLeft == 0)
            {
                linesLeft = linesPerPage;
                m_lineCount++;
                m_lines[m_lineCount] = p;
            }
            if (*p == 0)
            {
                if (linesLeft != linesPerPage)
                    m_lineCount++;
                m_lines[m_lineCount] = p;
                break;
            }
        }
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aClogbookListpa);
        throw;
    }
    catch (...)
    {
        g_log->v01(aClogbookListpa);
        throw;
    }
}

// 0x10002130
dword CLogBook::Realize()
{
    try
    {
        if (unk_3C)
        {
            BlitImageAuto(m_surface8, m_surface4, 0, 0, 0);
            m_wrapper->UpdateAll();
            dword * flags = g_player->m_pFlags;
            if (flags)
            {
                char * texts[5] = { m_textNeutral, m_textKeyName, m_textHostile,
                                    m_textAccepted, m_textNotAccepted };
                for (int i = 0; i < 4; ++i)
                {
                    if (i == 1)
                        continue;
                    STATUS_DrawText(ArgList, m_labels[i].m_fontName,
                                    m_labels[i].m_fontSize, m_surface8,
                                    m_labels[i].m_x, m_labels[i].m_y,
                                    (char)m_labels[i].m_flags, 0,
                                    m_labels[i].m_color, texts[flags[i]]);
                }
            }
            unk_3C = 0;
            unk_38 = 1;
        }
        if (unk_38)
        {
            DrawImageRect(m_surface8, unk_18, unk_1C, 0);
        }
        unk_38 = 0;
        return 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aClogbookRealiz);
        throw;
    }
    catch (...)
    {
        g_log->v01(aClogbookRealiz);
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
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aClogbookExecut);
        throw;
    }
    catch (...)
    {
        g_log->v01(aClogbookExecut);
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
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aClogbookProces);
        throw;
    }
    catch (...)
    {
        g_log->v01(aClogbookProces);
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
            m_editPage2->SetText(g_field24080);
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
            m_editPage2->SetText(g_field24084);
        }

        int prevEnabled = (m_firstLine > 0) ? 1 : 0;
        ((CButton *)m_buttons[7].m_control)->SetState(prevEnabled);
        int nextEnabled = (m_firstLine < m_lineCount - 2) ? 1 : 0;
        ((CButton *)m_buttons[6].m_control)->SetState(nextEnabled);
        return 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aClogbookNewpag);
        throw;
    }
    catch (...)
    {
        g_log->v01(aClogbookNewpag);
        throw;
    }
}

// 0x10002650
dword __fastcall CLogBook::ButtonCallback(CButton * b, CLogBook * self)
{
    try
    {
        int oldState = b->m_24;
        int clicked = (int)b->m_194;
        b->m_194 = 0;
        b->m_24 = 0;

        int id = b->m_1C;
        int surface = self->m_buttons[id].m_surfaces[b->m_20];
        BlitImageAuto(self->m_surface8, surface, b->m_rect.left, b->m_rect.top, 1);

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
        self->unk_38 = 1;
        return 0;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aClogbookButton);
        throw;
    }
    catch (...)
    {
        g_log->v01(aClogbookButton);
        throw;
    }
}

// 0x100027B0
dword __fastcall CLogBook::EditHelpCallback(CEdit * e, CLogBook * self)
{
    try
    {
        RECT rc;
        rc.left = e->m_rect.left;
        rc.top = e->m_rect.top;
        rc.right = (int)((double)g_scaleXBase * 20.0 +
                         (double)e->m_rect.right);
        rc.bottom = e->m_rect.bottom;
        self->unk_38 = 1;
        BlitRect(self->m_surface8, self->m_surface4, &rc, 0, 0, 0);

        ArgList->m_hasAvg = 1;
        ArgList->m_avgR = 0xEF;
        ArgList->m_avgG = 0xDE;
        ArgList->m_avgB = 0xB5;

        char buffer[1024];
        int startLine = e->m_topLine;
        int endLine = e->m_visibleLines + e->m_topLine;
        for (int i = startLine; i < endLine; ++i)
        {
            if (i >= e->m_lineCount)
                continue;
            int len = e->m_lines[i].count;
            if (len > 0x3FF)
                len = 0x3FF;
            strncpy(buffer, e->m_lines[i].start, len);
            buffer[len] = 0;
            STATUS_DrawText(ArgList, e->m_fontName, e->m_fontSize,
                            self->m_surface8,
                            e->m_rect.left,
                            e->m_rect.top + (i - e->m_topLine) * e->m_lineHeight,
                            0, 1, e->m_color, aS, buffer);
        }
        ArgList->m_hasAvg = 0;
        return 0;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aClogbookEdithe);
        throw;
    }
    catch (...)
    {
        g_log->v01(aClogbookEdithe);
        throw;
    }
}
