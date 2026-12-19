#include <windows.h>
#include "ui_types.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "MENU.h"
#include "MENU_path.h"
#include "MENU_menu.h"
#include "MENU_2d.h"
#include "MENU_ui.h"
#include "MENU_font.h"
#include "MENU_helpers.h"
#include "w_messagebox.h"
#include "w_loadgame.h"

// ---------------------------------------------------------------------------
// Load game screen (vtable 0x1001A1A0, 0x29648 bytes).
// ---------------------------------------------------------------------------

// ref 0x100034E0
LoadGameWindow::LoadGameWindow()
{
    m_lastClickTick = GetTickCount();
    m_2d = 0;
}

// ref 0x10003530
LoadGameWindow::~LoadGameWindow()
{
    Menu2D * d = m_2d;
    if (d)
    {
        d->~Menu2D();
        operator delete(d);
    }
}

// ref 0x10003560 (slot 0)
int LoadGameWindow::Create()
{
    m_2d = new Menu2D(dword_1001F768, 0);
    m_004 = sub_10011AA0(lpFileName->GetKey(aLoadgame, aBackground_1),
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

    sub_100072E0(aLoadgame_0, aLbLoad, m_004, 1, 0, 15,
                 (int)LoadGameButtonNotify, (int)this, &m_buttonSlots[1], m_2d);
    sub_100072E0(aLoadgame_1, aLbDelete, m_004, 4, 0, 15,
                 (int)LoadGameButtonNotify, (int)this, &m_buttonSlots[4], m_2d);
    sub_100072E0(aLoadgame_2, aLbExit_0, m_004, 0, 0, 15,
                 (int)LoadGameButtonNotify, (int)this, &m_buttonSlots[0], m_2d);
    sub_100072E0(aSavegame, aLbScrollup_0, m_004, 2, 0, 15,
                 (int)LoadGameButtonNotify, (int)this, &m_buttonSlots[2], m_2d);
    sub_100072E0(aSavegame_0, aLbScrolldown_0, m_004, 3, 0, 15,
                 (int)LoadGameButtonNotify, (int)this, &m_buttonSlots[3], m_2d);

    m_editFiles = (MenuTextPanel *)sub_10006A40(
        aLoadgame_3, aEditfiles, m_004, 1, (int)LoadGameEditFilesNotify,
        (int)this, m_2d);
    m_editFileName = (MenuTextPanel *)sub_10006A40(
        aSavegame_1, aEditfilename, m_004, 2, (int)LoadGameEditFileNameNotify,
        (int)this, m_2d);
    m_editFileText = (MenuTextPanel *)sub_10006A40(
        aSavegame_2, aEditfiletext, m_004, 3, (int)LoadGameEditTextNotify,
        (int)this, m_2d);
    m_editDesc = (MenuTextPanel *)sub_10006A40(
        aSavegame_3, aEditdesc, m_004, 4, (int)LoadGameEditTextNotify,
        (int)this, m_2d);

    m_scrollBox = (MenuEditBox *)sub_10007EF0(
        aLoadgame_4, aScrollFiles, m_004, m_2d, 0, &m_scrollLayout,
        (int)nullsub_1, (int)this);

    char Buffer[256];
    int i = 0;
    MENU_UI_SLOT * title = &m_titles[0];
    do
    {
        sprintf(Buffer, aTitleD_1, i);
        if (!sub_10006630(aLoadgame_5, Buffer, m_004, title))
            break;
        ++i;
        ++title;
    }
    while (i < 0x40);

    m_count = 0;
    sub_10006000(aLoadgame_6, aRamka, -1, 0, 0, m_004, 0);

    lpFileName->GetRect(aSavegame_4, aIconsrect, &m_iconsRect,
                        flt_1001F2DC, flt_1001F320);
    m_icon1 = sub_10011B50(lpFileName->GetKey(aSavegame_5, aIcon1),
                           ReturnedString);
    m_icon2 = sub_10011B50(lpFileName->GetKey(aSavegame_6, aIcon2),
                           ReturnedString);
    dword_1001F770->v07(m_icon1, &m_iconRect);
    m_iconRect.right += 10;
    m_columns = (m_iconsRect.right - m_iconsRect.left) / m_iconRect.right;
    m_rows = (m_iconsRect.bottom - m_iconsRect.top) / m_iconRect.bottom;
    lpFileName->GetIntList(aSavegame_7, aSavespriteRect,
                           (int *)&m_spriteRect);
    lpFileName->GetIntList(aSavegame_8, aFilenamerect,
                           (int *)&m_fileNameRect);
    lpFileName->GetIntList(aSavegame_9, aFiletextrect,
                           (int *)&m_fileTextRect);

    strcpy(m_deleteFormat, aSavetdelete);
    lpFileName->GetText(m_deleteFormat);
    return 0;
}

// ref 0x100039A0
int LoadGameWindow::RefreshFiles()
{
    for (int i = 0; i < 256; ++i)
    {
        if (i < m_count)
            dword_1001F770->v08(m_saveFiles[i].surface);
        m_saveFiles[i].surface = (dword)-1;
    }

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(aResourceSavesS_9, &findData);
    memset(m_saveFiles, 0, sizeof(m_saveFiles));
    m_count = 0;
    if (hFind == (HANDLE)-1)
        return 0;

    do
    {
        MENU_SAVE_ENTRY * entry = &m_saveFiles[m_count];
        entry->lastWrite.dwLowDateTime = findData.ftLastWriteTime.dwLowDateTime;
        entry->lastWrite.dwHighDateTime = findData.ftLastWriteTime.dwHighDateTime;
        strncpy(entry->name, findData.cFileName,
                strlen(findData.cFileName) - 4);

        char Buffer[256];
        sprintf(Buffer, aSavesSTga_0, entry->name);
        entry->surface = (dword)sub_10011AA0(Buffer, unk_1001DB60);
        sprintf(Buffer, aResourceSavesS_10, entry->name);
        FILE * file = fopen(Buffer, aRb);
        if (file)
        {
            fread(entry->description, 1, 0x100, file);
            fclose(file);
        }
        ++m_count;
    }
    while (FindNextFileA(hFind, &findData) && m_count < 256);

    int count = m_count;
    if (count > 0)
    {
        for (int i = 0; i < count - 1; ++i)
        {
            for (int j = i + 1; j < count; ++j)
            {
                if (CompareFileTime(&m_saveFiles[i].lastWrite,
                                    &m_saveFiles[j].lastWrite) > 0)
                {
                    MENU_SAVE_ENTRY temporary = m_saveFiles[i];
                    m_saveFiles[i] = m_saveFiles[j];
                    m_saveFiles[j] = temporary;
                }
            }
        }
    }

    count = m_count;
    m_selected = count - 1;
    int pageCount = (m_columns + count - 1) / m_columns;
    int scroll = 0;
    if (pageCount > m_scrollBox->m_pageSize)
        scroll = pageCount - 1;
    m_scrollBox->SetScrollRange(scroll, 0, pageCount);
    m_scrollBox->SetScrollPos(scroll);
    return (int)FindClose(hFind);
}

// ref 0x10003E00
int LoadGameWindow::DeleteSelectedFile()
{
    if (m_selected < 0)
        return m_selected;
    if (m_2d->m_widgets[m_2d->m_active] == m_editDesc)
        return m_selected;

    char Buffer[256];
    sprintf(Buffer, aResourceSavesS, m_saveFiles[m_selected].name);
    int result = DeleteFileA(Buffer);
    if (result)
        m_03C = 1;
    sprintf(Buffer, aResourceSavesS_0, m_saveFiles[m_selected].name);
    result = DeleteFileA(Buffer);
    if (result)
        m_03C = 1;
    sprintf(Buffer, aResourceSavesS_1, m_saveFiles[m_selected].name);
    result = DeleteFileA(Buffer);
    if (result)
        m_03C = 1;
    return result;
}

// ref 0x10003C40 (slot 1)
void LoadGameWindow::Show()
{
    if (!m_010)
    {
        Create();
        m_010 = 1;
    }
    sub_10012060(m_008, m_004, 0, 0, 0);
    m_2d->SetModal(0);
    m_2d->Reset();
    m_selected = 0;
    m_03C = 1;
}


// ref 0x10003C90 (slot 4)
int LoadGameWindow::Update()
{
    if (m_03C)
    {
        m_scrollBox->SetPageSize(m_rows);
        RefreshFiles();
        m_scrollBox->SetScrollRange(m_scrollBox->m_scrollPos, 0,
            (m_count + m_columns - 1) / m_columns);
        sub_10012060(m_008, m_004, 0, 0, 0);
        m_2d->Reset();
        RenderFiles();
        m_03C = 0;
        m_038 = 1;
    }
    if (m_038)
        sub_10011FD0(m_008, m_018, m_01C, 0);
    m_038 = 0;
    return 1;
}

// ref 0x10003D40 (slot 5)
int LoadGameWindow::MouseMove(int a2)
{
    POINT point;
    sub_10011960(&point);
    ((MenuButton *)m_buttonSlots[4].m_widget)->SetEnabledState(m_count > 0);
    ((MenuButton *)m_buttonSlots[1].m_widget)->SetEnabledState(m_count > 0);
    ((MenuButton *)m_buttonSlots[2].m_widget)->SetEnabledState(
        m_scrollBox->m_scrollPos > 0);
    ((MenuButton *)m_buttonSlots[3].m_widget)->SetEnabledState(
        m_scrollBox->m_scrollPos <
            m_scrollBox->m_scrollMax - m_scrollBox->m_pageSize);
    m_2d->ProcessEvent(&point, 275, a2, 0);
    return 1;
}


// ref 0x10003EF0 (slot 6)
// The byte/word table at 0x100043AC is the compiler-emitted switch jump
// table for the key codes below (data, not a function).
int LoadGameWindow::Input(int a2, int a3, int a4)
{
    POINT point;
    char Buffer[256];
    char Source[256];

    sub_10011960(&point);

    switch (a2)
    {
    case 256:
    {
        switch (a3)
        {
        case 13:
            sprintf(Buffer, m_saveFiles[m_selected].name);
            memcpy(Buffer + strlen(Buffer), aSavExt, 5);
            VAPI_EVENT_OF(dword_1001F76C)(
                dword_1001F76C, 3015, 5, 0, unk_1001B56C,
                strlen(Buffer) + 1, Buffer);
            m_03C = 1;
            sub_100060F0(0);
            break;

        case 27:
            sub_100060F0(0);
            break;

        case 37:
            if (m_selected <= 0)
                break;
            --m_selected;
            if (m_selected / m_columns < m_scrollBox->m_scrollPos)
                m_scrollBox->SetScrollPos(m_scrollBox->m_scrollPos - 1);
            RenderFiles();
            break;

        case 38:
            if (m_selected <= m_columns)
                m_selected = 0;
            else
                m_selected -= m_columns;
            if (m_selected / m_columns < m_scrollBox->m_scrollPos)
                m_scrollBox->SetScrollPos(m_scrollBox->m_scrollPos - 1);
            RenderFiles();
            break;

        case 39:
            if (m_selected >= m_count - 1)
                break;
            ++m_selected;
            if (m_selected / m_columns >=
                m_scrollBox->m_scrollPos + m_scrollBox->m_pageSize)
                m_scrollBox->SetScrollPos(m_scrollBox->m_scrollPos + 1);
            RenderFiles();
            break;

        case 40:
            if (m_selected >= m_count - m_columns)
                m_selected = m_count - 1;
            else
                m_selected += m_columns;
            if (m_selected / m_columns >=
                m_scrollBox->m_scrollPos + m_scrollBox->m_pageSize)
                m_scrollBox->SetScrollPos(m_scrollBox->m_scrollPos + 1);
            RenderFiles();
            break;

        case 46:
            sprintf(Source, m_deleteFormat, m_saveFiles[m_selected].name);
            dword_1001F79C->OpenDialog(m_008, Source, 4, 3,
                                       (int)LoadGameDeleteConfirm);
            break;

        default:
            break;
        }
        break;
    }
    case 514:
    {
        int firstRow = m_scrollBox->m_scrollPos;
        int endRow = firstRow + m_rows;
        if (firstRow < endRow)
        {
            for (int row = firstRow; row < endRow; ++row)
            {
                int rowBase = row * m_columns;
                for (int col = 0; col < m_columns; ++col)
                {
                    int index = rowBase + col;
                    if (index >= m_count)
                        continue;
                    int cellHeight = m_iconRect.bottom;
                    int cellWidth = m_iconRect.right;
                    int y = m_iconsRect.top +
                            (row - m_scrollBox->m_scrollPos) * cellHeight;
                    int x = m_iconsRect.left + col * cellWidth;
                    if (point.x < x || point.x > x + cellWidth ||
                        point.y < y || point.y > y + cellHeight)
                        continue;

                    dword_1001F774->v01(aClick_2, 0, 0);
                    DWORD elapsed = GetTickCount() - m_lastClickTick;
                    m_lastClickTick = GetTickCount();
                    if (m_selected == index && elapsed <= 0x190)
                    {
                        sprintf(Buffer, m_saveFiles[m_selected].name);
                        memcpy(Buffer + strlen(Buffer), aSavExt, 5);
                        VAPI_EVENT_OF(dword_1001F76C)(
                            dword_1001F76C, 3015, 5, 0, unk_1001B56C,
                            strlen(Buffer) + 1, Buffer);
                        m_03C = 1;
                        sub_100060F0(0);
                        return 1;
                    }
                    m_selected = index;
                    RenderFiles();
                    return 1;
                }
            }
        }
        break;
    }
    case 522:
    {
        int steps = (int)((float)(short)HIWORD(a3) * flt_1001A14C);
        int count = abs(steps);
        if (count > 0)
        {
            int done = 0;
            while (true)
            {
                if (steps > 0)
                {
                    if (m_selected <= 0)
                        break;
                    --m_selected;
                    if (m_selected / m_columns < m_scrollBox->m_scrollPos)
                        m_scrollBox->SetScrollPos(m_scrollBox->m_scrollPos - 1);
                }
                else
                {
                    if (m_selected >= m_count - 1)
                        break;
                    ++m_selected;
                    if (m_selected / m_columns >=
                        m_scrollBox->m_scrollPos + m_scrollBox->m_pageSize)
                        m_scrollBox->SetScrollPos(m_scrollBox->m_scrollPos + 1);
                }
                ++done;
                if (done >= count)
                    break;
            }
        }
        RenderFiles();
        break;
    }
    default:
        break;
    }

    m_2d->ProcessEvent(&point, a2, a3, a4);
    return 1;
}

// ref 0x100043D0
// 0x100043AC (above) is switch-table data, not a function body.
void LoadGameWindow::RenderFiles()
{
    sub_10012240(m_008, m_004, &m_iconsRect, 0, 0, 0);
    int measuredWidth;
    int measuredHeight;
    ArgList->MeasureText(m_editFiles->m_fontName, m_editFiles->m_fontSize, 1,
                         aWicked, &measuredWidth, &measuredHeight);

    int firstRow = m_scrollBox->m_scrollPos;
    int endRow = firstRow + m_rows;
    if (firstRow >= endRow)
    {
        m_038 = 1;
        return;
    }

    for (int row = firstRow; row < endRow; ++row)
    {
        for (int col = 0; col < m_columns; ++col)
        {
            int index = row * m_columns + col;
            if (index >= m_count)
                continue;

            int cellHeight = m_iconRect.bottom;
            int cellWidth = m_iconRect.right;
            int y = m_iconsRect.top +
                    (row - m_scrollBox->m_scrollPos) * cellHeight;
            int x = m_iconsRect.left + col * cellWidth;

            MENU_SAVE_ENTRY * entry = &m_saveFiles[index];
            if ((int)entry->surface >= 0)
            {
                RECT rc = m_spriteRect;
                OffsetRect(&rc, x, y);
                sub_10012180(m_008, (int)entry->surface, &rc, 0);
            }
            sub_10012060(m_008, index == m_selected ? m_icon1 : m_icon2,
                         x, y, 1);

            RECT nameRect = m_fileNameRect;
            OffsetRect(&nameRect, x, y);
            dword oldFileNameColor = m_editFileName->m_color;
            dword oldFileTextColor = m_editFileText->m_color;
            m_editFileText->m_color = 0xDCDCDC;
            if (index == m_selected)
            {
                m_editFileText->m_color = 0xFFFF;
                sub_10012240(m_008, m_004, &m_editDesc->m_rect, 0, 0, 0);
                m_editDesc->SetText(entry->name);
            }
            else
            {
                m_editFileName->m_color = 0xDCDCDC;
            }
            m_editFileName->m_rect = nameRect;
            m_editFileName->SetText(entry->name);
            m_editFileName->m_color = oldFileNameColor;
            if (strlen(entry->description) != 0)
            {
                RECT textRect = m_fileTextRect;
                OffsetRect(&textRect, x, y);
                m_editFileText->m_rect = textRect;
                m_editFileText->SetText(entry->description);
            }
            m_editFileText->m_color = oldFileTextColor;
        }
    }
    m_038 = 1;
}

// ref 0x100046C0
int __fastcall LoadGameButtonNotify(MenuButton * button,
                                    LoadGameWindow * window)
{
    char Buffer[256];
    char Source[256];

    BOOL clicked = button->m_24 == 1;
    int state = button->m_20;
    button->m_24 = 0;

    sub_10012240(window->m_008, window->m_004, &button->m_rect, 0, 0, 0);
    sub_10012060(window->m_008,
                 window->m_buttonSlots[button->m_1C].m_surfaces[state],
                 button->m_rect.left, button->m_rect.top, 1);

    int result;
    if (clicked)
    {
        switch (button->m_1C)
        {
        case 2:
            window->m_scrollBox->SetScrollPos(
                window->m_scrollBox->m_scrollPos - 1);
            window->RenderFiles();
            break;
        case 3:
            window->m_scrollBox->SetScrollPos(
                window->m_scrollBox->m_scrollPos + 1);
            window->RenderFiles();
            break;
        case 1:
            sprintf(Buffer, window->m_saveFiles[window->m_selected].name);
            memcpy(Buffer + strlen(Buffer), aSavExt, 5);
            VAPI_EVENT_OF(dword_1001F76C)(
                dword_1001F76C, 3015, 5, 0, unk_1001B56C,
                strlen(Buffer) + 1, Buffer);
            window->m_03C = 1;
            result = sub_100060F0(0);
            break;
        case 0:
            result = sub_100060F0(0);
            break;
        case 4:
            sprintf(Source, window->m_deleteFormat,
                    window->m_saveFiles[window->m_selected].name);
            result = dword_1001F79C->OpenDialog(window->m_008, Source,
                                                4, 3,
                                                (int)LoadGameDeleteConfirm);
            break;
        default:
            break;
        }
    }
    window->m_038 = 1;
    return result;
}

// ref 0x100048A0
int __fastcall LoadGameEditFilesNotify(MenuTextPanel * panel,
                                       LoadGameWindow * window)
{
    int result = panel->m_24;
    if (result == 100)
    {
        result = panel->m_clickLine;
        int scrollPos = window->m_scrollBox->m_scrollPos;
        int index = scrollPos + result;
        if (index < window->m_count && index >= 0 &&
            panel->m_clickLine < window->m_scrollBox->m_pageSize)
        {
            DWORD elapsed = GetTickCount() - window->m_lastClickTick;
            window->m_lastClickTick = GetTickCount();
            if (window->m_selected == index)
            {
                if (elapsed <= 0x190)
                {
                    dword_1001F774->v01(aClick_1, 0, 0);
                    char Buffer[256];
                    sprintf(Buffer, window->m_saveFiles[window->m_selected].name);
                    memcpy(Buffer + strlen(Buffer), aSavExt, 5);
                    VAPI_EVENT_OF(dword_1001F76C)(
                        dword_1001F76C, 3015, 5, 0, unk_1001B56C,
                        strlen(Buffer) + 1, Buffer);
                    window->m_03C = 1;
                    return sub_100060F0(0);
                }
            }
            else
            {
                window->m_selected = index;
                window->RenderFiles();
                return dword_1001F774->v01(aClick_0, 0, 0);
            }
        }
    }
    return result;
}

// ref 0x100049E0
int __fastcall LoadGameEditTextNotify(MenuTextPanel * panel,
                                      LoadGameWindow * window)
{
    window->m_038 = 1;
    int top = panel->m_rect.top;
    int lineHeight = 0;
    ArgList->MeasureText(panel->m_fontName, panel->m_fontSize, 1, aAbcd_0,
                         0, &lineHeight);

    int yOffset = (int)((panel->m_rect.bottom -
                         panel->m_lineCount * lineHeight - top) * flt_1001A19C);
    int lineIndex = panel->m_topLine;
    int endLine = lineIndex + panel->m_visibleLines;
    if (lineIndex < endLine)
    {
        do
        {
            if (lineIndex < panel->m_lineCount)
            {
                TEXT_LINE * line = &panel->m_lines[lineIndex];
                char Destination[256];
                strncpy(Destination, line->start, line->count);
                Destination[line->count] = 0;
                int x = (int)((panel->m_rect.left + panel->m_rect.right) *
                              flt_1001A19C);
                int y = top + yOffset + lineHeight * (lineIndex - panel->m_topLine);
                MenuDrawText(ArgList, panel->m_fontName, panel->m_fontSize,
                             window->m_008, x, y, 1, 1, panel->m_color,
                             aS_1, Destination);
            }
            ++lineIndex;
        }
        while (lineIndex < panel->m_topLine + panel->m_visibleLines);
    }
    return yOffset;
}

// ref 0x10004B20
int __fastcall LoadGameEditFileNameNotify(MenuTextPanel * panel,
                                          LoadGameWindow * window)
{
    window->m_038 = 1;
    int centerY = (panel->m_rect.bottom - panel->m_rect.top) / 2 +
                  panel->m_rect.top;

    for (int lineIndex = panel->m_topLine;
         lineIndex <= panel->m_topLine;
         ++lineIndex)
    {
        TEXT_LINE * line = &panel->m_lines[lineIndex];
        char Destination[256];
        strncpy(Destination, line->start, line->count);
        Destination[line->count] = 0;
        int x = (int)((panel->m_rect.left + panel->m_rect.right) *
                      flt_1001A19C);
        int y = centerY - panel->m_fontSize / 2;
        MenuDrawText(ArgList, panel->m_fontName, panel->m_fontSize,
                     window->m_008, x, y, 1, 1, panel->m_color,
                     Destination);
    }

    if (panel->m_blinkState != 0)
    {
        TEXT_LINE * activeLine = &panel->m_lines[panel->m_activeLine];
        char Destination[256];
        strncpy(Destination, activeLine->start, activeLine->count);
        int fullWidth = 0;
        ArgList->MeasureText(panel->m_fontName, panel->m_fontSize, 1,
                             Destination, &fullWidth, 0);
        int prefixLen = panel->m_cursor -
            (int)(panel->m_lines[panel->m_activeLine].start -
                  panel->m_lines[0].start);
        Destination[prefixLen] = 0;
        int cursorWidth = 0;
        ArgList->MeasureText(panel->m_fontName, panel->m_fontSize, 1,
                             Destination, &cursorWidth, 0);
        int y = centerY - panel->m_fontSize / 2;
        int x = (int)((float)(panel->m_rect.left + panel->m_rect.right) *
                          flt_1001A19C +
                      (float)(cursorWidth - fullWidth / 2) -
                      flt_1001A1C8 * flt_1001F2DC);
        MenuDrawText(ArgList, panel->m_fontName, panel->m_fontSize,
                     window->m_008, x, y, 0, 1, panel->m_color,
                     asc_1001B58C);
    }
    return centerY;
}

// ref 0x10004CF0
void __fastcall LoadGameDeleteConfirm(int data, int button)
{
    switch (button)
    {
    case 1:
        switch (data)
        {
        case 4:
            dword_1001F794->DeleteSelectedFile();
            dword_1001F794->m_03C = 1;
            dword_1001F794->m_038 = 1;
            break;
        default:
            dword_1001F794->m_038 = 1;
            break;
        }
        break;
    default:
        dword_1001F794->m_038 = 1;
        break;
    }
}
