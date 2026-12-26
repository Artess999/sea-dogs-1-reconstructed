#include <windows.h>
#include "ui_types.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "MENU.h"
#include "MENU_2d.h"
#include "MENU_ui.h"
#include "MENU_font.h"
#include "MENU_path.h"
#include "MENU_helpers.h"
#include "MENU_menu.h"
#include "w_messagebox.h"
#include "w_options.h"

// IDA names for fields of the 0xE4-byte settings block at g_optionSettings.
// The shared definitions in 0_globals.cpp cover the same reference addresses;
// inside this unit they name the corresponding struct fields.
#define g_optionWidth g_optionSettings.windowWidth
#define g_optionHeight g_optionSettings.windowHeight
#define g_optionColorDepth g_optionSettings.bpp
#define g_optionDevice g_optionSettings.ddrawDevice
#define g_optionAliasing g_optionSettings.antialiasMode
#define g_optionSoundOff g_optionSettings.soundOff
#define g_optionMusicOff g_optionSettings.musicOff
#define g_optionSoundVolume g_optionSettings.soundVolume
#define g_optionMusicVolume g_optionSettings.musicVolume
#define g_optionFlags g_optionSettings.changeFlags
#define g_optionGamma g_optionSettings.gamma
#define g_optionLanguageBuffer g_optionSettings.language
#define g_optionTextureLow g_optionSettings.textureDetail
#define g_optionLanguageMask g_optionSettings.languageMask

// Bits 2..4 of ENGINE_CONFIG::languageMask hold the selected language choice.
enum MenuLanguageMask
{
    MENU_LANGUAGE_MASK_CHOICES = 0x1C,
    MENU_LANGUAGE_MASK_CHOICE_0 = 0x04,
    MENU_LANGUAGE_MASK_CHOICE_1 = 0x08,
    MENU_LANGUAGE_MASK_CHOICE_2 = 0x10,
};

// ---------------------------------------------------------------------------
// Options screen (vtable 0x1001A288, 0x127DC bytes).
// ---------------------------------------------------------------------------

// ref 0x10008C90
OptionsWindow::OptionsWindow()
{
    m_ui2d = 0;
    m_resolutions[0].width = 640;
    m_resolutions[0].height = 480;
    strcpy(m_resolutions[0].name, g_str640x480);
    m_resolutions[1].width = 800;
    m_resolutions[1].height = 600;
    strcpy(m_resolutions[1].name, g_str800x600);
    m_resolutions[2].width = 1024;
    m_resolutions[2].height = 768;
    strcpy(m_resolutions[2].name, g_str1024x768);
    m_resolutions[3].width = 1280;
    m_resolutions[3].height = 1024;
    strcpy(m_resolutions[3].name, g_str1280x1024);
    m_resolutionCount = 4;
}

// ref 0x10008DD0
OptionsWindow::~OptionsWindow()
{
    Menu2D *d = m_ui2d;
    if (d)
    {
        d->~Menu2D();
        operator delete(d);
    }
}

