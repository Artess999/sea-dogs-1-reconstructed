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
    m_2d = 0;
}

// ref 0x10001DA0
KeyControlsWindow::~KeyControlsWindow()
{
    Menu2D * d = m_2d;
    if (d)
    {
        d->~Menu2D();
        operator delete(d);
    }
}

// ref 0x10001DD0 (slot 0)
int KeyControlsWindow::Create()
{
    m_2d = new Menu2D(dword_1001F768, 0);
    dword_1001DB58 = VAPI_EVENT_OF(dword_1001F76C)(dword_1001F76C, 0xBD4, 5, 0, 0);
    m_004 = sub_10011AA0(lpFileName->GetKey(aKeycontrols, aBackground_0),
                         ReturnedString);
    m_018 = 0;
    m_01C = 0;
    m_2d->SetViewport(0, 0);

    m_screenRect = dword_1001DB90;
    m_008 = sub_10011A70(&m_screenRect);
    int backgroundSurface = sub_10011A70(&m_screenRect);
    sub_10012180(backgroundSurface, m_004, &dword_1001DB90, 0);
    dword_1001F770->v08(m_004);
    m_004 = backgroundSurface;

    RECT overlayRect;
    overlayRect.left = 0;
    overlayRect.top = 0;
    overlayRect.right = 1;
    overlayRect.bottom = 1;
    m_overlaySurface = sub_10011A70(&overlayRect);

    sub_100072E0(aKeycontrols_0, aLbOk, m_004, 0, 0, 15,
                 (int)sub_10003360, (int)this, &m_buttonSlots[0], m_2d);
    sub_100072E0(aKeycontrols_1, aLbDefault, m_004, 1, 0, 15,
                 (int)sub_10003360, (int)this, &m_buttonSlots[1], m_2d);
    sub_100072E0(aKeycontrols_2, aLbScrollup, m_004, 2, 0, 31,
                 (int)sub_10003360, (int)this, &m_buttonSlots[2], m_2d);
    sub_100072E0(aKeycontrols_3, aLbScrolldown, m_004, 3, 0, 31,
                 (int)sub_10003360, (int)this, &m_buttonSlots[3], m_2d);

    m_descControl = (MenuTextPanel *)sub_10006A40(
        aKeycontrols_4, aEditcontrolsde, m_004, 3, 0, (int)this, m_2d);
    m_keysControl = (MenuTextPanel *)sub_10006A40(
        aKeycontrols_5, aEditcontrolske, m_004, 3, 0, (int)this, m_2d);

    lpFileName->GetRect(aKeycontrols_6, aRectControls, &m_controlsRect,
                        flt_1001F2DC, flt_1001F320);

    char Buffer[256];
    int i = 0;
    MENU_UI_SLOT * title = &m_titles[0];
    do
    {
        sprintf(Buffer, aTitleD_0, i);
        if (!sub_10006630(aKeycontrols_7, Buffer, m_004, title))
            break;
        ++i;
        ++title;
    }
    while (i < 0x40);

    return BuildControls();
}

// ref 0x10002050
int KeyControlsWindow::BuildControls()
{
    MenuPath * controlPath = new MenuPath(aControlsIni, aResourceIni, 0);

    m_contentHeight = 0;
    memset(m_keyFields, 0, sizeof(m_keyFields));
    for (int i = 0; i < 256; ++i)
    {
        sprintf(m_keyFields[i].name, aKeyD, i);
        lpFileName->ResolveTemplate(m_keyFields[i].name);
        if (strlen(m_keyFields[i].name))
            m_keyFields[i].unk_00 = 1;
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
        sprintf(Buffer, aControlD, control);
        if (sub_10007AB0(aKeycontrols_8, Buffer, &desc) &&
            desc.code >= 0 && desc.code < 6)
        {
            MENU_KEY_GROUP * group = &m_groups[desc.code];
            group->items[group->count++] = desc;
        }
    }

    ArgList->m_hasAvg = 1;
    ArgList->m_avgR = 162;
    ArgList->m_avgG = 133;
    ArgList->m_avgB = 99;

    for (int g = 0; g < 6; ++g)
    {
        MENU_KEY_GROUP * group = &m_groups[g];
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
        groupRect.right = (int)(flt_1001A184 * flt_1001F2DC);
        groupRect.bottom = (int)(maxHeight + flt_1001A180 * flt_1001F320);
        m_contentHeight = (int)(m_contentHeight + maxHeight +
                                flt_1001A180 * flt_1001F320);
        group->surface = sub_10011A70(&groupRect);

        for (int j = 0; j < group->count; ++j)
        {
            MENU_CONTROL_ENTRY * item = &group->items[j];
            if (item->keyIndex >= 0 && m_selectedGroup < 0)
            {
                m_selectedItem = j;
                m_selectedGroup = g;
            }
            MenuDrawText(ArgList, item->fontName, item->fontSize,
                         group->surface, item->x, item->y, item->flags,
                         0, item->color, item->text);
            RenderItem(g, j);
        }
    }

    ArgList->m_hasAvg = 0;
    m_scrollY = 0;
    m_editing = 0;
    int result = SelectItem(m_selectedGroup, m_selectedItem, 0);

    if (controlPath)
    {
        nullsub_1(controlPath);
        operator delete(controlPath);
    }
    return result;
}

