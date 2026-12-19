#include <windows.h>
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
#include "MENU_world.h"
#include "w_savegame.h"
#include "w_messagebox.h"

// ---------------------------------------------------------------------------
// Save game screen (vtable 0x1001A2BC, 0x29860 bytes).
// ---------------------------------------------------------------------------

// ref 0x1000A700
SaveGameWindow::SaveGameWindow()
{
    m_lastClickTick = GetTickCount();
    m_2d = 0;
}

// ref 0x1000A750
SaveGameWindow::~SaveGameWindow()
{
    for (int i = 0; i < m_count; ++i)
    {
        if (m_files[i].icon >= 0)
            dword_1001F770->v08(m_files[i].icon);
    }
    Menu2D * d = m_2d;
    if (d)
    {
        d->~Menu2D();
        operator delete(d);
    }
}

// ref 0x1000A7B0 (slot 0)
int SaveGameWindow::Create()
{
    char Buffer[256];

    m_2d = new Menu2D(dword_1001F768, 0);
    m_surfaceA = sub_10011AA0(lpFileName->GetKey(aSavegame_10, aBackground_5),
                              ReturnedString);
    m_018 = 0;
    m_01C = 0;
    m_2d->SetViewport(0, 0);

    m_screenRect = dword_1001DB90;
    m_surfaceB = sub_10011A70(&m_screenRect);
    int screenshotSurface = sub_10011A70(&m_screenRect);
    sub_10012180(screenshotSurface, m_surfaceA, &dword_1001DB90, 0);
    dword_1001F770->v08(m_surfaceA);
    m_surfaceA = screenshotSurface;

    sub_100072E0(aSavegame_11, aLbSave, m_surfaceA, 1, 0, 15,
                 (int)SaveGameButtonNotify, (int)this, &m_buttonSlots[1], m_2d);
    sub_100072E0(aSavegame_12, aLbDelete_0, m_surfaceA, 4, 0, 15,
                 (int)SaveGameButtonNotify, (int)this, &m_buttonSlots[4], m_2d);
    sub_100072E0(aSavegame_13, aLbExit_3, m_surfaceA, 0, 0, 15,
                 (int)SaveGameButtonNotify, (int)this, &m_buttonSlots[0], m_2d);
    sub_100072E0(aSavegame_14, aLbScrollup_1, m_surfaceA, 2, 0, 15,
                 (int)SaveGameButtonNotify, (int)this, &m_buttonSlots[2], m_2d);
    sub_100072E0(aSavegame_15, aLbScrolldown_1, m_surfaceA, 3, 0, 15,
                 (int)SaveGameButtonNotify, (int)this, &m_buttonSlots[3], m_2d);

    m_editFiles = (MenuTextPanel *)sub_10006A40(
        aSavegame_16, aEditfiles_0, m_surfaceA, 2, (int)SaveGameFilesNotify,
        (int)this, m_2d);
    m_editFileName = (MenuTextPanel *)sub_10006A40(
        aSavegame_17, aEditfilename_0, m_surfaceA, 2,
        (int)SaveGameFileNameNotify, (int)this, m_2d);
    m_editFileText = (MenuTextPanel *)sub_10006A40(
        aSavegame_18, aEditfiletext_0, m_surfaceA, 2,
        (int)SaveGameFileTextNotify, (int)this, m_2d);
    m_editDesc = (MenuTextPanel *)sub_10006A40(
        aSavegame_19, aEditdesc_0, m_surfaceA, 2, (int)SaveGameDescNotify,
        (int)this, m_2d);

    m_editDesc->SetScroll(1);
    m_editDesc->SetText(aSaveGame);

    m_scrollBox = (MenuEditBox *)sub_10007EF0(
        aSavegame_20, aScrollFiles_0, m_surfaceA, m_2d, 0, &m_scrollLayout,
        (int)SaveGameScrollNotify, (int)this);

    int i = 0;
    MENU_UI_SLOT * title = &m_titles[0];
    do
    {
        sprintf(Buffer, aTitleD_4, i);
        if (!sub_10006630(aSavegame_21, Buffer, m_surfaceA, title))
            break;
        ++i;
        ++title;
    }
    while (i < 0x40);

    m_count = 0;
    sub_10006000(aSavegame_22, aRamka_2, -1, 0, 0, m_surfaceA, 0);

    lpFileName->GetRect(aSavegame_23, aIconsrect_0, &m_iconsRect,
                        flt_1001F2DC, flt_1001F320);
    m_icon1 = sub_10011B50(lpFileName->GetKey(aSavegame_24, aIcon1_0),
                           ReturnedString);
    m_icon2 = sub_10011B50(lpFileName->GetKey(aSavegame_25, aIcon2_0),
                           ReturnedString);
    dword_1001F770->v07(m_icon1, &m_iconRect);
    m_iconRect.right += 10;
    m_columns = (m_iconsRect.right - m_iconsRect.left) / m_iconRect.right;
    m_rows = (m_iconsRect.bottom - m_iconsRect.top) / m_iconRect.bottom;
    lpFileName->GetIntList(aSavegame_26, aSavespriteRect_0,
                           reinterpret_cast<int *>(&m_spriteRect.left));
    lpFileName->GetIntList(aSavegame_27, aFilenamerect_0,
                           reinterpret_cast<int *>(&m_fileNameRect.left));
    lpFileName->GetIntList(aSavegame_28, aFiletextrect_0,
                           reinterpret_cast<int *>(&m_fileTextRect.left));
    lpFileName->GetIntList(aSavegame_29, aScreenshotRect,
                           reinterpret_cast<int *>(&m_screenshotRect.left));

    strcpy(m_deleteText, aSavetdelete_0);
    lpFileName->GetText(m_deleteText);
    strcpy(m_overNameText, aSavetovername);
    lpFileName->GetText(m_overNameText);
    strcpy(m_overwriteText, aSavetoverwrite);
    lpFileName->GetText(m_overwriteText);
    return 0;
}

