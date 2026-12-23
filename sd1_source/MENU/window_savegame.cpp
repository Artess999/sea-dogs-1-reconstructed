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
    m_ui2d = 0;
}

// ref 0x1000A750
SaveGameWindow::~SaveGameWindow()
{
    for (int i = 0; i < m_count; ++i)
    {
        if (m_files[i].icon >= 0)
            g_api2d->ReleaseSprite(m_files[i].icon);
    }
    Menu2D *d = m_ui2d;
    if (d)
    {
        d->~Menu2D();
        operator delete(d);
    }
}

// ref 0x1000A7B0 (slot 0)
void SaveGameWindow::Create()
{
    char Buffer[256];

    m_ui2d = new Menu2D(g_vapi, 0);
    m_backgroundSurface = LoadImageUncached(g_menuPath->GetKey(g_strSaveGame_12, g_strBackground_7), g_pathPrefix);
    m_offsetX = 0;
    m_offsetY = 0;
    m_ui2d->SetViewport(0, 0);

    m_screenRect = g_screenRect;
    m_screenSurface = CreateTrackedSurface(&m_screenRect);
    int screenshotSurface = CreateTrackedSurface(&m_screenRect);
    DrawImageRect(screenshotSurface, m_backgroundSurface, &g_screenRect, 0);
    g_api2d->ReleaseSprite(m_backgroundSurface);
    m_backgroundSurface = screenshotSurface;

    CreateLayoutButton(g_strSaveGame_13, g_strLbSave, m_backgroundSurface, 1, 0, 15, (int)SaveGameButtonNotify,
                       (int)this, &m_buttonSlots[1], m_ui2d);
    CreateLayoutButton(g_strSaveGame_14, g_strLbDelete_2, m_backgroundSurface, 4, 0, 15, (int)SaveGameButtonNotify,
                       (int)this, &m_buttonSlots[4], m_ui2d);
    CreateLayoutButton(g_strSaveGame_15, g_strLbExit_5, m_backgroundSurface, 0, 0, 15, (int)SaveGameButtonNotify,
                       (int)this, &m_buttonSlots[0], m_ui2d);
    CreateLayoutButton(g_strSaveGame_16, g_strLbScrollUp_3, m_backgroundSurface, 2, 0, 15, (int)SaveGameButtonNotify,
                       (int)this, &m_buttonSlots[2], m_ui2d);
    CreateLayoutButton(g_strSaveGame_17, g_strLbScrollDown_3, m_backgroundSurface, 3, 0, 15, (int)SaveGameButtonNotify,
                       (int)this, &m_buttonSlots[3], m_ui2d);

    m_editFiles = (MenuTextPanel *)CreateLayoutTextPanel(g_strSaveGame_18, g_strEditFiles_2, m_backgroundSurface, 2,
                                                         (int)SaveGameFilesNotify, (int)this, m_ui2d);
    m_editFileName = (MenuTextPanel *)CreateLayoutTextPanel(g_strSaveGame_19, g_strEditFileName_2, m_backgroundSurface,
                                                            2, (int)SaveGameFileNameNotify, (int)this, m_ui2d);
    m_editFileText = (MenuTextPanel *)CreateLayoutTextPanel(g_strSaveGame_20, g_strEditFileText_2, m_backgroundSurface,
                                                            2, (int)SaveGameFileTextNotify, (int)this, m_ui2d);
    m_editDesc = (MenuTextPanel *)CreateLayoutTextPanel(g_strSaveGame_21, g_strEditDesc_2, m_backgroundSurface, 2,
                                                        (int)SaveGameDescNotify, (int)this, m_ui2d);

    m_editDesc->SetScroll(1);
    m_editDesc->SetText(g_strSaveGame_22);

    m_scrollBox = (MenuEditBox *)CreateLayoutEditBox(g_strSaveGame_23, g_strScrollFiles_2, m_backgroundSurface, m_ui2d,
                                                     0, &m_scrollLayout, (int)SaveGameScrollNotify, (int)this);

    int i = 0;
    MENU_UI_SLOT *title = &m_titles[0];
    while (i < 0x40)
    {
        sprintf(Buffer, g_strTitleD_6, i);
        if (!ParseTextFormatSlot(g_strSaveGame_24, Buffer, m_backgroundSurface, title))
            break;
        ++i;
        ++title;
    }

    m_count = 0;
    LoadLayoutRect(g_strSaveGame_25, g_strRamka_4, -1, 0, 0, m_backgroundSurface, 0);

    g_menuPath->GetRect(g_strSaveGame_26, g_strIconsRect_2, &m_iconsRect, g_uiScaleX, g_uiScaleY);
    m_icon1 = LoadImageCached(g_menuPath->GetKey(g_strSaveGame_27, g_strIcon1_2), g_pathPrefix);
    m_icon2 = LoadImageCached(g_menuPath->GetKey(g_strSaveGame_28, g_strIcon2_2), g_pathPrefix);
    g_api2d->GetSpriteRect(m_icon1, &m_iconRect);
    m_iconRect.right += 10;
    m_columns = (m_iconsRect.right - m_iconsRect.left) / m_iconRect.right;
    m_rows = (m_iconsRect.bottom - m_iconsRect.top) / m_iconRect.bottom;
    g_menuPath->GetIntList(g_strSaveGame_29, g_strSavespriteRect_2, reinterpret_cast<int *>(&m_spriteRect.left));
    g_menuPath->GetIntList(g_strSaveGame_30, g_strFileNameRect_2, reinterpret_cast<int *>(&m_fileNameRect.left));
    g_menuPath->GetIntList(g_strSaveGame_31, g_strFileTextRect_2, reinterpret_cast<int *>(&m_fileTextRect.left));
    g_menuPath->GetIntList(g_strSaveGame_32, g_strScreenshotRect, reinterpret_cast<int *>(&m_screenshotRect.left));

    strcpy(m_deleteText, g_strSaveTDelete_2);
    g_menuPath->GetText(m_deleteText);
    strcpy(m_overNameText, g_strSaveTOverName);
    g_menuPath->GetText(m_overNameText);
    strcpy(m_overwriteText, g_strSaveTOverwrite);
    g_menuPath->GetText(m_overwriteText);
}

