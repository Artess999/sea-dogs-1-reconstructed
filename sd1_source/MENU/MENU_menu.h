#ifndef _MENU_MENU_H_
#define _MENU_MENU_H_

#include "MENU.h"
#include "ui_types.h"

// ---------------------------------------------------------------------------
// 0x1D0-byte UI descriptor shared by 0x10006630 (parse text format) and
// 0x100072E0 (create button).  MENU_UI_SLOT in MENU.h is the same size but
// splits the first 0x180 bytes as m_text[0x80]/m_text1[0x100]; the parser
// uses text[0x100] (or caption/caption2 for buttons) followed by run[0x80].
// ---------------------------------------------------------------------------
// size 0x1D0

// ---------------------------------------------------------------------------
// 0x16C-byte key-control row descriptor filled by 0x10007AB0.
// Same layout as MENU_CONTROL_ENTRY in w_controls.h.
// ---------------------------------------------------------------------------
struct MENU_CONTROL_FORMAT
{
    char text[0x100];     // +0x000
    RECT rect;            // +0x100
    int x;                // +0x110
    int y;                // +0x114
    char fontName[0x40];  // +0x118 .. +0x157
    int fontSize;         // +0x158
    int flags;            // +0x15C
    dword color;          // +0x160 default 0x63CEFF
    int code;             // +0x164
    int key;              // +0x168
};  // size 0x16C

// ---------------------------------------------------------------------------
// Output descriptor written by 0x10007EF0 (edit box layout).
// ---------------------------------------------------------------------------
struct MENU_EDITBOX_LAYOUT
{
    int unk_00;      // +0x00
    int xPos;        // +0x04 scaled X (desc[1])
    int yPos;        // +0x08 scaled Y (desc[2])
    int xPos2;       // +0x0C scaled X (desc[3])
    int bottom;      // +0x10 scaled bottom (desc[4])
    int xPos3;       // +0x14 scaled X (desc[5])
    int top;         // +0x18 edit box top (desc[6])
    int unk_1C[12];  // +0x1C .. +0x4B
    int height;      // +0x4C edit box height (desc[19])
};  // size 0x50

// Typed views for control state fields not named by MENU_ui.h.

// ---------------------------------------------------------------------------
// Module globals owned by menu_ui.cpp (defined in data_menu_ui.cpp).
// Reference 0x1001F324: 0x20-byte records; surface fields at +0x00 (0x1001F324),
// +0x08 (0x1001F32C) and +0x0C (0x1001F330).
// ---------------------------------------------------------------------------
struct MENU_ICON_SET
{
    dword surfaceA;   // +0x00 reference 0x1001F324
    dword unk_04;     // +0x04
    dword surfaceB;   // +0x08 reference 0x1001F32C
    dword surfaceC;   // +0x0C reference 0x1001F330
    dword unk_10[4];  // +0x10 .. +0x1F
};

extern MENU_ICON_SET g_iconSets[32];

// Reference 0x1001F354: two 0x20-byte records.  Record 0 surfaces at
// 0x1001F354/358/35C; record 1 surfaces at 0x1001F374/378/37C.
struct MENU_UI_SURFACE_SET
{
    dword surface0;   // +0x00
    dword surface1;   // +0x04
    dword surface2;   // +0x08
    dword unk_0C[5];  // +0x0C .. +0x1F
};

extern MENU_UI_SURFACE_SET g_scrollSurfaceSets[2];

// Reference 0x1001A248: double 1.2 used by 0x100072E0 for icon padding.
extern double g_iconPaddingScale;

// Reference 0x1001B760 block: four 20-byte button state suffixes
// "-nor", "-hi", "-down", "-dis" (g_strNor is the first row in 0_strings.cpp).
extern char MenuButtonSuffixes[4][20];

// ---------------------------------------------------------------------------
// Free UI layout/parse/draw functions (reference addresses).
// ---------------------------------------------------------------------------
int __fastcall QueryIconSurfaceRects(const char *lpAppName, const char *lpKeyName, int);
int __fastcall FillScaledRect(int surface, int type, int x1, int y1, int x2, int y2, RECT *out);
void __fastcall LoadLayoutRect(const char *lpAppName, const char *lpKeyName, int forcedType, int offsetX, int offsetY,
                               int surface, RECT *out);
int __fastcall RequestScreenSwitch(int screenIndex);
int __fastcall ParseLayoutPosition(const char *layout, RECT *rect, int *xOut, int *yOut);
int __fastcall ParseTextFormatSlot(const char *app, const char *key, int surface, MENU_UI_SLOT *slot);
int __fastcall CreateLayoutTextPanel(const char *app, const char *key, int surface, int id, int callback, int owner,
                                     Menu2D *menu2d);
int __fastcall ParseTextFormatWithPath(MenuPath *path, const char *app, const char *key, int surface, UI_FORMAT *format,
                                       int x, int y, int flags, int draw);
int __fastcall ParseTextFormat(const char *lpAppName, const char *lpKeyName, int surface, UI_FORMAT *format,
                               int offsetX, int offsetY, int textFlags, int draw);
int __fastcall CreateLayoutButton(const char *app, const char *key, int surface, int id, int style, int flags,
                                  int callback, int owner, MENU_UI_SLOT *slot, Menu2D *menu2d);
int __fastcall ParseControlEntry(const char *app, const char *key, void *out);
int __fastcall CreateLayoutEditBox(const char *app, const char *key, int surface, Menu2D *menu2d, int id, void *desc,
                                   int callback, int owner);

#endif
