#ifndef _STATUS_H_
#define _STATUS_H_

#include "STATUS_data.h"
#include "api2d.h"
#include "d_types.h"
#include "entity.h"
#include "game_data.h"
#include "idf.h"
#include "log.h"
#include "message.h"
#include "service.h"
#include "ui_types.h"
#include "vapi.h"
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

class SOUND_API;
class STATUS_IDF;
class STATUS_DATA;
class STATUS_FONT;
class STATUS_PATH;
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

// ---------------------------------------------------------------------------
// Binary IDF reader (0x222C0 bytes).
// ---------------------------------------------------------------------------
class STATUS_IDF
{
public:
    STATUS_IDF();
    virtual ~STATUS_IDF();
    virtual BOOL Open(const char *filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char *FindField(int record, const char *fieldName);

    dword m_header0;              // +0x0004
    int m_recordCount;            // +0x0008
    dword m_header2;              // +0x000C
    dword m_fieldCount;           // +0x0010
    IDF_FIELD m_fields[32];       // +0x0014 .. +0x1093
    dword m_cacheEnabled;         // +0x1094
    int m_cacheCount;             // +0x1098
    int m_cacheNext;              // +0x109C
    dword m_cacheIds[32];         // +0x10A0 .. +0x111F
    IDF_CACHE_ENTRY m_cache[32];  // +0x1120 .. +0x2219F
    HANDLE m_hFile;               // +0x221A0
    dword m_currentRecord;        // +0x221A4
    dword unk_221A8;              // +0x221A8
    char m_filename[MAX_PATH];    // +0x221AC .. +0x222AF
    dword *m_offsets;             // +0x222B0
    dword *m_keys;                // +0x222B4
    dword unk_222B8;              // +0x222B8
    int m_lastFieldIndex;         // +0x222BC
};

// ---------------------------------------------------------------------------
// World data tables (0x33884 bytes).
// ---------------------------------------------------------------------------

class STATUS_DATA
{
public:
    STATUS_DATA();
    ~STATUS_DATA();

    int LoadShips();
    int LoadCannons();
    int LoadNations();
    int LoadOfficers();
    int LoadItems();
    int LoadSkills();
    int LoadIslands();
    void CheckAll();
    const char *GetField(int index, const char *name);
    int FindSkill(const char *name);
    int FindIsland(const char *name);

    STATUS_IDF m_idf;                // +0x0000 .. +0x222BF
    GAME_SHIP m_ships[64];           // +0x222C0 .. +0x25ABF
    int m_shipCount;                 // +0x25AC0
    int m_maxShipClass;              // +0x25AC4
    byte unk_25AC8[0x5C];            // +0x25AC8 .. +0x25B23
    dword unk_25B24;                 // +0x25B24
    GAME_CANNON m_cannons[32];       // +0x25B28 .. +0x270A7
    int m_cannonCount;               // +0x270A8
    GAME_NATION m_nations[5];        // +0x270AC .. +0x275E7
    int m_nationCount;               // +0x275E8
    GAME_ISLAND m_islands[48];       // +0x275EC .. +0x2AB2B
    int m_islandCount;               // +0x2AB2C
    dword unk_2AB30;                 // +0x2AB30
    dword unk_2AB34;                 // +0x2AB34
    GAME_OFFICER m_officers[16];     // +0x2AB38 .. +0x2BCB7
    int m_officerCount;              // +0x2BCB8
    GAME_ITEM m_items[128];          // +0x2BCBC .. +0x31EBB
    int m_itemCount;                 // +0x31EBC
    GAME_SKILL m_skills[32];         // +0x31EC0 .. +0x3383F
    int m_skillCount;                // +0x33840
    char m_scratch[0x40];            // +0x33844 .. +0x33883
};

// ---------------------------------------------------------------------------
// Localized INI path helper (0x700 bytes) and font manager (0x9FD6C bytes).
// ---------------------------------------------------------------------------
class STATUS_PATH
{
public:
    STATUS_PATH(const char *file, const char *dir, const char *lang);
    ~STATUS_PATH();

