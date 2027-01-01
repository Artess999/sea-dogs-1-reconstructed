#ifndef _PIXEL_CONVERT_H_
#define _PIXEL_CONVERT_H_

#include "d_types.h"

__inline word ConvertRgb565ToRgb555(word pixel)
{
    return (word)((pixel & 0x001F) | ((pixel >> 1) & 0x7FE0));
}

#endif