// ref 0x1000AC90
BOOL SaveGameWindow::RefreshFileList()
{
    char Buffer[256];
    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(aResourceSavesS_7, &findData);

    for (int i = 0; i < 256; ++i)
    {
        if (i < m_count)
            dword_1001F770->v08(m_files[i].icon);
        m_files[i].icon = -1;
    }
    memset(m_files, 0, sizeof(m_files));
    m_count = 0;

    if (hFind != (HANDLE)-1)
    {
        do
        {
            MENU_SAVE_FILE_RECORD * entry = &m_files[m_count];
            strncpy(entry->name, findData.cFileName,
                    strlen(findData.cFileName) - 4);
            sprintf(Buffer, aSavesSTga, entry->name);
            entry->icon = sub_10011AA0(Buffer, unk_1001F7E0);
            sprintf(Buffer, aResourceSavesS_8, entry->name);
            FILE * file = fopen(Buffer, Mode);
            if (file)
            {
                fread(entry->description, 1, 0x100, file);
                fclose(file);
            }
            ++m_count;
        }
        while (FindNextFileA(hFind, &findData) && m_count < 256);
    }

    if (m_count > 0)
    {
        for (int i = 0; i < m_count - 1; ++i)
        {
            for (int j = i + 1; j < m_count; ++j)
            {
                if (CompareFileTime(&m_files[i].lastWrite,
                                    &m_files[j].lastWrite) > 0)
                {
                    MENU_SAVE_FILE_RECORD temporary = m_files[i];
                    m_files[i] = m_files[j];
                    m_files[j] = temporary;
                }
            }
        }
    }

    MENU_SAVEGAME_GAMEINFO * info =
        reinterpret_cast<MENU_SAVEGAME_GAMEINFO *>(dword_1001F7A8);
    MENU_SAVE_FILE_RECORD * entry = &m_files[m_count];
    if (strlen(info->islandName) != 0)
    {
        int island = dword_1001DBFC->FindIsland(info->islandName);
        if (island >= 0)
            strcpy(entry->description,
                   dword_1001DBFC->m_islands[island].className);
    }
    else
    {
        strcpy(entry->description, aOpenSea);
    }

    sprintf(entry->name, aSDS, entry->description, info->year,
            byte_1001C3DC[info->month]);
    sprintf(Buffer, aDS, info->year, byte_1001C3DC[info->month]);
    strcat(entry->description, Buffer);

    int shot = (int)MenuEventOf(dword_1001F76C)(dword_1001F76C, 3017, 5, 0, 0);
    if (shot >= 0)
    {
        m_screenshotSurface = sub_10011A70(&m_screenshotRect);
        sub_10012180(m_screenshotSurface, shot, &m_screenshotRect, 0);
        entry->icon = m_screenshotSurface;
    }

    m_selected = m_count;
    ++m_count;
    m_scrollBox->SetScrollRange(m_count / m_columns, 0,
                                m_count / m_columns + 1);
    m_scrollBox->SetPageSize(m_rows);
    m_scrollBox->SetScrollPos(m_count / m_columns);
    return (BOOL)FindClose(hFind);
}

