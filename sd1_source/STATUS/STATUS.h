#ifndef _STATUS_H_
#define _STATUS_H_

#include "STATUS_data.h"
#include "api2d.h"
#include "d_types.h"
#include "font.h"
#include "path.h"
#include "entity.h"
#include "entity_base.h"
#include "game_data.h"
#include "game_date.h"
#include "player_types.h"
#include "idf_reader.h"
#include "log.h"
#include "message.h"
#include "service.h"
#include "ui_types.h"
#include "ui_panel.h"
#include "vapi.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define STATUS_UI_WIDGET_CAPACITY 16
#define STATUS_LOG_BUTTON_COUNT 16
#define STATUS_TYPE_IMAGE_ROW_COUNT 8
#define STATUS_TYPE_IMAGE_COLUMN_COUNT 8
#define STATUS_SCROLL_BUTTON_IMAGE_COUNT 5
#define STATUS_PARTY_CAPACITY 8
#define STATUS_SCREEN_COUNT 5
class SOUND_API;
class WORLD_DATA;
class CControl;
class CButton;
class CEdit;
class CScroll;
class STATUS_UI_MANAGER;
class UI_PANEL;
class CLogBook;
class CSChest;
class CSGoods;
class CSShip;
class CSStuff;
class STATUS;

#include "world_data.h"

#include "ui_controls.h"
#include "ui_globals.h"

#define STATUS_TITLE_COUNT 64
#define STATUS_LOG_LABEL_COUNT 4
#define STATUS_LOG_LINE_CAPACITY 16385
#define STATUS_LOG_LINEBREAK_PAIR_LENGTH 2
#define STATUS_LOG_WRAP_MARGIN 20
#define STATUS_LOG_LAST_PAGE_OFFSET 20
#define STATUS_ITEM_SURFACE_COUNT 4
#define STATUS_SCROLL_BUTTON_COUNT 2

#define STATUS_MARQUE_COUNT NATION_COUNT
#define STATUS_TEXT_CAPACITY 256
#define STATUS_TEXTURE_PATH_CAPACITY 4096
#define STATUS_LANGUAGE_NAME_CAPACITY 256
#define STATUS_TAVERN_NAME_CAPACITY 68
#define STATUS_ITEM_TEXT_CAPACITY 128
#define STATUS_ITEM_ALT_TEXT_CAPACITY 128
#define STATUS_ITEM_FONT_CAPACITY 128
#define STATUS_LABEL_TEXT_CAPACITY 256
#define STATUS_LABEL_FONT_CAPACITY 64

#define STATUS_EMPTY_TEXT_CAPACITY 4
#define STATUS_EMPTY_PATH_CAPACITY 8
#define STATUS_EMPTY_LANGUAGE_CAPACITY 8
#define STATUS_DEFAULT_STRING_CAPACITY 12

class CScroll : public CControl
{
public:
    CScroll();
    ~CScroll();
    int Setup(dword id, RECT *rect, dword pageSize, dword orientation, dword user);
    void UpdateThumb();
    void SetPageSize(int pageSize);
    void SetPos(int pos);
    void SetRange(int pos, int minPos, int maxPos);
    virtual void Update();
    virtual dword ProcessMessage(int *point, dword event, dword x, dword y);

    virtual void SetEnabled(dword)
    {
    }

    byte pad_17C[8];
    int m_pos;
    int m_min;
    int m_max;
    int m_thumbSize;
    int m_thumbPos;
    int m_pageSize;
    CControl *m_buttons[STATUS_SCROLL_BUTTON_COUNT];
    int m_drawMode;
    int unk_1A8;
    int unk_1AC;
    int unk_1B0;
    int m_orientation;
    int m_dirty;
};

class UI_2D;

struct STATUS_TAVERN_INFO
{
    char m_name[STATUS_TAVERN_NAME_CAPACITY];
    int m_crewAvailable;
    byte unk_048[0x200];
    int m_year;
    int m_month;
    int m_day;
    byte unk_254[0xC0];
};

