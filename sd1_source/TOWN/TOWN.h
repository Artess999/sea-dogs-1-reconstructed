#ifndef _TOWN_H_
#define _TOWN_H_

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
#include "ui_types.h"
#include "game_data.h"
#include "idf.h"
#include "sound_api.h"
#include "api2d.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "TOWN_strings.h"

struct TWN_GAME_SHIP;

// ---------------------------------------------------------------------------
// Engine interfaces.
// ---------------------------------------------------------------------------

struct TOWN_GAME_INFO
{
    byte unk_00[0x74];
    char m_name[0x40];
};

// IDF reader / world data.
#include "twn_idf.h"

struct TOWN_SHIP_MODEL_REF
{
    byte pad_000[0x4F8];
    char filename[0x104];
};

class TWN_DATA
{
public:
    TWN_DATA();
    ~TWN_DATA();

    const char *GetField(int index, const char *name)
    {
        strcpy(m_default, g_strZero);
        const char *value = m_idf.GetField(index, name);
        if (!value)
            return m_default;
        return value;
    }

    int LoadShips();
    int LoadCannons();
    int LoadNations();
    int LoadOfficers();
    int LoadItems();
    int LoadSkills();
    int LoadIslands();
    int FindShip(const char *filename);
    int FindIsland(const char *name);
    void CheckAll();

    TWN_IDF m_idf;                       // +0x000 .. +0x222BF
    GAME_SHIP_RECORD m_ships[64];        // +0x222C0 .. +0x25ABF
    int m_shipCount;                     // +0x25AC0
    int m_maxShipClass;                  // +0x25AC4
    byte pad_25AC8[0x5C];                // +0x25AC8 .. +0x25B23
    int unk_25B24;                       // +0x25B24
    GAME_CANNON_RECORD m_cannons[32];    // +0x25B28 .. +0x270A7
    int m_cannonCount;                   // +0x270A8
    GAME_NATION_RECORD m_nations[5];     // +0x270AC .. +0x275E7
    int m_nationCount;                   // +0x275E8
    GAME_ISLAND_RECORD m_islands[48];    // +0x275EC .. +0x2AB2B
    int m_islandCount;                   // +0x2AB2C
    int unk_2AB30;                       // +0x2AB30
    int unk_2AB34;                       // +0x2AB34
    GAME_OFFICER_RECORD m_officers[16];  // +0x2AB38 .. +0x2BCB7
    int m_officerCount;                  // +0x2BCB8
    GAME_ITEM_RECORD m_items[128];       // +0x2BCBC .. +0x31EBB
    int m_itemCount;                     // +0x31EBC
    GAME_SKILL_RECORD m_skills[32];      // +0x31EC0 .. +0x3383F
    int m_skillCount;                    // +0x33840
    char m_default[0x40];                // +0x33844 .. +0x33883
};

// ---------------------------------------------------------------------------
// UI base and message-box window.
// ---------------------------------------------------------------------------

typedef void(__fastcall *TOWN_WINDOW_CALLBACK)(dword arg, dword button);

class TWN_2D;
class TWN_FONT;
class TWN_CONTROL;
class TWN_BUTTON;
class TWN_TEXTPANEL;
class TWN_EDITBOX;

class TWN_WINDOW_BASE
{
public:
    TWN_WINDOW_BASE()
    {
        m_active = 1;
        m_created = 0;
        m_backgroundSurface = 0xFFFFFFFF;
        m_screenSurface = 0xFFFFFFFF;
        m_redraw = 1;
        unk_040 = 0;
        m_canBringToFront = 0;
        m_modal = 0;
        unk_05C = 0;
        m_refresh = 1;
    }

    virtual void Create() = 0;
    virtual void Show() = 0;
    virtual int Activate() = 0;
    virtual int AlwaysOne();
    virtual int Update() = 0;
    virtual int MouseMove(int delta) = 0;
    virtual int Input(int event, int wParam, int lParam) = 0;
    virtual BOOL OnNotify(void *message) = 0;
    virtual void NoopArg(int value);

    virtual void Noop()
    {
    }

    dword m_backgroundSurface;

    dword m_screenSurface;

    dword unk_00C;
    dword m_created;
    dword m_active;
    dword m_offsetX;
    dword m_offsetY;
    dword unk_020;
    dword unk_024;
    dword unk_028;
    dword unk_02C;
    dword unk_030;
    dword unk_034;
    dword m_redraw;
    dword m_refresh;
    dword unk_040;