// ref 0x10008E00 (slot 0)
void OptionsWindow::Create()
{
    m_ui2d = new Menu2D(g_vapi, 0);
    m_backgroundSurface = LoadImageUncached(g_menuPath->GetKey(g_strOptions, g_strBackground_6), g_pathPrefix);
    m_offsetX = 0;
    m_offsetY = 0;
    m_ui2d->SetViewport(0, 0);
    m_screenRect = g_screenRect;
    m_screenSurface = CreateTrackedSurface(&m_screenRect);
    int backgroundSurface = CreateTrackedSurface(&m_screenRect);
    DrawImageRect(backgroundSurface, m_backgroundSurface, &g_screenRect, 0);
    g_api2d->ReleaseSprite(m_backgroundSurface);
    m_backgroundSurface = backgroundSurface;
    m_soundTest = -1;
    g_optionSettings = *(ENGINE_CONFIG *)g_vapi->GetGameConfig();
    g_optionBackupSettings = *(ENGINE_CONFIG *)g_vapi->GetGameConfig();

    m_toggle[0] = g_optionSoundOff != 0;
    m_toggle[1] = g_optionMusicOff != 0;
    m_toggle[4] = g_optionTextureLow != 1;
    m_toggle[2] = g_optionAliasing == 0;
    m_toggle[3] = g_optionSettings.windowMode & 1;
    dword inv = ~g_optionLanguageMask;
    m_toggle[5] = inv & 1;
    m_toggle[6] = (inv >> 1) & 1;
    m_toggle[7] = (inv >> 5) & 1;

    CreateLayoutButton(g_strOptions_2, g_strLbSoundOn, m_backgroundSurface, 0, m_toggle[0], 15, (int)OptionsCheckNotify,
                       (int)this, &m_slots[0], m_ui2d);
    CreateLayoutButton(g_strOptions_3, g_strLbMusicOn, m_backgroundSurface, 1, m_toggle[1], 15, (int)OptionsCheckNotify,
                       (int)this, &m_slots[1], m_ui2d);
    CreateLayoutButton(g_strOptions_4, g_strLbAliasing, m_backgroundSurface, 2, m_toggle[2], 15,
                       (int)OptionsCheckNotify, (int)this, &m_slots[2], m_ui2d);
    CreateLayoutButton(g_strOptions_5, g_strLbWindowed, m_backgroundSurface, 3, m_toggle[3], 15,
                       (int)OptionsCheckNotify, (int)this, &m_slots[3], m_ui2d);
    CreateLayoutButton(g_strOptions_6, g_strLbTextureLow, m_backgroundSurface, 4, m_toggle[4], 15,
                       (int)OptionsCheckNotify, (int)this, &m_slots[4], m_ui2d);
    CreateLayoutButton(g_strOptions_7, g_strLbSwapMouseX, m_backgroundSurface, 5, m_toggle[5], 15,
                       (int)OptionsCheckNotify, (int)this, &m_slots[5], m_ui2d);
    CreateLayoutButton(g_strOptions_8, g_strLbSwapMouseY, m_backgroundSurface, 6, m_toggle[6], 15,
                       (int)OptionsCheckNotify, (int)this, &m_slots[6], m_ui2d);
    CreateLayoutButton(g_strOptions_9, g_strLbAutoSave, m_backgroundSurface, 7, m_toggle[7], 15,
                       (int)OptionsCheckNotify, (int)this, &m_slots[7], m_ui2d);

    ((MenuButton *)m_slots[3].m_widget)->SetText(g_strChange);
    ((MenuButton *)m_slots[2].m_widget)->SetText(g_strChange_2);
    ((MenuButton *)m_slots[1].m_widget)->SetText(g_strChange_3);
    ((MenuButton *)m_slots[0].m_widget)->SetText(g_strChange_4);
    ((MenuButton *)m_slots[4].m_widget)->SetText(g_strChange_5);

    CreateLayoutButton(g_strOptions_10, g_strLb16Bit, m_backgroundSurface, 11, 0, 15, (int)OptionsButtonNotify,
                       (int)this, &m_slots[11], m_ui2d);
    CreateLayoutButton(g_strOptions_11, g_strLb32Bit, m_backgroundSurface, 12, 0, 15, (int)OptionsButtonNotify,
                       (int)this, &m_slots[12], m_ui2d);
    ((MenuButton *)m_slots[11].m_widget)->SetActive(0);
    ((MenuButton *)m_slots[12].m_widget)->SetActive(0);
    ((MenuButton *)m_slots[11].m_widget)->SetText(g_strChange_6);
    ((MenuButton *)m_slots[12].m_widget)->SetText(g_strChange_7);

    CreateLayoutButton(g_strOptions_12, g_strLbSoundPos, m_backgroundSurface, 8, 0, 15, (int)OptionsSliderNotify,
                       (int)this, &m_slots[8], m_ui2d);
    CreateLayoutButton(g_strOptions_13, g_strLbMusicPos, m_backgroundSurface, 9, 0, 15, (int)OptionsSliderNotify,
                       (int)this, &m_slots[9], m_ui2d);
    CreateLayoutButton(g_strOptions_14, g_strLbGamma, m_backgroundSurface, 10, 0, 15, (int)OptionsSliderNotify,
                       (int)this, &m_slots[10], m_ui2d);

    ((MenuButton *)m_slots[8].m_widget)->SetText(g_soundSliderLabel);
    ((MenuButton *)m_slots[9].m_widget)->SetText(g_musicSliderLabel);
    ((MenuButton *)m_slots[10].m_widget)->SetText(g_gammaSliderLabel);

    RECT sliderSurfaceRect;
    UI_BUTTON_STATE *soundButtonState = (UI_BUTTON_STATE *)m_slots[8].m_widget;
    g_api2d->GetSpriteRect(soundButtonState->surfaces[0], &sliderSurfaceRect);
    m_sliderWidth = sliderSurfaceRect.right - sliderSurfaceRect.left;
    g_menuPath->GetInt(g_strOptions_15, g_strRectPolsunLeft, (int *)&m_rectPolsunLeft);
    g_menuPath->GetInt(g_strOptions_16, g_strRectPolsunRight, (int *)&m_rectPolsunRight);
    g_menuPath->GetPoint(g_strOptions_17, g_strPPolsunLeft, (int *)&m_pointPolsunLeft, g_uiScaleX, g_uiScaleY);
    g_menuPath->GetPoint(g_strOptions_18, g_strPPolsunRight, (int *)&m_pointPolsunRight, g_uiScaleX, g_uiScaleY);
    int polsunImage = LoadImageCached(g_menuPath->GetKey(g_strOptions_19, g_strPolsunSprite), g_pathPrefix);
    m_polsunHeight = (float)(m_rectPolsunLeft.bottom - m_rectPolsunLeft.top);
    m_polsunWidth = (float)(m_rectPolsunLeft.right - m_sliderWidth - m_rectPolsunLeft.left);
    OffsetRect(&m_rectPolsunLeft, (int)(m_pointPolsunLeft.x - m_polsunWidth * 0.5f),
               (int)(m_pointPolsunLeft.y - m_polsunHeight * 0.5f));
    OffsetRect(&m_rectPolsunRight, (int)(m_pointPolsunRight.x - m_polsunWidth * 0.5f),
               (int)(m_pointPolsunRight.y - m_polsunHeight * 0.5f));

    ((MenuButton *)m_slots[8].m_widget)
        ->OffsetPosition((int)(g_optionSoundVolume * m_polsunWidth + m_rectPolsunLeft.left),
                         ((MenuButton *)m_slots[8].m_widget)->m_rect.top);
    DrawImageAt(m_backgroundSurface, polsunImage, m_rectPolsunLeft.left,
                ((MenuButton *)m_slots[8].m_widget)->m_rect.top, 1);

    ((MenuButton *)m_slots[9].m_widget)
        ->OffsetPosition((int)(g_optionMusicVolume * m_polsunWidth + m_rectPolsunLeft.left),
                         ((MenuButton *)m_slots[9].m_widget)->m_rect.top);
    DrawImageAt(m_backgroundSurface, polsunImage, m_rectPolsunLeft.left,
                ((MenuButton *)m_slots[9].m_widget)->m_rect.top, 1);

    float gammaValue = (g_optionGamma - g_gammaMin) * m_polsunWidth;
    ((MenuButton *)m_slots[10].m_widget)
        ->OffsetPosition((int)(gammaValue * g_gammaPositionScale + m_rectPolsunRight.left),
                         ((MenuButton *)m_slots[10].m_widget)->m_rect.top);
    DrawImageAt(m_backgroundSurface, polsunImage, m_rectPolsunRight.left,
                ((MenuButton *)m_slots[10].m_widget)->m_rect.top, 1);

    ((MENU_OPTION_SLOT_VIEW *)&m_slots[8])->m_sliderRect = m_rectPolsunLeft;
    ((MENU_OPTION_SLOT_VIEW *)&m_slots[9])->m_sliderRect = m_rectPolsunLeft;
    ((MENU_OPTION_SLOT_VIEW *)&m_slots[10])->m_sliderRect = m_rectPolsunRight;

    for (int i = 0; i < m_resolutionCount; ++i)
    {
        strcpy(m_slots[16 + i].m_text1, m_resolutions[i].name);
        CreateLayoutButton(g_strOptions_20, g_strLbResolution, m_backgroundSurface, i + 16, 0x80000, 15,
                           (int)OptionsButtonNotify, (int)this, &m_slots[16 + i], m_ui2d);
        ((MenuButton *)m_slots[16 + i].m_widget)->SetActive(g_optionWidth == m_resolutions[i].width);
        ((MenuButton *)m_slots[16 + i].m_widget)->SetText(g_strChange_8);
    }

    CreateLayoutButton(g_strOptions_21, g_strLbApply, m_backgroundSurface, 13, 0, 15, (int)OptionsButtonNotify,
                       (int)this, &m_slots[13], m_ui2d);
    CreateLayoutButton(g_strOptions_22, g_strLbExit_4, m_backgroundSurface, 15, 0, 15, (int)OptionsButtonNotify,
                       (int)this, &m_slots[15], m_ui2d);
    CreateLayoutButton(g_strOptions_23, g_strLbControls, m_backgroundSurface, 14, 0, 15, (int)OptionsButtonNotify,
                       (int)this, &m_slots[14], m_ui2d);

    char Buffer[256];
    int index = 0;
    MENU_UI_SLOT *title = &m_titleSlots[0];
    while (index < 0x40)
    {
        sprintf(Buffer, g_strTitleD_5, index);
        if (!ParseTextFormatSlot(g_strOptions_24, Buffer, m_backgroundSurface, title))
            break;
        ++index;
        ++title;
    }

    QueryIconSurfaceRects(g_strOptions_25, g_strVignetteSound, m_backgroundSurface);
    QueryIconSurfaceRects(g_strOptions_26, g_strVignetteMusic, m_backgroundSurface);
    LoadLayoutRect(g_strOptions_27, g_strRamka_3, -1, 0, 0, m_backgroundSurface, 0);

    m_gammaEdit = (MenuTextPanel *)CreateLayoutTextPanel(g_strOptions_28, g_strEditGamma, m_backgroundSurface, 0,
                                                         (int)OptionsEditNotify, (int)this, m_ui2d);

    const char *language = g_menuPath->GetKeyByName(g_strTGameType);
    m_languageCount = 0;
    for (; language != 0; ++m_languageCount)
    {
        if (!strlen(language))
            break;
        language = CopyToken(language, m_languages[m_languageCount], g_strComma_15);
    }

    g_gameInfo = g_vapi->GetGameConfig();
    int selected = 0;
    for (int langIdx = 0; langIdx < m_languageCount; ++langIdx)
    {
        strcpy(m_slots[27 + langIdx].m_text1, m_languages[langIdx]);
        CreateLayoutButton(g_strOptions_29, g_strLbLanguages, m_backgroundSurface, langIdx + 27, 0x80000, 15,
                           (int)OptionsButtonNotify, (int)this, &m_slots[27 + langIdx], m_ui2d);
        int active = 0;
        if (langIdx == 0)
        {
            if (g_optionLanguageMask & 4)
            {
                active = 1;
                selected = 1;
            }
        }
        else if (langIdx == 1)
        {
            if (g_optionLanguageMask & 8)
            {
                active = 1;
                selected = 1;
            }
        }
        else if (langIdx == 2)
        {
            if (g_optionLanguageMask & 0x10)
            {
                active = 1;
                selected = 1;
            }
            else if (!selected)
            {
                g_optionLanguageMask |= 0x10;
                active = 1;
                ((ENGINE_CONFIG *)g_gameInfo)->languageMask = g_optionLanguageMask;
            }
        }
        ((MenuButton *)m_slots[27 + langIdx].m_widget)->SetActive(active);
        ((MenuButton *)m_slots[27 + langIdx].m_widget)->SetText(g_strChange_9);
    }

    m_deviceCount = VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 44, 2, 0, 0);
    for (int deviceIndex = 0; deviceIndex < m_deviceCount; ++deviceIndex)
    {
        strcpy(m_slots[60 + deviceIndex].m_text1,
               (const char *)VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 43, 2, 0, g_strL, deviceIndex));
        CreateLayoutButton(g_strOptions_30, g_strLbDevices, m_backgroundSurface, deviceIndex + 60, 0x80000, 15,
                           (int)OptionsButtonNotify, (int)this, &m_slots[60 + deviceIndex], m_ui2d);
        ((MenuButton *)m_slots[60 + deviceIndex].m_widget)->SetActive(0);
        ((MenuButton *)m_slots[60 + deviceIndex].m_widget)->SetText(g_strChange_10);
    }
    g_menuPath->GetKeyCopy(g_strOptions_31, g_strTApply, m_applyText);
}

