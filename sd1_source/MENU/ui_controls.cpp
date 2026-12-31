#include "MENU.h"
#include "sound_api.h"
#include "MENU_ui.h"
#include "MENU_font.h"

void CControl::SetTitle(const char *text)
{
    if (text)
        strcpy(m_title, text);
}

dword CControl::ProcessMessage(int *, dword, dword, dword)
{
    return 1;
}

void CControl::SetEnabled(dword value)
{
    m_enabled = value;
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

dword CControl::SetWidth(dword value)
{
    if (value > 0u)
        m_stepSize = value;
    return value;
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
    m_id = id;
    m_rect = *rect;
    m_state = state;
    m_flags = flags;
    m_callback = callback;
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

void CButton::SetEnabled(dword value)
{
    m_enabled = value;
    if (!value)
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

dword CButton::ProcessMessage(int *point, dword event, dword wParam, dword lParam)
{
    POINT *cursorPoint = (POINT *)point;
    if (!m_enabled)
        return 0;

    switch (event)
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
            if (g_menu2dSound)
            {
                SOUND_API *sound = (SOUND_API *)g_menu2dSound;
                sound->PlaySoundByName(m_title, 0, 0);
            }
            ProcessMessage(point, 512, wParam, lParam);
            return 1;

        case WM_MOUSEMOVE:
        {
            BOOL inside = ::PtInRect(&m_rect, *cursorPoint);
            int hover;
            if (m_dragging)
                hover = (inside ? 1 : 0) + 1;
            else
                hover = inside ? 1 : 0;
            if (m_state != 3 && hover != m_state)
            {
                if (hover == 1 && !(m_flags & 2))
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
                BOOL inside = ::PtInRect(&m_rect, *cursorPoint);
                int dragOffset = m_dragOffset;
                int stepSize = m_stepSize;
                int steps = dragOffset / stepSize;
                m_dragStep = steps;
                if (steps > 0)
                    m_dragOffset = dragOffset - steps * stepSize;
                else
                    m_dragStep = 0;
                int remainingOffset = m_dragOffset;
                if (remainingOffset == -300)
                    m_dragStep = 1;
                if (inside)
                {
                    m_dragAccum += wParam;
                    m_dragOffset = wParam + remainingOffset;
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

int CEdit::Setup(dword id, RECT *rect, const char *fontName, int fontSize, dword surface, UI_NOTIFY callback,
                 dword user)
{
    m_tag = (dword)id;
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
    ((FONT *)m_font)->MeasureText(m_fontName, m_fontSize, 1, "ABCD", 0, &m_measuredHeight);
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
    int fontId = ((FONT *)m_font)->GetFontId(m_fontName, m_fontSize);
    if (fontId < 0)
        return 0;

    int maxWidth = 2 * (m_rect.right - m_rect.left) - 20;
    FONT_GLYPH *glyphs = ((FONT *)m_font)->m_fonts[fontId].glyphs;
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
    if (text)
    {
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
            {
                layoutCount = Layout(21, m_text, m_maxWidth);
            }
            else
            {
                memset(m_maskedText, 0x2A, strlen(m_text));
                m_maskedText[strlen(m_text)] = 0;
                layoutCount = Layout(21, m_maskedText, m_maxWidth);
            }
            m_lineCount = layoutCount;
            m_relayout = 0;
        }

        int line = 0;
        int lineCount = m_lineCount;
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
                m_topLine = m_topLine + 1;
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

void CEdit::SetEnabled(dword value)
{
    if (m_enabled != (int)value)
    {
        m_enabled = (int)value;
        if (value)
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
                m_clickLine = (cursorPoint->y - m_rect.top) / m_lineHeight + m_topLine;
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
                dword tick = GetTickCount() % 500;
                int blink = tick > 250 ? 1 : 0;
                if (m_blinkState != blink)
                {
                    m_blinkState = blink;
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
                m_result = 100;
                m_clickLine = (cursorPoint->y - m_rect.top) / m_lineHeight + m_topLine;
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

const char *__fastcall FindLayoutToken(const char *text, const char *needle)
{
    const char *cursor = text;
    const char *needleStart;
    int textLength;
    int needleLength;
    int scanPos;
    int scanLength;
    if (!text || !needle)
        goto fail;
    needleStart = needle;
    if (!strlen(text))
        goto fail;
    textLength = (int)strlen(text);
    needleLength = (int)strlen(needle);
    scanPos = 0;
    if (textLength > 0)
    {
        scanLength = textLength;
        do
        {
            const char *matchStart = cursor;
            if (*cursor == *needle)
            {
                int matchedLength = 0;
                if (needleLength <= 0)
                    goto found;
                while (1)
                {
                    if (*cursor++ != *needle++)
                        break;
                    if (++matchedLength >= needleLength)
                        goto found;
                }
                needle = needleStart;
                cursor = matchStart;
            }
            ++cursor;
            ++scanPos;
        } while (scanPos < textLength);
        goto fail;
    }
    if (scanLength == 0)
        goto fail;
found:
    while (*cursor == ' ')
        ++cursor;
    return cursor;
fail:
    return 0;
}

void CScrollBar::Update()
{
}

dword CScrollBar::ProcessMessage(int *, dword, dword, dword)
{
    return 0;
}

CScrollBar::CScrollBar()
{
}

int CScrollBar::Setup(int id, RECT *rect, int pageSize, UI_NOTIFY callback, dword user)
{
    m_id = id;
    m_state = -1;
    m_rect = *rect;
    m_enabled = 1;
    m_callback = callback;
    m_scrollPos = 0;
    m_pageSize = pageSize;
    m_userData = user;
    m_scrollMin = 0;
    m_scrollMax = 0;
    m_scrollDown = 0;
    m_scrollUp = 0;
    m_visible = 1;
    unk_1AC = 0;
    m_dirty = 0;
    UpdateScrollBar();
    return 1;
}

void CScrollBar::SetEnabled(dword)
{
}

void CScrollBar::UpdateScrollBar()
{
    int top = m_rect.top;
    float height = (float)(m_rect.bottom - top);
    int start = m_scrollMin;
    float rangeF = (float)(m_scrollMax - start);
    float denom = (rangeF != g_zeroFloat) ? rangeF : g_oneFloat;
    int page = m_pageSize;
    float pageF = (float)page;
    float avail = height - g_scrollBarMargin;
    int thumb = (int)(avail * pageF / denom);
    m_thumbSize = thumb;
    if (m_thumbSize < 0)
        m_thumbSize = 1;
    if ((float)m_thumbSize > avail)
        m_thumbSize = (int)avail;
    float track = height - (float)m_thumbSize - g_scrollBarMargin;
    float scrollRange = rangeF - pageF;
    if (scrollRange == g_zeroFloat)
        scrollRange = g_oneFloat;
    int pos = (int)((float)(m_scrollPos - start) * track / scrollRange + (float)top);
    m_thumbPos = pos;
    SetEnabled(m_scrollMax - start >= page);
}

void CScrollBar::SetPageSize(int pageSize)
{
    m_pageSize = pageSize;
    UpdateScrollBar();
}

void CScrollBar::SetScrollPos(int scrollPos)
{
    int old = m_scrollPos;
    int min = m_scrollMin;
    m_scrollPos = scrollPos;
    if (scrollPos < min)
        m_scrollPos = min;
    int max = m_scrollMax;
    if (scrollPos > max)
        m_scrollPos = max;
    int page = m_pageSize;
    if (max - min >= page)
    {
        int limit = max - page;
        if (m_scrollPos >= limit)
            m_scrollPos = limit;
    }
    if (max - min <= page)
        m_scrollPos = min;
    if (m_scrollPos != old)
        m_dirty = 1;
    UpdateScrollBar();
}

void CScrollBar::SetScrollRange(int scrollPos, int scrollMin, int scrollMax)
{
    m_scrollPos = scrollPos;
    m_scrollMin = scrollMin;
    m_scrollMax = scrollMax;
    if (scrollPos < scrollMin)
        m_scrollPos = scrollMin;
    if (scrollPos > scrollMax)
        m_scrollPos = scrollMax;
    int page = m_pageSize;
    if (scrollMax - scrollMin >= page && m_scrollPos >= scrollMax - page)
        m_scrollPos = scrollMax - page;
    UpdateScrollBar();
}