    union
    {
        RECT m_screenRect;

        struct
        {
            LONG m_rectLeft;
            LONG m_rectTop;
            LONG m_rectRight;
            LONG m_rectBottom;
        };
    };

    dword m_canBringToFront;
    dword m_modal;
    dword unk_05C;
};

struct TWN_DIALOG_SLOT
{
    char m_text[0x80];
    char m_text1[0x100];
    int m_x;
    int m_y;
    byte pad_188[8];
    int m_type;
    int m_surfaces[4];
    byte pad_1A4[0x28];
    TWN_BUTTON *m_widget;
};

class TWN_WINDOW : public TWN_WINDOW_BASE
{
public:
    TWN_WINDOW();
    ~TWN_WINDOW();

    virtual void Create();
    virtual void Show();
    virtual int Activate();
    virtual int Update();
    virtual int MouseMove(int delta);
    virtual int Input(int event, int wParam, int lParam);
    virtual BOOL OnNotify(void *message);

    void OpenDialog(int image, char *source, int callbackData, int flags, int callback);

    TWN_DIALOG_SLOT m_slots[5];
    int m_buttonOrder[5];
    int m_currentButton;
    int m_buttonCount;
    TWN_2D *m_ui2d;
    TWN_TEXTPANEL *m_editControl;
    dword m_frameImage;

    union
    {
        RECT m_frameRect;
        int m_frame[4];
    };

    dword m_callbackData;
    dword m_dialogFlags;
    TOWN_WINDOW_CALLBACK m_callback;
};

// ---------------------------------------------------------------------------
// Widgets.
// ---------------------------------------------------------------------------

typedef void *(__fastcall *TOWN_NOTIFY)(void *widget, dword user);

class TWN_CONTROL
{
public:
    TWN_CONTROL();
    ~TWN_CONTROL();

    virtual void SetText(const char *text);

    virtual void Update()
    {
    }

    virtual int Process(POINT *pt, int event, int wParam, int lParam);
    virtual BOOL PointInRect(RECT *pointRect, RECT *boundsRect);
    virtual void SetActive(int active);

    virtual void OnEvent()
    {
    }

    virtual int SetSize(int size);
    virtual BOOL OffsetPosition(int dx, int dy);

    void *m_owner;          // +0x004
    int m_type;             // +0x008
    RECT m_rect;            // +0x00C
    int m_id;               // +0x01C
    int m_state;            // +0x020
    int m_result;           // +0x024
    int m_flags;            // +0x028
    dword m_color;          // +0x02C
    byte pad_030[0x14];     // +0x030 .. +0x043
    dword m_userData;       // +0x044
    dword m_dragAccum;      // +0x048
    int m_enabled;          // +0x04C
    int m_inputActive;      // +0x050
    byte pad_054[0x10];     // +0x054 .. +0x063
    dword m_lastEvent;      // +0x064
    dword m_lastWParam;     // +0x068
    dword m_lastLParam;     // +0x06C
    int m_repeatPeriod;     // +0x070
    TWN_FONT *m_font;       // +0x074
    int m_fontSize;         // +0x078
    char m_fontName[0x80];  // +0x07C .. +0x0FB
    char m_title[0x80];     // +0x0FC .. +0x17B
};

class TWN_BUTTON : public TWN_CONTROL
{
public:
    TWN_BUTTON(void *owner);
    int Setup(int id, RECT *rect, int state, int flags, int callback, int userData);

    virtual void Update();
    virtual int Process(POINT *pt, int msg, int wParam, int lParam);
    virtual BOOL PointInRect(RECT *pointRect, RECT *boundsRect);
    virtual void SetActive(int active);

    void SetState(int state);
    void SetEnabledState(int enabled);

    int unk_17C;
    TOWN_NOTIFY m_callback;
    int m_dragX;
    int m_dragY;
    int m_dragging;
    int m_dragOffset;
    int m_dragStep;
};

class TWN_TEXTPANEL : public TWN_CONTROL
{
public:
    TWN_TEXTPANEL();
    int Setup(int tag, RECT *rect, const char *fontName, int fontSize, int surface, int callback, int userData);
    void SetLineHeight(int lineHeight);
    int Layout(int mode, const char *text, int maxWidth);

