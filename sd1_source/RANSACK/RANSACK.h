#ifndef _RANSACK_H_
#define _RANSACK_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdarg.h>
#include "d_types.h"
#include "game_data.h"
#include "engine_config.h"
class SOUND_API;
#include "api2d.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "ui_manager.h"
#include "ui_globals.h"

#define RANSACK_PATH_PREFIX_CAPACITY 4112

class RansackPath;
class WORLD_DATA;
class UI_2D;
class FONT;
class CControl;
class CButton;
class CEdit;
class UI_DIALOG_WINDOW;
class RansackEntity;
class RansackShipExchange;
class RansackTransfer;
class UI_WINDOW_BASE;

extern RansackPath *g_ransackPath;
extern FONT *g_ransackFont;

extern int g_ownShipIndex;
extern int g_targetShipIndex;
extern dword g_playerRankNum;
extern dword g_clearTargetHullOnExit;
extern dword g_backgroundImage;
extern dword g_backgroundOffsetX;

extern dword g_shadowImage;
extern dword g_whiteImage;
extern WORLD_DATA *g_worldData;

extern dword g_typeImages[256][8];
extern dword g_decorImageUp;
extern dword g_decorImageDown;
extern dword g_decorImageVLine;
extern dword g_decorImageUp2;
extern dword g_decorImageDown2;
extern dword g_decorImageVLine2;
extern dword g_unk_1BE44;
extern UI_WINDOW_BASE *g_screenWindows[32];

extern RansackTransfer *g_transferWindow;
extern RansackShipExchange *g_shipExchangeWindow;
extern PLAYER *g_ownShip;
extern PLAYER *g_targetShip;
extern VAPI_DISPATCH_OBJECT *g_ransack2dDispatch;
extern VAPI *g_ransack2dApi;
extern API2D *g_ransack2dApi2d;
extern SOUND_API *g_ransack2dSound;

extern char g_pathPrefix[RANSACK_PATH_PREFIX_CAPACITY];
extern char *g_months[12];
extern char g_templateDelimiter;
extern char g_appDelimiter;
extern char g_emptyShipName[4];
extern char g_emptyShopName[4];
extern char g_blendShift[4];
extern char g_emptyPathDir[4];
extern char g_emptyFramePrefix[4];
extern char g_emptyDecorPrefix[4];
extern char g_emptyShipImagePrefix[4];
extern char g_emptyShipTypeName[4];
extern char g_emptyGoodsPrefix[4];

extern dword g_frameImages[32][8];
extern dword g_decorImages[10][8];
extern char g_surfacePathCache[UI_TRACKED_SURFACE_CAPACITY][UI_SURFACE_PATH_CAPACITY];

#include "player_types.h"
#include "RANSACK_strings.h"

#define RANSACK_FRAME_IMAGE_COUNT 32
#define RANSACK_FRAME_IMAGE_COLUMN_COUNT 8
#define RANSACK_DECOR_IMAGE_COUNT 10
#define RANSACK_DECOR_NAME_COUNT 7

#endif
