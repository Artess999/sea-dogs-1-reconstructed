#include <windows.h>
#include "NAVIGATOR.h"

int NAVIGATOR::ReduceMip(unsigned short *pixels)
{
    int row, col;
    int i, j;
    for (i = 0; i < 65024; i += 256)
    {
        for (j = 0; j < 254; ++j)
        {
            unsigned short *blockTopLeft = pixels + (i + j);
            unsigned short *blockRowPtr = blockTopLeft;
            int block[4];
            for (row = 0; row < 2; ++row)
            {
                unsigned short *pixelPtr = blockRowPtr;
                for (col = 0; col < 2; ++col)
                {
                    block[row * 2 + col] = *pixelPtr++;
                }
                blockRowPtr += 256;
            }
            int r = 0;
            int g = 0;
            int b = 0;
            for (row = 0; row < 2; ++row)
            {
                for (col = 0; col < 2; ++col)
                {
                    int pixel = block[row * 2 + col];
                    b += (pixel >> 11) & 0x1F;
                    g += (pixel >> 5) & 0x3F;
                    r += pixel & 0x1F;
                }
            }
            *blockTopLeft = (unsigned short)((r / 4) | (32 * ((g / 4) | ((b / 4) << 6))));
        }
    }
    return i;
}