    using TWN_CONTROL::SetText;
    void SetText(char *text);
    int SetText(int value);
    int InputChar(unsigned int ch);
    void HandleKey(int key);
    int SetInputEnabled(int value);

    virtual void Update();
    virtual int Process(POINT *pt, int event, int wParam, int lParam);
    virtual void SetActive(int active);
    virtual void OnEvent();

    dword m_tag;
    TEXT_LINE m_lines[512];
    int m_lineCount;
    int m_cursor;
    int m_topLine;
    int m_visibleLines;
    int m_blinkState;
    int m_activeLine;
    int m_lineOffset;
    char m_text[0x1000];
    char m_maskedText[0x1000];
    int m_clearFlag;
    int m_maxLen;
    int m_mode;
    int m_clickLine;
    int m_lineHeight;
    int m_maxWidth;
    int m_inputEnabled;
    int m_measuredHeight;
    int pad_39BC;
    int m_redraw;
    dword m_surface;
    int pad_39C8;
    int m_relayout;
    TOWN_NOTIFY m_callback;
};

class TWN_EDITBOX : public TWN_CONTROL
{
public:
    TWN_EDITBOX();
    int Setup(int id, RECT *rc, int pageSize, int callback, int userData);
    int Reset();
    void UpdateScrollBar();
    void SetPageSize(int pageSize);
    void SetScrollPos(int position);
    void SetScrollRange(int position, int minPos, int maxPos);

    virtual void Update();
    virtual int Process(POINT *pt, int event, int wParam, int lParam);
    virtual void SetActive(int active);

    int unk_17C;
    int unk_180;
    int m_scrollPos;
    int m_scrollMin;
    int m_scrollMax;
    int m_thumbSize;
    int m_thumbPos;
    int m_pageSize;
    TWN_BUTTON *m_scrollUp;
    TWN_BUTTON *m_scrollDown;
    int unk_1A4;
    int m_visible;
    int unk_1AC;
    int unk_1B0;
    int m_callback;
    int m_dirty;
};

// ---------------------------------------------------------------------------
// 2D manager / font / path.
// ---------------------------------------------------------------------------

class TWN_2D
{
public:
    TWN_2D(VAPI *api, void *cookie);
    ~TWN_2D();

    void SetViewport(int x, int y);
    TWN_BUTTON *CreateButton(int id, RECT *rc, int state, int flags, int callback, int userData);
    TWN_TEXTPANEL *CreateTextPanel(int tag, RECT *rc, TWN_FONT *font, const char *fontName, int fontSize, int surface,
                                   int callback, int user);
    TWN_EDITBOX *CreateEditBox(int id, RECT *rc, int pageSize, int callback, int userData);
    void AttachEditBoxButtons(TWN_EDITBOX *edit, RECT *rc1, RECT *rc2, int state, int extraFlags);
    int Reset();
    int SetModal(int mode);
    int ProcessEvent(POINT *pt, int event, int wParam, int lParam);

    VAPI *m_api;                  // +0x000
    void *m_owner;                // +0x004
    int m_closeFlag;              // +0x008
    int m_drawX;                  // +0x00C
    int m_drawY;                  // +0x010
    int m_moveX;                  // +0x014
    int m_moveY;                  // +0x018
    TWN_CONTROL *m_widgets[512];  // +0x01C .. +0x81B
    int m_widgetCount;            // +0x81C
    int m_active;                 // +0x820
    int m_viewportX;              // +0x824
    int m_viewportY;              // +0x828
    int m_mouseDown;              // +0x82C
    int m_modal;                  // +0x830

    union
    {
        void *m_cookie;  // +0x834
        void(__fastcall *m_callback)(TWN_2D *self, int arg);
    };
};

struct TWN_FONT_GLYPH
{
    int unk_00;
    unsigned int cx;
    int unk_08;
};

struct TWN_FONT_ENTRY
{
    union
    {
        TWN_FONT_GLYPH wrap[5];

        struct
        {
            byte pad_000[0x38];
            int height;
        };
    };

    char faceName[0x100];
    int bold;
    HFONT font;
    TWN_FONT_GLYPH glyphs[251];  // +0x144 .. +0xD07
    int unk_D08;                 // +0xD08 .. +0xD0B
};

union TWN_FONT_TAIL
{
    TWN_FONT_GLYPH wrap[5];

    struct
    {
        TWN_FONT_GLYPH wrap_251_254[4];
        int wrap_255_width;
        int pad_34;
        int fontCount;
    };
};

