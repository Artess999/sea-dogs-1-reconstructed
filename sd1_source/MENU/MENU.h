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
#include "message.h"
#include "vapi.h"

struct MENU_GAME_INFO
{
    byte unk_00[0x74];
    char language[1];
};

// ---------------------------------------------------------------------------
// Common UI window base (shared 10-slot screen vtable).
// ---------------------------------------------------------------------------
class MenuWindowBase
{
public:
    MenuWindowBase()
    {
        m_active = 1;
        m_created = 0;
        m_backgroundSurface = (dword)-1;
        m_screenSurface = (dword)-1;
        m_redraw = 1;
        unk_040 = 0;
        unk_054 = 0;
        m_modal = 0;
        unk_05C = 0;
        m_refresh = 1;
    }

    virtual int Create() = 0;                       // slot 0
    virtual void Show() = 0;                        // slot 1
    virtual int Activate();                         // slot 2
    virtual int AlwaysOne();                        // slot 3
    virtual int Update() = 0;                       // slot 4
    virtual int MouseMove(int delta) = 0;           // slot 5
    virtual int Input(int event, int wParam, int lParam) = 0;  // slot 6
    virtual BOOL OnNotify(void *message);                      // slot 7
    virtual void NoopArg(int value);                           // slot 8

    virtual void Noop()
    {
    }  // slot 9

    dword m_backgroundSurface;  // +0x04
    dword m_screenSurface;      // +0x08
    dword unk_00C;              // +0x0C
    dword m_created;            // +0x10
    dword m_active;             // +0x14
    dword m_offsetX;            // +0x18
    dword m_offsetY;            // +0x1C
    dword unk_020;              // +0x20
    dword unk_024;              // +0x24
    dword unk_028;              // +0x28
    dword unk_02C;              // +0x2C
    dword unk_030;              // +0x30
    dword unk_034;              // +0x34
    dword m_redraw;             // +0x38
    dword m_refresh;            // +0x3C
    dword unk_040;              // +0x40

    union
    {
        RECT m_screenRect;  // +0x44 .. +0x53

        struct
        {
            LONG m_rectLeft;
            LONG m_rectTop;
            LONG m_rectRight;
            LONG m_rectBottom;
        };
    };

    dword unk_054;
    dword m_modal;
    dword unk_05C;
};

struct MENU_UI_SLOT
{
    char m_text[0x80];    // +0x000
    char m_text1[0x100];  // +0x080
    int m_x;              // +0x180
    int m_y;              // +0x184
    int unk_188[2];       // +0x188
    int m_type;           // +0x190
    dword m_surfaces[4];  // +0x194
    byte pad_1A4[0x28];   // +0x1A4
    void *m_widget;       // +0x1CC
};

// Shared prefix of KeyControlsWindow and MainMenuWindow (10 button slots,
// 64 title slots, overlay manager at +0x8680; reference vtable slot 5
// 0x100024a0 is one shared body for both screens).
class Menu2D;

class MenuScreenBase : public MenuWindowBase
{
public:
    virtual int MouseMove(int delta);  // slot 5 0x100024a0

    MENU_UI_SLOT m_buttonSlots[10];  // +0x0060 .. +0x127F
    MENU_UI_SLOT m_titles[64];       // +0x1280 .. +0x867F
    Menu2D *m_ui2d;                  // +0x8680
};

class MenuPath;
class MenuIdf;
class MenuWorld;
class Menu2D;
class MenuFont;
class MenuControl;
class MenuButton;
class MenuTextPanel;
class MenuEditBox;
struct MenuUiManager;
class CreditsWindow;
class KeyControlsWindow;
class LoadGameWindow;
class MainMenuWindow;
class MenuEntity;
class MessageBoxWindow;
class OptionsWindow;
class SaveGameWindow;

struct MenuUiManager
{
    MenuUiManager();
    ~MenuUiManager();
    void Add(MenuControl *widget);
    int Remove(MenuControl *widget);
    int Update();
    int MouseMove(int delta);
    int Notify(int message);
    void BringToFront(int index);
    int Dispatch(int event, int wParam, int lParam);

    MenuControl *widgets[16];  // +0x00
    dword redrawAll;           // +0x40
    int count;                 // +0x44
    int active;                // +0x48
    int pressed;               // +0x4C
};