// ref 0x1000AC90
BOOL SaveGameWindow::RefreshFileList()
{
    char Buffer[256];
    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(g_strResourceSavesSav_2, &findData);

    for (int i = 0; i < 256; ++i)
    {
        if (i < m_count)
            g_api2d->ReleaseSprite(m_files[i].icon);
        m_files[i].icon = -1;
    }
    memset(m_files, 0, sizeof(m_files));
    m_count = 0;

    if (hFind != (HANDLE)-1)
    {
        do
        {
            strncpy(m_files[m_count].name, findData.cFileName, strlen(findData.cFileName) - 4);
            sprintf(Buffer, g_strSavesSTga_2, m_files[m_count].name);
            m_files[m_count].icon = LoadImageUncached(Buffer, g_savePreviewPrefix);
            sprintf(Buffer, g_strResourceSavesSTxt_3, m_files[m_count].name);
            FILE *file = fopen(Buffer, g_strReadBinaryMode);
            if (file)
            {
                fread(m_files[m_count].description, 1, 0x100, file);
                fclose(file);
            }
            ++m_count;
        } while (FindNextFileA(hFind, &findData) && m_count < 256);
    }

    for (int entryIndex = 0; entryIndex < m_count; ++entryIndex)
    {
        for (int nextIndex = entryIndex + 1; nextIndex < m_count; ++nextIndex)
        {
            if (CompareFileTime(&m_files[entryIndex].lastWrite, &m_files[nextIndex].lastWrite) > 0)
            {
                MENU_SAVE_FILE_RECORD temporary = m_files[entryIndex];
                m_files[entryIndex] = m_files[nextIndex];
                m_files[nextIndex] = temporary;
            }
        }
    }

    if (strlen(reinterpret_cast<MENU_SAVEGAME_GAMEINFO *>(g_gameObject)->islandName) != 0)
    {
        int island = g_menuWorld->FindIsland(reinterpret_cast<MENU_SAVEGAME_GAMEINFO *>(g_gameObject)->islandName);
        if (island >= 0)
            strcpy(m_files[m_count].description, g_menuWorld->m_islands[island].className);
    }
    else
    {
        strcpy(m_files[m_count].description, g_strOpenSea);
    }

    sprintf(m_files[m_count].name, g_strFormatSaveTitle, m_files[m_count].description,
            reinterpret_cast<MENU_SAVEGAME_GAMEINFO *>(g_gameObject)->year,
            g_monthNames[reinterpret_cast<MENU_SAVEGAME_GAMEINFO *>(g_gameObject)->month]);
    sprintf(Buffer, g_strFormatSaveDate, reinterpret_cast<MENU_SAVEGAME_GAMEINFO *>(g_gameObject)->year,
            g_monthNames[reinterpret_cast<MENU_SAVEGAME_GAMEINFO *>(g_gameObject)->month]);
    strcat(m_files[m_count].description, Buffer);

    int shot = (int)VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 3017, 5, 0, 0);
    if (shot >= 0)
    {
        m_screenshotSurface = CreateTrackedSurface(&m_screenshotRect);
        DrawImageRect(m_screenshotSurface, shot, &m_screenshotRect, 0);
        m_files[m_count].icon = m_screenshotSurface;
    }

    m_selected = m_count;
    ++m_count;
    m_scrollBox->SetScrollRange(m_count / m_columns, 0, m_count / m_columns + 1);
    m_scrollBox->SetPageSize(m_rows);
    m_scrollBox->SetScrollPos(m_count / m_columns);
    return (BOOL)FindClose(hFind);
}

