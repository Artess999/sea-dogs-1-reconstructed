#ifndef _BYTE_OPS_H_
#define _BYTE_OPS_H_

#include "d_types.h"

__inline byte RotateRightByte(byte value, byte count)
{
    byte shift = (byte)(count & 7);
    if (shift == 0)
    {
        return value;
    }
    return (byte)((value >> shift) | (value << (8 - shift)));
}

#endif
