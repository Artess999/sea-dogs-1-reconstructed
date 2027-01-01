#include <windows.h>
#include "api2d.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "STATUS.h"
#include "sound_api.h"
#include "ui_2d.h"

extern char g_strTokenDelimiters[];

void CControl::SetTitle(const char *text)
{
    if (text)
        strcpy(m_title, text);
}

dword CControl::ProcessMessage(int *, dword, dword, dword)
{
    return 1;
}

dword CControl::PointInRect(int *point, int *rect)
{
    if (point[0] >= rect[0] && point[0] <= rect[2])
    {
        int y = point[1];
        if (y >= rect[1] && y <= rect[3])
            return 1;
    }
    return 0;
}

void CControl::SetEnabled(dword enabled)
{
    m_enabled = enabled;
}

dword CControl::SetWidth(dword width)
{
    if (width > 0)
        m_stepSize = width;
    return width;
}

dword CControl::OffsetRect(int dx, int dy)
{
    m_rect.right -= m_rect.left;
    m_rect.bottom -= m_rect.top;
    m_rect.left = 0;
    m_rect.top = 0;
    return ::OffsetRect(&m_rect, dx, dy);
}

CControl::~CControl()
{
}

void UI_2D::ReleaseWidgets()
{
    int i;
    for (i = 0; i < m_widgetCount; ++i)
    {
        CControl *widget = m_widgets[i];
        if (widget)
            delete widget;
    }
    m_active = -1;
    m_widgetCount = 0;
    m_mouseDown = 0;
}

CButton::CButton(API2D *api2d)
{
    m_api2d = api2d;
    m_dragging = 0;
    m_dragStep = 0;
    unk_17C = 0;
    m_result = 0;
    m_callback = 0;
    strcpy(m_title, "click");
}

int CButton::Setup(dword id, RECT *rect, dword state, dword flags, UI_NOTIFY callback, dword user)
{
    m_id = (int)id;
    m_rect = *rect;
    m_state = (int)state;
    m_flags = flags;
    m_callback = callback;
    m_userData = user;
    return 1;
}

void CButton::SetEnabledState(int state)
{
    if (state)
    {
        if (m_state == 3)
        {
            m_state = 0;
            m_result = 0;
            m_dragStep = 0;
            Update();
        }
    }
    else
    {
        if (m_state != 3)
        {
            m_state = 3;
            m_result = 0;
            m_dragStep = 0;
            m_dragging = 0;
            Update();
        }
    }
}

void CButton::Update()
{
    if (m_enabled)
    {
        if (m_state == 3)
        {
            m_result = 0;
            m_dragStep = 0;
        }
        if (m_callback)
            m_callback(this, m_userData);
        m_result = 0;
    }
}

void CButton::SetEnabled(dword enabled)
{
    m_enabled = (int)enabled;
    if (!enabled)
    {
        if (m_state == 1 || m_state == 2)
            m_state = 0;
    }
    m_result = 0;
    Update();
}

dword CButton::PointInRect(int *, int *)
{
    return 0;
}

