#include "g03_texture.h"
#include "g_view.h"
#include "g09_layer.h"

void *__cdecl operator new(unsigned int size);

// ---------------------------------------------------------------------------
// Globals owned by the texture/render-context translation unit.
// ---------------------------------------------------------------------------
int g_textureNameCount;                // named texture entries
int g_loadedTextureCount;              // loaded textures
int g_loadedTextureBytes;              // loaded texture bytes
DDSURFACEDESC2 g_surfaceDescScratch;   // scratch surface descriptor
char g_emptyTextureName[4];            // empty texture name
char g_emptySlotName[4];               // empty slot name
byte g_scanlineConvertBuffer[0x2000];  // scanline conversion buffer

G03_TGA_HEADER g_tgaHeader = {0, 0, 2, {0, 0, 0, 0, 0}, 0, 0, 0, 0, 0x10, 0, {0, 0}};

char g_strFileModeWriteBinary[4] = "w+b";

char g_strExtensionTf[4] = ".tf";
char g_strAsterisk[2] = "*";

static const GUID g03_iidTexture2 = {0x93281502, 0x8cf8, 0x11d0, {0x89, 0xab, 0x00, 0xa0, 0xc9, 0x05, 0x41, 0x29}};

static void FillSurfaceDesc(DDSURFACEDESC2 *desc, int width, int height, int mipCount, int alphaBitDepth,
                            dword pixelFlags, dword rMask, dword gMask, dword bMask, dword aMask, dword caps)
{
    memset(desc, 0, sizeof(*desc));
    desc->dwSize = sizeof(DDSURFACEDESC2);
    desc->dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT | DDSD_MIPMAPCOUNT;
    desc->dwHeight = height;
    desc->dwWidth = width;
    desc->dwMipMapCount = mipCount;
    desc->dwAlphaBitDepth = alphaBitDepth;
    desc->ddpfPixelFormat.dwFlags = pixelFlags;
    desc->ddpfPixelFormat.dwRGBBitCount = 16;
    desc->ddpfPixelFormat.dwRBitMask = rMask;
    desc->ddpfPixelFormat.dwGBitMask = gMask;
    desc->ddpfPixelFormat.dwBBitMask = bMask;
    desc->ddpfPixelFormat.dwRGBAlphaBitMask = aMask;
    desc->ddsCaps.dwCaps = caps;
}

// 0x424AF0
void ENGINE::InitTextureCache()
{
    DDSCAPS2 caps;
    memset(&caps, 0, sizeof(caps));
    caps.dwCaps = DDSCAPS_TEXTURE;
    DWORD total;
    DWORD freeMem;
    m_lowDetail = 0;
    m_frameCounter = 0;
    m_ddraw->GetAvailableVidMem(&caps, &total, &freeMem);
    m_textureTimeout = (int)((freeMem >> 10) / 10);
    if (m_textureTimeout < 300)
        m_textureTimeout = 300;

    for (int i = 0; i < 2048; ++i)
    {
        strcpy(m_textureEntries[i].m_name, g_emptyTextureName);
        m_textureEntries[i].m_width = 0;
        m_textureEntries[i].m_height = 0;
        m_textureEntries[i].m_usage = 0;
        m_textureEntries[i].m_pixelFormat = 0;
        m_textureEntries[i].m_lastUsedFrame = -1;
        m_textureEntries[i].m_data = NULL;
        m_textureEntries[i].m_surface = NULL;
        m_textureEntries[i].m_texture = NULL;
    }
}

// 0x424BF0
int ENGINE::ReleaseTextures()
{
    int result = 0;
    for (int i = 0; i < 2048; ++i)
    {
        strcpy(m_textureEntries[i].m_name, g_emptySlotName);
        if (m_textureEntries[i].m_surface)
            m_textureEntries[i].m_surface->Release();
        IDirect3DTexture2 *texture = m_textureEntries[i].m_texture;
        result = (int)texture;
        if (texture)
            result = texture->Release();
    }
    return result;
}

