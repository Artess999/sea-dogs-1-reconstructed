#include <windows.h>
#include "ui_types.h"
#include "game_data.h"
#include <stdio.h>
#include <string.h>
#include "s_chest.h"

// Module globals introduced by this translation unit.
int g_chestGoodsWeight[128];   // 0x100240AC
int g_chestGoodsType[128];     // 0x1002431C
char g_chestEmptyText[4];      // 0x10025F08
char g_chestTexturePrefix[4];  // 0x10025F0C

// ---------------------------------------------------------------------------
// Shared edit-text layout callback (0x100068C0).
// ---------------------------------------------------------------------------
void __fastcall STATUS_EditTextCallback(CEdit *edit, UI_PANEL *panel)
{
    char line[1024];
    char word[1024];
    const char *wordStart[256];
    size_t wordLength[256];
    int wordWidth[256];

    panel->m_redraw = 1;
    BlitRect(panel->m_canvasSurface, panel->m_backgroundSurface, &edit->m_rect, 0, 0, 0);
    int fontId = g_uiFont->GetFont(edit->m_fontName, edit->m_fontSize);
    int top = edit->m_rect.top;
    int lines = edit->m_lineCount > edit->m_visibleLines ? edit->m_visibleLines : edit->m_lineCount;
    int offset = (edit->m_rect.bottom - top - edit->m_lineHeight * lines) >> 1;

    for (int lineIndex = edit->m_topLine; lineIndex < edit->m_topLine + edit->m_visibleLines; ++lineIndex)
    {
        if (lineIndex >= edit->m_lineCount)
            continue;

        TEXT_LINE *textLine = &edit->m_lines[lineIndex];
        strncpy(line, textLine->start, textLine->count);
        line[textLine->count] = 0;

        int singleLine = 0;
        if (lineIndex < edit->m_lineCount - 1 && edit->m_lines[lineIndex + 1].count <= 1)
            singleLine = 1;
        if (lineIndex == edit->m_lineCount - 1 || singleLine)
        {
            while (strlen(line))
            {
                if ((unsigned char)line[0] > 0x20)
                    break;
                strcpy(line, &line[1]);
            }
            int y = top + offset + edit->m_lineHeight * (lineIndex - edit->m_topLine);
            STATUS_DrawText(g_uiFont, edit->m_fontName, edit->m_fontSize, panel->m_canvasSurface, edit->m_rect.left, y,
                            0, 1, edit->m_color, g_strFormatStr_14, line);
        }
        else
        {
            float totalWidth = 0.0f;
            int wordCount = 0;
            char *wordPointer = line;
            char *scan = wordPointer;
            if (strlen(line))
            {
                do
                {
                    wordStart[wordCount] = wordPointer;
                    scan = wordPointer;
                    char *wordCursor = word;
                    char ch;
                    do
                    {
                        ch = *scan++;
                        *wordCursor++ = ch;
                    } while (ch != ' ' && ch != '\n' && ch != '\r' && strlen(scan));
                    *wordCursor = 0;

                    wordPointer = scan;
                    while (strlen(word))
                    {
                        if ((unsigned char)word[strlen(word) - 1] > 0x20)
                            break;
                        word[strlen(word) - 1] = 0;
                    }
                    if (word[0])
                    {
                        wordLength[wordCount] = strlen(word);
                        g_uiFont->MeasureFont(fontId, word, &wordWidth[wordCount], 0);
                        totalWidth = (float)wordWidth[wordCount] + totalWidth;
                        ++wordCount;
                    }
                } while (strlen(scan));
            }

            float spacing = 0.0f;
            if (wordCount > 1)
                spacing = ((float)(edit->m_rect.right - edit->m_rect.left) - totalWidth - (float)wordCount)
                          / (float)(wordCount - 1);

            totalWidth = 0.0f;  // reuse the width accumulator as the horizontal cursor
            for (int wi = 0; wi < wordCount; ++wi)
            {
                size_t len = wordLength[wi];
                strncpy(word, wordStart[wi], len);
                word[len] = 0;
                int y = top + offset + edit->m_lineHeight * (lineIndex - edit->m_topLine);
                int x = (int)((double)edit->m_rect.left + totalWidth);
                STATUS_DrawText(g_uiFont, edit->m_fontName, edit->m_fontSize, panel->m_canvasSurface, x, y, 0, 1,
                                edit->m_color, g_strFormatStr_17, word);
                totalWidth = (float)wordWidth[wi] + spacing + totalWidth;
            }
        }
    }
}

