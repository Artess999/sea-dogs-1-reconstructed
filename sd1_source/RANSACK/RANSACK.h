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
#include "game_date.h"
#include "engine_config.h"
#define RANSACK_ITEM_PRICE_COUNT 63
#define RANSACK_ITEM_PRICE_STRIDE 2
#define RANSACK_TYPE_IMAGE_COUNT 256
#define RANSACK_SCREEN_WINDOW_COUNT 32
class SOUND_API;
#include "api2d.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "ui_manager.h"
#include "ui_globals.h"
#include "ui_types.h"
#include "RANSACK_strings.h"

#define RANSACK_PATH_PREFIX_CAPACITY 4112

#define RANSACK_EMPTY_TEXT_CAPACITY 4
#define RANSACK_BLEND_SHIFT_CAPACITY 4
#define RANSACK_INI_DEFAULT_VALUE_CAPACITY 4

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

extern dword g_typeImages[RANSACK_TYPE_IMAGE_COUNT][RANSACK_FRAME_IMAGE_COLUMN_COUNT];
extern dword g_decorImageUp;
extern dword g_decorImageDown;
extern dword g_decorImageVLine;
extern dword g_decorImageUp2;
extern dword g_decorImageDown2;
extern dword g_decorImageVLine2;
extern dword g_unk_1BE44;
extern UI_WINDOW_BASE *g_screenWindows[RANSACK_SCREEN_WINDOW_COUNT];

extern RansackTransfer *g_transferWindow;
extern RansackShipExchange *g_shipExchangeWindow;
extern PLAYER *g_ownShip;
extern PLAYER *g_targetShip;
extern VAPI_DISPATCH_OBJECT *g_ransack2dDispatch;
extern VAPI *g_ransack2dApi;
extern API2D *g_ransack2dApi2d;
extern SOUND_API *g_ransack2dSound;

extern char g_pathPrefix[RANSACK_PATH_PREFIX_CAPACITY];
extern char *g_months[GAME_MONTH_COUNT];
extern char g_templateDelimiter;
extern char g_appDelimiter;
extern char g_emptyShipName[RANSACK_EMPTY_TEXT_CAPACITY];
extern char g_emptyShopName[RANSACK_EMPTY_TEXT_CAPACITY];
extern char g_blendShift[RANSACK_BLEND_SHIFT_CAPACITY];
extern char g_emptyPathDir[RANSACK_EMPTY_TEXT_CAPACITY];
extern char g_emptyFramePrefix[RANSACK_EMPTY_TEXT_CAPACITY];
extern char g_emptyDecorPrefix[RANSACK_EMPTY_TEXT_CAPACITY];
extern char g_emptyShipImagePrefix[RANSACK_EMPTY_TEXT_CAPACITY];
extern char g_emptyShipTypeName[RANSACK_EMPTY_TEXT_CAPACITY];
extern char g_emptyGoodsPrefix[RANSACK_EMPTY_TEXT_CAPACITY];

extern dword g_frameImages[RANSACK_FRAME_IMAGE_COUNT][RANSACK_FRAME_IMAGE_COLUMN_COUNT];
extern dword g_decorImages[RANSACK_DECOR_IMAGE_COUNT][RANSACK_DECOR_IMAGE_COLUMN_COUNT];
extern char g_surfacePathCache[UI_TRACKED_SURFACE_CAPACITY][UI_SURFACE_PATH_CAPACITY];

#include "player_types.h"

#endif