// 0x424C50
int ENGINE::CreateTexture(const char *uni_name, int, int width, int height, int format, int *outDataIndex)
{
    try
    {
        char uniqueName[256];
        char *name = uniqueName;
        wsprintfA(name, g_strTextureFileFormat, uni_name);

        int dataIndex = 0;
        while (dataIndex < 2048 && m_textureData[dataIndex].m_pixels)
            ++dataIndex;

        m_textureData[dataIndex].m_width = width;
        m_textureData[dataIndex].m_height = height;
        m_textureData[dataIndex].m_flags = 1;
        byte *pixels = (byte *)::operator new(2 * width * height);
        *outDataIndex = dataIndex;
        m_textureData[dataIndex].m_pixels = pixels;

        for (int i = 0; i < 2048; ++i)
        {
            if (_strcmpi(m_textureEntries[i].m_name, name) == 0)
                return i;
        }

        int empty = 0;
        while (empty < 2048 && m_textureEntries[empty].m_name[0] != 0)
            ++empty;
        if (empty == 2048)
            return -1;

        strcpy(m_textureEntries[empty].m_name, name);
        if (m_textureEntries[empty].m_name[0] == '*')
            return -1;

        m_textureEntries[empty].m_surface = NULL;
        m_textureEntries[empty].m_lastUsedFrame = 0;
        m_textureEntries[empty].m_usage = 0;
        m_textureEntries[empty].m_width = width;
        m_textureEntries[empty].m_height = height;
        m_textureEntries[empty].m_pixelFormat = format;
        m_textureEntries[empty].m_data = &m_textureData[dataIndex];
        m_textureEntries[empty].m_width = m_textureData[dataIndex].m_width;
        m_textureEntries[empty].m_height = m_textureData[dataIndex].m_height;
        BindTexture(empty, 0);
        return empty;
    }
    catch (char *errorText)
    {
        g_logPointer->AppendTrace(errorText);
        g_logPointer->AppendTrace(g_strTraceEngineCreateTextureName);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceEngineCreateTextureName);
        throw;
    }
}

// 0x424E90
int ENGINE::CreateTexture(const char *fname)
{
    try
    {
        char str[256];
        strcpy(str, g_strResourceTexturesDirAlt2);
        strcat(str, fname);
        strcpy(strrchr(str, '.'), g_strExtensionTf);

        for (int i = 0; i < 2048; ++i)
        {
            if (_strcmpi(m_textureEntries[i].m_name, str) == 0)
                return i;
        }

        int empty = 0;
        while (empty < 2048)
        {
            if (m_textureEntries[empty].m_name[0] == 0)
                break;
            ++empty;
        }
        if (empty == 2048)
            return -1;

        strcpy(m_textureEntries[empty].m_name, str);
        if (m_textureEntries[empty].m_name[0] == '*')
            return -1;

        HANDLE hFile = CreateFileA(m_textureEntries[empty].m_name, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                   FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile == INVALID_HANDLE_VALUE)
        {
            char message[256];
            sprintf(message, g_strCannotOpenTextureFile, m_textureEntries[empty].m_name);
            ViewAs<ENGINE_SERVER>(&g_server)->SetErrorText(message);
            strcpy(m_textureEntries[empty].m_name, g_strAsterisk);
            return -1;
        }

        G03_TEX_FILE_HEADER header;
        DWORD bytesRead;
        ReadFile(hFile, &header, sizeof(header), &bytesRead, NULL);
        if (g_server.m_config.textureDetail == 1)
            m_lowDetail = 1;
        if (m_lowDetail == 1 && header.m_mipCount > 1)
        {
            --header.m_mipCount;
            header.m_width >>= 1;
            header.m_height >>= 1;
        }
        m_textureEntries[empty].m_width = (int)header.m_width;
        m_textureEntries[empty].m_height = (int)header.m_height;
        if (header.m_format == 0)
        {
            m_textureEntries[empty].m_pixelFormat = 0;
        }
        else if (header.m_format == 1)
        {
            m_textureEntries[empty].m_pixelFormat = 1;
            header.m_mipCount = 1;
        }
        else
        {
            m_textureEntries[empty].m_pixelFormat = 2;
        }
        CloseHandle(hFile);
        return empty;
    }
    catch (char *errorText)
    {
        g_logPointer->AppendTrace(errorText);
        g_logPointer->AppendTrace(g_strTraceEngineCreateTextureFile);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceEngineCreateTextureFile);
        throw;
    }
}

