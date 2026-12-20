#include <math.h>
#include "g_view.h"
#include "g04_common.h"

// ---------------------------------------------------------------------------
// Engine renderer / sprite / texture methods (0x40A000..0x40C2C0).
// ---------------------------------------------------------------------------

static word G04_ReadU16(const byte *data)
{
    return (word)(data[0] | (data[1] << 8));
}

static dword G04_ReadU32(const byte *data)
{
    return (dword)data[0] | ((dword)data[1] << 8) | ((dword)data[2] << 16) | ((dword)data[3] << 24);
}

BOOL CALLBACK G04_DDrawEnumCallback(GUID *lpGUID, LPSTR lpDescription, LPSTR lpDriverName, LPVOID lpContext)
{
    ENGINE_CONTEXT *ctx = ViewAs<ENGINE_CONTEXT>(lpContext);
    if (ctx->m_deviceCount != 0)
    {
        GUID *dst = &ctx->m_deviceGuids[ctx->m_deviceCount];
        *dst = *lpGUID;
    }
    if (ctx->m_deviceNames != 0)
    {
        strcpy(ctx->m_deviceNames + 0x100 * ctx->m_deviceCount, lpDescription);
    }
    ctx->m_deviceCount++;
    return 1;
}

int ENGINE_CONTEXT::EnumerateDisplayDevices(char *namesBuffer)
{
    m_deviceCount = 0;
    m_deviceNames = namesBuffer;
    if (DirectDrawEnumerateA(G04_DDrawEnumCallback, this) != 0)
        return -1;
    return m_deviceCount;
}

int ENGINE_CONTEXT::ClearViewport()
{
    if (m_surface0->IsLost() == DDERR_SURFACELOST || m_surface2->IsLost() == DDERR_SURFACELOST
        || m_surface1->IsLost() == DDERR_SURFACELOST)
    {
        m_surface0->Restore();
        m_surface1->Restore();
        m_surface2->Restore();
    }
    D3DRECT rect;
    rect.x1 = 0;
    rect.y1 = 0;
    rect.x2 = m_width;
    rect.y2 = m_height;
    return m_viewport->Clear2(1, &rect, 3, 0, 0, 0);
}

char *ENGINE_CONTEXT::BeginFrame()
{
    if (m_surface0->IsLost() == DDERR_SURFACELOST || m_surface2->IsLost() == DDERR_SURFACELOST)
    {
        m_surface0->Restore();
        m_surface2->Restore();
    }

    D3DRECT rect;
    rect.x1 = 0;
    rect.y1 = 0;
    rect.x2 = m_width;
    rect.y2 = m_height;
    HRESULT hr = m_viewport->Clear2(1, &rect, 2, 0, 0, 0);
    if (hr != 0)
        return D3DErrorMessage(hr);

    DWORD state = 0;
    m_device->GetRenderState((D3DRENDERSTATETYPE)8, &state);
    if (state != 3 || (m_flags & 2) == 0)
    {
        DDBLTFX fx;
        fx.dwSize = sizeof(DDBLTFX);
        fx.dwFillColor = 0;
        m_surface1->Blt(0, 0, 0, 0x1000400, &fx);
    }

    if (m_device->BeginScene() == 0)
    {
        ViewAs<ENGINE_CONTEXT>(this)->ReleaseLostTextures();
        m_renderCounter = 0;
        g_accumulatedArea = 0.0f;
    }
    return 0;
}

int ENGINE_CONTEXT::EndScene()
{
    return m_device->EndScene();
}

void ENGINE_CONTEXT::FlipFrame()
{
    if (m_device->EndScene() != 0)
        return;

    ViewAs<ENGINE_CONTEXT>(this)->UpdateTextureCache();
    g_depthFogScale = m_unk_9C4AC;
    if ((m_flags & 1) == 0)
    {
        m_surface0->Flip(0, 1);
    }
    else
    {
        RECT rect;
        rect.left = 0;
        rect.top = 0;
        rect.right = m_width;
        rect.bottom = m_height;
        m_surface0->Blt(&rect, m_surface1, &rect, 0x1000000, 0);
    }
}

void ENGINE_CONTEXT::FlipFrameSimple()
{
    if ((m_flags & 1) == 0)
    {
        m_surface0->Flip(0, 1);
    }
    else
    {
        RECT rect;
        rect.left = 0;
        rect.top = 0;
        rect.right = m_width;
        rect.bottom = m_height;
        m_surface0->Blt(&rect, m_surface1, &rect, 0x1000000, 0);
    }
}

