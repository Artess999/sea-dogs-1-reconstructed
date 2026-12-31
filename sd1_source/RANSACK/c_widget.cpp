#include <windows.h>
#include "sound_api.h"
#include <stdio.h>
#include <string.h>
#include "RANSACK.h"
#include "RANSACK_widget.h"
#include "RANSACK_2d.h"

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
        if (point[1] >= rect[1] && point[1] <= rect[3])
            return 1;
    }
    return 0;
}

void CControl::SetEnabled(dword active)
{
    m_enabled = active;
}

dword CControl::SetWidth(dword size)
{
    if (size > 0u)
        m_stepSize = size;
    return size;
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

CControl::~CControl()
{
}

int CScrollBar::Reset()
{
    m_enabled = 1;
    m_pageSize = 0;
    m_callback = 0;
    CControl::~CControl();
    return 0;
}

UI_2D::~UI_2D()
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

int CButton::Setup(dword id, RECT *rect, dword state, dword flags, UI_NOTIFY callback, dword userData)
{
    m_id = id;
    m_rect = *rect;
    m_state = state;
    m_flags = flags;
    m_callback = callback;
    m_userData = userData;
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

void CButton::SetState(int state)
{
    m_state = state;
    m_result = 0;
    m_dragStep = 0;
    Update();
}

void CButton::SetEnabledState(int enabled)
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

void CButton::SetEnabled(dword active)
{
    m_enabled = active;
    if (!active)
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
    POINT *cursorPoint = (POINT *)point;
    if (!m_enabled)
        return 0;

    switch (msg)
    {
        case WM_LBUTTONUP:
            if (::PtInRect(&m_rect, *cursorPoint) && m_dragging)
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
            if (!::PtInRect(&m_rect, *cursorPoint))
                return 0;
            m_dragX = cursorPoint->x - m_rect.left;
            m_dragY = cursorPoint->y - m_rect.top;
            m_dragOffset = -300;
            m_dragAccum = -300;
            m_dragging = 1;
            if (g_ransack2dSound)
            {
                SOUND_API *sound = g_ransack2dSound;
                sound->PlaySoundByName(m_title, 0, 0);
            }
            ProcessMessage(point, 512, wParam, lParam);
            return 1;

        case WM_MOUSEMOVE:
        {
            BOOL inside = ::PtInRect(&m_rect, *cursorPoint);
            int hover = m_dragging ? ((inside != 0) + 1) : (inside != 0);
            if (m_state != 3 && hover != m_state)
            {
                if (hover == 1)
                {
                    if (!(m_flags & 2))
                        hover = 0;
                }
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
                BOOL inside = ::PtInRect(&m_rect, *cursorPoint);
                int dragOffset = m_dragOffset;
                int repeatPeriod = m_stepSize;
                int dragSteps = dragOffset / repeatPeriod;
                m_dragStep = dragSteps;
                if (dragSteps > 0)
                    m_dragOffset = dragOffset - dragSteps * repeatPeriod;
                else
                    m_dragStep = 0;
                int dragRemainder = m_dragOffset;
                if (dragRemainder == -300)
                    m_dragStep = 1;
                if (inside)
                {
                    m_dragAccum += wParam;
                    m_dragOffset = wParam + dragRemainder;
                }
                Update();
                m_dragStep = 0;
            }
            return 0;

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

int CEdit::Setup(dword tag, RECT *rect, const char *fontName, int fontSize, dword surface, UI_NOTIFY callback,
                 dword userData)
{
    m_tag = (dword)tag;
    m_flags = 0x10;
    m_rect = *rect;
    m_maxLen = UI_EDIT_TEXT_CAPACITY;
    m_redraw = 0;
    m_cursor = 0;
    m_topLine = 0;
    m_callback = callback;
    m_userData = userData;
    m_lineCount = 0;
    m_blinkState = 0;
    m_clearFlag = 0;
    m_surface = surface;
    m_fontSize = fontSize;
    if (fontSize <= 0)
        return 0;

    strcpy(m_fontName, fontName);
    m_mode = 0;
    RansackMeasureText(m_font, m_fontName, m_fontSize, 1, "ABCD", 0, &m_measuredHeight);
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
    FONT_ENTRY *entry = &m_font->m_fonts[fontId];
    FONT_GLYPH *glyphs = entry->glyphs;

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

        const char *wrapPos = scan;
        int keepCount = charCount;
        if (*scan)
        {
            if (charCount > 0)
            {
                while (1)
                {
                    unsigned char prevChar = (unsigned char)*(wrapPos - 1);
                    if (!prevChar)
                        break;
                    if ((prevChar < 0x41 || prevChar > 0x5A) && (prevChar < 0x61 || prevChar > 0x7A)
                        && (prevChar < 0x30 || prevChar > 0x39) && (prevChar < 0xC0 || prevChar > 0xDF)
                        && (prevChar < 0xE0 || prevChar > 0xFF))
                    {
                        if (!strchr(".,;:\"'()^%$!?<>&", prevChar))
                            break;
                    }
                    lineWidth -= glyphs[(unsigned char)*wrapPos].cx;
                    --wrapPos;
                    --keepCount;
                    if (keepCount <= 0)
                        break;
                }
            }
            if (keepCount > 0)
            {
                scan = wrapPos;
                charCount = keepCount;
            }
            else
            {
                while (charCount)
                {
                    if (lineWidth <= maxWidth)
                        break;
                    lineWidth -= glyphs[(unsigned char)*scan].cx;
                    --charCount;
                    --scan;
                }
            }
        }
        if (*scan == ' ')
        {
            char spaceChar;
            do
            {
                spaceChar = *++scan;
            } while (spaceChar == ' ');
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

void CEdit::SetIntText(int value)
{
    char source[256];
    m_relayout = 1;
    memset(m_text, 0, sizeof(m_text));
    sprintf(source, "%d", value);
    if (source)
    {
        m_relayout = 1;
        int length = (int)strlen(source);
        if (length >= UI_EDIT_TEXT_CAPACITY)
            length = UI_EDIT_TEXT_CAPACITY - 1;
        memset(m_text, 0, sizeof(m_text));
        strncpy(m_text, source, length);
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

void CEdit::SetEnabled(dword active)
{
    if (m_enabled != (int)active)
    {
        m_enabled = (int)active;
        if (active)
            Update();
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
done:
    return result;
}

void CEdit::HandleKey(int key)
{
    int result = key - 8;
    switch (key)
    {
        case VK_DELETE:
        {
            if (m_clearFlag)
            {
                m_text[0] = 0;
                m_clearFlag = 0;
            }
            result = 0;
            int length = (int)strlen(m_text);
            if (length > 0)
            {
                result = m_cursor;
                if (result >= length)
                {
                    m_redraw = 1;
                    break;
                }
                memcpy(&m_text[m_cursor], &m_text[m_cursor + 1], sizeof(m_text) - 2 - m_cursor);
                m_redraw = 1;
                break;
            }
            break;
        }
        case VK_LEFT:
            result = m_cursor;
            m_clearFlag = 0;
            if (result <= 0)
            {
                m_redraw = 1;
                break;
            }
            m_cursor = --result;
            m_redraw = 1;
            return;
        case VK_RIGHT:
            result = 0;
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
            int length = (int)strlen(m_text);
            result = 0;
            if (length >= 0)
            {
                result = m_cursor;
                if (result > 0)
                {
                    if (result != length)
                        memcpy(&m_text[result - 1], &m_text[result], sizeof(m_text) - 1 - result);
                    else
                        m_text[length - 1] = 0;
                    result = m_cursor - 1;
                    m_cursor = result;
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

void CEdit::Update()
{
    if (m_enabled)
    {
        if (m_relayout)
        {
            int computedLineCount;
            if (m_mode == 0)
            {
                computedLineCount = Layout(21, m_text, m_maxWidth);
            }
            else
            {
                memset(m_maskedText, 0x2A, strlen(m_text));
                m_maskedText[strlen(m_text)] = 0;
                computedLineCount = Layout(21, m_maskedText, m_maxWidth);
            }
            m_lineCount = computedLineCount;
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

dword CEdit::ProcessMessage(int *point, dword event, dword wParam, dword lParam)
{
    POINT *cursorPoint = (POINT *)point;
    if (!m_enabled)
        return 0;
    m_lastEvent = event;
    m_lastWParam = wParam;
    m_lastLParam = lParam;

    switch ((unsigned int)event)
    {
        case WM_MOUSEMOVE:
            if (PointInRect(point, (int *)&m_rect))
            {
                m_clickLine = (cursorPoint->y - m_rect.top) / m_lineHeight + m_topLine;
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
                m_clickLine = (cursorPoint->y - m_rect.top) / m_lineHeight + m_topLine;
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