// 0x425190
void ENGINE::ReleaseLostTextures()
{
    for (int j = 0; j < 8; ++j)
        m_textureStages[j] = -1;
    for (int i = 0; i < 2048; ++i)
    {
        if (m_textureEntries[i].m_surface && m_textureEntries[i].m_surface->IsLost())
        {
            m_textureEntries[i].m_texture->Release();
            m_textureEntries[i].m_texture = NULL;
            m_textureEntries[i].m_surface->Release();
            m_textureEntries[i].m_surface = NULL;
        }
    }
}

// 0x4251F0
int ENGINE::BindTexture(int texIndex, int stage)
{
    if (texIndex == -1)
    {
        return m_device->SetTexture(stage, NULL);
    }

    G03_TEXTURE_ENTRY *entry = &m_textureEntries[texIndex];
    if (entry->m_pixelFormat == 1)
    {
        m_device->SetRenderState(D3DRENDERSTATE_ALPHATESTENABLE, 1);
        m_device->SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        m_device->SetTextureStageState(stage, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    }
    else if (entry->m_pixelFormat == 0)
    {
        m_device->SetRenderState(D3DRENDERSTATE_ALPHATESTENABLE, 0);
        m_device->SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        m_device->SetTextureStageState(stage, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
    }
    else
    {
        m_device->SetRenderState(D3DRENDERSTATE_ALPHATESTENABLE, 0);
        m_device->SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        m_device->SetTextureStageState(stage, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    }

    entry->m_lastUsedFrame = m_frameCounter;
    if (m_textureStages[stage] == texIndex)
        return 0;
    m_textureStages[stage] = texIndex;

    if (!entry->m_surface)
    {
        for (;;)
        {
            int width = 0;
            int height = 0;
            int mipCount = 0;
            int format = 0;
            byte *sourcePixels = NULL;
            HANDLE hFile = INVALID_HANDLE_VALUE;

            if (!entry->m_data)
            {
                if (entry->m_name[0] == '*')
                    return m_device->SetTexture(stage, NULL);
                hFile = CreateFileA(entry->m_name, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                    FILE_ATTRIBUTE_NORMAL, NULL);
                G03_TEX_FILE_HEADER header;
                memset(&header, 0, sizeof(header));
                DWORD bytesRead = 0;
                ReadFile(hFile, &header, sizeof(header), &bytesRead, NULL);
                width = (int)header.m_width;
                height = (int)header.m_height;
                mipCount = header.m_mipCount;
                format = header.m_format;
            }
            else
            {
                G03_TEXTURE_DATA *data = entry->m_data;
                if (!data->m_pixels)
                    return m_device->SetTexture(stage, NULL);
                sourcePixels = data->m_pixels;
                width = data->m_width;
                height = data->m_height;
                mipCount = data->m_flags & 0xFF;
                format = entry->m_pixelFormat;
            }

            if (m_lowDetail == 1 && mipCount > 1)
            {
                --mipCount;
                SetFilePointer(hFile, 2 * height * width, NULL, FILE_CURRENT);
                sourcePixels += 2 * height * width;
                width >>= 1;
                height >>= 1;
            }

            entry->m_width = width;
            entry->m_height = height;

            int alphaBitDepth = 0;
            dword pixelFlags = 0x40;
            dword rMask = 0xF800;
            dword gMask = 0x7E0;
            dword bMask = 0x1F;
            dword aMask = 0;
            switch (format)
            {
                case 0:
                    alphaBitDepth = 0;
                    pixelFlags = 0x40;
                    rMask = 0xF800;
                    gMask = 0x7E0;
                    bMask = 0x1F;
                    aMask = 0;
                    entry->m_pixelFormat = 0;
                    break;
                case 1:
                    alphaBitDepth = 1;
                    pixelFlags = 0x41;
                    rMask = 0x7C00;
                    gMask = 0x3E0;
                    bMask = 0x1F;
                    aMask = 0x8000;
                    entry->m_pixelFormat = 1;
                    mipCount = 1;
                    break;
                case 2:
                    alphaBitDepth = 4;
                    pixelFlags = 0x41;
                    rMask = 0xF00;
                    gMask = 0xF0;
                    bMask = 0xF;
                    aMask = 0xF000;
                    entry->m_pixelFormat = 2;
                    break;
            }

            DDSURFACEDESC2 desc;
            FillSurfaceDesc(&desc, width, height, mipCount, alphaBitDepth, pixelFlags, rMask, gMask, bMask, aMask,
                            DDSCAPS_SYSTEMMEMORY | DDSCAPS_COMPLEX | DDSCAPS_TEXTURE | DDSCAPS_MIPMAP);
            desc.ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);

            IDirectDrawSurface4 *sysSurface = NULL;
            if (m_ddraw->CreateSurface(&desc, &sysSurface, NULL) != DD_OK)
                return m_device->SetTexture(stage, NULL);
            IDirect3DTexture2 *tempTexture = NULL;
            if (sysSurface->QueryInterface(g03_iidTexture2, (void **)&tempTexture) != DD_OK)
                return m_device->SetTexture(stage, NULL);

            IDirectDrawSurface4 *levelSurface = sysSurface;
            unsigned int mipWidth = (unsigned int)width;
            unsigned int mipHeight = (unsigned int)height;
            for (int level = 0; level < mipCount; ++level)
            {
                if (level > 0)
                {
                    DDSCAPS2 levelCaps;
                    memset(&levelCaps, 0, sizeof(levelCaps));
                    levelCaps.dwCaps = DDSCAPS_TEXTURE | DDSCAPS_MIPMAP;
                    IDirectDrawSurface4 *next = NULL;
                    if (levelSurface->GetAttachedSurface(&levelCaps, &next) != DD_OK)
                        return m_device->SetTexture(stage, NULL);
                    levelSurface = next;
                }
                desc.dwSize = sizeof(DDSURFACEDESC2);
                if (levelSurface->Lock(NULL, &desc, DDLOCK_WAIT, NULL) != DD_OK)
                    return m_device->SetTexture(stage, NULL);
                if (entry->m_data)
                {
                    memcpy(desc.lpSurface, sourcePixels, 2 * mipWidth * mipHeight);
                    sourcePixels += 2 * mipWidth * mipHeight;
                }
                else
                {
                    DWORD bytesRead = 0;
                    ReadFile(hFile, desc.lpSurface, 2 * mipWidth * mipHeight, &bytesRead, NULL);
                }
                levelSurface->Unlock(NULL);
                mipWidth >>= 1;
                mipHeight >>= 1;
            }
            if (!entry->m_data)
                CloseHandle(hFile);

            memset(&desc, 0, sizeof(desc));
            desc.dwSize = sizeof(DDSURFACEDESC2);
            desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT | DDSD_MIPMAPCOUNT;
            desc.dwHeight = height;
            desc.dwWidth = width;
            desc.dwMipMapCount = mipCount;
            desc.dwAlphaBitDepth = alphaBitDepth;
            desc.ddpfPixelFormat.dwFlags = pixelFlags;
            desc.ddpfPixelFormat.dwRGBBitCount = 16;
            desc.ddpfPixelFormat.dwRBitMask = rMask;
            desc.ddpfPixelFormat.dwGBitMask = gMask;
            desc.ddpfPixelFormat.dwBBitMask = bMask;
            desc.ddpfPixelFormat.dwRGBAlphaBitMask = aMask;
            desc.ddsCaps.dwCaps = 0x4405008;

            int needReload = 0;
            for (;;)
            {
                m_availableVidMem = GetFreeVideoMemory();
                if (m_ddraw->CreateSurface(&desc, &entry->m_surface, NULL) == DD_OK)
                    break;

                int bestIndex = 0;
                int bestScore = 0;
                for (int j = 0; j < 2048; ++j)
                {
                    G03_TEXTURE_ENTRY *candidate = &m_textureEntries[j];
                    if (candidate->m_surface)
                    {
                        int score = (2 - candidate->m_usage) * (m_frameCounter - candidate->m_lastUsedFrame + 1)
                                    * candidate->m_height * candidate->m_width;
                        if (score > bestScore)
                        {
                            bestScore = score;
                            bestIndex = j;
                        }
                    }
                }
                if (m_lowDetail)
                {
                    m_textureEntries[bestIndex].m_texture->Release();
                    m_textureEntries[bestIndex].m_texture = NULL;
                    m_textureEntries[bestIndex].m_surface->Release();
                    m_textureEntries[bestIndex].m_surface = NULL;
                }
                else
                {
                    if (m_textureEntries[bestIndex].m_lastUsedFrame >= m_frameCounter - 1)
                    {
                        tempTexture->Release();
                        sysSurface->Release();
                        m_lowDetail = 1;
                        needReload = 1;
                        break;
                    }
                    m_textureEntries[bestIndex].m_texture->Release();
                    m_textureEntries[bestIndex].m_texture = NULL;
                    m_textureEntries[bestIndex].m_surface->Release();
                    m_textureEntries[bestIndex].m_surface = NULL;
                }
            }
            if (needReload)
                continue;

            if (entry->m_surface->QueryInterface(g03_iidTexture2, (void **)&entry->m_texture) != DD_OK)
                return m_device->SetTexture(stage, NULL);
            if (entry->m_texture->Load(tempTexture) != DD_OK)
                return m_device->SetTexture(stage, NULL);
            tempTexture->Release();
            sysSurface->Release();
            entry->m_width = width;
            entry->m_height = height;
            entry->m_usage = m_lowDetail;
            break;
        }
    }
    return m_device->SetTexture(stage, entry->m_texture);
}

// 0x426050
int ENGINE::UpdateTextureCache()
{
    DDSCAPS2 caps;
    memset(&caps, 0, sizeof(caps));
    caps.dwCaps = DDSCAPS_TEXTURE;
    {
        DWORD total;
        DWORD freeMem;
        m_ddraw->GetAvailableVidMem(&caps, &total, &freeMem);
        m_availableVidMem = (int)freeMem;
    }

    int minFrame = m_frameCounter - m_textureTimeout;
    int freed = 0;
    g_loadedTextureCount = 0;
    g_textureNameCount = 0;
    g_loadedTextureBytes = 0;

    for (int i = 0; i < 2048; ++i)
    {
        if (m_textureEntries[i].m_name[0] != 0)
        {
            ++g_textureNameCount;
            if (m_textureEntries[i].m_surface)
            {
                ++g_loadedTextureCount;
                g_loadedTextureBytes += 2 * m_textureEntries[i].m_width * m_textureEntries[i].m_height;
            }
        }
        if (m_textureEntries[i].m_surface)
        {
            if (m_textureEntries[i].m_lastUsedFrame < minFrame)
            {
                m_textureEntries[i].m_texture->Release();
                m_textureEntries[i].m_texture = NULL;
                m_textureEntries[i].m_surface->Release();
                m_textureEntries[i].m_surface = NULL;

                DWORD total2;
                DWORD free2;
                memset(&caps, 0, sizeof(caps));
                caps.dwCaps = DDSCAPS_TEXTURE;
                m_ddraw->GetAvailableVidMem(&caps, &total2, &free2);
                m_availableVidMem = (int)free2;
                if (!g_server.m_config.textureDetail)
                    m_lowDetail = 0;
            }
            else if (!g_server.m_config.textureDetail && m_textureEntries[i].m_usage > m_lowDetail
                     && (m_availableVidMem - freed) >= 8 * m_textureEntries[i].m_width * m_textureEntries[i].m_height)
            {
                m_textureEntries[i].m_texture->Release();
                m_textureEntries[i].m_texture = NULL;
                m_textureEntries[i].m_surface->Release();
                m_textureEntries[i].m_surface = NULL;
                freed += (int)(2 * m_textureEntries[i].m_height * m_textureEntries[i].m_width * 1.3333f);
                m_lowDetail = 0;
            }
        }
    }
    ++m_frameCounter;
    return m_frameCounter;
}

// 0x426220
DDSURFACEDESC2 *ENGINE::GetTextureDesc(int index)
{
    memset(&g_surfaceDescScratch, 0, sizeof(g_surfaceDescScratch));
    g_surfaceDescScratch.dwSize = sizeof(DDSURFACEDESC2);
    if (index == -1)
    {
        m_renderSurface->GetSurfaceDesc(&g_surfaceDescScratch);
        return &g_surfaceDescScratch;
    }

    if (!m_textureEntries[index].m_surface)
    {
        g_surfaceDescScratch.dwWidth = m_textureEntries[index].m_width;
        g_surfaceDescScratch.dwHeight = m_textureEntries[index].m_height;
        g_surfaceDescScratch.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT | DDSD_MIPMAPCOUNT;
        g_surfaceDescScratch.ddsCaps.dwCaps = 0x4405008;
        g_surfaceDescScratch.dwMipMapCount = 1;
        g_surfaceDescScratch.ddpfPixelFormat.dwRGBBitCount = 16;
        if (!m_textureEntries[index].m_pixelFormat)
        {
            g_surfaceDescScratch.ddpfPixelFormat.dwRBitMask = 0xF800;
            g_surfaceDescScratch.ddpfPixelFormat.dwGBitMask = 0x7E0;
            g_surfaceDescScratch.ddpfPixelFormat.dwBBitMask = 0x1F;
            g_surfaceDescScratch.ddpfPixelFormat.dwFlags = 0x40;
        }
        else
        {
            g_surfaceDescScratch.ddpfPixelFormat.dwRBitMask = 0x7C00;
            g_surfaceDescScratch.ddpfPixelFormat.dwGBitMask = 0x3E0;
            g_surfaceDescScratch.ddpfPixelFormat.dwBBitMask = 0x1F;
            g_surfaceDescScratch.ddpfPixelFormat.dwRGBAlphaBitMask = 0x8000;
            g_surfaceDescScratch.dwAlphaBitDepth = 1;
            g_surfaceDescScratch.ddpfPixelFormat.dwFlags = 0x41;
        }
        return &g_surfaceDescScratch;
    }

    m_textureEntries[index].m_surface->GetSurfaceDesc(&g_surfaceDescScratch);
    return &g_surfaceDescScratch;
}

// 0x4264E0
void TakeScreenshot()
{
    G03_TGA_HEADER *header = &g_tgaHeader;
    header->m_width = (word)lpContext->m_screenWidth;
    header->m_height = (word)lpContext->m_screenHeight;

    FILE *stream = fopen(g_strScreenshotTgaName, g_strFileModeWriteBinary);
    if (!stream)
        return;
    fwrite(header, 0x14, 1, stream);

    int pitch;
    byte *surface = (byte *)reinterpret_cast<ENGINE *>(lpContext)->LockScreen(&pitch);
    if (!surface)
        return;

    int row = 0;
    byte *rowPtr = surface + 2 * (((dword)pitch * (dword)lpContext->m_screenHeight) >> 1);
    if (lpContext->m_screenHeight > 0)
    {
        for (;;)
        {
            rowPtr -= 2 * ((dword)pitch >> 1);
            if (!reinterpret_cast<ENGINE *>(lpContext)->IsScreenFlipped())
            {
                memcpy(g_scanlineConvertBuffer, rowPtr, (dword)pitch);
            }
            else
            {
                __asm
                {
                    mov esi, rowPtr
                    mov edi, offset g_scanlineConvertBuffer
                    mov ecx, pitch
                    shr ecx, 1
                screenshot_conv_loop:
                    movzx eax, word ptr [esi]
                    mov ebx, eax
                    and eax, 1Fh
                    shr ebx, 1
                    and ebx, 7FE0h
                    or eax, ebx
                    mov word ptr [edi], ax
                    add esi, 2
                    add edi, 2
                    dec ecx
                    jnz screenshot_conv_loop
                }
            }
            fwrite(g_scanlineConvertBuffer, 2, lpContext->m_screenWidth, stream);
            ++row;
            if (row >= lpContext->m_screenHeight)
                break;
        }
    }
    reinterpret_cast<ENGINE *>(lpContext)->UnlockScreen();
    fclose(stream);

    ++g_strScreenshotTgaName[7];
    if (g_strScreenshotTgaName[7] > '9')
    {
        g_strScreenshotTgaName[7] = '0';
        ++g_strScreenshotTgaName[6];
        if (g_strScreenshotTgaName[6] > '9')
        {
            g_strScreenshotTgaName[6] = '0';
            ++g_strScreenshotTgaName[5];
            if (g_strScreenshotTgaName[5] > '9')
            {
                g_strScreenshotTgaName[5] = '0';
                ++g_strScreenshotTgaName[4];
            }
        }
    }
}
