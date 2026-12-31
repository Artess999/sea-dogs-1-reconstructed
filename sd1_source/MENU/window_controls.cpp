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

KeyControlsWindow::KeyControlsWindow()
{
    m_ui2d = 0;
}

KeyControlsWindow::~KeyControlsWindow()
{
    UI_2D *ui = m_ui2d;
    if (ui)
    {
        ui->~UI_2D();
        operator delete(ui);
    }
}

void KeyControlsWindow::Create()
{
    m_ui2d = new UI_2D(g_vapi, 0);
    g_keyTable = (KEY_TABLE *)VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, MSG_CORE_GET_CONTROLS, 5, 0, 0);
    m_backgroundSurface = LoadImageUncached(g_menuPath->GetKey("KeyControls", "background"), g_pathPrefix);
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

    CreateLayoutButton("KeyControls", "lb_Ok", m_backgroundSurface, 0, 0, 15, (int)KeyControlsButtonNotify, (int)this,
                       &m_buttonSlots[0], m_ui2d);
    CreateLayoutButton("KeyControls", "lb_Default", m_backgroundSurface, 1, 0, 15, (int)KeyControlsButtonNotify,
                       (int)this, &m_buttonSlots[1], m_ui2d);
    CreateLayoutButton("KeyControls", "lb_ScrollUp", m_backgroundSurface, 2, 0, 31, (int)KeyControlsButtonNotify,
                       (int)this, &m_buttonSlots[2], m_ui2d);
    CreateLayoutButton("KeyControls", "lb_ScrollDown", m_backgroundSurface, 3, 0, 31, (int)KeyControlsButtonNotify,
                       (int)this, &m_buttonSlots[3], m_ui2d);

    m_descControl =
        (CEdit *)CreateLayoutTextPanel("KeyControls", "EditControlsDesc", m_backgroundSurface, 3, 0, (int)this, m_ui2d);
    m_keysControl =
        (CEdit *)CreateLayoutTextPanel("KeyControls", "EditControlsKeys", m_backgroundSurface, 3, 0, (int)this, m_ui2d);

    g_menuPath->GetRect("KeyControls", "rect_controls", &m_controlsRect, g_uiScaleX, g_uiScaleY);

    char Buffer[256];
    int i = 0;
    MENU_UI_SLOT *title = &m_titles[0];
    while (i < MENU_TITLE_SLOT_CAPACITY)
    {
        sprintf(Buffer, "title%d", i);
        if (!ParseTextFormatSlot("KeyControls", Buffer, m_backgroundSurface, title))
            break;
        ++i;
        ++title;
    }

    BuildControls();
}

void KeyControlsWindow::BuildControls()
{
    LOCALIZED_PATH *controlPath = new LOCALIZED_PATH("controls.ini", "RESOURCE\\INI\\", 0);

    m_contentHeight = 0;
    memset(m_keyFields, 0, sizeof(m_keyFields));
    for (int i = 0; i < (int)(sizeof(m_keyFields) / sizeof(m_keyFields[0])); ++i)
    {
        sprintf(m_keyFields[i].name, "#Key_%d#", i);
        g_menuPath->ResolveTemplate(m_keyFields[i].name);
        if (strlen(m_keyFields[i].name))
            m_keyFields[i].id = 1;
    }

    unk_2A4D0 = 0;
    m_selectedGroup = -1;
    m_selectedItem = -1;
    memset(m_groups, 0, sizeof(m_groups));
    for (int gi = 0; gi < (int)(sizeof(m_groups) / sizeof(m_groups[0])); ++gi)
    {
        for (int ji = 0; ji < (int)(sizeof(m_groups[gi].items) / sizeof(m_groups[gi].items[0])); ++ji)
            m_groups[gi].items[ji].keyIndex = -1;
    }

    char Buffer[256];
    MENU_CONTROL_ENTRY desc;
    for (int control = 0; control < 288; ++control)
    {
        sprintf(Buffer, "control%d", control);
        if (ParseControlEntry("KeyControls", Buffer, &desc) && desc.code >= 0 && desc.code < 6)
            m_groups[desc.code].items[m_groups[desc.code].count++] = desc;
    }

    g_menuFont->m_hasAvg = 1;
    g_menuFont->m_avgR = 162;
    g_menuFont->m_avgG = 133;
    g_menuFont->m_avgB = 99;

    for (int g = 0; g < (int)(sizeof(m_groups) / sizeof(m_groups[0])); ++g)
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

void KeyControlsWindow::SelectItem(int group, int item, int highlight)
{
    RECT rect;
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
                rect.left = 0;
                rect.right = (int)(g_controlsHalfWidth * g_uiScaleX);
                rect.top = oldEntry->rect.top;
                rect.bottom = oldEntry->rect.bottom + 1;
                DrawImageRectOffset(m_groups[m_selectedGroup].surface, m_overlaySurface, &rect, 0, 0, 0);
                MenuDrawText(g_menuFont, oldEntry->fontName, oldEntry->fontSize, m_groups[m_selectedGroup].surface,
                             oldEntry->x, oldEntry->y, oldEntry->flags, 0, oldEntry->color, oldEntry->text);
            }
        }
    }

    if (entry && entry->keyIndex >= 0)
    {
        MenuDrawText(g_menuFont, entry->fontName, entry->fontSize, m_groups[group].surface, entry->x + 1, entry->y + 1,
                     entry->flags, 0, 0x80808, entry->text);
        MenuDrawText(g_menuFont, entry->fontName, entry->fontSize, m_groups[group].surface, entry->x, entry->y,
                     entry->flags, 0, highlight ? 0xFF08FF : 0x8FF08, entry->text);
    }

    g_menuFont->m_hasAvg = 0;
    m_refresh = 1;
    m_selectedGroup = group;
    m_selectedItem = item;
}

