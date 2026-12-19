#ifndef _TOWN_H_
#define _TOWN_H_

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
#include "TOWN_strings.h"

// ---------------------------------------------------------------------------
// Engine interfaces.
// ---------------------------------------------------------------------------

class TOWN_API
{
public:
    virtual ~TOWN_API();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual dword v29(void * out);
    virtual void s30();
    virtual void * v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void * v50(dword kind);
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void * v59(void * source);
    virtual void * v60(dword a);
    virtual void s61();
    virtual void v62(dword a, dword b, dword c);
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void v69(dword a);
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual dword v73(dword a);
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void v77(dword a, dword b);
};

class TOWN_API2D
{
public:
    virtual ~TOWN_API2D();
    virtual void v01();
    virtual dword v02(RECT * rect);
    virtual dword v03(const char * name);
    virtual void v04();
    virtual dword v05(dword a, dword b, dword c, RECT * r1, RECT * r2,
                       dword flag);
    virtual void v06();
    virtual dword v07(dword surface, RECT * rect);
    virtual dword v08(dword surface);
    virtual void v09(dword surface, void * data);
    virtual void v10();
    virtual void * v11(dword surface);
    virtual void v12(dword surface, HDC hdc);
    virtual HDC v13(dword surface);
    virtual dword v14();
};

class TOWN_SOUND_API
{
public:
    virtual ~TOWN_SOUND_API();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void v04(char * name, dword flag);
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void v09(float volume);
};

struct TOWN_DISPATCH_TABLE
{
    void * slots[0xB8 / 4];
    dword (__cdecl * event)(void * api, dword cmd, dword a, dword b,
                            char * fmt, ...);
};

struct TOWN_DISPATCH
{
    TOWN_DISPATCH_TABLE * table;
};

typedef dword (__cdecl *TOWN_EVENT_FN)(void * api, dword cmd, dword a,
                                       dword b, char * fmt, ...);

inline TOWN_EVENT_FN TownEventOf(TOWN_DISPATCH * iface)
{
    return iface->table->event;
}

struct TOWN_GAME_INFO
{
    byte unk_00[0x74];
    char m_name[0x40];
};

// ---------------------------------------------------------------------------
// IDF reader / world data.
// ---------------------------------------------------------------------------

struct TOWN_FIELD
{
    dword unk_00;
    char  name[0x40];
    char  value[0x40];
};

struct TOWN_CACHE_ENTRY
{
    dword fieldCount;
    TOWN_FIELD fields[32];
};

class TWN_IDF
{
public:
    TWN_IDF();
    virtual ~TWN_IDF();
    virtual int Open(const char * filename);

    void  Close();
    int   LoadIndex();
    int   LoadRecord(int index);
    int   FindRecord(const char * field, const char * value);
    const char * GetField(int index, const char * field);

    dword m_header0;                 // +0x004
    int   m_recordCount;             // +0x008
    dword m_header2;                 // +0x00C
    dword m_fieldCount;              // +0x010
    TOWN_FIELD m_fields[32];         // +0x014 .. +0x1093
    dword m_cacheEnabled;            // +0x1094
    int   m_cacheCount;              // +0x1098
    int   m_cacheNext;               // +0x109C
    dword m_cacheIds[32];            // +0x10A0 .. +0x111F
    TOWN_CACHE_ENTRY m_cache[32];    // +0x1120 .. +0x2219F
    HANDLE m_hFile;                  // +0x221A0
    dword m_currentRecord;           // +0x221A4
    dword unk_221A8;                 // +0x221A8
    char  m_filename[MAX_PATH];      // +0x221AC .. +0x222AF
    dword *m_offsets;                // +0x222B0
    dword *m_keys;                   // +0x222B4
    dword m_lastFindRecord;          // +0x222B8
    int   m_lastFieldIndex;          // +0x222BC
};

struct TOWN_SHIP_RECORD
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

struct TOWN_WEAPON_RECORD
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

struct TOWN_NATION_RECORD
{
    char  name[0x40];             // +0x00
    char  filename[0x40];         // +0x40
    char  text[0x40];             // +0x80
    char  music[0x40];            // +0xC0
    byte  pad_100[0x0C];          // +0x100
};

struct TOWN_ISLAND_RECORD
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

struct TOWN_OFFICER_RECORD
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

