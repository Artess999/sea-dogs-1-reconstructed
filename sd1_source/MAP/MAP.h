#ifndef _MAP_H_
#define _MAP_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdarg.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "log.h"
#include "MAP_data.h"

// ---------------------------------------------------------------------------
// Engine interfaces used by MAP.
// ---------------------------------------------------------------------------
class MAP_API
{
public:
    virtual ~MAP_API();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual dword v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual dword v16();
    virtual dword v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual dword v21();
    virtual void v22();
    virtual dword v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual dword v27();
    virtual dword v28();
    virtual dword v29(void * out);
    virtual void v30();
    virtual void *v31();
    virtual void v32();
    virtual void v33();
    virtual dword v34();
    virtual dword v35();
    virtual void v36();
    virtual dword v37();
    virtual void v38();
    virtual void v39();
    virtual dword v40();
    virtual void v41();
    virtual dword v42();
    virtual dword v43();
    virtual void v44();
    virtual void v45();
    virtual void *v46();
    virtual dword v47();
    virtual void v48();
    virtual void v49();
    virtual dword v50(dword kind);
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void *v59(dword source);
    virtual void *v60(dword a);
    virtual void v61();
    virtual dword v62(dword a, dword b, dword c);
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual dword v76(dword a);
    virtual dword v77(dword a, dword b);
    virtual dword v78(dword a);
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual dword v89(dword a);
};

class MAP_API2D
{
public:
    virtual ~MAP_API2D();
    virtual void v01();
    virtual dword v02(RECT * rect);
    virtual dword v03(const char * name);
    virtual void v04();
    virtual dword v05(dword a, dword b, dword c, RECT * dst, RECT * src, dword flag);
    virtual void v06();
    virtual dword v07(dword surface, RECT * rect);
    virtual dword v08(dword surface);
    virtual void v09(dword surface, void * data);
    virtual void v10();
    virtual void *v11(dword surface);
    virtual void v12(dword surface, HDC hdc);
    virtual HDC v13(dword surface);
    virtual dword v14();
};

class MAP_SOUND
{
public:
    virtual void v00();
    virtual void v01(char * name, dword a, dword b);
};

struct MAP_GAME_INFO
{
    byte pad_000[0x74];
    char name[0x34];    // +0x74
    dword flags;        // +0xA8
};

// ---------------------------------------------------------------------------
// IDF record file (0x222B8 bytes).
// ---------------------------------------------------------------------------
struct MAP_FIELD
{
    dword unk_00;       // +0x00
    char  name[0x40];   // +0x04
    char  value[0x40];  // +0x44
};

struct MAP_IDF_CACHE
{
    int       count;            // +0x000
    MAP_FIELD fields[32];       // +0x004
};

struct MAP_SHIP_RECORD
{
    int   shipClass;              // +0x000
    char  type[0x40];             // +0x004
    int   capacity;               // +0x044
    int   maxCrew;                // +0x048
    int   minCrew;                // +0x04C
    int   length;                 // +0x050
    float speedRate;              // +0x054
    float turnRate;               // +0x058
    int   hitPoint;               // +0x05C
    int   draft[2];               // +0x060
    int   damageMin;              // +0x068
    int   cannonForward;          // +0x06C
    int   cannonBack[3];          // +0x070
    int   deckCannons[3];         // +0x07C
    int   deckCannonCount;        // +0x088
    int   cannonsTotal;           // +0x08C
    int   buyPrice;               // +0x090
    int   sellPrice;              // +0x094
    char  filename[0x40];         // +0x098
    int   name;                   // +0x0D8
    int   weaponType;             // +0x0DC
};

struct MAP_WEAPON_RECORD
{
    char  name[0x40];             // +0x00
    int   fireRange;              // +0x40
    float damage;                 // +0x44
    int   reloadTime;             // +0x48
    int   weight;                 // +0x4C
    int   price;                  // +0x50
    int   pad_54;                 // +0x54
    int   params[5];              // +0x58
    char  filename[0x40];         // +0x6C
};

struct MAP_NATION_RECORD
{
    char  name[0x40];             // +0x00
    char  filename[0x40];         // +0x40
    char  text[0x40];             // +0x80
    char  music[0x40];            // +0xC0
    byte  pad_100[0x0C];          // +0x100
};

struct MAP_ISLAND_RECORD
{
    char  className[0x40];        // +0x000
    char  name[0x40];             // +0x040
    char  town[0x40];             // +0x080
    char  tradeName[0x40];        // +0x0C0
    int   nation;                 // +0x100
    int   mapCell;                // +0x104
    int   type[3];                // +0x108
    int   pad_114[2];             // +0x114
};

struct MAP_OFFICER_RECORD
{
    char  name[0x40];             // +0x00
    int   officerClass;           // +0x40
    int   shipClass;              // +0x44
    int   gradation;              // +0x48
    int   minValue;               // +0x4C
    int   maxValue;               // +0x50
    char  text[0x40];             // +0x54
    char  noExitsText[0x40];      // +0x94
    char  filename[0x40];         // +0xD4
    int   salary;                 // +0x114
};

struct MAP_ITEM_RECORD
{
    char  name[0x44];             // +0x00
    char  filename[0x40];         // +0x44
    char  description[0x40];      // +0x84
};

struct MAP_SKILL_RECORD
{
    char  name[0x40];             // +0x00
    int   upgradePerPoint;        // +0x40
    char  filename[0x40];         // +0x44
    int   minValue;               // +0x84
    int   maxValue;               // +0x88
    char  text[0x40];             // +0x8C
};

