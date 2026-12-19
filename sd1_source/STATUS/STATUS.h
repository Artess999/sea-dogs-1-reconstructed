#ifndef _STATUS_H_
#define _STATUS_H_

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
#include "STATUS_data.h"

class STATUS_API2D;
class STATUS_API;
class STATUS_IDF;
class STATUS_DATA;
class STATUS_FONT;
class STATUS_PATH;
class CControl;
class CButton;
class CEdit;
class CCustomControl;
class STATUS_UI_MANAGER;
class UI_PANEL;
class CLogBook;
class CSChest;
class CSGoods;
class CSShip;
class CSStuff;
class STATUS;

// ---------------------------------------------------------------------------
// Engine interface slots (sN is at byte offset N*4).
// ---------------------------------------------------------------------------
class STATUS_API
{
public:
    virtual ~STATUS_API();              // +0x000
    virtual void s01();                 // +0x004
    virtual void s02();                 // +0x008
    virtual void s03();                 // +0x00C
    virtual void s04();                 // +0x010
    virtual void s05();                 // +0x014
    virtual void s06();                 // +0x018
    virtual void s07();                 // +0x01C
    virtual void s08();                 // +0x020
    virtual void s09();                 // +0x024
    virtual void s10();                 // +0x028
    virtual void s11();                 // +0x02C
    virtual LOG *s12();                 // +0x030
    virtual void s13();                 // +0x034
    virtual void s14();                 // +0x038
    virtual void s15();                 // +0x03C
    virtual void s16();                 // +0x040
    virtual void s17();                 // +0x044
    virtual void s18();                 // +0x048
    virtual void s19();                 // +0x04C
    virtual void s20();                 // +0x050
    virtual void s21();                 // +0x054
    virtual void s22();                 // +0x058
    virtual void s23();                 // +0x05C
    virtual void s24();                 // +0x060
    virtual void s25();                 // +0x064
    virtual void s26();                 // +0x068
    virtual void s27();                 // +0x06C
    virtual void s28();                 // +0x070
    virtual void s29(void * out);       // +0x074
    virtual void s30();                 // +0x078
    virtual void *s31();                // +0x07C
    virtual void s32();                 // +0x080
    virtual void s33();                 // +0x084
    virtual void s34();                 // +0x088
    virtual void s35();                 // +0x08C
    virtual void s36();                 // +0x090
    virtual void s37();                 // +0x094
    virtual void s38();                 // +0x098
    virtual void s39();                 // +0x09C
    virtual void s40();                 // +0x0A0
    virtual void s41();                 // +0x0A4
    virtual dword s42(const char * name, dword a); // +0x0A8
    virtual void s43();                 // +0x0AC
    virtual void s44();                 // +0x0B0
    virtual dword s45(dword cmd, dword a, dword b, dword c, ...); // +0x0B4
    virtual dword s46(dword cmd, dword a, dword b, ...); // +0x0B8
    virtual dword s47(dword cmd, dword a, dword b, ...); // +0x0BC
    virtual void s48();                 // +0x0C0
    virtual void s49();                 // +0x0C4
    virtual dword s50();                // +0x0C8
    virtual void s51();                 // +0x0CC
    virtual void s52();                 // +0x0D0
    virtual void s53();                 // +0x0D4
    virtual void s54();                 // +0x0D8
    virtual void s55();                 // +0x0DC
    virtual void s56();                 // +0x0E0
    virtual void s57();                 // +0x0E4
    virtual void s58();                 // +0x0E8
    virtual void *s59(dword a, dword b); // +0x0EC
    virtual void *s60(dword kind);      // +0x0F0
    virtual void s61();                 // +0x0F4
    virtual void s62(dword a, dword b, dword c); // +0x0F8
    virtual void s63();                 // +0x0FC
    virtual void s64();                 // +0x100
    virtual void s65();                 // +0x104
    virtual void s66();                 // +0x108
    virtual void s67();                 // +0x10C
    virtual void s68();                 // +0x110
    virtual void s69(dword a);          // +0x114
    virtual void s70();                 // +0x118
    virtual void s71(dword a, void * b); // +0x11C
    virtual void s72(dword a);          // +0x120
    virtual dword s73(dword a);         // +0x124
    virtual void s74();                 // +0x128
    virtual void s75();                 // +0x12C
    virtual void s76();                 // +0x130
    virtual void s77(dword a, dword b); // +0x134
    virtual void s78();                 // +0x138
    virtual void s79();                 // +0x13C
    virtual void s80();                 // +0x140
    virtual void *s81(dword a);         // +0x144
    virtual void s82();                 // +0x148
    virtual void s83();                 // +0x14C
    virtual dword s84();                // +0x150
    virtual void s85();                 // +0x154
    virtual void s86();                 // +0x158
    virtual void s87(dword a, dword b, dword c); // +0x15C
    virtual void s88();                 // +0x160
    virtual void s89();                 // +0x164
};

class STATUS_API2D
{
public:
    virtual ~STATUS_API2D();                              // +0x00
    virtual void v01();                                   // +0x04
    virtual dword v02(RECT * rect);                       // +0x08
    virtual int v03(const char * name);                   // +0x0C
    virtual void v04();                                   // +0x10
    virtual dword v05(dword a, dword b, dword c, RECT * r1, RECT * r2,
                      dword flag);                        // +0x14
    virtual void v06();                                   // +0x18
    virtual dword v07(dword surface, RECT * rect);        // +0x1C
    virtual dword v08(dword surface);                     // +0x20
    virtual void v09(dword surface, void * data);         // +0x24
    virtual void v10();                                   // +0x28
    virtual void *v11(dword surface);                     // +0x2C
    virtual void v12(dword surface, HDC hdc);             // +0x30
    virtual HDC v13(dword surface);                       // +0x34
    virtual dword v14();                                  // +0x38
};