dword CButton::ProcessMessage(int *point, dword event, dword x, dword y)
{
    POINT *cursorPoint = (POINT *)point;
    if (!m_enabled)
        return 0;
    switch (event)
    {
        case WM_LBUTTONUP:
        {
            if (PtInRect(&m_rect, *cursorPoint) && m_dragging)
            {
                m_result = 1;
                Update();
            }
            ProcessMessage(point, WM_MOUSEMOVE, x, y);
            m_dragging = 0;
            return 0;
        }
        case WM_LBUTTONDOWN:
        {
            if (m_state == 3)
                return 0;
            if (!PtInRect(&m_rect, *cursorPoint))
                return 0;
            m_dragX = cursorPoint->x - m_rect.left;
            m_dragY = cursorPoint->y - m_rect.top;
            m_dragOffset = -300;
            m_dragAccum = -300;
            m_dragging = 1;
            if (g_sound)
                g_sound->PlaySoundByName(m_title, 0, 0);
            ProcessMessage(point, WM_MOUSEMOVE, x, y);
            return 1;
        }
        case WM_MOUSEMOVE:
        {
            BOOL inside = PtInRect(&m_rect, *cursorPoint);
            int state = m_dragging ? (inside != 0) + 1 : (inside != 0);
            int oldState = m_state;
            if (oldState != 3 && state != oldState)
            {
                if (state == 1 && !(m_flags & 2))
                    state = 0;
                m_state = state;
                Update();
            }
            if (m_dragging && (m_state == 2 || m_state == 1))
            {
                Update();
                return 0;
            }
            return 0;
        }
        case WM_TIMER:
        {
            if (m_state != 3)
            {
                BOOL inside = PtInRect(&m_rect, *cursorPoint);
                int amount = m_dragOffset;
                int step = m_stepSize;
                m_dragStep = amount / step;
                if (m_dragStep > 0)
                    m_dragOffset = amount - m_dragStep * step;
                else
                    m_dragStep = 0;
                int rest = m_dragOffset;
                if (rest == -300)
                    m_dragStep = 1;
                if (inside)
                {
                    m_dragAccum += x;
                    m_dragOffset = (int)x + rest;
                }
                Update();
                m_dragStep = 0;
            }
            return 0;
        }
        default:
            return 0;
    }
}

CEdit::CEdit()
{
    m_callback = 0;
    m_maxLen = UI_EDIT_TEXT_CAPACITY;
    m_relayout = 1;
}