class IDF
{
public:
    IDF();
    virtual ~IDF();
    virtual int Open(char * file);

    void Close();
    int  LoadIndex();
    int  ReadRecord(int index);
    const char * FindField(int index, char * name);

    dword m_004;                    // +0x004
    int   m_recordCount;            // +0x008
    dword m_header2;                // +0x00C
    dword m_fieldCount;             // +0x010
    MAP_FIELD m_fields[32];         // +0x014 .. +0x1093
    dword m_cacheEnabled;           // +0x1094
    int   m_cacheCount;             // +0x1098
    int   m_cacheNext;              // +0x109C
    dword m_cacheKeys[32];          // +0x10A0 .. +0x111F
    MAP_IDF_CACHE m_cache[32];      // +0x1120 .. +0x2219F
    HANDLE m_hFile;                 // +0x221A0
    dword m_currentIndex;           // +0x221A4
    dword m_221A8;                  // +0x221A8
    char  m_fileName[0x100];        // +0x221AC .. +0x222AB
    dword m_222AC;                  // +0x222AC
    dword *m_offsets;               // +0x222B0
    dword *m_keys;                  // +0x222B4
    dword m_222B8;                  // +0x222B8
    int   m_lastFieldIndex;         // +0x222BC
};

class WorldData
{
public:
    IDF m_idf;             // +0x000 .. +0x222BF
    WorldData();
    ~WorldData();

    int LoadShips();
    int LoadCannons();
    int LoadNations();
    int LoadOfficers();
    int LoadItems();
    int LoadSkills();
    int LoadIslands();
    void LoadAll();
    const char * GetField(int index, const char * name);

    MAP_SHIP_RECORD    m_ships[64];       // +0x222C0 .. +0x25ABF
    int                m_shipCount;       // +0x25AC0
    int                m_maxShipClass;    // +0x25AC4
    byte               pad_25AC8[0x5C];   // +0x25AC8 .. +0x25B23
    int                m_25B24;           // +0x25B24
    MAP_WEAPON_RECORD  m_cannons[32];     // +0x25B28 .. +0x270A7
    int                m_cannonCount;     // +0x270A8
    MAP_NATION_RECORD  m_nations[5];      // +0x270AC .. +0x275E7
    int                m_nationCount;     // +0x275E8
    MAP_ISLAND_RECORD  m_islands[48];     // +0x275EC .. +0x2AB2B
    int                m_islandCount;     // +0x2AB2C
    int                m_2AB30;           // +0x2AB30
    int                m_2AB34;           // +0x2AB34
    MAP_OFFICER_RECORD m_officers[16];    // +0x2AB38 .. +0x2BCB7
    int                m_officerCount;    // +0x2BCB8
    MAP_ITEM_RECORD    m_items[128];      // +0x2BCBC .. +0x31EBB
    int                m_itemCount;       // +0x31EBC
    MAP_SKILL_RECORD   m_skills[32];      // +0x31EC0 .. +0x3383F
    int                m_skillCount;      // +0x33840
    char               m_default[0x40];   // +0x33844 .. +0x33883
};

// ---------------------------------------------------------------------------
// Path/localization helper (0x700 bytes).
// ---------------------------------------------------------------------------
class MAP_PATH
{
public:
    MAP_PATH(const char * file, const char * dir, const char * lang);
    ~MAP_PATH();
    void ResolveTemplate(char * source);
    void GetLocalized(char * buffer, char * key);
    void ResolveApp(const char * app, char * source);
    void GetKey(const char * app, const char * key, char * out);
    char * GetKey(const char * app, const char * key);
    void GetText(char * text);
    void WriteKey(const char * app, const char * key, const char * value);
    void GetRectKey(const char * app, const char * key, int * out,
                    float scaleX, float scaleY);
    void GetPointKey(const char * app, const char * key, int * out,
                     float scaleX, float scaleY);

    char m_path[0x100];       // +0x000
    char m_value[0x400];      // +0x100
    char m_interface[0x100];  // +0x500
    char m_language[0x100];   // +0x600
};

// ---------------------------------------------------------------------------
// Font manager (0x9FD6C bytes).
// ---------------------------------------------------------------------------
struct MAP_FONT_GLYPH
{
    int cx;     // +0x00
    int unk_04; // +0x04
    int unk_08; // +0x08
};

struct MAP_FONT_ENTRY
{
    union
    {
        MAP_FONT_GLYPH wrap[5];
        struct
        {
            byte pad_000[0x38];
            int  height;        // +0x38
        };
    };
    char faceName[0x100];             // +0x03C
    int  bold;                        // +0x13C
    HFONT font;                       // +0x140
    int  unk_144;                     // +0x144
    MAP_FONT_GLYPH glyphs[251];       // +0x148
};

union MAP_FONT_TAIL
{
    MAP_FONT_GLYPH wrap[5];
    struct
    {
        MAP_FONT_GLYPH wrap_251_254[4];
        int wrap_255_width;
        int pad_34;
        int fontCount;      // +0x38
    };
};

class MAP_FONT
{
public:
    MAP_FONT(MAP_API * api, MAP_API2D * api2d);
    ~MAP_FONT();

    int GetFont(char * faceName, int size);
    int GetFontId(const char * faceName, int size);
    int * MeasureFont(int fontId, const char * str, int * outWidth, int * outHeight);
    int * MeasureText(char * faceName, int size, int a4, const char * chars,
                      int * outWidth, int * outHeight);
    void BlendSurfaces(int a2, int a3);
    void ClipBlit(int surface, RECT * a3, RECT * a4);