int KeyControlsWindow::HitTest(POINT *point)
{
    KeyControlsWindow *self = this;
    if (!point || !PtInRect(&self->m_controlsRect, *point))
        return -1;

    int y = self->m_scrollY;
    RECT rect;
    MENU_KEY_GROUP *group = &self->m_groups[0];
    for (int g = 0; g < 6; ++g, ++group)
    {
        if (group->count)
        {
            rect = group->rect;
            OffsetRect(&rect, self->m_controlsRect.left, self->m_controlsRect.top + y);
            if (PtInRect(&rect, *point))
            {
                for (int j = 0; j < group->count; ++j)
                {
                    rect = group->items[j].rect;
                    OffsetRect(&rect, self->m_controlsRect.left, self->m_controlsRect.top + y);
                    if (PtInRect(&rect, *point))
                        return ((unsigned short)j) | ((unsigned short)g << 16);
                }
            }
            float bottom = group->rect.bottom;
            y = (int)(bottom + g_groupSpacing * g_uiScaleY + y);
        }
    }
    return -1;
}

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
            sprintf(Buffer, "%s", m_keyFields[line->m_primaryKey].name);
        if (line->m_primaryKey >= 0 && line->m_secondaryKey >= 0)
            sprintf(Buffer, "%s or %s", m_keyFields[line->m_primaryKey].name, m_keyFields[line->m_secondaryKey].name);

        RECT rect;
        rect.left = (int)(g_keyColumnOffset * g_uiScaleX + (double)entry->x);
        float scaleX = g_uiScaleX;
        rect.right = (int)(g_controlsWidth * scaleX);
        rect.top = entry->rect.top;
        rect.bottom = entry->rect.bottom + 1;
        DrawImageRectOffset(m_groups[group].surface, m_overlaySurface, &rect, 0, 0, 0);

        if (strlen(Buffer))
        {
            MenuDrawText(g_menuFont, entry->fontName, entry->fontSize, m_groups[group].surface,
                         (int)((g_keyColumnOffset * g_uiScaleX + (double)entry->x) + g_oneFloat), entry->y + 1, 0, 0,
                         0x80808, Buffer);
            MenuDrawText(g_menuFont, entry->fontName, entry->fontSize, m_groups[group].surface,
                         (int)(g_keyColumnOffset * g_uiScaleX + (double)entry->x), entry->y, 0, 0, 0xFFFFFF, Buffer);
        }
    }
    g_menuFont->m_hasAvg = savedHasAvg;
}

void KeyControlsWindow::ClampScroll()
{
    int y = m_scrollY;
    int baseScroll = m_scrollY;
    for (int g = 0; g < (int)(sizeof(m_groups) / sizeof(m_groups[0])); ++g)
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

int KeyControlsWindow::Input(int msg, int wParam, int lParam)
{
    POINT point;
    int newKey = -1;
    GetMenuCursorPos(&point);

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
                        int hit = HitTest(&point);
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
                        while (group < (int)(sizeof(m_groups) / sizeof(m_groups[0])))
                        {
                            while (item < (int)(sizeof(m_groups[group].items) / sizeof(m_groups[group].items[0])))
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
                int hit = HitTest(&point);
                if (hit >= 0)
                    SelectItem(HIWORD(hit), (unsigned short)hit, 0);
                break;
            }
            case WM_MOUSEWHEEL:
            {
                int steps = (int)(ShortToFloat(HIWORD(wParam)) * g_wheelStepScale);
                int buttonIndex = steps < 0 ? 3 : 2;
                m_buttonSlots[buttonIndex].m_widget->m_dragStep = abs(steps);
                m_buttonSlots[buttonIndex].m_widget->Update();
                break;
            }
        }

        m_ui2d->ProcessEvent(&point, msg, wParam, lParam);
    }
    return 1;
}

void KeyControlsWindow::RestoreDefaults()
{
    for (int g = 0; g < (int)(sizeof(m_groups) / sizeof(m_groups[0])); ++g)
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

void KeyControlsWindow::SaveControls()
{
    LOCALIZED_PATH *controlPath = new LOCALIZED_PATH("controls.ini", "RESOURCE\\INI\\", 0);
    char Buffer[256];
    char String[256];
    for (int i = 0;
         i < (int)(sizeof(((MenuKeyTable *)g_keyTable)->m_lines) / sizeof(((MenuKeyTable *)g_keyTable)->m_lines[0]));
         ++i)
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
        if (line->m_type < 0)
            line->m_type = -1;
        sprintf(Buffer, "control%d", i);
        sprintf(String, "%d,%d,%d,%d,%d", line->m_type, line->m_defaultKey, line->m_defaultAltKey, line->m_primaryKey,
                line->m_secondaryKey);
        controlPath->WriteKey("Controls", Buffer, String);
    }
    if (controlPath)
    {
        MenuEmptyCallback(controlPath);
        operator delete(controlPath);
    }
}

void __fastcall KeyControlsButtonNotify(CButton *button, KeyControlsWindow *window)
{
    BOOL pressed = button->m_result == 1;
    int dragStep = button->m_dragStep;
    int state = button->m_state;
    button->m_result = 0;
    button->m_dragStep = 0;

    DrawImageClippedToSurface(window->m_screenSurface, window->m_backgroundSurface, &button->m_rect, 0, 0, 0);
    DrawImageAt(window->m_screenSurface, window->m_buttonSlots[button->m_id].m_surfaces[state], button->m_rect.left,
                button->m_rect.top, 1);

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