// ref 0x1000B0B0 (slot 1)
void SaveGameWindow::Show()
{
    if (!m_created)
    {
        Create();
        m_created = 1;
    }
    DrawImageAt(m_screenSurface, m_backgroundSurface, 0, 0, 0);
    m_ui2d->SetModal(0);
    m_ui2d->Reset();
    RefreshFileList();
    m_refresh = 1;
}

// ref 0x1000B100 (slot 4)
int SaveGameWindow::Update()
{
    if (m_refresh)
    {
        m_scrollBox->SetScrollRange(m_scrollBox->m_scrollPos, 0, m_count / m_columns + 1);
        m_scrollBox->SetPageSize(m_rows);
        DrawImageAt(m_screenSurface, m_backgroundSurface, 0, 0, 0);
        m_ui2d->Reset();
        RenderFileList();
        m_refresh = 0;
        m_redraw = 1;
        m_ui2d->SelectWidget(m_editDesc);
    }
    if (m_redraw)
        DrawSurfaceAt(m_screenSurface, m_offsetX, m_offsetY, 0);
    m_redraw = 0;
    return 1;
}

// ref 0x1000B1B0 (slot 5)
int SaveGameWindow::MouseMove(int delta)
{
    POINT point;
    GetMenuCursorPos(&point);
    ((MenuButton *)m_buttonSlots[4].m_widget)->SetEnabledState(m_selected != m_count - 1);
    ((MenuButton *)m_buttonSlots[2].m_widget)->SetEnabledState(m_scrollBox->m_scrollPos > 0);
    ((MenuButton *)m_buttonSlots[3].m_widget)->SetEnabledState(m_scrollBox->m_scrollPos <= m_scrollBox->m_scrollMax);
    m_ui2d->ProcessEvent(&point, 275, delta, 0);
    return 1;
}

// ref 0x1000B250
BOOL SaveGameWindow::DeleteSelectedFile()
{
    char FileName[256];
    int selected = m_selected;
    if (selected != m_count - 1 && selected >= 0 && m_ui2d->m_widgets[m_ui2d->m_active] != m_editDesc)
    {
        sprintf(FileName, g_strResourceSavesSSav_2, m_files[selected].name);
        if (DeleteFileA(FileName))
            m_refresh = 1;
        sprintf(FileName, g_strResourceSavesSTga_2, m_files[selected].name);
        if (DeleteFileA(FileName))
            m_refresh = 1;
        sprintf(FileName, g_strResourceSavesSTxt_4, m_files[selected].name);
        if (DeleteFileA(FileName))
            m_refresh = 1;
    }
    return RefreshFileList();
}

