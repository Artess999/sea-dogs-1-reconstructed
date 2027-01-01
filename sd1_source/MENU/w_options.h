#ifndef _MENU_W_OPTIONS_H_
#define _MENU_W_OPTIONS_H_

#include "MENU.h"
#include "MENU_ui.h"

#define MENU_RESOLUTION_NAME_CAPACITY 16

#define MENU_RESOLUTION_PRESET_COUNT 10
#define MENU_OPTIONS_SLOT_COUNT 92
#define MENU_OPTION_TOGGLE_COUNT 8
#define MENU_LANGUAGE_COUNT 32
#define MENU_LANGUAGE_NAME_CAPACITY 64

#define MENU_SLIDER_LABEL_CAPACITY 4
struct MENU_RESOLUTION_PRESET
{
    int width;
    int height;
    char name[MENU_RESOLUTION_NAME_CAPACITY];
};

extern ENGINE_CONFIG g_optionSettings;
extern ENGINE_CONFIG g_optionBackupSettings;
extern char g_soundSliderLabel[MENU_SLIDER_LABEL_CAPACITY];
extern char g_musicSliderLabel[MENU_SLIDER_LABEL_CAPACITY];
extern char g_gammaSliderLabel[MENU_SLIDER_LABEL_CAPACITY];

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
    MENU_RESOLUTION_PRESET m_resolutions[MENU_RESOLUTION_PRESET_COUNT];
    int m_resolutionCount;
    MENU_UI_SLOT m_slots[MENU_OPTIONS_SLOT_COUNT];
    MENU_UI_SLOT m_titleSlots[MENU_TITLE_SLOT_CAPACITY];
    UI_2D *m_ui2d;
    dword unk_11C18;
    int m_toggle[MENU_OPTION_TOGGLE_COUNT];
    byte unk_11C3C[0x150];
    int m_soundTest;
    int m_sliderWidth;
    char m_applyText[MENU_WINDOW_TEXT_CAPACITY];
    char m_languages[MENU_LANGUAGE_COUNT][MENU_LANGUAGE_NAME_CAPACITY];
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
void __fastcall OptionsApplyConfirm(int notifyData, int button);

#endif
