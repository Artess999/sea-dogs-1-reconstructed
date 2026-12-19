#include <windows.h>
#include "ui_types.h"
#include "game_data.h"
#include <stdio.h>
#include <string.h>
#include "s_chest.h"

// Module globals introduced by this translation unit.
int g_chest_goodsWeight[128];       // 0x100240AC
int g_chest_goodsType[128];         // 0x1002431C
char g_chest_emptyString[4];        // 0x10025F08
char g_chest_texturePrefix[4];      // 0x10025F0C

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

    panel->unk_38 = 1;
    BlitRect(panel->m_surface8, panel->m_surface4, &edit->m_rect, 0, 0, 0);
    int fontId = ArgList->GetFont(edit->m_fontName, edit->m_fontSize);
    int top = edit->m_rect.top;
    int lines = edit->m_lineCount;
    int lineHeight = edit->m_lineHeight;
    if (lines > edit->m_visibleLines)
        lines = edit->m_visibleLines;
    int offset = (edit->m_rect.bottom - top - lineHeight * lines) >> 1;

    int lineEnd = edit->m_topLine + edit->m_visibleLines;
    for (int lineIndex = edit->m_topLine; lineIndex < lineEnd; ++lineIndex)
    {
        if (lineIndex >= edit->m_lineCount)
            continue;

        TEXT_LINE *ln = &edit->m_lines[lineIndex];
        strncpy(line, ln->start, ln->count);
        line[ln->count] = 0;

        int single = 0;
        if (lineIndex < edit->m_lineCount - 1 &&
            edit->m_lines[lineIndex + 1].count <= 1)
            single = 1;
        if (lineIndex == edit->m_lineCount - 1 || single)
        {
            while (strlen(line))
            {
                if ((unsigned char)line[0] > 0x20)
                    break;
                strcpy(line, &line[1]);
            }
            int y = top + offset + lineHeight * (lineIndex - edit->m_topLine);
            STATUS_DrawText(ArgList, edit->m_fontName, edit->m_fontSize,
                            panel->m_surface8, edit->m_rect.left, y, 0, 1,
                            edit->m_color, aS_14, line);
        }
        else
        {
            int wordCount = 0;
            float totalWidth = 0.0f;
            if (strlen(line))
            {
                char *p = line;
                char *scan = p;
                do
                {
                    wordStart[wordCount] = p;
                    scan = p;
                    char *w = word;
                    char ch;
                    do
                    {
                        ch = *scan++;
                        *w++ = ch;
                    }
                    while (ch != ' ' && ch != '\n' && ch != '\r' &&
                           strlen(scan));
                    *w = 0;

                    p = scan;
                    while (strlen(word))
                    {
                        if ((unsigned char)word[strlen(word) - 1] > 0x20)
                            break;
                        word[strlen(word) - 1] = 0;
                    }
                    if (word[0])
                    {
                        wordLength[wordCount] = strlen(word);
                        ArgList->MeasureFont(fontId, word,
                                             &wordWidth[wordCount], 0);
                        p = scan;
                        ++wordCount;
                        totalWidth = (float)wordWidth[wordCount - 1] +
                                     totalWidth;
                    }
                }
                while (strlen(scan));
            }

            float spacing = 0.0f;
            if (wordCount > 1)
                spacing = ((float)(edit->m_rect.right - edit->m_rect.left) -
                           totalWidth - (float)wordCount) /
                          (float)(wordCount - 1);

            float pos = 0.0f;
            for (int wi = 0; wi < wordCount; ++wi)
            {
                size_t len = wordLength[wi];
                strncpy(word, wordStart[wi], len);
                word[len] = 0;
                int y = top + offset +
                        lineHeight * (lineIndex - edit->m_topLine);
                int x = (int)((double)edit->m_rect.left + pos);
                STATUS_DrawText(ArgList, edit->m_fontName, edit->m_fontSize,
                                panel->m_surface8, x, y, 0, 1, edit->m_color,
                                aS_17, word);
                pos = (float)wordWidth[wi] + spacing + pos;
            }
        }
    }
}