class STATUS_SOUND_API
{
public:
    virtual void v00();
    virtual void v01(char * name, dword a, dword b);
};

struct STATUS_GAME_INFO
{
    byte  unk_00[0x14];     // +0x00 .. +0x13
    dword m_flags14;        // +0x14
    byte  unk_18[0x5C];     // +0x18 .. +0x73
    char  m_name[1];        // +0x74
};

// ---------------------------------------------------------------------------
// Binary IDF reader (0x222C0 bytes).
// ---------------------------------------------------------------------------
struct STATUS_IDF_FIELD
{
    dword unk_00;           // +0x00
    char  name[0x40];       // +0x04 .. +0x43
    char  value[0x40];      // +0x44 .. +0x83
};

struct STATUS_IDF_CACHE_ENTRY
{
    dword fieldCount;                   // +0x00
    STATUS_IDF_FIELD fields[32];        // +0x04 .. +0x1083
};

class STATUS_IDF
{
public:
    STATUS_IDF();
    virtual ~STATUS_IDF();
    virtual BOOL Open(const char * filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char * FindField(int record, const char * fieldName);

    dword m_header0;                    // +0x0004
    int   m_recordCount;                // +0x0008
    dword m_header2;                    // +0x000C
    dword m_fieldCount;                 // +0x0010
    STATUS_IDF_FIELD m_fields[32];      // +0x0014 .. +0x1093
    dword m_cacheEnabled;               // +0x1094
    int   m_cacheCount;                 // +0x1098
    int   m_cacheNext;                  // +0x109C
    dword m_cacheIds[32];               // +0x10A0 .. +0x111F
    STATUS_IDF_CACHE_ENTRY m_cache[32]; // +0x1120 .. +0x2219F
    HANDLE m_hFile;                     // +0x221A0
    dword m_currentRecord;              // +0x221A4
    dword unk_221A8;                    // +0x221A8
    char  m_filename[MAX_PATH];         // +0x221AC .. +0x222AF
    dword *m_offsets;                   // +0x222B0
    dword *m_keys;                      // +0x222B4
    dword unk_222B8;                    // +0x222B8
    int   m_lastFieldIndex;             // +0x222BC
};

// ---------------------------------------------------------------------------
// World data tables (0x33884 bytes).
// ---------------------------------------------------------------------------
struct STATUS_SHIP
{
    int   m_class;              // +0x000
    char  m_type[0x40];         // +0x004
    int   m_capacity;           // +0x044
    int   m_maxcrew;            // +0x048
    int   m_mincrew;            // +0x04C
    int   m_length;             // +0x050
    float m_speedrate;          // +0x054
    float m_turnrate;           // +0x058
    int   m_hitpoint;           // +0x05C
    int   m_draft[2];           // +0x060
    int   m_damagemin;          // +0x068
    int   m_cannonforward;      // +0x06C
    int   m_cannonback[3];      // +0x070
    int   m_deckcannons[3];     // +0x07C
    int   m_cannons;            // +0x088
    int   m_cannonstotal;       // +0x08C
    int   m_buyprice;           // +0x090
    int   m_sellprice;          // +0x094
    char  m_filename[0x40];     // +0x098
    int   m_nameId;             // +0x0D8
    int   m_weaponType;         // +0x0DC
};

struct STATUS_CANNON
{
    char  m_name[0x40];         // +0x000
    int   m_firerange;          // +0x040
    float m_damage;             // +0x044
    int   m_reloadtime;         // +0x048
    int   m_weight;             // +0x04C
    int   m_price;              // +0x050
    int   m_54;                 // +0x054
    int   m_params[5];          // +0x058 .. +0x06B
    char  m_filename[0x40];     // +0x06C .. +0x0AB
};

struct STATUS_NATION
{
    char  m_name[0x40];         // +0x000
    char  m_filename[0x40];     // +0x040
    char  m_text[0x40];         // +0x080
    char  m_music[0x4C];        // +0x0C0 .. +0x10B
};

struct STATUS_ISLAND
{
    char  m_class[0x40];        // +0x000
    char  m_name[0x40];         // +0x040
    char  m_town[0x40];         // +0x080
    char  m_tradeName[0x40];    // +0x0C0
    int   m_nation;             // +0x100
    int   m_mapCell;            // +0x104
    int   m_type[3];            // +0x108
    int   m_114;                // +0x114
    int   m_118;                // +0x118
};

struct STATUS_OFFICER
{
    char  m_name[0x40];         // +0x000
    int   m_class;              // +0x040
    int   m_shipclass;          // +0x044
    int   m_gradation;          // +0x048
    int   m_min;                // +0x04C
    int   m_max;                // +0x050
    char  m_text[0x40];         // +0x054
    char  m_noExitsText[0x40];  // +0x094
    char  m_filename[0x40];     // +0x0D4
    int   m_salary;             // +0x114
};

struct STATUS_ITEM
{
    char  m_name[0x40];         // +0x000
    dword m_40;                 // +0x040
    char  m_filename[0x40];     // +0x044
    char  m_description[0x40];  // +0x084
};

struct STATUS_SKILL
{
    char  m_name[0x40];         // +0x000
    int   m_upgradePerPoint;    // +0x040
    char  m_filename[0x40];     // +0x044
    int   m_minValue;           // +0x084
    int   m_maxValue;           // +0x088
    char  m_text[0x40];         // +0x08C
};

class STATUS_DATA
{
public:
    STATUS_DATA();
    ~STATUS_DATA();

