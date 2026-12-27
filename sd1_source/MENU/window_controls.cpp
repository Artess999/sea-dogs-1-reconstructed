#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "MENU.h"
#include "MENU_idf.h"
#include "MENU_path.h"
#include "MENU_2d.h"
#include "MENU_ui.h"
#include "MENU_font.h"
#include "MENU_helpers.h"
#include "MENU_menu.h"
#include "w_credits.h"
#include "w_controls.h"

// ---------------------------------------------------------------------------
// Key controls screen (vtable 0x1001A158, 0x2A4E4 bytes).
// ---------------------------------------------------------------------------

// ref 0x10001D60
KeyControlsWindow::KeyControlsWindow()
{
    m_ui2d = 0;
}

// ref 0x10001DA0
KeyControlsWindow::~KeyControlsWindow()
{
    Menu2D *d = m_ui2d;
    if (d)
    {
        d->~Menu2D();
        operator delete(d);
    }
}

// ref 0x10001DD0 (slot 0)
void KeyControlsWindow::Create()
{
    m_ui2d = new Menu2D(g_vapi, 0);
    g_keyTable = VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 0xBD4, 5, 0, 0);
    m_backgroundSurface = LoadImageUncached(g_menuPath->GetKey(g_strKeyControls, g_strBackground_2), g_pathPrefix);
    m_offsetX = 0;
    m_offsetY = 0;
    m_ui2d->SetViewport(0, 0);

    m_screenRect = g_screenRect;
    m_screenSurface = CreateTrackedSurface(&m_screenRect);
    int backgroundSurface = CreateTrackedSurface(&m_screenRect);
    DrawImageRect(backgroundSurface, m_backgroundSurface, &g_screenRect, 0);
    g_api2d->ReleaseSprite(m_backgroundSurface);
    m_backgroundSurface = backgroundSurface;

    RECT overlayRect;
    overlayRect.left = 0;
    overlayRect.right = 1;
    overlayRect.top = 0;
    overlayRect.bottom = 1;
    m_overlaySurface = CreateTrackedSurface(&overlayRect);

    CreateLayoutButton(g_strKeyControls_2, g_strLbOk, m_backgroundSurface, 0, 0, 15, (int)KeyControlsButtonNotify,
                       (int)this, &m_buttonSlots[0], m_ui2d);
    CreateLayoutButton(g_strKeyControls_3, g_strLbDefault, m_backgroundSurface, 1, 0, 15, (int)KeyControlsButtonNotify,
                       (int)this, &m_buttonSlots[1], m_ui2d);
    CreateLayoutButton(g_strKeyControls_4, g_strLbScrollUp, m_backgroundSurface, 2, 0, 31, (int)KeyControlsButtonNotify,
                       (int)this, &m_buttonSlots[2], m_ui2d);
    CreateLayoutButton(g_strKeyControls_5, g_strLbScrollDown, m_backgroundSurface, 3, 0, 31,
                       (int)KeyControlsButtonNotify, (int)this, &m_buttonSlots[3], m_ui2d);

    m_descControl = (MenuTextPanel *)CreateLayoutTextPanel(g_strKeyControls_6, g_strEditControlsDesc,
                                                           m_backgroundSurface, 3, 0, (int)this, m_ui2d);
    m_keysControl = (MenuTextPanel *)CreateLayoutTextPanel(g_strKeyControls_7, g_strEditControlsKeys,
                                                           m_backgroundSurface, 3, 0, (int)this, m_ui2d);

    g_menuPath->GetRect(g_strKeyControls_8, g_strRectControls, &m_controlsRect, g_uiScaleX, g_uiScaleY);

    char Buffer[256];
    int i = 0;
    MENU_UI_SLOT *title = &m_titles[0];
    while (i < 0x40)
    {
        sprintf(Buffer, g_strTitleD_2, i);
        if (!ParseTextFormatSlot(g_strKeyControls_9, Buffer, m_backgroundSurface, title))
            break;
        ++i;
        ++title;
    }

    BuildControls();
}