// ref 0x1000B0B0 (slot 1)
void SaveGameWindow::Show()
{
    if (!m_010)
    {
        Create();
        m_010 = 1;
    }
    sub_10012060(m_surfaceB, m_surfaceA, 0, 0, 0);
    m_2d->SetModal(0);
    m_2d->Reset();
    m_03C = 1;
}


// ref 0x1000B100 (slot 4)
int SaveGameWindow::Update()
{
    if (m_03C)
    {
        m_scrollBox->SetScrollRange(m_scrollBox->m_scrollPos, 0,
                                    m_count / m_columns + 1);
        m_scrollBox->SetPageSize(m_rows);
        sub_10012060(m_surfaceB, m_surfaceA, 0, 0, 0);
        m_2d->Reset();
        RenderFileList();
        m_03C = 0;
        m_038 = 1;
        m_2d->SelectWidget(m_editDesc);
    }
    if (m_038)
        sub_10011FD0(m_surfaceB, m_018, m_01C, 0);
    m_038 = 0;
    return 1;
}

// ref 0x1000B1B0 (slot 5)
int SaveGameWindow::MouseMove(int a2)
{
    POINT point;
    sub_10011960(&point);
    ((MenuButton *)m_buttonSlots[4].m_widget)->SetEnabledState(
        m_selected != m_count - 1);
    ((MenuButton *)m_buttonSlots[2].m_widget)->SetEnabledState(
        m_scrollBox->m_scrollPos > 0);
    ((MenuButton *)m_buttonSlots[3].m_widget)->SetEnabledState(
        m_scrollBox->m_scrollPos <= m_scrollBox->m_scrollMax);
    m_2d->ProcessEvent(&point, 275, a2, 0);
    return 1;
}

// ref 0x1000B250
BOOL SaveGameWindow::DeleteSelectedFile()
{
    char FileName[256];
    int selected = m_selected;
    if (selected != m_count - 1 && selected >= 0 &&
        m_2d->m_widgets[m_2d->m_active] != m_editDesc)
    {
        sprintf(FileName, aResourceSavesS_4, m_files[selected].name);
        if (DeleteFileA(FileName))
            m_03C = 1;
        sprintf(FileName, aResourceSavesS_5, m_files[selected].name);
        if (DeleteFileA(FileName))
            m_03C = 1;
        sprintf(FileName, aResourceSavesS_6, m_files[selected].name);
        if (DeleteFileA(FileName))
            m_03C = 1;
    }
    return RefreshFileList();
}