// ---------------------------------------------------------------------------
// Shared scrollbar creation helper (0x10006C90).
// ---------------------------------------------------------------------------
CScroll *__fastcall STATUS_CreateScroll(const char *app, const char *key, int surface, STATUS_UI_WRAPPER *wrapper,
                                        int id, void *, int callback, void *user)
{
    int value0 = -1;
    int value3;
    int value2;
    int value1;
    RECT rect;

    const char *value = g_path->GetString(app, key);
    sscanf(value, g_strFormatInt8, &value0, &value1, &value2, &value3);
    return wrapper->CreateCustomControl(id, &rect, 10, callback, (int)user);
}

// ---------------------------------------------------------------------------
// Shared ship lookup helper (0x10006CF0).
// ---------------------------------------------------------------------------
int __fastcall STATUS_FindShipIndex(STATUS_PLAYER *player)
{
    if (!player)
        return -1;
    CHEST_PLAYER_MODEL *model = (CHEST_PLAYER_MODEL *)player;
    for (int i = 0; i < g_data->m_shipCount; ++i)
    {
        if (_strcmpi(g_data->m_ships[i].m_filename, model->m_model) == 0)
            return i;
    }
    return -1;
}

// ---------------------------------------------------------------------------
// STATUS_LoadGoods (0x10006D50): reads resource\worlds\goods.idf.
// ---------------------------------------------------------------------------
void __fastcall STATUS_LoadGoods()
{
    memset(g_chestGoodsWeight, 0, sizeof(g_chestGoodsWeight));
    memset(g_chestGoodsType, 0, sizeof(g_chestGoodsType));

    STATUS_IDF idf;
    if (idf.Open(g_strResourceWorldsGoodsIdfLower))
    {
        for (int i = 0; i < idf.m_recordCount; ++i)
        {
            if (!idf.FindField(i, g_strName_6))
                break;
            const char *type = idf.FindField(i, g_strType_3);
            sscanf(type, g_strFormatInt_42, &g_chestGoodsType[i]);
            const char *weight = idf.FindField(i, g_strWeight_0);
            sscanf(weight, g_strFormatInt_43, &g_chestGoodsWeight[i]);
        }
        idf.Close();
    }
}

// ---------------------------------------------------------------------------
// Shared cargo-weight helper (0x10006E80).
// ---------------------------------------------------------------------------
int __fastcall STATUS_CalcCargoWeight(STATUS_PLAYER *player)
{
    int total = 0;
    if (!player)
        return 0;
    for (int i = 0; i < 128; ++i)
    {
        if (g_chestGoodsType[i] != 1)
            total += player->m_goods[i] * g_chestGoodsWeight[i];
        else
            total =
                (int)((double)g_chestGoodsWeight[i] * (double)player->m_goods[i] * g_cargoWeightScale + (double)total);
    }
    return total;
}

// ---------------------------------------------------------------------------
// CSChest (0xED5C bytes), vtable 0x1001D798.
// ---------------------------------------------------------------------------
CSChest::CSChest()
{
    m_stopRequested = 1;
    m_initialized = 0;
    m_backgroundSurface = -1;
    m_canvasSurface = -1;
    m_redraw = 1;
    unk_40 = 0;
    m_canBringToFront = 0;
    m_modal = 0;
    unk_5C = 0;
    m_rebuild = 1;
    m_wrapper = 0;
}

CSChest::~CSChest()
{
    try
    {
        STATUS_UI_WRAPPER *wrapper = m_wrapper;
        if (wrapper)
        {
            wrapper->ReleaseWidgets();
            operator delete(wrapper);
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSChestDestructor);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSChestDestructor);
        throw;
    }
}