struct TOWN_ITEM_RECORD
{
    char  name[0x44];             // +0x00
    char  filename[0x40];         // +0x44
    char  description[0x40];      // +0x84
};

struct TOWN_SKILL_RECORD
{
    char  name[0x40];             // +0x00
    int   upgradePerPoint;        // +0x40
    char  filename[0x40];         // +0x44
    int   minValue;               // +0x84
    int   maxValue;               // +0x88
    char  text[0x40];             // +0x8C
};

struct TOWN_SHIP_MODEL_REF
{
    byte  pad_000[0x4F8];
    char  filename[0x104];
};

class TWN_DATA
{
public:
    TWN_DATA();
    ~TWN_DATA();

    const char * GetField(int index, const char * name)
    {
        strcpy(m_default, a0);
        const char * value = m_idf.GetField(index, name);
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
    int FindShip(const char * filename);
    int FindNation(const char * name);
    void CheckAll();

    TWN_IDF m_idf;                 // +0x000 .. +0x222BF
    TOWN_SHIP_RECORD m_ships[64];  // +0x222C0 .. +0x25ABF
    int   m_shipCount;             // +0x25AC0
    int   m_maxShipClass;          // +0x25AC4
    byte  pad_25AC8[0x5C];         // +0x25AC8 .. +0x25B23
    int   unk_25B24;               // +0x25B24
    TOWN_WEAPON_RECORD m_cannons[32]; // +0x25B28 .. +0x270A7
    int   m_cannonCount;           // +0x270A8
    TOWN_NATION_RECORD m_nations[5]; // +0x270AC .. +0x275E7
    int   m_nationCount;           // +0x275E8
    TOWN_ISLAND_RECORD m_islands[48]; // +0x275EC .. +0x2AB2B
    int   m_islandCount;           // +0x2AB2C
    int   unk_2AB30;               // +0x2AB30
    int   unk_2AB34;               // +0x2AB34
    TOWN_OFFICER_RECORD m_officers[16]; // +0x2AB38 .. +0x2BCB7
    int   m_officerCount;          // +0x2BCB8
    TOWN_ITEM_RECORD m_items[128]; // +0x2BCBC .. +0x31EBB
    int   m_itemCount;             // +0x31EBC
    TOWN_SKILL_RECORD m_skills[32]; // +0x31EC0 .. +0x3383F
    int   m_skillCount;            // +0x33840
    char  m_default[0x40];         // +0x33844 .. +0x33883
};

// ---------------------------------------------------------------------------
// UI base and message-box window.
// ---------------------------------------------------------------------------

typedef void (__fastcall *TOWN_WINDOW_CALLBACK)(dword arg, dword button);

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

    virtual int Create() = 0;
    virtual void Show() = 0;
    virtual int Activate() = 0;
    virtual int AlwaysOne();
    virtual int Update() = 0;
    virtual int MouseMove(int a2) = 0;
    virtual int Input(int a2, int a3, int a4) = 0;
    virtual BOOL OnNotify(void * p) = 0;
    virtual void NoopArg(int a2);
    virtual void Noop() {}

    union
    {
        dword m_004;
        dword m_flags;
    };
    union
    {
        dword m_008;
        dword m_surfaceB;
    };
    dword m_00C;
    dword m_010;
    dword m_014;
    dword m_018;
    dword m_01C;
    dword m_020;
    dword m_024;
    dword m_028;
    dword m_02C;
    dword m_030;
    dword m_034;
    dword m_038;
    dword m_03C;
    dword m_040;
    union
    {
        RECT m_screenRect;
        struct
        {
            LONG m_044;
            LONG m_048;
            LONG m_04C;
            LONG m_050;
        };
    };
    dword m_054;
    dword m_058;
    dword m_05C;
};

struct TWN_DIALOG_SLOT
{
    char m_text[0x80];
    char m_text1[0x100];
    int  m_x;
    int  m_y;
    byte pad_188[8];
    int  m_type;
    int  m_surfaces[4];
    byte pad_1A4[0x28];
    TWN_BUTTON * m_widget;
};

class TWN_WINDOW : public TWN_WINDOW_BASE
{
public:
    TWN_WINDOW();
    ~TWN_WINDOW();