int CEdit::Setup(dword id, RECT *rect, const char *fontName, int fontSize, dword surface, UI_NOTIFY callback,
                 dword user)
{
    m_tag = id;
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

BOOL __fastcall IsEditCharAllowed(unsigned char ch)
{
    if (!ch)
        return 0;
    if ((ch >= 0x41 && ch <= 0x5A) || (ch >= 0x61 && ch <= 0x7A) || (ch >= 0x30 && ch <= 0x39))
        return 1;
    if ((ch >= 0xC0 && ch <= 0xDF) || (ch >= 0xE0 && ch <= 0xFF))
        return 1;
    return strchr(g_strTokenDelimiters, ch) != 0;
}

int CEdit::Layout(int, const char *text, int)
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
                        if (!strchr(g_strTokenDelimiters, prevChar))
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

int CEdit::SetLineHeight(int lineHeight)
{
    int result = (m_rect.bottom - m_rect.top) / lineHeight;
    m_lineHeight = lineHeight;
    m_visibleLines = result;
    return result;
}

int CEdit::SetMaxLen(int maxLen)
{
    m_maxLen = maxLen;
    if (maxLen < 0)
        m_maxLen = 0;
    if (m_maxLen > UI_EDIT_TEXT_CAPACITY)
        m_maxLen = UI_EDIT_TEXT_CAPACITY;
    return UI_EDIT_TEXT_CAPACITY;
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

void CEdit::SetIntText(int value)
{
    char buffer[256];
    m_relayout = 1;
    memset(m_text, 0, sizeof(m_text));
    sprintf(buffer, "%d", value);
    if (buffer)
    {
        m_relayout = 1;
        int length = (int)strlen(buffer);
        if (length >= UI_EDIT_TEXT_CAPACITY)
            length = UI_EDIT_TEXT_CAPACITY - 1;
        memset(m_text, 0, sizeof(m_text));
        strncpy(m_text, buffer, length);
        m_text[length] = 0;
        m_topLine = 0;
        m_cursor = 0;
        if (m_enabled)
            Update();
    }
}

int CEdit::SetInputEnabled(int value)
{
    m_inputActive = value;
    m_inputEnabled = value;
    return value;
}

void CEdit::Update()
{
    if (m_enabled)
    {
        if (m_relayout)
        {
            int layoutCount;
            if (m_mode == 0)
                layoutCount = Layout(21, m_text, m_maxWidth);
            else
            {
                memset(m_maskedText, '*', strlen(m_text));
                m_maskedText[strlen(m_text)] = 0;
                layoutCount = Layout(21, m_maskedText, m_maxWidth);
            }
            m_lineCount = layoutCount;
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

void CEdit::SetEnabled(dword enabled)
{
    if (m_enabled != (int)enabled)
    {
        m_enabled = (int)enabled;
        if (enabled)
            Update();
    }
}

int CEdit::InputChar(unsigned int ch)
{
    int result = 0;
    if (m_mode == 2)
    {
        if (ch >= 0x30 && ch <= 0x39)
            result = 1;
    }
    else
    {
        if (ch > 0x1F && ch < 0x7F)
            result = 1;
        if (ch >= 0xC0 && ch <= 0xFF)
            result = 1;
    }

    if (result)
    {
        if (m_clearFlag)
        {
            m_text[0] = 0;
            m_clearFlag = 0;
            m_cursor = 0;
            m_topLine = 0;
        }
        int length = (int)strlen(m_text);
        result = m_maxLen - 1;
        if (length < result)
        {
            if (m_cursor != length)
            {
                if (UI_EDIT_TEXT_CAPACITY - 1 > m_cursor)
                {
                    for (int j = UI_EDIT_TEXT_CAPACITY - 1; j > m_cursor; --j)
                        m_text[j] = m_text[j - 1];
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
    }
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

CScroll::CScroll()
{
}

CScroll::~CScroll()
{
    m_enabled = 1;
    m_pageSize = 0;
    m_orientation = 0;
}

int CScroll::Setup(dword id, RECT *rect, dword pageSize, dword orientation, dword user)
{
    m_id = (int)id;
    m_state = -1;
    m_rect = *rect;
    m_enabled = 1;
    m_pos = 0;
    m_min = 0;
    m_max = 0;
    m_buttons[1] = 0;
    m_buttons[0] = 0;
    m_orientation = (int)orientation;
    m_pageSize = (int)pageSize;
    m_userData = user;
    unk_1A8 = 1;
    unk_1AC = 0;
    m_dirty = 0;
    UpdateThumb();
    return 1;
}

void CScroll::UpdateThumb()
{
    int top = m_rect.top;
    double height = (double)(m_rect.bottom - top);
    int minPos = m_min;
    float rangeF = (float)(m_max - m_min);
    float divisor = (rangeF != g_zeroFloat) ? rangeF : g_oneFloat;
    int pageSize = m_pageSize;
    float pageF = (float)pageSize;
    float usable = (float)height - g_scrollThumbPadding;
    m_thumbSize = (int)(usable * pageF / divisor);
    if (m_thumbSize < 0)
        m_thumbSize = 1;
    if ((float)m_thumbSize > usable)
        m_thumbSize = (int)usable;
    double remaining = height - (double)m_thumbSize - g_scrollThumbPadding;
    double denom = rangeF - pageF;
    if ((float)denom == g_zeroFloat)
        denom = g_oneFloat;
    m_thumbPos = (int)((m_pos - minPos) * remaining / (double)denom + top);
    SetEnabled((dword)((m_max - m_min) >= pageSize));
}

void CScroll::SetPageSize(int pageSize)
{
    m_pageSize = pageSize;
    UpdateThumb();
}

void CScroll::SetPos(int pos)
{
    int oldPosition = m_pos;
    m_pos = pos;
    if (pos < m_min)
        m_pos = m_min;
    if (pos > m_max)
        m_pos = m_max;
    if (m_max - m_min >= m_pageSize && m_pos >= m_max - m_pageSize)
        m_pos = m_max - m_pageSize;
    if (m_max - m_min <= m_pageSize)
        m_pos = m_min;
    if (m_pos != oldPosition)
        m_dirty = 1;
    UpdateThumb();
}

void CScroll::SetRange(int pos, int minPos, int maxPos)
{
    m_pos = pos;
    m_min = minPos;
    m_max = maxPos;
    if (pos < minPos)
        m_pos = minPos;
    if (pos > maxPos)
        m_pos = maxPos;
    if (maxPos - minPos >= m_pageSize && m_pos >= maxPos - m_pageSize)
        m_pos = maxPos - m_pageSize;
    UpdateThumb();
}

dword CScroll::ProcessMessage(int *, dword, dword, dword)
{
    return 0;
}

void CScroll::Update()
{
}