    union
    {
        struct
        {
            MAP_API *   m_api;        // +0x000
            MAP_API2D * m_api2d;      // +0x004
            dword m_surface;          // +0x008
            HDC   m_hdc;              // +0x00C
            dword unk_10;             // +0x010
            float m_scale;            // +0x014
            int   m_18;               // +0x018
            int   m_1C;               // +0x01C
            int   m_20;               // +0x020
            int   m_avgR;             // +0x024
            int   m_avgG;             // +0x028
            int   m_avgB;             // +0x02C
            int   m_hasAvg;           // +0x030
            MAP_PATH * m_path;        // +0x034
        };
        struct
        {
            MAP_FONT_ENTRY m_fonts[196]; // +0x00000 .. +0x9FD2F
            MAP_FONT_TAIL  m_tail;       // +0x9FD30 .. +0x9FD6B
        };
    };
};

// ---------------------------------------------------------------------------
// UI controls (same layout as the SD1 UI framework).
// ---------------------------------------------------------------------------
typedef void (__fastcall *MAP_NOTIFY)(void * sender, dword user);

class CControl
{
public:
    CControl();
    ~CControl();

    virtual void SetText(const char * text);              // slot 0
    virtual void GetCallback() {}                         // slot 1
    virtual int Process(POINT * pt, int a3, int a4, int a5); // slot 2
    virtual BOOL PointInRect(RECT * a, RECT * b);         // slot 3
    virtual void SetActive(int v);                        // slot 4
    virtual void OnEvent() {}                             // slot 5
    virtual int SetSize(int v);                           // slot 6
    virtual BOOL OffsetPosition(int dx, int dy);          // slot 7

    void * m_owner;           // +0x004
    int    m_type;            // +0x008
    RECT   m_rect;            // +0x00C
    int    m_1C;              // +0x01C
    int    m_20;              // +0x020
    int    m_24;              // +0x024
    int    m_28;              // +0x028
    dword  m_color;           // +0x02C
    byte   pad_030[0x14];     // +0x030
    dword  m_44;              // +0x044
    dword  m_48;              // +0x048
    int    m_enabled;         // +0x04C
    int    m_50;              // +0x050
    byte   pad_054[0x10];     // +0x054
    dword  m_64;              // +0x064
    dword  m_68;              // +0x068
    dword  m_6C;              // +0x06C
    int    m_70;              // +0x070
    MAP_FONT * m_font;        // +0x074
    int    m_fontSize;        // +0x078
    char   m_fontName[0x80];  // +0x07C
    char   m_title[0x80];     // +0x0FC
};

class CButton : public CControl
{
public:
    CButton(void * owner);
    int Setup(int a2, RECT * rect, int a4, int a5, MAP_NOTIFY a6, dword a7);

    virtual void GetCallback();
    virtual int Process(POINT * pt, int msg, int wParam, int lParam);
    virtual BOOL PointInRect(RECT * a, RECT * b);
    virtual void SetActive(int v);

    void SetState(int state);
    void SetEnabledState(int enabled);

    int    unk_17C;           // +0x17C
    MAP_NOTIFY m_callback;    // +0x180
    int    m_dragX;           // +0x184
    int    m_dragY;           // +0x188
    int    m_dragging;        // +0x18C
    int    m_dragOffset;      // +0x190
    int    m_dragStep;        // +0x194
};

struct MAP_LINE
{
    const char * start; // +0x00
    int count;          // +0x04
    int width;          // +0x08
};

class CEdit : public CControl
{
public:
    CEdit();
    int Setup(int a2, RECT * rect, const char * fontName, int fontSize,
              int a6, MAP_NOTIFY a7, dword a8);
    int Layout(int mode, const char * text, int maxWidth);

    using CControl::SetText;
    int SetText(char * text);
    int SetText(int value);
    int InputChar(unsigned int ch);
    int HandleKey(int key);
    int SetInputEnabled(int value);
    void SetLineHeight(int height);

    virtual void GetCallback();
    virtual int Process(POINT * pt, int a3, int a4, int a5);
    virtual void SetActive(int v);
    virtual void OnEvent();

    dword  m_17C;             // +0x17C
    MAP_LINE m_lines[512];    // +0x180
    int    m_lineCount;       // +0x1980
    int    m_cursor;          // +0x1984
    int    m_topLine;         // +0x1988
    int    m_visibleLines;    // +0x198C
    int    m_blinkState;      // +0x1990
    int    m_activeLine;      // +0x1994
    int    m_lineOffset;      // +0x1998
    char   m_text[0x1000];    // +0x199C
    char   m_maskedText[0x1000]; // +0x299C
    int    m_clearFlag;       // +0x399C
    int    m_maxLen;          // +0x39A0
    int    m_mode;            // +0x39A4
    int    m_clickLine;       // +0x39A8
    int    m_lineHeight;      // +0x39AC
    int    m_maxHeight;       // +0x39B0
    int    m_scrollOffset;    // +0x39B4
    int    m_measuredHeight;  // +0x39B8
    int    pad_39BC;          // +0x39BC
    int    m_redraw;          // +0x39C0
    dword  m_surface;         // +0x39C4
    int    pad_39C8;          // +0x39C8
    int    m_relayout;        // +0x39CC
    MAP_NOTIFY m_callback;    // +0x39D0
};