// ref 0x10002050
void KeyControlsWindow::BuildControls()
{
    LOCALIZED_PATH *controlPath = new LOCALIZED_PATH(g_strControlsIni, g_strResourceIni, 0);

    m_contentHeight = 0;
    memset(m_keyFields, 0, sizeof(m_keyFields));
    for (int i = 0; i < 256; ++i)
    {
        sprintf(m_keyFields[i].name, g_strKeyD, i);
        g_menuPath->ResolveTemplate(m_keyFields[i].name);
        if (strlen(m_keyFields[i].name))
            m_keyFields[i].id = 1;
    }

    unk_2A4D0 = 0;
    m_selectedGroup = -1;
    m_selectedItem = -1;
    memset(m_groups, 0, sizeof(m_groups));
    for (int gi = 0; gi < 6; ++gi)
    {
        for (int ji = 0; ji < 48; ++ji)
            m_groups[gi].items[ji].keyIndex = -1;
    }

    char Buffer[256];
    MENU_CONTROL_ENTRY desc;
    for (int control = 0; control < 288; ++control)
    {
        sprintf(Buffer, g_strControlD_2, control);
        if (ParseControlEntry(g_strKeyControls_10, Buffer, &desc) && desc.code >= 0 && desc.code < 6)
            m_groups[desc.code].items[m_groups[desc.code].count++] = desc;
    }

    g_menuFont->m_hasAvg = 1;
    g_menuFont->m_avgR = 162;
    g_menuFont->m_avgG = 133;
    g_menuFont->m_avgB = 99;

    for (int g = 0; g < 6; ++g)
    {
        MENU_KEY_GROUP *group = &m_groups[g];
        if (group->count == 0)
            continue;

        int maxHeight = 0;
        for (int j1 = 0; j1 < group->count; ++j1)
        {
            if (group->items[j1].rect.bottom > maxHeight)
                maxHeight = group->items[j1].rect.bottom;
        }

        RECT groupRect;
        groupRect.left = 0;
        groupRect.top = 0;
        groupRect.right = (int)(g_controlsWidth * g_uiScaleX);
        groupRect.bottom = (int)(maxHeight + g_groupSpacing * g_uiScaleY);
        m_contentHeight = (int)((float)m_contentHeight + maxHeight + g_groupSpacing * g_uiScaleY);
        group->rect = groupRect;
        group->surface = CreateTrackedSurface(&groupRect);

        for (int j = 0; j < group->count; ++j)
        {
            MENU_CONTROL_ENTRY *item = &group->items[j];
            if (item->keyIndex >= 0 && m_selectedGroup < 0)
            {
                m_selectedItem = j;
                m_selectedGroup = g;
            }
            MenuDrawText(g_menuFont, item->fontName, item->fontSize, group->surface, item->x, item->y, item->flags, 0,
                         item->color, item->text);
            RenderItem(g, j);
        }
    }

    g_menuFont->m_hasAvg = 0;
    m_scrollY = 0;
    m_editing = 0;
    SelectItem(m_selectedGroup, m_selectedItem, 0);

    if (controlPath)
    {
        MenuEmptyCallback(controlPath);
        operator delete(controlPath);
    }
}

// ref 0x10002380 (slot 1)
void KeyControlsWindow::Show()
{
    if (!m_created)
    {
        Create();
        m_created = 1;
    }
    DrawImageAt(m_screenSurface, m_backgroundSurface, 0, 0, 0);
    m_ui2d->SetModal(0);
    m_ui2d->Reset();
    m_refresh = 1;
}

// ref 0x100023D0 (slot 4)
int KeyControlsWindow::Update()
{
    if (m_refresh)
    {
        DrawImageAt(m_screenSurface, m_backgroundSurface, 0, 0, 0);
        m_ui2d->Reset();
        int y = m_scrollY;
        MENU_KEY_GROUP *group = &m_groups[0];
        for (int g = 0; g < 6; ++g, ++group)
        {
            if (group->count)
            {
                DrawImageClipped(m_screenSurface, (int)group->surface, &m_controlsRect, m_controlsRect.left,
                                 m_controlsRect.top + y, 1);
                float bottom = group->rect.bottom;
                y = (int)(bottom + g_groupSpacing * g_uiScaleY + y);
            }
        }
        m_refresh = 0;
        m_redraw = 1;
    }
    if (m_redraw)
        DrawSurfaceAt(m_screenSurface, m_offsetX, m_offsetY, 0);
    m_redraw = 0;
    return 1;
}

