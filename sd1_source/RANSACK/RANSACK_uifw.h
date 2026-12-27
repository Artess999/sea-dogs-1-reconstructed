#ifndef _RANSACK_UIFW_H_
#define _RANSACK_UIFW_H_

#include "RANSACK.h"
#include "RANSACK_path.h"
#include "RANSACK_2d.h"
#include "RANSACK_widget.h"
#include "ui_types.h"

class RansackWindow;

// 0x10002A20, implemented in b_layout.cpp.
void __fastcall RansackFillRect(int image, int id, int left, int top, int right, int bottom, RECT *out);

// ---------------------------------------------------------------------------
// 464-byte (0x1D0) UI descriptors use the shared UI_FORMAT_BLOCK layout from
// ui_types.h.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 372-byte (0x174) extended text layout descriptor used by 0x10003970.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Output descriptor written by 0x100049E0 (RansackCreateTextBox).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Typed views for state fields in CControl/CEdit and
// CButton that are not named by RANSACK_widget.h.
// ---------------------------------------------------------------------------

// "-nor", "-hi", "-down", "-dis" (20-byte rows as in the reference .data
// block at 0x100181C0; only g_strButtonSuffixNormal is exported by RANSACK_strings.h).
extern char RansackButtonSuffixes[4][20];

// 0x10002FB0
int __fastcall RansackLayoutPositions(const char *layout, RECT *rect, int *xOut, int *yOut);

// 0x100031E0
int __fastcall RansackParseFormat(const char *app, const char *key, int surface, void *out);

// 0x100035F0
int __fastcall RansackCreateText(const char *app, const char *key, int surface, int tag, int callback, int owner,
                                 Ransack2D *r2d);

// 0x10003970
int __fastcall RansackParseFormatEx(const char *app, const char *key, int surface, void *out, int offsetX, int offsetY,
                                    int flags, int draw);

// 0x10003E40
int __fastcall RansackCreateButton(const char *app, const char *key, int surface, int id, int style, int widgetFlags,
                                   int callback, int owner, void *slot, Ransack2D *r2d);

// 0x10004610
int __fastcall RansackDrawTextBlock(CEdit *panel, RansackWindow *window);

// 0x100049E0
int __fastcall RansackCreateTextBox(const char *app, const char *key, void *surface, Ransack2D *r2d, int id, void *desc,
                                    int callback, int owner);

#endif