// 0x10006FD0 (slot 0)
#pragma inline_depth(0)

void CSChest::Init()
{
    int buttonFlags = 15;
    try
    {
        m_wrapper = new STATUS_UI_WRAPPER(g_api, 0);
        const char *background = g_path->GetString(g_strSChest, g_strBackground_0);
        m_backgroundSurface = LoadTextureName(background, g_texturePath);
        m_offsetX = 0;
        m_offsetY = 0;
        m_wrapper->SetMousePosition(0, 0);
        m_screenRect = g_screenRect;
        m_canvasSurface = (int)CreateSurface(&m_screenRect);
        int workSurface = (int)CreateSurface(&m_screenRect);
        BlitImageRect(workSurface, m_backgroundSurface, &g_screenRect, 0);
        g_api2d->ReleaseSprite(m_backgroundSurface);
        m_backgroundSurface = workSurface;

        STATUS_CreateText(g_strSChest_0, g_strTitle0_0, m_backgroundSurface, (STATUS_ITEM_DESC *)&m_titles[0]);
        char buffer[256];
        for (int i = 1; i < 64; ++i)
        {
            sprintf(buffer, g_strTitleD_0, i);
            if (!STATUS_CreateText(g_strSChest_1, buffer, m_backgroundSurface, (STATUS_ITEM_DESC *)&m_titles[i]))
                break;
        }

        STATUS_CreateButton(g_strSStuff_10, g_strLbStuff_0, m_backgroundSurface, 1, 0, buttonFlags, (int)ButtonCallback,
                            this, (STATUS_ITEM_DESC *)&m_buttons[1], m_wrapper);
        STATUS_CreateButton(g_strSStuff_11, g_strLbGoods_0, m_backgroundSurface, 2, 0, buttonFlags, (int)ButtonCallback,
                            this, (STATUS_ITEM_DESC *)&m_buttons[2], m_wrapper);
        STATUS_CreateButton(g_strSStuff_12, g_strLbShip_0, m_backgroundSurface, 3, 0, buttonFlags, (int)ButtonCallback,
                            this, (STATUS_ITEM_DESC *)&m_buttons[3], m_wrapper);
        STATUS_CreateButton(g_strSStuff_13, g_strLbLogBook_0, m_backgroundSurface, 5, 0, buttonFlags,
                            (int)ButtonCallback, this, (STATUS_ITEM_DESC *)&m_buttons[5], m_wrapper);
        STATUS_CreateButton(g_strSStuff_14, g_strLbChest_0, m_backgroundSurface, 4, 0, buttonFlags, (int)ButtonCallback,
                            this, (STATUS_ITEM_DESC *)&m_buttons[4], m_wrapper);
        STATUS_CreateButton(g_strSStuff_15, g_strLbExit_0, m_backgroundSurface, 0, 0, buttonFlags, (int)ButtonCallback,
                            this, (STATUS_ITEM_DESC *)&m_buttons[0], m_wrapper);
        ((CButton *)m_buttons[4].m_control)->SetState(0);

        STATUS_CreateButton(g_strSChest_2, g_strLbItemUp, m_backgroundSurface, 6, 0, buttonFlags | 0x10,
                            (int)ButtonCallback, this, (STATUS_ITEM_DESC *)&m_buttons[6], m_wrapper);
        STATUS_CreateButton(g_strSChest_3, g_strLbItemDown, m_backgroundSurface, 7, 0, buttonFlags | 0x10,
                            (int)ButtonCallback, this, (STATUS_ITEM_DESC *)&m_buttons[7], m_wrapper);
        STATUS_CreateButton(g_strSChest_4, g_strLbDescUp, m_backgroundSurface, 8, 0, buttonFlags | 0x10,
                            (int)ButtonCallback, this, (STATUS_ITEM_DESC *)&m_buttons[8], m_wrapper);
        STATUS_CreateButton(g_strSChest_5, g_strLbDescDown, m_backgroundSurface, 9, 0, buttonFlags | 0x10,
                            (int)ButtonCallback, this, (STATUS_ITEM_DESC *)&m_buttons[9], m_wrapper);

        m_editInventory = STATUS_CreateEdit(g_strSChest_6, g_strEditInventory, m_backgroundSurface, 2,
                                            (int)EditInventoryCallback, this, m_wrapper);
        m_editInventory->SetInputEnabled(0);

        m_scroll = STATUS_CreateScroll(g_strSChest_7, g_strScrollInventory, m_backgroundSurface, m_wrapper, 0,
                                       &m_scrollData, (int)Scroll_Tovar, this);
        m_scroll->SetRange(0, 0, 10);

        m_inventoryImage = -1;
        m_inventoryCount = 0;
        m_selectedItem = 0;
        m_editInvText = STATUS_CreateEdit(g_strSChest_8, g_strEditInvText, m_backgroundSurface, 0,
                                          (int)STATUS_EditTextCallback, this, m_wrapper);
        m_editInvText->SetInputEnabled(0);
        m_editInvText->SetLineHeight(m_editInvText->m_lineHeight - 1);
        m_scroll->SetPageSize(m_editInventory->m_visibleLines);
        m_scroll->SetRange(0, 0, m_inventoryCount);
        g_path->GetRectEx(g_strSChest_9, g_strInvPictRect, (int *)&m_inventoryPictRect, g_scaleXBase, g_scaleYBase);
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSChestInit);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSChestInit);
        throw;
    }
}