// ref 0x100099F0 (slot 1)
void OptionsWindow::Show()
{
    if (!m_created)
    {
        Create();
        m_created = 1;
    }
    DrawImageAt(m_screenSurface, m_backgroundSurface, 0, 0, 0);
    int device = ((ENGINE_CONFIG *)g_gameInfo)->ddrawDevice;
    int index;
    if (device < m_deviceCount)
        index = device + 60;
    else
        index = 0;
    ((MenuButton *)m_slots[index].m_widget)->SetActive(1);
    g_optionFlags |= 4;
    g_vapi->ChangeMode(&g_optionSettings, 0);
    g_optionFlags &= ~4;
    char Buffer[256];
    sprintf(Buffer, g_strFormatFloat2, g_optionGamma);
    m_gammaEdit->SetText(Buffer);
    m_ui2d->SetModal(0);
    m_ui2d->Reset();
    m_redraw = 1;
}

// ref 0x10009AE0 (slot 4)
int OptionsWindow::Update()
{
    if (m_refresh)
    {
        DrawImageAt(m_screenSurface, m_backgroundSurface, 0, 0, 0);
        m_ui2d->Reset();
        m_refresh = 0;
        m_redraw = 1;
    }
    if (m_redraw)
        DrawSurfaceAt(m_screenSurface, m_offsetX, m_offsetY, 0);
    m_redraw = 0;
    return 1;
}