// ref 0x1000B350 (slot 6)
int SaveGameWindow::Input(int msg, int wParam, int lParam)
{
    POINT point;
    char Buffer[256];
    GetMenuCursorPos(&point);

    bool repaint = false;
    switch (msg)
    {
        case 0x100:
        {
            switch (wParam)
            {
                case 13:
                    if (m_ui2d->m_active >= 0 && m_ui2d->m_widgets[m_ui2d->m_active] == m_editDesc)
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
                            sprintf(Buffer, m_overwriteText, m_files[m_selected].name);
                            g_messageBoxWindow->OpenDialog(m_screenSurface, Buffer, 1, 3, (int)SaveGameMessageNotify);
                        }
                        else
                        {
                            SaveSelectedFile();
                        }
                    }
                    else
                    {
                        m_ui2d->SelectWidget(m_editDesc);
                    }
                    break;

                case 27:
                    RequestScreenSwitch(0);
                    break;

                case 37:
                    if (m_ui2d->m_widgets[m_ui2d->m_active] != m_editDesc && m_selected > 0)
                    {
                        --m_selected;
                        if (m_selected / m_columns < m_scrollBox->m_scrollPos)
                            m_scrollBox->SetScrollPos(m_scrollBox->m_scrollPos - 1);
                        repaint = true;
                    }
                    break;

                case 38:
                    if (m_ui2d->m_widgets[m_ui2d->m_active] != m_editDesc)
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
                    if (m_ui2d->m_widgets[m_ui2d->m_active] != m_editDesc && m_selected < m_count - 1)
                    {
                        ++m_selected;
                        if (m_selected / m_columns >= m_scrollBox->m_scrollPos + m_scrollBox->m_pageSize)
                            m_scrollBox->SetScrollPos(m_scrollBox->m_scrollPos + 1);
                        repaint = true;
                    }
                    break;

                case 40:
                    if (m_ui2d->m_widgets[m_ui2d->m_active] != m_editDesc)
                    {
                        if (m_selected >= m_count - m_columns)
                            m_selected = m_count - 1;
                        else
                            m_selected += m_columns;
                        if (m_selected / m_columns >= m_scrollBox->m_scrollPos + m_scrollBox->m_pageSize)
                            m_scrollBox->SetScrollPos(m_scrollBox->m_scrollPos + 1);
                        repaint = true;
                    }
                    break;

                case 46:
                {
                    sprintf(Buffer, m_deleteText, m_files[m_selected].name);
                    if (m_ui2d->m_active < 0 || m_ui2d->m_widgets[m_ui2d->m_active] != m_editDesc)
                    {
                        g_messageBoxWindow->OpenDialog(m_screenSurface, Buffer, 4, 3, (int)SaveGameMessageNotify);
                    }
                    break;
                }

                default:
                    break;
            }
        }
        break;
        case 0x202:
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
                        int y = m_iconsRect.top + (row - m_scrollBox->m_scrollPos) * cellHeight;
                        int x = m_iconsRect.left + col * cellWidth;
                        if (point.x < x || point.x > x + cellWidth || point.y < y || point.y > y + cellHeight)
                            continue;

                        m_ui2d->SelectWidget(0);
                        g_soundApi->PlaySoundByName(g_strClick_4, 0, 0);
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
                                sprintf(Buffer, m_overwriteText, m_files[m_selected].name);
                                g_messageBoxWindow->OpenDialog(m_screenSurface, Buffer, 1, 3,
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
        break;
        case 0x20A:
        {
            int steps = (int)(ShortToFloat(HIWORD(wParam)) * g_wheelStepScale);
            int count = abs(steps);
            for (int done = 0; done < count; ++done)
            {
                if (steps > 0)
                {
                    if (m_ui2d->m_widgets[m_ui2d->m_active] == m_editDesc)
                        break;
                    if (m_selected <= 0)
                        break;
                    --m_selected;
                    if (m_selected / m_columns < m_scrollBox->m_scrollPos)
                        m_scrollBox->SetScrollPos(m_scrollBox->m_scrollPos - 1);
                }
                else
                {
                    if (m_ui2d->m_widgets[m_ui2d->m_active] == m_editDesc)
                        break;
                    if (m_selected >= m_count - 1)
                        break;
                    ++m_selected;
                    if (m_selected / m_columns >= m_scrollBox->m_scrollPos + m_scrollBox->m_pageSize)
                        m_scrollBox->SetScrollPos(m_scrollBox->m_scrollPos + 1);
                }
            }
            repaint = true;
        }
        break;
        default:
            break;
    }

    if (repaint)
        RenderFileList();
    m_ui2d->ProcessEvent(&point, msg, wParam, lParam);
    return 1;
}

