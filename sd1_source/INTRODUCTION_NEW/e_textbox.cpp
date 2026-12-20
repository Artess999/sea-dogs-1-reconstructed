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

int INTRO_TEXTBOX::Setup(dword a2, RECT *rect, const char *fontName, int fontSize, dword surface, INTRO_NOTIFY callback,
                         void *user)
{
    m_17C = a2;
    m_rect = *rect;
    m_28 = 0x10;
    m_maxLen = 0x1000;
    m_redraw = 0;
    m_cursor = 0;
    m_topLine = 0;
    m_clearFlag = 0;
    m_lineCount = 0;
    m_blinkState = 0;
    m_surface = surface;
    m_44 = (dword)user;
    m_fontSize = fontSize;
    m_callback = callback;
    if (fontSize <= 0)
        return 0;

    strcpy(m_fontName, fontName);
    m_mode = 0;
    m_measuredHeight = 0;
    m_font->Measure(m_fontName, fontSize, 1, aAbcd, 0, &m_measuredHeight);
    m_lineHeight = m_measuredHeight;
    if (m_lineHeight <= 0)
        m_lineHeight = fontSize;
    m_visibleLines = (m_rect.bottom - m_rect.top) / m_lineHeight;
    memset(m_text, 0, 0x1000);
    memset(m_lines, 0, 0x1800);
    m_maxHeight = (m_rect.right - m_rect.left) - 6;
    m_50 = 0;
    m_scrollOffset = 0;
    m_color = 0xCEFFFF;
    return 1;
}

