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

// IDA names for fields of the 0xE4-byte settings block at dword_1001EDF8.
// The shared definitions in 0_globals.cpp cover the same reference addresses;
// inside this unit they name the corresponding struct fields.
#define dword_1001EDFC dword_1001EDF8.width
#define dword_1001EE00 dword_1001EDF8.height
#define dword_1001EE04 dword_1001EDF8.colorDepth
#define dword_1001EE08 dword_1001EDF8.device
#define dword_1001EE0C dword_1001EDF8.aliasing
#define dword_1001EE14 dword_1001EDF8.soundOn
#define dword_1001EE18 dword_1001EDF8.musicOn
#define flt_1001EE1C dword_1001EDF8.soundVolume
#define flt_1001EE20 dword_1001EDF8.musicVolume
#define dword_1001EE64 dword_1001EDF8.flags6C
#define flt_1001EE68 dword_1001EDF8.gamma
#define String1 dword_1001EDF8.language
#define dword_1001EE90 dword_1001EDF8.textureLow
#define dword_1001EEA0 dword_1001EDF8.languageMask

// ---------------------------------------------------------------------------
// Options screen (vtable 0x1001A288, 0x127DC bytes).
// ---------------------------------------------------------------------------

// ref 0x10008C90
OptionsWindow::OptionsWindow()
{
    m_2d = 0;
    m_resolutions[0].width = 640;
    m_resolutions[0].height = 480;
    strcpy(m_resolutions[0].name, a640x480);
    m_resolutions[1].width = 800;
    m_resolutions[1].height = 600;
    strcpy(m_resolutions[1].name, a800x600);
    m_resolutions[2].width = 1024;
    m_resolutions[2].height = 768;
    strcpy(m_resolutions[2].name, a1024x768);
    m_resolutions[3].width = 1280;
    m_resolutions[3].height = 1024;
    strcpy(m_resolutions[3].name, a1280x1024);
    m_resolutionCount = 4;
}

// ref 0x10008DD0
OptionsWindow::~OptionsWindow()
{
    Menu2D * d = m_2d;
    if (d)
    {
        d->~Menu2D();
        operator delete(d);
    }
}

