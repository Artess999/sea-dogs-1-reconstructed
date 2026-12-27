#ifndef _UI_TYPES_H_
#define _UI_TYPES_H_

#include <windows.h>
#include "d_types.h"

// UI notification callback shared by the UI controls and the introduction text box.
typedef void(__fastcall *UI_NOTIFY)(void *sender, dword user);

// One wrapped text line shared by the in-game UI controls.
struct TEXT_LINE
{
    const char *start;
    int count;
    int width;
};

// Extended line descriptor used by MENU/RANSACK/TOWN screen layouts.
struct UI_FORMAT
{
    char text[0x100];
    RECT rect;
    int x;
    int y;
    char fontName[0x40];
    int fontSize;
    int flags;
    int unk_160[4];
    dword color;
};

// 0x1D0-byte descriptor block used while parsing a UI layout (MAP/MENU).
struct UI_FORMAT_BLOCK
{
    union
    {
        char text[0x100];

        struct
        {
            char caption[0x80];
            char caption2[0x80];
        } button;
    } head;

    char run[0x80];
    int x;
    int y;
    int unk_188[2];
    int type;
    dword surfaces[4];
    byte unk_1A4[0x28];
    void *widget;
};

struct UI_TEXT_PANEL_STATE
{
    byte pad_000[0x2C];
    dword color;
    dword shadowColor;
};

struct UI_BUTTON_STATE
{
    byte pad_000[0x34];
    dword colors[4];
    byte pad_044[0x10];
    dword surfaces[4];
};

// Output descriptor written by the RANSACK/TOWN edit-box layout helpers.
struct UI_EDITBOX_LAYOUT
{
    int unk_00;
    int xPos;
    int yPos;
    int xPos2;
    int bottom;
    int xPos3;
    int top;
    int unk_1C[12];
    int height;
};

#endif