class CScrollBar : public CControl
{
public:
    CScrollBar();
    int Reset();
    int Setup(int a2, RECT * rect, int a4, MAP_NOTIFY a5, dword a6);
    void UpdateScrollBar();
    void SetPageSize(int a2);
    void SetScrollPos(int a2);
    void SetScrollRange(int a2, int a3, int a4);

    virtual void GetCallback();
    virtual int Process(POINT * pt, int a3, int a4, int a5);
    virtual void SetActive(int v);

    int unk_17C;            // +0x17C
    int unk_180;            // +0x180
    int m_scrollPos;        // +0x184
    int m_scrollMin;        // +0x188
    int m_scrollMax;        // +0x18C
    int m_thumbSize;        // +0x190
    int m_thumbPos;         // +0x194
    int m_pageSize;         // +0x198
    CButton * m_scrollUp;   // +0x19C
    CButton * m_scrollDown; // +0x1A0
    int unk_1A4;            // +0x1A4
    int m_visible;          // +0x1A8
    int unk_1AC;            // +0x1AC
    int unk_1B0;            // +0x1B0
    int m_1B4;              // +0x1B4
    int m_dirty;            // +0x1B8
};

// ---------------------------------------------------------------------------
// UI 2D manager (0x838 bytes).
// ---------------------------------------------------------------------------
class MAP_2D
{
public:
    MAP_2D(MAP_API * api, void * cookie);
    ~MAP_2D();

    void SetViewport(int x, int y);
    CButton * CreateButton(int a2, RECT * rc, int a4, int a5, MAP_NOTIFY a6, dword a7);
    CEdit * CreateTextPanel(int a2, RECT * rc, MAP_FONT * font,
                            const char * fontName, int fontSize,
                            int surface, MAP_NOTIFY callback, dword user);
    CScrollBar * CreateEditBox(int a2, RECT * rc, int a4, MAP_NOTIFY a5, dword a6);
    void AttachEditBoxButtons(CScrollBar * edit, RECT * rc1, RECT * rc2,
                              int a5, int a6);
    int Reset();
    int SetModal(int mode);
    int ProcessEvent(POINT * pt, int event, int a4, int a5);

    MAP_API * m_api;            // +0x000
    void * m_owner;             // +0x004
    int m_closeFlag;            // +0x008
    int m_drawX;                // +0x00C
    int m_drawY;                // +0x010
    int m_moveX;                // +0x014
    int m_moveY;                // +0x018
    CControl * m_widgets[512];  // +0x01C
    int m_widgetCount;          // +0x81C
    int m_active;               // +0x820
    int m_viewportX;            // +0x824
    int m_viewportY;            // +0x828
    int m_mouseDown;            // +0x82C
    int m_modal;                // +0x830
    union
    {
        void * m_cookie;        // +0x834
        void (__fastcall * m_callback)(MAP_2D * self, int arg);
    };
};

// ---------------------------------------------------------------------------
// UI format structs.
// ---------------------------------------------------------------------------
struct MAP_UI_FORMAT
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
    char  run[0x80];            // +0x100
    int   x;                    // +0x180
    int   y;                    // +0x184
    int   unk_188[2];           // +0x188
    int   type;                 // +0x190
    dword surfaces[4];          // +0x194
    byte  unk_1A4[0x28];        // +0x1A4
    void * widget;              // +0x1CC
};

struct MAP_EDITBOX_LAYOUT
{
    int unk_00;
    int x1;
    int y1;
    int x2;
    int y2;
    int x3;
    int y3;
    int unk_1C[13];
    int height;
};

struct MAP_TEXT_PANEL_STATE
{
    byte  pad_000[0x2C];
    dword color;                // +0x02C
    dword shadowColor;          // +0x030
};

struct MAP_BUTTON_STATE
{
    byte  pad_000[0x34];
    dword colors[4];            // +0x034
    byte  pad_044[0x10];
    dword surfaces[4];          // +0x054
};

// ---------------------------------------------------------------------------
// Window base used by the UI manager (0x60-byte prefix).
// ---------------------------------------------------------------------------
class MAP_WINDOW_BASE
{
public:
    MAP_WINDOW_BASE()
    {
        m_014 = 1;
        m_010 = 0;
        m_004 = (dword)-1;
        m_008 = (dword)-1;
        m_038 = 1;
        m_040 = 0;
        m_054 = 0;
        m_058 = 0;
        m_05C = 0;
        m_03C = 1;
    }

    virtual int Create() = 0;                       // slot 0
    virtual void Show() = 0;                        // slot 1
    virtual int Activate() = 0;                     // slot 2
    virtual int AlwaysOne() { return 1; }                        // slot 3
    virtual int Update() = 0;                       // slot 4
    virtual int MouseMove(int a2) = 0;              // slot 5
    virtual int Input(int a2, int a3, int a4) = 0;  // slot 6
    virtual int OnNotify(void * p) = 0;             // slot 7

    dword m_004;                    // +0x004
    dword m_008;                    // +0x008
    dword m_00C;                    // +0x00C
    dword m_010;                    // +0x010
    dword m_014;                    // +0x014
    dword m_018;                    // +0x018
    dword m_01C;                    // +0x01C
    dword m_020;                    // +0x020
    dword m_024;                    // +0x024
    dword m_028;                    // +0x028
    dword m_02C;                    // +0x02C
    dword m_030;                    // +0x030
    dword m_034;                    // +0x034
    dword m_038;                    // +0x038
    dword m_03C;                    // +0x03C
    dword m_040;                    // +0x040
    RECT  m_screenRect;             // +0x044
    dword m_054;                    // +0x054
    dword m_058;                    // +0x058
    dword m_05C;                    // +0x05C
};