    int  LoadShips();
    int  LoadCannons();
    int  LoadNations();
    int  LoadOfficers();
    int  LoadItems();
    int  LoadSkills();
    int  LoadIslands();
    void CheckAll();
    const char * GetField(int index, const char * name);
    int  FindSkill(const char * name);
    int  FindIsland(const char * name);

    STATUS_IDF m_idf;                   // +0x0000 .. +0x222BF
    STATUS_SHIP m_ships[64];            // +0x222C0 .. +0x25ABF
    int   m_shipCount;                  // +0x25AC0
    int   m_maxShipClass;               // +0x25AC4
    byte  unk_25AC8[0x5C];              // +0x25AC8 .. +0x25B23
    dword m_25B24;                      // +0x25B24
    STATUS_CANNON m_cannons[32];        // +0x25B28 .. +0x270A7
    int   m_cannonCount;                // +0x270A8
    STATUS_NATION m_nations[5];         // +0x270AC .. +0x275E7
    int   m_nationCount;                // +0x275E8
    STATUS_ISLAND m_islands[48];        // +0x275EC .. +0x2AB2B
    int   m_islandCount;                // +0x2AB2C
    dword unk_2AB30;                    // +0x2AB30
    dword unk_2AB34;                    // +0x2AB34
    STATUS_OFFICER m_officers[16];      // +0x2AB38 .. +0x2BCB7
    int   m_officerCount;               // +0x2BCB8
    STATUS_ITEM m_items[128];           // +0x2BCBC .. +0x31EBB
    int   m_itemCount;                  // +0x31EBC
    STATUS_SKILL m_skills[32];          // +0x31EC0 .. +0x3383F
    int   m_skillCount;                 // +0x33840
    char  m_scratch[0x40];              // +0x33844 .. +0x33883
};

// ---------------------------------------------------------------------------
// Localized INI path helper (0x700 bytes) and font manager (0x9FD6C bytes).
// ---------------------------------------------------------------------------
class STATUS_PATH
{
public:
    STATUS_PATH(const char * file, const char * dir, const char * lang);
    ~STATUS_PATH();

    const char * ResolveIni(char * source);
    const char * ResolveAt(const char * app, char * source);
    const char * ResolveHashString(char * buffer, const char * text);
    char * GetString(const char * app, const char * key);
    const char * GetValue(const char * app, const char * key, char * out);
    const char * GetText(const char * app, const char * key, char * out);
    void ExpandText(char * text);
    void GetRectScaled(const char * app, const char * key, int * out, float sx, float sy);
    void GetRect(const char * app, const char * key, int * out);
    void GetRectEx(const char * app, const char * key, int * out, float sx, float sy);
    void GetRectWithText(const char * app, const char * key, int * out, char * extra);
    int GetPair(const char * app, const char * key, int * out);
    void GetPairScaled(const char * app, const char * key, int * out, float scale);

    char m_dir[0x100];      // +0x000
    char m_key[0x400];      // +0x100
    char m_ini[0x100];      // +0x500
    char m_language[0x100]; // +0x600
};

struct STATUS_GLYPH
{
    int unk_00;             // +0x000
    int cx;                 // +0x004
    int unk_08;             // +0x008
};

struct STATUS_FONT_ENTRY
{
    int   height;                   // +0x000
    char  faceName[0x100];          // +0x004
    int   bold;                     // +0x104
    HFONT font;                     // +0x108
    STATUS_GLYPH glyphs[256];       // +0x10C .. +0xD0B
};

struct STATUS_SIZE
{
    int width;              // +0x00
    int height;             // +0x04
};

class STATUS_FONT
{
public:
    STATUS_FONT(STATUS_API * api, STATUS_API2D * api2d);
    ~STATUS_FONT();

    int FitFont(char * faceName, int size);
    int GetFont(char * faceName, int size);
    void Measure(const char * str, int size, int a4, const char * sample,
                 int * outHalf, int * outHeight);
    int GetFontId(const char * faceName, int size);
    void MeasureFont(int fontId, const char * str, int * outWidth,
                     int * outHeight);
    void BlendSurfaces(int a2, int a3);
    void ClipBlit(dword surface, RECT * a3, RECT * a4);

    STATUS_API *m_api;              // +0x000
    STATUS_API2D *m_api2d;          // +0x004
    dword m_surface;                // +0x008
    HDC   m_hdc;                    // +0x00C
    dword unk_10;                   // +0x010
    float m_scale;                  // +0x014
    int   m_18;                     // +0x018
    int   m_1C;                     // +0x01C
    int   m_20;                     // +0x020
    int   m_avgR;                   // +0x024
    int   m_avgG;                   // +0x028
    int   m_avgB;                   // +0x02C
    int   m_hasAvg;                 // +0x030
    STATUS_PATH *m_path;            // +0x034
    STATUS_FONT_ENTRY m_fonts[196]; // +0x038 .. +0x9FD67
    int   m_fontCount;              // +0x9FD68
};

// ---------------------------------------------------------------------------
// UI control classes.
// ---------------------------------------------------------------------------
struct STATUS_LINE
{
    const char *  start;    // +0x00
    int           count;    // +0x04
    int           width;    // +0x08
};

typedef void (__fastcall *STATUS_NOTIFY)(void * widget, dword user);

class CControl
{
public:
    CControl();
    ~CControl();
    virtual void SetTitle(const char * text);                // slot 0
    virtual void Update() {}                                 // slot 1
    virtual dword ProcessMessage(int * point, dword event,
                                 dword x, dword y);          // slot 2
    virtual dword PointInRect(int * point, int * rect);      // slot 3
    virtual void SetEnabled(dword enabled);                  // slot 4
    virtual void OnNotify() {}                               // slot 5
    virtual dword SetWidth(dword width);                     // slot 6
    virtual dword OffsetRect(int dx, int dy);                // slot 7

