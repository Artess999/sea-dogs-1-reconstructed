#ifndef _TOWN_H_
#define _TOWN_H_

#include "engine_config.h"
#include <windows.h>
#ifndef WM_MOUSEWHEEL
#define WM_MOUSEWHEEL 0x020A
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdarg.h>
#include "d_types.h"
#include "font.h"
#include "path.h"
#include "ui_types.h"
#include "ui_controls.h"
#include "game_data.h"
#include "idf.h"
#include "sound_api.h"
#include "api2d.h"
#include "entity.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "ui_window.h"
#include "TOWN_strings.h"

#include "idf_reader.h"

#include "world_data.h"

#define TOWN_REGION_NAME_CAPACITY 72
#define TOWN_REGION_STOCK_COUNT 128
#define TOWN_PATH_PREFIX_CAPACITY 4096

#define TOWN_REGION_GOODS_COUNT 32
#define TOWN_SCREEN_WINDOW_COUNT 32

#define TOWN_EMPTY_TEXT_CAPACITY 4
#define TOWN_BLEND_SHIFT_CAPACITY 4
#define TOWN_INI_DEFAULT_VALUE_CAPACITY 4
#define TOWN_MINUS_SIGN_CAPACITY 4
inline const char *WORLD_DATA::GetField(int recordIndex, const char *name)
{
    strcpy(m_scratch, g_strZero);
    const char *fieldValue = m_idf.FindField(recordIndex, name);
    if (!fieldValue)
        return m_scratch;
    return fieldValue;
}

class UI_2D;
class TWN_TRADE;
class TWN_SHIPYARD;

struct TWN_REGION_ENTRY
{
    char name[TOWN_REGION_NAME_CAPACITY];
    signed char stockA[TOWN_REGION_STOCK_COUNT];
    signed char stockB[TOWN_REGION_STOCK_COUNT];
    unsigned short stock[TOWN_REGION_GOODS_COUNT];
    byte pad_188[0x180];
    dword m_lastDay;
    dword m_lastMonth;
    dword m_lastYear;
};

struct TWN_REGION_TABLE
{
    int count;
    TWN_REGION_ENTRY entries[1];
};

#include "ui_2d.h"
#include "ui_manager.h"
#include "ui_globals.h"


inline int TwnGetFontId(FONT *font, char *face, int size)
{
    return font->GetFontId(face, size);
}

inline void TwnMeasureText(FONT *font, char *face, int size, int flags, const char *chars, int *outWidth,
                           int *outHeight)
{
    font->MeasureText(face, size, flags, chars, outWidth, outHeight);
}

const char *__fastcall TWN_FindToken(const char *text, const char *token);
void __fastcall TWN_FillRect(int image, int fillType, int left, int top, int right, int bottom, RECT *out);
int __fastcall TWN_SyncLayoutRect(const char *app, const char *key, int surface);
void __fastcall TWN_LoadLayoutRect(const char *app, const char *key, int id, int dx, int dy, int image, RECT *out);
int __fastcall TWN_LayoutPositions(const char *layout, RECT *rect, int *xOut, int *yOut);
int __fastcall TWN_ParseFormat(const char *app, const char *key, int surface, void *out);
int __fastcall TWN_CreateText(const char *app, const char *key, int surface, int tag, int callback, int owner,
                              UI_2D *r2d);
int __fastcall TWN_ParseFormatEx(const char *app, const char *key, int surface, void *out, int offsetX, int offsetY,
                                 int flags, int draw);
int __fastcall TWN_CreateButton(const char *app, const char *key, int surface, int id, int style, int widgetFlags,
                                int callback, int owner, void *slot, UI_2D *r2d);
int __fastcall TWN_DrawTextBlock(CEdit *panel, UI_DIALOG_WINDOW *window);
int __fastcall TWN_CreateTextBox(const char *app, const char *key, void *surface, UI_2D *r2d, int id, void *desc,
                                 int callback, int owner);

long __cdecl TWN_DrawText(FONT *font, char *face, int size, int surface, int x, int y, int flags, int flags2,
                          COLORREF color, const char *fmt, ...);