char *ENGINE_CONTEXT::LoadSprite(int *outIndex, const char *fileName)
{
    g_server.NotifyExclusiveLayer();

    int index = 0;
    while (index < 0x400 && m_sprites[index] != 0)
        ++index;
    if (index == 0x400)
    {
        if (outIndex != 0)
            *outIndex = -1234;
        return g_strEngineErrorMaxSprites;
    }

    m_spriteFlags[index] = 0;
    DDPIXELFORMAT ddpf;
    ddpf.dwSize = sizeof(DDPIXELFORMAT);
    ddpf.dwFlags = 0x40;
    HRESULT hr = m_surface0->GetPixelFormat(&ddpf);
    if (hr != 0)
        return DirectDrawErrorMessage(hr);

    char fullName[260];
    strcpy(fullName, g_strResourceImagesDirG04);
    strcat(fullName, fileName);
    HANDLE hFile = CreateFileA(fullName, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        strcpy(g_localErrorText, g_strCannotOpenTgaFile);
        strcat(g_localErrorText, fullName);
        return g_localErrorText;
    }

    byte header[18];
    DWORD read;
    ReadFile(hFile, header, 0x12, &read, 0);
    word width = G04_ReadU16(header + 12);
    word height = G04_ReadU16(header + 14);
    byte depth = header[16];

    if (depth == 0x20)
    {
        int pixelCount = width * height;
        byte *pixels = (byte *)operator new(4 * pixelCount);
        m_sprites[index] = pixels;
        if (height > 0)
        {
            byte *row = pixels + 4 * width * (height - 1);
            for (int y = 0; y < height; ++y)
            {
                ReadFile(hFile, row, 4 * width, &read, 0);
                row -= 4 * width;
            }
        }
        CloseHandle(hFile);
        m_spriteFlags[index] |= 1;
        m_spriteHeights[index] = height;
        m_spriteWidths[index] = width;
        *outIndex = index;
        return 0;
    }

    if (depth == 0x10 || depth == 0x08)
    {
        DDSURFACEDESC2 desc;
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(DDSURFACEDESC2);
        desc.dwFlags = 0x1007;
        desc.dwHeight = height;
        desc.dwWidth = width;
        desc.ddpfPixelFormat = ddpf;
        desc.ddsCaps.dwCaps = 0x840;
        hr = m_ddraw->CreateSurface(&desc, (LPDIRECTDRAWSURFACE4 *)&m_sprites[index], 0);
        if (hr != 0)
            return DirectDrawErrorMessage(hr);

        IDirectDrawSurface7 *surface = (IDirectDrawSurface7 *)m_sprites[index];
        hr = surface->Lock(0, &desc, 1, 0);
        if (hr != 0)
            return DirectDrawErrorMessage(hr);

        byte palette[768];
        byte *temp8 = 0;
        byte *temp16 = 0;
        if (depth == 0x08)
        {
            temp8 = (byte *)malloc(width * height);
            word origin = G04_ReadU16(header + 3);
            word cmapLength = G04_ReadU16(header + 5);
            ReadFile(hFile, palette + 3 * origin, 3 * cmapLength, &read, 0);
            ReadFile(hFile, temp8, width * height, &read, 0);
        }
        if (depth == 0x10)
        {
            temp16 = (byte *)malloc(2 * width * height);
            ReadFile(hFile, temp16, 2 * width * height, &read, 0);
        }

        WORD *dst = (WORD *)desc.lpSurface;
        int pitch = desc.lPitch / 2;
        bool is555 = (ddpf.dwGBitMask == 0x3E0);

        if (depth == 0x10)
        {
            WORD *src = (WORD *)temp16;
            for (int y = 0; y < height; ++y)
            {
                for (int x = 0; x < width; ++x)
                {
                    WORD pixelValue = src[(height - y - 1) * width + x];
                    if (!is555)
                        pixelValue = (WORD)((pixelValue & 0x1F) | (2 * (pixelValue & 0xFFE0)));
                    dst[y * pitch + x] = pixelValue;
                }
            }
            free(temp16);
        }
        else
        {
            byte *src = temp8;
            for (int y = 0; y < height; ++y)
            {
                for (int x = 0; x < width; ++x)
                {
                    byte idx = src[(height - y - 1) * width + x];
                    WORD pixelValue =
                        (WORD)((palette[3 * idx] >> 3)
                               + 4 * ((palette[3 * idx + 1] & 0xF8) + 32 * (palette[3 * idx + 2] & 0xF8)));
                    if (!is555)
                        pixelValue = (WORD)((pixelValue & 0x1F) | (2 * (pixelValue & 0xFFE0)));
                    dst[y * pitch + x] = pixelValue;
                }
            }
            free(temp8);
        }

        surface->Unlock(0);
        CloseHandle(hFile);
        DDCOLORKEY colorKey;
        colorKey.dwColorSpaceLowValue = 0;
        colorKey.dwColorSpaceHighValue = 0;
        hr = surface->SetColorKey(8, &colorKey);
        if (hr != 0)
            return DirectDrawErrorMessage(hr);
        *outIndex = index;
        return 0;
    }

    strcpy(g_localErrorText, fullName);
    strcat(g_localErrorText, g_strFileIsNot16Bit);
    return g_localErrorText;
}