// ref 0x1000B350 (slot 6)
int SaveGameWindow::Input(int a2, int a3, int a4)
{
    POINT point;
    sub_10011960(&point);

    bool repaint = false;
    if (a2 == 0x100)
    {
        switch (a3)
        {
        case 13:
            if (m_2d->m_active >= 0 &&
                m_2d->m_widgets[m_2d->m_active] == m_editDesc)
            {
                bool overwrite = false;
                int count = m_count - 1;
                for (int i = 0; i < count; ++i)
                {
                    if (_strcmpi(m_files[i].name, m_editDesc->m_text) == 0)
                    {
                        overwrite = true;
                        break;
                    }
                }
                if (overwrite)
                {
                    char Buffer[256];
                    sprintf(Buffer, m_overwriteText,
                            m_files[m_selected].name);
                    dword_1001F79C->OpenDialog(m_surfaceB, Buffer, 1, 3,
                                               (int)SaveGameMessageNotify);
                }
                else
                {
                    SaveSelectedFile();
                }
            }
            else
            {
                m_2d->SelectWidget(m_editDesc);
            }
            break;

        case 27:
            sub_100060F0(0);
            break;

        case 37:
            if (m_2d->m_widgets[m_2d->m_active] != m_editDesc &&
                m_selected > 0)
            {
                --m_selected;
                if (m_selected / m_columns < m_scrollBox->m_scrollPos)
                    m_scrollBox->SetScrollPos(m_scrollBox->m_scrollPos - 1);
                repaint = true;
            }
            break;

        case 38:
            if (m_2d->m_widgets[m_2d->m_active] != m_editDesc)
            {
                if (m_selected <= m_columns)
                    m_selected = 0;
                else
                    m_selected -= m_columns;
                if (m_selected / m_columns < m_scrollBox->m_scrollPos)
                    m_scrollBox->SetScrollPos(m_scrollBox->m_scrollPos - 1);
                repaint = true;
            }
            break;

        case 39:
            if (m_2d->m_widgets[m_2d->m_active] != m_editDesc &&
                m_selected < m_count - 1)
            {
                ++m_selected;
                if (m_selected / m_columns >=
                    m_scrollBox->m_scrollPos + m_scrollBox->m_pageSize)
                    m_scrollBox->SetScrollPos(m_scrollBox->m_scrollPos + 1);
                repaint = true;
            }
            break;

        case 40:
            if (m_2d->m_widgets[m_2d->m_active] != m_editDesc)
            {
                if (m_selected >= m_count - m_columns)
                    m_selected = m_count - 1;
                else
                    m_selected += m_columns;
                if (m_selected / m_columns >=
                    m_scrollBox->m_scrollPos + m_scrollBox->m_pageSize)
                    m_scrollBox->SetScrollPos(m_scrollBox->m_scrollPos + 1);
                repaint = true;
            }
            break;

        case 46:
        {
            char Buffer[256];
            sprintf(Buffer, m_deleteText, m_files[m_selected].name);
            if (m_2d->m_active < 0 ||
                m_2d->m_widgets[m_2d->m_active] != m_editDesc)
            {
                dword_1001F79C->OpenDialog(m_surfaceB, Buffer, 4, 3,
                                           (int)SaveGameMessageNotify);
            }
            break;
        }

        default:
            break;
        }
    }
    else if (a2 == 0x202)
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

                    m_2d->SelectWidget(0);
                    dword_1001F774->v01(aClick_3, 0, 0);
                    DWORD previous = GetTickCount();
                    DWORD elapsed = previous - m_lastClickTick;
                    DWORD now = GetTickCount();
                    m_lastClickTick = now;
                    if (m_selected == index && elapsed <= 0x190)
                    {
                        if (m_selected == m_count - 1)
                        {
                            SaveSelectedFile();
                        }
                        else
                        {
                            char Buffer[256];
                            sprintf(Buffer, m_overwriteText,
                                    m_files[m_selected].name);
                            dword_1001F79C->OpenDialog(
                                m_surfaceB, Buffer, 1, 3,
                                (int)SaveGameMessageNotify);
                        }
                        return 1;
                    }
                    m_selected = index;
                    RenderFileList();
                    return 1;
                }
            }
        }
    }
    else if (a2 == 0x20A)
    {
        int steps = (int)((float)(short)(a3 >> 16) * flt_1001A14C);
        int count = abs(steps);
        for (int done = 0; done < count; ++done)
        {
            if (steps > 0)
            {
                if (m_2d->m_widgets[m_2d->m_active] == m_editDesc)
                    break;
                if (m_selected <= 0)
                    break;
                --m_selected;
                if (m_selected / m_columns < m_scrollBox->m_scrollPos)
                    m_scrollBox->SetScrollPos(m_scrollBox->m_scrollPos - 1);
            }
            else
            {
                if (m_2d->m_widgets[m_2d->m_active] == m_editDesc)
                    break;
                if (m_selected >= m_count - 1)
                    break;
                ++m_selected;
                if (m_selected / m_columns >=
                    m_scrollBox->m_scrollPos + m_scrollBox->m_pageSize)
                    m_scrollBox->SetScrollPos(m_scrollBox->m_scrollPos + 1);
            }
        }
        repaint = true;
    }

    if (repaint)
        RenderFileList();
    m_2d->ProcessEvent(&point, a2, a3, a4);
    return 1;
}