// ref 0x10002380 (slot 1)
void KeyControlsWindow::Show()
{
    if (!m_010)
    {
        Create();
        m_010 = 1;
    }
    sub_10012060(m_008, m_004, 0, 0, 0);
    m_2d->SetModal(0);
    m_2d->Reset();
    m_03C = 1;
}



// ref 0x100023D0 (slot 4)
int KeyControlsWindow::Update()
{
    if (m_03C)
    {
        sub_10012060(m_008, m_004, 0, 0, 0);
        m_2d->Reset();
        int y = m_scrollY;
        for (int g = 0; g < 6; ++g)
        {
            MENU_KEY_GROUP * group = &m_groups[g];
            if (group->count)
            {
                sub_100120F0(m_008, (int)group->surface, &m_controlsRect,
                             m_controlsRect.left,
                             m_controlsRect.top + y, 1);
                y = (int)(group->rect.bottom + flt_1001A180 * flt_1001F320 +
                          (double)y);
            }
        }
        m_03C = 0;
        m_038 = 1;
    }
    if (m_038)
    {
        sub_10011FD0(m_008, m_018, m_01C, 0);
        m_038 = 0;
    }
    return 1;
}


// ref 0x100024E0
int KeyControlsWindow::SelectItem(int group, int item, int highlight)
{
    if (group < 0 || item < 0)
        return -1;

    MENU_KEY_GROUP * targetGroup = &m_groups[group];
    MENU_CONTROL_ENTRY * entry = &targetGroup->items[item];
    if (entry->keyIndex < 0)
        return entry->keyIndex;

    ArgList->m_hasAvg = 1;
    ArgList->m_avgR = 162;
    ArgList->m_avgG = 133;
    ArgList->m_avgB = 99;

    int oldGroup = m_selectedGroup;
    if (oldGroup >= 0)
    {
        int oldItem = m_selectedItem;
        if (oldItem >= 0)
        {
            MENU_CONTROL_ENTRY * oldEntry = &m_groups[oldGroup].items[oldItem];
            if (oldEntry && oldEntry->keyIndex >= 0)
            {
                RECT rc;
                rc.left = 0;
                rc.right = (int)(flt_1001A188 * flt_1001F2DC);
                rc.top = oldEntry->rect.top;
                rc.bottom = oldEntry->rect.bottom + 1;
                sub_100121E0((int)m_groups[oldGroup].surface,
                             (int)m_overlaySurface, &rc, 0, 0, 0);
                MenuDrawText(ArgList, oldEntry->fontName, oldEntry->fontSize,
                             (int)m_groups[oldGroup].surface,
                             oldEntry->x, oldEntry->y, oldEntry->flags, 0,
                             oldEntry->color, oldEntry->text);
            }
        }
    }

    if (entry && entry->keyIndex >= 0)
    {
        MenuDrawText(ArgList, entry->fontName, entry->fontSize,
                     (int)targetGroup->surface, entry->x + 1, entry->y + 1,
                     entry->flags, 0, 0x80808, entry->text);
        MenuDrawText(ArgList, entry->fontName, entry->fontSize,
                     (int)targetGroup->surface, entry->x, entry->y,
                     entry->flags, 0, highlight ? 0xFF08FF : 0x8FF08,
                     entry->text);
    }

    ArgList->m_hasAvg = 0;
    m_03C = 1;
    m_selectedGroup = group;
    m_selectedItem = item;
    return group;
}