char *ENGINE_CONTEXT::CreateSprite(int *outIndex, const RECT *rect)
{
    g_server.NotifyExclusiveLayer();

    int index = 0;
    while (index < 0x400 && m_sprites[index] != 0)
        ++index;
    if (index == 0x400)
    {
        if (outIndex != 0)
            *outIndex = -1234;
        return g_strEngineErrorMaxSpritesAlt;
    }

    DDPIXELFORMAT ddpf;
    ddpf.dwSize = sizeof(DDPIXELFORMAT);
    ddpf.dwFlags = 0x40;
    HRESULT hr = m_surface0->GetPixelFormat(&ddpf);
    if (hr != 0)
        return DirectDrawErrorMessage(hr);

    DDSURFACEDESC2 desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(DDSURFACEDESC2);
    desc.dwFlags = 0x1007;
    desc.dwHeight = rect->bottom;
    desc.dwWidth = rect->right;
    desc.ddpfPixelFormat = ddpf;
    desc.ddsCaps.dwCaps = 0x840;
    hr = m_ddraw->CreateSurface(&desc, (LPDIRECTDRAWSURFACE4 *)&m_sprites[index], 0);
    if (hr != 0)
        return DirectDrawErrorMessage(hr);

    IDirectDrawSurface7 *surface = (IDirectDrawSurface7 *)m_sprites[index];
    DDCOLORKEY colorKey;
    colorKey.dwColorSpaceLowValue = 0;
    colorKey.dwColorSpaceHighValue = 0;
    hr = surface->SetColorKey(8, &colorKey);
    if (hr != 0)
        return DirectDrawErrorMessage(hr);

    m_spriteFlags[index] = 0;
    *outIndex = index;
    return 0;
}

void ENGINE_CONTEXT::SetSpriteSystemLocked(int index, int locked)
{
    if (index < 0 || index >= 0x400)
        return;
    if (m_sprites[index] == 0)
        return;
    if (locked != 0)
        m_spriteFlags[index] |= 2;
    else
        m_spriteFlags[index] &= ~2u;
}

void ENGINE_CONTEXT::ReleaseSprite(int index)
{
    if (index < 0 || index >= 0x400)
        return;
    if (m_sprites[index] == 0)
        return;
    if ((m_spriteFlags[index] & 2) != 0)
        throw (char *)g_strAttemptReleaseSystemLockedSprite;
    if (m_spriteFlags[index] == 0)
    {
        IDirectDrawSurface7 *surface = (IDirectDrawSurface7 *)m_sprites[index];
        surface->Release();
    }
    else
    {
        operator delete(m_sprites[index]);
    }
    m_sprites[index] = 0;
}

RECT *ENGINE_CONTEXT::GetSpriteRect(int index, RECT *outRect)
{
    if (index >= 0 && index < 0x400 && m_sprites[index] != 0)
    {
        if ((m_spriteFlags[index] & 1) != 0)
        {
            outRect->left = 0;
            outRect->top = 0;
            outRect->right = m_spriteWidths[index];
            outRect->bottom = m_spriteHeights[index];
            return outRect;
        }
        DDSURFACEDESC2 desc;
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(DDSURFACEDESC2);
        IDirectDrawSurface7 *surface = (IDirectDrawSurface7 *)m_sprites[index];
        surface->GetSurfaceDesc(&desc);
        outRect->left = 0;
        outRect->top = 0;
        outRect->right = desc.dwWidth;
        outRect->bottom = desc.dwHeight;
        return outRect;
    }
    outRect->left = 0;
    outRect->top = 0;
    outRect->right = 1;
    outRect->bottom = 1;
    return outRect;
}

