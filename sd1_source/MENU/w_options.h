#ifndef _MENU_W_OPTIONS_H_
#define _MENU_W_OPTIONS_H_

#include "MENU.h"
#include "MENU_ui.h"

struct MENU_RESOLUTION_PRESET
{
    int width;
    int height;
    char name[16];
};

struct MENU_OPTION_SLOT_VIEW
{
    char m_text[0x80];
    char m_text1[0x100];
    int m_x;
    int m_y;
    int unk_188[2];
    int m_type;
    int m_surfaces[4];
    dword unk_1A4[6];
    RECT m_sliderRect;
    CButton *m_widget;
};

inline MENU_OPTION_SLOT_VIEW *OptionsSlotView(MENU_UI_SLOT *slot)
{
    return reinterpret_cast<MENU_OPTION_SLOT_VIEW *>(slot);
}

extern ENGINE_CONFIG g_optionSettings;
extern ENGINE_CONFIG g_optionBackupSettings;
extern char g_soundSliderLabel[4];
extern char g_musicSliderLabel[4];
extern char g_gammaSliderLabel[4];

class OptionsWindow : public UI_WINDOW_BASE
{
public:
    OptionsWindow();
    ~OptionsWindow();

    virtual void Create();
    virtual void Show();
    virtual int Update();
    virtual int MouseMove(int delta);
    virtual int Input(int msg, int wParam, int lParam);
    MENU_RESOLUTION_PRESET m_resolutions[10];
    int m_resolutionCount;
    MENU_UI_SLOT m_slots[92];
    MENU_UI_SLOT m_titleSlots[64];
    UI_2D *m_ui2d;
    dword unk_11C18;
    int m_toggle[8];
    byte unk_11C3C[0x150];
    int m_soundTest;
    int m_sliderWidth;
    char m_applyText[0x200];
    char m_languages[32][64];
    int m_languageCount;
    int m_deviceCount;
    float m_polsunWidth;
    float m_polsunHeight;
    dword unk_127A4;
    POINT m_pointPolsunRight;
    POINT m_pointPolsunLeft;
    RECT m_rectPolsunLeft;
    RECT m_rectPolsunRight;
    CEdit *m_gammaEdit;
};

void __fastcall OptionsButtonNotify(CButton *button, OptionsWindow *window);
void __fastcall OptionsCheckNotify(CButton *button, OptionsWindow *window);
void __fastcall OptionsSliderNotify(CButton *button, OptionsWindow *window);
void __fastcall OptionsEditNotify(CEdit *edit, OptionsWindow *window);
void __fastcall OptionsApplyConfirm(int data, int button);

#endif