// ---------------------------------------------------------------------------
// UI manager (0x50 bytes at 0x10020778).
// ---------------------------------------------------------------------------
struct MAP_UI_MANAGER
{
    MAP_UI_MANAGER();
    ~MAP_UI_MANAGER();
    void UiAdd(void * widget);
    int  UiRemove(void * widget);
    int  UiUpdate();
    int  UiMouseMove(int a2);
    int  UiNotify(void * a2);
    void UiBringToFront(int index);
    int  UiDispatch(int event, int a3, int a4);

    MAP_WINDOW_BASE * widgets[16]; // +0x00
    dword field_40;       // +0x40
    int   count;          // +0x44
    int   active;         // +0x48
    int   pressed;        // +0x4C
};

struct MAP_TYPE_ICON
{
    int surface;    // +0x00
    int unk[7];     // +0x04
};

class CMainMap;

// ---------------------------------------------------------------------------
// Entity implemented by MAP (0x84 bytes).
// ---------------------------------------------------------------------------
class MAP : public Entity
{
public:
    MAP();
    virtual ~MAP();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    int    m_004;          // +0x04
    int    m_008;          // +0x08
    int    m_ready;        // +0x0C
    byte   unk_10[0x40];   // +0x10
    void * m_owner;        // +0x50
    byte   unk_54[0x30];   // +0x54
};

// ---------------------------------------------------------------------------
// Player state object referenced through MAP::m_owner (0x10055A0C).
// ---------------------------------------------------------------------------
struct MAP_PLAYER_FLEET_SUB
{
    byte  pad_000[0x1D4];   // +0x000
    int   unk_1D4;          // +0x1D4
    byte  pad_1D8[0x340];   // +0x1D8
    int   unk_518;          // +0x518
    byte  pad_51C[0x10];    // +0x51C
    int   unk_52C;          // +0x52C
    byte  pad_530[0x30C];   // +0x530
    int   unk_83C[9];       // +0x83C .. +0x85F
    int   unk_860;          // +0x860
    byte  pad_864[0x1D8];   // +0x864
    int   unk_A3C;          // +0xA3C
};

struct MAP_PLAYER_TIME
{
    byte  pad_000[0x04];    // +0x00
    int   divisors[5];      // +0x04 .. +0x17
    byte  pad_018[0x04];    // +0x18
    int   resets[5];        // +0x1C .. +0x2F
    byte  pad_030[0x04];    // +0x30
    int   dateParts[6];     // +0x34 .. +0x4B
    float rate;             // +0x4C
    int   unk_50;           // +0x50
    int   unk_54;           // +0x54
    int   unk_58;           // +0x58
    int   unk_5C;           // +0x5C
    int   savedParts[6];    // +0x60 .. +0x77

    int TimeSet(float value);
    void TimeUpdate(int delta);
};

struct MAP_PLAYER_ISLAND_ENTRY
{
    int   field_00;         // +0x00 (also the list count for entry 0)
    char  name[0x40];       // +0x04
    int   nation;           // +0x44
    byte  pad_48[0x2CC];    // +0x48
};

struct MAP_PLAYER
{
    byte  pad_000[0x4C];    // +0x000
    float unk_4C;           // +0x04C
    byte  pad_050[0x34];    // +0x050
    int   unk_84;           // +0x084
    byte  pad_088[0x08];    // +0x088
    int * unk_90;           // +0x090
    byte  pad_094[0x08];    // +0x094
    MAP_PLAYER_ISLAND_ENTRY * unk_9C; // +0x09C
    byte  pad_0A0[0x0C];    // +0x0A0
    int   unk_AC;           // +0x0AC
    MAP_PLAYER_TIME m_time; // +0x0B0 .. +0x127
    byte  pad_128[0x04];    // +0x128
    MAP_PLAYER_FLEET_SUB * unk_12C[8]; // +0x12C .. +0x14B
    byte  pad_14C[0x24];    // +0x14C
    float unk_170;          // +0x170
    byte  pad_174[0x54];    // +0x174
    int   unk_1C8;          // +0x1C8
    int   unk_1CC;          // +0x1CC
    int   unk_1D0;          // +0x1D0
    int   unk_1D4;          // +0x1D4
    byte  pad_1D8[0x200];   // +0x1D8
    int   unk_3D8;          // +0x3D8
    byte  pad_3DC[0x13C];   // +0x3DC
    int   unk_518;          // +0x518
    byte  pad_51C[0x04];    // +0x51C
    float unk_520;          // +0x520
    byte  pad_524[0x08];    // +0x524
    int   unk_52C;          // +0x52C
    byte  pad_530[0x30];    // +0x530
    int   itemValues[128];  // +0x560 .. +0x75F
    byte  pad_760[0x98];    // +0x760
    float unk_7F8;          // +0x7F8
    byte  pad_7FC[0x40];    // +0x7FC
    int   unk_83C[9];       // +0x83C .. +0x85F
    int   unk_860;          // +0x860
    byte  pad_864[0x1DC];   // +0x864 .. +0xA3F
    MAP_PLAYER_FLEET_SUB * unk_A40[6]; // +0xA40 .. +0xA57
    char (*unk_A58)[0x20];  // +0xA58 (128 names)
    byte  pad_A5C[0x04];    // +0xA5C