int ENGINE_CONTEXT::GetSpriteLineSize(int index)
{
    if (index < 0 || index >= 0x400)
        return 0;
    if (m_sprites[index] == 0)
        return 0;
    if ((m_spriteFlags[index] & 1) != 0)
        return (int)m_spriteWidths[index];
    DDSURFACEDESC2 desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(DDSURFACEDESC2);
    IDirectDrawSurface7 *surface = (IDirectDrawSurface7 *)m_sprites[index];
    surface->GetSurfaceDesc(&desc);
    return desc.lPitch;
}

void ENGINE_CONTEXT::DrawSpriteProjected(int index, float leftFrac, float topFrac, float rightFrac, int flags)
{
    if (index < 0 || index >= 0x400)
        return;
    if (m_sprites[index] == 0)
        return;

    if ((m_spriteFlags[index] & 1) != 0)
    {
        RECT srcRect;
        RECT destRect;
        BlendRawSprite(-1, index, &srcRect, &destRect);
        return;
    }

    DDSURFACEDESC2 desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(DDSURFACEDESC2);
    IDirectDrawSurface7 *sourceSurface = (IDirectDrawSurface7 *)m_sprites[index];
    sourceSurface->GetSurfaceDesc(&desc);

    int left = (int)((float)m_width * leftFrac);
    int top = (int)((float)m_height * topFrac);
    float span = (float)m_width * (rightFrac - leftFrac);
    int right = (int)span + left;
    int bottom = top + (int)((double)desc.dwHeight * (double)span / (double)desc.dwWidth);

    RECT srcRect;
    srcRect.left = 0;
    srcRect.top = 0;
    srcRect.right = desc.dwWidth;
    srcRect.bottom = desc.dwHeight;
    RECT destRect;
    destRect.left = left;
    destRect.top = top;
    destRect.right = right;
    destRect.bottom = bottom;

    dword bltFlags = 0;
    if ((flags & 1) != 0)
        bltFlags = 0x8000;
    bltFlags |= 0x1000000;
    m_surface1->Blt(&destRect, sourceSurface, &srcRect, bltFlags, 0);
}

void ENGINE_CONTEXT::DrawSpriteBlend(int destId, int srcId, RECT *destRect, RECT *srcRect, int flags)
{
    if (destId >= 0x400)
        return;
    if (destId >= 0 && m_sprites[destId] == 0)
        return;
    if (srcId >= 0x400)
        return;
    if (srcId >= 0 && m_sprites[srcId] == 0)
        return;

    IDirectDrawSurface7 *srcSurface;
    if (srcId >= 0)
        srcSurface = (IDirectDrawSurface7 *)m_sprites[srcId];
    else if (srcId == -1)
        srcSurface = m_surface0;
    else if (srcId == -2)
        srcSurface = m_surface1;
    else
        srcSurface = (IDirectDrawSurface7 *)srcRect;

    IDirectDrawSurface7 *destSurface;
    if (destId >= 0)
        destSurface = (IDirectDrawSurface7 *)m_sprites[destId];
    else if (destId == -1)
        destSurface = m_surface0;
    else if (destId == -2)
        destSurface = m_surface1;
    else
        destSurface = (IDirectDrawSurface7 *)srcRect;

    dword bltFlags = 0;
    if ((flags & 1) != 0)
        bltFlags = 0x8000;

    if (srcId >= 0 && (m_spriteFlags[srcId] & 1) != 0)
    {
        BlendRawSprite(destId, srcId, srcRect, destRect);
        return;
    }

    destSurface->Blt(destRect, srcSurface, srcRect, bltFlags | 0x1000000, 0);
}

