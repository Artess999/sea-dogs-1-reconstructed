#ifndef _UI_TYPES_H_
#define _UI_TYPES_H_

#include <windows.h>
#include "d_types.h"

#define UI_FORMAT_SURFACE_COUNT 4

#define UI_BUTTON_SUFFIX_COUNT 4

#define UI_WIDGET_TEXT_CAPACITY 260
#define UI_FORMAT_TEXT_CAPACITY 256
#define UI_FORMAT_FONT_NAME_CAPACITY 64
#define UI_FORMAT_CAPTION_CAPACITY 128
#define UI_FORMAT_RUN_CAPACITY 128

#define UI_BUTTON_SUFFIX_CAPACITY 20
typedef void(__fastcall *UI_NOTIFY)(void *sender, dword user);

struct TEXT_LINE
{
    const char *start;
    int count;
    int width;
};

struct UI_FORMAT
{
    char text[UI_FORMAT_TEXT_CAPACITY];
    RECT rect;
    int x;
    int y;
    char fontName[UI_FORMAT_FONT_NAME_CAPACITY];
    int fontSize;
    int flags;
    int unk_160[4];
    dword color;
};

class CButton;

struct UI_FORMAT_BLOCK
{
    union
    {
        char text[UI_FORMAT_TEXT_CAPACITY];

        struct
        {
            char caption[UI_FORMAT_CAPTION_CAPACITY];
            char caption2[UI_FORMAT_CAPTION_CAPACITY];
        } button;
    } head;

    char run[UI_FORMAT_RUN_CAPACITY];
    int x;
    int y;
    int unk_188[2];
    int type;
    int surfaces[UI_FORMAT_SURFACE_COUNT];
    byte unk_1A4[0x28];
    CButton *widget;
};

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