struct STATUS_TAVERN_LIST
{
    int m_count;
    STATUS_TAVERN_INFO m_entries[1];
};

struct STATUS_ITEM_DESC
{
    char m_text[STATUS_ITEM_TEXT_CAPACITY];
    char m_altText[STATUS_ITEM_ALT_TEXT_CAPACITY];
    char m_fontName[STATUS_ITEM_FONT_CAPACITY];
    int m_dx;
    int m_dy;
    int unk_188;
    int unk_18C;
    int m_type;
    int m_surfaces[STATUS_ITEM_SURFACE_COUNT];
    int unk_1A4[10];
    CControl *m_control;
};

struct STATUS_LABEL_DESC
{
    char m_text[STATUS_LABEL_TEXT_CAPACITY];
    RECT m_rect;
    int m_x;
    int m_y;
    char m_fontName[STATUS_LABEL_FONT_CAPACITY];
    int m_fontSize;
    int m_flags;
    int unk_160;
    int unk_164;
    int unk_168;
    int unk_16C;
    dword m_color;
};

class STATUS_UI_MANAGER
{
public:
    STATUS_UI_MANAGER();
    ~STATUS_UI_MANAGER();
    void Add(UI_PANEL *panel);
    void Remove(UI_PANEL *panel);
    dword Realize();
    dword Execute(dword delta);
    dword Broadcast(dword msg);
    void BringToFront(int index);
    dword Dispatch(dword iMsg, dword wParam, dword lParam);

    UI_PANEL *m_widgets[STATUS_UI_WIDGET_CAPACITY];
    int m_modal;
    int m_count;
    int m_hover;
    int m_prevHover;
};

class CLogBook : public UI_PANEL
{
public:
    CLogBook();
    ~CLogBook();

    virtual void Init();
    virtual void Start();
    virtual BOOL Realize();
    virtual BOOL Execute(DWORD delta);
    virtual BOOL ProcessMessage(DWORD iMsg, DWORD wParam, DWORD lParam);

    void SetCurrentQuest(long q);
    char *LoadFile(char *filename);
    void ListPages(char *t);
    void NewPage(long delta);
    static void __fastcall ButtonCallback(CButton *b, char *Temp);
    static void __fastcall EditHelpCallback(CEdit *e, char *Temp);

    char m_marqueText[STATUS_MARQUE_COUNT][STATUS_TEXT_CAPACITY];
    STATUS_LABEL_DESC m_labels[STATUS_LOG_LABEL_COUNT];
    STATUS_ITEM_DESC m_buttons[STATUS_LOG_BUTTON_COUNT];
    STATUS_ITEM_DESC m_titles[STATUS_TITLE_COUNT];
    STATUS_ITEM_DESC m_itemDesc;
    char *m_questText;
    RECT m_nationRects[NATION_COUNT];
    byte pad_9E54[0x40];
    CEdit *m_editPage1;
    CEdit *m_editPage2;
    char *m_lines[STATUS_LOG_LINE_CAPACITY];
    int m_lineCount;
    int m_firstLine;
    int m_currentQuest;
    UI_2D *m_wrapper;
};

class STATUS : public Entity, public ENTITY_BASE_FIELDS
{
public:
    virtual ~STATUS();
    virtual BOOL Init(void *__api);
    virtual long Execute(dword DeltaTime);
    virtual long Realize(dword DeltaTime, long viewport_index);
    virtual long ProcessMessage(dword iMsg, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pMData);

    int m_cursorImage;
};

BOOL __fastcall IsEditCharAllowed(unsigned char ch);
extern FONT *g_uiFont;
extern WORLD_DATA *g_data;
extern STATUS_UI_MANAGER g_ui;
extern char g_cacheNames[UI_SURFACE_CAPACITY][UI_SURFACE_PATH_CAPACITY];
extern int g_defaultValueB;
extern int g_defaultValueC;
extern char g_texturePath[STATUS_TEXTURE_PATH_CAPACITY];