void ENGINE_CONTEXT::DrawSpriteClipped(int srcId, RECT *destRect, RECT *srcRect, dword flags)
{
    if (srcId < 0 || srcId >= 0x400 || m_sprites[srcId] == 0)
        return;

    if ((m_spriteFlags[srcId] & 1) != 0)
    {
        BlendRawSprite(-2, srcId, srcRect, destRect);
        return;
    }

    DDSURFACEDESC2 desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(DDSURFACEDESC2);
    IDirectDrawSurface7 *sourceSurface = (IDirectDrawSurface7 *)m_sprites[srcId];
    sourceSurface->GetSurfaceDesc(&desc);

    RECT srcCopy = *srcRect;
    RECT dstCopy = *destRect;

    if (dstCopy.right >= m_width)
    {
        int delta = dstCopy.right - m_width;
        dstCopy.right = m_width;
        srcCopy.right -= delta;
    }
    if (dstCopy.left < 0)
    {
        int delta = dstCopy.left;
        dstCopy.left = 0;
        srcCopy.left -= delta;
    }
    if (dstCopy.bottom >= m_height)
    {
        int delta = dstCopy.bottom - m_height;
        dstCopy.bottom = m_height;
        srcCopy.bottom -= delta;
    }
    if (dstCopy.top < 0)
    {
        int delta = dstCopy.top;
        dstCopy.top = 0;
        srcCopy.top -= delta;
    }

    dword bltFlags;
    if ((flags & 1) != 0)
        bltFlags = 0x8000;
    else
        bltFlags = flags;
    bltFlags |= 0x1000000;

    m_surface1->Blt(&dstCopy, sourceSurface, &srcCopy, bltFlags, 0);
}

void ENGINE_CONTEXT::BlendRawSprite(int destId, int srcId, RECT *srcRect, RECT *destRect)
{
    if (destId >= 0 && (m_spriteFlags[destId] & 1) != 0)
        return;

    int dstW = destRect->right - destRect->left;
    if (dstW <= 0)
        return;
    int dstH = destRect->bottom - destRect->top;
    int srcW = srcRect->right - srcRect->left;
    int srcH = srcRect->bottom - srcRect->top;
    float scaleX = (float)srcW / (float)dstW;
    float scaleY = (float)srcH / (float)dstH;

    DWORD *sourceData = (DWORD *)m_sprites[srcId];

    DDSURFACEDESC2 desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(DDSURFACEDESC2);

    IDirectDrawSurface7 *target;
    if (destId == -1)
        target = m_surface1;
    else if (destId == -2)
        target = m_surface0;
    else
        target = (IDirectDrawSurface7 *)m_sprites[destId];

    if (target->Lock(0, &desc, 1, 0) != 0)
        return;

    WORD *targetBase = (WORD *)desc.lpSurface;
    int pitch = desc.lPitch / 2;
    int srcSpriteWidth = (int)m_spriteWidths[srcId];

    if (srcW == dstW && srcH == dstH)
    {
        if (m_unk_9C370 != 0)
        {
            for (int y = 0; y < dstH; ++y)
            {
                DWORD *srcRow = sourceData + (srcRect->top + y) * srcSpriteWidth + srcRect->left;
                WORD *dstRow = targetBase + (destRect->top + y) * pitch + destRect->left;
                for (int x = 0; x < dstW; ++x)
                {
                    DWORD srcPixel = srcRow[x];
                    int alpha = (int)(srcPixel >> 24);
                    if (alpha != 0)
                    {
                        WORD dstPixel = dstRow[x];
                        float alphaFactor = (float)alpha * 0.0039215689f;
                        float invFactor = 1.0f - alphaFactor;
                        int red = (int)((float)(dstPixel & 0xF800) * invFactor
                                        + (float)((srcPixel >> 8) & 0xF800) * alphaFactor);
                        int green = (int)((float)(dstPixel & 0x07C0) * invFactor
                                          + (float)((srcPixel >> 5) & 0x07C0) * alphaFactor);
                        int blue = (int)((float)(dstPixel & 0x001F) * invFactor
                                         + (float)((srcPixel >> 3) & 0x001F) * alphaFactor);
                        dstRow[x] = (WORD)((red & 0xF800) | (green & 0x07C0) | (blue & 0x001F));
                    }
                }
            }
        }
        else
        {
            for (int y = 0; y < dstH; ++y)
            {
                DWORD *srcRow = sourceData + (srcRect->top + y) * srcSpriteWidth + srcRect->left;
                WORD *dstRow = targetBase + (destRect->top + y) * pitch + destRect->left;
                for (int x = 0; x < dstW; ++x)
                {
                    DWORD srcPixel = srcRow[x];
                    WORD dstPixel = dstRow[x];
                    int alpha = (int)(srcPixel >> 24);
                    int invFactor = 255 - alpha;
                    int red = (int)((double)(((int)(dstPixel >> 10) & 0x1F) * invFactor) * 0.003921568627451
                                    + (double)(((int)(srcPixel >> 19) & 0x1F) * alpha));
                    int green = (int)((double)(((int)(dstPixel >> 5) & 0x1F) * invFactor) * 0.003921568627451
                                      + (double)(((int)(srcPixel >> 11) & 0x1F) * alpha));
                    int blue = (int)((double)(((int)dstPixel & 0x1F) * invFactor) * 0.003921568627451
                                     + (double)(((int)(srcPixel >> 3) & 0x1F) * alpha));
                    dstRow[x] = (WORD)(((red << 5) | green) << 5 | blue);
                }
            }
        }
    }
    else
    {
        if (m_unk_9C370 != 0)
        {
            for (int y = 0; y < dstH; ++y)
            {
                int srcY = (int)((float)y * scaleY);
                DWORD *srcRow = sourceData + srcY * srcSpriteWidth;
                WORD *dstRow = targetBase + destRect->top * pitch + y * pitch + destRect->left;
                for (int x = 0; x < dstW; ++x)
                {
                    int srcX = (int)((float)x * scaleX);
                    DWORD srcPixel = srcRow[srcX];
                    WORD dstPixel = dstRow[x];
                    float alphaFactor = TruncToFloat(srcPixel >> 24) * 0.0039215689f;
                    float invFactor = 1.0f - alphaFactor;
                    int red = (int)((float)(((int)dstPixel >> 11) & 0x1F) * invFactor
                                    + (float)(((int)srcPixel >> 19) & 0x1F) * alphaFactor);
                    int green = (int)((float)(((int)dstPixel >> 6) & 0x1F) * invFactor
                                      + (float)(((int)srcPixel >> 11) & 0x1F) * alphaFactor);
                    int blue = (int)((float)((int)dstPixel & 0x1F) * invFactor
                                     + (float)(((int)srcPixel >> 3) & 0x1F) * alphaFactor);
                    dstRow[x] = (WORD)(((red << 5) | green) << 6 | blue);
                }
            }
        }
        else
        {
            for (int y = 0; y < dstH; ++y)
            {
                int srcY = (int)((float)y * scaleY);
                DWORD *srcRow = sourceData + srcY * srcSpriteWidth;
                WORD *dstRow = targetBase + destRect->top * pitch + y * pitch + destRect->left;
                for (int x = 0; x < dstW; ++x)
                {
                    int srcX = (int)((float)x * scaleX);
                    DWORD srcPixel = srcRow[srcX];
                    WORD dstPixel = dstRow[x];
                    float alphaFactor = TruncToFloat(srcPixel >> 24) * 0.0039215689f;
                    float invFactor = 1.0f - alphaFactor;
                    int red = (int)((float)(((int)dstPixel >> 10) & 0x1F) * invFactor
                                    + (float)(((int)srcPixel >> 19) & 0x1F) * alphaFactor);
                    int green = (int)((float)(((int)dstPixel >> 5) & 0x1F) * invFactor
                                      + (float)(((int)srcPixel >> 11) & 0x1F) * alphaFactor);
                    int blue = (int)((float)((int)dstPixel & 0x1F) * invFactor
                                     + (float)(((int)srcPixel >> 3) & 0x1F) * alphaFactor);
                    dstRow[x] = (WORD)(((red << 5) | green) << 5 | blue);
                }
            }
        }
    }

    target->Unlock(0);
}

