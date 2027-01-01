#include <math.h>
#include "g_view.h"
#include "g04_common.h"
#include "g03_texture.h"
static const char g_strTraceEngineSpriteLock[] = "ENGINE::SpriteLock(long id)";

#pragma pack(push, 1)

struct ENGINE_SPRITE_TGA_HEADER
{
    byte m_idLength;
    byte m_colorMapType;
    byte m_imageType;
    word m_colorMapOrigin;
    word m_colorMapLength;
    byte m_colorMapDepth;
    word m_xOrigin;
    word m_yOrigin;
    word m_width;
    word m_height;
    byte m_depth;
    byte m_descriptor;
};

#pragma pack(pop)

static __inline int Tga32RowBytes(int width)
{
    return sizeof(dword) * width;
}

static __inline WORD TgaConvert565(WORD pixelValue)
{
    return (WORD)((pixelValue & 0x1F) | (2 * (pixelValue & 0xFFE0)));
}

static __inline WORD TgaPalette565(const byte *palette, byte index)
{
    return (WORD)((palette[3 * index] >> 3) + ((palette[3 * index + 1] << 2) & 0xFFE0)
                  + ((palette[3 * index + 2] << 7) & 0xFC00));
}

BOOL CALLBACK DirectDrawEnumCallback(GUID *lpGUID, LPSTR lpDescription, LPSTR lpDriverName, LPVOID lpContext)
{
    ENGINE *ctx = static_cast<ENGINE *>(lpContext);
    if (ctx->m_deviceCount != 0)
    {
        ctx->m_deviceGuids[ctx->m_deviceCount] = *lpGUID;
    }
    strcpy(*ctx->m_deviceNames, lpDescription);
    ++ctx->m_deviceNames;
    ctx->m_deviceCount++;
    return 1;
}

int ENGINE::EnumerateDisplayDevices(char *namesBuffer)
{
    m_deviceCount = 0;
    m_deviceNames = reinterpret_cast<char (*)[256]>(namesBuffer);
    if (DirectDrawEnumerateA(DirectDrawEnumCallback, this) != 0)
        return -1;
    return m_deviceCount;
}

int ENGINE::ClearViewport()
{
    if (m_primarySurface->IsLost() == DDERR_SURFACELOST || m_zbufferSurface->IsLost() == DDERR_SURFACELOST
        || m_renderSurface->IsLost() == DDERR_SURFACELOST)
    {
        m_primarySurface->Restore();
        m_renderSurface->Restore();
        m_zbufferSurface->Restore();
    }
    D3DRECT rect;
    rect.x1 = 0;
    rect.x2 = m_screenWidth;
    rect.y1 = 0;
    rect.y2 = m_screenHeight;
    return m_viewport->Clear2(1, &rect, 3, 0, 0, 0);
}

char *ENGINE::BeginFrame()
{
    if (m_primarySurface->IsLost() == DDERR_SURFACELOST || m_zbufferSurface->IsLost() == DDERR_SURFACELOST)
    {
        m_primarySurface->Restore();
        m_zbufferSurface->Restore();
    }

    D3DRECT rect;
    rect.x1 = 0;
    rect.y1 = 0;
    rect.x2 = m_screenWidth;
    rect.y2 = m_screenHeight;
    HRESULT hr = m_viewport->Clear2(1, &rect, 2, 0, 0, 0);
    if (hr != 0)
        return D3DErrorMessage(hr);

    DWORD state;
    m_device->GetRenderState((D3DRENDERSTATETYPE)8, &state);
    if (state != 3 || (m_flags & 2) != 0)
    {
        DDBLTFX fx;
        fx.dwSize = sizeof(DDBLTFX);
        fx.dwFillColor = 0;
        m_renderSurface->Blt(0, 0, 0, 0x1000400, &fx);
    }

    if (m_device->BeginScene() == 0)
    {
        ReleaseLostTextures();
        m_processedTriangles = 0;
        g_accumulatedArea = 0.0f;
    }
    return 0;
}

int ENGINE::EndScene()
{
    return m_device->EndScene();
}

void ENGINE::FlipFrame()
{
    if (m_device->EndScene() != 0)
        return;

    UpdateTextureCache();
    g_depthFogScale = m_gamma;
    if ((m_flags & 1) == 0)
    {
        m_primarySurface->Flip(0, 1);
    }
    else
    {
        RECT rect;
        rect.left = 0;
        rect.top = 0;
        rect.right = m_screenWidth;
        rect.bottom = m_screenHeight;
        m_primarySurface->Blt(&rect, m_renderSurface, &rect, 0x1000000, 0);
    }
}

