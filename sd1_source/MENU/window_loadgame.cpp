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
    m_ui2d = 0;
}

// ref 0x10003530
LoadGameWindow::~LoadGameWindow()
{
    Menu2D *d = m_ui2d;
    if (d)
    {
        d->~Menu2D();
        operator delete(d);
    }
}

// ref 0x10003560 (slot 0)
int LoadGameWindow::Create()
{
    m_ui2d = new Menu2D(g_vapi, 0);
    m_backgroundSurface = LoadImageUncached(g_menuPath->GetKey(g_strLoadGame, g_strBackground_3), g_pathPrefix);
    m_offsetX = 0;
    m_offsetY = 0;
    m_ui2d->SetViewport(0, 0);

    m_screenRect = g_screenRect;
    m_screenSurface = CreateTrackedSurface(&m_screenRect);
    int backgroundSurface = CreateTrackedSurface(&m_screenRect);
    DrawImageRect(backgroundSurface, m_backgroundSurface, &g_screenRect, 0);
    g_api2d->ReleaseSprite(m_backgroundSurface);
    m_backgroundSurface = backgroundSurface;

    CreateLayoutButton(g_strLoadGame_2, g_strLbLoad, m_backgroundSurface, 1, 0, 15, (int)LoadGameButtonNotify,
                       (int)this, &m_buttonSlots[1], m_ui2d);
    CreateLayoutButton(g_strLoadGame_3, g_strLbDelete, m_backgroundSurface, 4, 0, 15, (int)LoadGameButtonNotify,
                       (int)this, &m_buttonSlots[4], m_ui2d);
    CreateLayoutButton(g_strLoadGame_4, g_strLbExit_2, m_backgroundSurface, 0, 0, 15, (int)LoadGameButtonNotify,
                       (int)this, &m_buttonSlots[0], m_ui2d);
    CreateLayoutButton(g_strSaveGame, g_strLbScrollUp_2, m_backgroundSurface, 2, 0, 15, (int)LoadGameButtonNotify,
                       (int)this, &m_buttonSlots[2], m_ui2d);
    CreateLayoutButton(g_strSaveGame_2, g_strLbScrollDown_2, m_backgroundSurface, 3, 0, 15, (int)LoadGameButtonNotify,
                       (int)this, &m_buttonSlots[3], m_ui2d);

    m_editFiles = (MenuTextPanel *)CreateLayoutTextPanel(g_strLoadGame_5, g_strEditFiles, m_backgroundSurface, 1,
                                                         (int)LoadGameEditFilesNotify, (int)this, m_ui2d);
    m_editFileName = (MenuTextPanel *)CreateLayoutTextPanel(g_strSaveGame_3, g_strEditFileName, m_backgroundSurface, 2,
                                                            (int)LoadGameEditFileNameNotify, (int)this, m_ui2d);
    m_editFileText = (MenuTextPanel *)CreateLayoutTextPanel(g_strSaveGame_4, g_strEditFileText, m_backgroundSurface, 3,
                                                            (int)LoadGameEditTextNotify, (int)this, m_ui2d);
    m_editDesc = (MenuTextPanel *)CreateLayoutTextPanel(g_strSaveGame_5, g_strEditDesc, m_backgroundSurface, 4,
                                                        (int)LoadGameEditTextNotify, (int)this, m_ui2d);

    m_scrollBox = (MenuEditBox *)CreateLayoutEditBox(g_strLoadGame_6, g_strScrollFiles, m_backgroundSurface, m_ui2d, 0,
                                                     &m_scrollLayout, (int)MenuEmptyCallback, (int)this);

    char Buffer[256];
    int i = 0;
    MENU_UI_SLOT *title = &m_titles[0];
    do
    {
        sprintf(Buffer, g_strTitleD_3, i);
        if (!ParseTextFormatSlot(g_strLoadGame_7, Buffer, m_backgroundSurface, title))
            break;
        ++i;
        ++title;
    } while (i < 0x40);

    m_count = 0;
    LoadLayoutRect(g_strLoadGame_8, g_strRamka, -1, 0, 0, m_backgroundSurface, 0);

    g_menuPath->GetRect(g_strSaveGame_6, g_strIconsRect, &m_iconsRect, g_uiScaleX, g_uiScaleY);
    m_icon1 = LoadImageCached(g_menuPath->GetKey(g_strSaveGame_7, g_strIcon1), g_pathPrefix);
    m_icon2 = LoadImageCached(g_menuPath->GetKey(g_strSaveGame_8, g_strIcon2), g_pathPrefix);
    g_api2d->GetSpriteRect(m_icon1, &m_iconRect);
    m_iconRect.right += 10;
    m_columns = (m_iconsRect.right - m_iconsRect.left) / m_iconRect.right;
    m_rows = (m_iconsRect.bottom - m_iconsRect.top) / m_iconRect.bottom;
    g_menuPath->GetIntList(g_strSaveGame_9, g_strSavespriteRect, (int *)&m_spriteRect);
    g_menuPath->GetIntList(g_strSaveGame_10, g_strFileNameRect, (int *)&m_fileNameRect);
    g_menuPath->GetIntList(g_strSaveGame_11, g_strFileTextRect, (int *)&m_fileTextRect);

    strcpy(m_deleteFormat, g_strSaveTDelete);
    g_menuPath->GetText(m_deleteFormat);
    return 0;
}

