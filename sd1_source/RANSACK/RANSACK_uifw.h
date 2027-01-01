#ifndef _RANSACK_UIFW_H_
#define _RANSACK_UIFW_H_

#include "RANSACK.h"
#include "RANSACK_path.h"
#include "RANSACK_2d.h"
#include "RANSACK_widget.h"
#include "ui_types.h"

class UI_DIALOG_WINDOW;

void __fastcall RansackFillRect(int image, int fillType, int left, int top, int right, int bottom, RECT *out);

extern char RansackButtonSuffixes[UI_BUTTON_SUFFIX_COUNT][UI_BUTTON_SUFFIX_CAPACITY];

int __fastcall RansackLayoutPositions(const char *layout, RECT *rect, int *xOut, int *yOut);

int __fastcall RansackParseFormat(const char *app, const char *key, int surface, void *out);

int __fastcall RansackCreateText(const char *app, const char *key, int surface, int tag, int callback, int owner,
                                 UI_2D *r2d);

int __fastcall RansackParseFormatEx(const char *app, const char *key, int surface, void *out, int offsetX, int offsetY,
                                    int flags, int draw);

int __fastcall RansackCreateButton(const char *app, const char *key, int surface, int id, int style, int widgetFlags,
                                   int callback, int owner, void *slot, UI_2D *r2d);

int __fastcall RansackDrawTextBlock(CEdit *panel, UI_DIALOG_WINDOW *window);

int __fastcall RansackCreateTextBox(const char *app, const char *key, void *surface, UI_2D *r2d, int id, void *desc,
                                    int callback, int owner);

#endif