#pragma inline_depth()

// 0x10007470 (slot 1)
void CSChest::Start()
{
    try
    {
        if (!m_initialized)
        {
            Init();
            m_initialized = 1;
        }
        BlitImageAuto(m_canvasSurface, m_backgroundSurface, 0, 0, 0);
        m_inventoryCount = 0;
        m_selectedItem = 0;
        m_inventoryItems[0] = 0;
        for (int i = 1; i < 128; ++i)
        {
            if (g_player->m_items[i] > 0)
            {
                m_inventoryItems[m_inventoryCount] = i;
                ++m_inventoryCount;
            }
        }
        m_scroll->SetRange(0, 0, m_inventoryCount);
        m_wrapper->SetModal(0);
        m_wrapper->UpdateAll();
        NewInventorySelect(m_selectedItem);
        m_rebuild = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSChestStart);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSChestStart);
        throw;
    }
}

// 0x100075A0 (slot 2)
dword CSChest::Stop()
{
    m_stopRequested = 1;
    return 1;
}

// 0x100075B0 (slot 4)
dword CSChest::Realize()
{
    try
    {
        if (m_rebuild)
        {
            BlitImageAuto(m_canvasSurface, m_backgroundSurface, 0, 0, 0);
            m_wrapper->UpdateAll();
            DrawInventory();
            m_rebuild = 0;
            m_redraw = 1;
        }
        if (m_redraw)
            DrawImageRect(m_canvasSurface, m_offsetX, m_offsetY, 0);
        m_redraw = 0;
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSChestRealize);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSChestRealize);
        throw;
    }
}

// 0x10007690 (slot 5)
dword CSChest::Execute(dword DeltaTime)
{
    try
    {
        POINT point;
        GetCursorPoint(&point);
        ((CButton *)m_buttons[8].m_control)->SetState(m_editInvText->m_topLine > 0);
        ((CButton *)m_buttons[9].m_control)
            ->SetState(m_editInvText->m_topLine + m_editInvText->m_visibleLines < m_editInvText->m_lineCount);
        m_wrapper->ProcessMessage(&point, 0x113, DeltaTime, 0);
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSChestExecute);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSChestExecute);
        throw;
    }
}

