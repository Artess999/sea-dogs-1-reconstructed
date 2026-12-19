#ifndef _MENU_H_
#define _MENU_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdarg.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"

// ---------------------------------------------------------------------------
// Engine interfaces (reference vtable slot offsets).
// ---------------------------------------------------------------------------
class MenuAPI
{
public:
    virtual ~MenuAPI();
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
    virtual void v29(void * out);                          // +0x74
    virtual void s30();
    virtual void * v31();                                  // +0x7C game info
    virtual void v32(void * a, dword b);                   // +0x80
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
    virtual void * v50(dword kind);                        // +0xC8
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void * v59(void * source);                     // +0xEC
    virtual void * v60(dword a);                           // +0xF0
    virtual void s61();
    virtual void v62(dword a, dword b, dword c);           // +0xF8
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
    virtual dword v73(dword a);                            // +0x124
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void v77(dword a, dword b);                    // +0x134
};

class MenuAPI2D
{
public:
    virtual ~MenuAPI2D();
    virtual void v01();
    virtual dword v02(RECT * rect);                        // +0x08 create surface
    virtual dword v03(const char * name);                  // +0x0C load image
    virtual void v04();
    virtual dword v05(dword a, dword b, dword c, RECT * r1, RECT * r2, dword flag); // +0x14 blit
    virtual void v06();
    virtual dword v07(dword surface, RECT * rect);         // +0x1C get rect
    virtual dword v08(dword surface);                      // +0x20 release surface
    virtual void v09(dword surface, void * data);          // +0x24 upload data
    virtual void v10();
    virtual void * v11(dword surface);                     // +0x2C lock data
    virtual void v12(dword surface, HDC hdc);              // +0x30
    virtual HDC v13(dword surface);                        // +0x34 get hdc
    virtual dword v14();                                   // +0x38
};

class MenuSoundAPI
{
public:
    virtual ~MenuSoundAPI();
    virtual int v01(const char * name, dword a, dword b);  // +0x04
    virtual void s02();
    virtual void v03(dword a, dword b);                    // +0x0C
    virtual void s04();
    virtual void s05();
    virtual void v06(dword a);                             // +0x18
    virtual void s07();
    virtual void s08();
    virtual void v09(float volume);                        // +0x24
};

typedef dword (__cdecl *MENU_EVENT_FN)(void * api, dword cmd, dword target,
                                       dword id, const char * fmt, ...);

struct MENU_DISPATCH_TABLE
{
    void * slots[0xB8 / 4];
    MENU_EVENT_FN event;
};

struct MenuDispatch
{
    MENU_DISPATCH_TABLE * table;
};

inline MENU_EVENT_FN MenuEventOf(MenuDispatch * d)
{
    return d->table->event;
}

struct MENU_GAME_INFO
{
    byte unk_00[0x74];
    char language[1];
};

// ---------------------------------------------------------------------------
// Common UI window base (shared 10-slot screen vtable).
// ---------------------------------------------------------------------------
class MenuWindowBase
{
public:
    MenuWindowBase()
    {
        m_014 = 1;
        m_010 = 0;
        m_surfaceA = (dword)-1;
        m_surfaceB = (dword)-1;
        m_038 = 1;
        m_040 = 0;
        m_054 = 0;
        m_058 = 0;
        m_05C = 0;
        m_03C = 1;
    }

    virtual int Create() = 0;                           // slot 0
    virtual void Show() = 0;                            // slot 1
    virtual int Activate();                             // slot 2
    virtual int AlwaysOne();                            // slot 3
    virtual int Update() = 0;                           // slot 4
    virtual int MouseMove(int a2) = 0;                  // slot 5
    virtual int Input(int a2, int a3, int a4) = 0;      // slot 6
    virtual BOOL OnNotify(void * p);                    // slot 7
    virtual void NoopArg(int a2);                       // slot 8
    virtual void Noop() {}                              // slot 9

