#ifndef _MENU_MENU_H_
#define _MENU_MENU_H_

#include "MENU.h"
#include "ui_types.h"

#define MENU_ICON_SET_COUNT 32
#define MENU_SCROLL_SURFACE_SET_COUNT 2
struct MENU_ICON_SET
{
    int surfaceA;
    dword unk_04;
    int surfaceB;
    int surfaceC;
    dword unk_10[4];
};

extern MENU_ICON_SET g_iconSets[MENU_ICON_SET_COUNT];

struct MENU_UI_SURFACE_SET
{
    int surface0;
    int surface1;
    int surface2;
    dword unk_0C[5];
};

extern MENU_UI_SURFACE_SET g_scrollSurfaceSets[MENU_SCROLL_SURFACE_SET_COUNT];

extern double g_iconPaddingScale;

extern char MenuButtonSuffixes[UI_BUTTON_SUFFIX_COUNT][UI_BUTTON_SUFFIX_CAPACITY];

int __fastcall QueryIconSurfaceRects(const char *lpAppName, const char *lpKeyName, int);
int __fastcall FillScaledRect(int surface, int type, int left, int top, int right, int bottom, RECT *out);
void __fastcall LoadLayoutRect(const char *lpAppName, const char *lpKeyName, int forcedType, int offsetX, int offsetY,
                               int surface, RECT *out);
int __fastcall RequestScreenSwitch(int screenIndex);
int __fastcall ParseLayoutPosition(const char *layout, RECT *rect, int *xOut, int *yOut);
int __fastcall ParseTextFormatSlot(const char *app, const char *key, int surface, MENU_UI_SLOT *slot);
int __fastcall CreateLayoutTextPanel(const char *app, const char *key, int surface, int id, int callback, int owner,
                                     UI_2D *menu2d);
int __fastcall ParseTextFormatWithPath(LOCALIZED_PATH *path, const char *app, const char *key, int surface,
                                       UI_FORMAT *format, int x, int y, int flags, int draw);
int __fastcall ParseTextFormat(const char *lpAppName, const char *lpKeyName, int surface, UI_FORMAT *format,
                               int offsetX, int offsetY, int textFlags, int draw);
int __fastcall CreateLayoutButton(const char *app, const char *key, int surface, int id, int style, int flags,
                                  int callback, int owner, MENU_UI_SLOT *slot, UI_2D *menu2d);
int __fastcall ParseControlEntry(const char *app, const char *key, void *out);
int __fastcall CreateLayoutEditBox(const char *app, const char *key, int surface, UI_2D *menu2d, int id, void *desc,
                                   int callback, int owner);

#endif
