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
int KeyControlsWindow::BuildControls()
{
    MenuPath *controlPath = new MenuPath(g_strControlsIni, g_strResourceIni, 0);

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
        {
            MENU_KEY_GROUP *group = &m_groups[desc.code];
            group->items[group->count++] = desc;
        }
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
        m_contentHeight = (int)(m_contentHeight + maxHeight + g_groupSpacing * g_uiScaleY);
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
    int result = SelectItem(m_selectedGroup, m_selectedItem, 0);

    if (controlPath)
    {
        MenuEmptyCallback(controlPath);
        operator delete(controlPath);
    }
    return result;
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
int KeyControlsWindow::SelectItem(int group, int item, int highlight)
{
    if (group < 0 || item < 0)
        return -1;

    MENU_KEY_GROUP *targetGroup = &m_groups[group];
    MENU_CONTROL_ENTRY *entry = &targetGroup->items[item];
    if (entry->keyIndex < 0)
        return entry->keyIndex;

    g_menuFont->m_hasAvg = 1;
    g_menuFont->m_avgR = 162;
    g_menuFont->m_avgG = 133;
    g_menuFont->m_avgB = 99;

    int oldGroup = m_selectedGroup;
    if (oldGroup >= 0)
    {
        int oldItem = m_selectedItem;
        if (oldItem >= 0)
        {
            MENU_CONTROL_ENTRY *oldEntry = &m_groups[oldGroup].items[oldItem];
            if (oldEntry && oldEntry->keyIndex >= 0)
            {
                RECT rc;
                rc.left = 0;
                rc.right = (int)(g_controlsHalfWidth * g_uiScaleX);
                rc.top = oldEntry->rect.top;
                rc.bottom = oldEntry->rect.bottom + 1;
                DrawImageRectOffset((int)m_groups[oldGroup].surface, (int)m_overlaySurface, &rc, 0, 0, 0);
                MenuDrawText(g_menuFont, oldEntry->fontName, oldEntry->fontSize, (int)m_groups[oldGroup].surface,
                             oldEntry->x, oldEntry->y, oldEntry->flags, 0, oldEntry->color, oldEntry->text);
            }
        }
    }

    if (entry && entry->keyIndex >= 0)
    {
        MenuDrawText(g_menuFont, entry->fontName, entry->fontSize, (int)targetGroup->surface, entry->x + 1,
                     entry->y + 1, entry->flags, 0, 0x80808, entry->text);
        MenuDrawText(g_menuFont, entry->fontName, entry->fontSize, (int)targetGroup->surface, entry->x, entry->y,
                     entry->flags, 0, highlight ? 0xFF08FF : 0x8FF08, entry->text);
    }

    g_menuFont->m_hasAvg = 0;
    m_refresh = 1;
    m_selectedGroup = group;
    m_selectedItem = item;
    return group;
}

// ref 0x10002740
int KeyControlsWindow::HitTest(POINT *pt)
{
    if (!pt || !PtInRect(&m_controlsRect, *pt))
        return -1;

    int y = m_scrollY;
    for (int g = 0; g < 6; ++g)
    {
        MENU_KEY_GROUP *group = &m_groups[g];
        if (group->count)
        {
            RECT rc = group->rect;
            OffsetRect(&rc, m_controlsRect.left, y + m_controlsRect.top);
            if (PtInRect(&rc, *pt))
            {
                for (int j = 0; j < group->count; ++j)
                {
                    RECT itemRect = group->items[j].rect;
                    OffsetRect(&itemRect, m_controlsRect.left, y + m_controlsRect.top);
                    if (PtInRect(&itemRect, *pt))
                        return ((unsigned short)j) | ((unsigned short)g << 16);
                }
            }
            y = (int)((double)group->rect.bottom + g_groupSpacing * g_uiScaleY + (double)y);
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

    MenuKeyTable *table = (MenuKeyTable *)g_keyTable;
    MENU_KEY_LINE *line = table->GetLineAt(entry->keyIndex);
    if (line)
    {
        char Buffer[256];
        Buffer[0] = 0;
        if (line->m_primaryKey >= 0 && line->m_secondaryKey < 0)
            sprintf(Buffer, g_strFormatStr, m_keyFields[line->m_primaryKey].name);
        if (line->m_primaryKey >= 0 && line->m_secondaryKey >= 0)
            sprintf(Buffer, g_strFormatStrOrStr, m_keyFields[line->m_primaryKey].name,
                    m_keyFields[line->m_secondaryKey].name);

        RECT rc;
        rc.left = (int)(g_keyColumnOffset * g_uiScaleX + (double)entry->x);
        rc.right = (int)(g_controlsWidth * g_uiScaleX);
        rc.top = entry->rect.top;
        rc.bottom = entry->rect.bottom + 1;
        DrawImageRectOffset((int)m_groups[group].surface, (int)m_overlaySurface, &rc, 0, 0, 0);

        if (strlen(Buffer))
        {
            MenuDrawText(g_menuFont, entry->fontName, entry->fontSize, (int)m_groups[group].surface,
                         (int)(g_keyColumnOffset * g_uiScaleX + (double)entry->x + g_oneFloat), entry->y + 1, 0, 0,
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
        MENU_KEY_GROUP *group = &m_groups[g];
        if (group->count)
        {
            if (g == m_selectedGroup)
            {
                MENU_CONTROL_ENTRY *item = &group->items[m_selectedItem];
                if (item->rect.top + y <= m_controlsRect.top)
                    m_scrollY = baseScroll + m_controlsRect.top - item->rect.top - y;

                double bottomLimit =
                    (double)(m_controlsRect.bottom - m_controlsRect.top) - g_scrollBarMargin * g_uiScaleY;
                double itemBottom = (double)(item->rect.bottom + y);
                if (itemBottom >= bottomLimit)
                    m_scrollY = (int)((double)m_scrollY - (itemBottom - bottomLimit));
                break;
            }
            y = (int)((double)group->rect.bottom + g_groupSpacing * g_uiScaleY + (double)y);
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
    GetMenuCursorPos(&pt);

    if (m_editing == 1)
    {
        MENU_KEY_GROUP *captureGroup = &m_groups[m_captureGroup];
        MENU_CONTROL_ENTRY *entry = &captureGroup->items[m_captureItem];
        if (!entry)
        {
            m_editing = 0;
            SelectItem(m_selectedGroup, m_selectedItem, 0);
            return 1;
        }

        MenuKeyTable *table = (MenuKeyTable *)g_keyTable;
        MENU_KEY_LINE *line = table->GetLineAt(entry->keyIndex);
        if (!line)
        {
            m_editing = 0;
            SelectItem(m_selectedGroup, m_selectedItem, 0);
            return 1;
        }
        if (msg != 0x101)
            return 1;

        int newKey = -1;
        if (wParam == 1)
        {
            g_keyCaptureFlag = 1;
            if (!m_keyFields[wParam].id)
                return 1;
            newKey = wParam;
        }
        else if (wParam == 27)
        {
            m_editing = 0;
            SelectItem(m_selectedGroup, m_selectedItem, 0);
        }
        else
        {
            if (!m_keyFields[wParam].id)
                return 1;
            newKey = wParam;
        }

        int index = newKey;
        if (captureGroup->count > 0)
        {
            for (int j = 0; j < captureGroup->count; ++j)
            {
                MENU_KEY_LINE *other = table->GetLineAt(captureGroup->items[j].keyIndex);
                if (other)
                {
                    if (other->m_primaryKey == index)
                    {
                        other->m_primaryKey = other->m_secondaryKey;
                        other->m_secondaryKey = -1;
                        RenderItem(m_captureGroup, j);
                    }
                    if (other->m_secondaryKey == index)
                    {
                        other->m_secondaryKey = -1;
                        RenderItem(m_captureGroup, j);
                    }
                }
            }
        }

        if (line->m_primaryKey >= 0)
        {
            if (line->m_secondaryKey < 0 && line->m_primaryKey != index)
                line->m_secondaryKey = index;
        }
        else if (line->m_secondaryKey < 0)
        {
            line->m_primaryKey = index;
        }

        RenderItem(m_captureGroup, m_captureItem);
        m_editing = 0;
        SelectItem(m_selectedGroup, m_selectedItem, 0);
        m_refresh = 1;
        return 1;
    }

    if (msg > 0x200)
    {
        if (msg == 0x20A)
        {
            int delta = (short)HIWORD(lParam);
            int steps = (int)((float)delta * g_wheelStepScale);
            int buttonIndex = steps < 0 ? 3 : 2;
            MenuButton *button = (MenuButton *)m_buttonSlots[buttonIndex].m_widget;
            button->m_dragStep = steps < 0 ? -steps : steps;
            button->Update();
        }
    }
    else if (msg == 0x200)
    {
        int hit = HitTest(&pt);
        if (hit >= 0)
            SelectItem(HIWORD(hit), (unsigned short)hit, 0);
    }
    else if (msg == 0x100)
    {
        if (wParam == 27)
        {
            RequestScreenSwitch(1);
        }
        else if (wParam == 38)
        {
            int group = m_selectedGroup;
            int item = m_selectedItem - 1;
            int found = 0;
            if (group >= 0)
            {
                while (!found && group >= 0)
                {
                    while (item >= 0 && m_groups[group].items[item].keyIndex < 0)
                        --item;
                    if (item >= 0)
                    {
                        SelectItem(group, item, 0);
                        found = 1;
                    }
                    else
                    {
                        --group;
                        item = 47;
                    }
                }
                if (found)
                    ClampScroll();
            }
        }
        else if (wParam == 40)
        {
            int group = m_selectedGroup;
            int item = m_selectedItem + 1;
            int found = 0;
            if (group >= 0 && group < 6)
            {
                while (!found && group < 6)
                {
                    while (item < 48 && m_groups[group].items[item].keyIndex < 0)
                        ++item;
                    if (item < 48)
                    {
                        SelectItem(group, item, 0);
                        found = 1;
                    }
                    else
                    {
                        ++group;
                        item = 0;
                    }
                }
                if (found)
                    ClampScroll();
            }
        }
    }
    else if (msg == 0x101)
    {
        if (wParam == 1)
        {
            int hit = HitTest(&pt);
            if (hit >= 0)
            {
                int group = HIWORD(hit);
                int item = (unsigned short)hit;
                m_captureGroup = group;
                m_captureItem = item;
                MenuKeyTable *table = (MenuKeyTable *)g_keyTable;
                MENU_KEY_LINE *line = table->GetLineAt(m_groups[group].items[item].keyIndex);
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
            }
        }
        else if (wParam == 13)
        {
            int group = m_selectedGroup;
            int item = m_selectedItem;
            MenuKeyTable *table = (MenuKeyTable *)g_keyTable;
            MENU_KEY_LINE *line = table->GetLineAt(m_groups[group].items[item].keyIndex);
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
        }
    }

    m_ui2d->ProcessEvent(&pt, msg, wParam, lParam);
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
    MenuPath *controlPath = new MenuPath(g_strControlsIni_2, g_strResourceIni_2, 0);
    char Buffer[256];
    char String[256];
    MenuKeyTable *table = (MenuKeyTable *)g_keyTable;
    for (int i = 0; i < 0x60; ++i)
    {
        MENU_KEY_LINE *line = table->GetLineAt(i);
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
int __fastcall KeyControlsButtonNotify(MenuButton *button, KeyControlsWindow *window)
{
    int state = button->m_state;
    BOOL pressed = button->m_clickCode == 1;
    int dragStep = button->m_dragStep;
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
                {
                    int result = RequestScreenSwitch(1);
                    window->m_redraw = 1;
                    return result;
                }
            case 1:
                window->RestoreDefaults();
                window->m_redraw = 1;
                return 0;
            case 2:
                window->m_scrollY =
                    (int)((double)window->m_scrollY + (double)dragStep * g_scrollStepPixels * g_uiScaleY);
                if (window->m_scrollY > 0)
                    window->m_scrollY = 0;
                window->m_refresh = 1;
                break;
            case 3:
                window->m_scrollY =
                    (int)((double)window->m_scrollY - (double)dragStep * g_scrollStepPixels * g_uiScaleY);
                {
                    int viewHeight = window->m_controlsRect.bottom - window->m_controlsRect.top - 20;
                    if (window->m_scrollY + window->m_contentHeight <= viewHeight)
                        window->m_scrollY =
                            window->m_controlsRect.bottom - window->m_contentHeight - window->m_controlsRect.top - 20;
                }
                window->m_refresh = 1;
                break;
            default:
                break;
        }
    }
    window->m_redraw = 1;
    return 0;
}