// ref 0x10002740
int KeyControlsWindow::HitTest(POINT * pt)
{
    if (!pt || !PtInRect(&m_controlsRect, *pt))
        return -1;

    int y = m_scrollY;
    for (int g = 0; g < 6; ++g)
    {
        MENU_KEY_GROUP * group = &m_groups[g];
        if (group->count)
        {
            RECT rc = group->rect;
            OffsetRect(&rc, m_controlsRect.left, y + m_controlsRect.top);
            if (PtInRect(&rc, *pt))
            {
                for (int j = 0; j < group->count; ++j)
                {
                    RECT itemRect = group->items[j].rect;
                    OffsetRect(&itemRect, m_controlsRect.left,
                               y + m_controlsRect.top);
                    if (PtInRect(&itemRect, *pt))
                        return ((unsigned short)j) |
                               ((unsigned short)g << 16);
                }
            }
            y = (int)((double)group->rect.bottom +
                      flt_1001A180 * flt_1001F320 + (double)y);
        }
    }
    return -1;
}

// ref 0x100028D0
void KeyControlsWindow::RenderItem(int group, int item)
{
    MENU_CONTROL_ENTRY * entry = &m_groups[group].items[item];
    if (entry->keyIndex < 0)
        return;

    int savedHasAvg = ArgList->m_hasAvg;
    ArgList->m_hasAvg = 1;
    ArgList->m_avgR = 162;
    ArgList->m_avgG = 133;
    ArgList->m_avgB = 99;

    MenuKeyTable * table = (MenuKeyTable *)dword_1001DB58;
    MENU_KEY_LINE * line = table->GetLineAt(entry->keyIndex);
    if (line)
    {
        char Buffer[256];
        Buffer[0] = 0;
        if (line->unk_0C >= 0 && line->unk_10 < 0)
            sprintf(Buffer, aS_0, m_keyFields[line->unk_0C].name);
        if (line->unk_0C >= 0 && line->unk_10 >= 0)
            sprintf(Buffer, aSOrS, m_keyFields[line->unk_0C].name,
                    m_keyFields[line->unk_10].name);

        RECT rc;
        rc.left = (int)(flt_1001A190 * flt_1001F2DC + (double)entry->x);
        rc.right = (int)(flt_1001A184 * flt_1001F2DC);
        rc.top = entry->rect.top;
        rc.bottom = entry->rect.bottom + 1;
        sub_100121E0((int)m_groups[group].surface, (int)m_overlaySurface,
                     &rc, 0, 0, 0);

        if (strlen(Buffer))
        {
            MenuDrawText(ArgList, entry->fontName, entry->fontSize,
                         (int)m_groups[group].surface,
                         (int)(flt_1001A190 * flt_1001F2DC +
                               (double)entry->x + flt_1001A18C),
                         entry->y + 1, 0, 0, 0x80808, Buffer);
            MenuDrawText(ArgList, entry->fontName, entry->fontSize,
                         (int)m_groups[group].surface,
                         (int)(flt_1001A190 * flt_1001F2DC + (double)entry->x),
                         entry->y, 0, 0, 0xFFFFFF, Buffer);
        }
    }
    ArgList->m_hasAvg = savedHasAvg;
}

// ref 0x10002B00
void KeyControlsWindow::ClampScroll()
{
    int y = m_scrollY;
    int baseScroll = m_scrollY;
    for (int g = 0; g < 6; ++g)
    {
        MENU_KEY_GROUP * group = &m_groups[g];
        if (group->count)
        {
            if (g == m_selectedGroup)
            {
                MENU_CONTROL_ENTRY * item = &group->items[m_selectedItem];
                if (item->rect.top + y <= m_controlsRect.top)
                    m_scrollY = baseScroll + m_controlsRect.top -
                                item->rect.top - y;

                double bottomLimit =
                    (double)(m_controlsRect.bottom - m_controlsRect.top) -
                    flt_1001A194 * flt_1001F320;
                double itemBottom = (double)(item->rect.bottom + y);
                if (itemBottom >= bottomLimit)
                    m_scrollY = (int)((double)m_scrollY -
                                      (itemBottom - bottomLimit));
                break;
            }
            y = (int)((double)group->rect.bottom +
                      flt_1001A180 * flt_1001F320 + (double)y);
        }
    }

    if (m_scrollY > 0)
        m_scrollY = 0;
    if (m_scrollY + m_contentHeight <=
        m_controlsRect.bottom - m_controlsRect.top - 20)
        m_scrollY = m_controlsRect.bottom - m_contentHeight -
                    m_controlsRect.top - 20;
    m_03C = 1;
}