// ref 0x10008E00 (slot 0)
int OptionsWindow::Create()
{
    m_2d = new Menu2D(dword_1001F768, 0);
    m_004 = sub_10011AA0(lpFileName->GetKey(aOptions, aBackground_4),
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
    m_soundTest = -1;
    memcpy(&dword_1001EDF8, dword_1001F768->v31(), 0xE4);
    memcpy(&unk_1001EC00, dword_1001F768->v31(), 0xE4);

    m_toggle[1] = dword_1001EE18 != 0;
    m_toggle[0] = dword_1001EE14 != 0;
    m_toggle[4] = dword_1001EE90 != 1;
    m_toggle[2] = dword_1001EE0C == 0;
    m_toggle[3] = dword_1001EDF8.flags & 1;
    dword inv = ~dword_1001EEA0;
    m_toggle[5] = inv & 1;
    m_toggle[6] = (inv >> 1) & 1;
    m_toggle[7] = (inv >> 5) & 1;

    sub_100072E0(aOptions_0, aLbSoundon, m_004, 0, m_toggle[0], 15,
                 (int)OptionsCheckNotify, (int)this, &m_slots[0], m_2d);
    sub_100072E0(aOptions_1, aLbMusicon, m_004, 1, m_toggle[1], 15,
                 (int)OptionsCheckNotify, (int)this, &m_slots[1], m_2d);
    sub_100072E0(aOptions_2, aLbAliasing, m_004, 2, m_toggle[2], 15,
                 (int)OptionsCheckNotify, (int)this, &m_slots[2], m_2d);
    sub_100072E0(aOptions_3, aLbWindowed, m_004, 3, m_toggle[3], 15,
                 (int)OptionsCheckNotify, (int)this, &m_slots[3], m_2d);
    sub_100072E0(aOptions_4, aLbTexturelow, m_004, 4, m_toggle[4], 15,
                 (int)OptionsCheckNotify, (int)this, &m_slots[4], m_2d);
    sub_100072E0(aOptions_5, aLbSwapmousex, m_004, 5, m_toggle[5], 15,
                 (int)OptionsCheckNotify, (int)this, &m_slots[5], m_2d);
    sub_100072E0(aOptions_6, aLbSwapmousey, m_004, 6, m_toggle[6], 15,
                 (int)OptionsCheckNotify, (int)this, &m_slots[6], m_2d);
    sub_100072E0(aOptions_7, aLbAutosave, m_004, 7, m_toggle[7], 15,
                 (int)OptionsCheckNotify, (int)this, &m_slots[7], m_2d);

    ((MenuButton *)m_slots[3].m_widget)->SetText(aChange);
    ((MenuButton *)m_slots[2].m_widget)->SetText(aChange_0);
    ((MenuButton *)m_slots[1].m_widget)->SetText(aChange_1);
    ((MenuButton *)m_slots[0].m_widget)->SetText(aChange_2);
    ((MenuButton *)m_slots[4].m_widget)->SetText(aChange_3);

    sub_100072E0(aOptions_8, aLb16bit, m_004, 11, 0, 15,
                 (int)OptionsButtonNotify, (int)this, &m_slots[11], m_2d);
    sub_100072E0(aOptions_9, aLb32bit, m_004, 12, 0, 15,
                 (int)OptionsButtonNotify, (int)this, &m_slots[12], m_2d);
    ((MenuButton *)m_slots[11].m_widget)->SetActive(0);
    ((MenuButton *)m_slots[12].m_widget)->SetActive(0);
    ((MenuButton *)m_slots[11].m_widget)->SetText(aChange_4);
    ((MenuButton *)m_slots[12].m_widget)->SetText(aChange_5);

    sub_100072E0(aOptions_10, aLbSoundpos, m_004, 8, 0, 15,
                 (int)OptionsSliderNotify, (int)this, &m_slots[8], m_2d);
    sub_100072E0(aOptions_11, aLbMusicpos, m_004, 9, 0, 15,
                 (int)OptionsSliderNotify, (int)this, &m_slots[9], m_2d);
    sub_100072E0(aOptions_12, aLbGamma, m_004, 10, 0, 15,
                 (int)OptionsSliderNotify, (int)this, &m_slots[10], m_2d);

    ((MenuButton *)m_slots[8].m_widget)->SetText(unk_1001F7D4);
    ((MenuButton *)m_slots[9].m_widget)->SetText(unk_1001F7D8);
    ((MenuButton *)m_slots[10].m_widget)->SetText(unk_1001F7DC);

    RECT sliderSurfaceRect;
    UI_BUTTON_STATE * soundButtonState =
        (UI_BUTTON_STATE *)m_slots[8].m_widget;
    dword_1001F770->v07(soundButtonState->surfaces[0], &sliderSurfaceRect);
    m_sliderWidth = sliderSurfaceRect.right - sliderSurfaceRect.left;
    lpFileName->GetInt(aOptions_13, aRectPolsunLeft,
                       (int *)&m_rectPolsunLeft);
    lpFileName->GetInt(aOptions_14, aRectPolsunRigh,
                       (int *)&m_rectPolsunRight);
    lpFileName->GetPoint(aOptions_15, aPPolsunLeft,
                         (int *)&m_pointPolsunLeft,
                         flt_1001F2DC, flt_1001F320);
    lpFileName->GetPoint(aOptions_16, aPPolsunRight,
                         (int *)&m_pointPolsunRight,
                         flt_1001F2DC, flt_1001F320);
    int polsunImage = sub_10011B50(
        lpFileName->GetKey(aOptions_17, aPolsunSprite), ReturnedString);
    m_polsunHeight = (float)(m_rectPolsunLeft.bottom -
                             m_rectPolsunLeft.top);
    m_polsunWidth = (float)(m_rectPolsunLeft.right - m_sliderWidth -
                            m_rectPolsunLeft.left);
    OffsetRect(&m_rectPolsunLeft,
               (int)(m_pointPolsunLeft.x -
                     m_polsunWidth * flt_1001A19C),
               (int)(m_pointPolsunLeft.y -
                     m_polsunHeight * flt_1001A19C));
    OffsetRect(&m_rectPolsunRight,
               (int)(m_pointPolsunRight.x -
                     m_polsunWidth * flt_1001A19C),
               (int)(m_pointPolsunRight.y -
                     m_polsunHeight * flt_1001A19C));

    MenuButton * soundPos = (MenuButton *)m_slots[8].m_widget;
    soundPos->OffsetPosition(
        (int)(flt_1001EE1C * m_polsunWidth + m_rectPolsunLeft.left),
        soundPos->m_rect.top);
    sub_10012060(m_004, polsunImage, m_rectPolsunLeft.left,
                 soundPos->m_rect.top, 1);

    MenuButton * musicPos = (MenuButton *)m_slots[9].m_widget;
    musicPos->OffsetPosition(
        (int)(flt_1001EE20 * m_polsunWidth + m_rectPolsunLeft.left),
        musicPos->m_rect.top);
    sub_10012060(m_004, polsunImage, m_rectPolsunLeft.left,
                 musicPos->m_rect.top, 1);

    MenuButton * gammaSlider = (MenuButton *)m_slots[10].m_widget;
    gammaSlider->OffsetPosition(
        (int)((flt_1001EE68 - flt_1001A2B4) * m_polsunWidth *
              flt_1001A2B0 + m_rectPolsunRight.left),
        gammaSlider->m_rect.top);
    sub_10012060(m_004, polsunImage, m_rectPolsunRight.left,
                 gammaSlider->m_rect.top, 1);

    OptionsSlotView(&m_slots[8])->m_sliderRect = m_rectPolsunLeft;
    OptionsSlotView(&m_slots[9])->m_sliderRect = m_rectPolsunLeft;
    OptionsSlotView(&m_slots[10])->m_sliderRect = m_rectPolsunRight;

    for (int i = 0; i < m_resolutionCount; ++i)
    {
        strcpy(m_slots[16 + i].m_text1, m_resolutions[i].name);
        sub_100072E0(aOptions_18, aLbResolution, m_004, i + 16,
                     0x80000, 15, (int)OptionsButtonNotify, (int)this,
                     &m_slots[16 + i], m_2d);
        ((MenuButton *)m_slots[16 + i].m_widget)->SetActive(
            dword_1001EDFC == m_resolutions[i].width);
        ((MenuButton *)m_slots[16 + i].m_widget)->SetText(aChange_6);
    }

    sub_100072E0(aOptions_19, aLbApply, m_004, 13, 0, 15,
                 (int)OptionsButtonNotify, (int)this, &m_slots[13], m_2d);
    sub_100072E0(aOptions_20, aLbExit_2, m_004, 15, 0, 15,
                 (int)OptionsButtonNotify, (int)this, &m_slots[15], m_2d);
    sub_100072E0(aOptions_21, aLbControls, m_004, 14, 0, 15,
                 (int)OptionsButtonNotify, (int)this, &m_slots[14], m_2d);

    char Buffer[256];
    int index = 0;
    MENU_UI_SLOT * title = &m_titleSlots[0];
    do
    {
        sprintf(Buffer, aTitleD_3, index);
        if (!sub_10006630(aOptions_22, Buffer, m_004, title))
            break;
        ++index;
        ++title;
    }
    while (index < 0x40);

    sub_10005F00(aOptions_23, aVignetteSound, m_004);
    sub_10005F00(aOptions_24, aVignetteMusic, m_004);
    sub_10006000(aOptions_25, aRamka_1, -1, 0, 0, m_004, 0);

    m_gammaEdit = (MenuTextPanel *)sub_10006A40(
        aOptions_26, aEditgamma, m_004, 0, (int)OptionsEditNotify,
        (int)this, m_2d);

    const char * language = lpFileName->GetKeyByName(aTGametype);
    m_languageCount = 0;
    for (; language != 0; ++m_languageCount)
    {
        if (!strlen(language))
            break;
        language = sub_10011CA0(language, m_languages[m_languageCount],
                                asc_1001C2B8);
    }

    dword_1001F4A4 = dword_1001F768->v31();
    int selected = 0;
    for (int langIdx = 0; langIdx < m_languageCount; ++langIdx)
    {
        strcpy(m_slots[27 + langIdx].m_text1, m_languages[langIdx]);
        sub_100072E0(aOptions_27, aLbLanguages, m_004, langIdx + 27,
                     0x80000, 15, (int)OptionsButtonNotify, (int)this,
                     &m_slots[27 + langIdx], m_2d);
        int active = 0;
        if (langIdx == 0)
        {
            if (dword_1001EEA0 & 4)
            {
                active = 1;
                selected = 1;
            }
        }
        else if (langIdx == 1)
        {
            if (dword_1001EEA0 & 8)
            {
                active = 1;
                selected = 1;
            }
        }
        else if (langIdx == 2)
        {
            if (dword_1001EEA0 & 0x10)
            {
                active = 1;
                selected = 1;
            }
            else if (!selected)
            {
                dword_1001EEA0 |= 0x10;
                active = 1;
                ((MENU_GAME_SETTINGS *)dword_1001F4A4)->languageMask =
                    dword_1001EEA0;
            }
        }
        ((MenuButton *)m_slots[27 + langIdx].m_widget)->SetActive(active);
        ((MenuButton *)m_slots[27 + langIdx].m_widget)->SetText(aChange_7);
    }

    m_deviceCount = VAPI_EVENT_OF(dword_1001F76C)(dword_1001F76C, 44, 2,
                                                0, 0);
    if (m_deviceCount > 0)
    {
        for (int i = 0; i < m_deviceCount; ++i)
        {
            const char * deviceName = (const char *)
                VAPI_EVENT_OF(dword_1001F76C)(dword_1001F76C, 43, 2, 0,
                                            asc_1001C2DC, i);
            strcpy(m_slots[60 + i].m_text1, deviceName);
            sub_100072E0(aOptions_28, aLbDevices, m_004, i + 60,
                         0x80000, 15, (int)OptionsButtonNotify, (int)this,
                         &m_slots[60 + i], m_2d);
            ((MenuButton *)m_slots[60 + i].m_widget)->SetActive(0);
            ((MenuButton *)m_slots[60 + i].m_widget)->SetText(aChange_8);
        }
    }
    return (int)lpFileName->GetKeyCopy(aOptions_29, aTApply, m_applyText);
}

// ref 0x100099F0 (slot 1)
void OptionsWindow::Show()
{
    if (!m_010)
    {
        Create();
        m_010 = 1;
    }
    sub_10012060(m_008, m_004, 0, 0, 0);
    int device = ((MENU_GAME_SETTINGS *)dword_1001F4A4)->device;
    int index;
    if (device >= m_deviceCount)
        index = 0;
    else
        index = device + 60;
    ((MenuButton *)m_slots[index].m_widget)->SetActive(1);
    dword_1001EE64 |= 4;
    dword_1001F768->v32(&dword_1001EDF8, 0);
    dword_1001EE64 &= ~4;
    char Buffer[256];
    sprintf(Buffer, a2f, flt_1001EE68);
    m_gammaEdit->SetText(Buffer);
    m_2d->SetModal(0);
    m_2d->Reset();
    m_038 = 1;
}


// ref 0x10009AE0 (slot 4)
int OptionsWindow::Update()
{
    if (m_03C)
    {
        sub_10012060(m_008, m_004, 0, 0, 0);
        m_2d->Reset();
        m_03C = 0;
        m_038 = 1;
    }
    if (m_038)
        sub_10011FD0(m_008, m_018, m_01C, 0);
    m_038 = 0;
    return 1;
}

// ref 0x10009B40 (slot 5)
int OptionsWindow::MouseMove(int a2)
{
    POINT pt;
    sub_10011960(&pt);
    MENU_GAME_SETTINGS * game =
        (MENU_GAME_SETTINGS *)dword_1001F768->v31();
    dword_1001F4A4 = game;
    int changed = game->width != dword_1001EDFC;
    if (game->device != dword_1001EE08)
        changed = 1;
    if (((byte)game->flags ^ (byte)dword_1001EDF8.flags) & 1)
        changed = 1;
    if (game->colorDepth != dword_1001EE04)
        changed = 1;
    if (game->aliasing != dword_1001EE0C)
        changed = 1;
    if (game->musicOn != dword_1001EE18)
        changed = 1;
    if (game->soundOn != dword_1001EE14)
        changed = 1;
    if (_strcmpi(String1, game->language))
        changed = 1;
    ((MenuButton *)m_slots[13].m_widget)->SetEnabledState(changed);
    m_2d->ProcessEvent(&pt, 275, a2, 0);
    return 1;
}

// ref 0x10009C40 (slot 6)
int OptionsWindow::Input(int a2, int a3, int a4)
{
    POINT pt;
    sub_10011960(&pt);
    if (a2 == 256 && a3 == 27)
        sub_100060F0(0);
    m_2d->ProcessEvent(&pt, a2, a3, a4);
    return 1;
}


// ref 0x10009CA0
int __fastcall OptionsButtonNotify(MenuButton * button, OptionsWindow * window)
{
    BOOL clicked = button->m_24 == 1;
    int state = button->m_20;
    button->m_24 = 0;
    sub_10012240(window->m_008, window->m_004, &button->m_rect, 0, 0, 0);
    sub_10012060(window->m_008,
                 window->m_slots[button->m_1C].m_surfaces[state],
                 button->m_rect.left, button->m_rect.top, 1);
    if (clicked)
    {
        switch (button->m_1C)
        {
        case 11:
            dword_1001EE04 = 32;
            break;
        case 12:
            dword_1001EE04 = 16;
            break;
        case 13:
            if (VAPI_EVENT_OF(dword_1001F76C)(dword_1001F76C, 3012, 5, 0, 0))
            {
                dword_1001F79C->OpenDialog(window->m_008,
                                           window->m_applyText,
                                           13, 3,
                                           (int)OptionsApplyConfirm);
            }
            else
            {
                dword_1001F768->v32(&dword_1001EDF8, 1);
                dword_1001F774->v06(0);
                dword_1001F774->v03((dword)-1, 0);
            }
            break;
        case 14:
            sub_100060F0(5);
            break;
        case 15:
        {
            MENU_GAME_SETTINGS * game =
                (MENU_GAME_SETTINGS *)dword_1001F768->v31();
            if (game)
            {
                game->flags6C |= 3;
                game->musicVolume = flt_1001EE20;
                game->soundOn = dword_1001EE14;
                game->soundVolume = flt_1001EE1C;
                game->musicOn = dword_1001EE18;
            }
            sub_100060F0(0);
            break;
        }
        default:
            break;
        }

        int id = button->m_1C;
        if (id >= 16 && id < window->m_resolutionCount + 16)
        {
            ((MenuButton *)window->m_slots[id].m_widget)->SetActive(0);
            int nextId;
            if (id - 16 < window->m_resolutionCount - 1)
                nextId = id + 1;
            else
                nextId = 16;
            ((MenuButton *)window->m_slots[nextId].m_widget)->SetActive(1);
            dword_1001EDFC = window->m_resolutions[nextId - 16].width;
            dword_1001EE00 = window->m_resolutions[nextId - 16].height;
        }
        if (id >= 27 && id < window->m_languageCount + 27)
        {
            ((MenuButton *)window->m_slots[id].m_widget)->SetActive(0);
            int nextId;
            if (id - 27 < window->m_languageCount - 1)
                nextId = id + 1;
            else
                nextId = 27;
            ((MenuButton *)window->m_slots[nextId].m_widget)->SetActive(1);
            MENU_GAME_SETTINGS * game =
                (MENU_GAME_SETTINGS *)dword_1001F4A4;
            dword mask = game->languageMask & ~0x1C;
            if (nextId == 27)
                mask |= 4;
            else if (nextId == 28)
                mask |= 8;
            else if (nextId == 29)
                mask |= 0x10;
            game->languageMask = mask;
        }
        if (id >= 60 && id < window->m_deviceCount + 60)
        {
            ((MenuButton *)window->m_slots[id].m_widget)->SetActive(0);
            int nextId;
            if (id - 60 < window->m_deviceCount - 1)
                nextId = id + 1;
            else
                nextId = 60;
            ((MenuButton *)window->m_slots[nextId].m_widget)->SetActive(1);
            dword_1001EE08 = nextId - 60;
        }
    }
    window->m_038 = 1;
    return 0;
}

// ref 0x10009FE0
int __fastcall OptionsCheckNotify(MenuButton * button, OptionsWindow * window)
{
    BOOL clicked = button->m_24 == 1;
    if (clicked)
    {
        int id = button->m_1C;
        window->m_toggle[id] = window->m_toggle[id] == 0;
    }
    button->m_24 = 0;
    sub_10012240(window->m_008, window->m_004, &button->m_rect, 0, 0, 0);
    int id = button->m_1C;
    sub_10012060(window->m_008,
                 window->m_slots[id].m_surfaces[window->m_toggle[id]],
                 button->m_rect.left, button->m_rect.top, 1);
    if (clicked)
    {
        switch (id)
        {
        case 0:
        {
            dword_1001EE14 = window->m_toggle[0] != 0;
            MENU_GAME_SETTINGS * game =
                (MENU_GAME_SETTINGS *)dword_1001F768->v31();
            if (game)
            {
                game->flags6C |= 1;
                game->musicVolume = flt_1001EE20;
                game->soundVolume = flt_1001EE1C;
                game->soundOn = dword_1001EE14;
                game->musicOn = dword_1001EE18;
            }
            break;
        }
        case 1:
        {
            dword_1001EE18 = window->m_toggle[1] != 0;
            MENU_GAME_SETTINGS * game =
                (MENU_GAME_SETTINGS *)dword_1001F768->v31();
            if (game)
            {
                game->flags6C |= 2;
                game->musicVolume = flt_1001EE20;
                game->soundVolume = flt_1001EE1C;
                game->soundOn = dword_1001EE14;
                game->musicOn = dword_1001EE18;
            }
            break;
        }
        case 2:
            dword_1001EE0C = window->m_toggle[2] == 0;
            break;
        case 3:
            if (window->m_toggle[3] == 1)
                dword_1001EDF8.flags |= 1;
            else
                dword_1001EDF8.flags &= ~1;
            break;
        case 4:
        {
            dword_1001EE90 = window->m_toggle[4] == 0;
            MENU_GAME_SETTINGS * game =
                (MENU_GAME_SETTINGS *)dword_1001F768->v31();
            dword_1001F4A4 = game;
            if (game)
                game->textureLow = dword_1001EE90;
            break;
        }
        case 5:
        {
            MENU_GAME_SETTINGS * game =
                (MENU_GAME_SETTINGS *)dword_1001F4A4;
            dword mask = game->languageMask & ~1;
            if (window->m_toggle[5] == 0)
                mask |= 1;
            game->languageMask = mask;
            break;
        }
        case 6:
        {
            MENU_GAME_SETTINGS * game =
                (MENU_GAME_SETTINGS *)dword_1001F4A4;
            dword mask = game->languageMask & ~2;
            if (window->m_toggle[6] == 0)
                mask |= 2;
            game->languageMask = mask;
            break;
        }
        case 7:
        {
            MENU_GAME_SETTINGS * game =
                (MENU_GAME_SETTINGS *)dword_1001F4A4;
            dword mask = game->languageMask & ~0x20;
            if (window->m_toggle[7] == 0)
                mask |= 0x20;
            game->languageMask = mask;
            break;
        }
        default:
            break;
        }
    }
    window->m_038 = 1;
    return 0;
}

// ref 0x1000A250
int __fastcall OptionsSliderNotify(MenuButton * button, OptionsWindow * window)
{
    POINT pt;
    sub_10011960(&pt);
    int dragging = button->m_dragging;
    int state = button->m_20;
    button->m_24 = 0;
    if (dragging && (state == 2 || state == 1))
    {
        int x = pt.x - button->m_dragX;
        MENU_OPTION_SLOT_VIEW * slot =
            OptionsSlotView(&window->m_slots[button->m_1C]);
        if (x < slot->m_sliderRect.left)
            x = slot->m_sliderRect.left;
        int maxX = slot->m_sliderRect.right - window->m_sliderWidth;
        if (x > maxX)
            x = maxX;
        button->OffsetPosition(x, button->m_rect.top);
    }
    if (button->m_1C == 8 && state == 2 && window->m_soundTest < 0)
    {
        window->m_soundTest =
            dword_1001F774->v01(aVolumeTest, 0, 1);
    }
    if (!button->m_dragging && button->m_1C == 8 && state <= 1)
    {
        if (window->m_soundTest >= 0)
        {
            dword_1001F774->v03(window->m_soundTest, 0);
            window->m_soundTest = -1;
        }
    }

    int id = button->m_1C;
    MENU_OPTION_SLOT_VIEW * slot = OptionsSlotView(&window->m_slots[id]);
    RECT rc = button->m_rect;
    rc.left = slot->m_sliderRect.left;
    int offset = button->m_rect.left - slot->m_sliderRect.left;
    rc.right = slot->m_sliderRect.right + button->m_rect.right -
               button->m_rect.left;
    sub_10012240(window->m_008, window->m_004, &rc, 0, 0, 0);
    sub_10012060(window->m_008, slot->m_surfaces[state],
                 button->m_rect.left, button->m_rect.top, 1);

    switch (id - 8)
    {
    case 0:
    {
        flt_1001EE1C = (float)offset / window->m_polsunWidth;
        MENU_GAME_SETTINGS * game =
            (MENU_GAME_SETTINGS *)dword_1001F768->v31();
        if (game)
        {
            game->flags6C |= 1;
            game->soundVolume = flt_1001EE1C;
            game->musicVolume = flt_1001EE20;
            game->musicOn = dword_1001EE18;
            game->soundOn = dword_1001EE14;
        }
        break;
    }
    case 1:
    {
        flt_1001EE20 = (float)offset / window->m_polsunWidth;
        MENU_GAME_SETTINGS * game =
            (MENU_GAME_SETTINGS *)dword_1001F768->v31();
        if (game)
        {
            game->flags6C |= 2;
            game->musicVolume = flt_1001EE20;
            game->soundVolume = flt_1001EE1C;
            game->musicOn = dword_1001EE18;
            game->soundOn = dword_1001EE14;
        }
        break;
    }
    case 2:
    {
        dword_1001EE64 |= 4;
        flt_1001EE68 = ((float)offset / window->m_polsunWidth) *
                       flt_1001A2B8 + flt_1001A2B4;
        dword_1001F768->v32(&dword_1001EDF8, 0);
        dword_1001EE64 &= ~4;
        char Buffer[256];
        sprintf(Buffer, a2f, flt_1001EE68);
        window->m_gammaEdit->SetText(Buffer);
        break;
    }
    default:
        break;
    }
    window->m_038 = 1;
    return 0;
}

// ref 0x1000A550
int __fastcall OptionsEditNotify(MenuTextPanel * edit, OptionsWindow * window)
{
    window->m_038 = 1;
    sub_10012240(window->m_008, window->m_004, &edit->m_rect, 0, 0, 0);
    int lineHeight = 0;
    int top = edit->m_rect.top;
    ArgList->MeasureText(edit->m_fontName, edit->m_fontSize, 1, aAbcd_2,
                         0, &lineHeight);
    int lines = edit->m_lineCount;
    if (lines > edit->m_visibleLines)
        lines = edit->m_visibleLines;
    int yOffset = (int)((edit->m_rect.bottom -
                         lineHeight * lines -
                         edit->m_rect.top) * flt_1001A19C);
    char Destination[256];
    for (int i = edit->m_topLine;
         i < edit->m_topLine + edit->m_visibleLines; ++i)
    {
        if (i < edit->m_lineCount)
        {
            TEXT_LINE * line = &edit->m_lines[i];
            strncpy(Destination, line->start, line->count);
            Destination[line->count] = 0;
            int y = top + yOffset +
                    lineHeight * (i - edit->m_topLine);
            MenuDrawText(ArgList, edit->m_fontName, edit->m_fontSize,
                         window->m_008, edit->m_rect.left, y, 0, 1,
                         edit->m_color, aS_3, Destination);
        }
    }
    return 0;
}

// ref 0x1000A690
void __fastcall OptionsApplyConfirm(int a1, int a2)
{
    if (a2 == 1 && a1 == 13)
    {
        dword_1001F768->v32(&dword_1001EDF8, 1);
        dword_1001F774->v06(0);
        dword_1001F774->v03((dword)-1, 0);
    }
    dword_1001F78C->m_03C = 1;
}