// ref 0x10009B40 (slot 5)
int OptionsWindow::MouseMove(int delta)
{
    POINT pt;
    GetMenuCursorPos(&pt);
    int changed = 0;
    g_gameInfo = g_vapi->GetGameConfig();
    if (((ENGINE_CONFIG *)g_gameInfo)->windowWidth != g_optionWidth)
        changed = 1;
    if (((ENGINE_CONFIG *)g_gameInfo)->ddrawDevice != g_optionDevice)
        changed = 1;
    if ((g_optionSettings.windowMode ^ ((ENGINE_CONFIG *)g_gameInfo)->windowMode) & 1)
        changed = 1;
    if (g_optionColorDepth != ((ENGINE_CONFIG *)g_gameInfo)->bpp)
        changed = 1;
    if (g_optionAliasing != ((ENGINE_CONFIG *)g_gameInfo)->antialiasMode)
        changed = 1;
    if (g_optionMusicOff != ((ENGINE_CONFIG *)g_gameInfo)->musicOff)
        changed = 1;
    if (g_optionSoundOff != ((ENGINE_CONFIG *)g_gameInfo)->soundOff)
        changed = 1;
    if (_strcmpi(g_optionLanguageBuffer, ((ENGINE_CONFIG *)g_gameInfo)->language))
        changed = 1;
    ((MenuButton *)m_slots[13].m_widget)->SetEnabledState(changed);
    m_ui2d->ProcessEvent(&pt, 275, delta, 0);
    return 1;
}