// ref 0x100024E0
void KeyControlsWindow::SelectItem(int group, int item, int highlight)
{
    RECT rc;
    MENU_CONTROL_ENTRY *entry = &m_groups[group].items[item];
    if (entry && entry->keyIndex < 0)
        return;
    if (group < 0 || item < 0)
        return;

    g_menuFont->m_hasAvg = 1;
    g_menuFont->m_avgR = 162;
    g_menuFont->m_avgG = 133;
    g_menuFont->m_avgB = 99;

    if (m_selectedGroup >= 0)
    {
        if (m_selectedItem >= 0)
        {
            MENU_CONTROL_ENTRY *oldEntry = &m_groups[m_selectedGroup].items[m_selectedItem];
            if (oldEntry && oldEntry->keyIndex >= 0)
            {
                rc.left = 0;
                rc.right = (int)(g_controlsHalfWidth * g_uiScaleX);
                rc.top = oldEntry->rect.top;
                rc.bottom = oldEntry->rect.bottom + 1;
                DrawImageRectOffset((int)m_groups[m_selectedGroup].surface, (int)m_overlaySurface, &rc, 0, 0, 0);
                MenuDrawText(g_menuFont, oldEntry->fontName, oldEntry->fontSize, (int)m_groups[m_selectedGroup].surface,
                             oldEntry->x, oldEntry->y, oldEntry->flags, 0, oldEntry->color, oldEntry->text);
            }
        }
    }

    if (entry && entry->keyIndex >= 0)
    {
        MenuDrawText(g_menuFont, entry->fontName, entry->fontSize, (int)m_groups[group].surface, entry->x + 1,
                     entry->y + 1, entry->flags, 0, 0x80808, entry->text);
        MenuDrawText(g_menuFont, entry->fontName, entry->fontSize, (int)m_groups[group].surface, entry->x, entry->y,
                     entry->flags, 0, highlight ? 0xFF08FF : 0x8FF08, entry->text);
    }

    g_menuFont->m_hasAvg = 0;
    m_refresh = 1;
    m_selectedGroup = group;
    m_selectedItem = item;
}

// ref 0x10002740
int KeyControlsWindow::HitTest(POINT *pt)
{
    KeyControlsWindow *self = this;
    if (!pt || !PtInRect(&self->m_controlsRect, *pt))
        return -1;

    int y = self->m_scrollY;
    RECT rc;
    MENU_KEY_GROUP *group = &self->m_groups[0];
    for (int g = 0; g < 6; ++g, ++group)
    {
        if (group->count)
        {
            rc = group->rect;
            OffsetRect(&rc, self->m_controlsRect.left, self->m_controlsRect.top + y);
            if (PtInRect(&rc, *pt))
            {
                for (int j = 0; j < group->count; ++j)
                {
                    rc = group->items[j].rect;
                    OffsetRect(&rc, self->m_controlsRect.left, self->m_controlsRect.top + y);
                    if (PtInRect(&rc, *pt))
                        return ((unsigned short)j) | ((unsigned short)g << 16);
                }
            }
            float bottom = group->rect.bottom;
            y = (int)(bottom + g_groupSpacing * g_uiScaleY + y);
        }
    }
    return -1;
}

