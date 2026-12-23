#include <windows.h>
#include "sound_api.h"
#include <stdio.h>
#include <string.h>
#include "RANSACK.h"
#include "RANSACK_widget.h"
#include "RANSACK_2d.h"

// Minimal typed view of the engine interface stored in g_ransack2dSound.
// Only the virtual slot at +4 is used (play a UI sound by name).

// ---------------------------------------------------------------------------
// RansackControl
// ---------------------------------------------------------------------------

// 0x1000A910
void RansackControl::SetText(const char *text)
{
    if (text)
        strcpy(m_title, text);
}

// 0x1000A950
int RansackControl::Process(POINT *, int, int, int)
{
    return 1;
}

// 0x1000A970
BOOL RansackControl::PointInRect(RECT *pointRect, RECT *boundsRect)
{
    if (pointRect->left >= boundsRect->left && pointRect->left <= boundsRect->right)
    {
        if (pointRect->top >= boundsRect->top && pointRect->top <= boundsRect->bottom)
            return 1;
    }
    return 0;
}

// 0x1000A960
void RansackControl::SetActive(int active)
{
    m_enabled = active;
}

// 0x1000A9B0
int RansackControl::SetSize(int size)
{
    if (size > 0u)
        m_repeatPeriod = size;
    return size;
}

// 0x1000A9C0
BOOL RansackControl::OffsetPosition(int dx, int dy)
{
    LONG top = m_rect.top;
    m_rect.right -= m_rect.left;
    m_rect.bottom -= top;
    m_rect.top = 0;
    m_rect.left = 0;
    return OffsetRect(&m_rect, dx, dy);
}

// 0x1000AF30
RansackControl::~RansackControl()
{
}

// 0x1000DDD0
int RansackEditBox::Reset()
{
    m_enabled = 1;
    m_pageSize = 0;
    m_callback = 0;
    RansackControl::~RansackControl();
    return 0;
}

Ransack2D::~Ransack2D()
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

// ---------------------------------------------------------------------------
// RansackButton
// ---------------------------------------------------------------------------

// 0x1000AA00
RansackButton::RansackButton(void *owner)
{
    m_owner = owner;
    m_dragging = 0;
    m_dragStep = 0;
    unk_17C = 0;
    m_result = 0;
    m_callback = 0;
    strcpy(m_title, g_strClick);
}

// 0x1000AA70
int RansackButton::Setup(int id, RECT *rect, int state, int flags, int callback, int userData)
{
    m_id = id;
    m_rect = *rect;
    m_flags = flags;
    m_state = state;
    m_userData = userData;
    m_callback = (RANSACK_NOTIFY)callback;
    return 1;
}

// 0x1000AAC0 (slot 1)
void RansackButton::Update()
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

// 0x1000AB00
void RansackButton::SetState(int state)
{
    m_state = state;
    m_result = 0;
    m_dragStep = 0;
    Update();
}

// 0x1000AB20
void RansackButton::SetEnabledState(int enabled)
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

// 0x1000AB70 (slot 4)
void RansackButton::SetActive(int active)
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

// 0x1000ABA0 (slot 3)
BOOL RansackButton::PointInRect(RECT *, RECT *)
{
    return 0;
}

