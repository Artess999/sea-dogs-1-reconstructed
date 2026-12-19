#ifndef _INTRODUCTION_H_
#define _INTRODUCTION_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"

class INTRO_API2D;
#include "data_externs.h"

// ---------------------------------------------------------------------------
// Engine interface dispatch tables.  Slot N lives at vtable offset N*4.
// ---------------------------------------------------------------------------
class INTRO_API
{
public:
    virtual ~INTRO_API();                                        // +0x00
    virtual void v01();                                          // +0x04
    virtual void v02();                                          // +0x08
    virtual void v03();                                          // +0x0C
    virtual void v04();                                          // +0x10
    virtual void v05();                                          // +0x14
    virtual void v06();                                          // +0x18
    virtual void v07();                                          // +0x1C
    virtual void v08();                                          // +0x20
    virtual void v09();                                          // +0x24
    virtual void v10();                                          // +0x28
    virtual void v11();                                          // +0x2C
    virtual void v12();                                          // +0x30
    virtual void v13();                                          // +0x34
    virtual void v14();                                          // +0x38
    virtual void v15();                                          // +0x3C
    virtual void v16();                                          // +0x40
    virtual void v17();                                          // +0x44
    virtual void v18();                                          // +0x48
    virtual void v19();                                          // +0x4C
    virtual void v20();                                          // +0x50
    virtual void v21();                                          // +0x54
    virtual void v22();                                          // +0x58
    virtual void v23();                                          // +0x5C
    virtual void v24();                                          // +0x60
    virtual void v25();                                          // +0x64
    virtual void v26();                                          // +0x68
    virtual void v27();                                          // +0x6C
    virtual void v28();                                          // +0x70
    virtual void v29(void *out);                                 // +0x74
    virtual void v30();                                          // +0x78
    virtual void *v31();                                         // +0x7C
    virtual void v32();                                          // +0x80
    virtual void v33(float a, dword b);                          // +0x84
    virtual void v34();                                          // +0x88
    virtual void v35();                                          // +0x8C
    virtual void v36();                                          // +0x90
    virtual void v37();                                          // +0x94
    virtual void v38();                                          // +0x98
    virtual void v39();                                          // +0x9C
    virtual void v40();                                          // +0xA0
    virtual void v41();                                          // +0xA4
    virtual dword v42(char *name, dword a);                      // +0xA8
    virtual void v43();                                          // +0xAC
    virtual void v44();                                          // +0xB0
    virtual dword v45(dword cmd, dword a, dword b, dword c, ...); // +0xB4
    virtual dword v46(dword cmd, dword a, dword b, dword c, ...); // +0xB8
    virtual void v47();                                          // +0xBC
    virtual void v48();                                          // +0xC0
    virtual void v49();                                          // +0xC4
    virtual dword v50(dword kind);                               // +0xC8
    virtual void v51();                                          // +0xCC
    virtual void v52();                                          // +0xD0
    virtual void v53();                                          // +0xD4
    virtual void v54();                                          // +0xD8
    virtual void v55();                                          // +0xDC
    virtual void v56();                                          // +0xE0
    virtual void v57();                                          // +0xE4
    virtual void v58();                                          // +0xE8
    virtual void *v59(dword a);                                  // +0xEC
    virtual void *v60(dword a);                                  // +0xF0
    virtual void v61();                                          // +0xF4
    virtual void v62(dword a, dword b, dword c);                 // +0xF8
    virtual void v63();                                          // +0xFC
    virtual void v64();                                          // +0x100
    virtual void v65();                                          // +0x104
    virtual void v66();                                          // +0x108
    virtual void v67();                                          // +0x10C
    virtual void v68();                                          // +0x110
    virtual void v69();                                          // +0x114
    virtual void v70();                                          // +0x118
    virtual void v71(dword a, void *b);                          // +0x11C
    virtual void v72();                                          // +0x120
    virtual dword v73(dword a);                                  // +0x124
    virtual void v74();                                          // +0x128
    virtual void *v75(dword a);                                  // +0x12C
    virtual void v76();                                          // +0x130
    virtual void v77(dword a, dword b);                          // +0x134
};

class INTRO_API2D
{
public:
    virtual ~INTRO_API2D();                                      // +0x00
    virtual void v01();                                          // +0x04
    virtual dword v02(RECT *rect);                               // +0x08
    virtual int v03(const char *name);                           // +0x0C
    virtual void v04();                                          // +0x10
    virtual dword v05(dword a, dword b, dword c, RECT *r1, RECT *r2,
                      dword flag);                               // +0x14
    virtual void v06();                                          // +0x18
    virtual dword v07(dword surface, RECT *rect);                // +0x1C
    virtual dword v08(dword surface);                            // +0x20
    virtual void v09(dword surface, void *data);                 // +0x24
    virtual void v10();                                          // +0x28
    virtual void *v11(dword surface);                            // +0x2C
    virtual void v12(dword surface, HDC hdc);                    // +0x30
    virtual HDC v13(dword surface);                              // +0x34
    virtual dword v14();                                         // +0x38
};

