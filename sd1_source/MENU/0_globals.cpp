#include "MENU.h"
#include "sound_api.h"
#include "api2d.h"

LOCALIZED_PATH *g_menuPath = 0;
FONT *g_menuFont = 0;
VAPI *g_vapi = 0;
VAPI_DISPATCH_OBJECT *g_vapiDispatch = 0;
API2D *g_api2d = 0;
SOUND_API *g_soundApi = 0;
void *g_movieApi = 0;

CreditsWindow *g_creditsWindow = 0;
KeyControlsWindow *g_keyControlsWindow = 0;
LoadGameWindow *g_loadGameWindow = 0;
MainMenuWindow *g_mainMenuWindow = 0;
MessageBoxWindow *g_messageBoxWindow = 0;
OptionsWindow *g_optionsWindow = 0;
SaveGameWindow *g_saveGameWindow = 0;
WORLD_DATA *g_menuWorld = 0;

UI_WINDOW_BASE *g_screenWindows[MENU_SCREEN_WINDOW_COUNT];

int g_currentScreen = 0;
dword g_screenSwitchPending = 0;
dword g_lastFrameDelta = 0;
dword g_defaultFaceImage = -1;
dword g_playerExperience = 2;
PLAYER *g_gameObject = 0;
int *g_playerItems = 0;
dword g_framesPerSecond = 0;
dword g_secondAccumulator = 0;
dword g_frameCounter = 0;

UI_MANAGER g_uiManager;

RECT g_screenRect;

KEY_TABLE *g_keyTable = 0;
dword g_keyCaptureFlag = 0;
dword g_textShadowImage = 0;
dword g_whiteOverlayImage = 0;

int g_draggedSurface = -1;
dword g_dragOffsetX = 3000;
dword g_dragOffsetY = 3000;
dword g_helperTargetSurface = -1;

dword g_primarySurface = 0;
dword g_scrollUpNormal = 0;
dword g_scrollUpHot = 0;
dword g_scrollUpDown = 0;
dword g_scrollDownNormal = 0;
dword g_scrollDownHot = 0;
dword g_scrollDownDown = 0;
dword g_sliderImages[UI_SLIDER_IMAGE_COUNT] = {0, 0, 0};
dword g_unusedSurface = 0;
ENGINE_CONFIG *g_gameInfo = 0;
float g_uiScaleX = 0.0f;
float g_uiScaleY = 0.0f;

dword g_menu2dDispatch = 0;
dword g_menu2dApi = 0;
dword g_menu2dApi2d = 0;
dword g_menu2dSound = 0;
char g_readKeyDefault[UI_DEFAULT_KEY_CAPACITY];
char g_getKeyDefault[UI_DEFAULT_KEY_CAPACITY];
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
char g_fontLanguage[UI_FONT_LANGUAGE_CAPACITY];
char g_currentLanguage[MENU_CURRENT_LANGUAGE_CAPACITY];
char g_pathPrefix[MENU_PATH_PREFIX_CAPACITY];
char g_menuExtraDir[MENU_PATH_COMPONENT_CAPACITY];
char g_creditsDir[MENU_PATH_COMPONENT_CAPACITY];
char g_loadPreviewPrefix[MENU_PATH_COMPONENT_CAPACITY];
char g_savePreviewPrefix[MENU_PATH_COMPONENT_CAPACITY];
byte g_appTokenDelimiter = 0x40;
char g_assetDelimiter = ',';

dword g_typeIconSurfaces[MENU_TYPE_ICON_COUNT][MENU_TYPE_ICON_COLUMN_COUNT];

char g_surfacePathCache[UI_TRACKED_SURFACE_CAPACITY][UI_SURFACE_PATH_CAPACITY];
dword g_trackedSurfaces[UI_TRACKED_SURFACE_CAPACITY];
dword g_trackedSurfaceCount = 0;
API2D *g_helperApi2d = 0;
word g_pathPrefixWordA = 0;
word g_pathPrefixWordB = 0;
word g_tgaRowBuffer[MENU_TGA_ROW_BUFFER_CAPACITY];