// ref 0x1000B950
void SaveGameWindow::RenderFileList()
{
    DrawImageClippedToSurface(m_screenSurface, m_backgroundSurface, &m_iconsRect, 0, 0, 0);
    int measuredWidth;
    int measuredHeight;
    g_menuFont->MeasureText(m_editFiles->m_fontName, m_editFiles->m_fontSize, 1, g_strWicked_2, &measuredWidth,
                            &measuredHeight);

    int firstRow = m_scrollBox->m_scrollPos;
    int endRow = firstRow + m_rows;
    if (firstRow >= endRow)
    {
        m_redraw = 1;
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
            int y = m_iconsRect.top + (row - m_scrollBox->m_scrollPos) * cellHeight;
            int x = m_iconsRect.left + col * cellWidth;

            MENU_SAVE_FILE_RECORD *entry = &m_files[index];
            if (entry->icon >= 0)
            {
                RECT rc = m_spriteRect;
                OffsetRect(&rc, x, y);
                DrawImageRect(m_screenSurface, entry->icon, &rc, 0);
            }
            DrawImageAt(m_screenSurface, index == m_selected ? m_icon1 : m_icon2, x, y, 1);

            RECT nameRect = m_fileNameRect;
            OffsetRect(&nameRect, x, y);
            dword oldFileNameColor = m_editFileName->m_color;
            dword oldFileTextColor = m_editFileText->m_color;
            m_editFileText->m_color = 0xDCDCDC;
            if (index == m_selected)
            {
                m_editFileText->m_color = 0xFFFF;
                DrawImageClippedToSurface(m_screenSurface, m_backgroundSurface, &m_editDesc->m_rect, 0, 0, 0);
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
    m_redraw = 1;
}

// ref 0x1000BC40
void __fastcall SaveGameScrollNotify(MenuEditBox *box, SaveGameWindow *window)
{
    window->m_redraw = 1;
}

// ref 0x1000BC50
void __fastcall SaveGameButtonNotify(MenuButton *button, SaveGameWindow *window)
{
    BOOL clicked = button->m_clickCode == 1;
    int state = button->m_state;
    int action = button->m_id;
    button->m_clickCode = 0;

    DrawImageClippedToSurface(window->m_screenSurface, window->m_backgroundSurface, &button->m_rect, 0, 0, 0);
    DrawImageAt(window->m_screenSurface, window->m_buttonSlots[action].m_surfaces[state], button->m_rect.left,
                button->m_rect.top, 1);

    if (clicked)
    {
        switch (action)
        {
            case 0:
                RequestScreenSwitch(0);
                window->m_redraw = 1;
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
                        if (_strcmpi(window->m_files[i].name, window->m_editDesc->m_text) == 0)
                        {
                            overwrite = true;
                            break;
                        }
                    }
                    if (overwrite)
                    {
                        sprintf(Buffer, window->m_overNameText, window->m_files[selected].name);
                    }
                    else
                    {
                        window->SaveSelectedFile();
                        window->m_redraw = 1;
                        return;
                    }
                }
                else
                {
                    sprintf(Buffer, window->m_overwriteText, window->m_files[selected].name);
                }
                g_messageBoxWindow->OpenDialog(window->m_screenSurface, Buffer, 1, 3, (int)SaveGameMessageNotify);
                window->m_redraw = 1;
                return;
            }

            case 2:
                window->m_scrollBox->SetScrollPos(window->m_scrollBox->m_scrollPos - 1);
                window->RenderFileList();
                window->m_redraw = 1;
                return;

            case 3:
                window->m_scrollBox->SetScrollPos(window->m_scrollBox->m_scrollPos + 1);
                window->RenderFileList();
                window->m_redraw = 1;
                return;

            case 4:
            {
                char Buffer[256];
                sprintf(Buffer, window->m_deleteText, window->m_files[window->m_selected].name);
                g_messageBoxWindow->OpenDialog(window->m_screenSurface, Buffer, 4, 3, (int)SaveGameMessageNotify);
                break;
            }

            default:
                break;
        }
    }
    window->m_redraw = 1;
}

