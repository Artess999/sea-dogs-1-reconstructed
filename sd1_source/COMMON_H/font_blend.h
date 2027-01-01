#ifndef _FONT_BLEND_H_
#define _FONT_BLEND_H_

#include "d_types.h"

__inline word
BlendFontPixel2x2(word topLeft, word topRight, word bottomLeft, word bottomRight, word fillColor, bool rgb565)
{
    if ((topLeft | topRight | bottomLeft | bottomRight) == 0)
    {
        return 0;
    }
    if (topLeft == 0)
    {
        topLeft = fillColor;
    }
    if (topRight == 0)
    {
        topRight = fillColor;
    }
    if (bottomLeft == 0)
    {
        bottomLeft = fillColor;
    }
    if (bottomRight == 0)
    {
        bottomRight = fillColor;
    }

    unsigned int blueSum = (topLeft & 0x001F) + (topRight & 0x001F) + (bottomLeft & 0x001F) + (bottomRight & 0x001F);
    unsigned int greenMask = rgb565 ? 0x003F : 0x001F;
    unsigned int greenSum = ((topLeft >> 5) & greenMask) + ((topRight >> 5) & greenMask)
                            + ((bottomLeft >> 5) & greenMask) + ((bottomRight >> 5) & greenMask);
    unsigned int redShift = rgb565 ? 11 : 10;
    unsigned int redSum = ((topLeft >> redShift) & 0x001F) + ((topRight >> redShift) & 0x001F)
                          + ((bottomLeft >> redShift) & 0x001F) + ((bottomRight >> redShift) & 0x001F);
    return (word)(((redSum >> 2) << redShift) | ((greenSum >> 2) << 5) | (blueSum >> 2));
}

#endif