    virtual int Create();
    virtual void Show();
    virtual int Activate();
    virtual int Update();
    virtual int MouseMove(int a2);
    virtual int Input(int a2, int a3, int a4);
    virtual BOOL OnNotify(void * p);

    int OpenDialog(int a2, char * source, int a4, int a5, int a6);

    TWN_DIALOG_SLOT m_slots[5];
    int m_buttonOrder[5];
    int m_currentButton;
    int m_buttonCount;
    TWN_2D * m_2d;
    TWN_TEXTPANEL * m_editControl;
    dword m_994;
    union
    {
        RECT m_frameRect;
        int  m_frame[4];
    };
    dword m_callbackData;
    dword m_dialogFlags;
    TOWN_WINDOW_CALLBACK m_callback;
};

// ---------------------------------------------------------------------------
// Widgets.
// ---------------------------------------------------------------------------

struct TWN_LINE
{
    const char * start;
    int          count;
    int          width;
};

typedef void * (__fastcall *TOWN_NOTIFY)(void * widget, dword user);

class TWN_CONTROL
{
public:
    TWN_CONTROL();
    ~TWN_CONTROL();

    virtual void SetText(const char * text);
    virtual void GetCallback() {}
    virtual int Process(POINT * pt, int a3, int a4, int a5);
    virtual BOOL PointInRect(RECT * a, RECT * b);
    virtual void SetActive(int v);
    virtual void OnEvent() {}
    virtual int SetSize(int v);
    virtual BOOL OffsetPosition(int dx, int dy);

    void * m_owner;           // +0x004
    int    m_type;            // +0x008
    RECT   m_rect;            // +0x00C
    int    m_1C;              // +0x01C
    int    m_20;              // +0x020
    int    m_24;              // +0x024
    int    m_28;              // +0x028
    dword  m_color;           // +0x02C
    byte   pad_030[0x14];     // +0x030 .. +0x043
    dword  m_44;              // +0x044
    dword  m_48;              // +0x048
    int    m_enabled;         // +0x04C
    int    m_50;              // +0x050
    byte   pad_054[0x10];     // +0x054 .. +0x063
    dword  m_64;              // +0x064
    dword  m_68;              // +0x068
    dword  m_6C;              // +0x06C
    int    m_70;              // +0x070
    TWN_FONT * m_font;        // +0x074
    int    m_fontSize;        // +0x078
    char   m_fontName[0x80];  // +0x07C .. +0x0FB
    char   m_title[0x80];     // +0x0FC .. +0x17B
};

class TWN_BUTTON : public TWN_CONTROL
{
public:
    TWN_BUTTON(void * owner);
    int Setup(int a2, RECT * rect, int a4, int a5, int a6, int a7);

    virtual void GetCallback();
    virtual int Process(POINT * pt, int a3, int a4, int a5);
    virtual BOOL PointInRect(RECT * a, RECT * b);
    virtual void SetActive(int v);

    void SetState(int state);
    void SetEnabledState(int enabled);

    int    unk_17C;
    TOWN_NOTIFY m_callback;
    int    m_dragX;
    int    m_dragY;
    int    m_dragging;
    int    m_dragOffset;
    int    m_dragStep;
};

class TWN_TEXTPANEL : public TWN_CONTROL
{
public:
    TWN_TEXTPANEL();
    int Setup(int a2, RECT * rect, const char * fontName, int fontSize,
              int a6, int a7, int a8);
    void SetLineHeight(int lineHeight);
    int Layout(int mode, const char * text, int maxWidth);

    using TWN_CONTROL::SetText;
    int SetText(char * text);
    int SetText(int value);
    int InputChar(unsigned int ch);
    int HandleKey(int key);
    int SetInputEnabled(int value);

    virtual void GetCallback();
    virtual int Process(POINT * pt, int a3, int a4, int a5);
    virtual void SetActive(int v);
    virtual void OnEvent();

    dword  m_17C;
    TWN_LINE m_lines[512];
    int    m_lineCount;
    int    m_cursor;
    int    m_topLine;
    int    m_visibleLines;
    int    m_blinkState;
    int    m_activeLine;
    int    m_lineOffset;
    char   m_text[0x1000];
    char   m_maskedText[0x1000];
    int    m_clearFlag;
    int    m_maxLen;
    int    m_mode;
    int    m_clickLine;
    int    m_lineHeight;
    int    m_maxHeight;
    int    m_scrollOffset;
    int    m_measuredHeight;
    int    pad_39BC;
    int    m_redraw;
    dword  m_surface;
    int    pad_39C8;
    int    m_relayout;
    TOWN_NOTIFY m_callback;
};