    const char *ResolveIni(char *source);
    const char *ResolveAt(const char *app, char *source);
    const char *ResolveHashString(char *buffer, const char *text);
    char *GetString(const char *app, const char *key);
    void GetValue(const char *app, const char *key, char *out);
    const char *GetText(const char *app, const char *key, char *source);
    void ExpandText(char *source);
    void GetRectScaled(const char *app, const char *key, int *out, float sx, float sy);
    void GetRect(const char *app, const char *key, int *out);
    void GetRectEx(const char *app, const char *key, int *out, float sx, float sy);
    void GetRectWithText(const char *app, const char *key, int *out, char *extra);
    int GetPair(const char *app, const char *key, int *out);
    void GetPairScaled(const char *app, const char *key, int *out, float sx, float sy);

    char m_dir[0x100];       // +0x000
    char m_key[0x400];       // +0x100
    char m_ini[0x100];       // +0x500
    char m_language[0x100];  // +0x600
};

struct STATUS_GLYPH
{
    int unk_00;  // +0x000
    int cx;      // +0x004
    int unk_08;  // +0x008
};

struct STATUS_FONT_ENTRY
{
    int height;                // +0x000
    char faceName[0x100];      // +0x004
    int bold;                  // +0x104
    HFONT font;                // +0x108
    STATUS_GLYPH glyphs[256];  // +0x10C .. +0xD0B
};

class STATUS_FONT
{
public:
    STATUS_FONT(VAPI *api, API2D *api2d);
    ~STATUS_FONT();

    int FitFont(char *faceName, int size);
    int GetFont(char *faceName, int size);
    void Measure(const char *str, int size, int flags, const char *sample, int *outHalf, int *outHeight);
    int GetFontId(const char *faceName, int size);
    void MeasureFont(int fontId, const char *str, int *outWidth, int *outHeight);
    void BlendSurfaces(int destSurface, int sourceSurface);
    void ClipBlit(dword surface, RECT *srcRect, RECT *dstRect);

    VAPI *m_api;                     // +0x000
    API2D *m_api2d;                  // +0x004
    dword m_surface;                 // +0x008
    HDC m_hdc;                       // +0x00C
    dword unk_10;                    // +0x010
    float m_scale;                   // +0x014
    int unk_18;                      // +0x018
    int unk_1C;                      // +0x01C
    int unk_20;                      // +0x020
    int m_avgR;                      // +0x024
    int m_avgG;                      // +0x028
    int m_avgB;                      // +0x02C
    int m_hasAvg;                    // +0x030
    STATUS_PATH *m_path;             // +0x034
    STATUS_FONT_ENTRY m_fonts[196];  // +0x038 .. +0x9FD67
    int m_fontCount;                 // +0x9FD68
};

// ---------------------------------------------------------------------------
// UI control classes.
// ---------------------------------------------------------------------------

#define UI_FONT_TYPE STATUS_FONT
#include "ui_controls.h"
#undef UI_FONT_TYPE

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

    byte pad_17C[8];    // +0x17C .. +0x183
    int m_pos;          // +0x184
    int m_min;          // +0x188
    int m_max;          // +0x18C
    int m_thumbSize;    // +0x190
    int m_thumbPos;     // +0x194
    int m_pageSize;     // +0x198
    CControl *m_buttons[2];  // +0x19C
    int m_drawMode;          // +0x1A4
    int unk_1A8;         // +0x1A8
    int unk_1AC;        // +0x1AC
    int unk_1B0;        // +0x1B0
    int m_orientation;  // +0x1B4
    int m_dirty;        // +0x1B8
};

// ---------------------------------------------------------------------------
// Per-panel UI wrapper (0x838 bytes): API2D factory and widget list.
// ---------------------------------------------------------------------------
class STATUS_UI_WRAPPER
{
public:
    STATUS_UI_WRAPPER(VAPI *api, dword cookie);
    ~STATUS_UI_WRAPPER();