// ref 0x100028D0
void KeyControlsWindow::RenderItem(int group, int item)
{
    MENU_CONTROL_ENTRY *entry = &m_groups[group].items[item];
    if (entry->keyIndex < 0)
        return;

    int savedHasAvg = g_menuFont->m_hasAvg;
    g_menuFont->m_hasAvg = 1;
    g_menuFont->m_avgR = 162;
    g_menuFont->m_avgG = 133;
    g_menuFont->m_avgB = 99;

    char Buffer[256];
    MENU_KEY_LINE *line = ((MenuKeyTable *)g_keyTable)->GetLineAt(entry->keyIndex);
    if (line)
    {
        Buffer[0] = 0;
        if (line->m_primaryKey >= 0 && line->m_secondaryKey < 0)
            sprintf(Buffer, g_strFormatStr, m_keyFields[line->m_primaryKey].name);
        if (line->m_primaryKey >= 0 && line->m_secondaryKey >= 0)
            sprintf(Buffer, g_strFormatStrOrStr, m_keyFields[line->m_primaryKey].name,
                    m_keyFields[line->m_secondaryKey].name);

        RECT rc;
        rc.left = (int)(g_keyColumnOffset * g_uiScaleX + (double)entry->x);
        float scaleX = g_uiScaleX;
        rc.right = (int)(g_controlsWidth * scaleX);
        rc.top = entry->rect.top;
        rc.bottom = entry->rect.bottom + 1;
        DrawImageRectOffset((int)m_groups[group].surface, (int)m_overlaySurface, &rc, 0, 0, 0);

        if (strlen(Buffer))
        {
            MenuDrawText(g_menuFont, entry->fontName, entry->fontSize, (int)m_groups[group].surface,
                         (int)((g_keyColumnOffset * g_uiScaleX + (double)entry->x) + g_oneFloat), entry->y + 1, 0, 0,
                         0x80808, Buffer);
            MenuDrawText(g_menuFont, entry->fontName, entry->fontSize, (int)m_groups[group].surface,
                         (int)(g_keyColumnOffset * g_uiScaleX + (double)entry->x), entry->y, 0, 0, 0xFFFFFF, Buffer);
        }
    }
    g_menuFont->m_hasAvg = savedHasAvg;
}

// ref 0x10002B00
void KeyControlsWindow::ClampScroll()
{
    int y = m_scrollY;
    int baseScroll = m_scrollY;
    for (int g = 0; g < 6; ++g)
    {
        if (m_groups[g].count)
        {
            if (g == m_selectedGroup)
            {
                if (m_groups[g].items[m_selectedItem].rect.top + y <= m_controlsRect.top)
                    m_scrollY = baseScroll + m_controlsRect.top - m_groups[g].items[m_selectedItem].rect.top - y;

                double itemBottom = (double)(m_groups[g].items[m_selectedItem].rect.bottom + y);
                double bottomLimit =
                    (double)(m_controlsRect.bottom - m_controlsRect.top) - g_scrollBarMargin * g_uiScaleY;
                if (itemBottom >= bottomLimit)
                    m_scrollY = (int)((double)m_scrollY - (itemBottom - bottomLimit));
                break;
            }
            float scaleY = g_uiScaleY;
            y = (int)((double)m_groups[g].rect.bottom + g_groupSpacing * scaleY + (double)y);
        }
    }

    if (m_scrollY > 0)
        m_scrollY = 0;
    if (m_scrollY + m_contentHeight <= m_controlsRect.bottom - m_controlsRect.top - 20)
        m_scrollY = m_controlsRect.bottom - m_contentHeight - m_controlsRect.top - 20;
    m_refresh = 1;
}

