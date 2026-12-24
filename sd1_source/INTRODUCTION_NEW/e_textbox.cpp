#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "INTRODUCTION_NEW.h"

INTRO_TEXTBOX::INTRO_TEXTBOX()
{
    m_callback = 0;
    m_maxLen = 0x1000;
    m_relayout = 1;
}

INTRO_TEXTBOX::~INTRO_TEXTBOX()
{
}

int INTRO_TEXTBOX::Setup(dword controlId, RECT *rect, const char *fontName, int fontSize, dword surface,
                         INTRO_NOTIFY callback, void *user)
{
    m_tag = controlId;
    m_flags = 0x10;
    m_rect = *rect;
    m_maxLen = 0x1000;
    m_redraw = 0;
    m_cursor = 0;
    m_topLine = 0;
    m_callback = callback;
    m_userData = (dword)user;
    m_lineCount = 0;
    m_blinkState = 0;
    m_clearFlag = 0;
    m_surface = surface;
    m_fontSize = fontSize;
    if (fontSize <= 0)
        return 0;

    strcpy(m_fontName, fontName);
    m_mode = 0;
    m_font->Measure(m_fontName, m_fontSize, 1, g_strSampleText, 0, &m_measuredHeight);
    m_lineHeight = m_measuredHeight;
    if (m_lineHeight <= 0)
        m_lineHeight = m_fontSize;
    m_visibleLines = (m_rect.bottom - m_rect.top) / m_lineHeight;
    memset(m_text, 0, 0x1000);
    memset(m_lines, 0, 0x1800);
    m_inputActive = 0;
    m_inputEnabled = 0;
    m_maxWidth = (m_rect.right - m_rect.left) - 6;
    m_color = 0xCEFFFF;
    return 1;
}

int INTRO_TEXTBOX::Layout(int mode, const char *text, int maxHeight)
{
    const char *scan = text;
    char line[1024];
    line[0] = 0;
    if (!strlen(text))
        return 0;

    m_lines[0].start = text;
    int fontId = m_font->GetFontId(m_fontName, m_fontSize);
    if (fontId < 0)
        return 0;

    int maxWidth = 2 * (m_rect.right - m_rect.left) - 20;
    INTRO_FONT_ENTRY *fe = &m_font->m_fonts[fontId];
    INTRO_GLYPH *glyphs = fe->glyphs;
    int lineIndex = 0;

    while (1)
    {
        int lineWidth = 0;
        int charCount = 0;
        line[0] = 0;
        for (; lineWidth < maxWidth; ++charCount)
        {
            char ch = *scan;
            if (!*scan)
                break;
            if (ch == 13 || ch == 10)
            {
                ++scan;
                break;
            }
            lineWidth += glyphs[(unsigned char)*scan++].cx;
        }

        int breakCount = charCount;
        const char *breakScan = scan;
        int prevCount = charCount;
        if (*scan)
        {
            int lineEmpty = (charCount == 0);
            bool lineKept = false;
            if (charCount > 0)
            {
                while (1)
                {
                    unsigned char prevChar = (unsigned char)*(breakScan - 1);
                    if (!prevChar)
                        break;
                    if ((prevChar < 0x41 || prevChar > 0x5A) && (prevChar < 0x61 || prevChar > 0x7A)
                        && (prevChar < 0x30 || prevChar > 0x39) && (prevChar < 0xC0 || prevChar > 0xDF)
                        && (prevChar < 0xE0))
                    {
                        char *punctPos = strchr(g_strPunctuationChars, (unsigned char)*(breakScan - 1));
                        breakCount = prevCount;
                        if (!punctPos)
                            break;
                    }
                    lineWidth -= glyphs[(unsigned char)*breakScan].cx;
                    --breakScan;
                    prevCount = --breakCount;
                    if (breakCount <= 0)
                        break;
                }
                if (breakCount > 0)
                {
                    scan = breakScan;
                    charCount = breakCount;
                    lineKept = true;
                }
                else
                {
                    lineEmpty = (charCount == 0);
                }
            }
            if (!lineKept && !lineEmpty)
            {
                do
                {
                    if (lineWidth <= maxWidth)
                        break;
                    lineWidth -= glyphs[(unsigned char)*scan].cx;
                    --charCount;
                    --scan;
                } while (charCount);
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
        m_lines[lineIndex].count = charCount;
        m_lines[lineIndex].width = lineWidth;
        m_lines[lineIndex + 1].start = scan;
        ++lineIndex;
        if (!*scan || lineIndex >= 511)
            return lineIndex;
    }
}

void INTRO_TEXTBOX::SetText(const char *text)
{
    if (!text)
        return;
    m_relayout = 1;
    int len = (int)strlen(text);
    if (len >= 4096)
        len = 4095;
    memset(m_text, 0, 0x1000);
    strncpy(m_text, text, len);
    m_text[len] = 0;
    m_topLine = 0;
    m_cursor = 0;
    if (m_enabled)
        Update();
}

void INTRO_TEXTBOX::Update()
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
        m_lastEvent = 0xFFFFFFFF;
        m_lastWParam = 0;
        m_lastLParam = 0;
    }
}

int INTRO_TEXTBOX::InputChar(unsigned int ch)
{
    int result = 0;
    int len;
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
    len = (int)strlen(m_text);
    result = m_maxLen - 1;
    if (len < result)
    {
        if (m_cursor != len)
        {
            if (m_cursor < 4095)
            {
                int j = 4095;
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
            m_text[len] = (char)ch;
            m_text[len + 1] = 0;
        }
        m_redraw = 1;
        result = m_cursor + 1;
        m_cursor = result;
    }
done:
    return result;
}

void INTRO_TEXTBOX::HandleKey(int key)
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
                int len = (int)strlen(m_text);
                if (len > 0)
                {
                    if (m_cursor < len)
                    {
                        memcpy(&m_text[m_cursor], &m_text[m_cursor + 1], 4094 - m_cursor);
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
                int len = (int)strlen(m_text);
                if (len >= 0 && m_cursor > 0)
                {
                    if (m_cursor != len)
                        memcpy(&m_text[m_cursor - 1], &m_text[m_cursor], 4095 - m_cursor);
                    else
                        m_text[len - 1] = 0;
                    --m_cursor;
                    m_redraw = 1;
                }
            }
        default:
            m_redraw = 1;
            break;
    }
}

void INTRO_TEXTBOX::SetEnabled(dword enabled)
{
    if (m_enabled != (int)enabled)
    {
        m_enabled = enabled;
        if (enabled)
            Update();
    }
}

void INTRO_TEXTBOX::OnNotify()
{
    if (m_blinkState)
    {
        m_blinkState = 0;
        m_redraw = 1;
    }
    Update();
}

dword INTRO_TEXTBOX::ProcessMessage(int *point, dword event, dword x, dword y)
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
                m_clickLine = (point[1] - (int)m_rect.top) / m_lineHeight + m_topLine;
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
                m_clickLine = (point[1] - (int)m_rect.top) / m_lineHeight + m_topLine;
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