    void SetMousePosition(dword x, dword y);
    void ReleaseWidgets();
    CButton *CreateButton(dword id, RECT *rect, int state, int flags, dword callback, dword user);
    CEdit *CreateEdit(dword id, RECT *rect, STATUS_FONT *font, const char *fontName, int fontSize, dword surface,
                      int callback, int user);
    CScroll *CreateCustomControl(dword id, RECT *rect, int pageSize, int orientation, int user);
    int RemoveWidget(CControl *widget);
    void UpdateAll();
    dword SetModal(dword modal);
    dword ProcessMessage(POINT *pt, dword msg, dword wParam, dword lParam);

    VAPI *m_api;               // +0x000
    void *m_owner;             // +0x004
    int m_closeFlag;           // +0x008
    POINT m_drawPos;           // +0x00C .. +0x013
    int m_moveX;               // +0x014
    int m_moveY;               // +0x018
    CControl *m_widgets[512];  // +0x01C .. +0x81B
    int m_widgetCount;         // +0x81C
    int m_active;              // +0x820
    int m_viewportX;           // +0x824
    int m_viewportY;           // +0x828
    int m_mouseDown;           // +0x82C
    int m_modal;               // +0x830
    dword m_user;              // +0x834
};

// ---------------------------------------------------------------------------
// Game player object reached through dispatch event 0xBC5 (0x10025EF4).
// Layout matches the shared player record (offsets used by STATUS only).
// ---------------------------------------------------------------------------
struct STATUS_DATE
{
    byte unk_00[0x38];  // +0x00 .. +0x37
    dword m_minute;     // +0x38
    dword m_hour;       // +0x3C
    dword m_day;        // +0x40
    dword m_month;      // +0x44
    dword m_year;       // +0x48
    dword unk_4C;       // +0x4C
    dword unk_50;       // +0x50
    dword unk_54;       // +0x54
    dword unk_58;       // +0x58
};

struct STATUS_TAVERN_INFO
{
    char m_name[0x44];    // +0x000 .. +0x043
    int m_crewAvailable;  // +0x044
    byte unk_048[0x200];  // +0x048 .. +0x247
    int m_year;           // +0x248
    int m_month;          // +0x24C
    int m_day;            // +0x250
    byte unk_254[0xC0];   // +0x254 .. +0x313
};

struct STATUS_TAVERN_LIST
{
    int m_count;                      // +0x000
    STATUS_TAVERN_INFO m_entries[1];  // +0x004
};