// 0x100079B0 (slot 6)
dword CSChest::ProcessMessage(dword iMsg, dword wParam, dword lParam)
{
    try
    {
        POINT point;
        GetCursorPoint(&point);
        if (iMsg == WM_KEYDOWN || iMsg == WM_MOUSEWHEEL)
        {
            if (iMsg == WM_MOUSEWHEEL)
            {
                short delta = (short)(wParam >> 16);
                int steps = (int)(delta * g_wheelDeltaScale);
                for (int i = 0; i < abs(steps); ++i)
                    ProcessMessage(WM_KEYDOWN, steps > 0 ? VK_UP : VK_DOWN, 0);
            }
            switch (wParam)
            {
                case VK_ESCAPE:
                    STATUS_SwitchScreen(10);
                    break;
                case VK_UP:
                    if (m_selectedItem > 0)
                    {
                        int oldSelection = m_selectedItem;
                        m_selectedItem = oldSelection - 1;
                        int pos = m_scroll->m_pos;
                        if (m_selectedItem < pos)
                            m_scroll->SetPos(pos - 1);
                        NewInventorySelect(m_selectedItem);
                    }
                    break;
                case VK_DOWN:
                    if (m_selectedItem < m_inventoryCount - 1)
                    {
                        int oldSelection = m_selectedItem;
                        int next = oldSelection + 1;
                        m_selectedItem = next;
                        int pos = m_scroll->m_pos;
                        if (next >= pos + m_scroll->m_pageSize)
                            m_scroll->SetPos(pos + 1);
                        NewInventorySelect(m_selectedItem);
                    }
                    break;
            }
        }
        m_wrapper->ProcessMessage(&point, iMsg, wParam, lParam);
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSChestProcessMessage);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSChestProcessMessage);
        throw;
    }
}

// 0x10007B60
void __fastcall CSChest::ButtonCallback(CButton *b, char *Temp)
{
    try
    {
        CSChest *self = (CSChest *)Temp;
        int count = b->m_dragStep;
        int clicked = (b->m_result == 1);
        b->m_dragStep = 0;
        b->m_result = 0;
        BlitImageAuto(self->m_canvasSurface, self->m_buttons[b->m_id].m_surfaces[b->m_state], b->m_rect.left,
                      b->m_rect.top, 1);
        if (clicked || count)
        {
            switch (b->m_id)
            {
                case 6:
                {
                    for (int i = 0; i < count; ++i)
                        self->ProcessMessage(WM_KEYDOWN, VK_UP, 0);
                    break;
                }
                case 7:
                {
                    for (int j = 0; j < count; ++j)
                        self->ProcessMessage(WM_KEYDOWN, VK_DOWN, 0);
                    break;
                }
                case 0:
                    STATUS_SwitchScreen(10);
                    break;
                case 2:
                    STATUS_SwitchScreen(1);
                    break;
                case 1:
                    STATUS_SwitchScreen(0);
                    break;
                case 3:
                    STATUS_SwitchScreen(2);
                    break;
                case 5:
                    STATUS_SwitchScreen(4);
                    break;
                case 8:
                    if (count)
                    {
                        self->m_editInvText->m_topLine--;
                        self->m_editInvText->Update();
                    }
                    break;
                case 9:
                    if (count)
                    {
                        self->m_editInvText->m_topLine++;
                        self->m_editInvText->Update();
                    }
                    break;
            }
        }
        self->m_redraw = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSChestButtonCallback);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSChestButtonCallback);
        throw;
    }
}