int INTRO_TEXTBOX::Layout(int, const char *a3, int)
{
    const char *v4 = a3;
    int v21 = 0;
    char line[1024];
    line[0] = 0;
    if (!strlen(a3))
        return 0;

    m_lines[0].start = a3;
    int fontId = m_font->GetFontId(m_fontName, m_fontSize);
    if (fontId < 0)
        return 0;

    int v8 = 2 * (m_rect.right - m_rect.left) - 20;
    INTRO_FONT_ENTRY *fe = &m_font->m_fonts[fontId];
    INTRO_GLYPH *glyphs = fe->glyphs;
    int lineIndex = 0;

    while (1)
    {
        int v10 = 0;
        int v11 = 0;
        line[0] = 0;
        for (; v10 < v8; ++v11)
        {
            char v12 = *v4;
            if (!*v4)
                break;
            if (v12 == 13 || v12 == 10)
            {
                ++v4;
                break;
            }
            v10 += glyphs[(unsigned char)*v4++].cx;
        }

        int v13 = v11;
        const char *v14 = v4;
        int v22 = v11;
        if (*v4)
        {
            int v15 = (v11 == 0);
            bool lineKept = false;
            if (v11 > 0)
            {
                while (1)
                {
                    unsigned char v16 = (unsigned char)*(v14 - 1);
                    if (!v16)
                        break;
                    if ((v16 < 0x41 || v16 > 0x5A) && (v16 < 0x61 || v16 > 0x7A) && (v16 < 0x30 || v16 > 0x39)
                        && (v16 < 0xC0 || v16 > 0xDF) && (v16 < 0xE0))
                    {
                        char *v17 = strchr(Str, (unsigned char)*(v14 - 1));
                        v13 = v22;
                        if (!v17)
                            break;
                    }
                    v10 -= glyphs[(unsigned char)*v14].cx;
                    --v14;
                    v22 = --v13;
                    if (v13 <= 0)
                        break;
                }
                if (v13 > 0)
                {
                    v4 = v14;
                    v11 = v13;
                    lineKept = true;
                }
                else
                {
                    v15 = (v11 == 0);
                }
            }
            if (!lineKept && !v15)
            {
                do
                {
                    if (v10 <= v8)
                        break;
                    v10 -= glyphs[(unsigned char)*v4].cx;
                    --v11;
                    --v4;
                } while (v11);
            }
        }
        if (*v4 == ' ')
        {
            char v18;
            do
            {
                v18 = *++v4;
            } while (v18 == ' ');
        }
        if (v11)
        {
            if (line[v11 - 1] == 13)
                --v11;
            if (v11 && line[v11 - 1] == 10)
                --v11;
        }
        m_lines[lineIndex].count = v11;
        m_lines[lineIndex].width = v10;
        m_lines[lineIndex + 1].start = v4;
        ++lineIndex;
        if (!*v4 || lineIndex >= 511)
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
    m_redraw = 0;
    m_cursor = 0;
    m_topLine = 0;
    if (m_enabled)
        Update();
}

void INTRO_TEXTBOX::Update()
{
    if (!m_enabled)
        return;

    if (m_relayout)
    {
        int v2;
        if (m_mode == 0)
        {
            v2 = Layout(21, m_text, m_maxHeight);
        }
        else
        {
            memset(m_maskedText, '*', strlen(m_text));
            m_maskedText[strlen(m_text)] = 0;
            v2 = Layout(21, m_maskedText, m_maxHeight);
        }
        m_lineCount = v2;
        m_relayout = 0;
    }

    int lineCount = m_lineCount;
    int line = 0;
    if (lineCount > 0)
    {
        int cursor = m_cursor;
        for (int i = 0; i < lineCount; ++i)
        {
            int start = (int)(m_lines[i].start - m_lines[0].start);
            if (cursor >= start - 1 && cursor <= start + m_lines[i].count)
            {
                line = i;
                break;
            }
        }
    }

    m_activeLine = (m_50 != 0) ? line : 0;
    if (m_50 != 0)
    {
        int top = m_topLine;
        int visible = m_visibleLines;
        int offset = line - top;
        m_lineOffset = offset;
        if (offset >= visible)
            m_topLine = top + 1;
        if (m_lineOffset < 0)
            --m_topLine;
        m_lineOffset = line - m_topLine;
    }

    if (m_callback)
        m_callback(this, m_44);
    m_redraw = 0;
    m_24 = 0;
    m_64 = (dword)-1;
    m_68 = 0;
    m_6C = 0;
}

int INTRO_TEXTBOX::InputChar(unsigned int ch)
{
    int result = 0;
    if (m_mode == 2)
    {
        if (ch < 0x30 || ch > 0x39)
            return 0;
    }
    else
    {
        if (ch > 0x1F)
            result = ch < 0x7F;
        if (!(ch >= 0xC0 && ch <= 0xFF || result))
            return 0;
    }

    if (m_clearFlag)
    {
        m_text[0] = 0;
        m_clearFlag = 0;
        m_cursor = 0;
        m_topLine = 0;
    }
    int len = (int)strlen(m_text);
    result = m_maxLen - 1;
    if (len < result)
    {
        if (m_cursor == len)
        {
            m_text[len] = (char)ch;
            m_text[len + 1] = 0;
        }
        else
        {
            if (m_cursor < 4095)
            {
                for (int j = 4095; j > m_cursor; --j)
                    m_text[j] = m_text[j - 1];
            }
            m_text[m_cursor] = (char)ch;
        }
        m_redraw = 1;
        result = m_cursor + 1;
        m_cursor = result;
    }
    return result;
}

void INTRO_TEXTBOX::HandleKey(int key)
{
    switch (key)
    {
        case 8:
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
                    if (m_cursor == len)
                        m_text[len - 1] = 0;
                    else
                        memcpy(&m_text[m_cursor - 1], &m_text[m_cursor], 4095 - m_cursor);
                    m_redraw = 1;
                    --m_cursor;
                }
            }
            break;
        case 13:
            m_clearFlag = 0;
            m_24 = 1;
            m_redraw = 1;
            break;
        case 35:
        case 36:
        case 38:
        case 40:
            m_clearFlag = 0;
            m_redraw = 1;
            break;
        case 37:
            m_clearFlag = 0;
            if (m_cursor > 0)
                --m_cursor;
            m_redraw = 1;
            break;
        case 39:
            m_clearFlag = 0;
            if ((dword)m_cursor < strlen(m_text))
                ++m_cursor;
            m_redraw = 1;
            break;
        case 46:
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
    m_64 = event;
    m_68 = x;
    m_6C = y;
    switch (event)
    {
        case 0x200:
            if (PointInRect(point, (int *)&m_rect))
            {
                m_clickLine = (point[1] - (int)m_rect.top) / m_lineHeight + m_topLine;
            }
            break;
        case 0x100:
            if (m_scrollOffset)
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
        case 0x102:
            if (m_scrollOffset)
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
        case 0x113:
            if (m_50)
            {
                dword v = (GetTickCount() % 0x1F4) > 0xFA ? 1 : 0;
                if (m_blinkState != (int)v)
                {
                    m_blinkState = v;
                    m_redraw = 1;
                }
            }
            break;
        case 0x201:
            if (PointInRect(point, (int *)&m_rect))
            {
                m_24 = 1;
                Update();
                return 1;
            }
            break;
        case 0x202:
            if (PointInRect(point, (int *)&m_rect))
            {
                m_clickLine = (point[1] - (int)m_rect.top) / m_lineHeight + m_topLine;
                m_24 = 100;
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