// ref 0x10009C40 (slot 6)
int OptionsWindow::Input(int msg, int wParam, int lParam)
{
    POINT pt;
    GetMenuCursorPos(&pt);
    if (msg == WM_KEYDOWN && wParam == VK_ESCAPE)
        RequestScreenSwitch(0);
    m_ui2d->ProcessEvent(&pt, msg, wParam, lParam);
    return 1;
}

// ref 0x10009CA0
void __fastcall OptionsButtonNotify(MenuButton *button, OptionsWindow *window)
{
    BOOL clicked = button->m_clickCode == 1;
    int state = button->m_state;
    button->m_clickCode = 0;
    DrawImageClippedToSurface(window->m_screenSurface, window->m_backgroundSurface, &button->m_rect, 0, 0, 0);
    DrawImageAt(window->m_screenSurface, window->m_slots[button->m_id].m_surfaces[state], button->m_rect.left,
                button->m_rect.top, 1);
    if (clicked)
    {
        switch (button->m_id)
        {
            case 15:
            {
                ENGINE_CONFIG *game = (ENGINE_CONFIG *)g_vapi->GetGameConfig();
                if (game)
                {
                    game->changeFlags |= 3;
                    game->soundVolume = g_optionSoundVolume;
                    game->musicVolume = g_optionMusicVolume;
                    game->musicOff = g_optionMusicOff;
                    game->soundOff = g_optionSoundOff;
                }
                RequestScreenSwitch(0);
                break;
            }
            case 13:
                if (VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 3012, 5, 0, 0))
                {
                    g_messageBoxWindow->OpenDialog(window->m_screenSurface, window->m_applyText, 13, 3,
                                                   (int)OptionsApplyConfirm);
                }
                else
                {
                    g_vapi->ChangeMode(&g_optionSettings, 1);
                    g_soundApi->ControlMusic(0);
                    g_soundApi->ControlSound(0xFFFFFFFF, 0);
                }
                break;
            case 12:
                g_optionColorDepth = 16;
                break;
            case 14:
                RequestScreenSwitch(5);
                break;
            case 11:
                g_optionColorDepth = 32;
                break;
            default:
                break;
        }

        int nextId;
        if (button->m_id >= 16 && button->m_id < window->m_resolutionCount + 16)
        {
            ((MenuButton *)window->m_slots[button->m_id].m_widget)->SetActive(0);
            if (button->m_id - 16 >= window->m_resolutionCount - 1)
                nextId = 16;
            else
                nextId = button->m_id + 1;
            ((MenuButton *)window->m_slots[nextId].m_widget)->SetActive(1);
            g_optionWidth = window->m_resolutions[nextId - 16].width;
            g_optionHeight = window->m_resolutions[nextId - 16].height;
        }
        if (button->m_id >= 27 && button->m_id < window->m_languageCount + 27)
        {
            ((MenuButton *)window->m_slots[button->m_id].m_widget)->SetActive(0);
            if (button->m_id - 27 >= window->m_languageCount - 1)
                nextId = 27;
            else
                nextId = button->m_id + 1;
            ((MenuButton *)window->m_slots[nextId].m_widget)->SetActive(1);
            ENGINE_CONFIG *game = (ENGINE_CONFIG *)g_gameInfo;
            int languageIndex = nextId - 27;
            // Bits 2..4 of languageMask encode the selected language.
            game->languageMask &= ~MENU_LANGUAGE_MASK_CHOICES;
            if (languageIndex == 0)
                game->languageMask |= MENU_LANGUAGE_MASK_CHOICE_0;
            else if (languageIndex == 1)
                game->languageMask |= MENU_LANGUAGE_MASK_CHOICE_1;
            else if (languageIndex == 2)
                game->languageMask |= MENU_LANGUAGE_MASK_CHOICE_2;
        }
        if (button->m_id >= 60 && button->m_id < window->m_deviceCount + 60)
        {
            ((MenuButton *)window->m_slots[button->m_id].m_widget)->SetActive(0);
            if (button->m_id - 60 >= window->m_deviceCount - 1)
                nextId = 60;
            else
                nextId = button->m_id + 1;
            ((MenuButton *)window->m_slots[nextId].m_widget)->SetActive(1);
            g_optionDevice = nextId - 60;
        }
    }
    window->m_redraw = 1;
}