    STATUS_API2D *m_api2d_04;    // +0x004
    int   m_type;                // +0x008
    RECT  m_rect;                // +0x00C
    int   m_1C;                  // +0x01C
    int   m_20;                  // +0x020
    int   m_24;                  // +0x024
    int   m_28;                  // +0x028
    dword m_color;               // +0x02C
    dword m_unk30;               // +0x030
    dword m_btnColors[4];        // +0x034 .. +0x043
    dword m_44;                  // +0x044
    dword m_48;                  // +0x048
    int   m_enabled;             // +0x04C
    int   m_50;                  // +0x050
    int   m_btnSurfaces[4];      // +0x054 .. +0x063
    dword m_64;                  // +0x064
    dword m_68;                  // +0x068
    dword m_6C;                  // +0x06C
    int   m_70;                  // +0x070
    STATUS_FONT *m_font;         // +0x074
    int   m_fontSize;            // +0x078
    char  m_fontName[0x80];      // +0x07C .. +0x0FB
    char  m_title[0x80];         // +0x0FC .. +0x17B
};

class CButton : public CControl
{
public:
    CButton(STATUS_API2D * api2d);

    int  Setup(dword id, RECT * rect, dword a4, dword a5, dword callback, dword user);
    int  SetState(int a2);
    virtual void Update();                                    // slot 1
    virtual dword ProcessMessage(int * point, dword event,
                                 dword x, dword y);          // slot 2
    virtual dword PointInRect(int * point, int * rect);      // slot 3
    virtual void SetEnabled(dword enabled);                  // slot 4

    dword m_17C;                // +0x17C
    STATUS_NOTIFY m_180;        // +0x180 callback
    dword m_184;                // +0x184 mouse x offset
    dword m_188;                // +0x188 mouse y offset
    dword m_18C;                // +0x18C pressed flag
    dword m_190;                // +0x190 timer
    dword m_194;                // +0x194 clicked flag
};

class CEdit : public CControl
{
public:
    CEdit();

    int Setup(dword a2, RECT * rect, const char * fontName, int fontSize,
              dword surface, void * callback, void * user);
    int Layout(int mode, const char * text, int maxHeight);
    void SetText(const char * text);
    virtual void Update();                                    // slot 1
    virtual dword ProcessMessage(int * point, dword event,
                                 dword x, dword y);          // slot 2
    virtual void SetEnabled(dword enabled);                  // slot 4
    virtual void OnNotify();                                 // slot 5

    int InputChar(unsigned int ch);
    void HandleKey(int key);
    int SetLineHeight(int a2);
    int SetMaxLen(int a2);
    int SetIntText(int a2);
    int SetScrollOffset(int a2);

    dword m_17C;                // +0x17C
    STATUS_LINE m_lines[512];   // +0x180 .. +0x197F
    int   m_lineCount;          // +0x1980
    int   m_cursor;             // +0x1984
    int   m_topLine;            // +0x1988
    int   m_visibleLines;       // +0x198C
    int   m_blinkState;         // +0x1990
    int   m_activeLine;         // +0x1994
    int   m_lineOffset;         // +0x1998
    char  m_text[0x1000];       // +0x199C .. +0x299B
    char  m_maskedText[0x1000]; // +0x299C .. +0x399B
    int   m_clearFlag;          // +0x399C
    int   m_maxLen;             // +0x39A0
    int   m_mode;               // +0x39A4
    int   m_clickLine;          // +0x39A8
    int   m_lineHeight;         // +0x39AC
    int   m_maxHeight;          // +0x39B0
    int   m_scrollOffset;       // +0x39B4
    int   m_measuredHeight;     // +0x39B8
    int   pad_39BC;             // +0x39BC
    int   m_redraw;             // +0x39C0
    dword m_surface;            // +0x39C4
    int   pad_39C8;             // +0x39C8
    int   m_relayout;           // +0x39CC
    STATUS_NOTIFY m_callback;   // +0x39D0
};

class CCustomControl : public CControl
{
public:
    CCustomControl();
    ~CCustomControl();
    int Setup(dword a2, RECT * rect, dword a4, dword a5, dword a6);
    void UpdateThumb();
    void SetPageSize(int pageSize);
    void SetPos(int pos);
    void SetRange(int pos, int minPos, int maxPos);
    virtual void Update();
    virtual dword ProcessMessage(int * point, dword event,
                                 dword x, dword y);
    virtual void SetEnabled(dword enabled);

    byte  pad_17C[8];           // +0x17C .. +0x183
    int   m_pos;                // +0x184
    int   m_min;                // +0x188
    int   m_max;                // +0x18C
    int   m_thumbSize;          // +0x190
    int   m_thumbPos;           // +0x194
    int   m_pageSize;           // +0x198
    int   unk_19C;              // +0x19C
    int   unk_1A0;              // +0x1A0
    int   unk_1A4;              // +0x1A4
    int   m_flag1A8;            // +0x1A8
    int   unk_1AC;              // +0x1AC
    int   unk_1B0;              // +0x1B0
    int   m_orientation;        // +0x1B4
    int   m_dirty;              // +0x1B8
};

// ---------------------------------------------------------------------------
// Per-panel UI wrapper (0x838 bytes): API2D factory and widget list.
// ---------------------------------------------------------------------------
class STATUS_UI_WRAPPER
{
public:
    STATUS_UI_WRAPPER(STATUS_API * api, dword cookie);
    ~STATUS_UI_WRAPPER();