    int FindItem(const char * name);
    void PlayerUpdate(int value);
    int GetCount(int index);
};

// ---------------------------------------------------------------------------
// CMainMap layout (0x167EA4 bytes).
// ---------------------------------------------------------------------------
struct MAP_ISLAND_ENTRY
{
    int   active;           // +0x000
    int   mapCell;          // +0x004
    char  className[0x40];  // +0x008
    char  unk_048[0x40];    // +0x048
    char  name[0x40];       // +0x088
    char  text[0x200];      // +0x0C8
    int   nation;           // +0x2C8
    char  town[0x40];       // +0x2CC
    int   flagX;            // +0x30C
    int   flagY;            // +0x310
};

struct MAP_SPRITE_ENTRY
{
    int   pad_00[3];        // +0x00
    int   active;           // +0x0C
    int   count;            // +0x10
    word  cells[98];        // +0x14
};

struct MAP_ANCHOR
{
    char  pos[0x40];        // +0x00
    int   island;           // +0x40
};

struct MAP_MESSAGE_ENTRY
{
    int   unk_0;            // +0x000
    int   number;           // +0x004
    char  text[0x800];      // +0x008
};

struct MAP_PATTERN_INFO
{
    int   x, y, dx, dy, a, b; // +0x00
};

class CMainMap
{
public:
    CMainMap();
    ~CMainMap();
    void SaveAllFiles();
    void LoadFlags();
    virtual void Init();
    void UpdateIslandsLayer();
    void LoadPatterns();
    void LoadMessages();
    void LoadSprites();
    void LoadIslands();
    void LoadAnchors();
    BOOL ShowIslandCell(long x, long y, long flag, long sprite);
    BOOL ShowCell(long x, long y, long flag, long sprite);
    virtual void Start();
    virtual BOOL Stop();
    virtual int AlwaysOne() { return 1; }
    virtual BOOL Realize();
    void CheckCell(long cell);
    void WaitForTime(DWORD deltaTime);
    void StartNewSector(long island);
    long GetNationFromLayer(long layer, long x, long z, long nearIsland, long * pattern);
    long GetShipType(BOOL merchant, long minClass, long maxClass);
    long GetShipType(BOOL merchant, long classCode);
    long ProcessPattern(long idx, long nation, long pattern);
    void CalculateOurEnemyHP(long * ourHp, long * enemyHp);
    BOOL isEnemy(long nation1, long nation2);
    BOOL GetWar(long existLayer, long x, long y, long firstNation, long nearIsland, long * nation);
    void MapSailAndEvent(DWORD deltaTime, float x, float z);
    void OpenIsland(char * newIslandName, BOOL setShip);
    void OpenIsland(long i, long cell);
    int UpdatePlayerHP();
    virtual BOOL Execute(DWORD deltaTime);
    virtual BOOL ProcessMessage(LPBYTE data);
    virtual BOOL ProcessMessage(DWORD msg, DWORD wParam, DWORD lParam);
    void GoGoGo();
    virtual void Slot8(dword a) { }
    void DrawIslands();
    void DrawAnchors();
    void DrawIslandsFlags();
    void SetMessages(BOOL flag, long message, char * txt);
    long SetReputationMessage();
    BOOL TryBuntInSea();
    void TryBunt();
    void ProcessButtonYes();
    void PressExit();
    void ButtonCallback(CButton * b, char * temp);
    void EditCallback(CEdit * e, char * temp);
    void EditMessagesCallback(CEdit * e, char * temp);
    void EditAnchorCallback(CEdit * e, char * temp);
    BOOL Sail2Island(long island);
    void EditIslandCallback(CEdit * e, char * temp);
    virtual void DoNothing() { }
    virtual void Slot10() { }
    virtual void Slot11() { }
    virtual int Slot12();
    virtual int Slot13() { return 1; }
    virtual int Slot14() { return 1; }
    virtual int Slot15(dword a) { return 1; }
    virtual int Slot16(dword a, dword b, dword c) { return 1; }
    virtual int Slot17(dword a) { return 1; }
    virtual void Slot18(dword a) { }
    virtual void Slot19() { }