int ENGINE_CONTEXT::FillSprite(int index, dword color)
{
    if (index < 0x400)
    {
        IDirectDrawSurface7 *surface;
        if (index < 0)
            surface = m_surface1;
        else
            surface = (IDirectDrawSurface7 *)m_sprites[index];
        DDBLTFX fx;
        fx.dwSize = sizeof(DDBLTFX);
        fx.dwFillColor = color;
        surface->Blt(0, 0, 0, 0x1000400, &fx);
    }
    return 0;
}

void *ENGINE_CONTEXT::LockSprite(int index)
{
    try
    {
        if (index < -1 || index >= 0x400)
            return 0;
        if (index >= 0 && m_sprites[index] == 0)
            return 0;

        if (index == -1)
        {
            if (m_lockedScreen != 0)
                return m_lockedScreen;
            DDSURFACEDESC2 desc;
            memset(&desc, 0, sizeof(desc));
            desc.dwSize = sizeof(DDSURFACEDESC2);
            if (m_surface1->Lock(0, &desc, 1, 0) != 0)
                return 0;
            m_lockedScreen = desc.lpSurface;
            return m_lockedScreen;
        }

        if ((lpContext->m_spriteFlags[index] & 2) != 0)
            throw (char *)g_strAttemptLockSystemLockedSprite;

        if ((m_spriteFlags[index] & 1) != 0)
            return m_sprites[index];

        DDSURFACEDESC2 desc;
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(DDSURFACEDESC2);
        IDirectDrawSurface7 *surface = (IDirectDrawSurface7 *)m_sprites[index];
        if (surface->Lock(0, &desc, 1, 0) != 0)
            return 0;
        return desc.lpSurface;
    }
    catch (char *message)
    {
        g_logPointer->AppendTrace(message);
        g_logPointer->AppendTrace(g_strTraceEngineSpriteLock);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceEngineSpriteLock);
        throw;
    }
}