void ENGINE::FlipFrameSimple()
{
    if ((m_flags & 1) == 0)
    {
        m_primarySurface->Flip(0, 1);
    }
    else
    {
        RECT rect;
        rect.left = 0;
        rect.top = 0;
        rect.right = m_screenWidth;
        rect.bottom = m_screenHeight;
        m_primarySurface->Blt(&rect, m_renderSurface, &rect, 0x1000000, 0);
    }
}

char *ENGINE::LoadSprite(int *outIndex, const char *fileName)
{
    g_server.NotifyExclusiveLayer();

    int index = 0;
    while (index < ENGINE_SPRITE_CAPACITY && m_sprites[index] != 0)
        ++index;
    if (index == ENGINE_SPRITE_CAPACITY)
    {
        if (outIndex != 0)
            *outIndex = -1234;
        return "Engine: ERROR MAX_SPRITES";
    }

    m_spriteFlags[index] = 0;
    DDPIXELFORMAT ddpf;
    ddpf.dwSize = sizeof(DDPIXELFORMAT);
    ddpf.dwFlags = 0x40;
    HRESULT hr = m_primarySurface->GetPixelFormat(&ddpf);
    if (hr != 0)
        return DirectDrawErrorMessage(hr);

    char fullName[256];
    memcpy(fullName, "RESOURCE\\IMAGES\\", sizeof("RESOURCE\\IMAGES\\"));
    memset(fullName + sizeof("RESOURCE\\IMAGES\\"), 0, sizeof(fullName) - sizeof("RESOURCE\\IMAGES\\"));
    strcat(fullName, fileName);
    HANDLE hFile = CreateFileA(fullName, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        strcpy(g_localErrorText, "Can't open TGA file\n");
        strcat(g_localErrorText, fullName);
        return g_localErrorText;
    }

    ENGINE_SPRITE_TGA_HEADER header;
    DWORD read;
    ReadFile(hFile, &header, sizeof(header), &read, 0);

    if (header.m_depth == 0x20)
    {
        byte *pixels = (byte *)operator new(Tga32RowBytes(header.m_width) * header.m_height);
        m_sprites[index] = pixels;
        byte *row = pixels + Tga32RowBytes(header.m_width) * (header.m_height - 1);
        for (int y = 0; y < header.m_height; ++y)
        {
            ReadFile(hFile, row, Tga32RowBytes(header.m_width), &read, 0);
            row -= Tga32RowBytes(header.m_width);
        }
        CloseHandle(hFile);
        *outIndex = index;
        m_spriteFlags[index] |= 1;
        m_spriteHeights[index] = header.m_height;
        m_spriteWidths[index] = header.m_width;
        return 0;
    }

    if (header.m_depth == 0x10 || header.m_depth == 0x08)
    {
        DDSURFACEDESC2 desc;
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(DDSURFACEDESC2);
        desc.dwFlags = 0x1007;
        desc.dwWidth = header.m_width;
        desc.ddsCaps.dwCaps = 0x840;
        desc.dwHeight = header.m_height;
        desc.ddpfPixelFormat = ddpf;
        IDirectDrawSurface4 **surfaceSlot = (IDirectDrawSurface4 **)&m_sprites[index];
        hr = m_ddraw->CreateSurface(&desc, surfaceSlot, 0);
        if (hr != 0)
            return DirectDrawErrorMessage(hr);

        hr = (*surfaceSlot)->Lock(0, &desc, 1, 0);
        if (hr != 0)
            return DirectDrawErrorMessage(hr);

        byte palette[768];
        byte *indexedPixels = (byte *)&m_sprites[index];
        byte *rgb565Pixels = (byte *)&m_sprites[index];
        if (header.m_depth == 0x08)
        {
            indexedPixels = (byte *)malloc(header.m_width * header.m_height);
            ReadFile(hFile, palette + 3 * header.m_colorMapOrigin, 3 * header.m_colorMapLength, &read, 0);
            ReadFile(hFile, indexedPixels, header.m_width * header.m_height, &read, 0);
        }
        if (header.m_depth == 0x10)
        {
            rgb565Pixels = (byte *)malloc(2 * header.m_width * header.m_height);
            ReadFile(hFile, rgb565Pixels, 2 * header.m_width * header.m_height, &read, 0);
        }

        WORD *dst = (WORD *)desc.lpSurface;

        if (header.m_depth == 0x10)
        {
            WORD *src = (WORD *)rgb565Pixels;
            if (ddpf.dwGBitMask == 0x3E0)
            {
                for (dword y = 0; y < header.m_height; ++y)
                {
                    for (dword x = 0; x < header.m_width; ++x)
                    {
                        dst[y * (desc.lPitch >> 1) + x] = src[(header.m_height - y - 1) * header.m_width + x];
                    }
                }
            }
            else
            {
                for (dword y = 0; y < header.m_height; ++y)
                {
                    for (dword x = 0; x < header.m_width; ++x)
                    {
                        WORD pixelValue = src[(header.m_height - y - 1) * header.m_width + x];
                        dst[y * (desc.lPitch >> 1) + x] = TgaConvert565(pixelValue);
                    }
                }
            }
            free(rgb565Pixels);
        }
        else
        {
            byte *src = indexedPixels;
            if (ddpf.dwGBitMask == 0x3E0)
            {
                for (dword y = 0; y < header.m_height; ++y)
                {
                    for (dword x = 0; x < header.m_width; ++x)
                    {
                        byte paletteIndex = src[(header.m_height - y - 1) * header.m_width + x];
                        dst[y * (desc.lPitch >> 1) + x] = TgaPalette565(palette, paletteIndex);
                    }
                }
            }
            else
            {
                for (dword y = 0; y < header.m_height; ++y)
                {
                    for (dword x = 0; x < header.m_width; ++x)
                    {
                        byte paletteIndex = src[(header.m_height - y - 1) * header.m_width + x];
                        WORD pixelValue = TgaPalette565(palette, paletteIndex);
                        dst[y * (desc.lPitch >> 1) + x] = TgaConvert565(pixelValue);
                    }
                }
            }
            free(indexedPixels);
        }

        (*surfaceSlot)->Unlock(0);
        CloseHandle(hFile);
        DDCOLORKEY colorKey;
        colorKey.dwColorSpaceLowValue = 0;
        hr = (*surfaceSlot)->SetColorKey(8, &colorKey);
        if (hr != 0)
            return DirectDrawErrorMessage(hr);
        *outIndex = index;
        return 0;
    }

    strcpy(g_localErrorText, fullName);
    strcat(g_localErrorText, "\nfile is not a 16 bit");
    return g_localErrorText;
}