// ref 0x1000BE70
int SaveGameWindow::SaveSelectedFile()
{
    char Buffer[256];

    sprintf(Buffer, g_strResourceSavesSTxt_5, m_editDesc->m_text);
    FILE *file = fopen(Buffer, g_strWB);
    if (file)
    {
        fwrite(m_files[m_count - 1].description, strlen(m_files[m_count - 1].description), 1, file);
        fclose(file);
    }

    sprintf(Buffer, g_strFormatSaveExt, m_editDesc->m_text);
    VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 3016, 5, 0, g_strS, strlen(Buffer) + 1, Buffer);

    sprintf(Buffer, g_strResourceSavesSTga_3, m_editDesc->m_text);
    SaveSurfaceAsTga(m_screenshotSurface, Buffer);
    m_refresh = 1;
    return RequestScreenSwitch(0);
}

// ref 0x1000BF70
void __fastcall SaveGameFilesNotify(MenuTextPanel *panel, SaveGameWindow *window)
{
    if (panel->m_clickCode == 100)
    {
        int row = window->m_scrollBox->m_scrollPos + panel->m_clickLine;
        if (row < window->m_count && row >= 0 && panel->m_clickLine < window->m_scrollBox->m_pageSize
            && window->m_selected != row)
        {
            g_soundApi->PlaySoundByName(g_strClick_5, 0, 0);
            window->m_selected = row;
            window->RenderFileList();
            window->m_editDesc->SetText(window->m_files[row].name);
        }
    }
}

// ref 0x1000BFF0
void __fastcall SaveGameDescNotify(MenuTextPanel *panel, SaveGameWindow *window)
{
    char Destination[256];
    RECT rc;
    rc.left = panel->m_rect.left - 7;
    rc.top = panel->m_rect.top - 7;
    rc.right = panel->m_rect.right + 7;
    rc.bottom = panel->m_rect.bottom + 7;
    window->m_redraw = 1;
    DrawImageClippedToSurface(window->m_screenSurface, window->m_backgroundSurface, &rc, 0, 0, 0);

    int centerY = panel->m_rect.top + (panel->m_rect.bottom - panel->m_rect.top) / 2;
    for (int line = panel->m_topLine; line <= panel->m_topLine; ++line)
    {
        strncpy(Destination, panel->m_lines[line].start, panel->m_lines[line].count);
        Destination[panel->m_lines[line].count] = 0;
        int x = (int)((double)(panel->m_rect.left + panel->m_rect.right) * g_half);
        int y = centerY - panel->m_fontSize / 2;
        MenuDrawText(g_menuFont, panel->m_fontName, panel->m_fontSize, window->m_screenSurface, x, y, 1, 1,
                     panel->m_color, Destination);
    }

    if (panel->m_blinkState)
    {
        int activeLine = panel->m_activeLine;
        int widthFull;
        int widthPrefix;
        strncpy(Destination, panel->m_lines[activeLine].start, panel->m_lines[activeLine].count);
        g_menuFont->MeasureText(panel->m_fontName, panel->m_fontSize, 1, Destination, &widthFull, 0);
        int cursorIndex = panel->m_cursor - (int)(panel->m_lines[activeLine].start - panel->m_lines[0].start);
        Destination[cursorIndex] = 0;
        g_menuFont->MeasureText(panel->m_fontName, panel->m_fontSize, 1, Destination, &widthPrefix, 0);
        int y = centerY - panel->m_fontSize / 2;
        int x = (int)((double)(widthPrefix - widthFull / 2)
                      + (double)(panel->m_rect.left + panel->m_rect.right) * g_half - g_cursorBlinkOffset * g_uiScaleX);
        MenuDrawText(g_menuFont, panel->m_fontName, panel->m_fontSize, window->m_screenSurface, x, y, 0, 1,
                     panel->m_color, g_strSaveDescCursor);
    }
}

