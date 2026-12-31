#ifndef _MENU_HELPERS_H_
#define _MENU_HELPERS_H_

#include "MENU.h"
#include "api2d.h"
#include "MENU_ui.h"

struct MENU_TGA_HEADER
{
    byte idLength;
    byte colorMapType;
    byte imageType;
    byte colorMapSpec[5];
    word xOrigin;
    word yOrigin;
    word width;
    word height;
    byte pixelDepth;
    byte descriptor;
};

extern MENU_TGA_HEADER g_tgaHeader;

int __fastcall InitMenuHelpers(API2D *api2d);
void __fastcall SetHelperSurface(dword surface);
void __stdcall SetHelperScale(float sx, float sy);
int __fastcall MenuFileExists(const char *name);
void DrawDraggedImage();
BOOL __fastcall GetMenuCursorPos(POINT *point);
int __fastcall LoadSuffixedImage(const char *name, const char *suffix, const char *prefix);
void FreeMenuHelpers();
int __fastcall CreateTrackedSurface(RECT *rect);
int __fastcall LoadImageUncached(const char *name, const char *prefix);
int __fastcall LoadImageCached(const char *name, const char *prefix);
const char *__fastcall CopyToken(const char *text, char *out, const char *delim);
void __fastcall ClipRectToScreen(RECT *src, RECT *dst);
void __fastcall ClipRectToBounds(RECT *src, RECT *dst, RECT *bounds);
void __fastcall DrawSurfaceAt(int surface, int x, int y, int blendFlags);
void __fastcall DrawImageAt(int surface, int image, int x, int y, int blendFlags);
void __fastcall DrawImageClipped(int surface, int image, RECT *bounds, int x, int y, int blendFlags);
void __fastcall DrawImageRect(int surface, int image, RECT *rect, int blendFlags);
void __fastcall DrawImageRectOffset(int surface, int image, RECT *rect, int x, int y, int blendFlags);
void __fastcall DrawImageClippedToSurface(int surface, int image, RECT *rect, int, int, int blendFlags);
void __fastcall BlitClipped(int surface, int image, RECT *dst, RECT *src, int blendFlags);
void __fastcall SaveSurfaceAsTga(int surface, const char *filename);
int __fastcall QueryDisplayMode(API2D *api2d);

#endif