class TWN_EDITBOX : public TWN_CONTROL
{
public:
    TWN_EDITBOX();
    int Setup(int a2, RECT * rc, int a4, int a5, int a6);
    int Reset();
    void UpdateScrollBar();
    void SetPageSize(int a2);
    void SetScrollPos(int a2);
    void SetScrollRange(int a2, int a3, int a4);

    virtual void GetCallback();
    virtual int Process(POINT * pt, int a3, int a4, int a5);
    virtual void SetActive(int v);

    int unk_17C;
    int unk_180;
    int m_scrollPos;
    int m_scrollMin;
    int m_scrollMax;
    int m_thumbSize;
    int m_thumbPos;
    int m_pageSize;
    TWN_BUTTON * m_scrollUp;
    TWN_BUTTON * m_scrollDown;
    int unk_1A4;
    int m_visible;
    int unk_1AC;
    int unk_1B0;
    int m_1B4;
    int m_dirty;
};

// ---------------------------------------------------------------------------
// 2D manager / font / path.
// ---------------------------------------------------------------------------

class TWN_2D
{
public:
    TWN_2D(TOWN_API * api, void * cookie);
    ~TWN_2D();

    void SetViewport(int x, int y);
    TWN_BUTTON * CreateButton(int a2, RECT * rc, int a4, int a5, int a6,
                              int a7);
    TWN_TEXTPANEL * CreateTextPanel(int a2, RECT * rc, TWN_FONT * font,
                                    const char * fontName, int fontSize,
                                    int surface, int callback, int user);
    TWN_EDITBOX * CreateEditBox(int a2, RECT * rc, int a4, int a5, int a6);
    void AttachEditBoxButtons(TWN_EDITBOX * edit, RECT * rc1, RECT * rc2,
                              int a5, int a6);
    int Reset();
    int SetModal(int mode);
    int ProcessEvent(POINT * pt, int event, int a4, int a5);

    TOWN_API * m_api;            // +0x000
    void * m_owner;              // +0x004
    int m_closeFlag;             // +0x008
    int m_drawX;                 // +0x00C
    int m_drawY;                 // +0x010
    int m_moveX;                 // +0x014
    int m_moveY;                 // +0x018
    TWN_CONTROL * m_widgets[512]; // +0x01C .. +0x81B
    int m_widgetCount;           // +0x81C
    int m_active;                // +0x820
    int m_viewportX;             // +0x824
    int m_viewportY;             // +0x828
    int m_mouseDown;             // +0x82C
    int m_modal;                 // +0x830
    union
    {
        void * m_cookie;         // +0x834
        void (__fastcall * m_callback)(TWN_2D * self, int arg);
    };
};

struct TWN_FONT_GLYPH
{
    int cx;
    int unk_04;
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
            int  height;
        };
    };
    char faceName[0x100];
    int  bold;
    HFONT font;
    int  unk_144;
    TWN_FONT_GLYPH glyphs[251];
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
    TWN_FONT(TOWN_API * api, TOWN_API2D * api2d);
    ~TWN_FONT();

    int  GetFont(char * faceName, int size);
    int  GetFontId(const char * faceName, int size);
    int * MeasureFont(int fontId, const char * str, int * outWidth,
                      int * outHeight);
    int * MeasureText(char * faceName, int size, int a4, const char * chars,
                      int * outWidth, int * outHeight);
    void BlendSurfaces(int a2, int a3);
    void ClipBlit(int surface, RECT * a3, RECT * a4);

    union
    {
        struct
        {
            TOWN_API *   m_api;      // +0x000
            TOWN_API2D * m_api2d;    // +0x004
            dword m_surface;         // +0x008
            HDC   m_hdc;             // +0x00C
            dword unk_10;            // +0x010
            float m_scale;           // +0x014
            int   m_18;              // +0x018
            int   m_1C;              // +0x01C
            int   m_20;              // +0x020
            int   m_avgR;            // +0x024
            int   m_avgG;            // +0x028
            int   m_avgB;            // +0x02C
            int   m_hasAvg;          // +0x030
            TWN_PATH * m_path;       // +0x034
        };
        struct
        {
            TWN_FONT_ENTRY m_fonts[196]; // +0x00000 .. +0x9FD2F
            TWN_FONT_TAIL  m_tail;       // +0x9FD30 .. +0x9FD6B
        };
    };
};