struct STATUS_PLAYER
{
    byte unk_000[0x84];                // +0x000 .. +0x083
    int m_nextRank;                    // +0x084 experience required for next rank
    int m_levelUpPending;              // +0x088
    dword unk_08C;                     // +0x08C
    dword *m_pMarqueStates;            // +0x090
    int m_stateFlags;                  // +0x094
    dword unk_098;                     // +0x098
    STATUS_TAVERN_LIST *m_pWorldTable;  // +0x09C shared world/island table (player+0x09C)
    dword unk_0A0[3];                  // +0x0A0 .. +0x0AB
    dword m_state;                     // +0x0AC
    STATUS_DATE m_date;                // +0x0B0 .. +0x10B
    byte unk_10C[0x1C];                // +0x10C .. +0x127
    STATUS_PLAYER *m_parent;           // +0x128
    STATUS_PLAYER *m_children[8];      // +0x12C .. +0x14B
    int unk_14C[0x0B];                 // +0x14C .. +0x177
    char m_title[0x20];                // +0x178 .. +0x197
    char m_name[0x20];                 // +0x198 .. +0x1B7
    int unk_1B8;                       // +0x1B8
    int m_nodeHandle;                  // +0x1BC
    int unk_1C0;                       // +0x1C0
    int m_isPlayer;                    // +0x1C4
    int m_nation;                      // +0x1C8
    int m_rankNum;                     // +0x1CC rank number
    int m_experience;                  // +0x1D0 experience points
    int m_items[128];                  // +0x1D4 .. +0x3D3
    int unk_3D4;                       // +0x3D4
    int m_reputationScore;             // +0x3D8
    int unk_3DC;                       // +0x3DC
    int m_freeSkillPoints;             // +0x3E0
    int unk_3E4;                       // +0x3E4
    char m_profileModel[0x20];         // +0x3E8 .. +0x407
    char m_profileShipName[0x20];      // +0x408 .. +0x427
    char m_dialog[0x40];               // +0x428 .. +0x467
    char m_locationName[0x40];         // +0x468 .. +0x4A7
    int m_locationType;                // +0x4A8
    int m_locationExtra;               // +0x4AC
    int unk_4B0[9];                    // +0x4B0 .. +0x4D3
    byte unk_4D4[4];                   // +0x4D4 .. +0x4D7
    char m_shipName[0x20];             // +0x4D8 .. +0x4F7
    char m_model[0x20];                // +0x4F8 .. +0x517
    int m_hullMax;                     // +0x518
    int m_hullCur;                     // +0x51C
    float m_hullRatio;                 // +0x520
    int m_crewMax;                     // +0x524
    int unk_528;                       // +0x528
    int m_crewCur;                     // +0x52C
    float m_crewRatio;                 // +0x530
    char m_ammoName[0x20];             // +0x534 .. +0x553
    int m_weaponIndex;                 // +0x554
    byte unk_558[8];                   // +0x558 .. +0x55F
    int m_goods[128];                  // +0x560 .. +0x75F
    byte unk_760[0x60];                // +0x760 .. +0x7BF
    int unk_7C0;                       // +0x7C0
    byte unk_7C4[0x28];                // +0x7C4 .. +0x7EB
    byte unk_7EC[0x50];                // +0x7EC .. +0x83B
    int m_stats[9];                    // +0x83C .. +0x85F
    int m_level;                       // +0x860
    int m_blockFlags;                  // +0x864
    int unk_868[117];                  // +0x868 .. +0xA3B
    int m_slot;                        // +0xA3C
    STATUS_PLAYER *m_slots[6];         // +0xA40 .. +0xA57
    char *m_goodsNames;                // +0xA58
    char *m_itemNames;                 // +0xA5C

    int UpdateExperience(int delta);
    int FireSlot(STATUS_PLAYER *officer);
    int GetStat(int index);
};

// UI item descriptor (0x1D0 bytes), shared by buttons/text/create helpers.
struct STATUS_ITEM_DESC
{
    char m_text[0x80];      // +0x000
    char m_altText[0x80];   // +0x080
    char m_fontName[0x80];  // +0x100
    int m_dx;               // +0x180
    int m_dy;               // +0x184
    int unk_188;            // +0x188
    int unk_18C;            // +0x18C
    int m_type;             // +0x190
    int m_surfaces[4];      // +0x194 .. +0x1A3
    int unk_1A4[10];        // +0x1A4 .. +0x1CB
    CControl *m_control;    // +0x1CC
};

// Label descriptor (0x174 bytes).
struct STATUS_LABEL_DESC
{
    char m_text[0x100];     // +0x000
    RECT m_rect;            // +0x100
    int m_x;                // +0x110
    int m_y;                // +0x114
    char m_fontName[0x40];  // +0x118
    int m_fontSize;         // +0x158
    int m_flags;            // +0x15C
    int unk_160;            // +0x160
    int unk_164;            // +0x164
    int unk_168;            // +0x168
    int unk_16C;            // +0x16C
    dword m_color;          // +0x170
};

// UI manager object at 0x100242C8.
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

    UI_PANEL *m_widgets[16];  // +0x00 .. +0x3F
    int m_modal;              // +0x40
    int m_count;              // +0x44
    int m_hover;              // +0x48
    int m_prevHover;          // +0x4C
};