// 0x10007D40
void CSChest::NewInventorySelect(long clikstr)
{
    char buffer[1024];
    char fileName[4096];
    char source[4096];

    try
    {
        if (m_inventoryCount > 0)
        {
            m_selectedItem = clikstr;
            m_editInvText->SetText(g_chestEmptyText);
            int itemId = m_inventoryItems[m_selectedItem];
            GAME_ITEM *item = &g_data->m_items[itemId];
            if (strlen(item->m_filename))
            {
                sprintf(buffer, g_strGoodsItemsTga, item->m_filename);
                m_inventoryImage = LoadCachedImage(buffer, g_chestTexturePrefix);
            }
            try
            {
                sprintf(fileName, g_strResourceTextsGoodsItemsTxt, g_localeInfo->m_language, item->m_description);
            }
            catch (int errorCode)
            {
                g_log->AppendTrace((void *)errorCode);
                g_log->AppendTrace(g_strSprintf);
                throw 0;
            }
            catch (...)
            {
                g_log->AppendTrace(g_strSprintf);
                throw;
            }
            try
            {
                STATUS_LoadTextFromFile(fileName, source, 0x1000);
            }
            catch (int errorCode)
            {
                g_log->AppendTrace((void *)errorCode);
                g_log->AppendTrace(g_strLogLoadTextFromFile);
                throw 0;
            }
            catch (...)
            {
                g_log->AppendTrace(g_strLogLoadTextFromFile);
                throw;
            }
            try
            {
                m_editInvText->SetText(source);
            }
            catch (int errorCode)
            {
                g_log->AppendTrace((void *)errorCode);
                g_log->AppendTrace(g_strLogEditInvTextSetText);
                throw 0;
            }
            catch (...)
            {
                g_log->AppendTrace(g_strLogEditInvTextSetText);
                throw;
            }
            try
            {
                m_editInvText->m_topLine = 0;
            }
            catch (int errorCode)
            {
                g_log->AppendTrace((void *)errorCode);
                g_log->AppendTrace(g_strLogEditInvTextClearCursor);
                throw 0;
            }
            catch (...)
            {
                g_log->AppendTrace(g_strLogEditInvTextClearCursor);
                throw;
            }
            DrawInventory();
            m_redraw = 1;
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSChestNewInventorySelect);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSChestNewInventorySelect);
        throw;
    }
}

// 0x10007F70
void __fastcall CSChest::EditInventoryCallback(CEdit *e, char *Temp)
{
    try
    {
        CSChest *self = (CSChest *)Temp;
        if (e->m_result == 100)
        {
            CScroll *scroll = self->m_scroll;
            int clickLine = e->m_clickLine;
            int index = scroll->m_pos + clickLine;
            if (index < self->m_inventoryCount && index >= 0 && clickLine < scroll->m_pageSize
                && self->m_selectedItem != index)
                self->NewInventorySelect(index);
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSChestEditInventoryCallback);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSChestEditInventoryCallback);
        throw;
    }
}

// 0x10007790
void CSChest::DrawInventory()
{
    try
    {
        BlitRect(m_canvasSurface, m_backgroundSurface, &m_editInventory->m_rect, 0, 0, 0);

        int textWidth = 0;
        int textHeight = 0;
        g_uiFont->Measure(m_editInventory->m_fontName, m_editInventory->m_fontSize, 1, g_strSampleWicked, &textWidth,
                          &textHeight);

        int first = m_scroll->m_pos;
        int end = m_editInventory->m_visibleLines + m_scroll->m_pos;
        char source[0x100];
        char buffer[0x100];
        for (int i = first; i < end; ++i)
        {
            if (i >= m_inventoryCount)
                continue;
            int y = (i - m_scroll->m_pos) * textHeight + m_editInventory->m_rect.top;
            int x = m_editInventory->m_rect.left;
            if (i == m_selectedItem)
            {
                RECT highlight;
                highlight.left = x;
                highlight.top = y;
                highlight.right = m_editInventory->m_rect.right;
                highlight.bottom = y + textHeight;
                BlitImageRect(m_canvasSurface, g_textureTrans, &highlight, 0);
                BlitImageRect(m_canvasSurface, m_inventoryImage, &m_inventoryPictRect, 0);
            }
            int itemIndex = m_inventoryItems[i];
            GAME_ITEM *item = &g_data->m_items[itemIndex];
            sprintf(buffer, g_strResourceTextsGoodsItemsNme, g_localeInfo->m_language, item->m_description);
            STATUS_LoadTextFromFile(buffer, source, 0x100);
            STATUS_DrawText(g_uiFont, m_editInventory->m_fontName, m_editInventory->m_fontSize, m_canvasSurface, x, y,
                            0, 1, m_editInventory->m_color, g_strFormatStr_6, source);
        }
        ((CControl *)m_buttons[6].m_control)->Update();
        ((CControl *)m_buttons[7].m_control)->Update();
        m_redraw = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSChestDrawInventory);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSChestDrawInventory);
        throw;
    }
}

// 0x10013500 (folded empty scroll callback used by Init).
void __fastcall CSChest::Scroll_Tovar(CScroll *s, char *Temp)
{
}