// ---------------------------------------------------------------------------
// Shared scrollbar creation helper (0x10006C90).
// ---------------------------------------------------------------------------
CCustomControl * __fastcall STATUS_CreateScroll(
    const char * app, const char * key, int surface,
    STATUS_UI_WRAPPER * wrapper, int id, void * unusedRect, int callback,
    void * user)
{
    int v10 = -1;
    int v11;
    int v12;
    int v13;
    RECT rect;

    const char * value = lpFileName->GetString(app, key);
    sscanf(value, aDDDDDDDD, &v10, &v13, &v12, &v11);
    return wrapper->CreateCustomControl(id, &rect, 10, callback, (int)user);
}

// ---------------------------------------------------------------------------
// Shared ship lookup helper (0x10006CF0).
// ---------------------------------------------------------------------------
int __fastcall STATUS_FindShipIndex(STATUS_PLAYER * player)
{
    if (!player)
        return -1;
    CHEST_PLAYER_MODEL * model = (CHEST_PLAYER_MODEL *)player;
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
    memset(g_chest_goodsWeight, 0, sizeof(g_chest_goodsWeight));
    memset(g_chest_goodsType, 0, sizeof(g_chest_goodsType));

    STATUS_IDF idf;
    if (idf.Open(aResourceWorlds_6))
    {
        for (int i = 0; i < idf.m_recordCount; ++i)
        {
            if (!idf.FindField(i, aName_6))
                break;
            const char * type = idf.FindField(i, aType_3);
            sscanf(type, aD_42, &g_chest_goodsType[i]);
            const char * weight = idf.FindField(i, aWeight_0);
            sscanf(weight, aD_43, &g_chest_goodsWeight[i]);
        }
        idf.Close();
    }
}

// ---------------------------------------------------------------------------
// Shared cargo-weight helper (0x10006E80).
// ---------------------------------------------------------------------------
int __fastcall STATUS_CalcCargoWeight(STATUS_PLAYER * player)
{
    int total = 0;
    if (!player)
        return 0;
    for (int i = 0; i < 128; ++i)
    {
        if (g_chest_goodsType[i] == 1)
            total = (int)((double)g_chest_goodsWeight[i] *
                          (double)player->m_goods[i] * g_flt005 +
                          (double)total);
        else
            total += player->m_goods[i] * g_chest_goodsWeight[i];
    }
    return total;
}

// ---------------------------------------------------------------------------
// CSChest (0xED5C bytes), vtable 0x1001D798.
// ---------------------------------------------------------------------------
CSChest::CSChest()
{
    m_flag14 = 1;
    m_initialized = 0;
    m_surface4 = -1;
    m_surface8 = -1;
    unk_38 = 1;
    unk_40 = 0;
    unk_54 = 0;
    unk_58 = 0;
    unk_5C = 0;
    unk_3C = 1;
    m_wrapper = 0;
}

CSChest::~CSChest()
{
    try
    {
        if (m_wrapper)
        {
            m_wrapper->ReleaseWidgets();
            operator delete(m_wrapper);
        }
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aCschestCschest);
        throw;
    }
    catch (...)
    {
        g_log->v01(aCschestCschest);
        throw;
    }
}

