// SD1 UI control classes (CControl, CButton, CEdit) and cursor helper.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "MAP.h"

BOOL __fastcall MapGetCursor(POINT *pt)
{
    return GetCursorPos(pt);
}

// ---------------------------------------------------------------------------
// CControl
// ---------------------------------------------------------------------------
CControl::CControl()
{
    m_dragAccum = 0;
    m_flags = 0;
    m_state = 0;
    m_id = -1;
    m_userData = 0;
    m_type = -1;
    m_enabled = 1;
    m_inputActive = 1;
    m_stepSize = 80;
    m_color = 0xCEFFFF;
    memset(m_title, 0, sizeof(m_title));
}

CControl::~CControl()
{
}

// Defined in the same translation unit as CControl::~CControl so the widget
// destructor calls inline to the reference vptr reset plus operator delete.
MAP_2D::~MAP_2D()
{
    for (int i = 0; i < m_widgetCount; ++i)
    {
        if (m_widgets[i])
            delete m_widgets[i];
    }
    m_active = -1;
    m_widgetCount = 0;
    m_mouseDown = 0;
}

void CControl::SetTitle(const char *text)
{
    if (text)
        strcpy(m_title, text);
}

dword CControl::ProcessMessage(int *point, dword event, dword x, dword y)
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
    LONG top = m_rect.top;
    m_rect.right -= m_rect.left;
    m_rect.bottom -= top;
    m_rect.top = 0;
    m_rect.left = 0;
    return ::OffsetRect(&m_rect, dx, dy);
}