    void SetCallback(dword a, dword b);
    void ReleaseWidgets();
    CButton *CreateButton(dword id, RECT * rect, int a4, int a5,
                          dword callback, dword user);
    CEdit *CreateEdit(dword a2, RECT * rect, STATUS_FONT * font,
                      const char * fontName, int fontSize, dword surface,
                      int callback, int user);
    CCustomControl *CreateCustomControl(dword a2, RECT * rect,
                                        int a4, int a5, int a6);
    int RemoveWidget(CControl * widget);
    dword UpdateAll();
    dword SetModal(dword modal);
    dword ProcessMessage(POINT * pt, dword msg, dword wParam, dword lParam);

    STATUS_API *m_api;              // +0x000
    dword unk_004;                  // +0x004
    dword m_paused;                 // +0x008
    byte  pad_00C[0x10];            // +0x00C .. +0x01B
    CControl *m_widgets[512];       // +0x01C .. +0x81B
    int   m_widgetCount;            // +0x81C
    int   m_hover;                  // +0x820
    int   m_mouseX;                 // +0x824
    int   m_mouseY;                 // +0x828
    int   m_pressed;                // +0x82C
    int   m_modal;                  // +0x830
    dword m_user;                   // +0x834
};

// ---------------------------------------------------------------------------
// Game player object reached through dispatch event 0xBC5 (0x10025EF4).
// Layout matches the shared player record (offsets used by STATUS only).
// ---------------------------------------------------------------------------
struct STATUS_DATE
{
    byte  unk_00[0x38];             // +0x00 .. +0x37
    dword m_minute;                 // +0x38
    dword m_hour;                   // +0x3C
    dword m_day;                    // +0x40
    dword m_month;                  // +0x44
    dword m_year;                   // +0x48
    dword unk_4C;                   // +0x4C
    dword unk_50;                   // +0x50
    dword unk_54;                   // +0x54
    dword unk_58;                   // +0x58
};

struct STATUS_TAVERN_INFO
{
    char  m_name[0x44];         // +0x000 .. +0x043
    int   m_crewAvailable;      // +0x044
    byte  unk_048[0x200];       // +0x048 .. +0x247
    int   m_year;               // +0x248
    int   m_month;              // +0x24C
    int   m_day;                // +0x250
    byte  unk_254[0xC0];        // +0x254 .. +0x313
};

struct STATUS_TAVERN_LIST
{
    int   m_count;              // +0x000
    STATUS_TAVERN_INFO m_entries[1]; // +0x004
};

struct STATUS_PLAYER
{
    byte   unk_000[0x84];       // +0x000 .. +0x083
    int    m_time;              // +0x084
    int    m_flag;              // +0x088
    dword  unk_08C;             // +0x08C
    dword *m_pFlags;            // +0x090
    int    m_stateFlags;        // +0x094
    dword  unk_098;             // +0x098
    STATUS_TAVERN_LIST *m_tavernList; // +0x09C
    dword  unk_0A0[3];          // +0x0A0 .. +0x0AB
    dword  m_state;             // +0x0AC
    STATUS_DATE m_date;         // +0x0B0 .. +0x10B
    byte   unk_10C[0x1C];       // +0x10C .. +0x127
    STATUS_PLAYER *m_parent;    // +0x128
    STATUS_PLAYER *m_children[8]; // +0x12C .. +0x14B
    int    unk_14C[0x0B];       // +0x14C .. +0x177
    char   m_title[0x20];       // +0x178 .. +0x197
    char   m_name[0x20];        // +0x198 .. +0x1B7
    int    m_1B8;               // +0x1B8
    int    m_nodeHandle;        // +0x1BC
    int    m_1C0;               // +0x1C0
    int    m_isPlayer;          // +0x1C4
    int    m_shipIndex;         // +0x1C8
    int    m_monthCount;        // +0x1CC
    int    m_timeAccum;         // +0x1D0
    int    m_items[128];        // +0x1D4 .. +0x3D3
    int    m_3D4;               // +0x3D4
    int    m_3D8;               // +0x3D8
    int    m_3DC;               // +0x3DC
    int    m_reputation;        // +0x3E0
    int    m_3E4;               // +0x3E4
    char   m_profileModel[0x20]; // +0x3E8 .. +0x407
    char   m_profileShipName[0x20]; // +0x408 .. +0x427
    char   m_dialog[0x40];      // +0x428 .. +0x467
    char   m_locationName[0x40]; // +0x468 .. +0x4A7
    int    m_locationType;      // +0x4A8
    int    m_locationExtra;     // +0x4AC
    int    unk_4B0[9];          // +0x4B0 .. +0x4D3
    byte   unk_4D4[0x24];       // +0x4D4 .. +0x4F7
    char   m_model[0x20];       // +0x4F8 .. +0x517
    int    m_hullMax;           // +0x518
    int    m_hullCur;           // +0x51C
    float  m_hullRatio;         // +0x520
    int    m_crewMax;           // +0x524
    int    unk_528;             // +0x528
    int    m_crewCur;           // +0x52C
    float  m_crewRatio;         // +0x530
    char   m_shipName[0x20];    // +0x534 .. +0x553
    int    m_554;               // +0x554
    byte   unk_558[8];          // +0x558 .. +0x55F
    int    m_goods[128];        // +0x560 .. +0x75F
    byte   unk_760[0x60];       // +0x760 .. +0x7BF
    int    m_field_7C0;         // +0x7C0
    byte   unk_7C4[0x28];       // +0x7C4 .. +0x7EB
    byte   unk_7EC[0x50];       // +0x7EC .. +0x83B
    int    m_stats[9];          // +0x83C .. +0x85F
    int    m_level;             // +0x860
    int    m_blockFlags;        // +0x864
    int    unk_868[117];        // +0x868 .. +0xA3B
    int    m_slot;              // +0xA3C
    STATUS_PLAYER *m_slots[6];  // +0xA40 .. +0xA57
    char * m_goodsNames;        // +0xA58
    char * m_itemNames;         // +0xA5C