class TWN_PATH;

class TWN_FONT
{
public:
    TWN_FONT(VAPI *api, API2D *api2d);
    ~TWN_FONT();

    int GetFont(char *faceName, int size);
    int GetFontId(const char *faceName, int size);
    int *MeasureFont(int fontId, const char *str, int *outWidth, int *outHeight);
    int *MeasureText(char *faceName, int size, int flags, const char *chars, int *outWidth, int *outHeight);
    void BlendSurfaces(int destSurface, int sourceSurface);
    void ClipBlit(int surface, RECT *srcRect, RECT *dstRect);

    union
    {
        struct
        {
            VAPI *m_api;       // +0x000
            API2D *m_api2d;    // +0x004
            dword m_surface;   // +0x008
            HDC m_hdc;         // +0x00C
            dword unk_10;      // +0x010
            float m_scale;     // +0x014
            int unk_18;        // +0x018
            int unk_1C;        // +0x01C
            int unk_20;        // +0x020
            int m_avgR;        // +0x024
            int m_avgG;        // +0x028
            int m_avgB;        // +0x02C
            int m_hasAvg;      // +0x030
            TWN_PATH *m_path;  // +0x034
        };

        struct
        {
            TWN_FONT_ENTRY m_fonts[196];  // +0x00000 .. +0x9FD2F
            TWN_FONT_TAIL m_tail;         // +0x9FD30 .. +0x9FD6B
        };
    };
};

class TWN_PATH
{
public:
    TWN_PATH(const char *file, const char *dir, const char *lang);
    ~TWN_PATH();
    void ResolveTemplate(char *source);
    void ResolveKey(char *buffer, const char *token);
    const char *ResolveApp(const char *app, char *source);
    void ReadKey(const char *app, const char *key, char *out);
    char *GetKey(const char *app, const char *key);
    void GetKeyInto(const char *app, const char *key, char *source);
    void ResolveText(char *source);
    void GetRectKey(const char *app, const char *key, int *out, float scaleX, float scaleY);
    void GetIntList(const char *app, const char *key, int *out, int count);

    char m_dir[0x100];        // +0x000 .. +0x0FF
    char m_value[0x400];      // +0x100 .. +0x4FF
    char m_interface[0x100];  // +0x500 .. +0x5FF
    char m_language[0x100];   // +0x600 .. +0x6FF
};

struct TWN_UI_MANAGER
{
    TWN_UI_MANAGER();
    ~TWN_UI_MANAGER();
    void UiAdd(void *widget);
    int UiRemove(void *widget);
    int UiUpdate();
    int UiMouseMove(int delta);
    int UiNotify(int message);
    void UiBringToFront(int index);
    int UiDispatch(int event, int wParam, int lParam);

    void *widgets[16];  // +0x00 .. +0x3F
    dword redrawAll;    // +0x40
    int count;          // +0x44
    int active;         // +0x48
    int pressed;        // +0x4C
};

struct TWN_UI_FORMAT
{
    union
    {
        char text[0x100];

        struct
        {
            char caption[0x80];
            char caption2[0x80];
        } button;
    } head;

    char run[0x80];
    int x;
    int y;
    int unk_188[2];
    int type;
    dword surfaces[4];
    byte unk_1A4[0x28];
    TWN_BUTTON *widget;
};

inline int TwnGetFontId(TWN_FONT *font, char *face, int size)
{
    return font->GetFontId(face, size);
}

inline void TwnMeasureText(TWN_FONT *font, char *face, int size, int flags, const char *chars, int *outWidth,
                           int *outHeight)
{
    font->MeasureText(face, size, flags, chars, outWidth, outHeight);
}

// ---------------------------------------------------------------------------
// Helpers.
// ---------------------------------------------------------------------------

const char *__fastcall TWN_FindToken(const char *text, const char *token);
void __fastcall TWN_FillRect(int image, int id, int left, int top, int right, int bottom, RECT *out);
int __fastcall TWN_SyncLayoutRect(const char *app, const char *key, int surface);
void __fastcall TWN_LoadLayoutRect(const char *app, const char *key, int id, int dx, int dy, int image, RECT *out);
int __fastcall TWN_LayoutPositions(const char *layout, RECT *rect, int *xOut, int *yOut);
int __fastcall TWN_ParseFormat(const char *app, const char *key, int surface, void *out);
int __fastcall TWN_CreateText(const char *app, const char *key, int surface, int tag, int callback, int owner,
                              TWN_2D *r2d);