// ---------------------------------------------------------------------------
// Common base of the five status panels (10-slot vtable).
// ---------------------------------------------------------------------------
class UI_PANEL
{
public:
    UI_PANEL()
    {
        m_stopRequested = 1;
        m_initialized = 0;
        m_backgroundSurface = -1;
        m_canvasSurface = -1;
        m_redraw = 1;
        unk_40 = 0;
        m_canBringToFront = 0;
        m_modal = 0;
        unk_5C = 0;
        m_rebuild = 1;
    }

    virtual void Init() = 0;                      // slot 0
    virtual void Start() = 0;                     // slot 1
    virtual dword Stop();                         // slot 2
    virtual dword Ready();                        // slot 3
    virtual dword Realize() = 0;                  // slot 4
    virtual dword Execute(dword delta) = 0;       // slot 5
    virtual dword ProcessMessage(LPBYTE pMData);  // slot 7
    virtual dword ProcessMessage(dword iMsg, dword wParam,
                                 dword lParam) = 0;  // slot 6

    // Slots 8/9 are empty default stubs: no override, caller, or reference
    // name evidence, so the numbered placeholders stay.
    virtual void v8(dword);  // slot 8
    virtual void v9()
    {
    }  // slot 9

    int m_backgroundSurface;  // +0x04
    int m_canvasSurface;      // +0x08
    int unk_0C;         // +0x0C
    int m_initialized;  // +0x10
    int m_stopRequested;  // +0x14
    int m_offsetX;        // +0x18
    int m_offsetY;        // +0x1C
    int unk_20;         // +0x20
    int unk_24;         // +0x24
    int unk_28;         // +0x28
    int unk_2C;         // +0x2C
    int unk_30;         // +0x30
    int unk_34;         // +0x34
    int m_redraw;       // +0x38
    int m_rebuild;      // +0x3C
    int unk_40;         // +0x40
    RECT m_screenRect;  // +0x44 .. +0x53
    int m_canBringToFront;  // +0x54
    int m_modal;            // +0x58
    int unk_5C;         // +0x5C
};

// ---------------------------------------------------------------------------
// The CLogBook panel (0x19EB0 bytes), vtable 0x1001d2f8.
// ---------------------------------------------------------------------------
class CLogBook : public UI_PANEL
{
public:
    CLogBook();
    ~CLogBook();

    virtual void Init();
    virtual void Start();
    virtual dword Realize();
    virtual dword Execute(dword delta);
    virtual dword ProcessMessage(dword iMsg, dword wParam, dword lParam);

    void SetCurrentQuest(long q);
    char *LoadFile(char *filename);
    void ListPages(char *t);
    void NewPage(long delta);
    static void __fastcall ButtonCallback(CButton *b, CLogBook *Temp);
    static void __fastcall EditHelpCallback(CEdit *e, CLogBook *Temp);

    enum
    {
        MARQUE_NEUTRAL = 0,
        MARQUE_LOYAL = 1,
        MARQUE_HOSTILE = 2,
        MARQUE_ACCEPTED = 3,
        MARQUE_NOT_ACCEPTED = 4
    };

    // Indexed by the player's marque-state value (g_player->m_pMarqueStates).
    char m_marqueText[5][0x100];     // +0x060 .. +0x55F
    STATUS_LABEL_DESC m_labels[4];   // +0x560 .. +0x0B2F
    STATUS_ITEM_DESC m_buttons[16];  // +0x0B30 .. +0x282F
    STATUS_ITEM_DESC m_titles[64];   // +0x2830 .. +0x9C2F
    byte pad_9C30[0x1D0];            // +0x9C30 .. +0x9DFF
    char *m_questText;               // +0x9E00
    RECT m_nationRects[5];           // +0x9E04 .. +0x9E53
    byte pad_9E54[0x40];             // +0x9E54 .. +0x9E93
    CEdit *m_editPage1;              // +0x9E94
    CEdit *m_editPage2;              // +0x9E98
    char *m_lines[16385];            // +0x9E9C .. +0x19E9F
    int m_lineCount;                 // +0x19EA0
    int m_firstLine;                 // +0x19EA4
    int m_currentQuest;              // +0x19EA8
    STATUS_UI_WRAPPER *m_wrapper;    // +0x19EAC
};