int ENGINE_CONTEXT::UnlockSprite(int index, int)
{
    int result = index;
    if (index < -1 || index >= 0x400)
        return result;
    if (index >= 0 && m_sprites[index] == 0)
        return result;

    if (index == -1)
    {
        result = (int)m_lockedScreen;
        if (result == 0)
            return result;
        result = m_surface1->Unlock(0);
        m_lockedScreen = 0;
        return result;
    }

    if ((m_spriteFlags[index] & 1) == 0)
    {
        IDirectDrawSurface7 *surface = (IDirectDrawSurface7 *)m_sprites[index];
        result = surface->Unlock(0);
    }
    return result;
}

void *ENGINE_CONTEXT::LockScreen(int *outPitch)
{
    if (m_lockedScreen != 0)
        return m_lockedScreen;

    DDSURFACEDESC2 desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(DDSURFACEDESC2);
    if (m_surface1->Lock(0, &desc, 1, 0) != 0)
        return 0;
    m_lockedScreen = desc.lpSurface;
    *outPitch = desc.lPitch;
    return m_lockedScreen;
}

void ENGINE_CONTEXT::UnlockScreen()
{
    int result = (int)m_lockedScreen;
    if (result != 0)
    {
        result = m_surface1->Unlock(0);
        m_lockedScreen = 0;
    }
}

int ENGINE_CONTEXT::IsScreenFlipped()
{
    return m_unk_9C370;
}

void ENGINE_CONTEXT::SetProjection(float fov, float width, float height, float centerX, float centerY)
{
    m_centerX = centerX;
    m_centerY = centerY;
    float tanHalfFov = (float)tan(1.5700001 - fov * 0.5);
    m_projScale = tanHalfFov * width * 0.5f;
    m_tanHalfFov = tanHalfFov;
    float aspectRatio = height / width / tanHalfFov;
    m_unk_9C44C = aspectRatio;
    m_unk_9C450 = 1.0f / tanHalfFov;
    m_unk_9C454 = 1.0f / aspectRatio;

    float halfWidth = width * 0.5f;
    m_boundLeft = centerX - halfWidth - 0.05f;
    m_boundRight = halfWidth + centerX + 0.05f;
    float halfHeight = height * 0.5f;
    m_boundTop = centerY - halfHeight - 0.05f;
    m_boundBottom = halfHeight + centerY + 0.05f;
}

char *ENGINE_CONTEXT::LoadTexture(const char *fileName, int *outIndex)
{
    int index = 0;
    while (index < 0x800 && m_textures[index].m_data != 0)
        ++index;

    char path[256];
    GetCurrentDirectoryA(0x100, path);
    strcpy(path, g_strResourceTexturesDir);
    strcat(path, fileName);
    HANDLE hFile = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        strcpy(g_localErrorText, g_strCannotOpenTgaFileAlt);
        strcat(g_localErrorText, path);
        return g_localErrorText;
    }

    byte header[16];
    DWORD read;
    ReadFile(hFile, header, 0x10, &read, 0);

    G04_TEXTURE_ENTRY *entry = &m_textures[index];
    dword textureWidth = G04_ReadU32(header + 8);
    dword textureHeight = G04_ReadU32(header + 12);
    dword bpp = header[6];
    entry->m_width = textureWidth;
    entry->m_height = textureHeight;
    entry->m_bpp = bpp;

    dword sum = 0;
    dword mipWidth = textureWidth;
    dword mipHeight = textureHeight;
    for (dword i = 0; i < bpp; ++i)
    {
        sum += mipWidth * mipHeight;
        mipWidth >>= 1;
        mipHeight >>= 1;
    }
    dword bytes = sum * 2;
    void *data = operator new(bytes);
    entry->m_data = data;
    ReadFile(hFile, data, bytes, &read, 0);
    *outIndex = index;
    CloseHandle(hFile);
    return 0;
}

