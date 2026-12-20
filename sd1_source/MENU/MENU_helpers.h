#ifndef _MENU_HELPERS_H_
#define _MENU_HELPERS_H_

#include "MENU.h"
#include "api2d.h"
#include "MENU_ui.h"

// 18-byte TGA header at 0x1001CF88. The reference also names its width and
// height fields at +0x0C and +0x0E.
struct MENU_TGA_HEADER
{
    byte idLength;         // +0x00
    byte colorMapType;     // +0x01
    byte imageType;        // +0x02
    byte colorMapSpec[5];  // +0x03 .. +0x07
    word xOrigin;          // +0x08
    word yOrigin;          // +0x0A
    word width;            // +0x0C
    word height;           // +0x0E
    byte pixelDepth;       // +0x10
    byte descriptor;       // +0x11
};

extern MENU_TGA_HEADER g_tgaHeader;

// 0x10011850 .. 0x10012490 free helpers (reference calling conventions).
int __fastcall InitMenuHelpers(API2D *api2d);
void __fastcall SetHelperSurface(dword surface);
void __stdcall SetHelperScale(float sx, float sy);
int __fastcall MenuFileExists(const char *name);
void DrawDraggedImage();
BOOL __fastcall GetMenuCursorPos(POINT *pt);
int __fastcall LoadSuffixedImage(const char *name, const char *suffix, const char *prefix);
void FreeMenuHelpers();
int __fastcall CreateTrackedSurface(RECT *rect);
int __fastcall LoadImageUncached(const char *name, const char *prefix);
int __fastcall LoadImageCached(const char *name, const char *prefix);
const char *__fastcall CopyToken(const char *text, char *out, const char *delim);
void __fastcall ClipRectToScreen(RECT *src, RECT *dst);
void __fastcall ClipRectToBounds(RECT *src, RECT *dst, RECT *bounds);
void __fastcall DrawSurfaceAt(int surface, int x, int y, int flag);
void __fastcall DrawImageAt(int surface, int image, int x, int y, int flag);
void __fastcall DrawImageClipped(int surface, int image, RECT *bounds, int x, int y, int flag);
void __fastcall DrawImageRect(int surface, int image, RECT *rect, int flag);
void __fastcall DrawImageRectOffset(int surface, int image, RECT *rect, int x, int y, int flag);
void __fastcall DrawImageClippedToSurface(int surface, int image, RECT *rect, int, int, int flag);
void __fastcall BlitClipped(int surface, int image, RECT *dst, RECT *src, int flag);
void __fastcall SaveSurfaceAsTga(int surface, const char *filename);
int __fastcall QueryDisplayMode(API2D *api2d);

#endif