// ---------------------------------------------------------------------------
// The STATUS entity (0x88 bytes), vtable 0x1001d45c.
// ---------------------------------------------------------------------------
class STATUS : public Entity
{
public:
    virtual ~STATUS();
    virtual dword Init(void *__api);
    virtual dword Execute(dword DeltaTime);
    virtual long Realize(dword DeltaTime, long viewport_index);
    virtual dword ProcessMessage(dword iMsg, dword wParam, dword lParam);
    virtual dword ProcessMessage(LPBYTE pMData);

    dword m_id;          // +0x04
    dword unk_08;        // +0x08
    dword m_flags;       // +0x0C
    int m_service;       // +0x10
    byte pad_014[0x70];  // +0x14 .. +0x83
    int m_cursorImage;   // +0x84
};

// ---------------------------------------------------------------------------
// Module global state and helpers.
// ---------------------------------------------------------------------------
BOOL __fastcall IsEditCharAllowed(unsigned char ch);
extern VAPI *g_api;                       // 0x10025EC0
extern VAPI_DISPATCH_OBJECT *g_dispatch;  // 0x10025EC4
extern API2D *g_api2d;                    // 0x10025EC8
extern LOG *g_log;                        // 0x10025638
extern STATUS_FONT *g_uiFont;             // 0x10025EDC
extern STATUS_PATH *g_path;               // 0x10025EBC
extern STATUS_DATA *g_data;               // 0x1002451C
extern STATUS_PLAYER *g_player;           // 0x10025EF4
extern STATUS_UI_MANAGER g_ui;            // 0x100242C8
extern API2D *g_api2dGlobal;              // 0x100486C4
extern dword g_surfaces[0x400];           // 0x10045FB8
extern int g_surfaceCount;                // 0x10046FB8
extern char g_cacheNames[0x400][0x80];    // 0x10025FB8
extern dword g_surfaceDefault;            // 0x10023460
extern int g_defaultValueB;               // 0x10023464
extern int g_defaultValueC;               // 0x10023468
extern float g_scaleX;                    // 0x1002346C
extern float g_scaleY;                    // 0x10023470
extern dword g_currentSurface;            // 0x10023474
extern char g_texturePath[0x1000];        // 0x10024528

extern CLogBook *g_logBook;  // 0x10025EF0
extern CSChest *g_chest;     // 0x10025EEC
extern CSGoods *g_goods;     // 0x10025EE4
extern CSShip *g_ship;       // 0x10025EE8
extern CSStuff *g_stuff;     // 0x10025EE0

extern RECT g_screenRect;           // 0x100242B0
extern int g_textureTrans;          // 0x100242C0
extern int g_textureWhite;          // 0x10024318
extern struct ENGINE_CONFIG *g_localeInfo;  // 0x10025C14
extern char g_languageName[0x100];  // 0x10025C68
extern byte g_unk_25D68[0x154];     // 0x10025D68 .. 0x10025EBB