// ref 0x10002C50 (slot 6)
int KeyControlsWindow::Input(int msg, int wParam, int lParam)
{
    POINT pt;
    int newKey = -1;
    GetMenuCursorPos(&pt);

    if (m_editing == 1)
    {
        MENU_CONTROL_ENTRY *entry = &m_groups[m_captureGroup].items[m_captureItem];
        if (!entry)
        {
            m_editing = 0;
            SelectItem(m_selectedGroup, m_selectedItem, 0);
            return 1;
        }

        MENU_KEY_LINE *line = ((MenuKeyTable *)g_keyTable)->GetLineAt(entry->keyIndex);
        if (!line)
        {
            m_editing = 0;
            SelectItem(m_selectedGroup, m_selectedItem, 0);
            return 1;
        }
        if (msg != WM_KEYUP)
            return 1;

        if (wParam == 1)
        {
            g_keyCaptureFlag = 1;
        }
        else if (wParam == VK_ESCAPE)
        {
            m_editing = 0;
            SelectItem(m_selectedGroup, m_selectedItem, 0);
        }
        if (wParam != VK_ESCAPE)
        {
            if (!m_keyFields[wParam].id)
                return 1;
            newKey = wParam;
        }

        for (int j = 0; j < m_groups[m_captureGroup].count; ++j)
        {
            MENU_KEY_LINE *other = ((MenuKeyTable *)g_keyTable)->GetLineAt(m_groups[m_captureGroup].items[j].keyIndex);
            if (other)
            {
                if (other->m_primaryKey == newKey)
                {
                    other->m_primaryKey = other->m_secondaryKey;
                    other->m_secondaryKey = -1;
                    RenderItem(m_captureGroup, j);
                }
                if (other->m_secondaryKey == newKey)
                {
                    other->m_secondaryKey = -1;
                    RenderItem(m_captureGroup, j);
                }
            }
        }

        int primaryKey = line->m_primaryKey;
        int secondaryKey = line->m_secondaryKey;
        if (primaryKey < 0)
        {
            if (secondaryKey < 0)
                line->m_primaryKey = newKey;
        }
        else if (secondaryKey < 0 && primaryKey != newKey)
        {
            line->m_secondaryKey = newKey;
        }

        RenderItem(m_captureGroup, m_captureItem);
        m_editing = 0;
        SelectItem(m_selectedGroup, m_selectedItem, 0);
        m_refresh = 1;
    }
    else
    {
        switch ((unsigned int)msg)
        {
            case WM_KEYUP:
                switch (wParam)
                {
                    case 1:
                    {
                        int hit = HitTest(&pt);
                        if (hit >= 0)
                        {
                            int group = HIWORD(hit);
                            int item = (unsigned short)hit;
                            m_captureGroup = group;
                            m_captureItem = item;
                            MENU_KEY_LINE *line =
                                ((MenuKeyTable *)g_keyTable)->GetLineAt(m_groups[group].items[item].keyIndex);
                            if (line)
                            {
                                if (line->m_primaryKey >= 0 && line->m_secondaryKey >= 0)
                                {
                                    line->m_primaryKey = -1;
                                    line->m_secondaryKey = -1;
                                }
                                SelectItem(HIWORD(hit), (unsigned short)hit, 1);
                                RenderItem(HIWORD(hit), (unsigned short)hit);
                                m_editing = 1;
                                m_captureGroup = HIWORD(hit);
                                m_captureItem = (unsigned short)hit;
                            }
                        }
                        break;
                    }
                    case VK_RETURN:
                    {
                        int group = m_selectedGroup;
                        int item = m_selectedItem;
                        MENU_KEY_LINE *line =
                            ((MenuKeyTable *)g_keyTable)->GetLineAt(m_groups[group].items[item].keyIndex);
                        if (line)
                        {
                            if (line->m_primaryKey >= 0 && line->m_secondaryKey >= 0)
                            {
                                line->m_primaryKey = -1;
                                line->m_secondaryKey = -1;
                            }
                            SelectItem(group, item, 1);
                            RenderItem(group, item);
                            m_editing = 1;
                            m_captureGroup = group;
                            m_captureItem = item;
                        }
                        break;
                    }
                }
                break;
            case WM_KEYDOWN:
                switch (wParam)
                {
                    case VK_ESCAPE:
                        RequestScreenSwitch(1);
                        break;
                    case VK_DOWN:
                    {
                        int group = m_selectedGroup;
                        int found = 0;
                        int item = m_selectedItem + 1;
                        while (group < 6)
                        {
                            while (item < 48)
                            {
                                if (m_groups[group].items[item].keyIndex >= 0)
                                {
                                    SelectItem(group, item, 0);
                                    found = 1;
                                    break;
                                }
                                ++item;
                            }
                            item = 0;
                            if (found)
                                break;
                            ++group;
                        }
                        if (found)
                            ClampScroll();
                        break;
                    }
                    case VK_UP:
                    {
                        int group = m_selectedGroup;
                        int found = 0;
                        int item = m_selectedItem - 1;
                        while (group >= 0)
                        {
                            while (item >= 0)
                            {
                                if (m_groups[group].items[item].keyIndex >= 0)
                                {
                                    SelectItem(group, item, 0);
                                    found = 1;
                                    break;
                                }
                                --item;
                            }
                            item = 47;
                            if (found)
                                break;
                            --group;
                        }
                        if (found)
                            ClampScroll();
                        break;
                    }
                }
                break;
            case WM_MOUSEMOVE:
            {
                int hit = HitTest(&pt);
                if (hit >= 0)
                    SelectItem(HIWORD(hit), (unsigned short)hit, 0);
                break;
            }
            case WM_MOUSEWHEEL:
            {
                int steps = (int)(ShortToFloat(HIWORD(wParam)) * g_wheelStepScale);
                int buttonIndex = steps < 0 ? 3 : 2;
                ((MenuButton *)m_buttonSlots[buttonIndex].m_widget)->m_dragStep = abs(steps);
                ((MenuButton *)m_buttonSlots[buttonIndex].m_widget)->Update();
                break;
            }
        }

        m_ui2d->ProcessEvent(&pt, msg, wParam, lParam);
    }
    return 1;
}

