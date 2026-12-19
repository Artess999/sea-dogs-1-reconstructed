// Data owned by the MENU 2D/UI helper range (reference 0x1001CF88).
#include "MENU_helpers.h"

// Reference bytes at 0x1001CF88:
//   00 00 02 00 00 00 00 00  00 00 00 00 00 00 00 00  10 00
// imageType = 2 (uncompressed true-color), pixelDepth = 16, width/height are
// filled in by sub_10012320 before each screenshot write.
MENU_TGA_HEADER unk_1001CF88 =
{
    0, 0, 2, { 0, 0, 0, 0, 0 }, 0, 0, 0, 0, 0x10, 0
};