extern float g_scaleXBase;                  // 0x10025A48
extern float g_scaleYBase;                  // 0x10025A90
extern int g_fontScale;                     // 0x10025A4C
extern int *g_playerCrewPtr;                // 0x1002563C
extern int *g_playerRankNumPtr;             // 0x10025644
extern int g_typeImages[64];                // 0x10025658
extern int g_mainSurface;                   // 0x10025BD4
extern int g_scrollThumbTopImage;           // 0x10025BD8
extern int g_scrollThumbMiddleImage;        // 0x10025BDC
extern int g_scrollThumbBottomImage;        // 0x10025BE0
extern int g_scrollButtonImages;            // 0x10025BEC
extern char g_logbookEmptyText[4];          // 0x10024080
extern char g_logbookNoPageText[4];         // 0x10024084
extern int *g_playerGoldPtr;                // 0x10024088
extern STATUS_TAVERN_INFO *g_tavernInfo;    // 0x10025ED0
extern STATUS_PLAYER *g_party[8];           // 0x1002408C
extern STATUS_PLAYER *g_partyPlayer;        // 0x10025EF8
extern int g_partyShipIndex;                // 0x10025EFC
extern int g_partyCount;                    // 0x10025528
extern int g_partyIndex;                    // 0x10024520
extern int g_faceImage;                     // 0x10021934
extern UI_PANEL *g_screens[5];              // 0x10025C18 .. 0x10025C2B
extern int g_currentScreen;                 // 0x10021930
extern int g_prevScreen;                    // 0x10025640
extern int g_screenChanged;                 // 0x10025ECC
extern int g_screenFlag;                    // 0x10025ED8
extern char g_emptyPathDir[8];              // 0x10025F00
extern int g_goodsSelectCounter;            // 0x10025F10
extern int g_goodsTexturePrefix;
extern char g_officerNormalPrefix[4];
extern char g_officerSelectedPrefix[4];
extern char g_skillSelectedPrefix[4];
extern char g_skillNormalPrefix[4];
extern char g_officerSkillEmptySign[4];
extern char g_officerEmptyText[4];
extern char g_crewAvailableEmptyText[4];
extern char g_crewModeEmptyText[4];
extern char g_crewPriceEmptyText[4];
extern char g_crewAmountEmptyText[4];
extern VAPI_DISPATCH_OBJECT *g_dispatchUi;  // 0x10025F50
extern VAPI *g_uiApi;                       // 0x10025F54
extern API2D *g_uiApi2d;                    // 0x10025F58
extern SOUND_API *g_sound;                  // 0x10025F5C

// Read-only module constants (reference .rdata).
extern float g_editHelpExtraWidth;  // 0x1001d320
extern const float g_zeroFloat;    // 0x1001d324
extern float g_rankThresholdScale;  // 0x1001d328
extern float g_scaleYBaseFactor;   // 0x1001d480
extern float g_scaleXBaseFactor;   // 0x1001d484
extern float g_fontScaleBias;      // 0x1001d488
extern float g_oneFloat;           // 0x1001d48c
extern float g_half;               // 0x1001d490
extern double g_typeIconScale;     // 0x1001d498
extern float g_cargoWeightScale;   // 0x1001d4a0
extern float g_wheelDeltaScale;    // 0x1001d7c0
extern float g_riggingBitScale;    // 0x1001dc5c
extern float g_percentScale;       // 0x1001dc60
extern float g_cursorOffsetScale;  // 0x1001dc64
extern float g_scrollThumbPadding;  // 0x1001df68
extern float g_screenBaseHeight;    // 0x1001df6c
extern float g_screenRoundingBias;  // 0x1001df70
extern float g_screenBaseWidth;     // 0x1001df74

// Blend state (0x10025F6C..0x10025FB0) and texture prefixes.
extern char g_stateSuffixes[4][20];  // 0x100218e0
extern char g_defaultStrings[12];    // 0x10025F60
extern char g_emptyLanguage[8];      // 0x10025FB0
extern word g_texturePrefixA;        // 0x100486C8
extern word g_texturePrefixB;        // 0x100486CC
extern dword g_blendSrcPitch;        // 0x10025F70
extern dword g_blendDstPitch;        // 0x10025F78
extern dword g_blendColorKey;        // 0x10025F74
extern dword g_blendAvg;             // 0x10025FAC
extern byte g_blendShift;            // 0x10025FA4
extern int g_blendWidth;             // 0x10025F7C
extern int g_blendHeight;            // 0x10025F9C
extern dword g_blendRow;             // 0x10025FA8
extern dword g_blendCol;             // 0x10025FA0
extern dword g_blendPixA;            // 0x10025F6C
extern dword g_blendPixB;            // 0x10025F94