    int    m_004;
    int    m_008;
    int    m_00C;
    int    m_010;
    int    m_014;
    int    m_018;
    int    m_01C;
    byte   pad_020[0x18];
    int    m_038;
    int    m_03C;
    int    m_040;
    RECT   m_screenRect;
    int    m_054;
    int    m_058;
    int    m_05C;
    int    m_060;
    int    m_064;
    IDF    m_idf;
    MAP_ISLAND_ENTRY m_islands[64];
    int    m_visibleIslands[64];
    int    m_islandCount;
    int    m_visibleIslandCount;
    int    m_currentIsland;
    int    m_currentAnchor;
    int    m_2E938;
    MAP_SPRITE_ENTRY m_sprites[64];
    int    m_spriteCount;
    MAP_ANCHOR m_anchors[10];
    int    m_anchorCount;
    int    m_321EC;
    MAP_MESSAGE_ENTRY m_messages[64];
    int    m_messageCount;
    char   m_repairText[6][0x100];
    int    m_patternWidth;
    int    m_patternHeight;
    int    m_patterns[4][20][15];
    int    m_layer[300];
    int    m_patternIsland[32][32];
    MAP_PATTERN_INFO m_patternInfo[64];
    int    m_patternCount2;
    float  m_playerState[6];
    int    m_55788;
    int    m_5578C;
    int    m_55790[2];
    int    m_enemyPatterns[2][24];
    int    m_55858[7];
    CEdit * m_editDesc;
    CEdit * m_editTime;
    CEdit * m_editIsland;
    CEdit * m_editAnchor;
    CEdit * m_editMessages;
    int    m_55888;
    byte   pad_5588C[0xFA0];
    int    m_5682C;
    int    m_56830;
    int    m_56834;
    RECT   m_shipRect;
    RECT   m_anchorRect;
    int    m_anchorTexture;
    int    m_5685C;
    RECT   m_messageRect;
    int    m_56870;
    float  m_56874;
    float  m_56878;
    float  m_5687C;
    byte   m_cells[1200][900];
    MAP_UI_FORMAT m_buttons[20];
    MAP_UI_FORMAT m_titles[64];
    MAP_2D * m_2d;
    int    m_167B84;
    int    m_167B88;
    int    m_167B8C;
    int    m_167B90;
    int    m_167B94;
    int    m_167B98;
    float  m_167B9C;
    float  m_167BA0;
    float  m_167BA4;
    float  m_167BA8;
    float  m_167BAC;
    float  m_167BB0;
    float  m_167BB4;
    float  m_167BB8;
    float  m_167BBC;
    float  m_167BC0;
    float  m_167BC4;
    float  m_167BC8;
    float  m_167BCC;
    float  m_167BD0;
    float  m_167BD4;
    float  m_167BD8;
    int    m_167BDC;
    int    m_167BE0;
    int    m_167BE4;
    int    m_167BE8;
    int    m_167BEC;
    int    m_167BF0;
    int    m_167BF4;
    int    m_167BF8;
    RECT   m_mapRect;
    RECT   m_mapCloseRect;
    int    m_167C1C;
    int    m_167C20;
    int    m_firstStart;
    int    m_167C28;
    int    m_167C2C;
    int    m_167C30;
    int    m_167C34;
    int    m_167C38;
    int    m_167C3C;
    int    m_167C40;
    int    m_167C44;
    int    m_167C48;
    char   m_armadaLabel[0x100];
    char   m_fleetLabel[0x100];
    CScrollBar * m_scroll;
    MAP_EDITBOX_LAYOUT m_editLayout;
};

// ---------------------------------------------------------------------------
// Module globals.
// ---------------------------------------------------------------------------
extern MAP_API * g_api;            // 0x100559E0
extern MAP_API2D * g_api2d;        // 0x100559E4
extern MAP_SOUND * g_api3;          // 0x100559E8
extern MAP_PATH * g_path;          // 0x100559DC
extern MAP_FONT * g_font;          // 0x10055A08
extern LOG * g_log;                // 0x10055114
extern VAPI_DISPATCH_OBJECT * g_dispatch; // 0x10020770
extern MAP_SOUND * g_sound;        // 0x10055A38
extern MAP_API2D * g_blitApi2d;    // 0x100781A4
extern MAP_API * g_uiApi;          // 0x10055A30
extern MAP_API2D * g_uiApi2d;      // 0x10055A34
extern VAPI_DISPATCH_OBJECT * g_uiDispatch; // 0x10055A2C

extern float g_uiScaleX;            // 0x10055548
extern float g_uiScaleY;            // 0x1005558C
extern char ReturnedString[4096];   // 0x1005409C
extern int g_surfaceHandles[1024];  // 0x10075A98 (initialized -1234 by reset)
extern int g_surfaceCount;          // 0x10076A98
extern char g_surfaceNames[1024][0x80]; // 0x10055A98
extern char g_imagePrefix[2];       // 0x100781AC
extern MAP_UI_MANAGER g_uiManager;  // 0x10020778
extern MAP_TYPE_ICON g_typeIcons[32]; // 0x10055140
extern WorldData g_worldData;       // 0x10020810
extern CMainMap * g_mainMapA;       // 0x10055A04
extern CMainMap * g_maps[20];          // 0x10055738
extern int g_unk_10055544;          // 0x10055544
extern int g_unk_100555A0;          // 0x100555A0
extern int g_unk_100555A4;          // 0x100555A4
extern int g_unk_100555A8;          // 0x100555A8
extern int g_unk_1005570C;          // 0x1005570C
extern int g_unk_10055710;          // 0x10055710
extern int g_unk_10055714;          // 0x10055714
extern int g_unk_10055720;          // 0x10055720
extern int g_unk_10055724;          // 0x10055724
extern int g_unk_10055728;          // 0x10055728
extern int g_unk_10055734;          // 0x10055734
extern int g_unk_10055788;          // 0x10055788
extern int g_unk_10020730;          // 0x10020730
extern int g_unk_10020734;          // 0x10020734
extern int g_unk_1002073C;          // 0x1002073C
extern int g_unk_10020740;          // 0x10020740
extern int g_unk_10020744;          // 0x10020744
extern int g_unk_10020748;          // 0x10020748
extern int g_unk_1002074C;          // 0x1002074C
extern int g_unk_10020750;          // 0x10020750
extern int g_unk_10020754;          // 0x10020754
extern int g_unk_10020758;          // 0x10020758
extern int g_unk_1002075C;          // 0x1002075C
extern RECT g_screenRect;           // 0x10020760
extern int g_unk_10020774;          // 0x10020774
extern int g_unk_100207C8;          // 0x100207C8
extern int g_unk_100207CC;          // 0x100207CC
extern int g_unk_100207D0;          // 0x100207D0