char *ENGINE::CreateSprite(int *outIndex, const RECT *rect)
{
    int index = 0;
    while (index < ENGINE_SPRITE_CAPACITY && m_sprites[index] != 0)
        ++index;
    if (index == ENGINE_SPRITE_CAPACITY)
    {
        if (outIndex != 0)
            *outIndex = -1234;
        return "Engine: ERROR MAX_SPRITES";
    }

    g_server.NotifyExclusiveLayer();

    DDPIXELFORMAT ddpf;
    ddpf.dwSize = sizeof(DDPIXELFORMAT);
    ddpf.dwFlags = 0x40;
    HRESULT hr = m_primarySurface->GetPixelFormat(&ddpf);
    if (hr != 0)
        return DirectDrawErrorMessage(hr);

    DDSURFACEDESC2 desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(DDSURFACEDESC2);
    desc.dwFlags = 0x1007;
    desc.dwWidth = rect->right;
    desc.ddsCaps.dwCaps = 0x840;
    desc.dwHeight = rect->bottom;
    desc.ddpfPixelFormat = ddpf;
    hr = m_ddraw->CreateSurface(&desc, (LPDIRECTDRAWSURFACE4 *)&m_sprites[index], 0);
    if (hr != 0)
        return DirectDrawErrorMessage(hr);

    IDirectDrawSurface4 *surface = (IDirectDrawSurface4 *)m_sprites[index];
    DDCOLORKEY colorKey;
    colorKey.dwColorSpaceLowValue = 0;
    hr = surface->SetColorKey(8, &colorKey);
    if (hr != 0)
        return DirectDrawErrorMessage(hr);

    m_spriteFlags[index] = 0;
    *outIndex = index;
    return 0;
}

void ENGINE::SetSpriteSystemLocked(int index, int locked)
{
    if (index < 0 || index >= ENGINE_SPRITE_CAPACITY)
        return;
    if (m_sprites[index] == 0)
        return;
    if (locked != 0)
        m_spriteFlags[index] |= 2;
    else
        m_spriteFlags[index] &= ~2u;
}

void ENGINE::ReleaseSprite(int index)
{
    if (index < 0 || index >= ENGINE_SPRITE_CAPACITY)
        return;
    if (m_sprites[index] == 0)
        return;
    if ((m_spriteFlags[index] & 2) != 0)
        throw (char *)"attempt to release system locked sprite";
    if (m_spriteFlags[index] == 0)
    {
        IDirectDrawSurface4 *surface = (IDirectDrawSurface4 *)m_sprites[index];
        surface->Release();
    }
    else
    {
        operator delete(m_sprites[index]);
    }
    m_sprites[index] = 0;
}

