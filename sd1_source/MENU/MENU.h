#ifndef _MENU_H_
#define _MENU_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdarg.h>
#include "d_types.h"
#include "sound_api.h"
#include "api2d.h"
#include "entity.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "engine_config.h"
#include "ui_manager.h"
#include "ui_types.h"
#include "ui_window.h"
#include "ui_globals.h"

#define MENU_SAVE_FILE_CAPACITY 256

#define MENU_CURRENT_LANGUAGE_CAPACITY 256
#define MENU_PATH_PREFIX_CAPACITY 4096

#define MENU_PATH_COMPONENT_CAPACITY 4
#define MENU_TGA_ROW_BUFFER_CAPACITY 2688
#define MENU_INI_DEFAULT_VALUE_CAPACITY 4
#define MENU_SLOT_TEXT_CAPACITY 128
#define MENU_SLOT_TEXT_LONG_CAPACITY 256
#define MENU_SAVE_DESCRIPTION_CAPACITY 256
#define MENU_WINDOW_TEXT_CAPACITY 512

#define MENU_BUTTON_SLOT_COUNT 10
#define MENU_DIALOG_SLOT_COUNT 5
#define MENU_DIALOG_ICON_COUNT 2
#define MENU_TYPE_ICON_COUNT 32
#define MENU_TYPE_ICON_COLUMN_COUNT 8
#define MENU_SCREEN_WINDOW_COUNT 7
class CButton;

struct MENU_UI_SLOT
{
    char m_text[MENU_SLOT_TEXT_CAPACITY];
    char m_text1[MENU_SLOT_TEXT_LONG_CAPACITY];
    int m_x;
    int m_y;
    int unk_188[2];
    int m_type;
    int m_surfaces[UI_FORMAT_SURFACE_COUNT];
    byte pad_1A4[0x18];
    RECT m_sliderRect;
    CButton *m_widget;
};

class UI_2D;

#define MENU_KEY_LINE_CAPACITY 96
#define MENU_CREDITS_LINE_CAPACITY 512
#define MENU_TITLE_SLOT_CAPACITY 64

class MenuScreenBase : public UI_WINDOW_BASE
{
public:
    virtual int MouseMove(int delta);

    MENU_UI_SLOT m_buttonSlots[MENU_BUTTON_SLOT_COUNT];
    MENU_UI_SLOT m_titles[MENU_TITLE_SLOT_CAPACITY];
    UI_2D *m_ui2d;
};

class LOCALIZED_PATH;
class IDF;
class WORLD_DATA;
class UI_2D;
class FONT;
class CControl;
class CButton;
class CEdit;
class CScrollBar;
class CreditsWindow;
class KeyControlsWindow;
class LoadGameWindow;
class MainMenuWindow;
class MenuEntity;
class MessageBoxWindow;
class OptionsWindow;
class SaveGameWindow;

extern LOCALIZED_PATH *g_menuPath;
extern FONT *g_menuFont;
extern VAPI *g_vapi;
extern VAPI_DISPATCH_OBJECT *g_vapiDispatch;
extern void *g_movieApi;
extern CreditsWindow *g_creditsWindow;
extern KeyControlsWindow *g_keyControlsWindow;
extern LoadGameWindow *g_loadGameWindow;
extern MainMenuWindow *g_mainMenuWindow;
extern MessageBoxWindow *g_messageBoxWindow;
extern OptionsWindow *g_optionsWindow;
extern SaveGameWindow *g_saveGameWindow;
extern WORLD_DATA *g_menuWorld;

extern UI_WINDOW_BASE *g_screenWindows[MENU_SCREEN_WINDOW_COUNT];

extern int g_pendingScreen;
extern dword g_defaultFaceImage;
extern dword g_playerExperience;
extern PLAYER *g_gameObject;
extern int *g_playerItems;

extern dword g_keyCaptureFlag;
extern dword g_textShadowImage;
extern dword g_helperTargetSurface;
extern float g_helperScaleX;
extern float g_helperScaleY;
extern dword g_primarySurface;
extern dword g_unusedSurface;
extern dword g_menu2dDispatch;
extern dword g_menu2dApi;
extern dword g_menu2dApi2d;
extern dword g_menu2dSound;
extern byte g_blendShift;
extern char g_currentLanguage[MENU_CURRENT_LANGUAGE_CAPACITY];
extern char g_pathPrefix[MENU_PATH_PREFIX_CAPACITY];
extern char g_menuExtraDir[MENU_PATH_COMPONENT_CAPACITY];
extern char g_creditsDir[MENU_PATH_COMPONENT_CAPACITY];
extern char g_loadPreviewPrefix[MENU_PATH_COMPONENT_CAPACITY];
extern char g_savePreviewPrefix[MENU_PATH_COMPONENT_CAPACITY];
extern byte g_appTokenDelimiter;
extern dword g_typeIconSurfaces[MENU_TYPE_ICON_COUNT][MENU_TYPE_ICON_COLUMN_COUNT];
extern char g_surfacePathCache[UI_TRACKED_SURFACE_CAPACITY][UI_SURFACE_PATH_CAPACITY];
extern API2D *g_helperApi2d;
extern word g_tgaRowBuffer[MENU_TGA_ROW_BUFFER_CAPACITY];

extern float g_zeroFloat;
extern float g_wheelStepScale;
extern float g_groupSpacing;
extern float g_controlsWidth;
extern float g_controlsHalfWidth;
extern float g_keyColumnOffset;
extern float g_scrollBarMargin;
extern float g_scrollStepPixels;
extern float g_cursorBlinkOffset;
extern float g_scaleBaseY;
extern float g_scaleBaseX;
extern float g_fontSizeAdjust;
extern float g_editBoxMargin;
extern float g_editBoxLeftMargin;
extern float g_dialogButtonOffset;
extern float g_dialogCenterX;
extern float g_gammaPositionScale;
extern float g_gammaMin;
extern float g_gammaRange;
extern float g_virtualScreenHeight;
extern float g_virtualScreenWidth;

extern char g_strSaveRequestTag[];

#include "MENU_strings.h"

#endif