// ---------------------------------------------------------------------------
// CButton
// ---------------------------------------------------------------------------
int CButton::Setup(dword id, RECT *rect, dword state, dword flags, dword callback, dword user)
{
    m_id = (int)id;
    m_rect = *rect;
    m_state = (int)state;
    m_flags = (int)flags;
    m_callback = (UI_NOTIFY)callback;
    m_userData = user;
    return 1;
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

void CButton::SetState(int enabled)
{
    if (enabled)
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

void CButton::SetEnabled(dword enabled)
{
    m_enabled = enabled;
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

dword CButton::ProcessMessage(int *point, dword msg, dword wParam, dword lParam)
{
    POINT *pt = (POINT *)point;
    if (!m_enabled)
        return 0;

    switch (msg)
    {
        case WM_LBUTTONUP:
            if (::PtInRect(&m_rect, *pt) && m_dragging)
            {
                m_result = 1;
                Update();
            }
            ProcessMessage(point, 512, wParam, lParam);
            m_dragging = 0;
            return 0;

        case WM_LBUTTONDOWN:
            if (m_state == 3)
                return 0;
            if (!::PtInRect(&m_rect, *pt))
                return 0;
            m_dragX = pt->x - m_rect.left;
            m_dragY = pt->y - m_rect.top;
            m_dragOffset = -300;
            m_dragAccum = -300;
            m_dragging = 1;
            if (g_sound)
                g_sound->PlaySoundByName(m_title, 0, 0);
            ProcessMessage(point, 512, wParam, lParam);
            return 1;

        case WM_MOUSEMOVE:
        {
            BOOL inside = ::PtInRect(&m_rect, *pt);
            int hover;
            if (m_dragging)
                hover = (inside != 0) + 1;
            else
                hover = (inside != 0);
            if (m_state != 3 && hover != m_state)
            {
                if (hover == 1 && (m_flags & 2) == 0)
                    hover = 0;
                m_state = hover;
                Update();
            }
            if (!m_dragging)
                return 0;
            if (m_state != 2 && m_state != 1)
                return 0;
            Update();
            return 0;
        }

        case WM_TIMER:
            if (m_state != 3)
            {
                BOOL inside = ::PtInRect(&m_rect, *pt);
                int offset = m_dragOffset;
                int stepSize = m_stepSize;
                int steps = offset / stepSize;
                m_dragStep = steps;
                if (steps > 0)
                    m_dragOffset = offset - steps * stepSize;
                else
                    m_dragStep = 0;
                int currentOffset = m_dragOffset;
                if (currentOffset == -300)
                    m_dragStep = 1;
                if (inside)
                {
                    m_dragAccum += wParam;
                    m_dragOffset = wParam + currentOffset;
                }
                Update();
                m_dragStep = 0;
            }
            return 0;

        default:
            return 0;
    }
}

// ---------------------------------------------------------------------------
// CEdit (multi-line editable text panel)
// ---------------------------------------------------------------------------
int CEdit::Setup(dword id, RECT *rect, const char *fontName, int fontSize, dword surface, void *callback, void *user)
{
    m_tag = id;
    m_flags = 0x10;
    m_rect = *rect;
    m_maxLen = 0x1000;
    m_redraw = 0;
    m_cursor = 0;
    m_topLine = 0;
    m_callback = (UI_NOTIFY)callback;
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
    m_font->MeasureText(m_fontName, m_fontSize, 1, g_lineHeightSampleText, 0, &m_measuredHeight);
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

int CEdit::SetLineHeight(int height)
{
    int result = (m_rect.bottom - m_rect.top) / height;
    m_lineHeight = height;
    m_visibleLines = result;
    return result;
}

int CEdit::Layout(int, const char *text, int)
{
    const char *cursor = text;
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
    MAP_FONT_GLYPH *glyphs = m_font->m_fonts[fontId].glyphs;

    while (1)
    {
        int lineWidth = 0;
        int lineLength = 0;
        line[0] = 0;
        for (; lineWidth < maxWidth; ++lineLength)
        {
            char ch = *cursor;
            if (!ch)
                break;
            if (ch == 13 || ch == 10)
            {
                ++cursor;
                break;
            }
            lineWidth += glyphs[(unsigned char)*cursor++].cx;
        }

        const char *wordEnd = cursor;
        int keepLength = lineLength;
        bool lineKept = false;
        if (*cursor)
        {
            if (lineLength > 0)
            {
                while (1)
                {
                    unsigned char prevChar = (unsigned char)*(wordEnd - 1);
                    if (!prevChar)
                        break;
                    if ((prevChar < 0x41 || prevChar > 0x5A) && (prevChar < 0x61 || prevChar > 0x7A)
                        && (prevChar < 0x30 || prevChar > 0x39) && (prevChar < 0xC0 || prevChar > 0xDF)
                        && (prevChar < 0xE0 || prevChar > 0xFF))
                    {
                        if (!strchr(g_wordBreakChars, prevChar))
                            break;
                    }
                    lineWidth -= glyphs[(unsigned char)*wordEnd].cx;
                    --wordEnd;
                    if (--keepLength <= 0)
                        break;
                }
                if (keepLength > 0)
                {
                    cursor = wordEnd;
                    lineLength = keepLength;
                    lineKept = true;
                }
            }
            if (!lineKept)
            {
                while (lineLength != 0 && lineWidth > maxWidth)
                {
                    lineWidth -= glyphs[(unsigned char)*cursor].cx;
                    --lineLength;
                    --cursor;
                }
            }
        }
        if (*cursor == ' ')
        {
            char nextChar;
            do
            {
                nextChar = *++cursor;
            } while (nextChar == ' ');
        }
        if (lineLength)
        {
            if (line[lineLength - 1] == 13)
                --lineLength;
            if (lineLength && line[lineLength - 1] == 10)
                --lineLength;
        }
        m_lines[lineIndex].count = lineLength;
        m_lines[lineIndex].width = lineWidth;
        m_lines[lineIndex + 1].start = cursor;
        ++lineIndex;
        if (!*cursor || lineIndex >= 511)
            return lineIndex;
    }
}

void CEdit::SetText(const char *text)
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

int CEdit::SetText(int value)
{
    char source[256];
    m_relayout = 1;
    memset(m_text, 0, 0x1000);
    sprintf(source, g_integerTextFormat, value);
    if (source)
    {
        m_relayout = 1;
        int len = (int)strlen(source);
        if (len >= 4096)
            len = 4095;
        memset(m_text, 0, 0x1000);
        strncpy(m_text, source, len);
        m_text[len] = 0;
        m_topLine = 0;
        m_cursor = 0;
        if (m_enabled)
            Update();
    }
    return 0;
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
                memset(m_maskedText, 0x2A, strlen(m_text));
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
        m_lastEvent = 0xFFFFFFFF;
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
        int len = (int)strlen(m_text);
        result = m_maxLen - 1;
        if (len < result)
        {
            if (m_cursor != len)
            {
                if (4095 > m_cursor)
                {
                    for (int j = 4095; j > m_cursor; --j)
                        m_text[j] = m_text[j - 1];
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
    }
    return result;
}

void CEdit::HandleKey(int key)
{
    int cursor;
    switch (key)
    {
        case VK_DELETE:
        {
            if (m_clearFlag)
            {
                m_text[0] = 0;
                m_clearFlag = 0;
            }
            int len = (int)strlen(m_text);
            if (len > 0)
            {
                cursor = m_cursor;
                if (cursor >= len)
                {
                    m_redraw = 1;
                    break;
                }
                memcpy(&m_text[m_cursor], &m_text[m_cursor + 1], 0xFFE - m_cursor);
                m_redraw = 1;
                break;
            }
            break;
        }
        case VK_LEFT:
            cursor = m_cursor;
            m_clearFlag = 0;
            if (cursor <= 0)
            {
                m_redraw = 1;
                break;
            }
            m_cursor = --cursor;
            m_redraw = 1;
            return;
        case VK_RIGHT:
            m_clearFlag = 0;
            if ((unsigned int)m_cursor >= strlen(m_text))
            {
                m_redraw = 1;
                break;
            }
            m_cursor = m_cursor + 1;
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
        {
            if (m_clearFlag)
            {
                m_text[0] = 0;
                m_clearFlag = 0;
                m_cursor = 0;
            }
            int len = (int)strlen(m_text);
            if (len >= 0)
            {
                cursor = m_cursor;
                if (cursor > 0)
                {
                    if (cursor != len)
                        memcpy(&m_text[cursor - 1], &m_text[cursor], 0xFFF - cursor);
                    else
                        m_text[len - 1] = 0;
                    cursor = m_cursor - 1;
                    m_cursor = cursor;
                    m_redraw = 1;
                }
            }
            m_redraw = 1;
            break;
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

dword CEdit::ProcessMessage(int *point, dword event, dword wParam, dword lParam)
{
    if (!m_enabled)
        return 0;
    POINT *pt = (POINT *)point;
    m_lastEvent = event;
    m_lastWParam = wParam;
    m_lastLParam = lParam;

    switch ((unsigned int)event)
    {
        case WM_MOUSEMOVE:
            if (PointInRect(point, (int *)&m_rect))
            {
                m_clickLine = (pt->y - m_rect.top) / m_lineHeight + m_topLine;
            }
            break;
        case WM_KEYDOWN:
            if (m_inputEnabled)
            {
                m_relayout = 1;
                HandleKey(wParam);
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
                InputChar((unsigned int)wParam);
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
                dword tick = GetTickCount() % 0x1F4;
                dword blink = tick > 0xFA ? 1 : 0;
                if (m_blinkState != (int)blink)
                {
                    m_blinkState = (int)blink;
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
                m_clickLine = (pt->y - m_rect.top) / m_lineHeight + m_topLine;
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

// Defined in the same translation unit as CControl::~CControl so the explicit
// base destructor call inlines to the vptr reset seen in the reference.
int CScrollBar::Reset()
{
    m_enabled = 1;
    m_pageSize = 0;
    m_callback = 0;
    static_cast<CControl *>(this)->~CControl();
    return 0;
}
