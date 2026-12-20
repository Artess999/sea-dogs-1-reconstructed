#include "MENU.h"
#include "sound_api.h"
#include "MENU_ui.h"
#include "MENU_font.h"

// ---------------------------------------------------------------------------
// MenuControl
// ---------------------------------------------------------------------------

// 0x1000DDA0
void MenuControl::SetText(const char *text)
{
    if (text)
        strcpy(m_title, text);
}

// 0x1000DDE0
int MenuControl::Process(POINT *, int, int, int)
{
    return 1;
}

// 0x1000DDF0
void MenuControl::SetActive(int v)
{
    m_enabled = v;
}

// 0x1000DE00
BOOL MenuControl::PointInRect(RECT *a, RECT *b)
{
    if (a->left >= b->left && a->left <= b->right)
    {
        if (a->top >= b->top && a->top <= b->bottom)
            return 1;
    }
    return 0;
}

// 0x1000DE40
int MenuControl::SetSize(int v)
{
    if (v != 0)
        m_70 = v;
    return v;
}

// 0x1000DE50
BOOL MenuControl::OffsetPosition(int dx, int dy)
{
    LONG top = m_rect.top;
    m_rect.right -= m_rect.left;
    m_rect.bottom -= top;
    m_rect.top = 0;
    m_rect.left = 0;
    return OffsetRect(&m_rect, dx, dy);
}

// ---------------------------------------------------------------------------
// MenuButton
// ---------------------------------------------------------------------------

// 0x1000DE90
MenuButton::MenuButton(void *owner)
{
    m_owner = owner;
    m_dragging = 0;
    m_dragStep = 0;
    unk_17C = 0;
    m_24 = 0;
    m_callback = 0;
    strcpy(m_title, aClick);
}

// 0x1000DF10
int MenuButton::Setup(int a2, RECT *rect, int a4, int a5, int a6, int a7)
{
    m_1C = a2;
    m_rect = *rect;
    m_28 = a5;
    m_20 = a4;
    m_44 = a7;
    m_callback = (MENU_NOTIFY)a6;
    return 1;
}

// 0x1000DF60
void MenuButton::GetCallback()
{
    if (m_enabled)
    {
        if (m_20 == 3)
        {
            m_24 = 0;
            m_dragStep = 0;
        }
        if (m_callback)
            m_callback(this, m_44);
        m_24 = 0;
    }
}

// 0x1000DFA0
void MenuButton::SetState(int state)
{
    m_20 = state;
    m_24 = 0;
    m_dragStep = 0;
    GetCallback();
}

// 0x1000DFC0
void MenuButton::SetEnabledState(int enabled)
{
    if (enabled)
    {
        if (m_20 == 3)
        {
            m_20 = 0;
            m_24 = 0;
            m_dragStep = 0;
            GetCallback();
        }
    }
    else
    {
        if (m_20 != 3)
        {
            m_20 = 3;
            m_24 = 0;
            m_dragStep = 0;
            m_dragging = 0;
            GetCallback();
        }
    }
}

// 0x1000E010
void MenuButton::SetActive(int v)
{
    m_enabled = v;
    if (!v)
    {
        if (m_20 == 1 || m_20 == 2)
            m_20 = 0;
    }
    m_24 = 0;
    GetCallback();
}

// 0x1000E040
BOOL MenuButton::PointInRect(RECT *, RECT *)
{
    return 0;
}

