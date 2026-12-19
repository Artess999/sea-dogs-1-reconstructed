#ifndef _MENU_W_OPTIONS_H_
#define _MENU_W_OPTIONS_H_

#include "MENU.h"
#include "MENU_ui.h"

// One selectable resolution preset in OptionsWindow::m_resolutions.
struct MENU_RESOLUTION_PRESET
{
    int  width;                 // +0x00
    int  height;                // +0x04
    char name[16];              // +0x08 e.g. "640x480"
};                              // size 0x18

// Typed view of the 0xE4-byte engine settings block copied by
// OptionsWindow::Create (reference 0x1001EDF8 and 0x1001EC00).
struct MENU_GAME_SETTINGS
{
    dword flags;                // +0x00 bit0 windowed
    int   width;                // +0x04 reference 0x1001EDFC
    int   height;               // +0x08 reference 0x1001EE00
    int   colorDepth;           // +0x0C reference 0x1001EE04 (32/16)
    int   device;               // +0x10 reference 0x1001EE08
    int   aliasing;             // +0x14 reference 0x1001EE0C
    dword unk_18;               // +0x18
    int   soundOn;              // +0x1C reference 0x1001EE14
    int   musicOn;              // +0x20 reference 0x1001EE18
    float soundVolume;          // +0x24 reference 0x1001EE1C
    float musicVolume;          // +0x28 reference 0x1001EE20
    dword unk_2C[16];           // +0x2C .. +0x6B
    dword flags6C;              // +0x6C reference 0x1001EE64
    float gamma;                // +0x70 reference 0x1001EE68
    char  language[36];         // +0x74 .. +0x97 reference String1[36]
    dword textureLow;           // +0x98 reference 0x1001EE90
    dword unk_9C[3];            // +0x9C .. +0xA7
    dword languageMask;         // +0xA8 reference 0x1001EEA0
    dword unk_AC[14];           // +0xAC .. +0xE3
};                              // size 0xE4

// Typed view of MENU_UI_SLOT that names the slider track rectangle stored in
// the slot tail for the three slider buttons (reference +0x1BC..+0x1CB).
struct MENU_OPTION_SLOT_VIEW
{
    char m_text[0x80];          // +0x000
    char m_text1[0x100];        // +0x080
    int  m_x;                   // +0x180
    int  m_y;                   // +0x184
    int  m_188[2];              // +0x188
    int  m_type;                // +0x190
    dword m_surfaces[4];        // +0x194
    dword unk_1A4[6];           // +0x1A4 .. +0x1BB
    RECT m_sliderRect;          // +0x1BC .. +0x1CB
    MenuButton * m_widget;      // +0x1CC
};                              // size 0x1D0

inline MENU_OPTION_SLOT_VIEW * OptionsSlotView(MENU_UI_SLOT * slot)
{
    return reinterpret_cast<MENU_OPTION_SLOT_VIEW *>(slot);
}

// Module globals beyond MENU.h / 0_globals.cpp (defined in data_options.cpp).
extern MENU_GAME_SETTINGS dword_1001EDF8;
extern MENU_GAME_SETTINGS unk_1001EC00;
extern char unk_1001F7D4[4];
extern char unk_1001F7D8[4];
extern char unk_1001F7DC[4];

// ---------------------------------------------------------------------------
// Options window (0x127DC bytes, reference vtable 0x1001A288).
// ---------------------------------------------------------------------------
class OptionsWindow : public MenuWindowBase
{
public:
    OptionsWindow();                            // 0x10008C90
    ~OptionsWindow();                           // 0x10008DD0

    virtual int Create();                       // slot 0  0x10008E00
    virtual void Show();                        // slot 1  0x100099F0
    virtual int Update();                       // slot 4  0x10009AE0
    virtual int MouseMove(int a2);              // slot 5  0x10009B40
    virtual int Input(int a2, int a3, int a4);  // slot 6  0x10009C40
    MENU_RESOLUTION_PRESET m_resolutions[10]; // +0x060 .. +0x14F
    int m_resolutionCount;                    // +0x150
    MENU_UI_SLOT m_slots[92];                 // +0x154 .. +0xA813 ids 0..91
    MENU_UI_SLOT m_titleSlots[64];            // +0xA814 .. +0x11C13 title%d descriptors
    Menu2D * m_2d;                            // +0x11C14 overlay manager
    dword unk_11C18;                          // +0x11C18 (not referenced by methods)
    int m_toggle[8];                          // +0x11C1C .. +0x11C3B check states
    byte unk_11C3C[0x150];                    // +0x11C3C .. +0x11D8B (not referenced)
    int m_soundTest;                          // +0x11D8C "volume_test" sound handle (-1)
    int m_sliderWidth;                        // +0x11D90 slider track surface width
    char m_applyText[0x200];                  // +0x11D94 .. +0x11F93 "t_Apply" text
    char m_languages[32][64];                 // +0x11F94 .. +0x12793 "t_GameType" entries
    int m_languageCount;                      // +0x12794
    int m_deviceCount;                        // +0x12798
    float m_polsunWidth;                      // +0x1279C slider track width
    float m_polsunHeight;                     // +0x127A0 left slider track height
    dword unk_127A4;                          // +0x127A4 (not referenced)
    POINT m_pointPolsunRight;                 // +0x127A8 "p_polsun_right"
    POINT m_pointPolsunLeft;                  // +0x127B0 "p_polsun_left"
    RECT m_rectPolsunLeft;                    // +0x127B8 "rect_polsun_left"
    RECT m_rectPolsunRight;                   // +0x127C8 "rect_polsun_right"
    MenuTextPanel * m_gammaEdit;              // +0x127D8 "EditGamma" text panel
};                                            // size 0x127DC

// 0x10009CA0 button notification callback.
int __fastcall OptionsButtonNotify(MenuButton * button, OptionsWindow * window);
// 0x10009FE0 checkbox notification callback.
int __fastcall OptionsCheckNotify(MenuButton * button, OptionsWindow * window);
// 0x1000A250 slider drag notification callback.
int __fastcall OptionsSliderNotify(MenuButton * button, OptionsWindow * window);
// 0x1000A550 EditGamma render callback.
int __fastcall OptionsEditNotify(MenuTextPanel * edit, OptionsWindow * window);
// 0x1000A690 apply-settings confirmation callback.
void __fastcall OptionsApplyConfirm(int a1, int a2);

#endif