extern MAP_GAME_INFO * g_gameInfo;      // 0x10055734
extern MAP_PLAYER * g_player;           // 0x10055A0C
extern int g_activeMapIndex;            // 0x1001EDA8
extern int g_prevMapIndex;              // 0x10055118
extern int g_mapActive;                 // 0x100559EC
extern int g_mapFlag100559F4;           // 0x100559F4
extern int g_playerF4;                  // 0x100555F0
extern int g_screenSurface;             // 0x100555F4
extern int g_scrollTexUp[3];            // 0x100555F8
extern char g_islandNameBuf[0x100];     // 0x1005560C
extern int g_scrollUpTex[3];            // 0x1005570C
extern int g_scrollDownTex[3];          // 0x10055720
extern int g_cursorTex[9];              // 0x100207D0
extern char g_emptyDirs[6][4];           // 0x10020740..57
extern char g_20758[4];                 // 0x10020758
extern char g_2075C[4];                 // 0x1002075C
extern RECT g_cursorRects[8];           // 0x10055798
extern byte g_unk_10055818[0x70];       // 0x10055818
extern int g_unk_10055888[0x55];        // 0x10055888
extern char g_emptyPath2[4];            // 0x10055A20
extern int g_facesTex[27];              // 0x1005509C
extern RECT g_screenRect2;              // 0x10055120
extern RECT g_20720Rect;                // 0x10020720
extern int g_flagCounts[4];             // 0x100206F8
extern int g_flagTextures[40];           // 0x10020630
extern int g_flagMissing[4];             // 0x1002070C
extern int g_10054094;                  // 0x10054094
extern int g_10054098;                  // 0x10054098
extern int g_20730;                     // 0x10020730
extern float g_20734;                   // 0x10020734
extern int g_2073C;                     // 0x1002073C
extern int g_207C8;                     // 0x100207C8
extern int g_207CC;                     // 0x100207CC
extern int g_559FC;
extern int g_55A10;
extern int g_55A14;
extern int g_55A18;
extern RECT g_55788Rect;                // 0x10055788

// framework entry points
char * __fastcall MapFindToken(const char * text, const char * token);
char * __fastcall MapSplitToken(const char * s, char * out, const char * delim);
int   __fastcall MapFileExists(const char * name);
void  __fastcall MapReadFile(const char * name, void * buf, size_t size);
void  __fastcall MapRegisterApi2D(MAP_API2D * api2d);
void  __fastcall MapSetCurrentSurface(dword surface);
void  __stdcall  MapSetScale(float sx, float sy);
void  MapBlitBackground();
int   __fastcall MapLoadImageVariant(const char * name, const char * suffix,
                                     const char * prefix);
int   __fastcall MapLoadImage(const char * name, const char * prefix);
int   __fastcall MapCreateSurface(RECT * rc);
void  __fastcall MapReleaseSurfaces();
void  __fastcall MapClipScreenRects(RECT * src, RECT * dst);
void  __fastcall MapClipRects(RECT * src, RECT * dst, RECT * bounds);
BOOL  __fastcall MapGetCursor(POINT * pt);
void  __fastcall MapBlit(int image, int x, int y, int flag);
void  __fastcall MapBlitImage(int surface, int image, int x, int y, int flag);
void  __fastcall MapBlitImageRaw(int surface, int image, int x, int y, int flag);
void  __fastcall MapBlitClipped(int surface, int image, RECT * bounds,
                                int dx, int dy, int flag);
void  __fastcall MapBlitRect(int surface, int image, RECT * rect, int flag);
void  __fastcall MapBlitRectAt(int surface, int image, RECT * rect,
                               int dx, int dy, int flag);
void  __fastcall MapBlitScaled(int surface, int image, RECT * rect,
                               int a, int b, int flag);
void  __fastcall MapBlitRects(int surface, int image, RECT * dst,
                              RECT * src, int flag);

int  __fastcall MapLayoutPositions(const char * layout, RECT * rect,
                                   int * xOut, int * yOut);
int  __fastcall MapParseFormat(const char * app, const char * key,
                               int surface, void * out);
CEdit * __fastcall MapCreateText(const char * app, const char * key,
                                int surface, int a4, MAP_NOTIFY callback, dword owner,
                                MAP_2D * r2d);
int  __fastcall MapCreateButton(const char * app, const char * key,
                                int surface, int a4, int a5, int a6,
                                MAP_NOTIFY callback, dword owner, void * slot,
                                MAP_2D * r2d);
CScrollBar * __fastcall MapCreateTextBox(const char * app, const char * key,
                                         int a3, MAP_2D * r2d, int a5, void * desc,
                                         MAP_NOTIFY callback, dword owner);
void __fastcall MapFillRect(int image, int id, int left, int top,
                            int right, int bottom, RECT * out);
void __fastcall MapLoadLayoutRect(const char * app, const char * key, int id,
                                  int dx, int dy, int image, RECT * out);

void __fastcall MapButtonCallback(void * sender, dword user);
void __fastcall MapEditCallback(void * sender, dword user);
void __fastcall MapEditMessagesCallback(void * sender, dword user);
void __fastcall MapEditAnchorCallback(void * sender, dword user);
void __fastcall MapEditIslandCallback(void * sender, dword user);

long __cdecl MapDrawText(MAP_FONT * font, char * face, int size,
                         int surface, int x, int y, int flags, int flags2,
                         COLORREF color, const char * fmt, ...);

#endif
extern char g_fontLang[4];
extern char Default[4];
extern char g_empty1[4];
extern char g_empty2[4];
extern char g_emptyPath[4];
