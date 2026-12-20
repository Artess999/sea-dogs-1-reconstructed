// Module globals and BSS data for MAP.
#include <windows.h>
#include "log.h"
#include "sound_api.h"
#include "api2d.h"
#include "MAP.h"

VAPI * g_api = 0;
API2D * g_api2d = 0;
SOUND_API * g_api3 = 0;
MAP_PATH * g_path = 0;
MAP_FONT * g_font = 0;
LOG * g_log = 0;
VAPI_DISPATCH_OBJECT * g_dispatch = 0;
SOUND_API * g_sound = 0;
API2D * g_blitApi2d = 0;
VAPI * g_uiApi = 0;
API2D * g_uiApi2d = 0;
VAPI_DISPATCH_OBJECT * g_uiDispatch = 0;

float g_uiScaleX = 1.0f;
float g_uiScaleY = 1.0f;
char ReturnedString[4096] = { 0 };
int g_surfaceHandles[1024];
int g_surfaceCount = 0;
char g_surfaceNames[1024][0x80];
char g_imagePrefix[2] = { 0 };

MAP_UI_MANAGER g_uiManager;
MAP_TYPE_ICON g_typeIcons[32];
WorldData g_worldData;
CMainMap * g_mainMapA = 0;
CMainMap * g_maps[20] = { 0 };

int g_activeMapIndex = 0;
int g_prevMapIndex = -1;
int g_mapActive = 1;
int g_mapFlag100559F4 = 0;
int g_playerF4 = 0;
int g_screenSurface = -1;
int g_scrollTexUp[3] = { 0 };
char g_islandNameBuf[0x100] = { 0 };
int g_scrollUpTex[3] = { 0 };
int g_scrollDownTex[3] = { 0 };
int g_cursorTex[9] = { 0 };
char g_emptyDirs[6][4] = { { 0 } };
char g_20758[4] = { 0 };
char g_2075C[4] = { 0 };
RECT g_cursorRects[8];
byte g_unk_10055818[0x70] = { 0 };
int g_unk_10055888[0x55] = { 0 };
char g_emptyPath2[4] = { 0 };
int g_facesTex[27] = { 0 };
RECT g_screenRect2 = { 0, 0, 0, 0 };
RECT g_20720Rect = { 0, 0, 0, 0 };
int g_flagCounts[4] = { 0 };
int g_flagTextures[40] = { 0 };
int g_flagMissing[4] = { 0 };
int g_10054094 = 0;
int g_10054098 = 0;
int g_20730 = 0;
float g_20734 = 0.0f;
int g_2073C = 0;
int g_207C8 = 0;
int g_207CC = 0;
int g_559FC = 0;
int g_55A10 = 0;
int g_55A14 = 0;
int g_55A18 = 0;
RECT g_55788Rect = { 0, 0, 0, 0 };

MAP_GAME_INFO * g_gameInfo = 0;
MAP_PLAYER * g_player = 0;

int g_unk_10055544 = 0;
int g_unk_100555A0 = 0;
int g_unk_100555A4 = 0;
int g_unk_100555A8 = 0;
RECT g_screenRect = { 0, 0, 0, 0 };
int g_unk_10020774 = 0;

char g_fontLang[4] = { 0 };
char Default[4] = { 0 };
char g_empty1[4] = { 0 };
char g_empty2[4] = { 0 };
char g_emptyPath[4] = { 0 };