RECT *ENGINE::GetSpriteRect(RECT *outRect, int index)
{
    RECT rect;
    rect.left = 0;
    rect.top = 0;
    rect.right = 1;
    rect.bottom = 1;
    if (index < 0 || index >= ENGINE_SPRITE_CAPACITY)
    {
        *outRect = rect;
        return outRect;
    }
    if (m_sprites[index] == 0)
    {
        *outRect = rect;
        return outRect;
    }
    if ((m_spriteFlags[index] & 1) != 0)
    {
        rect.left = 0;
        rect.top = 0;
        rect.right = m_spriteWidths[index];
        rect.bottom = m_spriteHeights[index];
    }
    else
    {
        DDSURFACEDESC2 desc;
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(DDSURFACEDESC2);
        IDirectDrawSurface4 *surface = (IDirectDrawSurface4 *)m_sprites[index];
        surface->GetSurfaceDesc(&desc);
        rect.left = 0;
        rect.top = 0;
        rect.right = desc.dwWidth;
        rect.bottom = desc.dwHeight;
    }
    *outRect = rect;
    return outRect;
}

int ENGINE::GetSpriteLineSize(int index)
{
    if (index < 0 || index >= ENGINE_SPRITE_CAPACITY)
        return 0;
    if (m_sprites[index] == 0)
        return 0;
    if ((m_spriteFlags[index] & 1) != 0)
        return (int)m_spriteWidths[index];
    DDSURFACEDESC2 desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(DDSURFACEDESC2);
    IDirectDrawSurface4 *surface = (IDirectDrawSurface4 *)m_sprites[index];
    surface->GetSurfaceDesc(&desc);
    return desc.lPitch;
}

void ENGINE::DrawSpriteProjected(int index, float leftFrac, float topFrac, float rightFrac, int flags)
{
    if (index < 0 || index >= ENGINE_SPRITE_CAPACITY)
        return;
    if (m_sprites[index] == 0)
        return;

    RECT srcRect;
    RECT destRect;
    if ((m_spriteFlags[index] & 1) != 0)
    {
        BlendRawSprite(-1, index, &srcRect, &destRect);
        return;
    }

    DDSURFACEDESC2 desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(DDSURFACEDESC2);
    ((IDirectDrawSurface4 *)m_sprites[index])->GetSurfaceDesc(&desc);

    destRect.left = (int)((float)m_screenWidth * leftFrac);
    destRect.top = (int)((float)m_screenHeight * topFrac);
    float span = (float)m_screenWidth * (rightFrac - leftFrac);
    destRect.right = destRect.left + (int)span;
    destRect.bottom = destRect.top + (int)((float)desc.dwHeight * span / desc.dwWidth);

    srcRect.top = 0;
    srcRect.left = 0;
    srcRect.bottom = desc.dwHeight;
    srcRect.right = desc.dwWidth;

    dword bltFlags = 0;
    if ((flags & 1) != 0)
        bltFlags = 0x8000;
    bltFlags |= 0x1000000;
    m_renderSurface->Blt(&destRect, (IDirectDrawSurface4 *)m_sprites[index], &srcRect, bltFlags, 0);
}