// 0x1000E050
int MenuButton::Process(POINT *pt, int msg, int wParam, int lParam)
{
    if (!m_enabled)
        return 0;

    switch (msg)
    {
        case 275:
            if (m_20 != 3)
            {
                BOOL inside = ::PtInRect(&m_rect, *pt);
                int v19 = m_dragOffset;
                int v20 = m_70;
                int q = v19 / v20;
                m_dragStep = q;
                if (q <= 0)
                    m_dragStep = 0;
                else
                    m_dragOffset = v19 % v20;
                int v21 = m_dragOffset;
                if (v21 == -300)
                    m_dragStep = 1;
                if (inside)
                {
                    m_48 += wParam;
                    m_dragOffset = wParam + v21;
                }
                GetCallback();
                m_dragStep = 0;
            }
            return 0;

        case 512:
        {
            BOOL inside = ::PtInRect(&m_rect, *pt);
            int hover;
            if (m_dragging)
                hover = (inside ? 1 : 0) + 1;
            else
                hover = inside ? 1 : 0;
            if (m_20 != 3 && hover != m_20)
            {
                if (hover == 1)
                    hover = (m_28 & 2) != 0;
                m_20 = hover;
                GetCallback();
            }
            if (!m_dragging)
                return 0;
            if (m_20 != 2 && m_20 != 1)
                return 0;
            GetCallback();
            return 0;
        }

        case 513:
            if (m_20 == 3)
                return 0;
            if (!::PtInRect(&m_rect, *pt))
                return 0;
            m_dragX = pt->x - m_rect.left;
            m_dragY = pt->y - m_rect.top;
            m_dragOffset = -300;
            m_48 = -300;
            m_dragging = 1;
            if (dword_1001F7F0)
            {
                SOUND_API *sound = (SOUND_API *)dword_1001F7F0;
                sound->v01(m_title, 0, 0);
            }
            Process(pt, 512, wParam, lParam);
            return 1;

        case 514:
            if (::PtInRect(&m_rect, *pt) && m_dragging)
            {
                m_24 = 1;
                GetCallback();
            }
            Process(pt, 512, wParam, lParam);
            m_dragging = 0;
            return 0;

        default:
            return 0;
    }
}

// ---------------------------------------------------------------------------
// MenuTextPanel
// ---------------------------------------------------------------------------

// 0x1000E3A0
MenuTextPanel::MenuTextPanel()
{
    m_callback = 0;
    m_maxLen = 0x1000;
    m_relayout = 1;
}

// 0x1000E3D0
int MenuTextPanel::Setup(int a2, RECT *rect, const char *fontName, int fontSize, int a6, int a7, int a8)
{
    m_17C = (dword)a2;
    m_28 = 0x10;
    m_rect = *rect;
    m_maxLen = 0x1000;
    m_redraw = 0;
    m_cursor = 0;
    m_topLine = 0;
    m_callback = (MENU_NOTIFY)a7;
    m_44 = a8;
    m_lineCount = 0;
    m_blinkState = 0;
    m_clearFlag = 0;
    m_surface = a6;
    m_fontSize = fontSize;
    if (fontSize <= 0)
        return 0;

    strcpy(m_fontName, fontName);
    m_mode = 0;
    ((MenuFont *)m_font)->MeasureText(m_fontName, m_fontSize, 1, aAbcd, 0, &m_measuredHeight);
    m_lineHeight = m_measuredHeight;
    if (m_lineHeight <= 0)
        m_lineHeight = m_fontSize;
    m_visibleLines = (m_rect.bottom - m_rect.top) / m_lineHeight;
    memset(m_text, 0, 0x1000);
    memset(m_lines, 0, 0x1800);
    m_50 = 0;
    m_scrollOffset = 0;
    m_maxHeight = (m_rect.right - m_rect.left) - 6;
    m_color = 0xCEFFFF;
    return 1;
}