// ref 0x100039A0
int LoadGameWindow::RefreshFiles()
{
    for (int i = 0; i < 256; ++i)
    {
        if (i < m_count)
            g_api2d->ReleaseSprite(m_saveFiles[i].surface);
        m_saveFiles[i].surface = (dword)-1;
    }

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(g_strResourceSavesSav, &findData);
    memset(m_saveFiles, 0, sizeof(m_saveFiles));
    m_count = 0;
    if (hFind == (HANDLE)-1)
        return 0;

    do
    {
        MENU_SAVE_ENTRY *entry = &m_saveFiles[m_count];
        entry->lastWrite.dwLowDateTime = findData.ftLastWriteTime.dwLowDateTime;
        entry->lastWrite.dwHighDateTime = findData.ftLastWriteTime.dwHighDateTime;
        strncpy(entry->name, findData.cFileName, strlen(findData.cFileName) - 4);

        char Buffer[256];
        sprintf(Buffer, g_strSavesSTga, entry->name);
        entry->surface = (dword)LoadImageUncached(Buffer, g_loadPreviewPrefix);
        sprintf(Buffer, g_strResourceSavesSTxt, entry->name);
        FILE *file = fopen(Buffer, g_strRb);
        if (file)
        {
            fread(entry->description, 1, 0x100, file);
            fclose(file);
        }
        ++m_count;
    } while (FindNextFileA(hFind, &findData) && m_count < 256);

    int count = m_count;
    if (count > 0)
    {
        for (int i = 0; i < count - 1; ++i)
        {
            for (int j = i + 1; j < count; ++j)
            {
                if (CompareFileTime(&m_saveFiles[i].lastWrite, &m_saveFiles[j].lastWrite) > 0)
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
    if (m_ui2d->m_widgets[m_ui2d->m_active] == m_editDesc)
        return m_selected;

    char Buffer[256];
    sprintf(Buffer, g_strResourceSavesSSav, m_saveFiles[m_selected].name);
    int result = DeleteFileA(Buffer);
    if (result)
        m_refresh = 1;
    sprintf(Buffer, g_strResourceSavesSTga, m_saveFiles[m_selected].name);
    result = DeleteFileA(Buffer);
    if (result)
        m_refresh = 1;
    sprintf(Buffer, g_strResourceSavesSTxt_2, m_saveFiles[m_selected].name);
    result = DeleteFileA(Buffer);
    if (result)
        m_refresh = 1;
    return result;
}

// ref 0x10003C40 (slot 1)
void LoadGameWindow::Show()
{
    if (!m_created)
    {
        Create();
        m_created = 1;
    }
    DrawImageAt(m_screenSurface, m_backgroundSurface, 0, 0, 0);
    m_ui2d->SetModal(0);
    m_ui2d->Reset();
    m_selected = 0;
    m_refresh = 1;
}

// ref 0x10003C90 (slot 4)
int LoadGameWindow::Update()
{
    if (m_refresh)
    {
        m_scrollBox->SetPageSize(m_rows);
        RefreshFiles();
        m_scrollBox->SetScrollRange(m_scrollBox->m_scrollPos, 0, (m_count + m_columns - 1) / m_columns);
        DrawImageAt(m_screenSurface, m_backgroundSurface, 0, 0, 0);
        m_ui2d->Reset();
        RenderFiles();
        m_refresh = 0;
        m_redraw = 1;
    }
    if (m_redraw)
        DrawSurfaceAt(m_screenSurface, m_offsetX, m_offsetY, 0);
    m_redraw = 0;
    return 1;
}

// ref 0x10003D40 (slot 5)
int LoadGameWindow::MouseMove(int delta)
{
    POINT point;
    GetMenuCursorPos(&point);
    ((MenuButton *)m_buttonSlots[4].m_widget)->SetEnabledState(m_count > 0);
    ((MenuButton *)m_buttonSlots[1].m_widget)->SetEnabledState(m_count > 0);
    ((MenuButton *)m_buttonSlots[2].m_widget)->SetEnabledState(m_scrollBox->m_scrollPos > 0);
    ((MenuButton *)m_buttonSlots[3].m_widget)
        ->SetEnabledState(m_scrollBox->m_scrollPos < m_scrollBox->m_scrollMax - m_scrollBox->m_pageSize);
    m_ui2d->ProcessEvent(&point, 275, delta, 0);
    return 1;
}

// ref 0x10003EF0 (slot 6)
// The byte/word table at 0x100043AC is the compiler-emitted switch jump
// table for the key codes below (data, not a function).
int LoadGameWindow::Input(int msg, int wParam, int lParam)
{
    POINT point;
    char Buffer[256];
    char Source[256];

    GetMenuCursorPos(&point);

    switch (msg)
    {
        case 256:
        {
            switch (wParam)
            {
                case 13:
                    sprintf(Buffer, m_saveFiles[m_selected].name);
                    memcpy(Buffer + strlen(Buffer), g_strSaveExtension, 5);
                    VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 3015, 5, 0, g_strSaveRequestTag,
                                                         strlen(Buffer) + 1, Buffer);
                    m_refresh = 1;
                    RequestScreenSwitch(0);
                    break;

                case 27:
                    RequestScreenSwitch(0);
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
                    if (m_selected / m_columns >= m_scrollBox->m_scrollPos + m_scrollBox->m_pageSize)
                        m_scrollBox->SetScrollPos(m_scrollBox->m_scrollPos + 1);
                    RenderFiles();
                    break;

                case 40:
                    if (m_selected >= m_count - m_columns)
                        m_selected = m_count - 1;
                    else
                        m_selected += m_columns;
                    if (m_selected / m_columns >= m_scrollBox->m_scrollPos + m_scrollBox->m_pageSize)
                        m_scrollBox->SetScrollPos(m_scrollBox->m_scrollPos + 1);
                    RenderFiles();
                    break;

                case 46:
                    sprintf(Source, m_deleteFormat, m_saveFiles[m_selected].name);
                    g_messageBoxWindow->OpenDialog(m_screenSurface, Source, 4, 3, (int)LoadGameDeleteConfirm);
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
                        int y = m_iconsRect.top + (row - m_scrollBox->m_scrollPos) * cellHeight;
                        int x = m_iconsRect.left + col * cellWidth;
                        if (point.x < x || point.x > x + cellWidth || point.y < y || point.y > y + cellHeight)
                            continue;

                        g_soundApi->PlaySoundByName(g_strClick, 0, 0);
                        DWORD elapsed = GetTickCount() - m_lastClickTick;
                        m_lastClickTick = GetTickCount();
                        if (m_selected == index && elapsed <= 0x190)
                        {
                            sprintf(Buffer, m_saveFiles[m_selected].name);
                            memcpy(Buffer + strlen(Buffer), g_strSaveExtension, 5);
                            VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 3015, 5, 0, g_strSaveRequestTag,
                                                                 strlen(Buffer) + 1, Buffer);
                            m_refresh = 1;
                            RequestScreenSwitch(0);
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
            int steps = (int)(ShortToFloat(HIWORD(wParam)) * g_wheelStepScale);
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
                        if (m_selected / m_columns >= m_scrollBox->m_scrollPos + m_scrollBox->m_pageSize)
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

    m_ui2d->ProcessEvent(&point, msg, wParam, lParam);
    return 1;
}

// ref 0x100043D0
// 0x100043AC (above) is switch-table data, not a function body.
void LoadGameWindow::RenderFiles()
{
    DrawImageClippedToSurface(m_screenSurface, m_backgroundSurface, &m_iconsRect, 0, 0, 0);
    int measuredWidth;
    int measuredHeight;
    g_menuFont->MeasureText(m_editFiles->m_fontName, m_editFiles->m_fontSize, 1, g_strWicked, &measuredWidth,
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

            MENU_SAVE_ENTRY *entry = &m_saveFiles[index];
            if ((int)entry->surface >= 0)
            {
                RECT rc = m_spriteRect;
                OffsetRect(&rc, x, y);
                DrawImageRect(m_screenSurface, (int)entry->surface, &rc, 0);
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

// ref 0x100046C0
int __fastcall LoadGameButtonNotify(MenuButton *button, LoadGameWindow *window)
{
    char Buffer[256];
    char Source[256];

    BOOL clicked = button->m_clickCode == 1;
    int state = button->m_state;
    button->m_clickCode = 0;

    DrawImageClippedToSurface(window->m_screenSurface, window->m_backgroundSurface, &button->m_rect, 0, 0, 0);
    DrawImageAt(window->m_screenSurface, window->m_buttonSlots[button->m_id].m_surfaces[state], button->m_rect.left,
                button->m_rect.top, 1);

    int result;
    if (clicked)
    {
        switch (button->m_id)
        {
            case 2:
                window->m_scrollBox->SetScrollPos(window->m_scrollBox->m_scrollPos - 1);
                window->RenderFiles();
                break;
            case 3:
                window->m_scrollBox->SetScrollPos(window->m_scrollBox->m_scrollPos + 1);
                window->RenderFiles();
                break;
            case 1:
                sprintf(Buffer, window->m_saveFiles[window->m_selected].name);
                memcpy(Buffer + strlen(Buffer), g_strSaveExtension, 5);
                VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 3015, 5, 0, g_strSaveRequestTag,
                                                     strlen(Buffer) + 1, Buffer);
                window->m_refresh = 1;
                result = RequestScreenSwitch(0);
                break;
            case 0:
                result = RequestScreenSwitch(0);
                break;
            case 4:
                sprintf(Source, window->m_deleteFormat, window->m_saveFiles[window->m_selected].name);
                result =
                    g_messageBoxWindow->OpenDialog(window->m_screenSurface, Source, 4, 3, (int)LoadGameDeleteConfirm);
                break;
            default:
                break;
        }
    }
    window->m_redraw = 1;
    return result;
}

// ref 0x100048A0
int __fastcall LoadGameEditFilesNotify(MenuTextPanel *panel, LoadGameWindow *window)
{
    int result = panel->m_clickCode;
    if (result == 100)
    {
        result = panel->m_clickLine;
        int scrollPos = window->m_scrollBox->m_scrollPos;
        int index = scrollPos + result;
        if (index < window->m_count && index >= 0 && panel->m_clickLine < window->m_scrollBox->m_pageSize)
        {
            DWORD elapsed = GetTickCount() - window->m_lastClickTick;
            window->m_lastClickTick = GetTickCount();
            if (window->m_selected == index)
            {
                if (elapsed <= 0x190)
                {
                    g_soundApi->PlaySoundByName(g_strClick_3, 0, 0);
                    char Buffer[256];
                    sprintf(Buffer, window->m_saveFiles[window->m_selected].name);
                    memcpy(Buffer + strlen(Buffer), g_strSaveExtension, 5);
                    VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 3015, 5, 0, g_strSaveRequestTag,
                                                         strlen(Buffer) + 1, Buffer);
                    window->m_refresh = 1;
                    return RequestScreenSwitch(0);
                }
            }
            else
            {
                window->m_selected = index;
                window->RenderFiles();
                return g_soundApi->PlaySoundByName(g_strClick_2, 0, 0);
            }
        }
    }
    return result;
}

// ref 0x100049E0
int __fastcall LoadGameEditTextNotify(MenuTextPanel *panel, LoadGameWindow *window)
{
    window->m_redraw = 1;
    int top = panel->m_rect.top;
    int lineHeight = 0;
    g_menuFont->MeasureText(panel->m_fontName, panel->m_fontSize, 1, g_strAbcd_3, 0, &lineHeight);

    int yOffset = (int)((panel->m_rect.bottom - panel->m_lineCount * lineHeight - top) * g_half);
    int lineIndex = panel->m_topLine;
    int endLine = lineIndex + panel->m_visibleLines;
    if (lineIndex < endLine)
    {
        do
        {
            if (lineIndex < panel->m_lineCount)
            {
                TEXT_LINE *line = &panel->m_lines[lineIndex];
                char Destination[256];
                strncpy(Destination, line->start, line->count);
                Destination[line->count] = 0;
                int x = (int)((panel->m_rect.left + panel->m_rect.right) * g_half);
                int y = top + yOffset + lineHeight * (lineIndex - panel->m_topLine);
                MenuDrawText(g_menuFont, panel->m_fontName, panel->m_fontSize, window->m_screenSurface, x, y, 1, 1,
                             panel->m_color, g_strFormatStr_4, Destination);
            }
            ++lineIndex;
        } while (lineIndex < panel->m_topLine + panel->m_visibleLines);
    }
    return yOffset;
}

// ref 0x10004B20
int __fastcall LoadGameEditFileNameNotify(MenuTextPanel *panel, LoadGameWindow *window)
{
    window->m_redraw = 1;
    int centerY = (panel->m_rect.bottom - panel->m_rect.top) / 2 + panel->m_rect.top;

    for (int lineIndex = panel->m_topLine; lineIndex <= panel->m_topLine; ++lineIndex)
    {
        TEXT_LINE *line = &panel->m_lines[lineIndex];
        char Destination[256];
        strncpy(Destination, line->start, line->count);
        Destination[line->count] = 0;
        int x = (int)((panel->m_rect.left + panel->m_rect.right) * g_half);
        int y = centerY - panel->m_fontSize / 2;
        MenuDrawText(g_menuFont, panel->m_fontName, panel->m_fontSize, window->m_screenSurface, x, y, 1, 1,
                     panel->m_color, Destination);
    }

    if (panel->m_blinkState != 0)
    {
        TEXT_LINE *activeLine = &panel->m_lines[panel->m_activeLine];
        char Destination[256];
        strncpy(Destination, activeLine->start, activeLine->count);
        int fullWidth = 0;
        g_menuFont->MeasureText(panel->m_fontName, panel->m_fontSize, 1, Destination, &fullWidth, 0);
        int prefixLen = panel->m_cursor - (int)(panel->m_lines[panel->m_activeLine].start - panel->m_lines[0].start);
        Destination[prefixLen] = 0;
        int cursorWidth = 0;
        g_menuFont->MeasureText(panel->m_fontName, panel->m_fontSize, 1, Destination, &cursorWidth, 0);
        int y = centerY - panel->m_fontSize / 2;
        int x = (int)((float)(panel->m_rect.left + panel->m_rect.right) * g_half + (float)(cursorWidth - fullWidth / 2)
                      - g_cursorBlinkOffset * g_uiScaleX);
        MenuDrawText(g_menuFont, panel->m_fontName, panel->m_fontSize, window->m_screenSurface, x, y, 0, 1,
                     panel->m_color, g_strLoadGameCursor);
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
                    g_loadGameWindow->DeleteSelectedFile();
                    g_loadGameWindow->m_refresh = 1;
                    g_loadGameWindow->m_redraw = 1;
                    break;
                default:
                    g_loadGameWindow->m_redraw = 1;
                    break;
            }
            break;
        default:
            g_loadGameWindow->m_redraw = 1;
            break;
    }
}