class TWN_PATH
{
public:
    TWN_PATH(const char * file, const char * dir, const char * lang);
    ~TWN_PATH();
    const char * ResolveTemplate(char * source);
    void ResolveKey(char * buffer, const char * token);
    const char * ResolveApp(const char * app, char * source);
    const char * ReadKey(const char * app, const char * key, char * out);
    char * GetKey(const char * app, const char * key);
    const char * GetKeyInto(const char * app, const char * key, char * source);
    void ResolveText(char * source);
    void GetRectKey(const char * app, const char * key, int * out,
                    float scaleX, float scaleY);
    void GetIntList(const char * app, const char * key, int * out, int count);

    char m_dir[0x100];       // +0x000 .. +0x0FF
    char m_value[0x400];     // +0x100 .. +0x4FF
    char m_interface[0x100]; // +0x500 .. +0x5FF
    char m_language[0x100];  // +0x600 .. +0x6FF
};

struct TWN_UI_MANAGER
{
    TWN_UI_MANAGER();
    ~TWN_UI_MANAGER();
    void UiAdd(void * widget);
    int  UiRemove(void * widget);
    int  UiUpdate();
    int  UiMouseMove(int a2);
    int  UiNotify(int a2);
    void UiBringToFront(int index);
    int  UiDispatch(int event, int a3, int a4);

    void * widgets[16];   // +0x00 .. +0x3F
    dword field_40;       // +0x40
    int   count;          // +0x44
    int   active;         // +0x48
    int   pressed;        // +0x4C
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
    char  run[0x80];
    int   x;
    int   y;
    int   unk_188[2];
    int   type;
    dword surfaces[4];
    byte  unk_1A4[0x28];
    TWN_BUTTON * widget;
};

struct TWN_UI_FORMAT_EX
{
    char  text[0x100];
    RECT  rect;
    int   x;
    int   y;
    char  fontName[0x40];
    int   fontSize;
    int   flags;
    int   unk_160[4];
    dword color;
};

struct TWN_EDITBOX_LAYOUT
{
    int  unk_00;
    int  unk_04;
    int  unk_08;
    int  unk_0C;
    int  unk_10;
    int  unk_14;
    int  unk_18;
    int  unk_1C[12];
    int  unk_4C;
};

struct TWN_TEXT_PANEL_STATE
{
    byte  pad_000[0x2C];
    dword color;
    dword shadowColor;
};

struct TWN_BUTTON_STATE
{
    byte  pad_000[0x34];
    dword colors[4];
    byte  pad_044[0x10];
    dword surfaces[4];
};

inline int TwnGetFontId(TWN_FONT * font, char * face, int size)
{
    return font->GetFontId(face, size);
}

inline void TwnMeasureText(TWN_FONT * font, char * face, int size, int a4,
                           const char * chars, int * outWidth,
                           int * outHeight)
{
    font->MeasureText(face, size, a4, chars, outWidth, outHeight);
}

// ---------------------------------------------------------------------------
// Helpers.
// ---------------------------------------------------------------------------

const char * __fastcall TWN_FindToken(const char * text, const char * token);
void __fastcall TWN_FillRect(int image, int id, int left, int top, int right,
                             int bottom, RECT * out);
int  __fastcall TWN_SyncLayoutRect(const char * app, const char * key, int a3);
void __fastcall TWN_LoadLayoutRect(const char * app, const char * key, int id,
                                   int dx, int dy, int image, RECT * out);
int  __fastcall TWN_LayoutPositions(const char * layout, RECT * rect,
                                    int * xOut, int * yOut);
int  __fastcall TWN_ParseFormat(const char * app, const char * key, int surface,
                                void * out);
int  __fastcall TWN_CreateText(const char * app, const char * key, int surface,
                               int a4, int callback, int owner,
                               TWN_2D * r2d);
int  __fastcall TWN_ParseFormatEx(const char * app, const char * key, int a3,
                                  void * out, int a5, int a6, int a7, int a8);