void ENGINE::DrawSpriteBlend(int destId, int srcId, RECT *destRect, RECT *srcRect, int flags)
{
    if (destId >= ENGINE_SPRITE_CAPACITY)
        return;
    if (destId >= 0 && m_sprites[destId] == 0)
        return;
    if (srcId >= ENGINE_SPRITE_CAPACITY)
        return;
    if (srcId >= 0 && m_sprites[srcId] == 0)
        return;

    IDirectDrawSurface4 *srcSurface;
    if (srcId >= 0)
        srcSurface = (IDirectDrawSurface4 *)m_sprites[srcId];
    else if (srcId == -1)
        srcSurface = m_primarySurface;
    else if (srcId == -2)
        srcSurface = m_renderSurface;
    else
        srcSurface = (IDirectDrawSurface4 *)srcRect;

    IDirectDrawSurface4 *destSurface;
    if (destId >= 0)
        destSurface = (IDirectDrawSurface4 *)m_sprites[destId];
    else if (destId == -1)
        destSurface = m_primarySurface;
    else if (destId == -2)
        destSurface = m_renderSurface;
    else
        destSurface = (IDirectDrawSurface4 *)srcRect;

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

void ENGINE::DrawSpriteClipped(int srcId, RECT *destRect, RECT *srcRect, dword flags)
{
    if (srcId < 0 || srcId >= ENGINE_SPRITE_CAPACITY || m_sprites[srcId] == 0)
        return;

    RECT srcCopy;
    RECT dstCopy;

    if ((m_spriteFlags[srcId] & 1) != 0)
    {
        BlendRawSprite(-2, srcId, srcRect, destRect);
        return;
    }

    DDSURFACEDESC2 desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(DDSURFACEDESC2);
    ((IDirectDrawSurface4 *)m_sprites[srcId])->GetSurfaceDesc(&desc);

    dstCopy.left = destRect->left;
    dstCopy.top = destRect->top;
    dstCopy.right = destRect->right;
    dstCopy.bottom = destRect->bottom;
    srcCopy.top = srcRect->top;
    srcCopy.left = srcRect->left;
    srcCopy.bottom = srcRect->bottom;
    srcCopy.right = srcRect->right;

    if (dstCopy.right >= m_screenWidth)
    {
        int delta = dstCopy.right - m_screenWidth;
        dstCopy.right = m_screenWidth;
        srcCopy.right -= delta;
    }
    if (dstCopy.left < 0)
    {
        int delta = dstCopy.left;
        dstCopy.left = 0;
        srcCopy.left -= delta;
    }
    if (dstCopy.bottom >= m_screenHeight)
    {
        int delta = dstCopy.bottom - m_screenHeight;
        dstCopy.bottom = m_screenHeight;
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

    m_renderSurface->Blt(&dstCopy, (IDirectDrawSurface4 *)m_sprites[srcId], &srcCopy, bltFlags, 0);
}

#pragma optimize("y", off)
void ENGINE::BlendRawSprite(int destId, int srcId, RECT *srcRect, RECT *destRect)
{
    if (destId >= 0 && (m_spriteFlags[destId] & 1) != 0)
        return;

    int dstW = destRect->right - destRect->left;
    if (dstW <= 0)
        return;
    int dstH = destRect->bottom - destRect->top;
    float scaleX = (float)(srcRect->right - srcRect->left) / (float)dstW;
    float scaleY = (float)(srcRect->bottom - srcRect->top) / (float)dstH;

    DWORD *sourceData = (DWORD *)m_sprites[srcId];

    DDSURFACEDESC2 desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(DDSURFACEDESC2);

    IDirectDrawSurface4 *target;
    if (destId == -1)
        target = m_renderSurface;
    else if (destId == -2)
        target = m_primarySurface;
    else
        target = (IDirectDrawSurface4 *)m_sprites[destId];

    if (target->Lock(0, &desc, 1, 0) != 0)
        return;

    WORD *targetBase = (WORD *)desc.lpSurface;

    if (srcRect->right - srcRect->left == dstW && srcRect->bottom - srcRect->top == dstH)
    {
        if (m_is565 != 0)
        {
            int destLeft = destRect->left;
            int srcWidth = m_spriteWidths[srcId];
            int red;
            int green;
            int blue;
            float alphaFactor;
            float invFactor;
            float one = 1.0f;
            float inverseByteScale = 0.0039215689f;
            dword pitch = (dword)desc.lPitch / 2;
            for (int y = 0; y < dstH; ++y)
            {
                DWORD *srcRow = &sourceData[(srcRect->top + y) * srcWidth + srcRect->left];
                WORD *dstRow = &targetBase[(destRect->top + y) * pitch + destLeft];
                __asm
                {
                    mov ecx, dstW
                    mov esi, srcRow
                    mov edi, dstRow
                blend565_loop:
                    mov eax, dword ptr [esi + ecx * 4 - 4]
                    shr eax, 18h
                    cmp eax, 0
                    jz blend565_skip
                    mov red, eax
                    fild red
                    fmul inverseByteScale
                    fst alphaFactor
                    fsubr one
                    fstp invFactor
                    mov dx, word ptr [edi + ecx * 2 - 2]
                    mov eax, dword ptr [esi + ecx * 4 - 4]
                    mov ebx, edx
                    and edx, 0F800h
                    mov red, edx
                    fild red
                    fmul invFactor
                    mov edx, ebx
                    and ebx, 7C0h
                    and edx, 1Fh
                    mov green, ebx
                    fild green
                    fmul invFactor
                    mov blue, edx
                    mov edx, eax
                    fild blue
                    fmul invFactor
                    shr eax, 8
                    mov ebx, edx
                    shr edx, 5
                    and eax, 0F800h
                    shr ebx, 3
                    mov red, eax
                    fild red
                    fmul alphaFactor
                    and edx, 7C0h
                    and ebx, 1Fh
                    faddp st(3), st
                    mov green, edx
                    fild green
                    mov blue, ebx
                    fmul alphaFactor
                    fild blue
                    fmul alphaFactor
                    fxch st(1)
                    faddp st(3), st
                    faddp st(1), st
                    fistp dword ptr blue
                    mov eax, blue
                    fistp dword ptr green
                    and eax, 1Fh
                    mov edx, green
                    fistp dword ptr red
                    mov ebx, red
                    and edx, 7C0h
                    or eax, edx
                    and ebx, 0F800h
                    or eax, ebx
                    mov word ptr [edi + ecx * 2 - 2], ax
                blend565_skip:
                    dec ecx
                    jnz blend565_loop
                }
            }
        }
        else
        {
            dword pitch = (dword)desc.lPitch / 2;
            int destOffset = destRect->top * (int)pitch;
            for (int y = 0; y < dstH; ++y)
            {
                for (int x = 0; x < dstW; ++x)
                {
                    DWORD srcPixel = sourceData[(srcRect->top + y) * m_spriteWidths[srcId] + srcRect->left + x];
                    int dstPixel = targetBase[destOffset + destRect->left + x];
                    int alpha = (int)(srcPixel >> 24);
                    int invFactor = 255 - alpha;
                    int red = (int)((double)(((dstPixel >> 10) & 0x1F) * invFactor) * 0.003921568627451
                                    + (double)(((srcPixel >> 19) & 0x1F) * alpha));
                    int green = (int)((double)(((dstPixel >> 5) & 0x1F) * invFactor) * 0.003921568627451
                                      + (double)(((srcPixel >> 11) & 0x1F) * alpha));
                    int blue = (int)((double)((dstPixel & 0x1F) * invFactor) * 0.003921568627451
                                     + (double)(((srcPixel >> 3) & 0x1F) * alpha));
                    targetBase[destOffset + destRect->left + x] = (WORD)(((red << 5) | green) << 5 | blue);
                }
                destOffset += pitch;
            }
        }
    }
    else
    {
        if (m_is565 != 0)
        {
            dword pitch = (dword)desc.lPitch / 2;
            int destOffset = destRect->top * (int)pitch;
            for (int y = 0; y < dstH; ++y)
            {
                int srcY = (int)((float)y * scaleY);
                for (int x = 0; x < dstW; ++x)
                {
                    int srcX = (int)((float)x * scaleX);
                    DWORD srcPixel = sourceData[srcY * m_spriteWidths[srcId] + srcX];
                    int dstPixel = targetBase[destOffset + destRect->left + x];
                    float alphaFactor = (float)(srcPixel >> 24) * 0.0039215689f;
                    float invFactor = 1.0f - alphaFactor;
                    int red = (int)((float)((dstPixel >> 11) & 0x1F) * invFactor
                                    + (float)((srcPixel >> 19) & 0x1F) * alphaFactor);
                    int green = (int)((float)((dstPixel >> 6) & 0x1F) * invFactor
                                      + (float)((srcPixel >> 11) & 0x1F) * alphaFactor);
                    int blue =
                        (int)((float)(dstPixel & 0x1F) * invFactor + (float)((srcPixel >> 3) & 0x1F) * alphaFactor);
                    targetBase[destOffset + destRect->left + x] = (WORD)(((red << 5) | green) << 6 | blue);
                }
                destOffset += pitch;
            }
        }
        else
        {
            dword pitch = (dword)desc.lPitch / 2;
            int destOffset = destRect->top * (int)pitch;
            for (int y = 0; y < dstH; ++y)
            {
                int srcY = (int)((float)y * scaleY);
                for (int x = 0; x < dstW; ++x)
                {
                    int srcX = (int)((float)x * scaleX);
                    DWORD srcPixel = sourceData[srcY * m_spriteWidths[srcId] + srcX];
                    int dstPixel = targetBase[destOffset + destRect->left + x];
                    float alphaFactor = (float)(srcPixel >> 24) * 0.0039215689f;
                    float invFactor = 1.0f - alphaFactor;
                    int red = (int)((float)((dstPixel >> 10) & 0x1F) * invFactor
                                    + (float)((srcPixel >> 19) & 0x1F) * alphaFactor);
                    int green = (int)((float)((dstPixel >> 5) & 0x1F) * invFactor
                                      + (float)((srcPixel >> 11) & 0x1F) * alphaFactor);
                    int blue =
                        (int)((float)(dstPixel & 0x1F) * invFactor + (float)((srcPixel >> 3) & 0x1F) * alphaFactor);
                    targetBase[destOffset + destRect->left + x] = (WORD)(((red << 5) | green) << 5 | blue);
                }
                destOffset += pitch;
            }
        }
    }

    target->Unlock(0);
}

#pragma optimize("y", on)

int ENGINE::FillSprite(int index, dword color)
{
    DDBLTFX fx;
    fx.dwSize = sizeof(DDBLTFX);
    fx.dwFillColor = color;
    if (index < ENGINE_SPRITE_CAPACITY)
    {
        IDirectDrawSurface4 *surface;
        if (index < 0)
            surface = m_renderSurface;
        else
            surface = (IDirectDrawSurface4 *)m_sprites[index];
        color = surface->Blt(0, 0, 0, 0x1000400, &fx);
    }
    return 0;
}

void *ENGINE::SpriteLock(long id)
{
    try
    {
        if (id < -1 || id >= ENGINE_SPRITE_CAPACITY)
            return 0;
        if (id >= 0 && m_sprites[id] == 0)
            return 0;

        if (id == -1)
        {
            if (m_lockedScreen != 0)
                return m_lockedScreen;
            DDSURFACEDESC2 desc;
            desc.dwSize = sizeof(DDSURFACEDESC2);
            if (m_renderSurface->Lock(0, &desc, 1, 0) != 0)
                return 0;
            m_lockedScreen = desc.lpSurface;
            return m_lockedScreen;
        }

        if ((lpContext->m_spriteFlags[id] & 2) != 0)
            throw (char *)"attempt to lock system locked sprite";

        if ((m_spriteFlags[id] & 1) != 0)
            return m_sprites[id];

        DDSURFACEDESC2 desc;
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(DDSURFACEDESC2);
        IDirectDrawSurface4 *surface = (IDirectDrawSurface4 *)m_sprites[id];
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

int ENGINE::UnlockSprite(int index, int)
{
    int result = index;
    if (index < -1 || index >= ENGINE_SPRITE_CAPACITY)
        return result;
    if (index >= 0 && m_sprites[index] == 0)
        return result;

    if (index == -1)
    {
        result = (int)m_lockedScreen;
        if (result != 0)
        {
            result = m_renderSurface->Unlock(0);
            m_lockedScreen = 0;
            return result;
        }
    }
    else if ((m_spriteFlags[index] & 1) == 0)
    {
        IDirectDrawSurface4 *surface = (IDirectDrawSurface4 *)m_sprites[index];
        result = surface->Unlock(0);
    }
    return result;
}

void *ENGINE::LockScreen(int *outPitch)
{
    if (m_lockedScreen != 0)
        return m_lockedScreen;

    DDSURFACEDESC2 desc;
    desc.dwSize = sizeof(DDSURFACEDESC2);
    if (m_renderSurface->Lock(0, &desc, 1, 0) != 0)
        return 0;
    m_lockedScreen = desc.lpSurface;
    *outPitch = desc.lPitch;
    return m_lockedScreen;
}

void ENGINE::UnlockScreen()
{
    int result = (int)m_lockedScreen;
    if (result != 0)
    {
        result = m_renderSurface->Unlock(0);
        m_lockedScreen = 0;
    }
}

int ENGINE::IsScreenFlipped()
{
    return m_is565;
}

void ENGINE::SetProjection(float fov, float width, float height, float centerX, float centerY)
{
    m_centerX = centerX;
    m_centerY = centerY;
    float halfFov = fov;
    halfFov *= g_f_half;
    float tanHalfFov = (float)tan(1.5700001f - halfFov);
    m_projScale = (width * tanHalfFov) * g_f_half;
    m_tanHalfFov = tanHalfFov;
    float aspectRatio = height / width / tanHalfFov;
    m_planeScaleB = aspectRatio;
    m_projInvTan = 1.0f / tanHalfFov;
    m_planeInvB = 1.0f / aspectRatio;

    float halfWidth = width;
    halfWidth *= g_f_half;
    m_clipLeft = centerX - halfWidth - 0.05f;
    m_clipRight = halfWidth + centerX + 0.05f;
    float halfHeight = height;
    halfHeight *= g_f_half;
    m_clipTop = centerY - halfHeight - 0.05f;
    m_clipBottom = halfHeight + centerY + 0.05f;
}

char *ENGINE::LoadTexture(const char *fileName, int *outIndex)
{
    int index = 0;
    while (index < ENGINE_TEXTURE_CAPACITY && m_textures[index].m_pixels != 0)
        ++index;

    char path[256];
    GetCurrentDirectoryA(sizeof(path), path);
    strcpy(path, "RESOURCE\\TEXTURES\\");
    strcat(path, fileName);
    HANDLE hFile = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        strcpy(g_localErrorText, "Can't open TGA file\n");
        strcat(g_localErrorText, path);
        return g_localErrorText;
    }

    ENGINE_TEXTURE_FILE_HEADER header;
    DWORD read;
    ReadFile(hFile, &header, sizeof(header), &read, 0);

    m_textures[index].m_width = header.m_width;
    m_textures[index].m_height = header.m_height;
    m_textures[index].m_mipCount = header.m_mipCount;

    dword sum = 0;
    for (int i = 0; i < header.m_mipCount; ++i)
    {
        sum += header.m_width * header.m_height;
        header.m_width >>= 1;
        header.m_height >>= 1;
    }
    dword bytes = sum * 2;
    byte *textureData = (byte *)operator new(bytes);
    m_textures[index].m_pixels = textureData;
    ReadFile(hFile, textureData, bytes, &read, 0);
    *outIndex = index;
    CloseHandle(hFile);
    return 0;
}

void ENGINE::FreeTexture(int index)
{
    ENGINE_TEXTURE_DATA *entry = &m_textures[index];
    operator delete(entry->m_pixels);
    entry->m_pixels = 0;
}

void *ENGINE::GetTextureInfo(int index, dword *outA, dword *outB, dword *outC)
{
    *outA = m_textures[index].m_width;
    *outB = m_textures[index].m_height;
    *outC = m_textures[index].m_mipCount;
    return m_textures[index].m_pixels;
}

void ENGINE::TextureSlotUnused(int index)
{
}

int ENGINE::BindTextureSlot(int slot, int textureIndex)
{
    m_textureSlots[slot].m_data = &m_textures[textureIndex];
    m_textureSlots[slot].m_width = m_textures[textureIndex].m_width;
    m_textureSlots[slot].m_height = m_textures[textureIndex].m_height;
    if (m_textureSlots[slot].m_surface != 0)
    {
        m_textureSlots[slot].m_texture->Release();
        m_textureSlots[slot].m_texture = 0;
        m_textureSlots[slot].m_surface->Release();
        m_textureSlots[slot].m_surface = 0;
    }
    return 0;
}

char *ENGINE::SetRenderState(int state, dword value)
{
    HRESULT hr = m_device->SetRenderState((D3DRENDERSTATETYPE)state, value);
    return D3DErrorMessage(hr);
}

int ENGINE::GetRenderState(int state, dword *out)
{
    return m_device->GetRenderState((D3DRENDERSTATETYPE)state, out);
}

int ENGINE::ReleaseSpriteDC(int index, HDC hdc)
{
    if (index < -1 || index >= ENGINE_SPRITE_CAPACITY)
        return index;

    IDirectDrawSurface4 *surface = (IDirectDrawSurface4 *)m_sprites[index];
    if (surface != 0)
        return surface->ReleaseDC(hdc);
    return m_renderSurface->ReleaseDC(hdc);
}

void *ENGINE::GetSpriteDC(int index)
{
    if (index < -1 || index >= ENGINE_SPRITE_CAPACITY)
        return 0;

    HDC hdc;
    IDirectDrawSurface4 *surface = (IDirectDrawSurface4 *)m_sprites[index];
    if (surface != 0)
    {
        surface->GetDC(&hdc);
        return (void *)hdc;
    }
    m_renderSurface->GetDC(&hdc);
    return (void *)hdc;
}

bool ENGINE::SetGlobalParam(int index, dword value, float secondTextureScale)
{
    g_secondTextureScale = secondTextureScale;
    m_globalParams[index] = (int)value;
    return true;
}

int ENGINE::SetTextureStageState(dword stage, dword type, dword value)
{
    return m_device->SetTextureStageState(stage, (D3DTEXTURESTAGESTATETYPE)type, value);
}

float *ENGINE::ProjectToScreen(const float *world, float *screen)
{
    float dx = world[0] - m_cameraX;
    float dy = world[1] - m_cameraY;
    float dz = world[2] - m_cameraZ;
    float zrow = m_camMatrix[6] * dx + m_camMatrix[7] * dy + m_camMatrix[8] * dz;
    float xrow = m_camMatrix[0] * dx + m_camMatrix[1] * dy + m_camMatrix[2] * dz;
    float yrow = m_camMatrix[3] * dx + m_camMatrix[4] * dy + m_camMatrix[5] * dz;
    screen[0] = xrow * m_projScale / zrow + m_centerX;
    screen[1] = m_centerY - yrow * m_projScale / zrow;
    return screen;
}

float *ENGINE::UnprojectFromScreen(const float *screen, float *world)
{
    float invScale = 1.0f / m_projScale;
    float vx = (screen[0] - m_centerX) * invScale;
    float vy = (m_centerY - screen[1]) * invScale;
    float de = (m_invProj[3]) * m_invProj[4];

    world[0] = ((de * m_invProj[1] - ((m_invProj[0]) * (m_invProj[5]))) * vy)
               + ((m_invProj[3] * m_invProj[5] * m_invProj[1] + ((m_invProj[0])) * (m_invProj[4])) * vx)
               + (m_invProj[2] * m_invProj[1]);
    world[1] = ((m_invProj[2] * m_invProj[5]) * vx) + ((m_invProj[2] * m_invProj[4]) * vy) + (-m_invProj[3]);
    world[2] = ((m_invProj[3] * m_invProj[5] * m_invProj[0] - m_invProj[4] * m_invProj[1]) * vx)
               + ((de * m_invProj[0] + m_invProj[5] * m_invProj[1]) * vy) + ((m_invProj[0]) * m_invProj[2]);
    return world;
}
