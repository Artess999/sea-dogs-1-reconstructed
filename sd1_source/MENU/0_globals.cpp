#include "MENU.h"
#include "sound_api.h"
#include "api2d.h"

MenuPath *g_menuPath = 0;
MenuFont *g_menuFont = 0;
VAPI *g_vapi = 0;
VAPI_DISPATCH_OBJECT *g_vapiDispatch = 0;
API2D *g_api2d = 0;
SOUND_API *g_soundApi = 0;
void *g_unknownInterface = 0;

CreditsWindow *g_creditsWindow = 0;
KeyControlsWindow *g_keyControlsWindow = 0;
LoadGameWindow *g_loadGameWindow = 0;
MainMenuWindow *g_mainMenuWindow = 0;
MessageBoxWindow *g_messageBoxWindow = 0;
OptionsWindow *g_optionsWindow = 0;
SaveGameWindow *g_saveGameWindow = 0;
MenuWorld *g_menuWorld = 0;

MenuWindowBase *g_screenWindows[7];

dword g_currentScreen = 0;
dword g_screenSwitchPending = 0;
dword g_lastFrameDelta = 0;
dword g_pendingScreen = 0xFFFFFFFF;
dword g_defaultFaceImage = 0xFFFFFFFF;
dword g_playerExperience = 2;
void *g_gameObject = 0;
dword g_playerItems = 0;
dword g_framesPerSecond = 0;
dword g_secondAccumulator = 0;
dword g_frameCounter = 0;

MenuUiManager g_uiManager;

RECT g_screenRect;

dword g_keyTable = 0;
dword g_keyCaptureFlag = 0;
dword g_textShadowImage = 0;
dword g_whiteOverlayImage = 0;

dword g_draggedSurface = 0xFFFFFFFF;
dword g_dragOffsetX = 3000;
dword g_dragOffsetY = 3000;
dword g_helperTargetSurface = 0xFFFFFFFF;

dword g_primarySurface = 0;
dword g_unusedSurface = 0;
dword g_scrollUpNormal = 0;
dword g_scrollUpHot = 0;
dword g_scrollUpDown = 0;
dword g_scrollDownNormal = 0;
dword g_scrollDownHot = 0;
dword g_scrollDownDown = 0;
dword g_sliderImages[3];
void *g_gameInfo = 0;
float g_uiScaleX = 0.0f;
float g_uiScaleY = 0.0f;

dword g_menu2dDispatch = 0;
dword g_menu2dApi = 0;
dword g_menu2dApi2d = 0;
dword g_menu2dSound = 0;
byte g_readKeyDefault[4];
byte g_getKeyDefault[4];
dword g_blendPixel0 = 0;
dword g_srcPitch = 0;
dword g_blendGreenMask = 0;
dword g_dstPitch = 0;
dword g_blendWidth = 0;
dword g_blendPixel1 = 0;
dword g_blendHeight = 0;
dword g_blendCol = 0;
dword g_blendRow = 0;
dword g_blendFillColor = 0;
byte g_blendShift = 0;
byte g_fontLanguage[4];
char g_currentLanguage[0x100];
char g_pathPrefix[0x1000];
char g_optionLanguageBuffer[36];
char g_menuExtraDir[4];
char g_creditsDir[4];
char g_loadPreviewPrefix[4];
char g_savePreviewPrefix[4];
byte g_appTokenDelimiter = 0x40;
byte g_assetDelimiter = 0x2c;

dword g_optionFlags = 0;
float g_optionGamma = 0.0f;
dword g_optionSoundOn = 0;
dword g_optionMusicOn = 0;
dword g_optionTextureLow = 0;
dword g_optionLanguageMask = 0;
dword g_typeIconSurfaces[256];
float g_optionSoundVolume = 0.0f;
float g_optionMusicVolume = 0.0f;

char g_surfacePathCache[1024][128];
dword g_trackedSurfaces[1024];
dword g_trackedSurfaceCount = 0;
API2D *g_helperApi2d = 0;
word g_pathPrefixWordA = 0;
word g_pathPrefixWordB = 0;
word g_tgaRowBuffer[0xA80];