    int AdvanceTime(int delta);
    int FireSlot(STATUS_PLAYER * officer);
    int GetStat(int index);
};

// UI item descriptor (0x1D0 bytes), shared by buttons/text/create helpers.
struct STATUS_ITEM_DESC
{
    char  m_text[0x80];         // +0x000
    char  m_altText[0x80];      // +0x080
    char  m_fontName[0x80];     // +0x100
    int   m_dx;                 // +0x180
    int   m_dy;                 // +0x184
    int   unk_188;              // +0x188
    int   unk_18C;              // +0x18C
    int   m_type;               // +0x190
    int   m_surfaces[4];        // +0x194 .. +0x1A3
    int   unk_1A4[10];          // +0x1A4 .. +0x1CB
    CControl *m_control;        // +0x1CC
};

// Label descriptor (0x174 bytes).
struct STATUS_LABEL_DESC
{
    char  m_text[0x100];        // +0x000
    RECT  m_rect;               // +0x100
    int   m_x;                  // +0x110
    int   m_y;                  // +0x114
    char  m_fontName[0x40];     // +0x118
    int   m_fontSize;           // +0x158
    int   m_flags;              // +0x15C
    int   unk_160;              // +0x160
    int   unk_164;              // +0x164
    int   unk_168;              // +0x168
    int   unk_16C;              // +0x16C
    dword m_color;              // +0x170
};

// UI manager object at 0x100242C8.
class STATUS_UI_MANAGER
{
public:
    STATUS_UI_MANAGER();
    ~STATUS_UI_MANAGER();
    void Add(UI_PANEL * panel);
    void Remove(UI_PANEL * panel);
    dword Realize();
    dword Execute(dword delta);
    dword Broadcast(dword msg);
    void BringToFront(int index);
    dword Dispatch(dword iMsg, dword wParam, dword lParam);

    UI_PANEL *m_widgets[16];    // +0x00 .. +0x3F
    int   m_modal;              // +0x40
    int   m_count;              // +0x44
    int   m_hover;              // +0x48
    int   m_prevHover;          // +0x4C
};

// ---------------------------------------------------------------------------
// Common base of the five status panels (10-slot vtable).
// ---------------------------------------------------------------------------
class UI_PANEL
{
public:
    virtual dword Init() = 0;                               // slot 0
    virtual dword Start() = 0;                              // slot 1
    virtual dword Stop();                                   // slot 2
    virtual dword Ready();                                  // slot 3
    virtual dword Realize() = 0;                            // slot 4
    virtual dword Execute(dword delta) = 0;                 // slot 5
    virtual dword ProcessMessage(LPBYTE pMData);            // slot 7
    virtual dword ProcessMessage(dword iMsg, dword wParam,
                                 dword lParam) = 0;         // slot 6
    virtual void v8(dword) {}                               // slot 8
    virtual void v9() {}                                    // slot 9

    int   m_surface4;           // +0x04
    int   m_surface8;           // +0x08
    int   unk_0C;               // +0x0C
    int   m_initialized;        // +0x10
    int   m_flag14;             // +0x14
    int   unk_18;               // +0x18
    int   unk_1C;               // +0x1C
    int   unk_20;               // +0x20
    int   unk_24;               // +0x24
    int   unk_28;               // +0x28
    int   unk_2C;               // +0x2C
    int   unk_30;               // +0x30
    int   unk_34;               // +0x34
    int   unk_38;               // +0x38
    int   unk_3C;               // +0x3C
    int   unk_40;               // +0x40
    RECT  m_screenRect;         // +0x44 .. +0x53
    int   unk_54;               // +0x54
    int   unk_58;               // +0x58
    int   unk_5C;               // +0x5C
};

// ---------------------------------------------------------------------------
// The CLogBook panel (0x19EB0 bytes), vtable 0x1001d2f8.
// ---------------------------------------------------------------------------
class CLogBook : public UI_PANEL
{
public:
    CLogBook();
    ~CLogBook();

    virtual dword Init();
    virtual dword Start();
    virtual dword Realize();
    virtual dword Execute(dword delta);
    virtual dword ProcessMessage(dword iMsg, dword wParam, dword lParam);

    dword SetCurrentQuest(long q);
    char *LoadQuestText(const char * name);
    void  ListPages(char * text);
    dword NewPage(long delta);
    static dword __fastcall ButtonCallback(CButton * b, CLogBook * self);
    static dword __fastcall EditHelpCallback(CEdit * e, CLogBook * self);

