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
#include "game_views.h"
#include "player_types.h"
class SOUND_API;
#include "api2d.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "ui_manager.h"
#include "ui_globals.h"

// ---------------------------------------------------------------------------
// Engine interfaces used by RANSACK.
// ---------------------------------------------------------------------------

// The command/event dispatcher interface (main API v60(-1)): its table has
// the cdecl event entry at +0xB8.

// ---------------------------------------------------------------------------
// Forward declarations of module classes.
// ---------------------------------------------------------------------------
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


// ---------------------------------------------------------------------------
// Module globals (definitions in 0_globals.cpp).
// ---------------------------------------------------------------------------
extern RansackPath *g_ransackPath;
extern FONT *g_ransackFont;

extern dword g_ownShipIndex;
extern dword g_targetShipIndex;
extern dword g_playerRankNum;
extern dword g_clearTargetHullOnExit;
extern dword g_backgroundImage;
extern dword g_backgroundOffsetX;

extern dword g_shadowImage;
extern dword g_whiteImage;
extern WORLD_DATA *g_worldData;

extern dword g_typeImages[0x800];
extern dword g_decorImageUp;
extern dword g_decorImageDown;
extern dword g_decorImageVLine;
extern dword g_decorImageUp2;
extern dword g_decorImageDown2;
extern dword g_decorImageVLine2;
extern dword g_unk_1BE44;
extern void *g_screenWindows[32];

extern void *g_transferWindow;
extern void *g_shipExchangeWindow;
extern void *g_ownShip;
extern void *g_targetShip;
extern dword g_ransack2dDispatch;
extern dword g_ransack2dApi;
extern dword g_ransack2dApi2d;
extern dword g_ransack2dSound;

extern char g_pathPrefix[4112];
extern word g_itemSeparator;
extern word g_itemTerminator;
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
extern char g_surfacePathCache[0x400][128];

#include "RANSACK_strings.h"

#endif