int __fastcall TWN_ParseFormatEx(const char *app, const char *key, int surface, void *out, int offsetX, int offsetY,
                                 int flags, int draw);
int __fastcall TWN_CreateButton(const char *app, const char *key, int surface, int id, int style, int widgetFlags,
                                int callback, int owner, void *slot, TWN_2D *r2d);
int __fastcall TWN_DrawTextBlock(TWN_TEXTPANEL *panel, TWN_WINDOW *window);
int __fastcall TWN_CreateTextBox(const char *app, const char *key, void *surface, TWN_2D *r2d, int id, void *desc,
                                 int callback, int owner);

long __cdecl TWN_DrawText(TWN_FONT *font, char *face, int size, int surface, int x, int y, int flags, int flags2,
                          COLORREF color, const char *fmt, ...);

void __fastcall TWN_NoopCallback(void *);
int __fastcall TWN_RegisterApi2D(API2D *api2d);
void __fastcall TWN_SetCurrentSurface(dword surface);
void __stdcall TWN_SetScale(float sx, float sy);
int __fastcall TWN_FileExists(const char *name);
int TWN_BlitBackground();
void __fastcall TWN_ScaleRect(RECT *rc);
BOOL __fastcall TWN_GetCursor(POINT *pt);
int __fastcall TWN_LoadImageVariant(const char *name, const char *suffix, const char *prefix);
void TWN_ReleaseSurfaces();
int __fastcall TWN_CreateSurface(RECT *rc);
int __fastcall TWN_CreateImage(const char *name, const char *prefix);
int __fastcall TWN_LoadImage(const char *name, const char *prefix);
void __fastcall TWN_ReadFile(const char *name, void *buf, size_t size);
const char *__fastcall TWN_SplitToken(const char *s, char *out, const char *delim);
void __fastcall TWN_ClipScreenRects(RECT *src, RECT *dst);
void __fastcall TWN_ClipRects(RECT *src, RECT *dst, RECT *bounds);
void __fastcall TWN_Blit(int surface, int x, int y, int flag);
void __fastcall TWN_BlitImage(int surface, int image, int x, int y, int flag);
void __fastcall TWN_BlitRect(int surface, int image, RECT *rect, int flag);
void __fastcall TWN_BlitRectOffset(int surface, int image, RECT *rect, int dx, int dy, int flag);
void __fastcall TWN_BlitScaled(int surface, int image, RECT *rect, int, int, int flag);
void __fastcall TWN_BlitRects(int surface, int image, RECT *dst, RECT *src, int flag);
void __fastcall TWN_BlitImageRect(int surface, int image, RECT *rect, int dx, int dy, int flag);

void __fastcall TWN_WindowButtonNotify(TWN_BUTTON *button, TWN_WINDOW *win);
void __fastcall TWN_WindowEditNotify(TWN_TEXTPANEL *edit, TWN_WINDOW *win);
int __fastcall TWN_FindShipIndex(const void *shipObject);
int __fastcall TWN_SwitchScreen(int index);
void __fastcall TWN_NoopCallback(void *);

// ---------------------------------------------------------------------------
// Globals.
// ---------------------------------------------------------------------------

extern TWN_PATH *g_townPath;
extern TWN_FONT *g_townFont;
extern VAPI *g_api;
extern VAPI_DISPATCH_OBJECT *g_dispatch;
extern API2D *g_api2d;
extern SOUND_API *g_soundApi;
extern API2D *g_renderer;
extern TWN_DATA *g_worldData;