// ref 0x10009FE0
void __fastcall OptionsCheckNotify(MenuButton *button, OptionsWindow *window)
{
    BOOL clicked = button->m_clickCode == 1;
    if (clicked)
        window->m_toggle[button->m_id] = window->m_toggle[button->m_id] == 0;
    button->m_clickCode = 0;
    DrawImageClippedToSurface(window->m_screenSurface, window->m_backgroundSurface, &button->m_rect, 0, 0, 0);
    DrawImageAt(window->m_screenSurface, window->m_slots[button->m_id].m_surfaces[window->m_toggle[button->m_id]],
                button->m_rect.left, button->m_rect.top, 1);
    if (clicked)
    {
        switch (button->m_id)
        {
            case 7:
            {
                ENGINE_CONFIG *game = (ENGINE_CONFIG *)g_gameInfo;
                game->languageMask = (game->languageMask & ~0x20) | (window->m_toggle[7] == 0 ? 0x20 : 0);
                break;
            }
            case 5:
            {
                ENGINE_CONFIG *game = (ENGINE_CONFIG *)g_gameInfo;
                game->languageMask = (game->languageMask & ~1) | (window->m_toggle[5] == 0);
                break;
            }
            case 6:
            {
                ENGINE_CONFIG *game = (ENGINE_CONFIG *)g_gameInfo;
                game->languageMask = (game->languageMask & ~2) | (window->m_toggle[6] == 0 ? 2 : 0);
                break;
            }
            case 4:
            {
                g_optionTextureLow = window->m_toggle[4] == 0;
                ENGINE_CONFIG *game = (ENGINE_CONFIG *)g_vapi->GetGameConfig();
                g_gameInfo = game;
                if (game)
                    game->textureDetail = g_optionTextureLow;
                break;
            }
            case 0:
            {
                g_optionSoundOff = window->m_toggle[0] != 0;
                ENGINE_CONFIG *game = (ENGINE_CONFIG *)g_vapi->GetGameConfig();
                if (game)
                {
                    game->changeFlags |= 1;
                    game->soundVolume = g_optionSoundVolume;
                    game->musicVolume = g_optionMusicVolume;
                    game->musicOff = g_optionMusicOff;
                    game->soundOff = g_optionSoundOff;
                }
                break;
            }
            case 1:
            {
                g_optionMusicOff = window->m_toggle[1] != 0;
                ENGINE_CONFIG *game = (ENGINE_CONFIG *)g_vapi->GetGameConfig();
                if (game)
                {
                    game->changeFlags |= 2;
                    game->soundVolume = g_optionSoundVolume;
                    game->musicVolume = g_optionMusicVolume;
                    game->musicOff = g_optionMusicOff;
                    game->soundOff = g_optionSoundOff;
                }
                break;
            }
            case 2:
                g_optionAliasing = window->m_toggle[2] == 0;
                break;
            case 3:
                if (window->m_toggle[3] == 1)
                    g_optionSettings.windowMode |= 1;
                else
                    g_optionSettings.windowMode &= ~1;
                break;
        }
    }
    window->m_redraw = 1;
}