    union
    {
        dword m_surfaceA;       // +0x04
        dword m_004;
    };
    union
    {
        dword m_surfaceB;       // +0x08
        dword m_008;
    };
    dword m_00C;                // +0x0C
    union
    {
        dword m_created;        // +0x10
        dword m_010;
    };
    union
    {
        dword m_active;         // +0x14
        dword m_014;
    };
    dword m_018;                // +0x18
    dword m_01C;                // +0x1C
    dword m_020;                // +0x20
    dword m_024;                // +0x24
    dword m_028;                // +0x28
    dword m_02C;                // +0x2C
    dword m_030;                // +0x30
    dword m_034;                // +0x34
    union
    {
        dword m_redraw;         // +0x38
        dword m_038;
    };
    union
    {
        dword m_refresh;        // +0x3C
        dword m_03C;
    };
    union
    {
        dword m_040;
        dword m_40;
    };
    union
    {
        RECT m_screenRect;      // +0x44 .. +0x53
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

struct MENU_UI_SLOT
{
    char m_text[0x80];          // +0x000
    char m_text1[0x100];        // +0x080
    int  m_x;                   // +0x180
    int  m_y;                   // +0x184
    int  m_188[2];              // +0x188
    int  m_type;                // +0x190
    dword m_surfaces[4];        // +0x194
    byte pad_1A4[0x28];         // +0x1A4
    void * m_widget;            // +0x1CC
};

// Shared prefix of KeyControlsWindow and MainMenuWindow (10 button slots,
// 64 title slots, overlay manager at +0x8680; reference vtable slot 5
// 0x100024a0 is one shared body for both screens).
class Menu2D;
class MenuScreenBase : public MenuWindowBase
{
public:
    virtual int MouseMove(int a2);                      // slot 5 0x100024a0

    MENU_UI_SLOT m_buttonSlots[10]; // +0x0060 .. +0x127F
    MENU_UI_SLOT m_titles[64];      // +0x1280 .. +0x867F
    Menu2D * m_2d;                  // +0x8680
};

struct MENU_UI_FORMAT
{
    char  text[0x100];          // +0x000
    RECT  rect;                 // +0x100
    int   x;                    // +0x110
    int   y;                    // +0x114
    char  fontName[0x40];       // +0x118
    int   fontSize;             // +0x158
    int   flags;                // +0x15C
    int   unk_160[4];           // +0x160
    dword color;                // +0x170
};

struct MENU_LINE
{
    const char * start;
    int          count;
    int          width;
};

class MenuPath;
class MenuIdf;
class MenuWorld;
class Menu2D;
class MenuFont;
class MenuControl;
class MenuButton;
class MenuTextPanel;
class MenuEditBox;
struct MenuUiManager;
class CreditsWindow;
class KeyControlsWindow;
class LoadGameWindow;
class MainMenuWindow;
class MenuEntity;
class MessageBoxWindow;
class OptionsWindow;
class SaveGameWindow;

struct MenuUiManager
{
    MenuUiManager();
    ~MenuUiManager();
    void Add(MenuControl * widget);
    int Remove(MenuControl * widget);
    int Update();
    int MouseMove(int a2);
    int Notify(int a2);
    void BringToFront(int index);
    int Dispatch(int event, int a3, int a4);