class INTRO_RENDER_API
{
public:
    virtual ~INTRO_RENDER_API();                                 // +0x00
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual dword v06(const char *name);                         // +0x18
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12(void *face, dword texture);                 // +0x30
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27(dword a, dword b);                          // +0x6C
};

class INTRO_SOUND_API
{
public:
    virtual ~INTRO_SOUND_API();                                  // +0x00
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04(char *name, dword flag);                    // +0x10
};

// ---------------------------------------------------------------------------
// Binary IDF reader (identical to the TARGET/DIALOG_TERMINAL layout).
// ---------------------------------------------------------------------------
struct INTRO_IDF_FIELD
{
    dword unk_00;           // +0x00
    char  name[0x40];       // +0x04 .. +0x43
    char  value[0x40];      // +0x44 .. +0x83
};

struct INTRO_IDF_CACHE_ENTRY
{
    dword fieldCount;               // +0x00
    INTRO_IDF_FIELD fields[32];     // +0x04 .. +0x1083
};

class INTRO_IDF
{
public:
    INTRO_IDF();
    virtual ~INTRO_IDF();
    virtual BOOL Open(const char * filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    int FindRecord(const char * name);
    const char * FindField(int record, const char * fieldName);

    dword m_header0;                    // +0x0004
    int   m_recordCount;                // +0x0008
    dword m_header2;                    // +0x000C
    dword m_fieldCount;                 // +0x0010
    INTRO_IDF_FIELD m_fields[32];       // +0x0014 .. +0x1093
    dword m_cacheEnabled;               // +0x1094
    int   m_cacheCount;                 // +0x1098
    int   m_cacheNext;                  // +0x109C
    dword m_cacheIds[32];               // +0x10A0 .. +0x111F
    INTRO_IDF_CACHE_ENTRY m_cache[32];  // +0x1120 .. +0x2219F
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
// World data tables loaded from the resource IDF files.
// ---------------------------------------------------------------------------
struct INTRO_SHIP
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

struct INTRO_CANNON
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

struct INTRO_NATION
{
    char  m_name[0x40];         // +0x000
    char  m_filename[0x40];     // +0x040
    char  m_text[0x40];         // +0x080
    char  m_music[0x4C];        // +0x0C0 .. +0x10B
};

struct INTRO_ISLAND
{
    char  m_00[0x40];           // +0x000
    char  m_40[0x40];           // +0x040
    char  m_80[0x40];           // +0x080
    char  m_C0[0x40];           // +0x0C0
    int   m_nation;             // +0x100
    int   m_mapCell;            // +0x104
    int   m_type[3];            // +0x108 .. +0x113
    int   m_114;                // +0x114
    int   m_118;                // +0x118
};

struct INTRO_OFFICER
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

struct INTRO_ITEM
{
    char  m_name[0x40];         // +0x000
    dword m_40;                 // +0x040
    char  m_filename[0x40];     // +0x044
    char  m_description[0x40];  // +0x084
};

struct INTRO_SKILL
{
    char  m_name[0x40];         // +0x000
    int   m_upgradePerPoint;    // +0x040
    char  m_filename[0x40];     // +0x044
    int   m_minValue;           // +0x084
    int   m_maxValue;           // +0x088
    char  m_text[0x40];         // +0x08C
};

class INTRO_DATA
{
public:
    INTRO_DATA();
    ~INTRO_DATA();

    int  LoadShips();
    int  LoadCannons();
    int  LoadNations();
    int  LoadOfficers();
    int  LoadItems();
    int  LoadSkills();
    int  LoadIslands();
    void CheckAll();
    const char * GetField(int index, const char *name)
    {
        strcpy(m_scratch, a0);
        const char * value = m_idf.FindField(index, name);
        if (!value)
            return m_scratch;
        return value;
    }

    INTRO_IDF m_idf;                // +0x00000 .. +0x222BF
    INTRO_SHIP m_ships[64];         // +0x222C0 .. +0x25ABF
    int   m_shipCount;              // +0x25AC0
    int   m_maxShipClass;           // +0x25AC4
    byte  unk_25AC8[0x5C];          // +0x25AC8 .. +0x25B23
    dword m_25B24;                  // +0x25B24
    INTRO_CANNON m_cannons[32];     // +0x25B28 .. +0x270A7
    int   m_cannonCount;            // +0x270A8
    INTRO_NATION m_nations[5];      // +0x270AC .. +0x275E7
    int   m_nationCount;            // +0x275E8
    INTRO_ISLAND m_islands[48];     // +0x275EC .. +0x2AB2B
    int   m_islandCount;            // +0x2AB2C
    dword unk_2AB30;                // +0x2AB30
    dword unk_2AB34;                // +0x2AB34
    INTRO_OFFICER m_officers[16];   // +0x2AB38 .. +0x2BCB7
    int   m_officerCount;           // +0x2BCB8
    INTRO_ITEM m_items[128];        // +0x2BCBC .. +0x31EBB
    int   m_itemCount;              // +0x31EBC
    INTRO_SKILL m_skills[32];       // +0x31EC0 .. +0x3383F
    int   m_skillCount;             // +0x33840
    char  m_scratch[0x40];          // +0x33844 .. +0x33883
};

// ---------------------------------------------------------------------------
// Localized INI path helper (0x700 bytes).
// ---------------------------------------------------------------------------
class INTRO_PATH
{
public:
    INTRO_PATH(const char *file, const char *dir, const char *lang);
    ~INTRO_PATH();

    const char *ResolveIni(char *source);
    const char *ResolveAt(const char *app, char *source);
    char *GetString(const char *app, const char *key);

    char m_dir[0x100];      // +0x000
    char m_key[0x400];      // +0x100
    char m_ini[0x100];      // +0x500
    char m_language[0x100]; // +0x600
};

// ---------------------------------------------------------------------------
// Font manager / HDC text renderer (0x9FD6C bytes).
// ---------------------------------------------------------------------------
struct INTRO_GLYPH
{
    int unk_00;             // +0x000
    int cx;                 // +0x004
    int unk_08;             // +0x008
};

struct INTRO_FONT_ENTRY
{
    int   height;                   // +0x000
    char  faceName[0x100];          // +0x004
    int   bold;                     // +0x104
    HFONT font;                     // +0x108
    INTRO_GLYPH glyphs[256];        // +0x10C .. +0xD0B
};

struct INTRO_GAME_INFO
{
    byte  unk_00[0x14];     // +0x00 .. +0x13
    dword m_flags14;        // +0x14
    byte  unk_18[0x5C];     // +0x18 .. +0x73
    char  m_name[1];        // +0x74
};

struct INTRO_SIZE
{
    int width;              // +0x00
    int height;             // +0x04
};

struct INTRO_VIEW
{
    dword unk_00;           // +0x00
    byte  unk_04[0x0C];     // +0x04 .. +0x0F
    float unk_10;           // +0x10
    byte  unk_14[0x20];     // +0x14 .. +0x33
    dword unk_34;           // +0x34
    byte  unk_38[4];        // +0x38 .. +0x3B
    dword unk_3C;           // +0x3C
};

class INTRO_FONT
{
public:
    INTRO_FONT(INTRO_API *api, INTRO_API2D *api2d);
    ~INTRO_FONT();

    int FitFont(char *faceName, int size);
    int GetFont(char *faceName, int size);
    void Measure(const char *str, int size, int a4, const char *sample,
                 int *outHalf, int *outHeight);
    int GetFontId(const char *faceName, int size);
    void MeasureFont(int fontId, const char *str, int *outWidth, int *outHeight);
    void BlendSurfaces(int a2, int a3);
    void ClipBlit(dword surface, RECT *a3, RECT *a4);

    INTRO_API *m_api;           // +0x000
    INTRO_API2D *m_api2d;       // +0x004
    dword m_surface;            // +0x008
    HDC   m_hdc;                // +0x00C
    dword unk_10;               // +0x010
    float m_scale;              // +0x014
    int   m_18;                 // +0x018
    int   m_1C;                 // +0x01C
    int   m_20;                 // +0x020
    int   m_avgR;               // +0x024
    int   m_avgG;               // +0x028
    int   m_avgB;               // +0x02C
    int   m_hasAvg;             // +0x030
    INTRO_PATH *m_path;         // +0x034
    INTRO_FONT_ENTRY m_fonts[196]; // +0x038 .. +0x9FD67
    int   m_fontCount;          // +0x9FD68
};

// ---------------------------------------------------------------------------
// UI element base (0x17C bytes) and the wrapped text widget (0x39D4 bytes).
// ---------------------------------------------------------------------------
struct INTRO_LINE
{
    const char *  start;    // +0x00
    int           count;    // +0x04
    int           width;    // +0x08
};

class INTRO_ELEMENT
{
public:
    INTRO_ELEMENT();
    ~INTRO_ELEMENT() {}

    virtual void SetTitle(const char *text);                 // slot 0
    virtual void Update();                                   // slot 1
    virtual dword ProcessMessage(int *point, dword event,
                                 dword x, dword y);           // slot 2
    virtual dword PointInRect(int *point, int *rect);        // slot 3
    virtual void SetEnabled(dword enabled);                  // slot 4
    virtual void OnNotify();                                 // slot 5
    virtual dword SetWidth(dword width);                     // slot 6
    virtual dword OffsetRect(int dx, int dy);                // slot 7

    INTRO_API2D *m_api2d_04;    // +0x004 (unused in this module)
    int   m_type;               // +0x008
    RECT  m_rect;               // +0x00C
    int   m_1C;                 // +0x01C
    int   m_20;                 // +0x020
    int   m_24;                 // +0x024
    int   m_28;                 // +0x028
    dword m_color;              // +0x02C
    byte  pad_030[0x14];        // +0x030 .. +0x043
    dword m_44;                 // +0x044
    dword m_48;                 // +0x048
    int   m_enabled;            // +0x04C
    int   m_50;                 // +0x050
    byte  pad_054[0x10];        // +0x054 .. +0x063
    dword m_64;                 // +0x064
    dword m_68;                 // +0x068
    dword m_6C;                 // +0x06C
    int   m_70;                 // +0x070
    INTRO_FONT *m_font;         // +0x074
    int   m_fontSize;           // +0x078
    char  m_fontName[0x80];     // +0x07C .. +0x0FB
    char  m_title[0x80];        // +0x0FC .. +0x17B
};

typedef void (__fastcall *INTRO_NOTIFY)(void *widget, dword user);

class INTRO_TEXTBOX : public INTRO_ELEMENT
{
public:
    INTRO_TEXTBOX();
    ~INTRO_TEXTBOX();

    int Setup(dword a2, RECT *rect, const char *fontName,
              int fontSize, dword surface, INTRO_NOTIFY callback, void *user);
    int Layout(int mode, const char *text, int maxHeight);
    void SetText(const char *text);
    virtual void Update();                                   // slot 1
    virtual dword ProcessMessage(int *point, dword event,
                                 dword x, dword y);           // slot 2
    virtual void SetEnabled(dword enabled);                  // slot 4
    virtual void OnNotify();                                 // slot 5

    int InputChar(unsigned int ch);
    void HandleKey(int key);

    dword m_17C;                // +0x17C
    INTRO_LINE m_lines[512];    // +0x180 .. +0x197F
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
    INTRO_NOTIFY m_callback;    // +0x39D0
};

// ---------------------------------------------------------------------------
// API2D wrapper object (0x838 bytes).
// ---------------------------------------------------------------------------
class INTRO_API2D_WRAPPER
{
public:
    INTRO_API2D_WRAPPER(INTRO_API *api, dword cookie);

    INTRO_TEXTBOX *CreateText(dword a2, RECT *rect, const char *fontName,
                              INTRO_FONT *font, int fontSize, dword surface,
                              INTRO_NOTIFY callback, void *user);

    INTRO_API *m_api;           // +0x000
    byte  pad_004[4];           // +0x004 .. +0x007
    dword unk_08;               // +0x008
    byte  pad_00C[0x10];        // +0x00C .. +0x01B
    INTRO_TEXTBOX *m_widgets[512]; // +0x01C .. +0x81B
    int   m_widgetCount;        // +0x81C
    int   m_curWidget;          // +0x820
    dword unk_824;              // +0x824
    dword unk_828;              // +0x828
    dword unk_82C;              // +0x82C
    dword unk_830;              // +0x830
    void *m_cookie;             // +0x834
};

// ---------------------------------------------------------------------------
// The intro entity (0x34CCC bytes).
// ---------------------------------------------------------------------------
struct INTRO_FACE
{
    float x;                    // +0x00
    float y;                    // +0x04
    float u;                    // +0x08
    float v;                    // +0x0C
    dword color;                // +0x10
    dword back;                 // +0x14
    float a;                    // +0x18
    float b;                    // +0x1C
};

class INTRODUCTION : public Entity
{
public:
    INTRODUCTION() {}
    virtual ~INTRODUCTION();

    virtual dword Init(void *api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE *message);

    int  LoadConfig(int a2);
    void LoadRecord(const char *name);
    char *LoadTextResource(const char *name);

    dword unk_04;                   // +0x004
    dword unk_08;                   // +0x008
    dword m_0C;                     // +0x00C
    byte  pad_010[0x74];            // +0x010 .. +0x083
    INTRO_FONT *m_font;             // +0x084
    dword m_surfaceA;               // +0x088
    dword m_surfaceB;               // +0x08C
    INTRO_DATA m_data;              // +0x090 .. +0x33913
    INTRO_SIZE m_size;              // +0x33914
    INTRO_TEXTBOX *m_textBox;       // +0x3391C
    INTRO_API2D_WRAPPER *m_wrapper; // +0x33920
    INTRO_API *m_api;               // +0x33924
    INTRO_API *m_serviceA;          // +0x33928
    INTRO_API2D *m_api2d;           // +0x3392C
    INTRO_RENDER_API *m_renderApi;  // +0x33930
    INTRO_SOUND_API *m_sound;       // +0x33934
    dword unk_33938;                // +0x33938
    int   m_time2Shade;             // +0x3393C
    dword unk_33940;                // +0x33940
    dword unk_33944;                // +0x33944
    int   m_pendingStop;            // +0x33948
    int   m_3394C;                  // +0x3394C
    RECT  m_clientRect;             // +0x33950
    dword m_lastTime;               // +0x33960
    float m_scroll;                 // +0x33964
    float m_scrollDelay;            // +0x33968
    float m_scaleX;                 // +0x3396C
    float m_scaleY;                 // +0x33970
    char *m_textBuffer;             // +0x33974
    int   m_lineIds[1024];          // +0x33978 .. +0x34977
    RECT  m_rectA;                  // +0x34978
    RECT  m_rectB;                  // +0x34988
    RECT  m_rectC;                  // +0x34998
    char  m_recordName[256];        // +0x349A8 .. +0x34AA7
    dword m_delta;                  // +0x34AA8
    dword m_34AAC;                  // +0x34AAC
    dword m_shade;                  // +0x34AB0
    INTRO_FACE m_faces[5];          // +0x34AB4 .. +0x34B53
    byte  pad_34B54[0x20];          // +0x34B54 .. +0x34B73
    float m_fade;                   // +0x34B74
    float m_alpha;                  // +0x34B78
    float m_baseAlpha;              // +0x34B7C
    float m_lineSpeed;              // +0x34B80
    dword m_state;                  // +0x34B84
    dword m_texture;                // +0x34B88
    float m_elapsed;                // +0x34B8C
    float m_fracLeft;               // +0x34B90
    float m_fracRight;              // +0x34B94
    float m_fracBottom;             // +0x34B98
    float m_fracTop;                // +0x34B9C
    float m_fadeA;                  // +0x34BA0
    float m_fadeB;                  // +0x34BA4
    float m_colA;                   // +0x34BA8
    float m_colB;                   // +0x34BAC
    char  m_fontName[256];          // +0x34BB0 .. +0x34CAF
    int   m_fontSize;               // +0x34CB0
    dword m_fontColor;              // +0x34CB4
    byte  pad_34CB8[4];             // +0x34CB8
    int   m_textX;                  // +0x34CBC
    int   m_textY;                  // +0x34CC0
    dword m_navId;                  // +0x34CC4
    dword m_surfaceId;              // +0x34CC8
};

// ---------------------------------------------------------------------------
// Module globals (0_data.cpp).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Module helpers.
// ---------------------------------------------------------------------------
const char * __fastcall FindMarker(const char *a1, const char *a2);

void __fastcall RegisterApi2D(INTRO_API2D *api2d);
void __fastcall SetCurrentSurface(dword surface);
void __stdcall SetRenderScale(float sx, float sy);
BOOL __fastcall GetCursorPoint(LPPOINT pt);
void ReleaseSurfaces();
dword __fastcall CreateManagedSurface(RECT *rect);
void __fastcall ClipRects(RECT *a1, RECT *a2, RECT *a3);
int __fastcall LoadCachedImage(const char *name, const char *prefix);
void __fastcall ClipScreenRects(RECT *src, RECT *dst);
int __fastcall BlitImage(dword surface, int image, RECT *rect, int dx, int dy, int flag);
int __fastcall BlitSurface(int a1, int a2, RECT *a3, int a4, int dy, int flag);
int __fastcall BlitRect(int a1, int a2, RECT *rect, dword a4, dword a5,
                        dword flag);
long __cdecl IntroDrawText(INTRO_FONT *font, char *face, int size, int surface,
                           int x, int y, char flags, char flags2, COLORREF color,
                           char *fmt, ...);
dword __cdecl SetTimeValue(dword value);
void __fastcall NullPathDtor(INTRO_PATH *path);
extern "C" void __fastcall NullSub1(void *widget, dword user);

#endif