void ENGINE_CONTEXT::FreeTexture(int index)
{
    G04_TEXTURE_ENTRY *entry = &m_textures[index];
    operator delete(entry->m_data);
    entry->m_data = 0;
}

void *ENGINE_CONTEXT::GetTextureInfo(int index, dword *outA, dword *outB, dword *outC)
{
    G04_TEXTURE_ENTRY *entry = &m_textures[index];
    *outA = entry->m_width;
    *outB = entry->m_height;
    *outC = entry->m_bpp;
    return entry->m_data;
}

void ENGINE_CONTEXT::TextureSlotUnused(int index)
{
}

int ENGINE_CONTEXT::BindTextureSlot(int slot, int textureIndex)
{
    G04_TEXTURE_ENTRY *entry = &m_textures[textureIndex];
    m_slots[slot].m_width = entry->m_width;
    m_slots[slot].m_height = entry->m_height;
    m_slots[slot].m_data = entry;
    if (m_slots[slot].m_surface != 0)
    {
        m_slots[slot].m_texture->Release();
        m_slots[slot].m_texture = 0;
        m_slots[slot].m_surface->Release();
        m_slots[slot].m_surface = 0;
    }
    return 0;
}

char *ENGINE_CONTEXT::SetRenderState(int state, dword value)
{
    HRESULT hr = m_device->SetRenderState((D3DRENDERSTATETYPE)state, value);
    return D3DErrorMessage(hr);
}

int ENGINE_CONTEXT::GetRenderState(int state, dword *out)
{
    return m_device->GetRenderState((D3DRENDERSTATETYPE)state, out);
}

int ENGINE_CONTEXT::ReleaseSpriteDC(int index, HDC hdc)
{
    if (index < -1 || index >= 0x400)
        return index;

    IDirectDrawSurface7 *surface = 0;
    if (index >= 0)
        surface = (IDirectDrawSurface7 *)m_sprites[index];
    if (surface != 0)
        return surface->ReleaseDC(hdc);
    return m_surface1->ReleaseDC(hdc);
}

void *ENGINE_CONTEXT::GetSpriteDC(int index)
{
    if (index < -1 || index >= 0x400)
        return 0;

    IDirectDrawSurface7 *surface = 0;
    if (index >= 0)
        surface = (IDirectDrawSurface7 *)m_sprites[index];
    if (surface == 0)
        surface = m_surface1;

    HDC hdc = (HDC)index;
    surface->GetDC(&hdc);
    return (void *)hdc;
}

bool ENGINE_CONTEXT::SetGlobalParam(int index, dword value, float param)
{
    g_secondTextureScale = param;
    m_unk_90034[index] = value;
    return true;
}

int ENGINE_CONTEXT::SetTextureStageState(dword stage, dword type, dword value)
{
    return m_device->SetTextureStageState(stage, (D3DTEXTURESTAGESTATETYPE)type, value);
}

float *ENGINE_CONTEXT::ProjectToScreen(const float *world, float *screen)
{
    float dx = world[0] - m_camX;
    float dy = world[1] - m_camY;
    float dz = world[2] - m_camZ;
    float zrow = m_camMatrix[6] * dx + m_camMatrix[7] * dy + m_camMatrix[8] * dz;
    float xrow = m_camMatrix[0] * dx + m_camMatrix[1] * dy + m_camMatrix[2] * dz;
    float yrow = m_camMatrix[3] * dx + m_camMatrix[4] * dy + m_camMatrix[5] * dz;
    screen[0] = xrow * m_projScale / zrow + m_centerX;
    screen[1] = m_centerY - yrow * m_projScale / zrow;
    return screen;
}

float *ENGINE_CONTEXT::UnprojectFromScreen(const float *screen, float *world)
{
    float invScale = 1.0f / m_projScale;
    float vx = (screen[0] - m_centerX) * invScale;
    float vy = m_centerY - screen[1];
    float vyScaled = invScale * vy;

    float B = m_invProj[0];
    float A = m_invProj[1];
    float C = m_invProj[2];
    float D = m_invProj[3];
    float E = m_invProj[4];
    float F = m_invProj[5];
    float DE = D * E;
    float DF = D * F;

    world[0] = (DE * A - B * F) * vyScaled + (B * E + DF * A) * vx + C * A;
    world[1] = C * E * vyScaled + C * F * vx - D;
    world[2] = (DF * B - E * A) * vx + (DE * B + F * A) * vyScaled + B * C;
    return world;
}