extern CLogBook *g_logBook;
extern CSChest *g_chest;
extern CSGoods *g_goods;
extern CSShip *g_ship;
extern CSStuff *g_stuff;

extern int g_textureTrans;
extern int g_textureWhite;
extern struct ENGINE_CONFIG *g_localeInfo;
extern char g_languageName[STATUS_LANGUAGE_NAME_CAPACITY];
extern byte g_unk_25D68[0x154];

extern float g_scaleXBase;
extern float g_scaleYBase;
extern int g_fontScale;
extern int *g_playerCrewPtr;
extern int *g_playerRankNumPtr;
extern int g_typeImages[STATUS_TYPE_IMAGE_ROW_COUNT][STATUS_TYPE_IMAGE_COLUMN_COUNT];
extern int g_scrollThumbTopImage;
extern int g_scrollThumbMiddleImage;
extern int g_scrollThumbBottomImage;
extern int g_scrollButtonImages[STATUS_SCROLL_BUTTON_COUNT][STATUS_SCROLL_BUTTON_IMAGE_COUNT];
extern char g_logbookEmptyText[STATUS_EMPTY_TEXT_CAPACITY];
extern char g_logbookNoPageText[STATUS_EMPTY_TEXT_CAPACITY];
extern int *g_playerGoldPtr;
extern STATUS_TAVERN_INFO *g_tavernInfo;
extern PLAYER *g_party[STATUS_PARTY_CAPACITY];
extern PLAYER *g_partyPlayer;
extern int g_partyShipIndex;
extern int g_partyCount;
extern int g_partyIndex;
extern UI_PANEL *g_screens[STATUS_SCREEN_COUNT];
extern int g_prevScreen;
extern int g_screenChanged;
extern int g_screenFlag;
extern char g_emptyPathDir[STATUS_EMPTY_PATH_CAPACITY];
extern int g_goodsSelectCounter;
extern int g_goodsTexturePrefix;
extern char g_officerNormalPrefix[STATUS_EMPTY_TEXT_CAPACITY];
extern char g_officerSelectedPrefix[STATUS_EMPTY_TEXT_CAPACITY];
extern char g_skillSelectedPrefix[STATUS_EMPTY_TEXT_CAPACITY];
extern char g_skillNormalPrefix[STATUS_EMPTY_TEXT_CAPACITY];
extern char g_officerSkillEmptySign[STATUS_EMPTY_TEXT_CAPACITY];
extern char g_officerEmptyText[STATUS_EMPTY_TEXT_CAPACITY];
extern char g_crewAvailableEmptyText[STATUS_EMPTY_TEXT_CAPACITY];
extern char g_crewModeEmptyText[STATUS_EMPTY_TEXT_CAPACITY];
extern char g_crewPriceEmptyText[STATUS_EMPTY_TEXT_CAPACITY];
extern char g_crewAmountEmptyText[STATUS_EMPTY_TEXT_CAPACITY];
extern VAPI_DISPATCH_OBJECT *g_dispatchUi;
extern SOUND_API *g_sound;

extern float g_editHelpExtraWidth;
extern const float g_zeroFloat;
extern float g_rankThresholdScale;
extern float g_scaleYBaseFactor;
extern float g_scaleXBaseFactor;
extern float g_fontScaleBias;
extern double g_typeIconScale;
extern float g_cargoWeightScale;
extern float g_wheelDeltaScale;
extern float g_riggingBitScale;
extern float g_percentScale;
extern float g_cursorOffsetScale;
extern float g_scrollThumbPadding;
extern float g_screenRoundingBias;

