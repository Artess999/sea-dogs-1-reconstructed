#ifndef _RANSACK_UIFW_H_
#define _RANSACK_UIFW_H_

#include "RANSACK.h"
#include "RANSACK_path.h"
#include "RANSACK_2d.h"
#include "RANSACK_widget.h"

class RansackWindow;

// 0x10002A20, implemented in b_layout.cpp.
void __fastcall RansackFillRect(int image, int id, int left, int top,
                                int right, int bottom, RECT * out);

// ---------------------------------------------------------------------------
// 464-byte (0x1D0) UI descriptor used by 0x100031E0 (text/format) and
// 0x10003E40 (dialog button slot).
//
// The first 0x100 bytes are a character buffer.  0x100031E0 treats them as a
// single text/printf-format string; 0x10003E40 uses the first 0x80 bytes as
// the button caption ("txt") and the second 0x80 bytes as "txt1".
//
// The fields at +0x180..+0x1D0 are shared by both parsers.  The callback
// pointer passed to RANSACK_NOTIFY is the RansackButton returned by
// Ransack2D::CreateButton (stored here at +0x1CC), whose base RansackControl
// fields at +0x0C/+0x10/+0x1C/+0x20/+0x24 hold the rect origin, id, state and
// pressed flag used by the button callbacks.
// ---------------------------------------------------------------------------
struct RANSACK_UI_FORMAT
{
    union
    {
        char text[0x100];       // +0x000 .. +0x0FF
        struct
        {
            char caption[0x80]; // +0x000 .. +0x07F
            char caption2[0x80];// +0x080 .. +0x0FF
        } button;
    } head;
    char  run[0x80];            // +0x100 .. +0x17F lowercased "run"
    int   x;                    // +0x180 layout X offset
    int   y;                    // +0x184 layout Y offset
    int   unk_188[2];           // +0x188 .. +0x18F
    int   type;                 // +0x190 button/icon type (-1 default in CreateButton)
    dword surfaces[4];          // +0x194 .. +0x1A3 (10003E40: 4 state surfaces)
    byte  unk_1A4[0x28];        // +0x1A4 .. +0x1CB
    RansackButton * widget;     // +0x1CC RansackButton created for a button slot
};

// ---------------------------------------------------------------------------
// 372-byte (0x174) extended text layout descriptor used by 0x10003970.
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// Output descriptor written by 0x100049E0 (RansackCreateTextBox).
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// Typed views for state fields in RansackControl/RansackTextPanel and
// RansackButton that are not named by RANSACK_widget.h.
// ---------------------------------------------------------------------------




// "-nor", "-hi", "-down", "-dis" (20-byte rows as in the reference .data
// block at 0x100181C0; only aNor is exported by RANSACK_strings.h).
extern char RansackButtonSuffixes[4][20];

// 0x10002FB0
int __fastcall RansackLayoutPositions(const char * layout, RECT * rect,
                                      int * xOut, int * yOut);

// 0x100031E0
int __fastcall RansackParseFormat(const char * app, const char * key,
                                  int surface, void * out);

// 0x100035F0
int __fastcall RansackCreateText(const char * app, const char * key,
                                 int surface, int a4, int callback, int owner,
                                 Ransack2D * r2d);

// 0x10003970
int __fastcall RansackParseFormatEx(const char * app, const char * key,
                                    int a3, void * out, int a5, int a6,
                                    int a7, int a8);

// 0x10003E40
int __fastcall RansackCreateButton(const char * app, const char * key,
                                   int surface, int a4, int a5, int a6,
                                   int callback, int owner, void * slot,
                                   Ransack2D * r2d);

// 0x10004610
int __fastcall RansackDrawTextBlock(RansackTextPanel * panel,
                                    RansackWindow * window);

// 0x100049E0
int __fastcall RansackCreateTextBox(const char * app, const char * key,
                                    void * surface, Ransack2D * r2d, int a5,
                                    void * desc, int callback, int owner);

#endif