// ---------------------------------------------------------------------------
// Module globals.
// ---------------------------------------------------------------------------
extern MenuPath *g_menuPath;
extern MenuFont *g_menuFont;
extern VAPI *g_vapi;
extern VAPI_DISPATCH_OBJECT *g_vapiDispatch;
extern API2D *g_api2d;
extern SOUND_API *g_soundApi;
extern void *g_unknownInterface;
extern CreditsWindow *g_creditsWindow;
extern KeyControlsWindow *g_keyControlsWindow;
extern LoadGameWindow *g_loadGameWindow;
extern MainMenuWindow *g_mainMenuWindow;
extern MessageBoxWindow *g_messageBoxWindow;
extern OptionsWindow *g_optionsWindow;
extern SaveGameWindow *g_saveGameWindow;
extern MenuWorld *g_menuWorld;

extern MenuWindowBase *g_screenWindows[7];

extern dword g_currentScreen;
extern dword g_screenSwitchPending;
extern dword g_lastFrameDelta;
extern dword g_pendingScreen;
extern dword g_defaultFaceImage;
extern dword g_playerExperience;
extern void *g_gameObject;
extern dword g_playerItems;
extern dword g_framesPerSecond;
extern dword g_secondAccumulator;
extern dword g_frameCounter;
extern MenuUiManager g_uiManager;

extern RECT g_screenRect;

extern dword g_keyTable;
extern dword g_keyCaptureFlag;
extern dword g_textShadowImage;
extern dword g_whiteOverlayImage;
extern dword g_draggedSurface;
extern dword g_dragOffsetX;
extern dword g_helperTargetSurface;
extern float g_helperScaleX;
extern float g_helperScaleY;
extern dword g_primarySurface;
extern dword g_unusedSurface;
extern dword g_scrollUpNormal;
extern dword g_scrollUpHot;
extern dword g_scrollUpDown;
extern dword g_scrollDownNormal;
extern dword g_scrollDownHot;
extern dword g_scrollDownDown;
extern dword g_sliderImages[3];
extern void *g_gameInfo;
extern float g_uiScaleX;
extern float g_uiScaleY;
extern dword g_menu2dDispatch;
extern dword g_menu2dApi;
extern dword g_menu2dApi2d;
extern dword g_menu2dSound;
extern byte g_readKeyDefault[4];
extern byte g_getKeyDefault[4];
extern dword g_blendPixel0;
extern dword g_srcPitch;
extern dword g_blendGreenMask;
extern dword g_dstPitch;
extern dword g_blendWidth;
extern dword g_blendPixel1;
extern dword g_blendHeight;
extern dword g_blendCol;
extern dword g_blendRow;
extern dword g_blendFillColor;
extern byte g_blendShift;
extern byte g_fontLanguage[4];
extern char g_currentLanguage[0x100];
extern char g_pathPrefix[0x1000];
extern char g_optionLanguageBuffer[36];
extern dword g_dragOffsetY;
extern char g_menuExtraDir[4];
extern char g_creditsDir[4];
extern char g_loadPreviewPrefix[4];
extern char g_savePreviewPrefix[4];
extern byte g_appTokenDelimiter;
extern byte g_assetDelimiter;
extern dword g_optionFlags;
extern float g_optionGamma;
extern dword g_optionSoundOn;
extern dword g_optionMusicOn;
extern dword g_optionTextureLow;
extern dword g_optionLanguageMask;
extern dword g_typeIconSurfaces[256];
extern float g_optionSoundVolume;
extern float g_optionMusicVolume;
extern char g_surfacePathCache[1024][128];
extern dword g_trackedSurfaces[1024];
extern dword g_trackedSurfaceCount;
extern API2D *g_helperApi2d;
extern word g_pathPrefixWordA;
extern word g_pathPrefixWordB;
extern word g_tgaRowBuffer[0xA80];

extern float g_zeroFloat;
extern float g_wheelStepScale;
extern float g_groupSpacing;
extern float g_controlsWidth;
extern float g_controlsHalfWidth;
extern float g_oneFloat;
extern float g_keyColumnOffset;
extern float g_scrollBarMargin;
extern float g_scrollStepPixels;
extern float g_half;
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
extern float g_screenRoundBias;
extern float g_virtualScreenWidth;

extern char g_strSaveExtension[5];
extern char g_strSaveRequestTag[4];
extern word g_pathSeparator;

#include "MENU_strings.h"

#endif
