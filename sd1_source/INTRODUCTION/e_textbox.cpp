#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "INTRODUCTION.h"

CEdit::CEdit()
{
    m_callback = 0;
    m_maxLen = UI_EDIT_TEXT_CAPACITY;
    m_relayout = 1;
}

CControl::~CControl()
{
}

int CEdit::Setup(dword controlId, RECT *rect, const char *fontName, int fontSize, dword surface, UI_NOTIFY callback,
                 dword user)
{
    m_tag = controlId;
    m_flags = 0x10;
    m_rect = *rect;
    m_maxLen = UI_EDIT_TEXT_CAPACITY;
    m_redraw = 0;
    m_cursor = 0;
    m_topLine = 0;
    m_callback = callback;
    m_userData = user;
    m_lineCount = 0;
    m_blinkState = 0;
    m_clearFlag = 0;
    m_surface = surface;
    m_fontSize = fontSize;
    if (fontSize <= 0)
        return 0;

    strcpy(m_fontName, fontName);
    m_mode = 0;
    m_font->MeasureText(m_fontName, m_fontSize, 1, "ABCD", 0, &m_measuredHeight);
    m_lineHeight = m_measuredHeight;
    if (m_lineHeight <= 0)
        m_lineHeight = m_fontSize;
    m_visibleLines = (m_rect.bottom - m_rect.top) / m_lineHeight;
    memset(m_text, 0, sizeof(m_text));
    memset(m_lines, 0, sizeof(m_lines));
    m_inputActive = 0;
    m_inputEnabled = 0;
    m_maxWidth = (m_rect.right - m_rect.left) - 6;
    m_color = 0xCEFFFF;
    return 1;
}

