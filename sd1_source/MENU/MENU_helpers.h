#ifndef _MENU_HELPERS_H_
#define _MENU_HELPERS_H_

#include "MENU.h"
#include "api2d.h"
#include "MENU_ui.h"

// 18-byte TGA header at 0x1001CF88. The reference also names its width and
// height fields word_1001CF94 and word_1001CF96.
struct MENU_TGA_HEADER
{
    byte  idLength;         // +0x00
    byte  colorMapType;     // +0x01
    byte  imageType;        // +0x02
    byte  colorMapSpec[5];  // +0x03 .. +0x07
    word  xOrigin;          // +0x08
    word  yOrigin;          // +0x0A
    word  width;            // +0x0C (reference word_1001CF94)
    word  height;           // +0x0E (reference word_1001CF96)
    byte  pixelDepth;       // +0x10
    byte  descriptor;       // +0x11
};

extern MENU_TGA_HEADER unk_1001CF88;

#define word_1001CF94 unk_1001CF88.width
#define word_1001CF96 unk_1001CF88.height

// 0x10011850 .. 0x10012490 free helpers (reference calling conventions).
int __fastcall sub_10011850(API2D * api2d);
void __fastcall sub_10011870(dword surface);
void __stdcall sub_10011880(float sx, float sy);
int __fastcall sub_100118A0(const char * name);
void sub_100118D0();
BOOL __fastcall sub_10011960(POINT * pt);
int __fastcall sub_10011970(const char * name, const char * suffix,
                            const char * prefix);
void sub_10011A10();
int __fastcall sub_10011A70(RECT * rect);
int __fastcall sub_10011AA0(const char * name, const char * prefix);
int __fastcall sub_10011B50(const char * name, const char * prefix);
const char * __fastcall sub_10011CA0(const char * text, char * out,
                                     const char * delim);
void __fastcall sub_10011D00(RECT * src, RECT * dst);
void __fastcall sub_10011E50(RECT * src, RECT * dst, RECT * bounds);
void __fastcall sub_10011FD0(int surface, int x, int y, int flag);
void __fastcall sub_10012060(int surface, int image, int x, int y, int flag);
void __fastcall sub_100120F0(int surface, int image, RECT * bounds,
                             int x, int y, int flag);
void __fastcall sub_10012180(int surface, int image, RECT * rect, int flag);
void __fastcall sub_100121E0(int surface, int image, RECT * rect,
                             int x, int y, int flag);
void __fastcall sub_10012240(int surface, int image, RECT * rect,
                             int a4, int a5, int flag);
void __fastcall sub_100122E0(int surface, int image, RECT * dst, RECT * src,
                             int flag);
void __fastcall sub_10012320(int surface, const char * filename);
int __fastcall sub_10012490(API2D * api2d);

#endif