// ref 0x1000A250
void __fastcall OptionsSliderNotify(MenuButton *button, OptionsWindow *window)
{
    POINT pt;
    GetMenuCursorPos(&pt);
    int dragging = button->m_dragging;
    int state = button->m_state;
    button->m_clickCode = 0;
    if (dragging && (state == 2 || state == 1))
    {
        int x = pt.x - button->m_dragX;
        if (x < OptionsSlotView(&window->m_slots[button->m_id])->m_sliderRect.left)
            x = OptionsSlotView(&window->m_slots[button->m_id])->m_sliderRect.left;
        int maxX = OptionsSlotView(&window->m_slots[button->m_id])->m_sliderRect.right - window->m_sliderWidth;
        if (x > maxX)
            x = maxX;
        button->OffsetPosition(x, button->m_rect.top);
    }
    if (button->m_id == 8 && state == 2 && window->m_soundTest < 0)
    {
        window->m_soundTest = g_soundApi->PlaySoundByName(g_strVolumeTest, 0, 1);
    }
    if (!button->m_dragging && button->m_id == 8 && (state == 0 || state == 1))
    {
        if (window->m_soundTest >= 0)
        {
            g_soundApi->ControlSound(window->m_soundTest, 0);
            window->m_soundTest = -1;
        }
    }

    RECT rc = button->m_rect;
    rc.left = OptionsSlotView(&window->m_slots[button->m_id])->m_sliderRect.left;
    int offset = button->m_rect.left - OptionsSlotView(&window->m_slots[button->m_id])->m_sliderRect.left;
    rc.right = OptionsSlotView(&window->m_slots[button->m_id])->m_sliderRect.right + button->m_rect.right
               - button->m_rect.left;
    float width = window->m_polsunWidth;
    float fOffset = (float)offset;
    DrawImageClippedToSurface(window->m_screenSurface, window->m_backgroundSurface, &rc, 0, 0, 0);
    DrawImageAt(window->m_screenSurface, OptionsSlotView(&window->m_slots[button->m_id])->m_surfaces[state],
                button->m_rect.left, button->m_rect.top, 1);

    switch (button->m_id)
    {
        case 8:
        {
            g_optionSoundVolume = fOffset / width;
            ENGINE_CONFIG *game = (ENGINE_CONFIG *)g_vapi->GetGameConfig();
            if (game)
            {
                game->changeFlags |= 1;
                game->soundVolume = g_optionSoundVolume;
                game->musicVolume = g_optionMusicVolume;
                game->musicOff = g_optionMusicOff;
                game->soundOff = g_optionSoundOff;
            }
            break;
        }
        case 9:
        {
            g_optionMusicVolume = fOffset / width;
            ENGINE_CONFIG *game = (ENGINE_CONFIG *)g_vapi->GetGameConfig();
            if (game)
            {
                game->changeFlags |= 2;
                game->soundVolume = g_optionSoundVolume;
                game->musicVolume = g_optionMusicVolume;
                game->musicOff = g_optionMusicOff;
                game->soundOff = g_optionSoundOff;
            }
            break;
        }
        case 10:
        {
            g_optionFlags |= 4;
            g_optionGamma = (fOffset / width) * g_gammaRange + g_gammaMin;
            g_vapi->ChangeMode(&g_optionSettings, 0);
            g_optionFlags &= ~4;
            char Buffer[256];
            sprintf(Buffer, g_strFormatFloat2, g_optionGamma);
            window->m_gammaEdit->SetText(Buffer);
            break;
        }
        default:
            break;
    }
    window->m_redraw = 1;
}