// 0x10006FD0 (slot 0)
dword CSChest::Init()
{
    try
    {
        m_wrapper = new STATUS_UI_WRAPPER(g_api, 0);
        const char * background =
            lpFileName->GetString(aSchest, aBackground_0);
        m_surface4 = LoadTextureName(background, ReturnedString);
        unk_18 = 0;
        unk_1C = 0;
        m_wrapper->SetCallback(0, 0);
        m_screenRect = g_screenRect;
        m_surface8 = (int)CreateSurface(&m_screenRect);
        int workSurface = (int)CreateSurface(&m_screenRect);
        BlitImageRect(workSurface, m_surface4, &g_screenRect, 0);
        g_api2d->v08(m_surface4);
        m_surface4 = workSurface;

        STATUS_CreateText(aSchest_0, aTitle0_0, m_surface4,
                          (STATUS_ITEM_DESC *)&m_titles[0]);
        char buffer[256];
        for (int i = 1; i < 64; ++i)
        {
            sprintf(buffer, aTitleD_0, i);
            if (!STATUS_CreateText(aSchest_1, buffer, m_surface4,
                                   (STATUS_ITEM_DESC *)&m_titles[i]))
                break;
        }

        STATUS_CreateButton(aSstuff_10, aLbStuff_0, m_surface4, 1, 0, 15,
                            (int)ButtonCallback, this,
                            (STATUS_ITEM_DESC *)&m_buttons[1], m_wrapper);
        STATUS_CreateButton(aSstuff_11, aLbGoods_0, m_surface4, 2, 0, 15,
                            (int)ButtonCallback, this,
                            (STATUS_ITEM_DESC *)&m_buttons[2], m_wrapper);
        STATUS_CreateButton(aSstuff_12, aLbShip_0, m_surface4, 3, 0, 15,
                            (int)ButtonCallback, this,
                            (STATUS_ITEM_DESC *)&m_buttons[3], m_wrapper);
        STATUS_CreateButton(aSstuff_13, aLbLogbook_0, m_surface4, 5, 0, 15,
                            (int)ButtonCallback, this,
                            (STATUS_ITEM_DESC *)&m_buttons[5], m_wrapper);
        STATUS_CreateButton(aSstuff_14, aLbChest_0, m_surface4, 4, 0, 15,
                            (int)ButtonCallback, this,
                            (STATUS_ITEM_DESC *)&m_buttons[4], m_wrapper);
        STATUS_CreateButton(aSstuff_15, aLbExit_0, m_surface4, 0, 0, 15,
                            (int)ButtonCallback, this,
                            (STATUS_ITEM_DESC *)&m_buttons[0], m_wrapper);
        ((CButton *)m_buttons[4].m_control)->SetState(0);

        STATUS_CreateButton(aSchest_2, aLbItemup, m_surface4, 6, 0, 31,
                            (int)ButtonCallback, this,
                            (STATUS_ITEM_DESC *)&m_buttons[6], m_wrapper);
        STATUS_CreateButton(aSchest_3, aLbItemdown, m_surface4, 7, 0, 31,
                            (int)ButtonCallback, this,
                            (STATUS_ITEM_DESC *)&m_buttons[7], m_wrapper);
        STATUS_CreateButton(aSchest_4, aLbDescup, m_surface4, 8, 0, 31,
                            (int)ButtonCallback, this,
                            (STATUS_ITEM_DESC *)&m_buttons[8], m_wrapper);
        STATUS_CreateButton(aSchest_5, aLbDescdown, m_surface4, 9, 0, 31,
                            (int)ButtonCallback, this,
                            (STATUS_ITEM_DESC *)&m_buttons[9], m_wrapper);

        m_editInventory = STATUS_CreateEdit(
            aSchest_6, aEditinventory, m_surface4, 2,
            (int)EditInventoryCallback, this, m_wrapper);
        m_editInventory->SetScrollOffset(0);

        m_scroll = STATUS_CreateScroll(
            aSchest_7, aScrollInventor, m_surface4, m_wrapper, 0,
            &m_scrollData, (int)Scroll_Tovar, this);
        m_scroll->SetRange(0, 0, 10);

        m_inventoryImage = -1;
        m_inventoryCount = 0;
        m_selectedItem = 0;
        m_editInvText = STATUS_CreateEdit(
            aSchest_8, aEditinvtext, m_surface4, 0,
            (int)STATUS_EditTextCallback, this, m_wrapper);
        m_editInvText->SetScrollOffset(0);
        m_editInvText->SetLineHeight(m_editInvText->m_lineHeight - 1);
        m_scroll->SetPageSize(m_editInventory->m_visibleLines);
        m_scroll->SetRange(0, 0, m_inventoryCount);
        lpFileName->GetRectEx(aSchest_9, aInvPictRect,
                              (int *)&m_inventoryPictRect,
                              g_scaleXBase, g_scaleYBase);
        return 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aVoidCschestIni);
        throw;
    }
    catch (...)
    {
        g_log->v01(aVoidCschestIni);
        throw;
    }
}

// 0x10007470 (slot 1)
dword CSChest::Start()
{
    try
    {
        if (!m_initialized)
        {
            Init();
            m_initialized = 1;
        }
        BlitImageAuto(m_surface8, m_surface4, 0, 0, 0);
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
        unk_3C = 1;
        return 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aVoidCschestSta);
        throw;
    }
    catch (...)
    {
        g_log->v01(aVoidCschestSta);
        throw;
    }
}

// 0x100075A0 (slot 2)
dword CSChest::Stop()
{
    m_flag14 = 1;
    return 1;
}

