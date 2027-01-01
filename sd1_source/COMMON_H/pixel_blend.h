#ifndef _PIXEL_BLEND_H_
#define _PIXEL_BLEND_H_

#include "d_types.h"
#include "math_utils.h"

__inline word BlendSourcePixelOverRgb555(dword sourcePixel, word destinationPixel)
{
    int alpha = (int)(sourcePixel >> 24);
    if (alpha == 0)
    {
        return destinationPixel;
    }
    float alphaFactor = (float)alpha * 0.0039215689f;
    float invFactor = 1.0f - alphaFactor;
    int red =
        (int)((float)((destinationPixel >> 10) & 0x1F) * invFactor + (float)((sourcePixel >> 19) & 0x1F) * alphaFactor);
    int green =
        (int)((float)((destinationPixel >> 5) & 0x1F) * invFactor + (float)((sourcePixel >> 11) & 0x1F) * alphaFactor);
    int blue = (int)((float)(destinationPixel & 0x1F) * invFactor + (float)((sourcePixel >> 3) & 0x1F) * alphaFactor);
    return (word)(((red << 5) | green) << 5 | blue);
}

__inline word BlendSourcePixelOverRgb565(dword sourcePixel, word destinationPixel)
{
    int alpha = (int)(sourcePixel >> 24);
    if (alpha == 0)
        return destinationPixel;
    const float inverseByteScale = 0.0039215689f;
    double alphaProduct = (double)alpha * (double)inverseByteScale;
    float alphaFactor = (float)alphaProduct;
    float invFactor = (float)(1.0 - alphaProduct);
    int sourceRed = (int)((sourcePixel >> 8) & 0xF800);
    int sourceGreen = (int)((sourcePixel >> 5) & 0x07C0);
    int sourceBlue = (int)((sourcePixel >> 3) & 0x001F);
    int destinationRed = (int)(destinationPixel & 0xF800);
    int destinationGreen = (int)(destinationPixel & 0x07C0);
    int destinationBlue = (int)(destinationPixel & 0x001F);
    int red = RoundToNearestInt((double)destinationRed * invFactor + (double)sourceRed * alphaFactor);
    int green = RoundToNearestInt((double)destinationGreen * invFactor + (double)sourceGreen * alphaFactor);
    int blue = RoundToNearestInt((double)destinationBlue * invFactor + (double)sourceBlue * alphaFactor);
    return (word)((red & 0xF800) | (green & 0x07C0) | (blue & 0x001F));
}

#endif