// ref 0x100031E0
void KeyControlsWindow::RestoreDefaults()
{
    for (int g = 0; g < 6; ++g)
    {
        MENU_KEY_GROUP *group = &m_groups[g];
        if (group->count)
        {
            for (int j = 0; j < group->count; ++j)
            {
                MENU_CONTROL_ENTRY *item = &group->items[j];
                if (item->keyIndex >= 0)
                {
                    MENU_KEY_LINE *line = ((MenuKeyTable *)g_keyTable)->GetLineAt(item->keyIndex);
                    line->m_primaryKey = line->m_defaultKey;
                    line->m_secondaryKey = line->m_defaultAltKey;
                    RenderItem(g, j);
                }
            }
        }
    }
    m_refresh = 1;
}

// ref 0x10003260
void KeyControlsWindow::SaveControls()
{
    LOCALIZED_PATH *controlPath = new LOCALIZED_PATH(g_strControlsIni_2, g_strResourceIni_2, 0);
    char Buffer[256];
    char String[256];
    for (int i = 0; i < 0x60; ++i)
    {
        MENU_KEY_LINE *line = ((MenuKeyTable *)g_keyTable)->GetLineAt(i);
        if (!line)
            break;
        if (line->m_primaryKey < 0)
            line->m_primaryKey = -1;
        if (line->m_secondaryKey < 0)
            line->m_secondaryKey = -1;
        if (line->m_defaultKey < 0)
            line->m_defaultKey = -1;
        if (line->m_defaultAltKey < 0)
            line->m_defaultAltKey = -1;
        if (line->unk_00 < 0)
            line->unk_00 = -1;
        sprintf(Buffer, g_strControlD_3, i);
        sprintf(String, g_strFormatInt5_2, line->unk_00, line->m_defaultKey, line->m_defaultAltKey, line->m_primaryKey,
                line->m_secondaryKey);
        controlPath->WriteKey(g_strControls_2, Buffer, String);
    }
    if (controlPath)
    {
        MenuEmptyCallback(controlPath);
        operator delete(controlPath);
    }
}

// ref 0x10003360
void __fastcall KeyControlsButtonNotify(MenuButton *button, KeyControlsWindow *window)
{
    BOOL pressed = button->m_clickCode == 1;
    int dragStep = button->m_dragStep;
    int state = button->m_state;
    button->m_clickCode = 0;
    button->m_dragStep = 0;

    DrawImageClippedToSurface(window->m_screenSurface, window->m_backgroundSurface, &button->m_rect, 0, 0, 0);
    DrawImageAt(window->m_screenSurface, (int)window->m_buttonSlots[button->m_id].m_surfaces[state],
                button->m_rect.left, button->m_rect.top, 1);

    if (pressed || dragStep > 0)
    {
        switch (button->m_id)
        {
            case 0:
                window->SaveControls();
                RequestScreenSwitch(1);
                window->m_redraw = 1;
                return;
            case 1:
                window->RestoreDefaults();
                window->m_redraw = 1;
                return;
            case 3:
                window->m_scrollY = (int)((double)window->m_scrollY - g_scrollStepPixels * g_uiScaleY * dragStep);
                {
                    int viewHeight = window->m_controlsRect.bottom - window->m_controlsRect.top - 20;
                    if (window->m_scrollY + window->m_contentHeight <= viewHeight)
                        window->m_scrollY =
                            window->m_controlsRect.bottom - window->m_contentHeight - window->m_controlsRect.top - 20;
                }
                window->m_refresh = 1;
                break;
            case 2:
                window->m_scrollY = (int)((double)window->m_scrollY + g_scrollStepPixels * g_uiScaleY * dragStep);
                if (window->m_scrollY > 0)
                    window->m_scrollY = 0;
                window->m_refresh = 1;
                break;
            default:
                break;
        }
    }
    window->m_redraw = 1;
}