// 0x100075B0 (slot 4)
dword CSChest::Realize()
{
    try
    {
        if (unk_3C)
        {
            BlitImageAuto(m_surface8, m_surface4, 0, 0, 0);
            m_wrapper->UpdateAll();
            DrawInventory();
            unk_3C = 0;
            unk_38 = 1;
        }
        if (unk_38)
            DrawImageRect(m_surface8, unk_18, unk_1C, 0);
        unk_38 = 0;
        return 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aBoolCschestRea);
        throw;
    }
    catch (...)
    {
        g_log->v01(aBoolCschestRea);
        throw;
    }
}

// 0x10007690 (slot 5)
dword CSChest::Execute(dword delta)
{
    try
    {
        POINT point;
        GetCursorPoint(&point);
        ((CButton *)m_buttons[8].m_control)->SetState(
            m_editInvText->m_topLine > 0);
        ((CButton *)m_buttons[9].m_control)->SetState(
            m_editInvText->m_topLine + m_editInvText->m_visibleLines <
            m_editInvText->m_lineCount);
        m_wrapper->ProcessMessage(&point, 0x113, delta, 0);
        return 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aBoolCschestExe);
        throw;
    }
    catch (...)
    {
        g_log->v01(aBoolCschestExe);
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
        dword msg = iMsg;
        if (iMsg != 256 && iMsg == 522)
        {
            int delta = (short)((int)wParam >> 16);
            int steps = (int)((double)delta * g_flt000833);
            int count = steps < 0 ? -steps : steps;
            for (int i = 0; i < count; ++i)
            {
                int key = (steps <= 0) ? 40 : 38;
                ProcessMessage(256, key, 0);
            }
            msg = 522;
        }
        if (iMsg == 256 || iMsg == 522)
        {
            switch (wParam)
            {
            case 27:
                STATUS_SwitchScreen(10);
                break;
            case 38:
                if (m_selectedItem > 0)
                {
                    int old = m_selectedItem;
                    m_selectedItem = old - 1;
                    int pos = m_scroll->m_pos;
                    if (m_selectedItem < pos)
                        m_scroll->SetPos(pos - 1);
                    NewInventorySelect(m_selectedItem);
                }
                break;
            case 40:
                if (m_selectedItem < m_inventoryCount - 1)
                {
                    int old = m_selectedItem;
                    int next = old + 1;
                    m_selectedItem = next;
                    int pos = m_scroll->m_pos;
                    if (next >= pos + m_scroll->m_pageSize)
                        m_scroll->SetPos(pos + 1);
                    NewInventorySelect(m_selectedItem);
                }
                break;
            }
        }
        m_wrapper->ProcessMessage(&point, msg, wParam, lParam);
        return 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aBoolCschestPro);
        throw;
    }
    catch (...)
    {
        g_log->v01(aBoolCschestPro);
        throw;
    }
}

// 0x10007B60
void __fastcall CSChest::ButtonCallback(CButton *b, char *Temp)
{
    try
    {
        CSChest *self = (CSChest *)Temp;
        int count = b->m_194;
        int clicked = (b->m_24 == 1);
        b->m_194 = 0;
        b->m_24 = 0;
        BlitImageAuto(self->m_surface8,
                      self->m_buttons[b->m_1C].m_surfaces[b->m_20],
                      b->m_rect.left, b->m_rect.top, 1);
        if (clicked || count)
        {
            switch (b->m_1C)
            {
            case 0:
                STATUS_SwitchScreen(10);
                break;
            case 1:
                STATUS_SwitchScreen(0);
                break;
            case 2:
                STATUS_SwitchScreen(1);
                break;
            case 3:
                STATUS_SwitchScreen(2);
                break;
            case 5:
                STATUS_SwitchScreen(4);
                break;
            case 6:
            {
                for (int i = 0; i < count; ++i)
                    self->ProcessMessage(256, 38, 0);
                break;
            }
            case 7:
            {
                for (int j = 0; j < count; ++j)
                    self->ProcessMessage(256, 40, 0);
                break;
            }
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
        self->unk_38 = 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aVoidCschestBut);
        throw;
    }
    catch (...)
    {
        g_log->v01(aVoidCschestBut);
        throw;
    }
}

// 0x10007D40
void CSChest::NewInventorySelect(long clickstr)
{
    char buffer[1024];
    char fileName[4096];
    char source[4096];

    try
    {
        if (m_inventoryCount > 0)
        {
            m_selectedItem = clickstr;
            m_editInvText->SetText(g_chest_emptyString);
            int itemIndex = m_inventoryItems[m_selectedItem];
            GAME_ITEM *item = &g_data->m_items[itemIndex];
            if (strlen(item->m_filename))
            {
                sprintf(buffer, aGoodsItemsSTga, item->m_filename);
                m_inventoryImage =
                    LoadCachedImage(buffer, g_chest_texturePrefix);
            }
            sprintf(fileName, aResourceTextsS_0,
                    g_localeInfo->m_name,
                    item->m_description);
            try
            {
                STATUS_LoadTextFromFile(fileName, source, 0x1000);
            }
            catch (int e)
            {
                g_log->v01(&e);
                g_log->v01(aLoadtextfromfi);
                throw;
            }
            catch (...)
            {
                g_log->v01(aLoadtextfromfi);
                throw;
            }
            try
            {
                m_editInvText->SetText(source);
            }
            catch (int e)
            {
                g_log->v01(&e);
                g_log->v01(aEditinvtextSet);
                throw;
            }
            catch (...)
            {
                g_log->v01(aEditinvtextSet);
                throw;
            }
            m_editInvText->m_topLine = 0;
            DrawInventory();
            unk_38 = 1;
        }
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aVoidCschestNew);
        throw;
    }
    catch (...)
    {
        g_log->v01(aVoidCschestNew);
        throw;
    }
}