// ref 0x10002C50 (slot 6)
int KeyControlsWindow::Input(int a2, int a3, int a4)
{
    POINT pt;
    sub_10011960(&pt);

    if (m_editing == 1)
    {
        MENU_KEY_GROUP * captureGroup = &m_groups[m_captureGroup];
        MENU_CONTROL_ENTRY * entry = &captureGroup->items[m_captureItem];
        if (!entry)
        {
            m_editing = 0;
            SelectItem(m_selectedGroup, m_selectedItem, 0);
            return 1;
        }

        MenuKeyTable * table = (MenuKeyTable *)dword_1001DB58;
        MENU_KEY_LINE * line = table->GetLineAt(entry->keyIndex);
        if (!line)
        {
            m_editing = 0;
            SelectItem(m_selectedGroup, m_selectedItem, 0);
            return 1;
        }
        if (a2 != 0x101)
            return 1;

        int newKey = -1;
        if (a3 == 1)
        {
            dword_1001DB5C = 1;
            if (!m_keyFields[a3].unk_00)
                return 1;
            newKey = a3;
        }
        else if (a3 == 27)
        {
            m_editing = 0;
            SelectItem(m_selectedGroup, m_selectedItem, 0);
        }
        else
        {
            if (!m_keyFields[a3].unk_00)
                return 1;
            newKey = a3;
        }

        int index = newKey;
        if (captureGroup->count > 0)
        {
            for (int j = 0; j < captureGroup->count; ++j)
            {
                MENU_KEY_LINE * other =
                    table->GetLineAt(captureGroup->items[j].keyIndex);
                if (other)
                {
                    if (other->unk_0C == index)
                    {
                        other->unk_0C = other->unk_10;
                        other->unk_10 = -1;
                        RenderItem(m_captureGroup, j);
                    }
                    if (other->unk_10 == index)
                    {
                        other->unk_10 = -1;
                        RenderItem(m_captureGroup, j);
                    }
                }
            }
        }

        if (line->unk_0C >= 0)
        {
            if (line->unk_10 < 0 && line->unk_0C != index)
                line->unk_10 = index;
        }
        else if (line->unk_10 < 0)
        {
            line->unk_0C = index;
        }

        RenderItem(m_captureGroup, m_captureItem);
        m_editing = 0;
        SelectItem(m_selectedGroup, m_selectedItem, 0);
        m_03C = 1;
        return 1;
    }

    if (a2 > 0x200)
    {
        if (a2 == 0x20A)
        {
            int delta = (short)HIWORD(a4);
            int steps = (int)((float)delta * flt_1001A14C);
            int buttonIndex = steps < 0 ? 3 : 2;
            MenuButton * button =
                (MenuButton *)m_buttonSlots[buttonIndex].m_widget;
            button->m_dragStep = steps < 0 ? -steps : steps;
            button->GetCallback();
        }
    }
    else if (a2 == 0x200)
    {
        int hit = HitTest(&pt);
        if (hit >= 0)
            SelectItem(HIWORD(hit), (unsigned short)hit, 0);
    }
    else if (a2 == 0x100)
    {
        if (a3 == 27)
        {
            sub_100060F0(1);
        }
        else if (a3 == 38)
        {
            int group = m_selectedGroup;
            int item = m_selectedItem - 1;
            int found = 0;
            if (group >= 0)
            {
                while (!found && group >= 0)
                {
                    while (item >= 0 &&
                           m_groups[group].items[item].keyIndex < 0)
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
        else if (a3 == 40)
        {
            int group = m_selectedGroup;
            int item = m_selectedItem + 1;
            int found = 0;
            if (group >= 0 && group < 6)
            {
                while (!found && group < 6)
                {
                    while (item < 48 &&
                           m_groups[group].items[item].keyIndex < 0)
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
    else if (a2 == 0x101)
    {
        if (a3 == 1)
        {
            int hit = HitTest(&pt);
            if (hit >= 0)
            {
                int group = HIWORD(hit);
                int item = (unsigned short)hit;
                m_captureGroup = group;
                m_captureItem = item;
                MenuKeyTable * table = (MenuKeyTable *)dword_1001DB58;
                MENU_KEY_LINE * line = table->GetLineAt(
                    m_groups[group].items[item].keyIndex);
                if (line)
                {
                    if (line->unk_0C >= 0 && line->unk_10 >= 0)
                    {
                        line->unk_0C = -1;
                        line->unk_10 = -1;
                    }
                    SelectItem(group, item, 1);
                    RenderItem(group, item);
                    m_editing = 1;
                    m_captureGroup = group;
                    m_captureItem = item;
                }
            }
        }
        else if (a3 == 13)
        {
            int group = m_selectedGroup;
            int item = m_selectedItem;
            MenuKeyTable * table = (MenuKeyTable *)dword_1001DB58;
            MENU_KEY_LINE * line = table->GetLineAt(
                m_groups[group].items[item].keyIndex);
            if (line)
            {
                if (line->unk_0C >= 0 && line->unk_10 >= 0)
                {
                    line->unk_0C = -1;
                    line->unk_10 = -1;
                }
                SelectItem(group, item, 1);
                RenderItem(group, item);
                m_editing = 1;
                m_captureGroup = group;
                m_captureItem = item;
            }
        }
    }

    m_2d->ProcessEvent(&pt, a2, a3, a4);
    return 1;
}

// ref 0x100031E0
void KeyControlsWindow::RestoreDefaults()
{
    for (int g = 0; g < 6; ++g)
    {
        MENU_KEY_GROUP * group = &m_groups[g];
        if (group->count)
        {
            for (int j = 0; j < group->count; ++j)
            {
                MENU_CONTROL_ENTRY * item = &group->items[j];
                if (item->keyIndex >= 0)
                {
                    MENU_KEY_LINE * line =
                        ((MenuKeyTable *)dword_1001DB58)->GetLineAt(
                            item->keyIndex);
                    line->unk_0C = line->unk_04;
                    line->unk_10 = line->unk_08;
                    RenderItem(g, j);
                }
            }
        }
    }
    m_03C = 1;
}

// ref 0x10003260
void KeyControlsWindow::SaveControls()
{
    MenuPath * controlPath = new MenuPath(aControlsIni_0, aResourceIni_0, 0);
    char Buffer[256];
    char String[256];
    MenuKeyTable * table = (MenuKeyTable *)dword_1001DB58;
    for (int i = 0; i < 0x60; ++i)
    {
        MENU_KEY_LINE * line = table->GetLineAt(i);
        if (!line)
            break;
        if (line->unk_0C < 0)
            line->unk_0C = -1;
        if (line->unk_10 < 0)
            line->unk_10 = -1;
        if (line->unk_04 < 0)
            line->unk_04 = -1;
        if (line->unk_08 < 0)
            line->unk_08 = -1;
        if (line->unk_00 < 0)
            line->unk_00 = -1;
        sprintf(Buffer, aControlD_0, i);
        sprintf(String, aDDDDD, line->unk_00, line->unk_04, line->unk_08,
                line->unk_0C, line->unk_10);
        controlPath->WriteKey(aControls, Buffer, String);
    }
    if (controlPath)
    {
        nullsub_1(controlPath);
        operator delete(controlPath);
    }
}

// ref 0x10003360
int __fastcall sub_10003360(MenuButton * button, KeyControlsWindow * window)
{
    int state = button->m_20;
    BOOL pressed = button->m_24 == 1;
    int dragStep = button->m_dragStep;
    button->m_24 = 0;
    button->m_dragStep = 0;

    sub_10012240(window->m_008, window->m_004, &button->m_rect, 0, 0, 0);
    sub_10012060(window->m_008,
                 (int)window->m_buttonSlots[button->m_1C].m_surfaces[state],
                 button->m_rect.left, button->m_rect.top, 1);

    if (pressed || dragStep > 0)
    {
        switch (button->m_1C)
        {
        case 0:
            window->SaveControls();
            {
                int result = sub_100060F0(1);
                window->m_038 = 1;
                return result;
            }
        case 1:
            window->RestoreDefaults();
            window->m_038 = 1;
            return 0;
        case 2:
            window->m_scrollY = (int)((double)window->m_scrollY +
                (double)dragStep * flt_1001A198 * flt_1001F320);
            if (window->m_scrollY > 0)
                window->m_scrollY = 0;
            window->m_03C = 1;
            break;
        case 3:
            window->m_scrollY = (int)((double)window->m_scrollY -
                (double)dragStep * flt_1001A198 * flt_1001F320);
            {
                int viewHeight = window->m_controlsRect.bottom -
                                 window->m_controlsRect.top - 20;
                if (window->m_scrollY + window->m_contentHeight <= viewHeight)
                    window->m_scrollY = window->m_controlsRect.bottom -
                        window->m_contentHeight - window->m_controlsRect.top - 20;
            }
            window->m_03C = 1;
            break;
        default:
            break;
        }
    }
    window->m_038 = 1;
    return 0;
}