// ref 0x1000A550
void __fastcall OptionsEditNotify(MenuTextPanel *edit, OptionsWindow *window)
{
    window->m_redraw = 1;
    DrawImageClippedToSurface(window->m_screenSurface, window->m_backgroundSurface, &edit->m_rect, 0, 0, 0);
    int lineHeight;
    int top = edit->m_rect.top;
    g_menuFont->MeasureText(edit->m_fontName, edit->m_fontSize, 1, g_strAbcd_5, 0, &lineHeight);
    int lines = edit->m_lineCount <= edit->m_visibleLines ? edit->m_lineCount : edit->m_visibleLines;
    int yOffset = (int)((edit->m_rect.bottom - lineHeight * lines - edit->m_rect.top) * 0.5f);
    char Destination[256];
    for (int i = edit->m_topLine; i < edit->m_topLine + edit->m_visibleLines; ++i)
    {
        if (i < edit->m_lineCount)
        {
            TEXT_LINE *line = &edit->m_lines[i];
            strncpy(Destination, line->start, line->count);
            Destination[line->count] = 0;
            int y = top + yOffset + lineHeight * (i - edit->m_topLine);
            MenuDrawText(g_menuFont, edit->m_fontName, edit->m_fontSize, window->m_screenSurface, edit->m_rect.left, y,
                         0, 1, edit->m_color, g_strFormatStr_9, Destination);
        }
    }
}

// ref 0x1000A690
void __fastcall OptionsApplyConfirm(int data, int button)
{
    switch (button)
    {
        case 1:
            if (data == 13)
            {
                g_vapi->ChangeMode(&g_optionSettings, 1);
                g_soundApi->ControlMusic(0);
                g_soundApi->ControlSound(0xFFFFFFFF, 0);
            }
            break;
        default:
            break;
    }
    g_optionsWindow->m_refresh = 1;
}