    MenuControl * widgets[16];  // +0x00
    dword field_40;             // +0x40
    int   count;                // +0x44
    int   active;               // +0x48
    int   pressed;              // +0x4C
};

// ---------------------------------------------------------------------------
// Module globals.
// ---------------------------------------------------------------------------
extern MenuPath * lpFileName;
extern MenuFont * ArgList;
extern MenuAPI * dword_1001F768;
extern MenuDispatch * dword_1001F76C;
extern MenuAPI2D * dword_1001F770;
extern MenuSoundAPI * dword_1001F774;
extern void * dword_1001F778;
extern CreditsWindow * dword_1001F7A4;
extern KeyControlsWindow * dword_1001F7A0;
extern LoadGameWindow * dword_1001F794;
extern MainMenuWindow * dword_1001F788;
extern MessageBoxWindow * dword_1001F79C;
extern OptionsWindow * dword_1001F78C;
extern SaveGameWindow * dword_1001F790;
extern MenuWorld * dword_1001DBFC;

extern MenuWindowBase * dword_1001F4BC[7];
#define dword_1001F4C0 dword_1001F4BC[1]
#define dword_1001F4C4 dword_1001F4BC[2]
#define dword_1001F4C8 dword_1001F4BC[3]
#define dword_1001F4CC dword_1001F4BC[4]
#define dword_1001F4D0 dword_1001F4BC[5]
#define dword_1001F4D4 dword_1001F4BC[6]

extern dword dword_1001EDF4;
extern dword dword_1001F77C;
extern dword dword_1001F784;
extern dword dword_1001B7B0;
extern dword dword_1001B7B4;
extern dword dword_1001B7DC;
extern void * dword_1001F7A8;
extern dword dword_1001F7AC;
extern dword dword_1001F7B4;
extern dword dword_1001F7B8;
extern dword dword_1001F7BC;
extern MenuUiManager unk_1001DBA8;

extern RECT dword_1001DB90;
#define dword_1001DB94 dword_1001DB90.top
#define dword_1001DB98 dword_1001DB90.right
#define dword_1001DB9C dword_1001DB90.bottom

extern dword dword_1001DB58;
extern dword dword_1001DB5C;
extern dword dword_1001DBA0;
extern dword dword_1001DBF8;
extern dword dword_1001CF70;
extern dword dword_1001CF74;
extern dword dword_1001CF84;
extern float flt_1001CF7C;
extern float flt_1001CF80;
extern dword dword_1001F464;
extern dword dword_1001F474;
extern dword dword_1001F47C;
extern dword dword_1001F480;
extern dword dword_1001F484;
extern dword dword_1001F490;
extern dword dword_1001F494;
extern dword dword_1001F498;
extern dword unk_1001F468[3];
extern void * dword_1001F4A4;
extern float flt_1001F2DC;
extern float flt_1001F320;
extern dword dword_1001F7E4;
extern dword dword_1001F7E8;
extern dword dword_1001F7EC;
extern dword dword_1001F7F0;
extern byte byte_1001F7FC[4];
extern byte byte_1001F800[4];
extern dword dword_1001F804;
extern dword dword_1001F808;
extern dword dword_1001F80C;
extern dword dword_1001F810;
extern dword dword_1001F814;
extern dword dword_1001F82C;
extern dword dword_1001F834;
extern dword dword_1001F838;
extern dword dword_1001F840;
extern dword dword_1001F844;
extern byte byte_1001F83C;
extern byte byte_1001F848[4];
extern char byte_1001F50C[0x100];
extern char ReturnedString[0x1000];
extern char String1[36];
extern dword dy;
extern char unk_1001F7C0[4];
extern char unk_1001DB54[4];
extern char unk_1001DB60[4];
extern char unk_1001F7E0[4];
extern byte byte_1001CECC;
extern byte byte_1001CFA0;
extern dword dword_1001EE64;
extern float flt_1001EE68;
extern dword dword_1001EE14;
extern dword dword_1001EE18;
extern dword dword_1001EE90;
extern dword dword_1001EEA0;
extern dword dword_1001EEEC[256];
extern float flt_1001EE1C;
extern float flt_1001EE20;
extern char unk_1001F850[1024][128];
extern dword dword_1003F850[1024];
extern dword dword_10040850;
extern MenuAPI2D * dword_10041F5C;
extern word word_10041F60;
extern word word_10041F64;
extern word unk_10040A5C[0xA80];

extern float flt_1001A148;
extern float flt_1001A14C;
extern float flt_1001A180;
extern float flt_1001A184;
extern float flt_1001A188;
extern float flt_1001A18C;
extern float flt_1001A190;
extern float flt_1001A194;
extern float flt_1001A198;
extern float flt_1001A19C;
extern float flt_1001A1C8;
extern float flt_1001A23C;
extern float flt_1001A240;
extern float flt_1001A244;
extern float flt_1001A250;
extern float flt_1001A254;
extern float flt_1001A280;
extern float flt_1001A284;
extern float flt_1001A2B0;
extern float flt_1001A2B4;
extern float flt_1001A2B8;
extern float flt_1001A364;
extern float flt_1001A368;
extern float flt_1001A36C;

extern char aSavExt[5];
#define dword_1001B564 aSavExt
#define byte_1001B568 aSavExt[4]
extern char aStrS[4];
#define unk_1001B56C aStrS
extern word word_1001CE7C;

#include "MENU_strings.h"

#endif