// 0x1000E520
int MenuTextPanel::Layout(int, const char *text, int)
{
    const char *v4 = text;
    char line[1024];
    line[0] = 0;
    if (!strlen(text))
        return 0;

    m_lines[0].start = text;
    MenuFont *font = (MenuFont *)m_font;
    int fontId = font->GetFontId(m_fontName, m_fontSize);
    if (fontId < 0)
        return 0;

    int maxWidth = 2 * (m_rect.right - m_rect.left) - 20;
    MENU_FONT_GLYPH *glyphs = font->m_fonts[fontId].glyphs;
    int lineIndex = 0;

    while (1)
    {
        int v10 = 0;
        int v11 = 0;
        line[0] = 0;
        for (; v10 < maxWidth; ++v11)
        {
            char v12 = *v4;
            if (!*v4)
                break;
            if (v12 == 13 || v12 == 10)
            {
                ++v4;
                break;
            }
            v10 += glyphs[(unsigned char)*v4].cx;
            ++v4;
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
                        char *v17 = strchr(asc_1001CE64, (unsigned char)*(v14 - 1));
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
                    if (v10 <= maxWidth)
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

// 0x1000E710
int MenuTextPanel::SetText(char *text)
{
    int result = 0;
    if (text)
    {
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
            GetCallback();
    }
    return result;
}

// 0x1000E790
int MenuTextPanel::SetScroll(int value)
{
    m_50 = value;
    m_scrollOffset = value;
    return value;
}

// 0x1000E7A0
void MenuTextPanel::GetCallback()
{
    if (m_enabled)
    {
        if (m_relayout)
        {
            int v2;
            if (m_mode == 0)
            {
                v2 = Layout(21, m_text, m_maxHeight);
            }
            else
            {
                memset(m_maskedText, 0x2A, strlen(m_text));
                m_maskedText[strlen(m_text)] = 0;
                v2 = Layout(21, m_maskedText, m_maxHeight);
            }
            m_lineCount = v2;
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
}

// 0x1000E8F0
void MenuTextPanel::SetActive(int v)
{
    if (m_enabled != v)
    {
        m_enabled = v;
        if (v)
            GetCallback();
    }
}

// 0x1000E910
int MenuTextPanel::InputChar(unsigned int ch)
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

// 0x1000EA10
int MenuTextPanel::HandleKey(int key)
{
    int result = key - 8;
    switch (key)
    {
        case 8:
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
        case 13:
            m_clearFlag = 0;
            m_24 = 1;
            m_redraw = 1;
            return result;
        case 35:
        case 36:
        case 38:
        case 40:
            m_clearFlag = 0;
            m_redraw = 1;
            return result;
        case 37:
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
        case 39:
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
        case 46:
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

// 0x1000EC30 (IDA also has an interior entry at 0x1000EC36 after the leading
// m_blinkState load; both belong to this single OnEvent body)
void MenuTextPanel::OnEvent()
{
    if (m_blinkState)
    {
        m_blinkState = 0;
        m_redraw = 1;
    }
    GetCallback();
}

// 0x1000EC60
int MenuTextPanel::Process(POINT *pt, int event, int wParam, int lParam)
{
    if (!m_enabled)
        return 0;

    m_64 = event;
    m_68 = wParam;
    m_6C = lParam;

    switch ((unsigned int)event)
    {
        case 0x200:
            if (PointInRect((RECT *)pt, &m_rect))
                m_clickLine = (pt->y - m_rect.top) / m_lineHeight + m_topLine;
            break;

        case 0x100:
            if (m_scrollOffset)
            {
                m_relayout = 1;
                HandleKey(wParam);
                if (m_blinkState != 1)
                {
                    m_blinkState = 1;
                    m_redraw = 1;
                }
                GetCallback();
            }
            break;

        case 0x102:
            if (m_scrollOffset)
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

        case 0x113:
            if (m_50)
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

        case 0x201:
            if (PointInRect((RECT *)pt, &m_rect))
            {
                m_24 = 1;
                GetCallback();
                return 1;
            }
            break;

        case 0x202:
            if (PointInRect((RECT *)pt, &m_rect))
            {
                m_24 = 100;
                m_clickLine = (pt->y - m_rect.top) / m_lineHeight + m_topLine;
                GetCallback();
                return 1;
            }
            break;

        default:
            break;
    }

    if (m_redraw)
        GetCallback();
    return 0;
}

// 0x1000EE30
const char *__fastcall sub_1000EE30(const char *a1, const char *a2)
{
    if (a1 && a2 && strlen(a1))
    {
        const char *text = a1;
        const char *tokenStart = a2;
        int scanLimit = (int)strlen(a1);
        int tokenLen = (int)strlen(a2);
        int scanned = 0;
        if (scanLimit > 0)
        {
            do
            {
                const char *start = text;
                if (*text == *a2)
                {
                    int matched = 0;
                    if (tokenLen <= 0)
                        goto found;
                    while (1)
                    {
                        char tokenChar = *a2;
                        char textChar = *text;
                        ++a2;
                        ++text;
                        if (textChar != tokenChar)
                            break;
                        if (++matched >= tokenLen)
                            goto found;
                    }
                    a2 = tokenStart;
                    text = start;
                }
                ++text;
                ++scanned;
            } while (scanned < scanLimit);
            return 0;
        }
        if (scanLimit == 0)
            return 0;
found:
        if (*text == ' ')
        {
            char c;
            do
            {
                c = *++text;
            } while (c == ' ');
        }
        return text;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// MenuEditBox
// ---------------------------------------------------------------------------

// 0x1000EEF0 (nullsub_1), slot 1 GetCallback
void MenuEditBox::GetCallback()
{
}

// 0x10011840, slot 2 Process (empty returning 0)
int MenuEditBox::Process(POINT *, int, int, int)
{
    return 0;
}

// 0x10011540
int MenuEditBox::Reset()
{
    m_enabled = 1;
    m_pageSize = 0;
    m_1B4 = 0;
    return 0;
}

// 0x10011560
MenuEditBox::MenuEditBox()
{
}

// 0x10011580
int MenuEditBox::Setup(int a2, RECT *rect, int a4, int a5, int a6)
{
    m_1C = a2;
    m_20 = -1;
    m_rect = *rect;
    m_enabled = 1;
    m_1B4 = a5;
    m_pageSize = a4;
    m_44 = a6;
    m_scrollPos = 0;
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

// 0x10011610 (nullsub_4), slot 4 SetActive
void MenuEditBox::SetActive(int)
{
}

// 0x10011620
void MenuEditBox::UpdateScrollBar()
{
    int range = m_scrollMax - m_scrollMin;
    int start = m_scrollMin;
    int top = m_rect.top;
    float height = (float)(m_rect.bottom - top);
    float rangeF = (float)range;
    float denom = (rangeF != flt_1001A148) ? rangeF : flt_1001A18C;
    int page = m_pageSize;
    float pageF = (float)page;
    float avail = height - flt_1001A194;
    int thumb = (int)((height - flt_1001A194) * pageF / denom);
    m_thumbSize = thumb;
    if (m_thumbSize < 0)
        m_thumbSize = 1;
    if ((float)m_thumbSize > avail)
        m_thumbSize = (int)avail;
    float track = height - (float)m_thumbSize - flt_1001A194;
    float scrollRange = rangeF - pageF;
    if (scrollRange == flt_1001A148)
        scrollRange = flt_1001A18C;
    int pos = (int)((float)(m_scrollPos - start) * track / scrollRange + (float)top);
    m_thumbPos = pos;
    SetActive(range >= page);
}

// 0x10011740
void MenuEditBox::SetPageSize(int a2)
{
    m_pageSize = a2;
    UpdateScrollBar();
}

// 0x10011760
void MenuEditBox::SetScrollPos(int a2)
{
    int old = m_scrollPos;
    int min = m_scrollMin;
    m_scrollPos = a2;
    if (a2 < min)
        m_scrollPos = min;
    int max = m_scrollMax;
    if (a2 > max)
        m_scrollPos = max;
    int range = max - min;
    int page = m_pageSize;
    if (range >= page)
    {
        int limit = max - page;
        if (m_scrollPos >= limit)
            m_scrollPos = limit;
    }
    if (range <= page)
        m_scrollPos = min;
    if (m_scrollPos != old)
        m_dirty = 1;
    UpdateScrollBar();
}

// 0x100117E0
void MenuEditBox::SetScrollRange(int a2, int a3, int a4)
{
    m_scrollPos = a2;
    m_scrollMin = a3;
    m_scrollMax = a4;
    if (a2 < a3)
        m_scrollPos = a3;
    if (a2 > a4)
        m_scrollPos = a4;
    int page = m_pageSize;
    if (a4 - a3 >= page && m_scrollPos >= a4 - page)
        m_scrollPos = a4 - page;
    UpdateScrollBar();
}
