#ifndef _RANSACK_H_
#define _RANSACK_H_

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

// ---------------------------------------------------------------------------
// Engine interfaces used by RANSACK.
// ---------------------------------------------------------------------------

class RANSACK_API
{
public:
    virtual ~RANSACK_API();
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
    virtual void v29(void * out);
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
    virtual void v73(dword a, dword b);
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void v77(dword a, dword b);
};

class RANSACK_API2D
{
public:
    virtual ~RANSACK_API2D();
    virtual void v01();
    virtual dword v02(RECT * rect);
    virtual dword v03(const char * name);
    virtual void v04();
    virtual dword v05(dword a, dword b, dword c, RECT * r1, RECT * r2, dword flag);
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

class RANSACK_SOUND_API
{
public:
    virtual ~RANSACK_SOUND_API();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void v04(char * name, dword flag);
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void v09(float volume);
};

// The command/event dispatcher interface (main API v60(-1)): its table has
// the cdecl event entry at +0xB8.
struct RANSACK_DISPATCH_TABLE
{
    void * slots[0xB8 / 4];
    dword (__cdecl * event)(void * api, dword cmd, dword a, dword b,
                            char * fmt, ...);
};

struct RANSACK_DISPATCH
{
    RANSACK_DISPATCH_TABLE * table;
};

typedef dword (__cdecl *RANSACK_EVENT_FN)(void * api, dword cmd, dword a,
                                         dword b, char * fmt, ...);

inline RANSACK_EVENT_FN RansackEventOf(RANSACK_DISPATCH * iface)
{
    return iface->table->event;
}

// RANSACK game/player/ship objects accessed by the screens.  Only fields the
// module touches are named; the rest is typed padding.
struct RANSACK_VECTOR
{
    int x;              // +0x00
    int y;              // +0x04
    int z;              // +0x08
};

// ---------------------------------------------------------------------------
// Forward declarations of module classes.
// ---------------------------------------------------------------------------
class RansackPath;
class RansackIdf;
class RansackWorld;
class Ransack2D;
class RansackFont;
class RansackControl;
class RansackButton;
class RansackTextPanel;
class RansackWindow;
class RansackEntity;
class RansackShipExchange;
class RansackTransfer;

struct RANSACK_UI_MANAGER
{
    RANSACK_UI_MANAGER();
    ~RANSACK_UI_MANAGER();
    void UiAdd(void * widget);        // 0x1000EBF0
    int  UiRemove(void * widget);     // 0x1000EC70
    int  UiUpdate();                  // 0x1000ECF0
    int  UiMouseMove(int a2);         // 0x1000EDD0
    int  UiNotify(int a2);            // 0x1000EEA0
    void UiBringToFront(int index);   // 0x1000EEE0
    int  UiDispatch(int event, int a3, int a4); // 0x1000EF50

    void * widgets[16];   // +0x00 .. +0x3F
    dword field_40;       // +0x40
    int   count;          // +0x44
    int   active;         // +0x48
    int   pressed;        // +0x4C
};
extern RANSACK_UI_MANAGER unk_1001A840;

// ---------------------------------------------------------------------------
// Module globals (definitions in 0_globals.cpp).
// ---------------------------------------------------------------------------
extern RansackPath * lpFileName;
extern RansackFont * ArgList;
extern RANSACK_API * dword_1001C038;
extern RANSACK_DISPATCH * dword_1001C03C;
extern RANSACK_API2D * dword_1001C040;
extern RANSACK_SOUND_API * dword_1001C044;
extern RANSACK_API2D * dword_1003E814;

extern dword dword_10018210;
extern dword dword_10018218;
extern dword dword_1001821C;
extern dword dword_10018240;
extern dword dword_10018CCC;
extern dword dword_10019C08;
extern dword dword_10019C0C;
extern float flt_10019C14;
extern float flt_10019C18;
extern dword dword_10019C1C;

extern dword dword_1001A828;
extern dword dword_1001A82C;
extern dword dword_1001A830;
extern dword dword_1001A834;
extern dword dword_1001A838;
extern dword dword_1001A890;
extern RansackWorld * dword_1001A894;

extern dword dword_1001B8A8;
extern dword dword_1001B8BC[0x800];
extern dword dword_1001BD24;
extern dword dword_1001BD28;
extern dword dword_1001BD2C;
extern dword dword_1001BD44;
extern dword dword_1001BD48;
extern dword dword_1001BD4C;
extern dword dword_1001BE34;
extern dword dword_1001BE44;
extern dword dword_1001BE4C;
extern dword dword_1001BE50;
extern dword dword_1001BE54;
extern dword dword_1001BE60;
extern dword dword_1001BE64;
extern dword dword_1001BE68;
extern dword dword_1001BE74;
extern void * dword_1001BE8C[32];
extern float flt_1001BCAC;
extern float flt_1001BCF0;

extern dword dword_1001C048;
extern dword dword_1001C050;
extern void * dword_1001C058;
extern void * dword_1001C05C;
extern void * dword_1001C060;
extern void * dword_1001C064;
extern void * dword_1001C068;
extern dword dword_1001C06C;
extern dword dword_1001C070;
extern dword dword_1001C074;
extern dword dword_1001C078;
extern dword dword_1001C07C;
extern dword dword_1001C0A0;
extern dword dword_1001C0A4;
extern dword dword_1001C0A8;
extern dword dword_1001C0AC;
extern dword dword_1001C0C0;
extern dword dword_1001C0C4;
extern dword dword_1001C0C8;
extern dword dword_1001C0CC;
extern dword dword_1001C0D0;
extern dword dword_1001C0E8;
extern dword dword_1001C0F0;
extern dword dword_1001C0F4;
extern dword dword_1001C0FC;
extern dword dword_1001C100;
extern dword dword_1003C108[0x400];
extern dword dword_1003D108;

extern char ReturnedString[4112];
extern word word_10019A8C;
extern word word_10019A90;
extern word word_10019B10;
extern char byte_10019B3C;
extern char byte_10019B60;
extern char byte_10019C38;
extern char byte_1001C098[4];
extern char byte_1001C09C[4];
extern char byte_1001C0B8[4];
extern char byte_1001C0BC[4];
extern char byte_1001C0F8[4];
extern char byte_1001C104[4];
extern char unk_1001C080[4];
extern char unk_1001C084[4];
extern char unk_1001C088[4];
extern char unk_1001C08C[4];
extern char unk_1001C090[4];
extern char unk_1001C094[4];

extern dword unk_1001B8AC[32][8];
extern dword dword_1001BCF4[10][8];
extern dword unk_1001BE38[3];
extern char unk_1001C108[0x400][128];
extern word word_1003E818;
extern word word_1003E81C;

#include "RANSACK_strings.h"

#endif