// ref 0x1000B950
void SaveGameWindow::RenderFileList()
{
    sub_10012240(m_surfaceB, m_surfaceA, &m_iconsRect, 0, 0, 0);
    int measuredWidth;
    int measuredHeight;
    ArgList->MeasureText(m_editFiles->m_fontName, m_editFiles->m_fontSize, 1,
                         aWicked_0, &measuredWidth, &measuredHeight);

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

            MENU_SAVE_FILE_RECORD * entry = &m_files[index];
            if (entry->icon >= 0)
            {
                RECT rc = m_spriteRect;
                OffsetRect(&rc, x, y);
                sub_10012180(m_surfaceB, entry->icon, &rc, 0);
            }
            sub_10012060(m_surfaceB, index == m_selected ? m_icon1 : m_icon2,
                         x, y, 1);

            RECT nameRect = m_fileNameRect;
            OffsetRect(&nameRect, x, y);
            dword oldFileNameColor = m_editFileName->m_color;
            dword oldFileTextColor = m_editFileText->m_color;
            m_editFileText->m_color = 0xDCDCDC;
            if (index == m_selected)
            {
                m_editFileText->m_color = 0xFFFF;
                sub_10012240(m_surfaceB, m_surfaceA, &m_editDesc->m_rect,
                             0, 0, 0);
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

// ref 0x1000BC40
void __fastcall SaveGameScrollNotify(MenuEditBox * box, SaveGameWindow * window)
{
    window->m_038 = 1;
}

// ref 0x1000BC50
void __fastcall SaveGameButtonNotify(MenuButton * button,
                                     SaveGameWindow * window)
{
    int state = button->m_20;
    BOOL clicked = button->m_24 == 1;
    int action = button->m_1C;
    button->m_24 = 0;

    sub_10012240(window->m_surfaceB, window->m_surfaceA, &button->m_rect,
                 0, 0, 0);
    sub_10012060(window->m_surfaceB,
                 window->m_buttonSlots[action].m_surfaces[state],
                 button->m_rect.left, button->m_rect.top, 1);

    if (clicked)
    {
        switch (action)
        {
        case 0:
            sub_100060F0(0);
            window->m_038 = 1;
            return;

        case 1:
        {
            char Buffer[256];
            int last = window->m_count - 1;
            int selected = window->m_selected;
            if (selected == last)
            {
                bool overwrite = false;
                for (int i = 0; i < last; ++i)
                {
                    if (_strcmpi(window->m_files[i].name,
                                 window->m_editDesc->m_text) == 0)
                    {
                        overwrite = true;
                        break;
                    }
                }
                if (overwrite)
                {
                    sprintf(Buffer, window->m_overNameText,
                            window->m_files[selected].name);
                }
                else
                {
                    window->SaveSelectedFile();
                    window->m_038 = 1;
                    return;
                }
            }
            else
            {
                sprintf(Buffer, window->m_overwriteText,
                        window->m_files[selected].name);
            }
            dword_1001F79C->OpenDialog(window->m_surfaceB, Buffer, 1, 3,
                                       (int)SaveGameMessageNotify);
            window->m_038 = 1;
            return;
        }

        case 2:
            window->m_scrollBox->SetScrollPos(
                window->m_scrollBox->m_scrollPos - 1);
            window->RenderFileList();
            window->m_038 = 1;
            return;

        case 3:
            window->m_scrollBox->SetScrollPos(
                window->m_scrollBox->m_scrollPos + 1);
            window->RenderFileList();
            window->m_038 = 1;
            return;

        case 4:
        {
            char Buffer[256];
            sprintf(Buffer, window->m_deleteText,
                    window->m_files[window->m_selected].name);
            dword_1001F79C->OpenDialog(window->m_surfaceB, Buffer, 4, 3,
                                       (int)SaveGameMessageNotify);
            break;
        }

        default:
            break;
        }
    }
    window->m_038 = 1;
}

// ref 0x1000BE70
int SaveGameWindow::SaveSelectedFile()
{
    char Buffer[256];
    MENU_SAVE_FILE_RECORD * entry = &m_files[m_count - 1];

    sprintf(Buffer, aResourceSavesS_2, m_editDesc->m_text);
    FILE * file = fopen(Buffer, aWB);
    if (file)
    {
        fwrite(entry->description, strlen(entry->description), 1, file);
        fclose(file);
    }

    sprintf(Buffer, aSSav, m_editDesc->m_text);
    MenuEventOf(dword_1001F76C)(dword_1001F76C, 3016, 5, 0, aS_5,
                                strlen(Buffer) + 1, Buffer);

    sprintf(Buffer, aResourceSavesS_3, m_editDesc->m_text);
    sub_10012320(m_screenshotSurface, Buffer);
    m_03C = 1;
    return sub_100060F0(0);
}

// ref 0x1000BF70
void __fastcall SaveGameFilesNotify(MenuTextPanel * panel,
                                    SaveGameWindow * window)
{
    if (panel->m_24 == 100)
    {
        int row = window->m_scrollBox->m_scrollPos + panel->m_clickLine;
        if (row < window->m_count && row >= 0 &&
            panel->m_clickLine < window->m_scrollBox->m_pageSize &&
            window->m_selected != row)
        {
            dword_1001F774->v01(aClick_4, 0, 0);
            window->m_selected = row;
            window->RenderFileList();
            window->m_editDesc->SetText(window->m_files[row].name);
        }
    }
}

// ref 0x1000BFF0
void __fastcall SaveGameDescNotify(MenuTextPanel * panel,
                                   SaveGameWindow * window)
{
    char Destination[256];
    RECT rc;
    rc.left = panel->m_rect.left - 7;
    rc.top = panel->m_rect.top - 7;
    rc.right = panel->m_rect.right + 7;
    rc.bottom = panel->m_rect.bottom + 7;
    window->m_038 = 1;
    sub_10012240(window->m_surfaceB, window->m_surfaceA, &rc, 0, 0, 0);

    int centerY = panel->m_rect.top +
                  (panel->m_rect.bottom - panel->m_rect.top) / 2;
    for (int line = panel->m_topLine; line <= panel->m_topLine; ++line)
    {
        strncpy(Destination, panel->m_lines[line].start,
                panel->m_lines[line].count);
        Destination[panel->m_lines[line].count] = 0;
        int x = (int)((double)(panel->m_rect.left + panel->m_rect.right) *
                      flt_1001A19C);
        int y = centerY - panel->m_fontSize / 2;
        MenuDrawText(ArgList, panel->m_fontName, panel->m_fontSize,
                     window->m_surfaceB, x, y, 1, 1, panel->m_color,
                     Destination);
    }

    if (panel->m_blinkState)
    {
        int activeLine = panel->m_activeLine;
        int widthFull;
        int widthPrefix;
        strncpy(Destination, panel->m_lines[activeLine].start,
                panel->m_lines[activeLine].count);
        ArgList->MeasureText(panel->m_fontName, panel->m_fontSize, 1,
                             Destination, &widthFull, 0);
        int cursorIndex = panel->m_cursor -
            (int)(panel->m_lines[activeLine].start - panel->m_lines[0].start);
        Destination[cursorIndex] = 0;
        ArgList->MeasureText(panel->m_fontName, panel->m_fontSize, 1,
                             Destination, &widthPrefix, 0);
        int y = centerY - panel->m_fontSize / 2;
        int x = (int)((double)(widthPrefix - widthFull / 2) +
                      (double)(panel->m_rect.left + panel->m_rect.right) *
                          flt_1001A19C -
                      flt_1001F2DC * flt_1001A1C8);
        MenuDrawText(ArgList, panel->m_fontName, panel->m_fontSize,
                     window->m_surfaceB, x, y, 0, 1, panel->m_color,
                     asc_1001C8A8);
    }
}

// ref 0x1000C210
void __fastcall SaveGameFileNameNotify(MenuTextPanel * panel,
                                       SaveGameWindow * window)
{
    char Destination[256];
    window->m_038 = 1;
    int centerY = panel->m_rect.top +
                  (panel->m_rect.bottom - panel->m_rect.top) / 2;
    for (int line = panel->m_topLine; line <= panel->m_topLine; ++line)
    {
        strncpy(Destination, panel->m_lines[line].start,
                panel->m_lines[line].count);
        Destination[panel->m_lines[line].count] = 0;
        int x = (int)((double)(panel->m_rect.left + panel->m_rect.right) *
                      flt_1001A19C);
        int y = centerY - panel->m_fontSize / 2;
        MenuDrawText(ArgList, panel->m_fontName, panel->m_fontSize,
                     window->m_surfaceB, x, y, 1, 1, panel->m_color,
                     Destination);
    }

    if (panel->m_blinkState)
    {
        int activeLine = panel->m_activeLine;
        int widthFull;
        int widthPrefix;
        strncpy(Destination, panel->m_lines[activeLine].start,
                panel->m_lines[activeLine].count);
        ArgList->MeasureText(panel->m_fontName, panel->m_fontSize, 1,
                             Destination, &widthFull, 0);
        int cursorIndex = panel->m_cursor -
            (int)(panel->m_lines[activeLine].start - panel->m_lines[0].start);
        Destination[cursorIndex] = 0;
        ArgList->MeasureText(panel->m_fontName, panel->m_fontSize, 1,
                             Destination, &widthPrefix, 0);
        int y = centerY - panel->m_fontSize / 2;
        int x = (int)((double)(widthPrefix - widthFull / 2) +
                      (double)(panel->m_rect.left + panel->m_rect.right) *
                          flt_1001A19C -
                      flt_1001F2DC * flt_1001A1C8);
        MenuDrawText(ArgList, panel->m_fontName, panel->m_fontSize,
                     window->m_surfaceB, x, y, 0, 1, panel->m_color,
                     asc_1001C8AC);
    }
}

// ref 0x1000C3E0
void __fastcall SaveGameFileTextNotify(MenuTextPanel * panel,
                                       SaveGameWindow * window)
{
    char Destination[256];
    int lineHeight;
    window->m_038 = 1;
    int top = panel->m_rect.top;
    ArgList->MeasureText(panel->m_fontName, panel->m_fontSize, 1, aAbcd_3, 0,
                         &lineHeight);
    int topOffset = (int)((double)(panel->m_rect.bottom -
                                   panel->m_lineCount * lineHeight - top) *
                          flt_1001A19C);
    for (int line = panel->m_topLine;
         line < panel->m_topLine + panel->m_visibleLines; ++line)
    {
        if (line < panel->m_lineCount)
        {
            strncpy(Destination, panel->m_lines[line].start,
                    panel->m_lines[line].count);
            Destination[panel->m_lines[line].count] = 0;
            int x = (int)((double)(panel->m_rect.left + panel->m_rect.right) *
                          flt_1001A19C);
            int y = top + topOffset +
                    (line - panel->m_topLine) * lineHeight;
            MenuDrawText(ArgList, panel->m_fontName, panel->m_fontSize,
                         window->m_surfaceB, x, y, 1, 1, panel->m_color,
                         aS_6, Destination);
        }
    }
}

// ref 0x1000C520
void __fastcall SaveGameMessageNotify(int id, int button)
{
    if (button == 1)
    {
        if (id == 1)
        {
            dword_1001F790->SaveSelectedFile();
            dword_1001F790->m_03C = 1;
        }
        else if (id == 4)
        {
            dword_1001F790->DeleteSelectedFile();
            dword_1001F790->m_03C = 1;
        }
        else
        {
            dword_1001F790->m_03C = 1;
        }
    }
    else
    {
        dword_1001F790->m_03C = 1;
    }
}