    char  m_textNeutral[0x100];     // +0x060 .. +0x15F
    char  m_textKeyName[0x100];     // +0x160 .. +0x25F
    char  m_textHostile[0x100];     // +0x260 .. +0x35F
    char  m_textAccepted[0x100];    // +0x360 .. +0x45F
    char  m_textNotAccepted[0x100]; // +0x460 .. +0x55F
    STATUS_LABEL_DESC m_labels[4];  // +0x560 .. +0x0B2F
    STATUS_ITEM_DESC m_buttons[16]; // +0x0B30 .. +0x282F
    STATUS_ITEM_DESC m_titles[64];  // +0x2830 .. +0x9C2F
    byte  pad_9C30[0x1D0];          // +0x9C30 .. +0x9DFF
    char *m_questText;              // +0x9E00
    RECT  m_nationRects[5];         // +0x9E04 .. +0x9E53
    byte  pad_9E54[0x40];           // +0x9E54 .. +0x9E93
    CEdit *m_editPage1;             // +0x9E94
    CEdit *m_editPage2;             // +0x9E98
    char *m_lines[16384];           // +0x9E9C .. +0x19E9B
    int   m_lineCount;              // +0x19EA0
    int   m_firstLine;              // +0x19EA4
    int   m_currentQuest;           // +0x19EA8
    STATUS_UI_WRAPPER *m_wrapper;   // +0x19EAC
};

// ---------------------------------------------------------------------------
// The STATUS entity (0x88 bytes), vtable 0x1001d45c.
// ---------------------------------------------------------------------------
class STATUS : public Entity
{
public:
    virtual ~STATUS();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    dword m_id;                 // +0x04
    dword m_08;                 // +0x08
    dword m_flags;              // +0x0C
    int   m_service;            // +0x10
    byte  pad_014[0x70];        // +0x14 .. +0x83
    int   m_84;                 // +0x84
};

// ---------------------------------------------------------------------------
// Module global state and helpers.
// ---------------------------------------------------------------------------
BOOL __fastcall IsEditCharAllowed(unsigned char ch);
extern STATUS_API *g_api;            // 0x10025EC0
extern VAPI_DISPATCH_OBJECT *g_dispatch; // 0x10025EC4
extern STATUS_API2D *g_api2d;        // 0x10025EC8
extern LOG *g_log;                   // 0x10025638
extern STATUS_FONT *ArgList;         // 0x10025EDC
extern STATUS_PATH *lpFileName;      // 0x10025EBC
extern STATUS_DATA *g_data;          // 0x1002451C
extern STATUS_PLAYER *g_player;      // 0x10025EF4
extern STATUS_UI_MANAGER g_ui;       // 0x100242C8
extern STATUS_API2D *g_api2dGlobal;  // 0x100486C4
extern dword g_surfaces[0x400];      // 0x10045FB8
extern int g_surfaceCount;           // 0x10046FB8
extern char g_cacheNames[0x400][0x80]; // 0x10025FB8
extern dword g_field234F0;           // 0x100234F0
extern dword g_surfaceDefault;       // 0x10023460
extern int g_defaultValueB;          // 0x10023464
extern int g_defaultValueC;          // 0x10023468
extern float g_scaleX;               // 0x1002346C
extern float g_scaleY;               // 0x10023470
extern dword g_currentSurface;       // 0x10023474
extern char ReturnedString[0x1000];  // 0x10024528

extern CLogBook *g_logBook;          // 0x10025EF0
extern CSChest *g_chest;             // 0x10025EEC
extern CSGoods *g_goods;             // 0x10025EE4
extern CSShip *g_ship;               // 0x10025EE8
extern CSStuff *g_stuff;             // 0x10025EE0

extern RECT g_screenRect;            // 0x100242B0
extern int g_textureTrans;           // 0x100242C0
extern int g_textureWhite;           // 0x10024318
extern STATUS_GAME_INFO *g_localeInfo; // 0x10025C14
extern char g_languageName[0x100];   // 0x10025C68
extern byte g_field25D68[0x154];     // 0x10025D68 .. 0x10025EBB

extern float g_scaleXBase;           // 0x10025A48
extern float g_scaleYBase;           // 0x10025A90
extern float g_fontScale;            // 0x10025A4C
extern int *g_field2563C;            // 0x1002563C
extern int *g_field25644;            // 0x10025644
extern int g_field25658[64];         // 0x10025658
extern int g_field25BD4;             // 0x10025BD4
extern int g_field25BD8;             // 0x10025BD8
extern int g_field25BDC;             // 0x10025BDC
extern int g_field25BE0;             // 0x10025BE0
extern int g_field25BEC;             // 0x10025BEC
extern char g_field24080[4];          // 0x10024080
extern char g_field24084[4];          // 0x10024084
extern int *g_field24088;            // 0x10024088
extern STATUS_TAVERN_INFO *g_stuff_tavern; // 0x10025ED0
extern STATUS_PLAYER *g_party[8];     // 0x1002408C
extern STATUS_PLAYER *g_field25EF8;  // 0x10025EF8
extern int g_field25EFC;             // 0x10025EFC
extern int g_field25528;             // 0x10025528
extern int g_field24520;             // 0x10024520
extern int g_field21934;             // 0x10021934
extern UI_PANEL *g_screens[5];       // 0x10025C18 .. 0x10025C2B
extern int g_currentScreen;          // 0x10021930
extern int g_prevScreen;             // 0x10025640
extern int g_screenChanged;          // 0x10025ECC
extern int g_screenFlag;             // 0x10025ED8
extern char g_field25F00[8];         // 0x10025F00
extern int g_field25F10;             // 0x10025F10
extern int g_field25F14;
extern char g_field25F28[4];
extern char g_field25F2C[4];
extern char g_field25F30[4];
extern char g_field25F34[4];
extern char g_field25F38[4];
extern char g_field25F3C[4];
extern char g_field25F40[4];
extern char g_field25F44[4];
extern char g_field25F48[4];
extern char g_field25F4C[4];
extern VAPI_DISPATCH_OBJECT *g_dispatchUi; // 0x10025F50
extern STATUS_API *g_uiApi;           // 0x10025F54
extern STATUS_API2D *g_uiApi2d;      // 0x10025F58
extern STATUS_SOUND_API *g_sound;    // 0x10025F5C

// Read-only module constants (reference .rdata).
extern float g_flt20;                // 0x1001d320
extern float g_flt0;                 // 0x1001d324
extern float g_flt192;               // 0x1001d328
extern float g_flt001666;            // 0x1001d480
extern float g_flt00125;             // 0x1001d484
extern float g_flt01;                // 0x1001d488
extern float g_flt10;                // 0x1001d48c
extern float g_flt05;                // 0x1001d490
extern double g_dbl12;               // 0x1001d498
extern float g_flt005;               // 0x1001d4a0
extern float g_flt000833;            // 0x1001d7c0
extern float g_flt003125;            // 0x1001dc5c
extern float g_flt100;               // 0x1001dc60
extern float g_flt30;                // 0x1001dc64
extern float g_flt40;                // 0x1001df68
extern float g_flt600;               // 0x1001df6c
extern float g_flt03;                // 0x1001df70
extern float g_flt800;               // 0x1001df74

// Blend state (0x10025F6C..0x10025FB0) and texture prefixes.
extern char g_stateSuffixes[4][20];  // 0x100218e0
extern char g_defaultStrings[12];    // 0x10025F60
extern char g_emptyLanguage[8];      // 0x10025FB0
extern char g_texturePrefixA[4];     // 0x100486C8
extern char g_texturePrefixB[4];     // 0x100486CC
extern dword g_blendSrcPitch;        // 0x10025F70
extern dword g_blendDstPitch;        // 0x10025F78
extern dword g_blendColorKey;        // 0x10025F74
extern dword g_blendAvg;             // 0x10025FAC
extern byte  g_blendShift;           // 0x10025FA4
extern int   g_blendWidth;           // 0x10025F7C
extern int   g_blendHeight;          // 0x10025F9C
extern dword g_blendRow;             // 0x10025FA8
extern dword g_blendCol;             // 0x10025FA0
extern dword g_blendPixA;            // 0x10025F6C
extern dword g_blendPixB;            // 0x10025F94

// Screen creation helper prototypes.
char * __fastcall STATUS_CutToken(const char * src, char * dst, const char * delims);
int __fastcall STATUS_GetIniRect(const char * app, const char * key, int a3,
                                 int dx, int dy, int surface, RECT * out);
void __fastcall STATUS_ParseRect(const char * value, RECT * rect, int * outX, int * outY);
int __fastcall STATUS_CreateText(const char * app, const char * key, int surface,
                                 STATUS_ITEM_DESC * desc);
CEdit * __fastcall STATUS_CreateEdit(const char * app, const char * key,
                                     int surface, int a4, int callback,
                                     void * thisArg, STATUS_UI_WRAPPER * wrapper);
int __fastcall STATUS_CreateLabel(const char * app, const char * key, int surface,
                                  STATUS_LABEL_DESC * desc, int a5, int a6,
                                  int a7, int a8);
int __fastcall STATUS_CreateButton(const char * app, const char * key,
                                   int surface, int id, int a5, int a6,
                                   int callback, void * thisArg,
                                   STATUS_ITEM_DESC * desc,
                                   STATUS_UI_WRAPPER * wrapper);
void __fastcall STATUS_DrawFrame(const char * app, const char * key, int surface);
void __fastcall STATUS_SwitchScreen(int screen);
int  __fastcall STATUS_FileExists(const char * name);
void __cdecl STATUS_SetSeed(dword seed);
int  __cdecl STATUS_Rand(void);
void __fastcall STATUS_LoadGoods(void);
void __fastcall STATUS_LoadShipList(void);

// ---------------------------------------------------------------------------
// Module helpers.
// ---------------------------------------------------------------------------
const char * __fastcall FindMarker(const char * a1, const char * a2);
void __fastcall RegisterApi2D(STATUS_API2D * api2d);
void __fastcall SetCurrentSurface(dword surface);
void __stdcall SetRenderScale(float sx, float sy);
BOOL __fastcall GetCursorPoint(LPPOINT pt);
void __fastcall AddToSurfaceCache(dword handle);
void __fastcall ReleaseSurfaces();
dword __fastcall CreateSurface(RECT * rect);
void __fastcall ClipRects(RECT * a1, RECT * a2, RECT * a3);
int __fastcall BlitSurface(int a1, int a2, RECT * a3, int a4, int dy, int flag);
int __fastcall BlitRect(int a1, int a2, RECT * a3, dword a4, dword a5, dword a6);
dword __cdecl SetTimeValue(dword value);
int __fastcall LoadCachedImage(const char * name, const char * prefix);
void __fastcall ClipScreenRects(RECT * src, RECT * dst);
int __fastcall BlitImage(dword surface, int image, RECT * rect, int dx, int dy, int flag);
int __fastcall LoadImageTextureRaw(const char * name, dword a2, RECT * a3);
int __fastcall CreateManagedImage(dword a1, dword a2, dword a3);
int __fastcall CreateManagedImageB(dword a1, dword a2);
int __fastcall CreateManagedImageC(dword a1, dword a2, dword a3);
int __fastcall LoadTextureName(const char * name, const char * prefix);
int __fastcall BlitImageAuto(int surface, int image, int dx, int dy, int flag);
int __fastcall BlitImageRect(int surface, int image, RECT * dst, int flag);
int __fastcall BlitImageRects(int surface, int image, RECT * src, RECT * dst, int flag);
int __fastcall DrawImageRect(int image, int dx, int dy, int flag);
void __fastcall DrawImageRaw(int surface, int image, RECT * src, RECT * dst, int flag);

long __cdecl STATUS_DrawText(STATUS_FONT * font, char * face, int size, int surface,
                             int x, int y, char flags, char flags2, COLORREF color,
                             char * fmt, ...);

#endif