int  __fastcall TWN_CreateButton(const char * app, const char * key, int surface,
                                 int a4, int a5, int a6, int callback,
                                 int owner, void * slot, TWN_2D * r2d);
int  __fastcall TWN_DrawTextBlock(TWN_TEXTPANEL * panel, TWN_WINDOW * window);
int  __fastcall TWN_CreateTextBox(const char * app, const char * key,
                                  void * surface, TWN_2D * r2d, int a5,
                                  void * desc, int callback, int owner);

long __cdecl TWN_DrawText(TWN_FONT * font, char * face, int size, int surface,
                          int x, int y, int flags, int flags2, COLORREF color,
                          const char * fmt, ...);

void  __fastcall TWN_NullSub1(void *);
int   __fastcall TWN_RegisterApi2D(TOWN_API2D * api2d);
void  __fastcall TWN_SetCurrentSurface(dword surface);
void  __stdcall  TWN_SetScale(float sx, float sy);
int   __fastcall TWN_FileExists(const char * name);
int   TWN_BlitBackground();
void  __fastcall TWN_ScaleRect(RECT * rc);
BOOL  __fastcall TWN_GetCursor(POINT * pt);
int   __fastcall TWN_LoadImageVariant(const char * name, const char * suffix,
                                      const char * prefix);
void  TWN_ReleaseSurfaces();
int   __fastcall TWN_CreateSurface(RECT * rc);
int   __fastcall TWN_CreateImage(const char * name, const char * prefix);
int   __fastcall TWN_LoadImage(const char * name, const char * prefix);
void  __fastcall TWN_ReadFile(const char * name, void * buf, size_t size);
const char * __fastcall TWN_SplitToken(const char * s, char * out,
                                       const char * delim);
void  __fastcall TWN_ClipScreenRects(RECT * src, RECT * dst);
void  __fastcall TWN_ClipRects(RECT * src, RECT * dst, RECT * bounds);
void  __fastcall TWN_Blit(int surface, int x, int y, int flag);
void  __fastcall TWN_BlitImage(int surface, int image, int x, int y,
                               int flag);
void  __fastcall TWN_BlitRect(int surface, int image, RECT * rect, int flag);
void  __fastcall TWN_BlitRectOffset(int surface, int image, RECT * rect,
                                    int dx, int dy, int flag);
void  __fastcall TWN_BlitScaled(int surface, int image, RECT * rect, int a4,
                                int a5, int flag);
void  __fastcall TWN_BlitRects(int surface, int image, RECT * dst,
                               RECT * src, int flag);
void  __fastcall TWN_BlitImageRect(int surface, int image, RECT * rect,
                                   int dx, int dy, int flag);

void __fastcall TWN_WindowButtonNotify(TWN_BUTTON * button, TWN_WINDOW * win);
void __fastcall TWN_WindowEditNotify(TWN_TEXTPANEL * edit, TWN_WINDOW * win);
int  TWN_FindShipIndex(const void * shipObject);
int  __fastcall TWN_SwitchScreen(int index);
void __fastcall TWN_NullSub1(void *);

// ---------------------------------------------------------------------------
// Globals.
// ---------------------------------------------------------------------------

extern TWN_PATH * lpFileName;
extern TWN_FONT * ArgList;
extern TOWN_API * dword_1001F508;
extern TOWN_DISPATCH * dword_1001F50C;
extern TOWN_API2D * dword_1001F510;
extern TOWN_SOUND_API * dword_1001F514;
extern TOWN_API2D * dword_10041CF4;
extern TWN_DATA * dword_1001DC78;