int CEdit::Layout(int mode, const char *text, int widthLimit)
{
    const char *scan = text;
    char line[1024];
    line[0] = 0;
    int lineIndex = 0;
    if (!strlen(text))
        return 0;

    m_lines[0].start = text;
    int fontId = m_font->GetFontId(m_fontName, m_fontSize);
    if (fontId < 0)
        return 0;

    int maxWidth = 2 * (m_rect.right - m_rect.left) - 20;
    FONT_GLYPH *glyphs = m_font->m_fonts[fontId].glyphs;
    TEXT_LINE *outLine = m_lines;

    while (1)
    {
        int lineWidth = 0;
        int charCount = 0;
        line[0] = 0;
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

        const char *breakScan = scan;
        int breakCount = charCount;
        if (*scan)
        {
            if (charCount > 0)
            {
                while (1)
                {
                    unsigned char prevChar = (unsigned char)*(breakScan - 1);
                    if (!prevChar)
                        break;
                    if ((prevChar < 0x41 || prevChar > 0x5A) && (prevChar < 0x61 || prevChar > 0x7A)
                        && (prevChar < 0x30 || prevChar > 0x39) && (prevChar < 0xC0 || prevChar > 0xDF)
                        && (prevChar < 0xE0 || prevChar > 0xFF))
                    {
                        if (!strchr(".,;:\"'()^%$!?<>&", prevChar))
                            break;
                    }
                    lineWidth -= glyphs[(unsigned char)*breakScan].cx;
                    --breakScan;
                    --breakCount;
                    if (breakCount <= 0)
                        break;
                }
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
        if (*scan == ' ')
        {
            char skippedChar;
            do
            {
                skippedChar = *++scan;
            } while (skippedChar == ' ');
        }
        if (charCount)
        {
            if (line[charCount - 1] == 13)
                --charCount;
            if (charCount && line[charCount - 1] == 10)
                --charCount;
        }
        outLine->count = charCount;
        outLine->width = lineWidth;
        (outLine + 1)->start = scan;
        ++lineIndex;
        ++outLine;
        if (!*scan || lineIndex >= UI_EDIT_LINE_CAPACITY - 1)
            return lineIndex;
    }
}

void CEdit::SetText(const char *text)
{
    if (!text)
        return;
    m_relayout = 1;
    int length = (int)strlen(text);
    if (length >= UI_EDIT_TEXT_CAPACITY)
        length = UI_EDIT_TEXT_CAPACITY - 1;
    memset(m_text, 0, sizeof(m_text));
    strncpy(m_text, text, length);
    m_text[length] = 0;
    m_topLine = 0;
    m_cursor = 0;
    if (m_enabled)
        Update();
}

void CEdit::Update()
{
    if (m_enabled)
    {
        if (m_relayout)
        {
            int newLineCount;
            if (m_mode == 0)
                newLineCount = Layout(21, m_text, m_maxWidth);
            else
            {
                memset(m_maskedText, '*', strlen(m_text));
                m_maskedText[strlen(m_text)] = 0;
                newLineCount = Layout(21, m_maskedText, m_maxWidth);
            }
            m_lineCount = newLineCount;
            m_relayout = 0;
        }

        int lineCount = m_lineCount;
        int line = 0;
        if (lineCount > 0)
        {
            int cursor = m_cursor;
            do
            {
                int start = (int)(m_lines[line].start - m_lines[0].start);
                if (cursor >= start - 1 && cursor <= start + m_lines[line].count)
                    break;
                ++line;
            } while (line < lineCount);
        }

        m_activeLine = (m_inputActive != 0) ? line : 0;
        if (m_inputActive != 0)
        {
            m_lineOffset = line - m_topLine;
            if (m_lineOffset >= m_visibleLines)
                ++m_topLine;
            if (m_lineOffset < 0)
                --m_topLine;
            m_lineOffset = line - m_topLine;
        }

        if (m_callback)
            m_callback(this, m_userData);
        m_redraw = 0;
        m_result = 0;
        m_lastEvent = -1;
        m_lastWParam = 0;
        m_lastLParam = 0;
    }
}

int CEdit::InputChar(unsigned int ch)
{
    int result = 0;
    int length;
    if (m_mode == 2)
    {
        if (ch < 0x30)
            goto done;
        if (ch > 0x39)
            goto done;
    }
    else
    {
        if (ch > 0x1F && ch < 0x7F)
            result = 1;
        if (!(ch >= 0xC0 && ch <= 0xFF || result))
            goto done;
    }

    if (m_clearFlag)
    {
        m_text[0] = 0;
        m_clearFlag = 0;
        m_cursor = 0;
        m_topLine = 0;
    }
    length = (int)strlen(m_text);
    result = m_maxLen - 1;
    if (length < result)
    {
        if (m_cursor != length)
        {
            if (m_cursor < UI_EDIT_TEXT_CAPACITY - 1)
            {
                int j = UI_EDIT_TEXT_CAPACITY - 1;
                do
                {
                    m_text[j] = m_text[j - 1];
                    --j;
                } while (j > m_cursor);
            }
            m_text[m_cursor] = (char)ch;
        }
        else
        {
            m_text[length] = (char)ch;
            m_text[length + 1] = 0;
        }
        m_redraw = 1;
        result = m_cursor + 1;
        m_cursor = result;
    }
done:
    return result;
}

void CEdit::HandleKey(int key)
{
    switch (key)
    {
        case VK_DELETE:
            if (m_clearFlag)
            {
                m_text[0] = 0;
                m_clearFlag = 0;
            }
            {
                int length = (int)strlen(m_text);
                if (length > 0)
                {
                    if (m_cursor < length)
                    {
                        memcpy(&m_text[m_cursor], &m_text[m_cursor + 1], sizeof(m_text) - 2 - m_cursor);
                    }
                    m_redraw = 1;
                }
            }
            break;
        case VK_LEFT:
            m_clearFlag = 0;
            if (m_cursor > 0)
                --m_cursor;
            m_redraw = 1;
            break;
        case VK_RIGHT:
            m_clearFlag = 0;
            if ((dword)m_cursor < strlen(m_text))
                ++m_cursor;
            m_redraw = 1;
            break;
        case VK_RETURN:
            m_clearFlag = 0;
            m_result = 1;
            m_redraw = 1;
            break;
        case VK_END:
        case VK_HOME:
        case VK_UP:
        case VK_DOWN:
            m_clearFlag = 0;
            m_redraw = 1;
            break;
        case VK_BACK:
            if (m_clearFlag)
            {
                m_text[0] = 0;
                m_clearFlag = 0;
                m_cursor = 0;
            }
            {
                int length = (int)strlen(m_text);
                if (length >= 0 && m_cursor > 0)
                {
                    if (m_cursor != length)
                        memcpy(&m_text[m_cursor - 1], &m_text[m_cursor], sizeof(m_text) - 1 - m_cursor);
                    else
                        m_text[length - 1] = 0;
                    --m_cursor;
                    m_redraw = 1;
                }
            }
        default:
            m_redraw = 1;
            break;
    }
}

void CEdit::SetEnabled(dword enabled)
{
    if (m_enabled != (int)enabled)
    {
        m_enabled = enabled;
        if (enabled)
            Update();
    }
}

void CEdit::OnNotify()
{
    if (m_blinkState)
    {
        m_blinkState = 0;
        m_redraw = 1;
    }
    Update();
}

dword CEdit::ProcessMessage(int *point, dword event, dword x, dword y)
{
    if (!m_enabled)
        return 0;
    m_lastEvent = event;
    m_lastWParam = x;
    m_lastLParam = y;
    switch (event)
    {
        case WM_MOUSEMOVE:
            if (PointInRect(point, (int *)&m_rect))
            {
                m_clickLine = (point[1] - m_rect.top) / m_lineHeight + m_topLine;
            }
            break;
        case WM_KEYDOWN:
            if (m_inputEnabled)
            {
                m_relayout = 1;
                HandleKey((int)x);
                if (m_blinkState != 1)
                {
                    m_blinkState = 1;
                    m_redraw = 1;
                }
                Update();
            }
            break;
        case WM_CHAR:
            if (m_inputEnabled)
            {
                m_relayout = 1;
                InputChar(x);
                if (m_blinkState != 1)
                {
                    m_blinkState = 1;
                    m_redraw = 1;
                }
            }
            break;
        case WM_TIMER:
            if (m_inputActive)
            {
                dword blinkOn = (GetTickCount() % 0x1F4) > 0xFA ? 1 : 0;
                if (m_blinkState != (int)blinkOn)
                {
                    m_blinkState = blinkOn;
                    m_redraw = 1;
                }
            }
            break;
        case WM_LBUTTONDOWN:
            if (PointInRect(point, (int *)&m_rect))
            {
                m_result = 1;
                Update();
                return 1;
            }
            break;
        case WM_LBUTTONUP:
            if (PointInRect(point, (int *)&m_rect))
            {
                m_clickLine = (point[1] - m_rect.top) / m_lineHeight + m_topLine;
                m_result = 100;
                Update();
                return 1;
            }
            break;
        default:
            break;
    }
    if (m_redraw)
        Update();
    return 0;
}
