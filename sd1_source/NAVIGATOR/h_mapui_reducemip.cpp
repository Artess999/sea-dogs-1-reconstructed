#include <windows.h>
#include "NAVIGATOR.h"

void NAVIGATOR::ReduceMip(unsigned short *pixels)
{
    int row, col;
    int i, j;
    const int &column = j;
    for (i = 0; i < NAVIGATOR_MAP_REDUCE_EXTENT * NAVIGATOR_MAP_GRID_SIZE; i += NAVIGATOR_MAP_GRID_SIZE)
    {
        for (j = 0; j < NAVIGATOR_MAP_REDUCE_EXTENT; ++j)
        {
            int block[4];
            for (row = 0; row < 2; ++row)
            {
                for (col = 0; col < 2; ++col)
                {
                    block[row * 2 + col] = pixels[(i + column) + col + row * NAVIGATOR_MAP_GRID_SIZE];
                }
            }
            int red = 0;
            int green = 0;
            int blue = 0;
            for (row = 0; row < 2; ++row)
            {
                for (col = 0; col < 2; ++col)
                {
                    int pixel = block[row * 2 + col];
                    blue += (pixel >> 11) & 0x1F;
                    green += (pixel >> 5) & 0x3F;
                    red += pixel & 0x1F;
                }
            }
            pixels[i + column] = (unsigned short)((red / 4) | (32 * ((green / 4) | ((blue / 4) << 6))));
        }
    }
}