extern dword dword_1001C160;
extern dword dword_1001C164;
extern dword dword_1001C168;
extern dword dword_1001DC18;
extern dword dword_1001DC70;
extern dword dword_1001DC74;
extern dword dword_1001EC7C;
extern dword dword_1001ED90;
extern dword unk_1001ED94[32][8];
extern dword dword_1001F1DC[10][8];
extern dword dword_1001F31C;
extern dword unk_1001F320[3];
extern dword dword_1001F334;
extern dword dword_1001F338;
extern dword dword_1001F33C;
extern dword dword_1001F348;
extern dword dword_1001F34C;
extern dword dword_1001F350;
extern dword dword_1001F35C;
extern TWN_WINDOW_BASE * dword_1001F360[32];
extern dword dword_1001F518;
extern dword dword_1001F51C;
extern dword dword_1001F524;
extern dword dword_1001F528;
extern void * dword_1001F52C;
extern void * dword_1001F534;
extern void * dword_1001F538;
extern void * dword_1001F53C;
extern void * dword_1001F540;
extern dword dword_1001F544;
extern void * dword_1001F548;
extern void * dword_1001F54C;
extern dword dword_1001F550;
extern dword dword_1001F554;
extern dword dword_1001F558;
extern dword dword_1001F55C;
extern char g_fmtFloat1[3];
extern char g_fmtFloat2[3];
extern char g_fmtFloat3[3];
extern char asc_1001C05C[2];
extern char asc_1001C0C4[2];
extern char asc_1001C3EC[2];
extern char asc_1001C3F8[2];
extern char asc_1001C404[2];
extern char asc_1001C410[2];
extern char asc_1001C41C[2];
extern char asc_1001C428[2];
extern char asc_1001C438[2];
extern char asc_1001C44C[2];
extern char asc_1001C46C[2];
extern char asc_1001C478[2];
extern char asc_1001C49C[2];
extern char asc_1001C4B0[2];
extern char asc_1001C4C0[2];
extern char asc_1001C4CC[2];
extern char asc_1001C4D8[2];
extern char asc_1001C510[2];
extern char asc_1001C524[2];
extern char asc_1001C52C[2];
extern char asc_1001C538[2];
extern char asc_1001C594[2];
extern char asc_1001C5A8[2];
extern char asc_1001C5C0[2];
extern char asc_1001C5D0[2];
extern char asc_1001C5DC[2];
extern char asc_1001C604[2];
extern char asc_1001CEC0[17];
extern char  unk_1001F560[4];
extern char  unk_1001F564[4];
extern char  unk_1001F568[4];
extern char  byte_1001F56C[4];
extern char  unk_1001F570[4];
extern char  byte_1001F574[4];
extern char  byte_1001F578[4];
extern char  byte_1001F57C[4];
extern dword dword_1001F580;
extern dword dword_1001F584;
extern dword dword_1001F588;
extern dword dword_1001F58C;
extern dword dword_1001F5A0;
extern dword dword_1001F5A4;
extern dword dword_1001F5A8;
extern dword dword_1001F5AC;
extern dword dword_1001F5B0;
extern dword dword_1001F5C8;
extern dword dword_1001F5D0;
extern dword dword_1001F5D4;
extern byte  byte_1001F5D8[4];
extern dword dword_1001F5DC;
extern dword dword_1001F5E0;
extern char  byte_1001F5E4[4];
extern char  unk_1001F5E8[0x400][128];
extern dword dword_1003F5E8[0x400];
extern dword dword_100405E8;
extern word  word_10041CF8;
extern word  word_10041CFC;

extern dword dword_1001CFC8;
extern dword dword_1001CFCC;
extern dword dy;
extern float flt_1001CFD4;
extern float flt_1001CFD8;
extern dword dword_1001CFDC;
extern char  byte_1001CFF8;
extern float flt_1001F194;
extern float flt_1001F1D8;
extern char  byte_1001F598[4];
extern char  byte_1001F59C[4];
extern char  Default[4];

extern char asc_1001CF00[4];
extern char byte_1001CF04;
extern char asc_1001CF10[4];
extern char asc_1001CF24[4];
extern char asc_1001CF2C[4];
extern char byte_1001CF28;

extern dword dword_1001DC08;
extern dword dword_1001DC0C;
extern dword dword_1001DC10;
extern dword dword_1001DC14;
extern dword dword_1001DC1C;
extern TWN_UI_MANAGER unk_1001DC20;

extern dword dword_1001D030;
extern char  unk_1001DBC0[4];
extern char  byte_1001DBC4[4];
extern char  unk_1001DBC8[4];
extern char  byte_1001DBCC[4];
extern char  byte_1001DBD0[4];
extern char  byte_1001DBD4[4];
extern char  byte_1001DBD8[4];
extern char  byte_1001DBDC[4];
extern char  byte_1001DBE0[4];
extern char  unk_1001DBE4[4];
extern void * dword_1001DBE8[8];

extern char ReturnedString[4096];

#endif