// Screen creation helper prototypes.
char *__fastcall STATUS_CutToken(const char *src, char *dst, const char *delims);
void __fastcall STATUS_GetIniRect(const char *app, const char *key, int flags, int dx, int dy, int surface, RECT *out);
void __fastcall STATUS_ParseRect(const char *value, RECT *rect, int *outX, int *outY);
int __fastcall STATUS_CreateText(const char *app, const char *key, int surface, STATUS_ITEM_DESC *desc);
CEdit *__fastcall STATUS_CreateEdit(const char *app, const char *key, int surface, int id, int callback, void *thisArg,
                                    STATUS_UI_WRAPPER *wrapper);
int __fastcall STATUS_CreateLabel(const char *app, const char *key, int surface, STATUS_LABEL_DESC *desc, int baseX,
                                  int baseY, int textFlags, int drawNow);
int __fastcall STATUS_CreateButton(const char *app, const char *key, int surface, int id, int stateFlags,
                                   int buttonFlags, int callback, void *thisArg, STATUS_ITEM_DESC *desc,
                                   STATUS_UI_WRAPPER *wrapper);

inline void __fastcall STATUS_DrawFrame(const char *app, const char *key, int surface)
{
}
void __fastcall STATUS_SwitchScreen(int screen);
int __fastcall STATUS_FileExists(const char *name);
void __fastcall STATUS_LoadGoods(void);
void __fastcall STATUS_LoadShipList(void);

// ---------------------------------------------------------------------------
// Module helpers.
// ---------------------------------------------------------------------------
const char *__fastcall FindMarker(const char *text, const char *marker);
void __fastcall RegisterApi2D(API2D *api2d);
void __fastcall SetCurrentSurface(dword surface);
void __stdcall SetRenderScale(float sx, float sy);
BOOL __fastcall GetCursorPoint(LPPOINT pt);
void __fastcall AddToSurfaceCache(dword handle);
void __fastcall ReleaseSurfaces();
dword __fastcall CreateSurface(RECT *rect);
void __fastcall ClipRects(RECT *src, RECT *dst, RECT *bounds);
int __fastcall BlitSurface(int targetSurface, int sourceSurface, RECT *rect, int dx, int dy, int flag);
int __fastcall BlitRect(int surface, int image, RECT *rect, dword, dword, dword flag);
int __fastcall LoadCachedImage(const char *name, const char *prefix);
void __fastcall ClipScreenRects(RECT *src, RECT *dst);
int __fastcall BlitImage(dword surface, int image, RECT *rect, int dx, int dy, int flag);
int __fastcall LoadImageTextureRaw(const char *name, dword flags, RECT *rect);
int __fastcall CreateManagedImage(dword surface, dword image, dword flags);
int __fastcall CreateManagedImageB(dword surface, dword image);
int __fastcall CreateManagedImageC(dword surface, dword image, dword flags);
int __fastcall LoadTextureName(const char *name, const char *prefix);
int __fastcall BlitImageAuto(int surface, int image, int dx, int dy, int flag);
int __fastcall BlitImageRect(int surface, int image, RECT *dst, int flag);
int __fastcall BlitImageRects(int surface, int image, RECT *src, RECT *dst, int flag);
int __fastcall DrawImageRect(int image, int dx, int dy, int flag);
void __fastcall DrawImageRaw(int surface, int image, RECT *dst, RECT *src, int flag);

long __cdecl STATUS_DrawText(STATUS_FONT *font, char *face, int size, int surface, int x, int y, int flags, int flags2,
                             COLORREF color, char *fmt, ...);

#endif