void __fastcall TWN_NoopCallback(void *);
int __fastcall TWN_RegisterApi2D(API2D *api2d);
void __fastcall TWN_SetCurrentSurface(dword surface);
void __stdcall TWN_SetScale(float sx, float sy);
int __fastcall TWN_FileExists(const char *name);
int TWN_BlitBackground();
void __fastcall TWN_ScaleRect(RECT *rect);
BOOL __fastcall TWN_GetCursor(POINT *point);
int __fastcall TWN_LoadImageVariant(const char *name, const char *suffix, const char *prefix);
void TWN_ReleaseSurfaces();
int __fastcall TWN_CreateSurface(RECT *rect);
int __fastcall TWN_CreateImage(const char *name, const char *prefix);
int __fastcall TWN_LoadImage(const char *name, const char *prefix);
void __fastcall TWN_ReadFile(const char *name, void *destinationBuffer, size_t size);
const char *__fastcall TWN_SplitToken(const char *source, char *out, const char *delim);
void __fastcall TWN_ClipScreenRects(RECT *src, RECT *dst);
void __fastcall TWN_ClipRects(RECT *src, RECT *dst, RECT *bounds);
void __fastcall TWN_Blit(int surface, int x, int y, int blendFlags);
void __fastcall TWN_BlitImage(int surface, int image, int x, int y, int blendFlags);
void __fastcall TWN_BlitRect(int surface, int image, RECT *rect, int blendFlags);
void __fastcall TWN_BlitRectOffset(int surface, int image, RECT *rect, int dx, int dy, int blendFlags);
void __fastcall TWN_BlitScaled(int surface, int image, RECT *rect, int, int, int blendFlags);
void __fastcall TWN_BlitRects(int surface, int image, RECT *dst, RECT *src, int blendFlags);
void __fastcall TWN_BlitImageRect(int surface, int image, RECT *rect, int dx, int dy, int blendFlags);

void __fastcall TWN_WindowButtonNotify(CButton *button, UI_DIALOG_WINDOW *win);
void __fastcall TWN_WindowEditNotify(CEdit *edit, UI_DIALOG_WINDOW *win);
int __fastcall TWN_FindShipIndex(PLAYER *shipObject);
int __fastcall TWN_SwitchScreen(int index);
void __fastcall TWN_NoopCallback(void *);

extern LOCALIZED_PATH *g_townPath;
extern FONT *g_townFont;
extern WORLD_DATA *g_worldData;

extern int g_shipIndex;
extern dword g_priceModifier;
extern dword g_tradeSkillBonus;
extern dword g_fleetCount;
extern dword g_frameImages[TOWN_FRAME_IMAGE_COUNT][TOWN_FRAME_IMAGE_COLUMN_COUNT];
extern dword g_decorImages[TOWN_DECOR_IMAGE_COUNT][TOWN_DECOR_IMAGE_COLUMN_COUNT];
extern UI_WINDOW_BASE *g_screenWindows[TOWN_SCREEN_WINDOW_COUNT];
extern dword g_regionFlags;
extern TWN_REGION_ENTRY *g_regionEntry;
extern TWN_TRADE *g_tradeWindow;
extern TWN_SHIPYARD *g_shipyardWindow;
extern PLAYER *g_playerShip;
extern PLAYER *g_selectedShip;
extern int *g_shipRankNumPtr;
extern dword g_unk_1F550;
extern char g_emptyPathDir[TOWN_EMPTY_TEXT_CAPACITY];
extern char g_emptyFramePrefix[TOWN_EMPTY_TEXT_CAPACITY];
extern char g_emptyDecorPrefix[TOWN_EMPTY_TEXT_CAPACITY];
extern char g_emptyCharsText[TOWN_EMPTY_TEXT_CAPACITY];
extern char g_emptyGoodsPrefix[TOWN_EMPTY_TEXT_CAPACITY];
extern char g_emptyTitleText[TOWN_EMPTY_TEXT_CAPACITY];
extern char g_emptyShipNameText[TOWN_EMPTY_TEXT_CAPACITY];
extern char g_emptyShopNameText[TOWN_EMPTY_TEXT_CAPACITY];
extern VAPI_DISPATCH_OBJECT *g_twn2dDispatch;
extern VAPI *g_twn2dApi;
extern API2D *g_twn2dApi2d;
extern SOUND_API *g_twn2dSound;
extern byte g_blendShift[TOWN_BLEND_SHIFT_CAPACITY];
extern char g_surfacePathCache[UI_TRACKED_SURFACE_CAPACITY][UI_SURFACE_PATH_CAPACITY];

extern char g_templateDefault[TOWN_INI_DEFAULT_VALUE_CAPACITY];

extern char g_templateDelimiter;
extern char g_appDelimiter;

extern dword g_transparentOverlay;

extern char g_emptyWeaponPrefix[TOWN_EMPTY_TEXT_CAPACITY];
extern char g_emptyShipName[TOWN_EMPTY_TEXT_CAPACITY];
extern char g_emptyShipImagePrefix[TOWN_EMPTY_TEXT_CAPACITY];
extern char g_emptyIslandTitle[TOWN_EMPTY_TEXT_CAPACITY];
extern char g_emptyHullText[TOWN_EMPTY_TEXT_CAPACITY];
extern char g_emptyRigText[TOWN_EMPTY_TEXT_CAPACITY];
extern char g_emptyBuyText[TOWN_EMPTY_TEXT_CAPACITY];
extern char g_emptyHullSumText[TOWN_EMPTY_TEXT_CAPACITY];
extern char g_emptyRigSumText[TOWN_EMPTY_TEXT_CAPACITY];
extern char g_minusSign[TOWN_MINUS_SIGN_CAPACITY];
extern PLAYER *g_fleetShips[PLAYER_CHILD_CAPACITY];

extern char g_pathPrefix[TOWN_PATH_PREFIX_CAPACITY];

#endif
