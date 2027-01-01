#include <windows.h>
#include "log.h"
#include "sound_api.h"
#include "api2d.h"
#include "MAP.h"

VAPI *g_api = 0;
API2D *g_api2d = 0;
SOUND_API *g_soundApi = 0;
LOCALIZED_PATH *g_path = 0;
FONT *g_font = 0;
LOG *g_log = 0;
VAPI_DISPATCH_OBJECT *g_dispatch = 0;
SOUND_API *g_sound = 0;
API2D *g_blitApi2d = 0;
VAPI *g_uiApi = 0;
API2D *g_uiApi2d = 0;
VAPI_DISPATCH_OBJECT *g_uiDispatch = 0;

float g_uiScaleX = 0.0f;
float g_uiScaleY = 0.0f;
char ReturnedString[MAP_RETURNED_STRING_CAPACITY] = {0};
int g_surfaceHandles[UI_SURFACE_CAPACITY];
int g_surfaceCount = 0;
char g_surfaceNames[UI_SURFACE_CAPACITY][UI_SURFACE_PATH_CAPACITY];
char g_imagePrefix[MAP_IMAGE_PREFIX_CAPACITY] = {0};

UI_MANAGER g_uiManager;
MAP_TYPE_ICON g_typeIcons[MAP_TYPE_ICON_COUNT];
WORLD_DATA g_worldData;
CMainMap *g_mainMapA = 0;
CMainMap *g_maps[MAP_MAX_RECORD_COUNT] = {0};

int g_prevMapIndex = 0;
int g_mapActive = 0;
int g_pendingIslandOpen = 0;
int g_playerMonth = 0;
int g_screenSurface = 0;
int g_scrollTexUp[MAP_SCROLL_IMAGE_COUNT] = {0};
char g_islandNameBuf[MAP_ISLAND_NAME_BUFFER_CAPACITY] = {0};
int g_scrollUpTex[MAP_SCROLL_IMAGE_COUNT] = {0};
int g_scrollDownTex[MAP_SCROLL_IMAGE_COUNT] = {0};
int g_cursorTex[MAP_CURSOR_TEXTURE_COUNT] = {0};
char g_emptyDirs[MAP_EMPTY_DIR_COUNT][MAP_EMPTY_DIR_CAPACITY] = {{0}};
char g_emptyDescription[MAP_EMPTY_TEXT_CAPACITY] = {0};
char g_emptyMessage[MAP_EMPTY_TEXT_CAPACITY] = {0};
RECT g_cursorRects[MAP_CURSOR_COUNT];
byte g_unk_10055818[0x70] = {0};
int g_unk_10055888[0x55] = {0};
char g_emptyPath2[MAP_EMPTY_TEXT_CAPACITY] = {0};
int g_facesTex[MAP_FACE_TEXTURE_COUNT] = {0};
RECT g_screenRect2 = {0, 0, 0, 0};
RECT g_messageEditRect = {0, 0, 0, 0};
int g_flagCounts[MAP_FLAG_TYPE_COUNT] = {0};
int g_flagTextures[MAP_FLAG_TYPE_COUNT][MAP_FLAG_FRAME_COUNT] = {0};
int g_flagMissing[MAP_FLAG_TYPE_COUNT] = {0};
int g_cursorOffsetX = 0;
int g_cursorOffsetY = 0;
int g_sectorActive = 0;
float g_timeRate = 0.0f;
int g_moveSpeedRemainder = 0;
int g_savedCursorMode = 0;
int g_highlightTexture = 0;
int g_lastDelta = 0;
int g_fps = 0;
int g_frameTimeAccum = 0;
int g_frameCount = 0;
RECT g_cursorBaseRect = {0, 0, 0, 0};

ENGINE_CONFIG *g_gameInfo = 0;
PLAYER *g_player = 0;

int g_cursorIndex = 0;
int g_unk_100555A0 = 0;
int g_unk_100555A4 = 0;
int g_unk_100555A8 = 0;
RECT g_screenRect = {0, 0, 0, 0};
int g_shadowTexture = 0;

char g_fontLang[MAP_FONT_LANGUAGE_CAPACITY] = {0};
char Default[MAP_INI_DEFAULT_VALUE_CAPACITY] = {0};
char g_empty1[MAP_EMPTY_TEXT_CAPACITY] = {0};
char g_empty2[MAP_EMPTY_TEXT_CAPACITY] = {0};
char g_emptyPath[MAP_EMPTY_TEXT_CAPACITY] = {0};