// ref 0x1000C210
void __fastcall SaveGameFileNameNotify(MenuTextPanel *panel, SaveGameWindow *window)
{
    char Destination[256];
    window->m_redraw = 1;
    int centerY = panel->m_rect.top + (panel->m_rect.bottom - panel->m_rect.top) / 2;
    for (int line = panel->m_topLine; line <= panel->m_topLine; ++line)
    {
        strncpy(Destination, panel->m_lines[line].start, panel->m_lines[line].count);
        Destination[panel->m_lines[line].count] = 0;
        int x = (int)((double)(panel->m_rect.left + panel->m_rect.right) * g_half);
        int y = centerY - panel->m_fontSize / 2;
        MenuDrawText(g_menuFont, panel->m_fontName, panel->m_fontSize, window->m_screenSurface, x, y, 1, 1,
                     panel->m_color, Destination);
    }

    if (panel->m_blinkState)
    {
        int widthFull;
        int widthPrefix;
        strncpy(Destination, panel->m_lines[panel->m_activeLine].start, panel->m_lines[panel->m_activeLine].count);
        g_menuFont->MeasureText(panel->m_fontName, panel->m_fontSize, 1, Destination, &widthFull, 0);
        Destination[panel->m_cursor - (int)panel->m_lines[panel->m_activeLine].start + (int)panel->m_lines[0].start] =
            0;
        g_menuFont->MeasureText(panel->m_fontName, panel->m_fontSize, 1, Destination, &widthPrefix, 0);
        int y = centerY - panel->m_fontSize / 2;
        int x = (int)((double)(widthPrefix - widthFull / 2)
                      + (double)(panel->m_rect.left + panel->m_rect.right) * g_half - g_cursorBlinkOffset * g_uiScaleX);
        MenuDrawText(g_menuFont, panel->m_fontName, panel->m_fontSize, window->m_screenSurface, x, y, 0, 1,
                     panel->m_color, g_strSaveFileNameCursor);
    }
}

// ref 0x1000C3E0
void __fastcall SaveGameFileTextNotify(MenuTextPanel *panel, SaveGameWindow *window)
{
    char Destination[256];
    int lineHeight;
    window->m_redraw = 1;
    int top = panel->m_rect.top;
    g_menuFont->MeasureText(panel->m_fontName, panel->m_fontSize, 1, g_strAbcd_6, 0, &lineHeight);
    int topOffset = (int)((panel->m_rect.bottom - panel->m_lineCount * lineHeight - panel->m_rect.top) * g_half);
    for (int line = panel->m_topLine; line < panel->m_topLine + panel->m_visibleLines; ++line)
    {
        if (line < panel->m_lineCount)
        {
            strncpy(Destination, panel->m_lines[line].start, panel->m_lines[line].count);
            Destination[panel->m_lines[line].count] = 0;
            int x = (int)((double)(panel->m_rect.left + panel->m_rect.right) * g_half);
            int y = top + topOffset + (line - panel->m_topLine) * lineHeight;
            MenuDrawText(g_menuFont, panel->m_fontName, panel->m_fontSize, window->m_screenSurface, x, y, 1, 1,
                         panel->m_color, g_strFormatStr_10, Destination);
        }
    }
}

// ref 0x1000C520
void __fastcall SaveGameMessageNotify(int id, int button)
{
    switch (button)
    {
        case 1:
            switch (id)
            {
                case 1:
                    g_saveGameWindow->SaveSelectedFile();
                    break;
                case 4:
                    g_saveGameWindow->DeleteSelectedFile();
                    break;
                default:
                    break;
            }
            break;
        default:
            break;
    }
    g_saveGameWindow->m_refresh = 1;
}