extern dword g_requestedScreen;
extern dword g_faceImage;
extern dword g_shipIndex;
extern dword g_priceModifier;
extern dword g_whiteOverlayImage;
extern dword g_tradeSkillBonus;
extern dword g_fleetCount;
extern dword g_activeScreen;
extern dword g_frameImages[32][8];
extern dword g_decorImages[10][8];
extern dword g_mainSurface;
extern dword g_sliderImages[3];
extern dword g_scrollUpNormal;
extern dword g_scrollUpHot;
extern dword g_scrollUpDown;
extern dword g_scrollDownNormal;
extern dword g_scrollDownHot;
extern dword g_scrollDownDown;
extern dword g_gameInfo;
extern TWN_WINDOW_BASE *g_screenWindows[32];
extern dword g_screenSwitchPending;
extern dword g_regionFlags;
extern dword g_lastFrameDelta;
extern dword g_regionEntry;
extern void *g_tradeWindow;
extern void *g_shipyardWindow;
extern void *g_dialogWindow;
extern TWN_GAME_SHIP *g_playerShip;
extern void *g_selectedShip;
extern dword g_goldPtr;
extern int *g_shipRankNumPtr;
extern void *g_crewCurPtr;
extern dword g_unk_1F550;
extern dword g_framesPerSecond;
extern dword g_secondAccumulator;
extern dword g_frameCounter;
extern char g_fmtSpeedrate[3];
extern char g_fmtTurnrate[3];
extern char g_fmtDamage[3];
extern char g_plusSign[2];
extern char g_spaceChar[2];
extern char g_xoDelim[2];
extern char g_yoDelim[2];
extern char g_xlDelim[2];
extern char g_ylDelim[2];
extern char g_xrDelim[2];
extern char g_yrDelim[2];
extern char g_textFontDelim[2];
extern char g_textFileQuote[2];
extern char g_textTextQuote[2];
extern char g_textRunQuote[2];
extern char g_controlFontDelim[2];
extern char g_controlTypeDelim[2];
extern char g_controlShadowDelim[2];
extern char g_controlDxQuote[2];
extern char g_controlDyQuote[2];
extern char g_formatFontDelim[2];
extern char g_formatTextQuote[2];
extern char g_formatDxQuote[2];
extern char g_formatDyQuote[2];
extern char g_buttonFontDelim[2];
extern char g_buttonFileQuote[2];
extern char g_buttonTypeDelim[2];
extern char g_buttonAltTextQuote[2];
extern char g_buttonTextQuote[2];
extern char g_buttonRunQuote[2];
extern char g_strPunctuationChars[17];
extern char g_emptyPathDir[4];
extern char g_emptyFramePrefix[4];
extern char g_emptyDecorPrefix[4];
extern char g_emptyCharsText[4];
extern char g_emptyGoodsPrefix[4];
extern char g_emptyTitleText[4];
extern char g_emptyShipNameText[4];
extern char g_emptyShopNameText[4];
extern dword g_twn2dDispatch;
extern dword g_twn2dApi;
extern dword g_twn2dApi2d;
extern dword g_twn2dSound;
extern dword g_blendPixel0;
extern dword g_srcPitch;
extern dword g_blendGreenMask;
extern dword g_dstPitch;
extern dword g_blendWidth;
extern dword g_blendPixel1;
extern dword g_blendHeight;
extern dword g_blendCol;
extern byte g_blendShift[4];
extern dword g_blendRow;
extern dword g_blendFillColor;
extern char g_fontLanguage[4];
extern char g_surfacePathCache[0x400][128];
extern dword g_trackedSurfaces[0x400];
extern dword g_trackedSurfaceCount;
extern word g_pathPrefixWordA;
extern word g_pathPrefixWordB;

extern dword g_draggedSurface;
extern dword g_dragOffsetX;
extern dword g_dragOffsetY;
extern float g_scaleX;
extern float g_scaleY;
extern dword g_currentSurface;
extern char g_assetDelimiter;
extern float g_uiScaleX;
extern float g_uiScaleY;
extern char g_readKeyDefault[4];
extern char g_getKeyDefault[4];
extern char g_templateDefault[4];

extern char g_templateOpenMarker[4];
extern char g_templateDelimiter;
extern char g_templateCloseMarker[4];
extern char g_appOpenMarker[4];
extern char g_appCloseMarker[4];
extern char g_appDelimiter;

extern dword g_screenLeft;
extern dword g_screenTop;
extern dword g_screenRight;
extern dword g_screenBottom;
extern dword g_transparentOverlay;
extern TWN_UI_MANAGER g_uiManager;

extern char g_emptyWeaponPrefix[4];
extern char g_emptyShipName[4];
extern char g_emptyShipImagePrefix[4];
extern char g_emptyIslandTitle[4];
extern char g_emptyHullText[4];
extern char g_emptyRigText[4];
extern char g_emptyBuyText[4];
extern char g_emptyHullSumText[4];
extern char g_emptyRigSumText[4];
extern char g_minusSign[4];
extern void *g_fleetShips[8];

extern char g_pathPrefix[4096];

#endif