// 0x1000ABB0 (slot 2)
int RansackButton::Process(POINT *pt, int msg, int wParam, int lParam)
{
    if (!m_enabled)
        return 0;

    switch (msg)
    {
        case WM_TIMER:  // WM_TIMER
            if (m_state != 3)
            {
                BOOL inside = ::PtInRect(&m_rect, *pt);
                int dragOffset = m_dragOffset;
                int repeatPeriod = m_repeatPeriod;
                int dragSteps = dragOffset / repeatPeriod;
                m_dragStep = dragSteps;
                if (dragSteps <= 0)
                    m_dragStep = 0;
                else
                    m_dragOffset = dragOffset % repeatPeriod;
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

        case WM_MOUSEMOVE:  // WM_MOUSEMOVE
        {
            BOOL inside = ::PtInRect(&m_rect, *pt);
            int hover = m_dragging ? ((int)inside + 1) : (int)inside;
            if (m_state != 3 && hover != m_state)
            {
                if (hover == 1)
                    hover = (m_flags & 2) != 0;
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

        case WM_LBUTTONDOWN:  // WM_LBUTTONDOWN
            if (m_state == 3)
                return 0;
            if (!::PtInRect(&m_rect, *pt))
                return 0;
            m_dragX = pt->x - m_rect.left;
            m_dragY = pt->y - m_rect.top;
            m_dragOffset = -300;
            m_dragAccum = -300;
            m_dragging = 1;
            if (g_ransack2dSound)
            {
                SOUND_API *sound = reinterpret_cast<SOUND_API *>(g_ransack2dSound);
                sound->PlaySoundByName(m_title, 0, 0);
            }
            Process(pt, 512, wParam, lParam);
            return 1;

        case WM_LBUTTONUP:  // WM_LBUTTONUP
            if (::PtInRect(&m_rect, *pt) && m_dragging)
            {
                m_result = 1;
                Update();
            }
            Process(pt, 512, wParam, lParam);
            m_dragging = 0;
            return 0;

        default:
            return 0;
    }
}

// ---------------------------------------------------------------------------
// RansackTextPanel
// ---------------------------------------------------------------------------

// 0x1000AF00
RansackTextPanel::RansackTextPanel()
{
    m_callback = 0;
    m_maxLen = 0x1000;
    m_relayout = 1;
}

// 0x1000AF40
int RansackTextPanel::Setup(int tag, RECT *rect, const char *fontName, int fontSize, int surface, int callback,
                            int userData)
{
    m_tag = (dword)tag;
    m_flags = 0x10;
    m_rect = *rect;
    m_maxLen = 0x1000;
    m_redraw = 0;
    m_cursor = 0;
    m_topLine = 0;
    m_callback = (RANSACK_NOTIFY)callback;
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
    RansackMeasureText(m_font, m_fontName, m_fontSize, 1, g_strABCD_6, 0, &m_measuredHeight);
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

// 0x1000B090
int RansackTextPanel::Layout(int, const char *text, int)
{
    const char *scan = text;
    char line[1024];
    line[0] = 0;
    if (!strlen(text))
        return 0;

    m_lines[0].start = text;
    int fontId = RansackGetFontId(m_font, m_fontName, m_fontSize);
    if (fontId < 0)
        return 0;

    int maxWidth = 2 * (m_rect.right - m_rect.left) - 20;
    RANSACK_FONT_ENTRY *entry = &m_font->m_fonts[fontId];
    RANSACK_FONT_GLYPH *glyphs = entry->glyphs;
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

        int keepCount = charCount;
        const char *wrapPos = scan;
        int candidateCount = charCount;
        if (*scan)
        {
            int emptyLine = (charCount == 0);
            bool lineKept = false;
            if (charCount > 0)
            {
                while (1)
                {
                    unsigned char prevChar = (unsigned char)*(wrapPos - 1);
                    if (!prevChar)
                        break;
                    if ((prevChar < 0x41 || prevChar > 0x5A) && (prevChar < 0x61 || prevChar > 0x7A)
                        && (prevChar < 0x30 || prevChar > 0x39) && (prevChar < 0xC0 || prevChar > 0xDF)
                        && (prevChar < 0xE0))
                    {
                        char *punctPos = strchr(g_strPunctuationChars, (unsigned char)*(wrapPos - 1));
                        keepCount = candidateCount;
                        if (!punctPos)
                            break;
                    }
                    lineWidth -= glyphs[(unsigned char)*wrapPos].cx;
                    --wrapPos;
                    candidateCount = --keepCount;
                    if (keepCount <= 0)
                        break;
                }
                if (keepCount > 0)
                {
                    scan = wrapPos;
                    charCount = keepCount;
                    lineKept = true;
                }
                else
                {
                    emptyLine = (charCount == 0);
                }
            }
            if (!lineKept && !emptyLine)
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
        if (!*scan || lineIndex >= 511)
            return lineIndex;
    }
}

// 0x1000B280
void RansackTextPanel::SetText(char *text)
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

// 0x1000B300
void RansackTextPanel::SetText(int value)
{
    char source[256];
    m_relayout = 1;
    memset(m_text, 0, 0x1000);
    sprintf(source, g_strFormatInt_79, value);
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
}

// 0x1000B3C0
int RansackTextPanel::SetInputEnabled(int value)
{
    m_inputActive = value;
    m_inputEnabled = value;
    return value;
}

// 0x1000B520 (slot 4)
void RansackTextPanel::SetActive(int active)
{
    if (m_enabled != active)
    {
        m_enabled = active;
        if (active)
            Update();
    }
}

// 0x1000B540
int RansackTextPanel::InputChar(unsigned int ch)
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
done:
    return result;
}

// 0x1000B640
int RansackTextPanel::HandleKey(int key)
{
    int result = key - 8;
    switch (key)
    {
        case VK_BACK:
        {
            if (m_clearFlag)
            {
                m_text[0] = 0;
                m_clearFlag = 0;
                m_cursor = 0;
            }
            result = 0;
            int len = (int)strlen(m_text);
            if (len >= 0)
            {
                result = m_cursor;
                if (result > 0)
                {
                    if (result == len)
                        m_text[len - 1] = 0;
                    else
                        memcpy(&m_text[result - 1], &m_text[result], 4095 - result);
                    int old = m_cursor;
                    m_redraw = 1;
                    result = old - 1;
                    m_cursor = result;
                }
            }
            m_redraw = 1;
            return result;
        }
        case VK_RETURN:
            m_clearFlag = 0;
            m_result = 1;
            m_redraw = 1;
            return result;
        case VK_END:
        case VK_HOME:
        case VK_UP:
        case VK_DOWN:
            m_clearFlag = 0;
            m_redraw = 1;
            return result;
        case VK_LEFT:
            result = m_cursor;
            m_clearFlag = 0;
            if (result <= 0)
            {
                m_redraw = 1;
                return result;
            }
            m_cursor = --result;
            m_redraw = 1;
            return result;
        case VK_RIGHT:
            result = 0;
            m_clearFlag = 0;
            if ((unsigned int)m_cursor >= strlen(m_text))
            {
                m_redraw = 1;
                return result;
            }
            m_cursor = m_cursor + 1;
            m_redraw = 1;
            return result;
        case VK_DELETE:
        {
            if (m_clearFlag)
            {
                m_text[0] = 0;
                m_clearFlag = 0;
            }
            result = 0;
            int len = (int)strlen(m_text);
            if (len <= 0)
                return result;
            result = m_cursor;
            if (result >= len)
            {
                m_redraw = 1;
                return result;
            }
            result = 4094 - result;
            memcpy(&m_text[m_cursor], &m_text[m_cursor + 1], result);
            m_redraw = 1;
            return result;
        }
        default:
            m_redraw = 1;
            return result;
    }
}

// 0x1000B860 (slot 5)
void RansackTextPanel::OnEvent()
{
    if (m_blinkState)
    {
        m_blinkState = 0;
        m_redraw = 1;
    }
    Update();
}

// 0x1000B3D0 (slot 1)
void RansackTextPanel::Update()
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
        m_lastEvent = (dword)-1;
        m_lastWParam = 0;
        m_lastLParam = 0;
    }
}

// 0x1000B890 (slot 2)
int RansackTextPanel::Process(POINT *pt, int event, int wParam, int lParam)
{
    if (!m_enabled)
        return 0;
    m_lastEvent = event;
    m_lastWParam = wParam;
    m_lastLParam = lParam;

    switch ((unsigned int)event)
    {
        case WM_MOUSEMOVE:
            if (PointInRect((RECT *)pt, &m_rect))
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
            if (PointInRect((RECT *)pt, &m_rect))
            {
                m_result = 1;
                Update();
                return 1;
            }
            break;
        case WM_LBUTTONUP:
            if (PointInRect((RECT *)pt, &m_rect))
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