extern char g_stateSuffixes[UI_BUTTON_SUFFIX_COUNT][UI_BUTTON_SUFFIX_CAPACITY];
extern char g_defaultStrings[STATUS_DEFAULT_STRING_CAPACITY];
extern char g_emptyLanguage[STATUS_EMPTY_LANGUAGE_CAPACITY];
extern word g_texturePrefixA;
extern word g_texturePrefixB;
extern dword g_blendColorKey;
extern dword g_blendAvg;
extern byte g_blendShift;
extern dword g_blendPixA;
extern dword g_blendPixB;

inline int ParseStatusIntOrDefault(const char *text, int defaultValue)
{
    int value = defaultValue;
    if (text)
    {
        sscanf(text, "%d", &value);
    }
    return value;
}

char *__fastcall STATUS_CutToken(const char *src, char *dst, const char *delims);
void __fastcall STATUS_GetIniRect(const char *app, const char *key, int flags, int dx, int dy, int surface, RECT *out);
void __fastcall STATUS_ParseRect(const char *value, RECT *rect, int *outX, int *outY);
int __fastcall STATUS_CreateText(const char *app, const char *key, int surface, STATUS_ITEM_DESC *desc);
CEdit *__fastcall STATUS_CreateEdit(const char *app, const char *key, int surface, int id, int callback, void *thisArg,
                                    UI_2D *wrapper);
int __fastcall STATUS_CreateLabel(const char *app, const char *key, int surface, STATUS_LABEL_DESC *desc, int baseX,
                                  int baseY, int textFlags, int drawNow);
int __fastcall STATUS_CreateButton(const char *app, const char *key, int surface, int id, int stateFlags,
                                   int buttonFlags, int callback, void *thisArg, STATUS_ITEM_DESC *desc,
                                   UI_2D *wrapper);

inline void __fastcall STATUS_DrawFrame(const char *app, const char *key, int surface)
{
}
void __fastcall STATUS_SwitchScreen(int screen);
int __fastcall STATUS_FileExists(const char *name);
void __fastcall STATUS_LoadGoods(void);
void __fastcall STATUS_LoadShipList(void);

const char *__fastcall FindMarker(const char *text, const char *marker);
void __fastcall RegisterApi2D(API2D *api2d);
void __fastcall SetCurrentSurface(dword surface);
void __stdcall SetRenderScale(float sx, float sy);
BOOL __fastcall GetCursorPoint(LPPOINT point);
void __fastcall AddToSurfaceCache(dword handle);
void __fastcall ReleaseSurfaces();
dword __fastcall CreateSurface(RECT *rect);
void __fastcall ClipRects(RECT *src, RECT *dst, RECT *bounds);
int __fastcall BlitSurface(int targetSurface, int sourceSurface, RECT *rect, int dx, int dy, int flag);
int __fastcall BlitRect(int surface, int image, RECT *rect, dword, dword, dword blendFlags);
int __fastcall LoadCachedImage(const char *name, const char *prefix);
void __fastcall ClipScreenRects(RECT *src, RECT *dst);
int __fastcall BlitImage(dword surface, int image, RECT *rect, int dx, int dy, int blendFlags);
int __fastcall LoadImageTextureRaw(const char *name, dword flags, RECT *rect);
int __fastcall CreateManagedImage(dword surface, dword image, dword flags);
int __fastcall CreateManagedImageB(dword surface, dword image);
int __fastcall CreateManagedImageC(dword surface, dword image, dword flags);
int __fastcall LoadTextureName(const char *name, const char *prefix);
int __fastcall BlitImageAuto(int surface, int image, int dx, int dy, int blendFlags);
int __fastcall BlitImageRect(int surface, int image, RECT *dst, int blendFlags);
int __fastcall BlitImageRects(int surface, int image, RECT *src, RECT *dst, int flag);
int __fastcall DrawImageRect(int image, int dx, int dy, int blendFlags);
void __fastcall DrawImageRaw(int surface, int image, RECT *dst, RECT *src, int blendFlags);

long __cdecl STATUS_DrawText(FONT *font, char *face, int size, int surface, int x, int y, int flags, int flags2,
                             COLORREF color, char *fmt, ...);

#endif