// 0x10007F70
void __fastcall CSChest::EditInventoryCallback(CEdit *e, char *Temp)
{
    try
    {
        CSChest *self = (CSChest *)Temp;
        if (e->m_24 == 100)
        {
            CCustomControl *scroll = self->m_scroll;
            int clickLine = e->m_clickLine;
            int index = scroll->m_pos + clickLine;
            if (index < self->m_inventoryCount && index >= 0 &&
                clickLine < scroll->m_pageSize &&
                self->m_selectedItem != index)
                self->NewInventorySelect(index);
        }
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aVoidCschestEdi);
        throw;
    }
    catch (...)
    {
        g_log->v01(aVoidCschestEdi);
        throw;
    }
}

// 0x10007790
void CSChest::DrawInventory()
{
    try
    {
        BlitRect(m_surface8, m_surface4, &m_editInventory->m_rect, 0, 0, 0);

        int textWidth = 0;
        int textHeight = 0;
        ArgList->Measure(m_editInventory->m_fontName, m_editInventory->m_fontSize,
                         1, aWicked, &textWidth, &textHeight);

        int first = m_scroll->m_pos;
        int end = m_editInventory->m_visibleLines + m_scroll->m_pos;
        char source[0x100];
        char buffer[0x100];
        for (int i = first; i < end; ++i)
        {
            if (i >= m_inventoryCount)
                continue;
            int y = (i - m_scroll->m_pos) * textHeight +
                    m_editInventory->m_rect.top;
            int x = m_editInventory->m_rect.left;
            if (i == m_selectedItem)
            {
                RECT highlight;
                highlight.left = x;
                highlight.top = y;
                highlight.right = x + textWidth;
                highlight.bottom = y + textHeight;
                BlitImageRect(m_surface8, g_textureTrans, &highlight, 0);
                BlitImageRect(m_surface8, m_inventoryImage,
                              &m_inventoryPictRect, 0);
            }
            int itemIndex = m_inventoryItems[i];
            GAME_ITEM * item = &g_data->m_items[itemIndex];
            sprintf(buffer, aResourceTextsS, g_localeInfo->m_name,
                    item->m_description);
            STATUS_LoadTextFromFile(buffer, source, 0x100);
            STATUS_DrawText(ArgList, m_editInventory->m_fontName,
                            m_editInventory->m_fontSize, m_surface8,
                            x, y, 0, 1, m_editInventory->m_color,
                            aS_6, source);
        }
        ((CControl *)m_buttons[6].m_control)->Update();
        ((CControl *)m_buttons[7].m_control)->Update();
        unk_38 = 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aVoidCschestDra);
        throw;
    }
    catch (...)
    {
        g_log->v01(aVoidCschestDra);
        throw;
    }
}

// 0x10013500 (folded empty scroll callback used by Init).
void __fastcall CSChest::Scroll_Tovar(void *s, char *Temp)
{
}
