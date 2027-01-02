#ifndef _TEXTURE_CAPACITY_H_
#define _TEXTURE_CAPACITY_H_

#include "d_types.h"

inline dword ComputeTextureMipChainCapacity(dword width, dword height, dword mipCount)
{
    if (width == 0 || height == 0 || mipCount == 0)
    {
        return 0;
    }

    dword capacity = 0;
    for (dword mipLevel = 0; mipLevel < mipCount && width > 0 && height > 0; ++mipLevel)
    {
        if (width > 0xFFFFFFFFu / height)
        {
            return 0;
        }
        dword levelPixels = width * height;
        if (levelPixels > 0xFFFFFFFFu / sizeof(word))
        {
            return 0;
        }
        dword levelBytes = levelPixels * sizeof(word);
        if (levelBytes > 0xFFFFFFFFu - capacity)
        {
            return 0;
        }
        capacity += levelBytes;
        width >>= 1;
        height >>= 1;
    }
    return capacity;
}

#endif
